#include "updater.hpp"
#include <algorithm>
#include <cctype>
#include <chrono>
#include <cstdio>
#include <cstring>
#include <functional>
#include <mutex>
#include <thread>
#include <arpa/inet.h>
#include <fcntl.h>
#include <netinet/in.h>
#include <poll.h>
#include <sys/socket.h>
#include <sys/stat.h>
#include <sys/time.h>
#include <unistd.h>
#include "mbedtls/ctr_drbg.h"
#include "mbedtls/entropy.h"
#include "mbedtls/pk.h"
#include "mbedtls/sha256.h"
#include "mbedtls/ssl.h"
namespace amalthea {
namespace update {
// The release key's public half. The private key never leaves the release computer.
const char *const PublicKey =
  "-----BEGIN PUBLIC KEY-----\n"
  "MFkwEwYHKoZIzj0CAQYIKoZIzj0DAQcDQgAEvboHSvX6e4fGReUPGPRbaLZ/HZlO\n"
  "S77angbmrO+ULdT7y2kESFoBiJZs4j3X/dn6iKUl7mVfQZ/YdVZxNo0KpA==\n"
  "-----END PUBLIC KEY-----\n";
namespace {
// The value of "key" in a flat JSON object: a string (no escapes needed by the manifest) or a number.
bool field(const std::string &j,const std::string &key,std::string &out){
  auto at=j.find("\""+key+"\"");if(at==std::string::npos)return false;
  at=j.find(':',at+key.size()+2);if(at==std::string::npos)return false;
  at++;while(at<j.size()&&std::isspace(uint8_t(j[at])))at++;
  if(at>=j.size())return false;
  if(j[at]=='"'){auto end=j.find('"',at+1);if(end==std::string::npos)return false;out=j.substr(at+1,end-at-1);return true;}
  auto end=at;while(end<j.size()&&(std::isdigit(uint8_t(j[end]))))end++;
  if(end==at)return false;out=j.substr(at,end-at);return true;
}
bool hex64(const std::string &s){if(s.size()!=64)return false;for(char c:s)if(!std::isxdigit(uint8_t(c))||std::isupper(uint8_t(c)))return false;return true;}
}
bool parseManifest(const std::string &j,UpdateInfo &u){
  UpdateInfo r;std::string build,size;
  if(!field(j,"build",build)||!field(j,"date",r.date)||!field(j,"app",r.url)||!field(j,"sha256",r.sha256)||!field(j,"size",size))return false;
  field(j,"root",r.root);field(j,"root_tg4040",r.rootPro);
  if(build.size()>6||size.size()>10)return false;
  r.build=std::atoi(build.c_str());r.size=std::strtoull(size.c_str(),nullptr,10);
  if(r.build<=0||r.size==0||r.size>64u*1024*1024||!hex64(r.sha256)||(!r.root.empty()&&!hex64(r.root))||(!r.rootPro.empty()&&!hex64(r.rootPro)))return false;
  if(r.url.rfind("https://",0)!=0||r.date.size()!=10||r.date[4]!='-'||r.date[7]!='-')return false;
  u=r;return true;
}
std::string sha256(const std::string &s){
  unsigned char h[32];mbedtls_sha256_ret(reinterpret_cast<const unsigned char*>(s.data()),s.size(),h,0);
  static const char d[]="0123456789abcdef";std::string o;for(unsigned char c:h){o+=d[c>>4];o+=d[c&15];}return o;
}
bool verify(const std::string &message,const std::string &signature,const char *pem){
  mbedtls_pk_context pk;mbedtls_pk_init(&pk);
  bool ok=mbedtls_pk_parse_public_key(&pk,reinterpret_cast<const unsigned char*>(pem),std::strlen(pem)+1)==0&&mbedtls_pk_can_do(&pk,MBEDTLS_PK_ECKEY);
  if(ok){
    unsigned char h[32];mbedtls_sha256_ret(reinterpret_cast<const unsigned char*>(message.data()),message.size(),h,0);
    ok=!signature.empty()&&mbedtls_pk_verify(&pk,MBEDTLS_MD_SHA256,h,32,reinterpret_cast<const unsigned char*>(signature.data()),signature.size())==0;
  }
  mbedtls_pk_free(&pk);return ok;
}
std::string formatDate(const std::string &iso){
  static const char *months[]={"JAN","FEB","MAR","APR","MAY","JUN","JUL","AUG","SEP","OCT","NOV","DEC"};
  if(iso.size()!=10)return iso;
  int m=std::atoi(iso.substr(5,2).c_str()),d=std::atoi(iso.substr(8,2).c_str());
  if(m<1||m>12||d<1||d>31)return iso;
  return std::to_string(d)+" "+months[m-1]+" "+iso.substr(0,4);
}
std::vector<uint8_t> dnsQuery(uint16_t id,const std::string &host){
  std::vector<uint8_t> q={uint8_t(id>>8),uint8_t(id),1,0,0,1,0,0,0,0,0,0};   // recursion desired, one question
  size_t at=0;
  while(at<=host.size()){
    auto dot=host.find('.',at);if(dot==std::string::npos)dot=host.size();
    auto label=host.substr(at,dot-at);if(label.empty()||label.size()>63)return {};
    q.push_back(uint8_t(label.size()));q.insert(q.end(),label.begin(),label.end());at=dot+1;
  }
  q.push_back(0);q.insert(q.end(),{0,1,0,1});   // A, IN
  return q;
}
std::vector<uint32_t> dnsAnswer(const uint8_t *p,size_t n,uint16_t id){
  std::vector<uint32_t> out;
  if(n<12||(p[0]<<8|p[1])!=id||!(p[2]&0x80)||(p[3]&15))return out;
  int questions=p[4]<<8|p[5],answers=p[6]<<8|p[7];size_t at=12;
  auto skipName=[&](){while(at<n){uint8_t l=p[at];if(!l){at++;return true;}if((l&0xc0)==0xc0){at+=2;return true;}at+=1+l;}return false;};
  for(int i=0;i<questions;i++){if(!skipName())return out;at+=4;}
  for(int i=0;i<answers&&at<n;i++){
    if(!skipName()||at+10>n)return out;
    int type=p[at]<<8|p[at+1],len=p[at+8]<<8|p[at+9];at+=10;if(at+len>n)return out;
    if(type==1&&len==4)out.push_back(uint32_t(p[at])<<24|uint32_t(p[at+1])<<16|uint32_t(p[at+2])<<8|p[at+3]);
    at+=len;   // (a CNAME's target comes back as its own A records in the same answer)
  }
  return out;
}
bool splitUrl(const std::string &url,std::string &host,std::string &path,int &port){
  if(url.rfind("https://",0)!=0)return false;
  auto rest=url.substr(8);auto slash=rest.find('/');
  host=rest.substr(0,slash);path=slash==std::string::npos?"/":rest.substr(slash);port=443;
  auto colon=host.find(':');if(colon!=std::string::npos){port=std::atoi(host.c_str()+colon+1);host=host.substr(0,colon);}
  return !host.empty()&&port>0&&port<65536;
}
bool parseHeaders(const std::string &h,Response &r){
  auto end=h.find("\r\n\r\n");if(end==std::string::npos)return false;
  r=Response{};r.headerEnd=end+4;
  if(h.rfind("HTTP/1.",0)!=0||h.size()<12){r.status=-1;return true;}
  r.status=std::atoi(h.c_str()+9);
  size_t at=h.find("\r\n")+2;
  while(at<end){
    auto eol=h.find("\r\n",at);auto line=h.substr(at,eol-at);at=eol+2;
    auto colon=line.find(':');if(colon==std::string::npos)continue;
    std::string key=line.substr(0,colon),value=line.substr(colon+1);
    for(auto &c:key)c=char(std::tolower(uint8_t(c)));
    while(!value.empty()&&value[0]==' ')value.erase(0,1);
    if(key=="location")r.location=value;
    else if(key=="content-length")r.length=std::atoll(value.c_str());
    else if(key=="transfer-encoding"){for(auto &c:value)c=char(std::tolower(uint8_t(c)));r.chunked=value.find("chunked")!=std::string::npos;}
  }
  return true;
}
} // namespace update

namespace {
double now(){return std::chrono::duration<double>(std::chrono::steady_clock::now().time_since_epoch()).count();}
// One HTTPS GET at a time, redirects followed. Bodies go to `sink`; `total` hears Content-Length.
struct Https {
  std::vector<uint32_t> dns;
  std::string error;
  std::vector<std::pair<std::string,uint32_t>> cache;
  int build=0;
  uint32_t resolve(const std::string &host){
    for(auto &c:cache)if(c.first==host)return c.second;
    for(auto server:dns){
      int s=socket(AF_INET,SOCK_DGRAM,0);if(s<0)continue;
      sockaddr_in a{};a.sin_family=AF_INET;a.sin_port=htons(53);a.sin_addr.s_addr=htonl(server);
      uint16_t id=uint16_t(uint64_t(now()*1000)*7919u);auto q=update::dnsQuery(id,host);
      for(int attempt=0;attempt<3;attempt++){
        sendto(s,q.data(),q.size(),0,reinterpret_cast<sockaddr*>(&a),sizeof a);
        pollfd p{s,POLLIN,0};
        if(poll(&p,1,2000)>0){uint8_t b[1500];ssize_t n=recv(s,b,sizeof b,0);
          auto list=n>0?update::dnsAnswer(b,size_t(n),id):std::vector<uint32_t>{};
          if(!list.empty()){close(s);cache.push_back({host,list[0]});return list[0];}}
      }
      close(s);
    }
    error="CANNOT FIND "+host;return 0;
  }
  // (Mbed TLS's MBEDTLS_ERR_NET_SEND_FAILED / RECV_FAILED: a timeout or a dropped connection.)
  static int sendCb(void *ctx,const unsigned char *b,size_t n){ssize_t r=::send(*static_cast<int*>(ctx),b,n,0);return r<0?-0x004E:int(r);}
  static int recvCb(void *ctx,unsigned char *b,size_t n){ssize_t r=::recv(*static_cast<int*>(ctx),b,n,0);return r<0?-0x004C:int(r);}
  bool get(std::string url,const std::function<bool(const char*,size_t)> &sink,const std::function<void(long long)> &total){
    for(int hop=0;hop<6;hop++){
      std::string host,path;int port;
      if(!update::splitUrl(url,host,path,port)){error="BAD ADDRESS";return false;}
      uint32_t ip=resolve(host);if(!ip)return false;
      int fd=socket(AF_INET,SOCK_STREAM,0);if(fd<0){error="NO NETWORK";return false;}
      timeval tv{20,0};setsockopt(fd,SOL_SOCKET,SO_RCVTIMEO,&tv,sizeof tv);setsockopt(fd,SOL_SOCKET,SO_SNDTIMEO,&tv,sizeof tv);
      sockaddr_in a{};a.sin_family=AF_INET;a.sin_port=htons(uint16_t(port));a.sin_addr.s_addr=htonl(ip);
      if(connect(fd,reinterpret_cast<sockaddr*>(&a),sizeof a)){close(fd);error="CANNOT REACH "+host;return false;}
      mbedtls_entropy_context entropy;mbedtls_ctr_drbg_context drbg;mbedtls_ssl_config conf;mbedtls_ssl_context ssl;
      mbedtls_entropy_init(&entropy);mbedtls_ctr_drbg_init(&drbg);mbedtls_ssl_config_init(&conf);mbedtls_ssl_init(&ssl);
      auto done=[&](bool ok){mbedtls_ssl_close_notify(&ssl);mbedtls_ssl_free(&ssl);mbedtls_ssl_config_free(&conf);mbedtls_ctr_drbg_free(&drbg);mbedtls_entropy_free(&entropy);close(fd);return ok;};
      const char *pers="amalthea-update";
      // The server is not authenticated here: everything fetched is checked against the signed manifest.
      if(mbedtls_ctr_drbg_seed(&drbg,mbedtls_entropy_func,&entropy,reinterpret_cast<const unsigned char*>(pers),std::strlen(pers))||
         mbedtls_ssl_config_defaults(&conf,MBEDTLS_SSL_IS_CLIENT,MBEDTLS_SSL_TRANSPORT_STREAM,MBEDTLS_SSL_PRESET_DEFAULT)){error="TLS SETUP FAILED";return done(false);}
      mbedtls_ssl_conf_authmode(&conf,MBEDTLS_SSL_VERIFY_NONE);mbedtls_ssl_conf_rng(&conf,mbedtls_ctr_drbg_random,&drbg);
      if(mbedtls_ssl_setup(&ssl,&conf)||mbedtls_ssl_set_hostname(&ssl,host.c_str())){error="TLS SETUP FAILED";return done(false);}
      mbedtls_ssl_set_bio(&ssl,&fd,sendCb,recvCb,nullptr);
      int r;while((r=mbedtls_ssl_handshake(&ssl))!=0)if(r!=MBEDTLS_ERR_SSL_WANT_READ&&r!=MBEDTLS_ERR_SSL_WANT_WRITE){char e[96];std::snprintf(e,sizeof e,"TLS HANDSHAKE FAILED (-%04X)",unsigned(-r));error=e;return done(false);}
      std::string request="GET "+path+" HTTP/1.1\r\nHost: "+host+"\r\nUser-Agent: Amalthea/"+std::to_string(build)+"\r\nAccept: */*\r\nConnection: close\r\n\r\n";
      for(size_t sent=0;sent<request.size();){r=mbedtls_ssl_write(&ssl,reinterpret_cast<const unsigned char*>(request.data()+sent),request.size()-sent);
        if(r<0){if(r==MBEDTLS_ERR_SSL_WANT_WRITE)continue;error="REQUEST FAILED";return done(false);}sent+=size_t(r);}
      std::string head;update::Response resp;unsigned char b[16384];bool headers=false;
      std::string chunkBuf;long long chunkLeft=0;bool chunksDone=false;long long received=0;
      auto body=[&](const char *p,size_t n)->bool{
        if(!resp.chunked){received+=long(n);return sink(p,n);}
        chunkBuf.append(p,n);
        while(!chunksDone){
          if(chunkLeft>0){size_t take=size_t(std::min<long long>(chunkLeft,(long long)chunkBuf.size()));if(!take)break;
            if(!sink(chunkBuf.data(),take))return false;chunkBuf.erase(0,take);chunkLeft-=take;received+=take;
            if(!chunkLeft)chunkLeft=-2;   // then its CRLF
            continue;}
          if(chunkLeft==-2){if(chunkBuf.size()<2)break;chunkBuf.erase(0,2);chunkLeft=0;continue;}
          auto eol=chunkBuf.find("\r\n");if(eol==std::string::npos)break;
          long long size=std::strtoll(chunkBuf.c_str(),nullptr,16);chunkBuf.erase(0,eol+2);
          if(size==0)chunksDone=true;else chunkLeft=size;
        }
        return true;};
      bool ok=true;
      for(;;){
        r=mbedtls_ssl_read(&ssl,b,sizeof b);
        if(r==MBEDTLS_ERR_SSL_WANT_READ||r==MBEDTLS_ERR_SSL_WANT_WRITE)continue;
        if(r==MBEDTLS_ERR_SSL_PEER_CLOSE_NOTIFY||r==0)break;
        if(r<0){if(headers&&resp.length<0&&!resp.chunked)break;error="DOWNLOAD INTERRUPTED";ok=false;break;}
        if(!headers){
          head.append(reinterpret_cast<char*>(b),size_t(r));
          if(!update::parseHeaders(head,resp))continue;
          headers=true;
          if(resp.status>=300&&resp.status<400&&!resp.location.empty())break;
          if(resp.status!=200){error="SERVER ANSWERED "+std::to_string(resp.status);ok=false;break;}
          total(resp.length);
          if(head.size()>resp.headerEnd&&!body(head.data()+resp.headerEnd,head.size()-resp.headerEnd)){ok=false;break;}
        } else if(!body(reinterpret_cast<char*>(b),size_t(r))){ok=false;break;}
        if(resp.length>=0&&received>=resp.length)break;
        if(resp.chunked&&chunksDone)break;
      }
      done(true);
      if(!ok)return false;
      if(!headers){error="NO ANSWER FROM "+host;return false;}
      if(resp.status>=300&&resp.status<400&&!resp.location.empty()){url=resp.location.rfind("/",0)==0?"https://"+host+resp.location:resp.location;continue;}
      if(resp.length>=0&&received!=resp.length){error="DOWNLOAD INCOMPLETE";return false;}
      return true;
    }
    error="TOO MANY REDIRECTS";return false;
  }
};
}

struct Updater::Impl {
  std::string app,root,base;int build;bool pro=false;
  mutable std::mutex mutex;UpdateStatus shown;
  std::thread worker;bool busy=false;std::vector<uint32_t> dns;
  Impl(std::string a,int b,std::string r,std::string m):app(std::move(a)),root(std::move(r)),base(std::move(m)),build(b){}
  ~Impl(){if(worker.joinable())worker.join();}
  bool running(){std::lock_guard<std::mutex> l(mutex);return busy;}
  void set(UpdateStatus::State s,const std::string &failure="",float progress=0){
    std::lock_guard<std::mutex> l(mutex);shown.state=s;shown.failure=failure;shown.progress=progress;shown.serial++;
  }
  void start(std::function<void()> job){
    std::lock_guard<std::mutex> l(mutex);if(busy)return;busy=true;
    if(worker.joinable())worker.detach();
    worker=std::thread([this,job]{job();std::lock_guard<std::mutex> g(mutex);busy=false;});
  }
  void check(std::vector<uint32_t> dns){
    set(UpdateStatus::State::Checking);
    Https h;h.dns=dns;h.build=build;std::string manifest,signature;
    auto into=[](std::string &s){return [&s](const char *p,size_t n){if(s.size()+n>65536)return false;s.append(p,n);return true;};};
    if(!h.get(base+"update.json",into(manifest),[](long long){})||!h.get(base+"update.json.sig",into(signature),[](long long){})){set(UpdateStatus::State::Failed,h.error);return;}
    UpdateInfo info;
    if(!update::verify(manifest,signature)||!update::parseManifest(manifest,info)){set(UpdateStatus::State::Failed,"UPDATE NOT SIGNED");return;}
    {std::lock_guard<std::mutex> l(mutex);shown.info=info;}
    if(info.build<=build){set(UpdateStatus::State::UpToDate);return;}
    // A build on another root image needs the installer (it rewrites the system).
    // (the Brick Pro has a root image of its own: the manifest's root_tg4040)
    const std::string &want=pro?info.rootPro:info.root;
    if(!want.empty()&&!root.empty()&&want!=root){set(UpdateStatus::State::NeedsInstaller);return;}
    set(UpdateStatus::State::Available);
  }
  void install(std::vector<uint32_t> dns){
    UpdateInfo info;{std::lock_guard<std::mutex> l(mutex);info=shown.info;}
    set(UpdateStatus::State::Downloading,"",0);
    Https h;h.dns=dns;h.build=build;
    const std::string part=app+".download";
    int fd=open(part.c_str(),O_WRONLY|O_CREAT|O_TRUNC|O_CLOEXEC,0755);
    if(fd<0){set(UpdateStatus::State::Failed,"CANNOT WRITE THE UPDATE");return;}
    mbedtls_sha256_context sha;mbedtls_sha256_init(&sha);mbedtls_sha256_starts_ret(&sha,0);
    uint64_t got=0;double shownAt=0;
    bool ok=h.get(info.url,[&](const char *p,size_t n){
      if(got+n>info.size)return false;
      if(write(fd,p,n)!=ssize_t(n))return false;
      mbedtls_sha256_update_ret(&sha,reinterpret_cast<const unsigned char*>(p),n);got+=n;
      if(now()-shownAt>.2){shownAt=now();set(UpdateStatus::State::Downloading,"",float(double(got)/double(info.size)));}
      return true;},[](long long){});
    unsigned char hash[32];mbedtls_sha256_finish_ret(&sha,hash);mbedtls_sha256_free(&sha);
    ok=ok&&fsync(fd)==0;if(close(fd))ok=false;
    static const char d[]="0123456789abcdef";std::string hex;for(unsigned char c:hash){hex+=d[c>>4];hex+=d[c&15];}
    if(!ok||got!=info.size||hex!=info.sha256){unlink(part.c_str());set(UpdateStatus::State::Failed,ok&&got==info.size?"UPDATE DAMAGED":h.error.empty()?"DOWNLOAD FAILED":h.error);return;}
    if(chmod(part.c_str(),0755)||rename(part.c_str(),app.c_str())){unlink(part.c_str());set(UpdateStatus::State::Failed,"CANNOT INSTALL THE UPDATE");return;}
    auto slash=app.rfind('/');int dir=open(slash==std::string::npos?".":app.substr(0,slash).c_str(),O_RDONLY);if(dir>=0){fsync(dir);close(dir);}
    set(UpdateStatus::State::Ready,"",1);
  }
};
// DEVICE SETTINGS: "BUILD 77   1 DEC 2026".
std::string amaltheaBuildText(){return "BUILD "+std::to_string(AMALTHEA_BUILD)+"   "+update::formatDate(AMALTHEA_BUILD_DATE);}
Updater::Updater(std::string app,int build,std::string root,std::string base,bool pro):impl(std::make_unique<Impl>(std::move(app),build,std::move(root),std::move(base))){impl->pro=pro;}
// A check or download still running when the appliance ends keeps its state alive until it finishes.
Updater::~Updater(){if(impl->running()){impl->worker.detach();impl.release();}}
namespace {
std::vector<uint32_t> addresses(const std::vector<std::string> &dns){
  std::vector<uint32_t> out;for(auto &s:dns){in_addr a{};if(inet_pton(AF_INET,s.c_str(),&a)==1)out.push_back(ntohl(a.s_addr));}
  return out;
}
}
void Updater::check(const std::vector<std::string> &dns){
  auto list=addresses(dns);{std::lock_guard<std::mutex> l(impl->mutex);impl->dns=list;}
  auto *i=impl.get();i->start([i,list]{i->check(list);});
}
void Updater::install(){
  auto *i=impl.get();std::vector<uint32_t> list;
  {std::lock_guard<std::mutex> l(i->mutex);if(i->shown.state!=UpdateStatus::State::Available)return;list=i->dns;}
  i->start([i,list]{i->install(list);});
}
UpdateStatus Updater::status() const{std::lock_guard<std::mutex> l(impl->mutex);return impl->shown;}
} // namespace amalthea
