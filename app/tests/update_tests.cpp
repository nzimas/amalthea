// Updates: the signed manifest, DNS, URLs and HTTP headers, the home-screen dialog, the build line.
#include "ui.hpp"
#include "updater.hpp"
#include <cstdio>
#include <cstdlib>
#include <string>
using namespace amalthea;
static void check(bool b,const char*m){if(!b){fprintf(stderr,"FAIL: %s\n",m);exit(1);}}
static std::string unhex(const char *h){std::string o;for(;h[0]&&h[1];h+=2)o+=char(std::stoi(std::string(h,2),nullptr,16));return o;}
// A throwaway key (not the release key): its public half, a manifest and its signature.
static const char *TestKey=
  "-----BEGIN PUBLIC KEY-----\n"
  "MFkwEwYHKoZIzj0CAQYIKoZIzj0DAQcDQgAE5NbJsZOew/Hvtiz/e8J/Shyg6MSm\n"
  "+UITzKGzgA9vR0fv+RL7B/Epk1IpC6Ew8iFT57/EF5jJhCWWTmA8bgXJjA==\n"
  "-----END PUBLIC KEY-----\n";
static const std::string Manifest=
  "{\"build\":78,\"date\":\"2026-12-02\",\"app\":\"https://github.com/nzimas/amalthea/releases/download/build-78/amalthea-78-app\","
  "\"size\":6932936,\"sha256\":\"2d711642b726b04401627ca9fbac32f5c8530fb1903cc4db02258717921a4881\","
  "\"root\":\"ede8cfb1a225cba670cda4c288901f043ef53f74b2322c7a585317f04ff1eb37\"}\n";
