#include "bluetooth.hpp"
#include "ble_midi.hpp"
#include <algorithm>
#include <array>
#include <chrono>
#include <cstdio>
#include <cstring>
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
#include <sys/socket.h>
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
constexpr int AfBluetooth=31,ProtoL2cap=0,ProtoHci=1,SolBluetooth=274,BtSecurity=4;
constexpr uint16_t HciDevNone=0xffff,HciChannelControl=3,CidAtt=4;
struct SockaddrHci { uint16_t family, device, channel; };
struct SockaddrL2 { uint16_t family, psm; uint8_t address[6]; uint16_t cid; uint8_t addressType; };
struct BtSecurityLevel { uint8_t level, keySize; };
namespace mgmt { enum : uint16_t { ReadIndexList=0x0003,SetPowered=0x0005,SetConnectable=0x0007,SetBondable=0x0009,SetLe=0x000d,SetLocalName=0x000f,
  SetIoCapability=0x0018,PinCodeNegReply=0x0017,UserConfirmReply=0x001c,UserPasskeyNegReply=0x001f,StartDiscovery=0x0023,StopDiscovery=0x0024,
  SetBredr=0x002a,SetStaticAddress=0x002b,AddAdvertising=0x003e,RemoveAdvertising=0x003f,
  EvCommandComplete=0x0001,EvCommandStatus=0x0002,EvPinCodeRequest=0x000e,EvUserConfirmRequest=0x000f,EvUserPasskeyRequest=0x0010,
  EvDeviceFound=0x0012,EvDiscovering=0x0013 }; }
constexpr uint8_t DiscoverLe=0x06;   // public and random LE addresses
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
  bool wantOn=false,wantScan=false;uint64_t enableSerial=0;
  std::vector<std::pair<std::string,uint8_t>> connects;std::vector<std::string> disconnects;
  std::string remembered;uint8_t rememberedType=1;
  BluetoothStatus shown;
  std::atomic<bool> alive{true};
  std::thread thread;
  Impl(MidiPort &p,std::string a,std::string n):port(p),assets(std::move(a)),name(std::move(n)){}
