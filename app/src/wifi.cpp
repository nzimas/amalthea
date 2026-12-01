#include "wifi.hpp"
#include <algorithm>
#include <cctype>
#include <cerrno>
#include <chrono>
#include <cstdio>
#include <cstring>
#include <map>
#include <mutex>
#include <thread>
#ifdef __linux__
#include <arpa/inet.h>
#include <dirent.h>
#include <fcntl.h>
#include <net/if.h>
#include <net/route.h>
#include <netinet/in.h>
#include <poll.h>
#include <sched.h>
#include <signal.h>
#include <sys/ioctl.h>
#include <sys/mount.h>
#include <sys/prctl.h>
#include <sys/socket.h>
#include <sys/stat.h>
#include <sys/syscall.h>
#include <sys/un.h>
#include <sys/wait.h>
#include <unistd.h>
#include <vector>
extern char **environ;
#endif
// Helpers start with vfork(): the child borrows the app's memory until it execs or exits. fork()
// would copy the app's mappings, and the Brick's kernel (4.9, heuristic overcommit) refuses that as
// soon as one committed mapping (the heap, ~410 MB with every appliance loaded) is larger than the
// memory free at that moment: Wi-Fi and Bluetooth then never start. Children only make system calls.
#if defined(__linux__)
#define AMALTHEA_SPAWN vfork
#else
#define AMALTHEA_SPAWN fork
#endif
namespace amalthea {
namespace wifi {
std::string unescape(const std::string &s){
  std::string out;
  for(size_t i=0;i<s.size();i++){
    if(s[i]!='\\'||i+1>=s.size()){out+=s[i];continue;}
    char c=s[++i];
    if(c=='x'&&i+2<s.size()&&std::isxdigit(uint8_t(s[i+1]))&&std::isxdigit(uint8_t(s[i+2]))){out+=char(std::stoi(s.substr(i+1,2),nullptr,16));i+=2;}
    else if(c=='n')out+='\n';else if(c=='r')out+='\r';else if(c=='t')out+='\t';else if(c=='e')out+='\033';
    else out+=c;   // \\ \" and anything else: the character itself
  }
  return out;
}
std::string hex(const std::string &s){static const char d[]="0123456789abcdef";std::string o;for(uint8_t c:s){o+=d[c>>4];o+=d[c&15];}return o;}
std::string unhex(const std::string &s){
  if(s.size()%2)return {};std::string o;
  for(size_t i=0;i<s.size();i+=2){if(!std::isxdigit(uint8_t(s[i]))||!std::isxdigit(uint8_t(s[i+1])))return {};o+=char(std::stoi(s.substr(i,2),nullptr,16));}
  return o;
}
std::vector<WifiNetwork> parseScan(const std::string &text){
  std::map<std::string,WifiNetwork> best;size_t at=0;
  while(at<text.size()){
    size_t end=text.find('\n',at);if(end==std::string::npos)end=text.size();
    std::string line=text.substr(at,end-at);at=end+1;
    std::vector<std::string> f;size_t p=0;
    for(int k=0;k<4;k++){size_t tab=line.find('\t',p);if(tab==std::string::npos)break;f.push_back(line.substr(p,tab-p));p=tab+1;}
    if(f.size()<4||f[0].size()!=17)continue;   // the header, or a malformed line
    WifiNetwork n;n.ssid=unescape(line.substr(p));
    if(n.ssid.empty()||n.ssid.find('\0')!=std::string::npos)continue;   // hidden
    n.signal=std::atoi(f[2].c_str());
    const auto &flags=f[3];
    n.secured=flags.find("WPA")!=std::string::npos||flags.find("RSN")!=std::string::npos||flags.find("WEP")!=std::string::npos||flags.find("SAE")!=std::string::npos;
    bool psk=flags.find("PSK")!=std::string::npos;
    n.supported=!n.secured||psk;   // WEP, enterprise and WPA3-only are not offered
    auto it=best.find(n.ssid);
    if(it==best.end()||(n.supported&&!it->second.supported)||(n.supported==it->second.supported&&n.signal>it->second.signal))best[n.ssid]=n;
  }
  std::vector<WifiNetwork> out;for(auto &e:best)out.push_back(e.second);
  std::stable_sort(out.begin(),out.end(),[](const WifiNetwork &a,const WifiNetwork &b){return a.signal>b.signal;});
  return out;
}
bool validPassphrase(const std::string &p){
  if(p.empty())return true;
  if(p.size()<8||p.size()>63)return false;
  for(uint8_t c:p)if(c<32||c>126)return false;
  return true;
}
std::string dotted(uint32_t a){char s[16];std::snprintf(s,sizeof s,"%u.%u.%u.%u",a>>24,(a>>16)&255,(a>>8)&255,a&255);return s;}
namespace {
void put32(std::vector<uint8_t> &b,size_t at,uint32_t v){b[at]=uint8_t(v>>24);b[at+1]=uint8_t(v>>16);b[at+2]=uint8_t(v>>8);b[at+3]=uint8_t(v);}
uint32_t get32(const uint8_t *p){return uint32_t(p[0])<<24|uint32_t(p[1])<<16|uint32_t(p[2])<<8|p[3];}
}
// type 1 DISCOVER, 3 REQUEST. `requested`/`server`: SELECTING (from an OFFER); `client`: our address
// when renewing (then no requested address or server). Always asks for broadcast replies: the
// socket that waits for them has no address yet.
std::vector<uint8_t> dhcpPacket(int type,uint32_t xid,const uint8_t mac[6],uint32_t requested,uint32_t server,uint32_t client){
  std::vector<uint8_t> b(240,0);
  b[0]=1;b[1]=1;b[2]=6;put32(b,4,xid);b[10]=0x80;   // BOOTREQUEST, Ethernet, broadcast flag
  put32(b,12,client);std::memcpy(&b[28],mac,6);
  b[236]=99;b[237]=130;b[238]=83;b[239]=99;          // magic cookie
  auto opt=[&](uint8_t code,std::initializer_list<uint8_t> v){b.push_back(code);b.push_back(uint8_t(v.size()));b.insert(b.end(),v);};
  opt(53,{uint8_t(type)});
  opt(61,{1,mac[0],mac[1],mac[2],mac[3],mac[4],mac[5]});
  if(requested)opt(50,{uint8_t(requested>>24),uint8_t(requested>>16),uint8_t(requested>>8),uint8_t(requested)});
  if(server)opt(54,{uint8_t(server>>24),uint8_t(server>>16),uint8_t(server>>8),uint8_t(server)});
  opt(12,{'A','M','A','L','T','H','E','A'});
  opt(55,{1,3,6,51,54,58});   // mask, router, DNS, lease, server, renewal
  b.push_back(255);
  while(b.size()<300)b.push_back(0);
  return b;
}
bool parseDhcp(const uint8_t *p,size_t n,uint32_t xid,const uint8_t mac[6],Lease &l){
  if(n<240||p[0]!=2||get32(p+4)!=xid||std::memcmp(p+28,mac,6)||p[236]!=99||p[237]!=130||p[238]!=83||p[239]!=99)return false;
  l=Lease{};l.address=get32(p+16);
  for(size_t i=240;i<n;){
    uint8_t code=p[i++];if(code==0)continue;if(code==255)break;
    if(i>=n)return false;uint8_t len=p[i++];if(i+len>n)return false;const uint8_t *v=p+i;
    switch(code){
      case 53:if(len>=1)l.type=v[0];break;
      case 1:if(len>=4)l.mask=get32(v);break;
      case 3:if(len>=4)l.router=get32(v);break;
      case 6:for(int k=0;k+4<=len;k+=4)l.dns.push_back(get32(v+k));break;
      case 51:if(len>=4)l.seconds=get32(v);break;
      case 54:if(len>=4)l.server=get32(v);break;
      case 58:if(len>=4)l.renew=get32(v);break;
    }
    i+=len;
  }
  if(!l.type)return false;
  if(!l.renew)l.renew=l.seconds/2;
  return true;
}
} // namespace wifi

#ifdef __linux__
namespace {
double now(){return std::chrono::duration<double>(std::chrono::steady_clock::now().time_since_epoch()).count();}
bool exists(const std::string &p){struct stat s;return stat(p.c_str(),&s)==0;}
bool writeText(const std::string &path,const std::string &text){FILE *f=std::fopen(path.c_str(),"w");if(!f)return false;bool ok=std::fputs(text.c_str(),f)>=0;return std::fclose(f)==0&&ok;}
std::string readText(const std::string &path){std::string s;if(FILE *f=std::fopen(path.c_str(),"r")){char b[512];size_t n;while((n=std::fread(b,1,sizeof b,f))>0)s.append(b,n);std::fclose(f);}return s;}
bool moduleLoaded(const std::string &name){auto m=readText("/proc/modules");return m.find(name+" ")!=std::string::npos&&(m.rfind(name+" ",0)==0||m.find("\n"+name+" ")!=std::string::npos);}
const char *Interface="wlan0";
const char *Run="/tmp/amalthea-wifi";
const char *Log="/tmp/amalthea-wifi.log";
}

struct Wifi::Impl {
  std::string assets;
  mutable std::mutex mutex;
  WifiStatus shown;            // (under mutex)
  bool wantOn=false,wantScan=false;
  std::string wantSsid,wantPass;uint64_t wantSerial=0;   // join / forget requests
  bool alive=true;std::thread thread;
  // ---- radio thread state
  WifiStatus::Power power=WifiStatus::Power::Off;
  WifiStatus::Link link=WifiStatus::Link::Idle;
  std::string failure,ssid;int signal=-100;
  std::vector<WifiNetwork> found;
  pid_t supplicant=-1;int ctrl=-1;std::string clientPath;
  uint64_t joinedSerial=0;std::string joinSsid,joinPass;double joinedAt=0;
  double scanAt=0,pollAt=0;
  // DHCP
  int dhcp=-1;uint32_t xid=0;uint8_t mac[6]{};int dhcpStage=0;   // 0 none, 1 discovering, 2 requesting, 3 bound
  wifi::Lease lease{};double dhcpAt=0,renewAt=0,expireAt=0;int dhcpTries=0;
  explicit Impl(std::string a):assets(std::move(a)){}
  void log(const char *fmt,const std::string &s=""){std::fprintf(stderr,"Wi-Fi: ");std::fprintf(stderr,fmt,s.c_str());std::fprintf(stderr,"\n");}
  void publish(){
    std::lock_guard<std::mutex> l(mutex);
    WifiStatus s;s.power=power;s.link=link;s.failure=failure;s.ssid=ssid;s.signal=signal;s.found=found;
    if(dhcpStage==3){s.address=wifi::dotted(lease.address);if(lease.router)s.gateway=wifi::dotted(lease.router);for(auto d:lease.dns)s.dns.push_back(wifi::dotted(d));}
    bool same=s.power==shown.power&&s.link==shown.link&&s.failure==shown.failure&&s.ssid==shown.ssid&&s.signal==shown.signal&&s.address==shown.address&&s.gateway==shown.gateway&&s.found.size()==shown.found.size();
    if(same)for(size_t i=0;i<s.found.size();i++)same&=s.found[i].ssid==shown.found[i].ssid&&s.found[i].signal==shown.found[i].signal;
    s.serial=same?shown.serial:shown.serial+1;shown=s;
  }
  void fail(const std::string &why){failure=why;log("%s",why);powerDown();power=WifiStatus::Power::Failed;publish();}
  // ---- the driver: three modules, the firmware beside them
  bool insert(const std::string &name){
    if(moduleLoaded(name))return true;
    const std::string file=assets+"/"+name+".ko",firmware=assets+"/firmware";
    int fd=open(file.c_str(),O_RDONLY|O_CLOEXEC);if(fd<0){log("missing %s",file);return false;}
    // Loaded in a mount namespace of its own in which the firmware folder sits at /lib/firmware (a
    // probe that reads its firmware while the module loads finds it there); the system's mounts
    // never change.
    pid_t pid=AMALTHEA_SPAWN();
    if(pid==0){
      if(unshare(CLONE_NEWNS))_exit(10);
      if(mount(nullptr,"/",nullptr,MS_REC|MS_PRIVATE,nullptr))_exit(11);
      if(mount(firmware.c_str(),"/lib/firmware",nullptr,MS_BIND,nullptr))_exit(12);
      _exit(syscall(SYS_finit_module,fd,"",0)==0?0:errno==EEXIST?0:std::min(errno,99)+100);
    }
    close(fd);
    if(pid<0)return false;
    int st=0;waitpid(pid,&st,0);
    bool ok=WIFEXITED(st)&&WEXITSTATUS(st)==0;
    if(!ok){char why[96];std::snprintf(why,sizeof why,"%s did not load (%s %d)",name.c_str(),WIFEXITED(st)?"step":"signal",WIFEXITED(st)?WEXITSTATUS(st):WTERMSIG(st));log("%s",why);}
    return ok||moduleLoaded(name);
  }
  void powerUp(){
    power=WifiStatus::Power::Starting;failure.clear();link=WifiStatus::Link::Idle;publish();
    const std::string netdev=std::string("/sys/class/net/")+Interface;
    if(!exists(netdev)){
      for(const char *f:{"/xradio_mac.ko","/xradio_core.ko","/xradio_wlan.ko","/wpa_supplicant","/libnl-tiny.so","/firmware/fw_xr829.bin"})
        if(!exists(assets+f)){fail("WI-FI FILES MISSING");return;}
      // Later loads (the chip started or woken from a work queue) look in the firmware folder too:
      // the kernel's own search path, a runtime setting gone at the next boot.
      writeText("/sys/module/firmware_class/parameters/path",assets+"/firmware");
      for(const char *m:{"xradio_mac","xradio_core","xradio_wlan"})if(!insert(m)){fail("WI-FI DRIVER DID NOT LOAD");return;}
      double until=now()+12;
      while(!exists(netdev)&&now()<until&&alive&&wantOnNow())std::this_thread::sleep_for(std::chrono::milliseconds(100));
      if(!exists(netdev)){fail("NO WI-FI RADIO");return;}
      // A fresh driver goes on adding its interfaces (wlan1) for a moment, and a supplicant started
      // meanwhile loses wlan0 under it: let it settle.
      for(double settle=now()+3;now()<settle&&alive;)std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }
    // The interface's hardware address (for DHCP).
    auto text=readText(netdev+"/address");unsigned v[6];
    if(std::sscanf(text.c_str(),"%x:%x:%x:%x:%x:%x",&v[0],&v[1],&v[2],&v[3],&v[4],&v[5])==6)for(int i=0;i<6;i++)mac[i]=uint8_t(v[i]);
    restarts=0;
    if(!startSupplicant()){fail("WI-FI DID NOT START");return;}
    power=WifiStatus::Power::On;scanAt=0;joinedSerial=0;publish();
  }
  int restarts=0,startFailures=0;double retryAt=0;
  bool startSupplicant(){
    if(ctrl>=0){close(ctrl);ctrl=-1;unlink(clientPath.c_str());}
    mkdir(Run,0700);
    const std::string config=std::string(Run)+"/wpa.conf";
    writeText(config,std::string("ctrl_interface=")+Run+"\nupdate_config=0\nap_scan=1\n");
    unlink((std::string(Run)+"/"+Interface).c_str());
    const std::string program=assets+"/wpa_supplicant",library="LD_LIBRARY_PATH="+assets;
    // Everything the child needs is made before it exists (it may not allocate).
    std::vector<char*> env;
    for(char **e=environ;e&&*e;e++)if(std::strncmp(*e,"LD_LIBRARY_PATH=",16))env.push_back(*e);
    env.push_back(const_cast<char*>(library.c_str()));env.push_back(nullptr);
    const char *argv[]={"wpa_supplicant","-i",Interface,"-D","nl80211","-c",config.c_str(),nullptr};
    pid_t pid=AMALTHEA_SPAWN();
    if(pid==0){
      prctl(PR_SET_PDEATHSIG,SIGTERM);
      for(int fd=3;fd<1024;fd++)close(fd);
      int out=open(Log,O_WRONLY|O_CREAT|O_TRUNC,0644),none=open("/dev/null",O_RDONLY);
      if(out>=0){dup2(out,1);dup2(out,2);}if(none>=0)dup2(none,0);
      execve(program.c_str(),const_cast<char*const*>(argv),env.data());
      _exit(13);
    }
    if(pid<0)return false;
    supplicant=pid;
    const std::string server=std::string(Run)+"/"+Interface;double until=now()+8;
    while(!exists(server)&&now()<until&&alive){
      int st;if(waitpid(supplicant,&st,WNOHANG)==supplicant){supplicant=-1;break;}
      std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }
    return exists(server)&&openControl(server);
  }
  void powerDown(){
    releaseAddress();
    if(ctrl>=0){request("TERMINATE");close(ctrl);ctrl=-1;unlink(clientPath.c_str());}
    if(supplicant>0){
      for(int i=0;i<20;i++){int st;if(waitpid(supplicant,&st,WNOHANG)==supplicant){supplicant=-1;break;}std::this_thread::sleep_for(std::chrono::milliseconds(50));}
      if(supplicant>0){kill(supplicant,SIGTERM);waitpid(supplicant,nullptr,0);supplicant=-1;}
    }
    setUp(false);
    power=WifiStatus::Power::Off;link=WifiStatus::Link::Idle;ssid.clear();signal=-100;found.clear();joinedSerial=0;
  }
  // ---- wpa_supplicant's control socket
  bool openControl(const std::string &server){
    ctrl=socket(AF_UNIX,SOCK_DGRAM|SOCK_CLOEXEC,0);if(ctrl<0)return false;
    clientPath=std::string(Run)+"/amalthea-"+std::to_string(getpid());unlink(clientPath.c_str());
    sockaddr_un a{};a.sun_family=AF_UNIX;std::snprintf(a.sun_path,sizeof a.sun_path,"%s",clientPath.c_str());
    if(bind(ctrl,reinterpret_cast<sockaddr*>(&a),sizeof a))return false;
    sockaddr_un s{};s.sun_family=AF_UNIX;std::snprintf(s.sun_path,sizeof s.sun_path,"%s",server.c_str());
    return connect(ctrl,reinterpret_cast<sockaddr*>(&s),sizeof s)==0;
  }
  std::string request(const std::string &command){
    if(ctrl<0)return {};
    char b[8192];while(recv(ctrl,b,sizeof b,MSG_DONTWAIT)>0){}   // stale replies
    if(send(ctrl,command.data(),command.size(),0)<0)return {};
    pollfd p{ctrl,POLLIN,0};
    for(double until=now()+2;now()<until;){
      if(poll(&p,1,200)<=0)continue;
      ssize_t n=recv(ctrl,b,sizeof b-1,0);if(n<=0)return {};
      if(b[0]=='<')continue;   // an unsolicited event
      return std::string(b,size_t(n));
    }
    return {};
  }
  std::map<std::string,std::string> fields(const std::string &text){
    std::map<std::string,std::string> f;size_t at=0;
    while(at<text.size()){size_t end=text.find('\n',at);if(end==std::string::npos)end=text.size();
      auto line=text.substr(at,end-at);auto eq=line.find('=');if(eq!=std::string::npos)f[line.substr(0,eq)]=line.substr(eq+1);at=end+1;}
    return f;
  }
  void join(const std::string &name,const std::string &pass){
    releaseAddress();
    request("REMOVE_NETWORK all");
    if(name.empty()){request("DISCONNECT");link=WifiStatus::Link::Idle;ssid.clear();return;}
    auto id=request("ADD_NETWORK");while(!id.empty()&&(id.back()=='\n'||id.back()==' '))id.pop_back();
    if(id.empty()||!std::isdigit(uint8_t(id[0]))){link=WifiStatus::Link::Idle;failure="WI-FI DID NOT ACCEPT THE NETWORK";return;}
    request("SET_NETWORK "+id+" ssid "+wifi::hex(name));
    request("SET_NETWORK "+id+" scan_ssid 1");   // (finds hidden networks too)
    if(pass.empty())request("SET_NETWORK "+id+" key_mgmt NONE");
    else {request("SET_NETWORK "+id+" key_mgmt WPA-PSK");request("SET_NETWORK "+id+" psk \""+pass+"\"");}
    request("SELECT_NETWORK "+id);request("REASSOCIATE");
    ssid=name;link=WifiStatus::Link::Joining;joinedAt=now();failure.clear();
  }
  void pollStatus(){
    auto st=fields(request("STATUS"));
    const auto state=st["wpa_state"];
    if(state=="COMPLETED"){
      if(dhcpStage==0)startDhcp();
      auto sig=fields(request("SIGNAL_POLL"));if(sig.count("RSSI"))signal=std::atoi(sig["RSSI"].c_str());
      link=dhcpStage==3?WifiStatus::Link::Connected:WifiStatus::Link::Address;
    } else {
      if(dhcpStage)releaseAddress();
      if(joinSsid.empty())link=WifiStatus::Link::Idle;
      else if(link==WifiStatus::Link::Connected||link==WifiStatus::Link::Address)link=WifiStatus::Link::Joining;
      // A handshake that keeps failing: the password; a network never seen: not found.
      if(link==WifiStatus::Link::Joining&&now()-joinedAt>20){
        bool seen=false;for(auto &n:found)seen|=n.ssid==joinSsid;
        if(state=="4WAY_HANDSHAKE"||state=="DISCONNECTED")link=seen?WifiStatus::Link::WrongPassword:WifiStatus::Link::NotFound;
      }
      if(link==WifiStatus::Link::WrongPassword||link==WifiStatus::Link::NotFound){
        if(now()-joinedAt>60){joinedAt=now();link=WifiStatus::Link::Joining;}   // and keep trying, quietly
      }
    }
  }
  // ---- interface and address
  bool setUp(bool up){
    int s=socket(AF_INET,SOCK_DGRAM|SOCK_CLOEXEC,0);if(s<0)return false;
    ifreq r{};std::snprintf(r.ifr_name,IFNAMSIZ,"%s",Interface);
    bool ok=ioctl(s,SIOCGIFFLAGS,&r)==0;
    if(ok){if(up)r.ifr_flags|=IFF_UP;else r.ifr_flags&=~IFF_UP;ok=ioctl(s,SIOCSIFFLAGS,&r)==0;}
    close(s);return ok;
  }
  void setAddress(uint32_t address,uint32_t mask,uint32_t router){
    int s=socket(AF_INET,SOCK_DGRAM|SOCK_CLOEXEC,0);if(s<0)return;
    auto in=[](uint32_t a){sockaddr_in x{};x.sin_family=AF_INET;x.sin_addr.s_addr=htonl(a);return x;};
    ifreq r{};std::snprintf(r.ifr_name,IFNAMSIZ,"%s",Interface);
    auto a=in(address);std::memcpy(&r.ifr_addr,&a,sizeof a);ioctl(s,SIOCSIFADDR,&r);   // (0: drops the address and its routes)
    if(address){
      auto m=in(mask?mask:0xffffff00u);std::memcpy(&r.ifr_netmask,&m,sizeof m);ioctl(s,SIOCSIFNETMASK,&r);
      if(router){
        rtentry rt{};auto d=in(0),g=in(router),n=in(0);
        std::memcpy(&rt.rt_dst,&d,sizeof d);std::memcpy(&rt.rt_gateway,&g,sizeof g);std::memcpy(&rt.rt_genmask,&n,sizeof n);
        rt.rt_flags=RTF_UP|RTF_GATEWAY;char dev[IFNAMSIZ];std::snprintf(dev,sizeof dev,"%s",Interface);rt.rt_dev=dev;
        ioctl(s,SIOCADDRT,&rt);
      }
    }
    close(s);
  }
  void startDhcp(){
    if(dhcp<0){
      dhcp=socket(AF_INET,SOCK_DGRAM|SOCK_CLOEXEC|SOCK_NONBLOCK,0);int one=1;
      setsockopt(dhcp,SOL_SOCKET,SO_REUSEADDR,&one,sizeof one);setsockopt(dhcp,SOL_SOCKET,SO_BROADCAST,&one,sizeof one);
      setsockopt(dhcp,SOL_SOCKET,SO_BINDTODEVICE,Interface,socklen_t(std::strlen(Interface)));
      sockaddr_in a{};a.sin_family=AF_INET;a.sin_port=htons(68);
      if(bind(dhcp,reinterpret_cast<sockaddr*>(&a),sizeof a)){close(dhcp);dhcp=-1;log("%s","DHCP socket unavailable");return;}
    }
    xid=uint32_t(now()*1000003)^uint32_t(getpid())<<16;dhcpStage=1;dhcpAt=0;dhcpTries=0;
  }
  void sendDhcp(const std::vector<uint8_t> &b){sockaddr_in to{};to.sin_family=AF_INET;to.sin_port=htons(67);to.sin_addr.s_addr=htonl(0xffffffffu);sendto(dhcp,b.data(),b.size(),0,reinterpret_cast<sockaddr*>(&to),sizeof to);}
  void runDhcp(){
    if(dhcp<0||!dhcpStage)return;
    uint8_t b[1500];ssize_t n;
    while((n=recv(dhcp,b,sizeof b,0))>0){
      wifi::Lease l;if(!wifi::parseDhcp(b,size_t(n),xid,mac,l))continue;
      if(dhcpStage==1&&l.type==2){lease=l;dhcpStage=2;dhcpAt=0;dhcpTries=0;}   // OFFER: ask for it
      else if(dhcpStage>=2&&l.type==5){                                       // ACK
        bool fresh=dhcpStage!=3||l.address!=lease.address;
        if(!l.server)l.server=lease.server;lease=l;dhcpStage=3;
        if(fresh)setAddress(lease.address,lease.mask,lease.router);
        renewAt=now()+std::max<uint32_t>(lease.renew,30);expireAt=now()+std::max<uint32_t>(lease.seconds,60);
        log("address %s",wifi::dotted(lease.address));
      } else if(dhcpStage>=2&&l.type==6){releaseAddress();startDhcp();}          // NAK: start over
    }
    const double t=now();
    if(dhcpStage==3){
      if(t>=expireAt){releaseAddress();startDhcp();return;}
      if(t>=renewAt){renewAt=t+30;xid++;sendDhcp(wifi::dhcpPacket(3,xid,mac,0,0,lease.address));}
      return;
    }
    if(t<dhcpAt)return;
    if(++dhcpTries>6){dhcpStage=1;dhcpTries=0;xid++;}   // no answer: from the start
    dhcpAt=t+std::min(2.0*dhcpTries,8.0);
    if(dhcpStage==1)sendDhcp(wifi::dhcpPacket(1,xid,mac,0,0,0));
    else sendDhcp(wifi::dhcpPacket(3,xid,mac,lease.address,lease.server,0));
  }
  void releaseAddress(){
    if(dhcpStage==3)setAddress(0,0,0);
    dhcpStage=0;lease={};
    if(dhcp>=0){close(dhcp);dhcp=-1;}
  }
  bool wantOnNow(){std::lock_guard<std::mutex> l(mutex);return wantOn;}
  void run(){
    nice(5);
    while(alive){
      bool on,scanning;std::string name,pass;uint64_t serial;
      {std::lock_guard<std::mutex> l(mutex);on=wantOn;scanning=wantScan;name=wantSsid;pass=wantPass;serial=wantSerial;}
      // A start that failed (early after boot the radio can be slow to come up) is tried again, a few times.
      // It keeps trying while Wi-Fi is meant to be on (backing off to every 30 s): giving up left the
      // radio off after a start that failed (a busy /tmp after an install, a slow radio).
      if(on&&power==WifiStatus::Power::Failed&&now()>=retryAt){log("%s","starting again");power=WifiStatus::Power::Off;}
      if(on&&power==WifiStatus::Power::Off){powerUp();if(power==WifiStatus::Power::Failed){startFailures++;retryAt=now()+std::min(30,5*startFailures);}else if(power==WifiStatus::Power::On)startFailures=0;}
      if(!on)startFailures=0;
      if(!on&&power!=WifiStatus::Power::Off){powerDown();publish();}
      if(power==WifiStatus::Power::On){
        if(supplicant>0){int st;if(waitpid(supplicant,&st,WNOHANG)==supplicant){
          supplicant=-1;log("%s","wpa_supplicant ended; starting it again");
          releaseAddress();std::this_thread::sleep_for(std::chrono::seconds(1));
          if(++restarts>3||!startSupplicant()){fail("WI-FI STOPPED");continue;}
          joinedSerial=0;   // (and join again)
        }}
        if(serial!=joinedSerial){joinedSerial=serial;joinSsid=name;joinPass=pass;join(name,pass);}
        const double t=now();
        if(t>=scanAt&&(scanning||found.empty()||link!=WifiStatus::Link::Connected)){
          request("SCAN");scanAt=t+(scanning?6:20);
        }
        if(t>=pollAt){
          auto results=request("SCAN_RESULTS");if(!results.empty())found=wifi::parseScan(results);
          pollStatus();pollAt=t+.5;
        }
        runDhcp();
        publish();
      }
      std::this_thread::sleep_for(std::chrono::milliseconds(power==WifiStatus::Power::On?100:200));
    }
    if(power!=WifiStatus::Power::Off)powerDown();
  }
};

Wifi::Wifi(std::string assets):impl(std::make_unique<Impl>(std::move(assets))){impl->thread=std::thread([this]{impl->run();});}
Wifi::~Wifi(){impl->alive=false;if(impl->thread.joinable())impl->thread.join();}
void Wifi::enable(bool on){std::lock_guard<std::mutex> l(impl->mutex);impl->wantOn=on;}
void Wifi::scan(bool on){std::lock_guard<std::mutex> l(impl->mutex);impl->wantScan=on;}
void Wifi::join(const std::string &ssid,const std::string &pass){std::lock_guard<std::mutex> l(impl->mutex);impl->wantSsid=ssid;impl->wantPass=pass;impl->wantSerial++;}
void Wifi::forget(){join("","");}
WifiStatus Wifi::status() const{std::lock_guard<std::mutex> l(impl->mutex);return impl->shown;}
#else
// Host builds (the simulator): no radio.
struct Wifi::Impl { WifiStatus shown; };
Wifi::Wifi(std::string):impl(std::make_unique<Impl>()){}
Wifi::~Wifi()=default;
void Wifi::enable(bool on){impl->shown.power=on?WifiStatus::Power::Failed:WifiStatus::Power::Off;impl->shown.failure=on?"NO WI-FI ON THIS COMPUTER":"";impl->shown.serial++;}
void Wifi::scan(bool){}
void Wifi::join(const std::string &,const std::string &){}
void Wifi::forget(){}
WifiStatus Wifi::status() const{return impl->shown;}
#endif
} // namespace amalthea