static const std::string Signature=unhex("304502203d35ccd60e9190be50f85388db70a62af8c7f09320aa720e62a64f2975643cb0022100eac6cbc08fb7f43b0ea16e93f2a4f4858df814233463a149b75fe31cc4ffa6e3");
int main(int argc,char**argv){
  // Signatures: the right key accepts, a changed byte or another key refuses.
  check(update::verify(Manifest,Signature,TestKey),"a signed manifest verifies");
  {auto tampered=Manifest;tampered[10]='9';check(!update::verify(tampered,Signature,TestKey),"a changed manifest is refused");}
  check(!update::verify(Manifest,Signature),"the release key refuses another key's signature");
  check(!update::verify(Manifest,"",TestKey),"no signature: refused");
  // The manifest.
  {UpdateInfo u;check(update::parseManifest(Manifest,u),"manifest parsed");
   check(u.build==78&&u.date=="2026-12-02"&&u.size==6932936&&u.sha256.size()==64&&u.url.rfind("https://github.com/",0)==0&&u.root.size()==64,"manifest fields");
   UpdateInfo bad;
   check(!update::parseManifest("{\"build\":78}",bad),"incomplete manifest refused");
   auto http=Manifest;http.replace(http.find("https"),5,"http");check(!update::parseManifest(http,bad),"a plain-HTTP address refused");
   auto shortHash=Manifest;shortHash.replace(shortHash.find("2d7116"),6,"");check(!update::parseManifest(shortHash,bad),"a malformed hash refused");
   // the Brick Pro's root, its own field; absent in older manifests
   check(u.rootPro.empty(),"no Brick Pro root in an older manifest");
   auto pro=Manifest;pro.insert(pro.rfind('}'),",\"root_tg4040\":\"0da0c62d00000000000000000000000000000000000000000000000000000000\"");
   UpdateInfo p;check(update::parseManifest(pro,p)&&p.rootPro.rfind("0da0c62d",0)==0&&p.root==u.root,"the Brick Pro's root parsed beside the Brick's");
   auto badPro=pro;badPro.replace(badPro.find("0da0c62d"),8,"0DA0");check(!update::parseManifest(badPro,bad),"a malformed Brick Pro root refused");}
  check(update::sha256("x")=="2d711642b726b04401627ca9fbac32f5c8530fb1903cc4db02258717921a4881","SHA-256");
  check(update::formatDate("2026-12-01")=="1 DEC 2026"&&update::formatDate("2027-03-15")=="15 MAR 2027","release dates");
  // DNS: a query for github.com, and an answer with a CNAME then the A record.
  {auto q=update::dnsQuery(0x1234,"github.com");check(q.size()==12+12+4&&q[2]==1&&q[12]==6&&q[19]==3,"DNS query");
   std::vector<uint8_t> a(q);a[2]=0x81;a[3]=0x80;a[7]=2;
   for(uint8_t b:{0xc0,12, 0,5, 0,1, 0,0,0,60, 0,2, 0xc0,12})a.push_back(b);         // CNAME (pointing back, as a name)
   for(uint8_t b:{0xc0,12, 0,1, 0,1, 0,0,0,60, 0,4, 140,82,121,4})a.push_back(b);   // A 140.82.121.4
   auto list=update::dnsAnswer(a.data(),a.size(),0x1234);check(list.size()==1&&list[0]==0x8c527904u,"DNS answer: the A record after a CNAME");
   check(update::dnsAnswer(a.data(),a.size(),0x9999).empty(),"another query's answer ignored");}
  // URLs and headers.
  {std::string h,p;int port;check(update::splitUrl("https://github.com/nzimas/amalthea/releases/latest/download/update.json",h,p,port)&&h=="github.com"&&p=="/nzimas/amalthea/releases/latest/download/update.json"&&port==443,"URL split");
   check(!update::splitUrl("http://github.com/",h,p,port),"plain HTTP refused");
   update::Response r;check(!update::parseHeaders("HTTP/1.1 302 Found\r\nLocation: x",r),"headers wait for the blank line");
   {const std::string text="HTTP/1.1 302 Found\r\nlocation: https://objects.example/a\r\nContent-Length: 0\r\n\r\nrest";
    check(update::parseHeaders(text,r)&&r.status==302&&r.location=="https://objects.example/a"&&r.length==0&&r.headerEnd==text.find("rest"),"redirect headers");}
   check(update::parseHeaders("HTTP/1.1 200 OK\r\nTransfer-Encoding: chunked\r\n\r\n",r)&&r.status==200&&r.chunked,"chunked body");}
  // The dialog on the home screen: YES / NO, Enter answers; NO waits for the next start.
  {Editor e;e.page=Page::Appliances;e.splash=false;
   e.update.state=Editor::UpdateOffer::Offered;e.update.available=AMALTHEA_BUILD+1;e.update.date="2 DEC 2026";
   if(argc>1){Canvas c(1024,768);AudioStats st;drawUI(c,e,st);writePPM(c,std::string(argv[1])+"/update.ppm");}
   auto item=e.applianceItem;e.action(Action::Down);check(e.applianceItem==item&&e.update.state==Editor::UpdateOffer::Offered,"the dialog holds the keys");
   e.action(Action::Right);check(!e.update.yes,"right: NO");e.action(Action::Enter);check(e.update.state==Editor::UpdateOffer::None&&!e.update.accepted,"NO closes it");
   e.update.state=Editor::UpdateOffer::Offered;e.update.yes=true;e.action(Action::Enter);
   check(e.update.state==Editor::UpdateOffer::Downloading&&e.update.accepted==1,"YES starts the download");
   e.update.progress=.4f;e.action(Action::Cancel);check(e.update.state==Editor::UpdateOffer::Downloading,"a download is not interrupted");
   if(argc>1){Canvas c(1024,768);AudioStats st;drawUI(c,e,st);writePPM(c,std::string(argv[1])+"/update-downloading.ppm");}
   e.update.state=Editor::UpdateOffer::NeedsInstaller;e.action(Action::Enter);check(e.update.state==Editor::UpdateOffer::None,"a new system: OK closes it");
   e.update.state=Editor::UpdateOffer::Offered;e.splash=true;e.action(Action::Enter);check(e.update.state==Editor::UpdateOffer::Offered,"not over the splash");}
  // DEVICE SETTINGS shows the build and its release date.
  {auto t=amaltheaBuildText();check(t.rfind("BUILD "+std::to_string(AMALTHEA_BUILD),0)==0&&t.size()>12,"the build line");
   if(argc>1){Editor e;e.page=Page::Device;Canvas c(1024,768);AudioStats st;drawUI(c,e,st);writePPM(c,std::string(argv[1])+"/device-build.ppm");}}
  puts("PASS: update manifest, signature, DNS, HTTP, dialog, build line");
}