#ifdef __linux__
  struct Conn {
    int fd=-1;std::string address,name;uint8_t type=1;bool central=false,connecting=false,securityRaised=false;
    double deadline=0,securityAt=0;std::unique_ptr<ble::Link> link;ble::Parser parser;
    int lastStamp=-1;double stamp=0;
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
        bool midi=ble::advertisesMidi(eir,eirLen);
        if(it==seen.end()&&!midi)return;   // (only MIDI devices are listed; a name may arrive in a later scan response)
        if(it==seen.end()){seen.push_back({});it=seen.end()-1;it->device.address=address;}
        it->device.addressType=p[6];it->device.rssi=int8_t(p[7]);it->at=now();
        auto advertised=ble::advertisedName(eir,eirLen);if(!advertised.empty())it->device.name=advertised;
        return;
      }
      case mgmt::EvDiscovering:
        if(len>=2&&!p[1]){discovering=false;discoveryAt=now()+(wantScanNow()?.5:20);}
        return;
      case mgmt::EvUserConfirmRequest:   // Just Works: the Brick has no keypad and no display for codes
        if(len>=7)send(mgmt::UserConfirmReply,std::vector<uint8_t>(p,p+7));
        return;
      case mgmt::EvUserPasskeyRequest:if(len>=7)send(mgmt::UserPasskeyNegReply,std::vector<uint8_t>(p,p+7));return;
      case mgmt::EvPinCodeRequest:if(len>=7)send(mgmt::PinCodeNegReply,std::vector<uint8_t>(p,p+7));return;
      default:return;
    }
  }
  bool wantScanNow(){std::lock_guard<std::mutex> l(mutex);return wantScan;}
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
      const char *path=loaderPath.c_str(),*source=firmware.c_str();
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
    // LE only, under a static address of its own: the loader draws a random public address at every
    // start, so without one a phone would meet a new Brick each time.
    int le=command(mgmt::SetLe,{1}),bredr=command(mgmt::SetBredr,{0});
    auto address=staticAddress();int fixed=command(mgmt::SetStaticAddress,std::vector<uint8_t>(address.begin(),address.end()));
    int io=command(mgmt::SetIoCapability,{3}),bond=command(mgmt::SetBondable,{1}),connectable=command(mgmt::SetConnectable,{1});
    std::vector<uint8_t> names(249+11,0);std::memcpy(names.data(),name.data(),std::min<size_t>(name.size(),248));
    std::memcpy(names.data()+249,name.data(),std::min<size_t>(name.size(),10));int named=command(mgmt::SetLocalName,names);
    std::fprintf(stderr,"Bluetooth setup: le %d bredr %d static %s %d io %d bondable %d connectable %d name %d\n",le,bredr,addressText(address.data()).c_str(),fixed,io,bond,connectable,named);
    if(command(mgmt::SetPowered,{1})!=0){fail("BLUETOOTH RADIO DID NOT POWER ON");return;}
    readvertise();
    if(advertised!=0)std::fprintf(stderr,"Bluetooth: advertising refused (%d)\n",advertised);
    listener=socket(AfBluetooth,SOCK_SEQPACKET|SOCK_CLOEXEC|SOCK_NONBLOCK,ProtoL2cap);
    SockaddrL2 l{};l.family=AfBluetooth;l.cid=CidAtt;l.addressType=1;
    if(listener<0||bind(listener,reinterpret_cast<sockaddr*>(&l),sizeof l)||listen(listener,4)){fail("BLUETOOTH MIDI UNAVAILABLE");return;}
    power=BluetoothStatus::Power::On;discovering=false;discoveryAt=0;
    std::fprintf(stderr,"Bluetooth on: hci%u, advertising %s\n",index,advertised==0?"MIDI":"refused");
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
  bool wantOnNow(){std::lock_guard<std::mutex> l(mutex);return wantOn;}
  void shutdown(){
    for(auto &c:conns)if(c->fd>=0)close(c->fd);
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
    if(discovering){command(mgmt::StopDiscovery,{DiscoverLe},nullptr,1);discovering=false;}
    int fd=socket(AfBluetooth,SOCK_SEQPACKET|SOCK_CLOEXEC|SOCK_NONBLOCK,ProtoL2cap);if(fd<0)return;
    SockaddrL2 local{};local.family=AfBluetooth;local.cid=CidAtt;local.addressType=1;
    SockaddrL2 remote{};remote.family=AfBluetooth;remote.cid=CidAtt;remote.addressType=type;std::memcpy(remote.address,peer,6);
    if(bind(fd,reinterpret_cast<sockaddr*>(&local),sizeof local)||(::connect(fd,reinterpret_cast<sockaddr*>(&remote),sizeof remote)&&errno!=EINPROGRESS)){close(fd);return;}
    auto c=std::make_unique<Conn>();c->fd=fd;c->address=address;c->type=type;c->central=true;c->connecting=true;c->deadline=now()+12;
    for(auto &s:seen)if(s.device.address==address)c->name=s.device.name;
    conns.push_back(std::move(c));
  }
  void drop(Conn *c){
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
    if(m.bytes.empty())return;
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
    MidiEvent e;e.length=uint8_t(m.bytes.size());std::memcpy(e.bytes,m.bytes.data(),e.length);e.milliseconds=nowMs();port.in.push(e);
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
    BluetoothStatus s;s.power=power;s.failure=failure;s.scanning=discovering;
    std::string sig=std::to_string(int(power))+failure+(discovering?"s":"");
    for(auto &x:seen){
      auto d=x.device;auto c=find(d.address);d.connected=c&&c->central&&!c->connecting;d.connecting=c&&c->central&&c->connecting;
      s.found.push_back(d);sig+=d.address+d.name+(d.connected?"c":d.connecting?"o":"");
    }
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
      bool on,scanWanted;uint64_t enabled;std::vector<std::pair<std::string,uint8_t>> toConnect;std::vector<std::string> toDrop;std::string again;
      {std::lock_guard<std::mutex> l(mutex);on=wantOn;scanWanted=wantScan;enabled=enableSerial;toConnect.swap(connects);toDrop.swap(disconnects);again=remembered;}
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
        for(auto &a:toDrop)if(auto c=find(a))drop(c);
        for(auto &[a,type]:toConnect)connectTo(a,type);
        bool rememberedHere=!again.empty()&&find(again);
        bool wanted=scanWanted||(!again.empty()&&!rememberedHere);
        if(wanted&&!discovering&&t>=discoveryAt&&std::none_of(conns.begin(),conns.end(),[](const std::unique_ptr<Conn> &c){return c->connecting;})){
          if(command(mgmt::StartDiscovery,{DiscoverLe},nullptr,1)==0)discovering=true;else discoveryAt=t+2;
        }
        if(!wanted&&discovering){command(mgmt::StopDiscovery,{DiscoverLe},nullptr,1);discovering=false;}
        // The remembered controller is seen: connect to it again.
        if(!again.empty()&&!rememberedHere)for(auto &s:seen)if(s.device.address==again&&t-s.at<10){connectTo(again,s.device.addressType);break;}
        seen.erase(std::remove_if(seen.begin(),seen.end(),[&](const Seen &s){return t-s.at>30&&!find(s.device.address);}),seen.end());
      }
      std::vector<pollfd> fds;fds.push_back({wake[0],POLLIN,0});
      if(control>=0)fds.push_back({control,POLLIN,0});
      if(listener>=0)fds.push_back({listener,POLLIN,0});
      std::vector<Conn*> polled;
      for(auto &c:conns){fds.push_back({c->fd,short(c->connecting?POLLOUT:POLLIN),0});polled.push_back(c.get());}
      bool live=port.connected.load();
      if(poll(fds.data(),fds.size(),live?2:50)>0){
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
      }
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
void Bluetooth::scan(bool on){{std::lock_guard<std::mutex> l(impl->mutex);impl->wantScan=on;}impl->poke();}
void Bluetooth::connect(const std::string &address,uint8_t type){
  {std::lock_guard<std::mutex> l(impl->mutex);impl->connects.push_back({address,type});impl->remembered=address;impl->rememberedType=type;}
  impl->poke();
}
void Bluetooth::disconnect(const std::string &address){
  {std::lock_guard<std::mutex> l(impl->mutex);impl->disconnects.push_back(address);if(impl->remembered==address)impl->remembered.clear();}
  impl->poke();
}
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
