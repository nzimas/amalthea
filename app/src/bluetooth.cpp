#include <cmath>
#include "bluetooth.hpp"
#include "a2dp.hpp"
#include "ble_midi.hpp"
#include "sbc.hpp"
#include <algorithm>
#include <array>
#include <chrono>
#include <cstdio>
#include <cstring>
#include <map>
#include <deque>
#include <mutex>
#include <thread>
#ifdef __linux__
#include <dirent.h>
#include <fcntl.h>
#include <poll.h>
#include <sched.h>
#include <signal.h>
#include <sys/mount.h>
#include <sys/prctl.h>
#include <sys/ioctl.h>
#include <sys/socket.h>
#include <sys/time.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <unistd.h>
#endif
// Helpers start with vfork(): the child borrows the app's memory until it execs or exits. fork()
// would copy the app's mappings, and the Brick's kernel (4.9, heuristic overcommit) refuses that as
// soon as one committed mapping (the heap, ~410 MB with every appliance loaded) is larger than the
// memory free at that moment: Bluetooth and Wi-Fi then never start. Children only make system calls.
#if defined(__linux__)
#define AMALTHEA_SPAWN vfork
#else
#define AMALTHEA_SPAWN fork
#endif
namespace amalthea {
// ---- the stereo output for a speaker (bluetooth.hpp)
BluetoothAudio &bluetoothAudio() { static BluetoothAudio a; return a; }
void BluetoothAudio::push(const float *stereo, int frames, const float *lanes, int stride) {
  const uint32_t at = w.load(std::memory_order_relaxed);
  uint32_t used = 0;bool any = false;   // (the reader furthest behind decides the room left)
  for (int k = 0; k < BluetoothSpeakers; ++k) if (on[size_t(k)].load(std::memory_order_acquire)) { any = true; used = std::max(used, at - r[size_t(k)].load(std::memory_order_acquire)); }
  if (!any) return;
  const uint32_t free = uint32_t(Size) - std::min(used, uint32_t(Size));
  if (uint32_t(frames) > free) { overruns.fetch_add(1, std::memory_order_relaxed); return; }
  const float to = gain.load(std::memory_order_relaxed), step = (to - applied) / float(std::max(frames, 1));
  for (int i = 0; i < frames; ++i) {
    applied += step;
    float *d = buffer.data() + size_t((at + uint32_t(i)) & (Size - 1)) * BluetoothLanes;
    if (lanes) for (int c = 0; c < BluetoothLanes; ++c) d[c] = lanes[i * stride + c] * applied;
    else for (int k = 0; k < BluetoothSpeakers; ++k) { d[2 * k] = stereo[i * 2] * applied; d[2 * k + 1] = stereo[i * 2 + 1] * applied; }
  }
  applied = to;
  w.store(at + uint32_t(frames), std::memory_order_release);
}
int BluetoothAudio::pop(float *stereo, int frames, int reader) {
  auto &rr = r[size_t(reader)];
  const uint32_t at = rr.load(std::memory_order_relaxed);
  frames = std::min(frames, available(reader));
  for (int i = 0; i < frames; ++i) {
    const float *d = buffer.data() + size_t((at + uint32_t(i)) & (Size - 1)) * BluetoothLanes + 2 * reader;
    stereo[i * 2] = d[0]; stereo[i * 2 + 1] = d[1];
  }
  rr.store(at + uint32_t(frames), std::memory_order_release);
  return frames;
}
float BluetoothAudio::gainOf(long raw) {
  if (raw < 0) return 1.f;    // no codec (the Mac): as it is
  if (raw >= 38) return 0.f;
  return float(std::pow(10.0, -1.16 * double(raw) / 20.0));
}
void BluetoothAudio::take(bool want, int reader) {
  auto &o = on[size_t(reader)];
  if (want == o.load(std::memory_order_acquire)) return;
  if (want) {   // from now on; with another speaker playing, from where it is (the two in step)
    uint32_t from = w.load(std::memory_order_acquire);
    for (int k = 0; k < BluetoothSpeakers; ++k) if (k != reader && on[size_t(k)].load(std::memory_order_acquire)) from = r[size_t(k)].load(std::memory_order_acquire);
    r[size_t(reader)].store(from, std::memory_order_release);
  }
  o.store(want, std::memory_order_release);
}
namespace {
double now(){return std::chrono::duration<double>(std::chrono::steady_clock::now().time_since_epoch()).count();}
uint32_t nowMs(){return uint32_t(std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now().time_since_epoch()).count());}
std::string addressText(const uint8_t b[6]){char s[18];std::snprintf(s,sizeof s,"%02X:%02X:%02X:%02X:%02X:%02X",b[5],b[4],b[3],b[2],b[1],b[0]);return s;}
bool parseAddress(const std::string &text,uint8_t b[6]){
  unsigned v[6];if(std::sscanf(text.c_str(),"%x:%x:%x:%x:%x:%x",&v[5],&v[4],&v[3],&v[2],&v[1],&v[0])!=6)return false;
  for(int i=0;i<6;i++){if(v[i]>255)return false;b[i]=uint8_t(v[i]);}return true;
}
}

#ifdef __linux__
namespace {
// Kernel interfaces (include/net/bluetooth), defined here so the build needs no BlueZ headers.
constexpr int AfBluetooth=31,ProtoL2cap=0,ProtoHci=1,SolBluetooth=274,BtSecurity=4,SolL2cap=6,L2capOptions=1;
struct L2capOpts { uint16_t omtu, imtu, flushTo; uint8_t mode, fcs, maxTx; uint16_t txwin; };
constexpr uint16_t HciDevNone=0xffff,HciChannelControl=3,CidAtt=4;
struct SockaddrHci { uint16_t family, device, channel; };
// The link's timing (who is master): the raw HCI channel for the radio's own commands, and the kernel's link mode.
constexpr uint16_t HciChannelRaw=0;
struct HciDevReq { uint16_t dev; uint32_t opt; };
struct HciConnInfo { uint16_t handle; uint8_t address[6]; uint8_t type, out; uint16_t state; uint32_t mode; };
struct HciConnList { uint16_t dev, count; HciConnInfo c[10]; };
constexpr unsigned long HciSetLinkMode=_IOW('H',226,int),HciGetConnList=_IOR('H',212,int);
constexpr uint32_t HciLmAccept=0x8000,HciLmMaster=0x0001;
constexpr uint16_t HciLpRoleSwitch=0x0001;
struct SockaddrL2 { uint16_t family, psm; uint8_t address[6]; uint16_t cid; uint8_t addressType; };
struct BtSecurityLevel { uint8_t level, keySize; };
namespace mgmt { enum : uint16_t { ReadIndexList=0x0003,SetPowered=0x0005,SetConnectable=0x0007,SetBondable=0x0009,SetSsp=0x000b,SetLe=0x000d,SetLocalName=0x000f,
  LoadLinkKeys=0x0012,PinCodeReply=0x0016,SetIoCapability=0x0018,PinCodeNegReply=0x0017,UserConfirmReply=0x001c,UserPasskeyNegReply=0x001f,
  StartDiscovery=0x0023,StopDiscovery=0x0024,ConfirmName=0x0025,
  SetBredr=0x002a,SetStaticAddress=0x002b,AddAdvertising=0x003e,RemoveAdvertising=0x003f,
  EvCommandComplete=0x0001,EvCommandStatus=0x0002,EvNewLinkKey=0x0009,EvPinCodeRequest=0x000e,EvUserConfirmRequest=0x000f,EvUserPasskeyRequest=0x0010,
  EvDeviceConnected=0x000b,EvAuthFailed=0x0011,EvDeviceFound=0x0012,EvDiscovering=0x0013 }; }
// A speaker or headphones: Class of Device "audio / video" (major 4), or the audio or rendering service bits.
bool audioClass(const uint8_t *eir,size_t n){
  for(size_t at=0;at+1<n;){
    size_t len=eir[at];if(!len||at+1+len>n)break;
    if(eir[at+1]==0x0d&&len>=4){uint32_t cod=uint32_t(eir[at+2]|eir[at+3]<<8|eir[at+4]<<16);return ((cod>>8)&0x1f)==4||(cod>>21&1)||(cod>>18&1);}
    at+=1+len;
  }
  return false;
}
std::string eirName(const uint8_t *eir,size_t n){
  for(size_t at=0;at+1<n;){
    size_t len=eir[at];if(!len||at+1+len>n)break;
    if((eir[at+1]==0x09||eir[at+1]==0x08)&&len>1){
      std::string name(reinterpret_cast<const char*>(eir+at+2),len-1);
      while(!name.empty()&&(name.back()=='\0'||name.back()==' '))name.pop_back();   // (some pad it)
      return name;
    }
    at+=1+len;
  }
  return {};
}
const char *LoaderLog="/tmp/amalthea-bluetooth.log";
bool exists(const std::string &p){struct stat s;return stat(p.c_str(),&s)==0;}
std::string rfkillState(){
  DIR *d=opendir("/sys/class/rfkill");if(!d)return {};
  std::string found;
  while(auto e=readdir(d)){
    if(std::strncmp(e->d_name,"rfkill",6))continue;
    std::string base=std::string("/sys/class/rfkill/")+e->d_name;
    char type[32]{};if(FILE *f=std::fopen((base+"/type").c_str(),"r")){if(!std::fgets(type,sizeof type,f))type[0]=0;std::fclose(f);}
    if(!std::strncmp(type,"bluetooth",9)){found=base+"/state";break;}
  }
  closedir(d);return found;
}
void writeText(const std::string &path,const char *text){if(FILE *f=std::fopen(path.c_str(),"w")){std::fputs(text,f);std::fclose(f);}}
// A loader left behind by an earlier run of the appliance.
void stopStrayLoaders(){
  DIR *d=opendir("/proc");if(!d)return;
  while(auto e=readdir(d)){
    int pid=std::atoi(e->d_name);if(pid<=1||pid==getpid())continue;
    char comm[32]{};std::string path=std::string("/proc/")+e->d_name+"/comm";
    if(FILE *f=std::fopen(path.c_str(),"r")){if(!std::fgets(comm,sizeof comm,f))comm[0]=0;std::fclose(f);}
    if(!std::strncmp(comm,"hciattach",9))kill(pid,SIGTERM);
  }
  closedir(d);
}
}
#endif

