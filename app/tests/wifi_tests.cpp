// Wi-Fi: scan parsing, DHCP packets, the settings file, the WI-FI page and its password keyboard.
#include "ui.hpp"
#include "wifi.hpp"
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <string>
#include <sys/stat.h>
#include <chrono>
#include <thread>
using namespace amalthea;
static void check(bool b,const char*m){if(!b){fprintf(stderr,"FAIL: %s\n",m);exit(1);}}
int main(int argc,char**argv){
  // wpa_supplicant's escaped names, and SCAN_RESULTS.
  check(wifi::unescape("caf\\xc3\\xa9 \\\"x\\\" a\\\\b")=="caf\xc3\xa9 \"x\" a\\b","escaped names back to bytes");
  check(wifi::unhex(wifi::hex(std::string("a\0b\xff",4)))==std::string("a\0b\xff",4)&&wifi::unhex("abc").empty()&&wifi::unhex("zz").empty(),"hex both ways");
  {auto list=wifi::parseScan(
     "bssid / frequency / signal level / flags / ssid\n"
     "aa:bb:cc:dd:ee:01\t2412\t-71\t[WPA2-PSK-CCMP][ESS]\tHome\n"
     "aa:bb:cc:dd:ee:02\t5180\t-48\t[WPA2-PSK-CCMP][ESS]\tHome\n"
     "aa:bb:cc:dd:ee:03\t2437\t-60\t[ESS]\tCafe\n"
     "aa:bb:cc:dd:ee:04\t2462\t-55\t[WPA2-EAP-CCMP][ESS]\tWork\n"
     "aa:bb:cc:dd:ee:05\t2462\t-40\t[WEP][ESS]\tOld\n"
     "aa:bb:cc:dd:ee:06\t2462\t-30\t[WPA2-PSK-CCMP][ESS]\t\n"
     "aa:bb:cc:dd:ee:07\t2462\t-80\t[WPA2-PSK-CCMP][ESS]\t\\x00\\x00\n");
   check(list.size()==4,"one entry per name; hidden networks dropped");
   check(list[0].ssid=="Old"&&!list[0].supported&&list[0].secured,"WEP: listed, not offered");
   check(list[1].ssid=="Home"&&list[1].signal==-48&&list[1].secured&&list[1].supported,"the strongest of a name, WPA2 personal offered");
   check(list[2].ssid=="Work"&&!list[2].supported,"enterprise: not offered");
   check(list[3].ssid=="Cafe"&&!list[3].secured&&list[3].supported,"open network");}
  check(wifi::validPassphrase("")&&wifi::validPassphrase("12345678")&&!wifi::validPassphrase("1234567")&&!wifi::validPassphrase(std::string(64,'a'))&&!wifi::validPassphrase("abc\ndefgh"),"WPA passphrases: 8 .. 63 printable");
  // DHCP: the request carries the broadcast flag and our address; an ACK reads back.
  {const uint8_t mac[6]={2,0,0,0,0,7};auto d=wifi::dhcpPacket(1,0x1234,mac,0,0,0);
   check(d.size()>=300&&d[0]==1&&d[10]==0x80&&!std::memcmp(&d[28],mac,6)&&d[240]==53&&d[242]==1,"DISCOVER: broadcast reply asked, our hardware address");
   auto r=wifi::dhcpPacket(3,0x1234,mac,0xc0a8010au,0xc0a80101u,0);bool req=false,srv=false;
   for(size_t i=240;i+1<r.size()&&r[i]!=255;i+=2+r[i+1]){req|=r[i]==50;srv|=r[i]==54;}
   check(req&&srv,"REQUEST names the offered address and the server");
   std::vector<uint8_t> ack(240,0);ack[0]=2;ack[4]=0;ack[5]=0;ack[6]=0x12;ack[7]=0x34;std::memcpy(&ack[28],mac,6);
   ack[16]=192;ack[17]=168;ack[18]=1;ack[19]=10;ack[236]=99;ack[237]=130;ack[238]=83;ack[239]=99;
   for(uint8_t b:{53,1,5, 1,4,255,255,255,0, 3,4,192,168,1,1, 6,8,1,1,1,1,8,8,8,8, 51,4,0,0,14,16, 54,4,192,168,1,1, 255})ack.push_back(b);
   wifi::Lease l;check(wifi::parseDhcp(ack.data(),ack.size(),0x1234,mac,l),"ACK parsed");
   check(l.type==5&&l.address==0xc0a8010au&&l.mask==0xffffff00u&&l.router==0xc0a80101u&&l.seconds==3600&&l.renew==1800&&l.dns.size()==2,"ACK: address, mask, router, DNS, lease (renewal at half)");
   check(wifi::dotted(l.address)=="192.168.1.10","dotted");
   check(!wifi::parseDhcp(ack.data(),ack.size(),0x9999,mac,l),"another transaction ignored");}
  // The settings file: round trip, root only.
  {auto dir=std::filesystem::temp_directory_path()/"amalthea-wifi-test";std::filesystem::create_directories(dir);auto path=(dir/"wifi.amalthea").string();
   WifiSettings s;s.enabled=true;s.ssid=std::string("Na\"me\n\x01",7);s.passphrase="pass word=1";std::string err;
   check(saveWifiSettings(s,path,err),"settings saved");
   struct stat st;check(stat(path.c_str(),&st)==0&&(st.st_mode&077)==0,"readable by its owner only");
   WifiSettings back;check(loadWifiSettings(back,path,err)&&back==s,"settings round trip (any bytes)");
   std::filesystem::remove_all(dir);}
  // DEVICE SETTINGS > WI-FI: on, a network, the keyboard, OK joins; Enter on it forgets it.
  {Editor e;e.page=Page::Device;
   for(int i=0;i<4;i++)e.action(Action::Down);check(e.deviceItem==4,"down four times reaches WI-FI");
   e.action(Action::Down);check(e.deviceItem==5,"then FIND UPDATE");e.action(Action::Down);check(e.deviceItem==0,"and wraps");e.action(Action::Up);check(e.deviceItem==5,"up wraps back");e.action(Action::Up);
   e.action(Action::Enter);check(e.page==Page::Wifi&&e.wifiItem==0,"Enter opens WI-FI");
   e.action(Action::Enter);check(e.wifi.enabled,"Enter turns it on");
   e.wifiView.power=WifiView::On;e.wifiView.networks={{"Home",-50,true,true},{"Cafe",-60,false,true},{"Work",-55,true,false}};
   e.action(Action::Down);e.action(Action::Enter);check(e.page==Page::WifiPassword&&e.wifiKeyboard.network=="Home","a secured network asks for its password");
   // Type "Qw1!": page 2 (ABC) row 1 "Q"; back to abc for "w"; row 0 "1"; symbols "!".
   auto press=[&](Action a,int n=1){for(int i=0;i<n;i++)e.action(a);};
   auto&k=e.wifiKeyboard;
   press(Action::Down,4);check(k.row==WifiKeyRows&&k.column==0,"down to the wide keys");
   press(Action::Enter);check(k.page==1,"the page key: capitals");
   press(Action::Up,3);check(k.row==1,"up to the letters");
   while(k.column)press(Action::Left);press(Action::Enter);check(k.typed=="Q","Q typed");
   press(Action::Down,3);while(k.column)press(Action::Left);press(Action::Enter);press(Action::Enter);check(k.page==0,"page key twice more: symbols, then small letters");
   press(Action::Up,3);press(Action::Right);press(Action::Enter);check(k.typed=="Qw","w typed");
   press(Action::Up);while(k.column)press(Action::Left);press(Action::Enter);check(k.typed=="Qw1","1 typed");
   press(Action::Down,4);while(k.column!=WifiKeyDelete)press(Action::Right);press(Action::Enter);check(k.typed=="Qw","DEL");
   press(Action::Right);press(Action::Enter);check(e.page==Page::WifiPassword&&e.notice.find("8 CHARACTERS")!=std::string::npos,"OK refuses a short password");
   k.typed="correct horse";e.notice.clear();
   if(argc>1){Canvas c(1024,768);AudioStats st;drawUI(c,e,st);writePPM(c,std::string(argv[1])+"/wifi-password.ppm");}
   auto joins=e.wifiJoins;press(Action::Enter);
   check(e.page==Page::Wifi&&e.wifi.ssid=="Home"&&e.wifi.passphrase=="correct horse"&&e.wifiJoins==joins+1,"OK joins: the network and its password kept");
   e.wifiView.link=WifiView::Connected;e.wifiView.address="192.168.1.23";e.wifiView.signal=-52;e.notice.clear();
   if(argc>1){Canvas c(1024,768);AudioStats st;e.wifiItem=1;drawUI(c,e,st);writePPM(c,std::string(argv[1])+"/wifi.ppm");
     Editor d=e;d.page=Page::Device;d.deviceItem=4;Canvas c2(1024,768);drawUI(c2,d,st);writePPM(c2,std::string(argv[1])+"/wifi-device.ppm");}
   e.wifiItem=0;press(Action::Down,3);press(Action::Enter);check(e.notice.find("NOT SUPPORTED")!=std::string::npos&&e.wifi.ssid=="Home","an enterprise network is refused");
   press(Action::Up);press(Action::Enter);check(e.wifi.ssid=="Cafe"&&e.wifi.passphrase.empty()&&e.page==Page::Wifi,"an open network joins at once");
   press(Action::Enter);check(e.wifi.ssid.empty()&&e.wifiJoins==joins+3,"Enter on the network in use forgets it");
   press(Action::Up,2);press(Action::Enter);check(!e.wifi.enabled,"Enter on WI-FI turns it off");
   e.action(Action::Cancel);check(e.page==Page::Device&&e.deviceItem==4,"back to DEVICE SETTINGS");
   e.page=Page::WifiPassword;e.action(Action::Cancel);check(e.page==Page::Wifi&&e.wifiKeyboard.typed.empty(),"Cancel on the keyboard drops what was typed");}
  // Host builds have no radio: turning it on says so.
  // No radio here (or no files, in the Brick build's container): turning it on fails, saying so.
  {Wifi w("/nonexistent");w.enable(true);
   for(int i=0;i<100&&w.status().power!=WifiStatus::Power::Failed;i++)std::this_thread::sleep_for(std::chrono::milliseconds(50));
   check(w.status().power==WifiStatus::Power::Failed&&!w.status().failure.empty(),"no radio: a failure, with its reason");}
  puts("PASS: Wi-Fi scan, DHCP, settings, page and password keyboard");
}