struct Bluetooth::Impl {
  MidiPort &port;std::string assets,name;
  mutable std::mutex mutex;
  bool wantOn=false;uint8_t wantScan=0;uint64_t enableSerial=0;
  std::vector<std::pair<std::string,uint8_t>> connects;std::vector<std::string> disconnects;
  std::string remembered;uint8_t rememberedType=1;
  std::vector<std::string> speakersWanted;std::string keysPath,namesPath;   // the speakers the Brick plays to (reconnected whenever they can be); their pairing keys; the paired devices' names
  BluetoothStatus shown;
  std::atomic<bool> alive{true};
  std::thread thread;
  Impl(MidiPort &p,std::string a,std::string n):port(p),assets(std::move(a)),name(std::move(n)){}
#ifdef __linux__
  struct Conn {
    int fd=-1;std::string address,name;uint8_t type=1;bool central=false,connecting=false,securityRaised=false;
    double deadline=0,securityAt=0;std::unique_ptr<ble::Link> link;ble::Parser parser;
    int lastStamp=-1;double stamp=0;ble::Repeats repeats;bool played=false;
  };
  struct Seen { BleDevice device; double at=0; };
  int wake[2]{-1,-1};
  int control=-1,listener=-1;uint16_t index=0;pid_t loader=-1;
  BluetoothStatus::Power power=BluetoothStatus::Power::Off;std::string failure;uint64_t attempted=0;
  bool discovering=false;double discoveryAt=0;
  std::vector<std::unique_ptr<Conn>> conns;
  std::vector<Seen> seen;
  std::deque<double> ticks;const Conn *clockFrom=nullptr;double lastTick=0;
  uint64_t serial=0;std::string signature;
  uint8_t discoveryType=Bluetooth::LookMidi,lastLooked=0;int lastLookStatus=-2;std::vector<std::string> heard;
  // ---- A2DP: the speakers (up to BluetoothSpeakers, build 158), each its signalling and media channels and its reader
  // of the output; the listeners (a speaker connecting back to the Brick, and SDP: what the Brick serves); the SDP
  // connections
  struct Speaker {
    std::string address,name;uint8_t peer[6]{};int reader=0;
    int sig=-1,media=-1;bool sigConnecting=false,mediaConnecting=false;double deadline=0;
    a2dp::Source src;std::unique_ptr<SbcEncoder> enc;a2dp::Rtp rtp;int mtu=672,fpp=5;std::vector<uint8_t> frames,packet;
    uint32_t dropped=0,sent=0,droppedShown=0;double shownAt=0;
    bool led=false;   // connected with the Brick leading the timing (master)
    int sndbuf=0;     // what the media channel queues, in the kernel's bytes
    int poolTop=0,poolLow=0;double cutAt=0,calmSince=0;   // the bitpool's range as the link allows it (see pace)
    double calmWait=30,raisedAt=-1;                        // the wait before giving bitpool back, and when it last was
  };
  // ---- the timing of the speakers' links. Two speakers that each lead (a TWS pair asks to) make the Brick follow
  // two schedules at once, and its radio drops packets. So the Brick leads: no role switch, master from the start. A
  // speaker that does not come that way twice in a row is let lead, as before, from then on.
  std::map<std::string,int> leadFails;int leading=-1;uint16_t basePolicy=0;bool policyRead=false;
  int hciRaw(){
    int fd=socket(AfBluetooth,SOCK_RAW|SOCK_CLOEXEC,ProtoHci);if(fd<0)return -1;
    SockaddrHci a{AfBluetooth,index,HciChannelRaw};
    struct { uint32_t types; uint32_t events[2]; uint16_t opcode; } f{};f.types=1u<<4;f.events[0]=1u<<0x0E;   // command complete only
    timeval tv{1,0};setsockopt(fd,SOL_SOCKET,SO_RCVTIMEO,&tv,sizeof tv);
    if(bind(fd,reinterpret_cast<sockaddr*>(&a),sizeof a)||setsockopt(fd,0,2,&f,sizeof f)){close(fd);return -1;}
    return fd;
  }
  // one radio command and its completion (its parameters after the status), or -1
  int hciCommand(uint16_t opcode,const std::vector<uint8_t> &params,std::vector<uint8_t> *reply){
    int fd=hciRaw();if(fd<0)return -1;
    std::vector<uint8_t> p{1,uint8_t(opcode),uint8_t(opcode>>8),uint8_t(params.size())};p.insert(p.end(),params.begin(),params.end());
    int status=-1;
    if(::write(fd,p.data(),p.size())==ssize_t(p.size()))for(int k=0;k<8;k++){
      uint8_t e[260];ssize_t n=::read(fd,e,sizeof e);if(n<=0)break;
      if(n>=7&&e[0]==4&&e[1]==0x0E&&(e[4]|e[5]<<8)==opcode){status=e[6];if(reply)reply->assign(e+7,e+n);break;}
    }
    close(fd);return status;
  }
  void lead(bool on){
    if(leading==int(on))return;
    if(!policyRead){std::vector<uint8_t> r;if(hciCommand(0x080E,{},&r)==0&&r.size()>=2){basePolicy=uint16_t(r[0]|r[1]<<8);policyRead=true;}else basePolicy=0x0005;}
    const uint16_t pol=on?uint16_t(basePolicy&~HciLpRoleSwitch):uint16_t(basePolicy|HciLpRoleSwitch);
    const int ps=hciCommand(0x080F,{uint8_t(pol),uint8_t(pol>>8)},nullptr);
    int fd=hciRaw();HciDevReq r{index,HciLmAccept|(on?HciLmMaster:0)};const int ms=fd>=0?ioctl(fd,HciSetLinkMode,&r):-1;if(fd>=0)close(fd);
    leading=int(on);
    std::fprintf(stderr,"Bluetooth: the Brick %s the speakers' timing (policy %d, mode %d)\n",on?"leads":"lets a speaker lead",ps,ms);
  }
  const char *roleOf(const uint8_t peer[6]){
    int fd=hciRaw();if(fd<0)return "?";
    HciConnList l{};l.dev=index;l.count=10;const char *role="?";
    if(ioctl(fd,HciGetConnList,&l)==0)for(int i=0;i<l.count;i++)if(!std::memcmp(l.c[i].address,peer,6)&&l.c[i].type==1)role=l.c[i].mode&HciLmMaster?"the Brick leads":"the speaker leads";
    close(fd);return role;
  }
  std::vector<std::unique_ptr<Speaker>> spks;std::map<std::string,double> speakerRetryAt;std::string audioFailure;
  Speaker *speakerAt(const std::string &a){for(auto &x:spks)if(x->address==a)return x.get();return nullptr;}
  bool held(const Speaker *sp)const{for(auto &x:spks)if(x.get()==sp)return true;return false;}
  bool anyStreaming()const{for(auto &x:spks)if(x->src.streaming())return true;return false;}
  int avdtpListener=-1,sdpListener=-1;std::vector<int> sdpConns;
  // ---- the paired devices' names (namesPath): read once, written when one is learnt or changes
  std::map<std::string,std::string> knownNames;bool namesRead=false;
  std::string pageNow;   // a paired speaker an inquiry just heard: connected to at once
  void readNames(){
    if(namesRead)return;
    std::string path;{std::lock_guard<std::mutex> l(mutex);path=namesPath;}if(path.empty())return;
    namesRead=true;
    if(FILE *f=std::fopen(path.c_str(),"r")){
      char line[320];
      while(std::fgets(line,sizeof line,f)){
        std::string t(line);while(!t.empty()&&(t.back()=='\n'||t.back()=='\r'))t.pop_back();
        if(t.size()>18&&t[17]==' ')knownNames[t.substr(0,17)]=t.substr(18);
      }
      std::fclose(f);
    }
  }
  bool isKnown(const std::string &address){
    std::lock_guard<std::mutex> l(mutex);
    return remembered==address||std::find(speakersWanted.begin(),speakersWanted.end(),address)!=speakersWanted.end();
  }
  // A name heard for a device: kept (and written) when the device is paired or being connected to
  void learnName(const std::string &address,const std::string &name){
    if(name.empty())return;
    if(Speaker *sp=speakerAt(address))sp->name=name;
    for(auto &x:seen)if(x.device.address==address)x.device.name=name;
    if(!speakerAt(address)&&!isKnown(address))return;
    readNames();
    auto &k=knownNames[address];if(k==name)return;
    k=name;
    std::string path;{std::lock_guard<std::mutex> l(mutex);path=namesPath;}if(path.empty())return;
    const std::string tmp=path+".tmp";
    if(FILE *f=std::fopen(tmp.c_str(),"w")){
      bool ok=true;for(auto &[a,n]:knownNames)ok&=std::fprintf(f,"%s %s\n",a.c_str(),n.c_str())>0;
      ok&=std::fflush(f)==0&&fsync(fileno(f))==0;std::fclose(f);if(ok)rename(tmp.c_str(),path.c_str());
    }
    std::fprintf(stderr,"Bluetooth: %s is called %s\n",address.c_str(),name.c_str());
  }

  void poke(){if(wake[1]>=0){char c=1;if(write(wake[1],&c,1)<0){}}}
  // ---- management socket
  bool send(uint16_t opcode,const std::vector<uint8_t> &params){
    std::vector<uint8_t> b(6+params.size());
    uint16_t head[3]={opcode,index,uint16_t(params.size())};std::memcpy(b.data(),head,6);
    if(!params.empty())std::memcpy(b.data()+6,params.data(),params.size());
    return control>=0&&write(control,b.data(),b.size())==ssize_t(b.size());
  }
  // Waits for the command's completion (events meanwhile are handled). The status, or -1.
  int command(uint16_t opcode,const std::vector<uint8_t> &params,std::vector<uint8_t> *reply=nullptr,double timeout=3){
    if(!send(opcode,params))return -1;
    double until=now()+timeout;
    while(now()<until){
      pollfd p{control,POLLIN,0};if(poll(&p,1,50)<=0)continue;
      uint8_t b[1024];ssize_t n=read(control,b,sizeof b);if(n<6)continue;
      uint16_t event=uint16_t(b[0]|b[1]<<8);
      if((event==mgmt::EvCommandComplete||event==mgmt::EvCommandStatus)&&n>=9&&uint16_t(b[6]|b[7]<<8)==opcode){
        if(reply)reply->assign(b+9,b+n);
        if(event==mgmt::EvCommandStatus&&b[8]==0)continue;   // accepted; the completion follows
        return b[8];
      }
      managementEvent(b,size_t(n));
    }
    return -1;
  }
  void managementEvent(const uint8_t *b,size_t n){
    uint16_t event=uint16_t(b[0]|b[1]<<8);const uint8_t *p=b+6;size_t len=n-6;
    switch(event){
      case mgmt::EvDeviceFound:{
        if(len<14)return;
        size_t eirLen=size_t(p[12]|p[13]<<8);if(14+eirLen>len)return;
        const uint8_t *eir=p+14;
        auto address=addressText(p);
        auto it=std::find_if(seen.begin(),seen.end(),[&](const Seen &s){return s.device.address==address;});
        const bool bredr=p[6]==0;
        bool midi=!bredr&&ble::advertisesMidi(eir,eirLen),audio=bredr&&audioClass(eir,eirLen);
        if(bredr&&std::find(heard.begin(),heard.end(),address)==heard.end()&&heard.size()<64){   // (the log: each BR/EDR device once)
          heard.push_back(address);uint32_t cod=0;
          for(size_t at=0;at+1<eirLen;){size_t l=eir[at];if(!l||at+1+l>eirLen)break;if(eir[at+1]==0x0d&&l>=4)cod=uint32_t(eir[at+2]|eir[at+3]<<8|eir[at+4]<<16);at+=1+l;}
          std::fprintf(stderr,"Bluetooth: heard %s class %06x %s%s\n",address.c_str(),cod,eirName(eir,eirLen).c_str(),audio?" (a speaker)":"");
        }
        if(bredr){   // a name not known yet is asked for (the kernel waits for the answer either way)
          const uint32_t flags=uint32_t(p[8]|p[9]<<8|p[10]<<16|uint32_t(p[11])<<24);
          if(flags&1){std::vector<uint8_t> c(p,p+7);c.push_back(eirName(eir,eirLen).empty()&&(it==seen.end()||it->device.name.empty())?0:1);send(mgmt::ConfirmName,c);}
        }
        if(it==seen.end()&&!midi&&!audio)return;   // (only MIDI devices and speakers are listed; a name may arrive later)
        if(it==seen.end()){seen.push_back({});it=seen.end()-1;it->device.address=address;}
        it->device.addressType=p[6];it->device.rssi=int8_t(p[7]);it->at=now();
        if(audio)it->device.audio=true;
        auto advertised=bredr?eirName(eir,eirLen):ble::advertisedName(eir,eirLen);
        if(!advertised.empty()){it->device.name=advertised;learnName(address,advertised);}
        // a paired speaker that is not playing, heard: connect to it now (it is there and listening)
        if(bredr&&!speakerAt(address)&&int(spks.size())<BluetoothSpeakers){
          bool wanted;{std::lock_guard<std::mutex> l(mutex);wanted=std::find(speakersWanted.begin(),speakersWanted.end(),address)!=speakersWanted.end();}
          if(wanted&&pageNow.empty()){pageNow=address;std::fprintf(stderr,"Bluetooth: the paired speaker %s is here\n",address.c_str());}
        }
        return;
      }
      case mgmt::EvDeviceConnected:{   // a link up: the kernel asked for the name on the way (connected speakers say who they are)
        if(len<13)return;
        const size_t eirLen=size_t(p[11]|p[12]<<8);if(13+eirLen>len)return;
        learnName(addressText(p),eirName(p+13,eirLen));
        return;
      }
      case mgmt::EvDiscovering:
        if(len>=2&&!p[1]){discovering=false;discoveryAt=now()+(wantScanNow()?.5:20);}
        return;
      case mgmt::EvUserConfirmRequest:   // Just Works: the Brick has no keypad and no display for codes
        if(len>=7)send(mgmt::UserConfirmReply,std::vector<uint8_t>(p,p+7));
        return;
      case mgmt::EvUserPasskeyRequest:if(len>=7)send(mgmt::UserPasskeyNegReply,std::vector<uint8_t>(p,p+7));return;
      case mgmt::EvPinCodeRequest:   // an older speaker: "0000", as nearly all of them take
        if(len>=7){std::vector<uint8_t> r(p,p+7);r.push_back(4);for(int i=0;i<16;i++)r.push_back(i<4?'0':0);send(mgmt::PinCodeReply,r);}
        return;
      case mgmt::EvNewLinkKey:if(len>=26)keepKey(p+1);return;   // a speaker paired: its key kept for next time
      case mgmt::EvAuthFailed:
        if(len>=8&&speakerAt(addressText(p))){audioFailure="PAIRING REFUSED";std::fprintf(stderr,"Bluetooth: %s refused pairing (%u)\n",addressText(p).c_str(),p[7]);}
        return;
      default:return;
    }
  }
  bool wantScanNow(){std::lock_guard<std::mutex> l(mutex);return wantScan!=0;}
  // ---- power
  void fail(const std::string &why){failure=why;std::fprintf(stderr,"Bluetooth: %s\n",why.c_str());shutdown();power=BluetoothStatus::Power::Failed;}
  void powerUp(){
    power=BluetoothStatus::Power::Starting;failure.clear();publish();
    const std::string loaderPath=assets+"/hciattach",firmware=assets+"/firmware";
    if(!exists("/sys/class/bluetooth/hci0")){
      if(!exists(loaderPath)||!exists(firmware+"/fw_xr829_bt.bin")){fail("BLUETOOTH FILES MISSING");return;}
      stopStrayLoaders();
      auto rfkill=rfkillState();
      if(!rfkill.empty()){writeText(rfkill,"0");std::this_thread::sleep_for(std::chrono::milliseconds(300));writeText(rfkill,"1");std::this_thread::sleep_for(std::chrono::milliseconds(500));}
      // The loader takes the radio's public address from /etc/bluetooth/xr_bt.conf (six hex numbers) and draws a random
      // one without it: the Brick's own, from its serial number, is put there (a folder of the app's mounted over /etc,
      // in the loader's namespace only), so a speaker paired once knows the Brick again.
      const std::string etc=assets+"/etc";
      mkdir(etc.c_str(),0755);mkdir((etc+"/bluetooth").c_str(),0755);
      {auto a=publicAddress();char line[64];std::snprintf(line,sizeof line,"%02x %02x %02x %02x %02x %02x\n",a[0],a[1],a[2],a[3],a[4],a[5]);writeText(etc+"/bluetooth/xr_bt.conf",line);}
      const char *path=loaderPath.c_str(),*source=firmware.c_str(),*etcSource=etc.c_str();
      pid_t pid=AMALTHEA_SPAWN();
      if(pid==0){
        // The firmware loader sees the firmware folder at /lib/firmware in a mount namespace of its
        // own; the system's mounts never change. It ends with this thread.
        prctl(PR_SET_PDEATHSIG,SIGTERM);
        for(int fd=3;fd<1024;fd++)close(fd);
        int log=open(LoaderLog,O_WRONLY|O_CREAT|O_TRUNC,0644),none=open("/dev/null",O_RDONLY);
        if(log>=0){dup2(log,1);dup2(log,2);}if(none>=0)dup2(none,0);
        if(unshare(CLONE_NEWNS))_exit(10);
        if(mount(nullptr,"/",nullptr,MS_REC|MS_PRIVATE,nullptr))_exit(11);
        if(mount(source,"/lib/firmware",nullptr,MS_BIND,nullptr))_exit(12);
        mount(etcSource,"/etc",nullptr,MS_BIND,nullptr);   // (without it, a random address: Bluetooth still works)
        execl(path,"hciattach","-n","ttyS1","xradio",static_cast<char*>(nullptr));
        _exit(13);
      }
      if(pid<0){fail("BLUETOOTH DID NOT START");return;}
      loader=pid;
      double until=now()+15;
      while(!exists("/sys/class/bluetooth/hci0")&&now()<until&&alive&&wantOnNow()){
        int st;if(waitpid(loader,&st,WNOHANG)==loader){loader=-1;break;}
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
      }
      if(!exists("/sys/class/bluetooth/hci0")){fail("BLUETOOTH DID NOT START");return;}
    }
    control=socket(AfBluetooth,SOCK_RAW|SOCK_CLOEXEC|SOCK_NONBLOCK,ProtoHci);
    SockaddrHci a{AfBluetooth,HciDevNone,HciChannelControl};
    if(control<0||bind(control,reinterpret_cast<sockaddr*>(&a),sizeof a)){fail("BLUETOOTH CONTROL UNAVAILABLE");return;}
    index=HciDevNone;std::vector<uint8_t> list;
    for(int tries=0;tries<20;tries++){
      if(command(mgmt::ReadIndexList,{},&list)==0&&list.size()>=4&&(list[0]|list[1]<<8)>0){index=uint16_t(list[2]|list[3]<<8);break;}
      std::this_thread::sleep_for(std::chrono::milliseconds(200));
    }
    if(index==HciDevNone){fail("NO BLUETOOTH RADIO");return;}
    command(mgmt::SetPowered,{0});
    // LE (MIDI) and BR/EDR (speakers) under the Brick's own public address (xr_bt.conf above); secure simple pairing,
    // Just Works (no keypad); the speakers' keys from earlier pairings.
    int le=command(mgmt::SetLe,{1}),bredr=command(mgmt::SetBredr,{1}),ssp=command(mgmt::SetSsp,{1});
    auto address=staticAddress();int fixed=command(mgmt::SetStaticAddress,std::vector<uint8_t>(address.begin(),address.end()));
    int keysLoaded=loadKeys();
    int io=command(mgmt::SetIoCapability,{3}),bond=command(mgmt::SetBondable,{1}),connectable=command(mgmt::SetConnectable,{1});
    std::vector<uint8_t> names(249+11,0);std::memcpy(names.data(),name.data(),std::min<size_t>(name.size(),248));
    std::memcpy(names.data()+249,name.data(),std::min<size_t>(name.size(),10));int named=command(mgmt::SetLocalName,names);
    std::fprintf(stderr,"Bluetooth setup: le %d bredr %d ssp %d static %s %d keys %d io %d bondable %d connectable %d name %d\n",le,bredr,ssp,addressText(address.data()).c_str(),fixed,keysLoaded,io,bond,connectable,named);
    if(command(mgmt::SetPowered,{1})!=0){fail("BLUETOOTH RADIO DID NOT POWER ON");return;}
    midiPace();
    readvertise();
    if(advertised!=0)std::fprintf(stderr,"Bluetooth: advertising refused (%d)\n",advertised);
    listener=socket(AfBluetooth,SOCK_SEQPACKET|SOCK_CLOEXEC|SOCK_NONBLOCK,ProtoL2cap);
    SockaddrL2 l{};l.family=AfBluetooth;l.cid=CidAtt;l.addressType=1;
    if(listener<0||bind(listener,reinterpret_cast<sockaddr*>(&l),sizeof l)||listen(listener,4)){fail("BLUETOOTH MIDI UNAVAILABLE");return;}
    avdtpListener=l2listen(a2dp::PsmAvdtp);sdpListener=l2listen(a2dp::PsmSdp);
    if(avdtpListener<0||sdpListener<0)std::fprintf(stderr,"Bluetooth: speaker listeners %d %d (%d)\n",avdtpListener,sdpListener,errno);
    power=BluetoothStatus::Power::On;discovering=false;discoveryAt=0;
    std::fprintf(stderr,"Bluetooth on: hci%u, advertising %s\n",index,advertised==0?"MIDI":"refused");
  }
  // LE links at BLE-MIDI's pace, an exchange every 7.5 to 15 ms. The kernel's own 50 to 70 ms is slow to play by, and with it
  // the kernel refuses a device that asks for less: OXI One asks twice, then hangs up after some 20 s (reason 0x3b).
  void midiPace(){
    const std::string at="/sys/kernel/debug/bluetooth/hci"+std::to_string(index)+"/";
    if(access(at.c_str(),F_OK))mount("none","/sys/kernel/debug","debugfs",0,nullptr);
    auto set=[&](const char *what,int v){   // (1.25 ms each; the kernel holds the lower one at or under the upper)
      const int fd=open((at+what).c_str(),O_WRONLY|O_CLOEXEC);if(fd<0)return false;
      const auto t=std::to_string(v);const bool ok=write(fd,t.data(),t.size())==ssize_t(t.size());close(fd);return ok;
    };
    const bool low=set("conn_min_interval",6),high=set("conn_max_interval",12);
    std::fprintf(stderr,"Bluetooth: MIDI links every 7.5 to 15 ms: %s\n",low&&high?"set":"refused");
  }
  // The kernel stops advertising to make a connection; phones and computers keep finding the Brick.
  void readvertise(){
    auto adv=ble::advertisingData(),rsp=ble::scanResponse(name);
    std::vector<uint8_t> add{1, 0x0b,0,0,0, 0,0, 0,0, uint8_t(adv.size()),uint8_t(rsp.size())};   // connectable, discoverable, kernel flags
    add.insert(add.end(),adv.begin(),adv.end());add.insert(add.end(),rsp.begin(),rsp.end());
    advertised=command(mgmt::AddAdvertising,add,nullptr,1);
  }
  int advertised=-1;
  // A static random address from the Brick's serial number (the two top bits set, as static
  // addresses have them), so the Brick keeps one identity.
  std::array<uint8_t,6> staticAddress(){
    std::string serial;
    if(FILE *f=std::fopen("/proc/cmdline","r")){char line[2048]{};if(std::fgets(line,sizeof line,f)){std::string c=line;auto at=c.find("androidboot.serialno=");if(at!=std::string::npos)serial=c.substr(at+21,c.find_first_of(" \n",at)-at-21);}std::fclose(f);}
    if(serial.empty())serial=name;
    uint64_t h=1469598103934665603ull;for(char ch:serial){h^=uint8_t(ch);h*=1099511628211ull;}
    std::array<uint8_t,6> a;for(int i=0;i<6;i++)a[i]=uint8_t(h>>(8*i));
    a[5]|=0xc0;return a;
  }
  // The radio's public address (BR/EDR, and LE beside it): from the serial number, as the static one.
  std::array<uint8_t,6> publicAddress(){
    auto a=staticAddress();
    for(int i=0;i<6;i++)a[size_t(i)]^=uint8_t(0x5a+17*i);
    a[0]&=0xfe;a[5]=0x22;   // (no group bit at either end: the loader's byte order is its own)
    return a;
  }
  // ---- the speakers' pairing keys: the kernel's mgmt_link_key_info records, 25 bytes each, kept in a file
  std::vector<uint8_t> readKeys(){
    std::vector<uint8_t> k;std::string path;{std::lock_guard<std::mutex> l(mutex);path=keysPath;}if(path.empty())return k;
    if(FILE *f=std::fopen(path.c_str(),"rb")){uint8_t b[25];while(std::fread(b,1,25,f)==25)k.insert(k.end(),b,b+25);std::fclose(f);}
    return k;
  }
  int loadKeys(){
    auto k=readKeys();const uint16_t count=uint16_t(k.size()/25);
    std::vector<uint8_t> p{0,uint8_t(count),uint8_t(count>>8)};p.insert(p.end(),k.begin(),k.end());
    return command(mgmt::LoadLinkKeys,p)==0?int(count):-1;
  }
  void keepKey(const uint8_t *info){
    std::string path;{std::lock_guard<std::mutex> l(mutex);path=keysPath;}if(path.empty())return;
    auto k=readKeys();std::vector<uint8_t> out;
    for(size_t at=0;at+25<=k.size();at+=25)if(std::memcmp(k.data()+at,info,6))out.insert(out.end(),k.begin()+long(at),k.begin()+long(at)+25);   // (its older key replaced)
    out.insert(out.end(),info,info+25);
    while(out.size()>25*16)out.erase(out.begin(),out.begin()+25);   // the sixteen latest
    const std::string tmp=path+".tmp";
    if(FILE *f=std::fopen(tmp.c_str(),"wb")){bool ok=std::fwrite(out.data(),1,out.size(),f)==out.size();ok&=std::fflush(f)==0&&fsync(fileno(f))==0;std::fclose(f);if(ok)rename(tmp.c_str(),path.c_str());}
    std::fprintf(stderr,"Bluetooth: paired with %s (key kept)\n",addressText(info).c_str());
  }
  // ---- L2CAP on BR/EDR: a listener, an outgoing channel
  int l2listen(uint16_t psm){
    int fd=socket(AfBluetooth,SOCK_SEQPACKET|SOCK_CLOEXEC|SOCK_NONBLOCK,ProtoL2cap);if(fd<0)return -1;
    SockaddrL2 a{};a.family=AfBluetooth;a.psm=psm;a.addressType=0;
    if(bind(fd,reinterpret_cast<sockaddr*>(&a),sizeof a)||listen(fd,2)){close(fd);return -1;}
    return fd;
  }
  int l2connect(const uint8_t peer[6],uint16_t psm,bool secure){
    int fd=socket(AfBluetooth,SOCK_SEQPACKET|SOCK_CLOEXEC|SOCK_NONBLOCK,ProtoL2cap);if(fd<0)return -1;
    if(secure){BtSecurityLevel level{2,0};setsockopt(fd,SolBluetooth,BtSecurity,&level,sizeof level);}   // encrypted: paired first
    SockaddrL2 local{};local.family=AfBluetooth;local.addressType=0;
    SockaddrL2 remote{};remote.family=AfBluetooth;remote.psm=psm;remote.addressType=0;std::memcpy(remote.address,peer,6);
    if(bind(fd,reinterpret_cast<sockaddr*>(&local),sizeof local)||(::connect(fd,reinterpret_cast<sockaddr*>(&remote),sizeof remote)&&errno!=EINPROGRESS)){close(fd);return -1;}
    return fd;
  }
  // ---- the speakers
  Speaker *newSpeaker(const std::string &address){
    int reader=-1;
    for(int k=0;k<BluetoothSpeakers&&reader<0;k++)if(std::none_of(spks.begin(),spks.end(),[&](const std::unique_ptr<Speaker> &x){return x->reader==k;}))reader=k;
    if(reader<0)return nullptr;
    spks.push_back(std::make_unique<Speaker>());Speaker *sp=spks.back().get();
    sp->address=address;sp->reader=reader;parseAddress(address,sp->peer);
    readNames();
    if(auto k=knownNames.find(address);k!=knownNames.end())sp->name=k->second;
    for(auto &x:seen)if(x.device.address==address&&!x.device.name.empty())sp->name=x.device.name;
    sp->src.send=[sp](const std::vector<uint8_t> &p){if(sp->sig>=0&&::send(sp->sig,p.data(),p.size(),MSG_DONTWAIT)<0){}};
    sp->deadline=now()+25;
    return sp;
  }
  void connectSpeaker(const std::string &address){
    if(power!=BluetoothStatus::Power::On||speakerAt(address)||int(spks.size())>=BluetoothSpeakers)return;
    if(discovering){command(mgmt::StopDiscovery,{discoveryType},nullptr,1);discovering=false;discoveryAt=now()+3;}
    Speaker *sp=newSpeaker(address);if(!sp)return;
    sp->led=leadFails[address]<2;lead(sp->led);
    learnName(address,sp->name);   // (chosen from the list: its name kept from now on)
    audioFailure.clear();
    sp->sig=l2connect(sp->peer,a2dp::PsmAvdtp,true);
    if(sp->sig<0){audioFailure="SPEAKER NOT REACHED";dropSpeaker(sp,10);return;}
    sp->sigConnecting=true;
    std::fprintf(stderr,"Bluetooth: connecting to the speaker %s\n",address.c_str());
  }
  void dropSpeaker(Speaker *sp,double retryIn){
    if(!held(sp))return;
    bluetoothAudio().take(false,sp->reader);
    if(sp->dropped)std::fprintf(stderr,"Bluetooth: %u of %u packets dropped on the way to %s\n",sp->dropped,sp->sent+sp->dropped,sp->address.c_str());
    if(sp->led&&!sp->enc&&++leadFails[sp->address]==2)std::fprintf(stderr,"Bluetooth: %s does not come with the Brick leading: it leads from now on\n",sp->address.c_str());
    if(sp->media>=0)close(sp->media);
    if(sp->sig>=0)close(sp->sig);
    speakerRetryAt[sp->address]=now()+retryIn;
    spks.erase(std::remove_if(spks.begin(),spks.end(),[&](const std::unique_ptr<Speaker> &x){return x.get()==sp;}),spks.end());
  }
  void dropSpeakers(){while(!spks.empty())dropSpeaker(spks.front().get(),0);}
  void speakerReadable(Speaker *sp){
    uint8_t b[1024];
    for(;;){
      if(!held(sp)||sp->sig<0)return;
      ssize_t n=recv(sp->sig,b,sizeof b,MSG_DONTWAIT);
      if(n<0&&(errno==EAGAIN||errno==EWOULDBLOCK))break;
      if(n<=0){std::fprintf(stderr,"Bluetooth: the speaker %s let go\n",sp->address.c_str());dropSpeaker(sp,10);return;}
      sp->src.receive(b,size_t(n));
    }
    tendSpeaker(sp);
  }
  void mediaUp(Speaker *sp){
    L2capOpts o{};socklen_t len=sizeof o;
    if(getsockopt(sp->media,SolL2cap,L2capOptions,&o,&len)==0&&o.omtu>=64)sp->mtu=o.omtu;
    // about 300 ms queued for the radio (15 packets of 7 frames): a stall shorter than that is caught up, not heard.
    // (6 packets, 120 ms, dropped 5 to 25 % in bursts with SoundMate pairs.) Later still, packets are dropped.
    int buf=sp->mtu*15;setsockopt(sp->media,SOL_SOCKET,SO_SNDBUF,&buf,sizeof buf);
    socklen_t bl=sizeof sp->sndbuf;if(getsockopt(sp->media,SOL_SOCKET,SO_SNDBUF,&sp->sndbuf,&bl))sp->sndbuf=0;
    sp->src.transportReady();
    std::fprintf(stderr,"Bluetooth: the speaker %s: media channel open (MTU %d)\n",sp->address.c_str(),sp->mtu);
    tendSpeaker(sp);
  }
  void tendSpeaker(Speaker *sp){
    if(!held(sp))return;
    auto &s=sp->src;
    if(s.state==a2dp::Source::State::Failed){audioFailure=s.failure;std::fprintf(stderr,"Bluetooth: the speaker %s: %s\n",sp->address.c_str(),s.failure.c_str());dropSpeaker(sp,30);return;}
    if(s.wantsTransport()&&sp->media<0&&!sp->mediaConnecting){
      sp->media=l2connect(sp->peer,a2dp::PsmAvdtp,false);
      if(sp->media<0){audioFailure="SPEAKER MEDIA REFUSED";dropSpeaker(sp,15);return;}
      sp->mediaConnecting=true;
    }
    if(s.streaming()&&!sp->enc){
      SbcSettings c;c.bitpool=s.sbc.bitpool();c.joint=s.sbc.mode==0x01;c.loudness=s.sbc.alloc==0x01;
      sp->enc=std::make_unique<SbcEncoder>(c);
      sp->poolTop=c.bitpool;sp->poolLow=std::max(s.sbc.minBitpool,std::min(c.bitpool,PoolFloor));sp->cutAt=sp->calmSince=now();
      // a speaker back again starts where its link last settled (not at the top, dropping its way down)
      {auto at=poolSettled.find(sp->address);if(at!=poolSettled.end())sp->enc->setBitpool(std::clamp(at->second,sp->poolLow,sp->poolTop));}
      framePackets(sp);
      if(sp->led)leadFails[sp->address]=0;
      std::fprintf(stderr,"Bluetooth: playing to %s (speaker %d of %d): SBC %s, bitpool %d, %d frames a packet; %s\n",sp->address.c_str(),sp->reader+1,int(spks.size()),
                   c.joint?"joint stereo":"stereo",c.bitpool,sp->fpp,roleOf(sp->peer));
    }
    bluetoothAudio().take(s.streaming(),sp->reader);
    if(!s.streaming()&&sp->enc)sp->enc->reset();
    if(s.streaming())audioFailure.clear();
  }
  // ---- the pace of a link. A TWS pair's link at times carries less than the stream (measured with two SoundMate
  // pairs: about 42 packets a second where the music makes 49), and no queue is long enough for that: it fills, then
  // drops. So a speaker whose queue fills past half (or that dropped a packet) gets a lower bitpool, 4 at a time,
  // a second apart, down to PoolFloor: fewer, shorter frames. After 30 s with its queue near empty it gets 2 back,
  // up to what was agreed (a step it cannot hold makes the next wait longer). Every SBC frame names its bitpool, so the speaker follows without being asked.
  static constexpr int PoolFloor=24;   // 168 kbit/s in joint stereo at 44.1 kHz
  // A step back up that the link could not hold doubles the wait for the next (30 s, up to 5 minutes); one held for
  // its wait brings it back to 30 s. Each speaker's last bitpool is kept for when it comes back.
  std::map<std::string,int> poolSettled;
  void framePackets(Speaker *sp){
    sp->fpp=a2dp::framesPerPacket(sp->mtu,sp->enc->frameBytes());
    sp->frames.resize(size_t(sp->fpp*sp->enc->frameBytes()));sp->packet.resize(13+sp->frames.size());
  }
  void pace(Speaker *sp,bool dropped){
    int room=-1;
    if(sp->sndbuf<=0||ioctl(sp->media,TIOCOUTQ,&room)<0)room=-1;
    const double fill=room<0?0.:1.-double(room)/double(sp->sndbuf),t=now();
    const int pool=sp->enc->settings().bitpool;
    if(dropped||fill>0.5){
      sp->calmSince=t;
      if(sp->raisedAt>=0&&t-sp->raisedAt<sp->calmWait)sp->calmWait=std::min(sp->calmWait*2,300.);
      sp->raisedAt=-1;
      if(pool>sp->poolLow&&t>=sp->cutAt){
        sp->enc->setBitpool(std::max(sp->poolLow,pool-4));framePackets(sp);sp->cutAt=t+1;poolSettled[sp->address]=sp->enc->settings().bitpool;
        std::fprintf(stderr,"Bluetooth: speaker %d (%s) falls behind: bitpool %d, %d frames a packet\n",sp->reader+1,sp->address.c_str(),
                     sp->enc->settings().bitpool,sp->fpp);
      }
    }else if(fill>0.15)sp->calmSince=t;
    else if(pool<sp->poolTop&&t-sp->calmSince>=sp->calmWait){
      if(sp->raisedAt>=0)sp->calmWait=30;   // the last step up held
      sp->enc->setBitpool(std::min(sp->poolTop,pool+2));framePackets(sp);sp->calmSince=sp->raisedAt=t;poolSettled[sp->address]=sp->enc->settings().bitpool;
      std::fprintf(stderr,"Bluetooth: speaker %d (%s) keeps up: bitpool %d\n",sp->reader+1,sp->address.c_str(),sp->enc->settings().bitpool);
    }
  }
  // The output on its way to every speaker playing: whole packets as they fill (never more than a quarter second
  // behind). Packets the radio cannot take at once are dropped, not delayed; every 30 s a speaker that lost some says so.
  void pump(){
    auto &a=bluetoothAudio();
    std::vector<Speaker*> now_;for(auto &x:spks)now_.push_back(x.get());
    for(Speaker *sp:now_){
      if(!held(sp)||!sp->enc||!sp->src.streaming()||sp->media<0)continue;
      const int rd=sp->reader;
      if(a.available(rd)>BluetoothAudio::Rate/4)a.skip(a.available(rd)-BluetoothAudio::Rate/20,rd);
      const int need=sp->fpp*SbcSamples,fb=sp->enc->frameBytes();
      float pcm[15*SbcSamples*2];
      bool gone=false;const uint32_t droppedBefore=sp->dropped;
      while(!gone&&a.available(rd)>=need){
        a.pop(pcm,need,rd);
        for(int f=0;f<sp->fpp;f++)sp->enc->encode(pcm+f*SbcSamples*2,sp->frames.data()+f*fb);
        const size_t n=sp->rtp.pack(sp->packet.data(),sp->frames.data(),sp->fpp,fb,SbcSamples);
        if(::send(sp->media,sp->packet.data(),n,MSG_DONTWAIT)<0){
          if(errno==EAGAIN||errno==EWOULDBLOCK||errno==ENOBUFS)sp->dropped++;
          else{std::fprintf(stderr,"Bluetooth: the speaker %s: media channel closed (%d)\n",sp->address.c_str(),errno);dropSpeaker(sp,10);gone=true;}
        }else sp->sent++;
      }
      if(gone)continue;
      pace(sp,sp->dropped!=droppedBefore);
      const double t=now();
      if(t>=sp->shownAt){
        if(sp->dropped!=sp->droppedShown)std::fprintf(stderr,"Bluetooth: speaker %d (%s): %u of %u packets dropped so far (%d playing)\n",sp->reader+1,sp->address.c_str(),
                                                      sp->dropped,sp->sent+sp->dropped,int(spks.size()));
        sp->droppedShown=sp->dropped;sp->shownAt=t+30;
      }
    }
  }
  void acceptSpeaker(){
    SockaddrL2 peer{};socklen_t len=sizeof peer;
    int fd=::accept4(avdtpListener,reinterpret_cast<sockaddr*>(&peer),&len,SOCK_CLOEXEC|SOCK_NONBLOCK);if(fd<0)return;
    const auto address=addressText(peer.address);std::vector<std::string> wanted;{std::lock_guard<std::mutex> l(mutex);wanted=speakersWanted;}
    if(Speaker *sp=speakerAt(address)){
      if(sp->sig>=0&&!sp->sigConnecting&&sp->media<0){sp->media=fd;sp->mediaConnecting=false;mediaUp(sp);return;}   // its media channel
      dropSpeaker(sp,0);   // (it starts again, from its side)
    }
    if(std::find(wanted.begin(),wanted.end(),address)==wanted.end()){close(fd);return;}   // only the speakers chosen
    Speaker *sp=newSpeaker(address);if(!sp){close(fd);return;}
    sp->sig=fd;   // it connected to the Brick: it asks, the Brick answers
    std::fprintf(stderr,"Bluetooth: the speaker %s connected to the Brick\n",address.c_str());
  }
  void sdpReadable(int fd){
    uint8_t b[512];ssize_t n=recv(fd,b,sizeof b,MSG_DONTWAIT);
    if(n<0&&(errno==EAGAIN||errno==EWOULDBLOCK))return;
    if(n<=0){close(fd);sdpConns.erase(std::remove(sdpConns.begin(),sdpConns.end(),fd),sdpConns.end());return;}
    auto r=a2dp::sdpAnswer(b,size_t(n),name);
    if(!r.empty()&&::send(fd,r.data(),r.size(),MSG_DONTWAIT)<0){}
  }
  bool wantOnNow(){std::lock_guard<std::mutex> l(mutex);return wantOn;}
  void shutdown(){
    dropSpeakers();
    for(int fd:sdpConns)close(fd);
    sdpConns.clear();
    if(avdtpListener>=0){close(avdtpListener);avdtpListener=-1;}
    if(sdpListener>=0){close(sdpListener);sdpListener=-1;}
    for(auto &c:conns){letGo(*c);if(c->fd>=0)close(c->fd);}
    conns.clear();
    if(listener>=0){close(listener);listener=-1;}
    if(control>=0){command(mgmt::RemoveAdvertising,{0},nullptr,1);command(mgmt::SetPowered,{0},nullptr,1);close(control);control=-1;}
    if(loader>0){
      kill(loader,SIGTERM);int st;double until=now()+1;
      while(waitpid(loader,&st,WNOHANG)==0&&now()<until)std::this_thread::sleep_for(std::chrono::milliseconds(20));
      if(waitpid(loader,&st,WNOHANG)==0){kill(loader,SIGKILL);waitpid(loader,&st,0);}
      loader=-1;
    }
    stopStrayLoaders();
    auto rfkill=rfkillState();if(!rfkill.empty())writeText(rfkill,"0");
    discovering=false;seen.clear();ticks.clear();clockFrom=nullptr;port.clockBpm=0;port.connected=false;
    power=BluetoothStatus::Power::Off;
  }
  // ---- connections
  Conn *find(const std::string &address){for(auto &c:conns)if(c->address==address)return c.get();return nullptr;}
  void attach(Conn &c,ble::Link::Role role){
    int fd=c.fd;
    c.link=std::make_unique<ble::Link>(role,name,[fd](const std::vector<uint8_t> &pdu){if(::send(fd,pdu.data(),pdu.size(),MSG_DONTWAIT)<0){}});
    Conn *self=&c;
    c.link->midi=[this,self](const uint8_t *p,size_t n){self->parser.packet(p,n,[&](const ble::Message &m){message(*self,m);});};
    if(role==ble::Link::Role::Central)c.link->start();
  }
  void connectTo(const std::string &address,uint8_t type){
    if(power!=BluetoothStatus::Power::On||find(address))return;
    uint8_t peer[6];if(!parseAddress(address,peer))return;
    if(discovering){command(mgmt::StopDiscovery,{discoveryType},nullptr,1);discovering=false;}
    int fd=socket(AfBluetooth,SOCK_SEQPACKET|SOCK_CLOEXEC|SOCK_NONBLOCK,ProtoL2cap);if(fd<0)return;
    SockaddrL2 local{};local.family=AfBluetooth;local.cid=CidAtt;local.addressType=1;
    SockaddrL2 remote{};remote.family=AfBluetooth;remote.cid=CidAtt;remote.addressType=type;std::memcpy(remote.address,peer,6);
    if(bind(fd,reinterpret_cast<sockaddr*>(&local),sizeof local)||(::connect(fd,reinterpret_cast<sockaddr*>(&remote),sizeof remote)&&errno!=EINPROGRESS)){close(fd);return;}
    auto c=std::make_unique<Conn>();c->fd=fd;c->address=address;c->type=type;c->central=true;c->connecting=true;c->deadline=now()+12;
    for(auto &s:seen)if(s.device.address==address)c->name=s.device.name;
    conns.push_back(std::move(c));
  }
  void letGo(Conn &c){   // a device gone with keys or the pedal down: nothing of it stays held
    if(!c.played)return;
    c.played=false;
    for(int k=0;k<16;k++)for(int cc:{64,123}){MidiEvent e;e.length=3;e.bytes[0]=uint8_t(0xb0|k);e.bytes[1]=uint8_t(cc);e.bytes[2]=0;e.milliseconds=nowMs();port.in.push(e);}
  }
  void drop(Conn *c){
    letGo(*c);
    if(clockFrom==c){clockFrom=nullptr;ticks.clear();port.clockBpm=0;}
    close(c->fd);conns.erase(std::remove_if(conns.begin(),conns.end(),[&](const std::unique_ptr<Conn> &x){return x.get()==c;}),conns.end());
  }
  void accept(){
    SockaddrL2 peer{};socklen_t len=sizeof peer;
    int fd=::accept4(listener,reinterpret_cast<sockaddr*>(&peer),&len,SOCK_CLOEXEC|SOCK_NONBLOCK);if(fd<0)return;
    auto c=std::make_unique<Conn>();c->fd=fd;c->address=addressText(peer.address);c->type=peer.addressType;
    if(auto old=find(c->address))drop(old);
    attach(*c,ble::Link::Role::Peripheral);c->link->askName();conns.push_back(std::move(c));
    std::fprintf(stderr,"Bluetooth: %s connected to the Brick\n",conns.back()->address.c_str());
  }
  void message(Conn &c,const ble::Message &m){
    if(m.bytes.empty()||c.repeats.again(m))return;
    uint8_t s=m.bytes[0];
    if(c.lastStamp<0)c.stamp=0;else c.stamp+=double((m.timestamp-c.lastStamp)&0x1fff);
    c.lastStamp=m.timestamp;
    if(s==0xf8){
      double t=now();
      if(clockFrom!=&c||t-lastTick>.5){ticks.clear();clockFrom=&c;}
      lastTick=t;ticks.push_back(c.stamp);if(ticks.size()>49)ticks.pop_front();
      double span=ticks.back()-ticks.front();
      if(ticks.size()>=13&&span>0)port.clockBpm=float(60000.*double(ticks.size()-1)/(24*span));
      return;
    }
    if(s==0xfa||s==0xfb){port.starts.fetch_add(1);return;}
    if(s==0xfc){port.stops.fetch_add(1);return;}
    if(s<0x80||s>=0xf0||m.bytes.size()>3)return;
    MidiEvent e;e.length=uint8_t(m.bytes.size());std::memcpy(e.bytes,m.bytes.data(),e.length);e.milliseconds=nowMs();port.in.push(e);c.played=true;
  }
  void readable(Conn &c){
    uint8_t b[1024];
    for(;;){
      ssize_t n=recv(c.fd,b,sizeof b,MSG_DONTWAIT);
      if(n<0&&(errno==EAGAIN||errno==EWOULDBLOCK))return;
      if(n<=0){std::fprintf(stderr,"Bluetooth: %s disconnected\n",c.address.c_str());drop(&c);return;}
      c.link->receive(b,size_t(n));
    }
  }
  void tend(Conn &c){
    if(!c.link)return;
    if(c.link->state==ble::Link::State::NeedsSecurity){
      if(c.securityRaised){std::fprintf(stderr,"Bluetooth: %s refused MIDI after pairing\n",c.address.c_str());drop(&c);return;}
      BtSecurityLevel level{2,0};setsockopt(c.fd,SolBluetooth,BtSecurity,&level,sizeof level);
      c.securityRaised=true;c.securityAt=now()+2;c.link->state=ble::Link::State::Discovering;return;
    }
    if(c.securityAt>0&&now()>=c.securityAt){c.securityAt=0;c.link->start();return;}
    if(c.link->state==ble::Link::State::NoMidi){std::fprintf(stderr,"Bluetooth: %s has no MIDI\n",c.address.c_str());drop(&c);}
  }
  // ---- status
  void publish(){
    BluetoothStatus s;s.power=power;s.failure=failure;s.scanning=discovering;s.audioFailure=audioFailure;
    std::string sig=std::to_string(int(power))+failure+(discovering?"s":"")+audioFailure;
    auto speakerOf=[&](BleDevice &d){
      const Speaker *sp=speakerAt(d.address);if(!sp)return;
      d.audio=true;d.streaming=sp->src.streaming();d.speaker=sp->reader;d.channels=d.streaming?(sp->src.sbc.mode==0x08?1:2):0;d.connected=sp->sig>=0&&!sp->sigConnecting&&sp->src.state>=a2dp::Source::State::Open;d.connecting=!d.connected;
      if(d.name.empty())d.name=sp->name;
    };
    // the paired devices first (the speakers, then the controller), there or not, by the names they were last heard by;
    // then whatever the search hears
    readNames();
    std::vector<std::string> wantedNow;std::string controller;uint8_t controllerType=1;
    {std::lock_guard<std::mutex> l(mutex);wantedNow=speakersWanted;controller=remembered;controllerType=rememberedType;}
    auto listed=[&](const std::string &a){return std::any_of(s.found.begin(),s.found.end(),[&](const BleDevice &d){return d.address==a;});};
    auto add=[&](BleDevice d){
      if(d.audio||speakerAt(d.address)){d.connected=d.connecting=false;speakerOf(d);}
      else{auto c=find(d.address);d.connected=c&&c->central&&!c->connecting;d.connecting=c&&c->central&&c->connecting;}
      if(d.name.empty())if(auto k=knownNames.find(d.address);k!=knownNames.end())d.name=k->second;
      s.found.push_back(d);sig+=d.address+d.name+(d.known?"k":"")+(d.connected?"c":d.connecting?"o":"")+(d.streaming?"p":"");
    };
    auto pairedOne=[&](const std::string &a,uint8_t type,bool audio){
      if(a.empty()||listed(a))return;
      BleDevice d;d.address=a;d.addressType=type;d.audio=audio;
      for(auto &x:seen)if(x.device.address==a){d=x.device;d.addressType=type;break;}
      d.audio=d.audio||audio;d.known=true;add(d);
    };
    for(auto &a:wantedNow)pairedOne(a,0,true);
    {auto k=readKeys();for(size_t at=0;at+25<=k.size();at+=25)pairedOne(addressText(k.data()+at),0,true);}   // every speaker paired, chosen or not
    pairedOne(controller,controllerType,false);
    for(auto &x:seen)if(!listed(x.device.address))add(x.device);
    for(auto &sp:spks)if(!listed(sp->address)){BleDevice d;d.address=sp->address;d.addressType=0;add(d);}
    for(auto &c:conns){
      if(c->connecting)continue;
      bool ready=c->link&&c->link->canSendMidi();
      std::string shown=!c->name.empty()?c->name:c->link?c->link->peerName:"";
      s.links.push_back({shown,c->address,c->central,ready});sig+=c->address+shown+(c->central?"C":"P")+(ready?"r":"");
      if(c->central&&std::none_of(s.found.begin(),s.found.end(),[&](const BleDevice &d){return d.address==c->address;}))
        s.found.push_back({c->name,c->address,c->type,-127,true,false});
    }
    if(sig!=signature){signature=sig;serial++;}
    s.serial=serial;
    std::lock_guard<std::mutex> l(mutex);shown=s;
  }
  int startFailures=0;double retryAt=0;
  void run(){
    if(pipe2(wake,O_CLOEXEC|O_NONBLOCK)){wake[0]=wake[1]=-1;}
    std::vector<ble::Packer> packers;
    while(alive){
      bool on;uint8_t scanWanted;uint64_t enabled;std::vector<std::pair<std::string,uint8_t>> toConnect;std::vector<std::string> toDrop;std::string again;std::vector<std::string> speakers;
      {std::lock_guard<std::mutex> l(mutex);on=wantOn;scanWanted=wantScan;enabled=enableSerial;toConnect.swap(connects);toDrop.swap(disconnects);again=remembered;speakers=speakersWanted;}
      // A start that failed is tried again while Bluetooth is meant to be on (backing off to every
      // 30 s), and at once when it is switched off and on.
      if(!on&&power!=BluetoothStatus::Power::Off){if(power!=BluetoothStatus::Power::Failed)shutdown();power=BluetoothStatus::Power::Off;startFailures=0;}
      if(on&&power==BluetoothStatus::Power::Failed&&(enabled!=attempted||now()>=retryAt))power=BluetoothStatus::Power::Off;
      if(on&&power==BluetoothStatus::Power::Off){
        attempted=enabled;powerUp();
        if(power==BluetoothStatus::Power::Failed){startFailures++;retryAt=now()+std::min(30,5*startFailures);}else startFailures=0;
      }
      const double t=now();
      if(power==BluetoothStatus::Power::On){
        if(loader>0){int st;if(waitpid(loader,&st,WNOHANG)==loader){loader=-1;fail("BLUETOOTH STOPPED");continue;}}
        for(auto &a:toDrop){if(auto c=find(a))drop(c);if(auto sp=speakerAt(a))dropSpeaker(sp,0);}
        for(auto &[a,type]:toConnect){if(type==0)connectSpeaker(a);else connectTo(a,type);}
        // the speakers connect when chosen (ENTER on the page), never by themselves: a chosen one is called once
        for(size_t k=0;k<spks.size();)if(std::find(speakers.begin(),speakers.end(),spks[k]->address)==speakers.end())dropSpeaker(spks[k].get(),0);else k++;
        pageNow.clear();
        for(size_t k=0;k<spks.size();){
          Speaker *sp=spks[k].get();
          if(!sp->src.streaming()&&sp->src.state<a2dp::Source::State::Open&&t>sp->deadline){
            audioFailure=sp->sigConnecting?"SPEAKER NOT REACHED":"THE SPEAKER DID NOT ANSWER";std::fprintf(stderr,"Bluetooth: the speaker %s: %s\n",sp->address.c_str(),audioFailure.c_str());dropSpeaker(sp,15);
          }else k++;
        }
        bool rememberedHere=!again.empty()&&find(again);
        const bool wanted=scanWanted!=0;   // only SEARCH looks: nothing is scanned for by itself (the remembered controller included)
        const bool paging=std::any_of(spks.begin(),spks.end(),[](const std::unique_ptr<Speaker> &x){return x->sigConnecting||x->mediaConnecting||(x->src.state>a2dp::Source::State::Idle&&x->src.state<a2dp::Source::State::Open);});
        if(wanted&&!discovering&&t>=discoveryAt&&!paging&&std::none_of(conns.begin(),conns.end(),[](const std::unique_ptr<Conn> &c){return c->connecting;})){
          // MIDI alone (LE), or speakers alone (BR/EDR inquiry, which breaks up the sound of one playing): never more than asked
          discoveryType=scanWanted;
          const int started=command(mgmt::StartDiscovery,{discoveryType},nullptr,1);
          if(started==0)discovering=true;else discoveryAt=t+2;
          if(discoveryType!=lastLooked||started!=lastLookStatus){std::fprintf(stderr,"Bluetooth: looking for %s: %d\n",discoveryType==Bluetooth::LookMidi?"MIDI":discoveryType==Bluetooth::LookSpeakers?"speakers":"speakers and MIDI",started);lastLooked=discoveryType;lastLookStatus=started;}
        }
        if(discovering&&scanWanted!=discoveryType){command(mgmt::StopDiscovery,{discoveryType},nullptr,1);discovering=false;}
        // The remembered controller is seen: connect to it again.
        if(!again.empty()&&!rememberedHere)for(auto &s:seen)if(s.device.address==again&&t-s.at<10){connectTo(again,s.device.addressType);break;}
        seen.erase(std::remove_if(seen.begin(),seen.end(),[&](const Seen &s){return t-s.at>30&&!find(s.device.address);}),seen.end());
      }
      std::vector<pollfd> fds;fds.push_back({wake[0],POLLIN,0});
      if(control>=0)fds.push_back({control,POLLIN,0});
      if(listener>=0)fds.push_back({listener,POLLIN,0});
      // the speaker's channels, the speaker listeners, the SDP connections (after the MIDI connections)
      std::vector<Conn*> polled;
      for(auto &c:conns){fds.push_back({c->fd,short(c->connecting?POLLOUT:POLLIN),0});polled.push_back(c.get());}
      const size_t extra=fds.size();
      struct Polled { Speaker *sp; int sig, media; bool sigConnecting, mediaConnecting; };
      std::vector<Polled> speakerFds;
      for(auto &x:spks){
        speakerFds.push_back({x.get(),x->sig,x->media,x->sigConnecting,x->mediaConnecting});
        fds.push_back({x->sig,short(x->sigConnecting?POLLOUT:POLLIN),0});
        fds.push_back({x->media,short(x->mediaConnecting?POLLOUT:0),0});
      }
      fds.push_back({avdtpListener,POLLIN,0});fds.push_back({sdpListener,POLLIN,0});
      const std::vector<int> sdpNow=sdpConns;for(int fd:sdpNow)fds.push_back({fd,POLLIN,0});
      bool live=port.connected.load(),playing=anyStreaming();
      if(poll(fds.data(),fds.size(),live?2:playing?5:50)>0){
        size_t i=0;
        if(fds[i].revents){char drain[64];while(read(wake[0],drain,sizeof drain)>0){}}
        i++;
        if(control>=0){if(fds[i].revents&POLLIN){uint8_t b[1024];ssize_t n;while((n=read(control,b,sizeof b))>=6)managementEvent(b,size_t(n));}i++;}
        if(listener>=0){if(fds[i].revents&POLLIN)accept();i++;}
        for(size_t k=0;k<polled.size();k++,i++){
          Conn *c=polled[k];if(!fds[i].revents||std::none_of(conns.begin(),conns.end(),[&](const std::unique_ptr<Conn> &x){return x.get()==c;}))continue;
          if(c->connecting){
            int err=0;socklen_t len=sizeof err;getsockopt(c->fd,SOL_SOCKET,SO_ERROR,&err,&len);
            if(err||(fds[i].revents&(POLLERR|POLLHUP))){std::fprintf(stderr,"Bluetooth: connecting to %s failed (%d)\n",c->address.c_str(),err);drop(c);continue;}
            c->connecting=false;attach(*c,ble::Link::Role::Central);readvertise();
            std::fprintf(stderr,"Bluetooth: connected to %s\n",c->address.c_str());continue;
          }
          readable(*c);
        }
        size_t e=extra;
        for(auto &q:speakerFds){
          Speaker *sp=q.sp;
          if(q.sig>=0&&fds[e].revents&&held(sp)&&sp->sig==q.sig){
            if(q.sigConnecting){
              int err=0;socklen_t len=sizeof err;getsockopt(q.sig,SOL_SOCKET,SO_ERROR,&err,&len);
              if(err||(fds[e].revents&(POLLERR|POLLHUP))){if(audioFailure.empty())audioFailure="SPEAKER NOT REACHED";std::fprintf(stderr,"Bluetooth: the speaker %s: not reached (%d)\n",sp->address.c_str(),err);dropSpeaker(sp,15);}
              else{sp->sigConnecting=false;sp->deadline=now()+15;sp->src.start();std::fprintf(stderr,"Bluetooth: the speaker %s answered\n",sp->address.c_str());}
            }else speakerReadable(sp);
          }
          e++;
          if(q.media>=0&&fds[e].revents&&held(sp)&&sp->media==q.media){
            if(q.mediaConnecting){
              int err=0;socklen_t len=sizeof err;getsockopt(q.media,SOL_SOCKET,SO_ERROR,&err,&len);
              if(err||(fds[e].revents&(POLLERR|POLLHUP))){audioFailure="SPEAKER MEDIA REFUSED";dropSpeaker(sp,15);}
              else{sp->mediaConnecting=false;mediaUp(sp);}
            }else if(fds[e].revents&(POLLERR|POLLHUP)){std::fprintf(stderr,"Bluetooth: the speaker %s: media channel closed\n",sp->address.c_str());dropSpeaker(sp,10);}
          }
          e++;
        }
        if(avdtpListener>=0&&(fds[e].revents&POLLIN))acceptSpeaker();
        e++;
        if(sdpListener>=0&&(fds[e].revents&POLLIN)){
          SockaddrL2 peer{};socklen_t len=sizeof peer;int fd=::accept4(sdpListener,reinterpret_cast<sockaddr*>(&peer),&len,SOCK_CLOEXEC|SOCK_NONBLOCK);
          if(fd>=0){if(sdpConns.size()<4)sdpConns.push_back(fd);else close(fd);}
        }
        e++;
        for(size_t k=0;k<sdpNow.size();k++,e++)if(fds[e].revents)sdpReadable(sdpNow[k]);
      }
      pump();
      for(size_t k=0;k<conns.size();){
        Conn *c=conns[k].get();size_t before=conns.size();
        if(c->connecting&&now()>c->deadline){std::fprintf(stderr,"Bluetooth: %s did not answer\n",c->address.c_str());drop(c);}
        else tend(*c);
        if(conns.size()==before)k++;
      }
      // MIDI out: every message to every connection that takes MIDI.
      packers.resize(conns.size());
      for(size_t k=0;k<conns.size();k++){packers[k]=ble::Packer{};packers[k].limit=conns[k]->link?std::min<size_t>(conns[k]->link->payloadLimit(),120):20;}
      MidiEvent e;
      while(port.out.pop(e))for(size_t k=0;k<conns.size();k++)if(conns[k]->link&&conns[k]->link->canSendMidi())packers[k].add(e.bytes,e.length,e.milliseconds);
      for(size_t k=0;k<conns.size();k++)for(auto &packet:packers[k].take())conns[k]->link->sendMidi(packet);
      port.connected=std::any_of(conns.begin(),conns.end(),[](const std::unique_ptr<Conn> &c){return c->link&&c->link->canSendMidi();});
      if(!ticks.empty()&&now()-lastTick>.5){ticks.clear();clockFrom=nullptr;port.clockBpm=0;}
      publish();
    }
    shutdown();
    if(wake[0]>=0){close(wake[0]);close(wake[1]);}
  }
#else
  void poke(){}
#endif
};

Bluetooth::Bluetooth(MidiPort &port,std::string assets,std::string name):impl(std::make_unique<Impl>(port,std::move(assets),std::move(name))){
#ifdef __linux__
  impl->thread=std::thread([this]{impl->run();});
#endif
}
Bluetooth::~Bluetooth(){
  impl->alive=false;impl->poke();
  if(impl->thread.joinable())impl->thread.join();
}
void Bluetooth::enable(bool on){
  {std::lock_guard<std::mutex> l(impl->mutex);if(on&&!impl->wantOn)impl->enableSerial++;impl->wantOn=on;}
  impl->poke();
}
void Bluetooth::scan(uint8_t what){{std::lock_guard<std::mutex> l(impl->mutex);impl->wantScan=what;}impl->poke();}
void Bluetooth::connect(const std::string &address,uint8_t type){
  {std::lock_guard<std::mutex> l(impl->mutex);impl->connects.push_back({address,type});
   if(type==0){auto &w=impl->speakersWanted;if(std::find(w.begin(),w.end(),address)==w.end()&&int(w.size())<BluetoothSpeakers)w.push_back(address);}
   else{impl->remembered=address;impl->rememberedType=type;}}
  impl->poke();
}
void Bluetooth::disconnect(const std::string &address){
  {std::lock_guard<std::mutex> l(impl->mutex);impl->disconnects.push_back(address);if(impl->remembered==address)impl->remembered.clear();auto &w=impl->speakersWanted;w.erase(std::remove(w.begin(),w.end(),address),w.end());}
  impl->poke();
}
void Bluetooth::rememberSpeakers(const std::vector<std::string> &addresses){
  {std::lock_guard<std::mutex> l(impl->mutex);impl->speakersWanted=addresses;if(int(addresses.size())>BluetoothSpeakers)impl->speakersWanted.resize(BluetoothSpeakers);}
  impl->poke();
}
void Bluetooth::keys(const std::string &path){std::lock_guard<std::mutex> l(impl->mutex);impl->keysPath=path;}
void Bluetooth::names(const std::string &path){std::lock_guard<std::mutex> l(impl->mutex);impl->namesPath=path;}
void Bluetooth::remember(const std::string &address,uint8_t type){
  {std::lock_guard<std::mutex> l(impl->mutex);impl->remembered=address;impl->rememberedType=type;}
  impl->poke();
}
BluetoothStatus Bluetooth::status()const{
  std::lock_guard<std::mutex> l(impl->mutex);
  auto s=impl->shown;
#ifndef __linux__
  if(impl->wantOn){s.power=BluetoothStatus::Power::Failed;s.failure="BLUETOOTH WORKS ON THE BRICK";s.serial=1;}
#endif
  return s;
}

} // namespace amalthea
