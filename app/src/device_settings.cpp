// Device preferences are independent of every live/saved musical session.
#include "core.hpp"
#include <cctype>
#include <cstdio>
#include <cstring>
#include <fstream>
#include <sstream>
#include <filesystem>
#include <fcntl.h>
#include <unistd.h>
namespace amalthea {
const std::array<FxType,GlobalInsertCount>&globalInsertTypes(){
 static const std::array<FxType,GlobalInsertCount>types={FxType::Clouds,FxType::AmpSim,FxType::Biztortion,FxType::Rotor,FxType::Space,FxType::Wavefold,FxType::Fuzz,FxType::Rectify,FxType::Filter,FxType::Tremolo,FxType::Stutter,FxType::QDelay,FxType::ChowMatrix,FxType::CrushClone,FxType::Frequalizer,FxType::Rings,FxType::Fracture2,FxType::CrazyIvan,FxType::Bitmurderer,FxType::LoFi,FxType::Flanger,FxType::Phaser,
  FxType::Oops,FxType::BufferOverride,FxType::Livecut,FxType::SupaTrigga,FxType::BeatRepeat,FxType::TimeShaper,FxType::Jumblr,FxType::Scrubby,FxType::Glitchlets,FxType::Skidder,
  FxType::Choppr,FxType::GateShaper,FxType::TremoSquare,FxType::Beads,FxType::Softcut,FxType::Transverb,FxType::GlitchShifter,FxType::PitchNasty,FxType::Amalgam,FxType::Geometer,FxType::MultiBandDistortion,FxType::Disintegrate,FxType::BitGlitter,FxType::Pafnuty,
  FxType::Cyanide,FxType::Polarizer,FxType::Angr,FxType::Warps,FxType::FreqShifter,FxType::BrokenFft,FxType::Treemonster,FxType::RingMod,FxType::Combulator,FxType::Resonator,FxType::Vocoder,FxType::Smr,FxType::RezSynth,FxType::TalkBox,FxType::MdaVocoder,FxType::RePsycho};return types;
}
namespace {
uint32_t checksum(const uint8_t*b,int count){uint32_t c=~0u;for(int n=0;n<count;n++){c^=b[n];for(int j=0;j<8;j++)c=(c>>1)^(0xedb88320u&-(c&1));}return ~c;}
std::bitset<128> mask(){std::bitset<128> m;for(auto type:globalInsertTypes())m.set(int(type));return m;}
}
// AMDV4: brightness, the disabled-insert bits (16 bytes), SCREEN OFF and POWER OFF minutes.
// AMDV1/AMDV2/AMDV3 stored 4/8/16 insert bytes and no minutes (they load with the defaults).
bool ensureFolder(const std::string&dir){
 if(dir.empty())return true;std::error_code ec;
 if(std::filesystem::is_directory(dir,ec))return true;
 std::filesystem::create_directories(dir,ec);
 return std::filesystem::is_directory(dir,ec);
}
static bool idleValid(const DeviceSettings&s){return s.screenMinutes>=ScreenOffMin&&s.screenMinutes<=ScreenOffMax&&s.powerMinutes>=PowerOffMin&&s.powerMinutes<=PowerOffMax&&s.powerMinutes>=s.screenMinutes;}
bool saveDeviceSettings(const DeviceSettings&s,const std::string&path,std::string&error){
 if(s.brightness>100||(s.disabledInserts&~mask()).any()||!idleValid(s)||!s.outboxSpeakers){error="INVALID DEVICE SETTINGS";return false;}
 // version 6: version 5 and one byte, USB AUDIO (version 5: version 4 and the OUTBOX 8 speakers)
 std::array<uint8_t,30>b{{'A','M','D','V',6,s.brightness}};for(int n=0;n<128;n++)if(s.disabledInserts[n])b[6+n/8]|=uint8_t(1<<(n%8));
 b[22]=s.screenMinutes;b[23]=s.powerMinutes;b[24]=s.outboxSpeakers;b[25]=s.usbAudio;
 auto crc=checksum(b.data(),26);for(int n=0;n<4;n++)b[26+n]=(crc>>(8*n))&255;
 auto dir=std::filesystem::path(path).parent_path();if(!ensureFolder(dir.string())){error="CANNOT CREATE DEVICE SETTINGS";return false;}
 auto tmp=path+".tmp";FILE*f=fopen(tmp.c_str(),"wb");if(!f){error="CANNOT OPEN DEVICE SETTINGS";return false;}
 bool ok=fwrite(b.data(),1,b.size(),f)==b.size()&&fflush(f)==0&&fsync(fileno(f))==0;if(fclose(f))ok=false;if(ok)ok=rename(tmp.c_str(),path.c_str())==0;
 if(!ok){remove(tmp.c_str());error="DEVICE SETTINGS SAVE FAILED";return false;}
 int fd=open(dir.empty()?".":dir.c_str(),O_RDONLY);if(fd>=0){fsync(fd);close(fd);}return true;
}
bool loadDeviceSettings(DeviceSettings&out,const std::string&path,std::string&error){
 FILE*f=fopen(path.c_str(),"rb");if(!f){error="CANNOT OPEN DEVICE SETTINGS";return false;}
 std::array<uint8_t,30>b{};size_t length=fread(b.data(),1,b.size(),f);bool ok=fgetc(f)==EOF;fclose(f);
 int bytes=b[4]==1?4:b[4]==2?8:16, payload=6+bytes+(b[4]>=4?2:0)+(b[4]>=5?1:0)+(b[4]>=6?1:0);
 uint32_t stored=0;for(int n=0;n<4;n++)stored|=uint32_t(b[payload+n])<<(8*n);
 DeviceSettings s;s.brightness=b[5];for(int n=0;n<bytes*8;n++)if(b[6+n/8]>>(n%8)&1)s.disabledInserts.set(n);
 if(b[4]>=4){s.screenMinutes=b[22];s.powerMinutes=b[23];}
 if(b[4]>=5)s.outboxSpeakers=b[24];
 if(b[4]>=6){if(b[25]>1)ok=false;s.usbAudio=b[25]==1;}
 std::bitset<128> retired;for(auto t:{FxType::Diode,FxType::Rat,FxType::Lowpass,FxType::Highpass})retired.set(int(t));
 if(!ok||length!=size_t(payload+4)||b[0]!='A'||b[1]!='M'||b[2]!='D'||b[3]!='V'||b[4]<1||b[4]>6||!s.outboxSpeakers||stored!=checksum(b.data(),payload)||s.brightness>100||!idleValid(s)||(s.disabledInserts&~(mask()|retired)).any()){error="INVALID DEVICE SETTINGS";return false;}
 s.disabledInserts&=mask();
 out=s;return true;
}

// AMBT1, then one key=value per line. Unknown keys are ignored, so later builds can add some.
bool saveBluetoothSettings(const BluetoothSettings&s,const std::string&path,std::string&error){
 if(!s.remembered.empty()&&(s.remembered.size()!=17||s.remembered.find_first_of(" \n=")!=std::string::npos)){error="INVALID BLUETOOTH SETTINGS";return false;}
 for(auto&sp:s.speakers)if(sp.size()!=17||sp.find_first_of(" \n=")!=std::string::npos){error="INVALID BLUETOOTH SETTINGS";return false;}
 std::ostringstream o;
 o<<"AMBT1\nenabled="<<s.enabled<<"\nclock="<<s.clockOut<<"\nnotes="<<s.notesOut<<"\nfollow="<<s.followClock<<"\n";
 if(!s.remembered.empty())o<<"remember="<<s.remembered<<" "<<int(s.rememberedType)<<"\n";
 for(auto&sp:s.speakers)o<<"speaker="<<sp<<"\n";   // (one line each: a file of one speaker reads as before)
 auto text=o.str();
 auto dir=std::filesystem::path(path).parent_path();if(!ensureFolder(dir.string())){error="CANNOT CREATE BLUETOOTH SETTINGS";return false;}
 auto tmp=path+".tmp";FILE*f=fopen(tmp.c_str(),"wb");if(!f){error="CANNOT OPEN BLUETOOTH SETTINGS";return false;}
 bool ok=fwrite(text.data(),1,text.size(),f)==text.size()&&fflush(f)==0&&fsync(fileno(f))==0;if(fclose(f))ok=false;if(ok)ok=rename(tmp.c_str(),path.c_str())==0;
 if(!ok){remove(tmp.c_str());error="BLUETOOTH SETTINGS SAVE FAILED";return false;}
 int fd=open(dir.empty()?".":dir.c_str(),O_RDONLY);if(fd>=0){fsync(fd);close(fd);}return true;
}
bool loadBluetoothSettings(BluetoothSettings&out,const std::string&path,std::string&error){
 std::ifstream f(path);if(!f){error="CANNOT OPEN BLUETOOTH SETTINGS";return false;}
 std::string line;if(!std::getline(f,line)||line!="AMBT1"){error="INVALID BLUETOOTH SETTINGS";return false;}
 BluetoothSettings s;
 while(std::getline(f,line)){
  auto eq=line.find('=');if(eq==std::string::npos)continue;
  auto key=line.substr(0,eq),value=line.substr(eq+1);
  if(key=="enabled")s.enabled=value=="1";
  else if(key=="clock")s.clockOut=value=="1";
  else if(key=="notes")s.notesOut=value=="1";
  else if(key=="follow")s.followClock=value=="1";
  else if(key=="speaker"){if(value.size()==17&&s.speakers.size()<2&&std::find(s.speakers.begin(),s.speakers.end(),value)==s.speakers.end())s.speakers.push_back(value);}
  else if(key=="remember"){
   auto space=value.find(' ');auto address=value.substr(0,space);
   int type=space==std::string::npos?1:std::atoi(value.c_str()+space+1);
   if(address.size()==17&&(type==1||type==2)){s.remembered=address;s.rememberedType=uint8_t(type);}
  }
 }
 out=s;return true;
}

// AMWF1, then one key=value per line (the network name and the passphrase as hex). Readable by
// root only: the passphrase is the network's.
bool saveWifiSettings(const WifiSettings&s,const std::string&path,std::string&error){
 auto hex=[](const std::string&v){static const char d[]="0123456789abcdef";std::string o;for(uint8_t c:v){o+=d[c>>4];o+=d[c&15];}return o;};
 std::ostringstream o;o<<"AMWF1\nenabled="<<s.enabled<<"\nssid="<<hex(s.ssid)<<"\npass="<<hex(s.passphrase)<<"\n";
 auto text=o.str();
 auto dir=std::filesystem::path(path).parent_path();if(!ensureFolder(dir.string())){error="CANNOT CREATE WI-FI SETTINGS";return false;}
 auto tmp=path+".tmp";int fd=open(tmp.c_str(),O_WRONLY|O_CREAT|O_TRUNC,0600);if(fd<0){error="CANNOT OPEN WI-FI SETTINGS";return false;}
 bool ok=write(fd,text.data(),text.size())==ssize_t(text.size())&&fsync(fd)==0;if(close(fd))ok=false;if(ok)ok=rename(tmp.c_str(),path.c_str())==0;
 if(!ok){remove(tmp.c_str());error="WI-FI SETTINGS SAVE FAILED";return false;}
 int d=open(dir.empty()?".":dir.c_str(),O_RDONLY);if(d>=0){fsync(d);close(d);}return true;
}
bool loadWifiSettings(WifiSettings&out,const std::string&path,std::string&error){
 std::ifstream f(path);if(!f){error="CANNOT OPEN WI-FI SETTINGS";return false;}
 std::string line;if(!std::getline(f,line)||line!="AMWF1"){error="INVALID WI-FI SETTINGS";return false;}
 auto unhex=[](const std::string&v,std::string&o){if(v.size()%2)return false;o.clear();
   for(size_t i=0;i<v.size();i+=2){if(!std::isxdigit(uint8_t(v[i]))||!std::isxdigit(uint8_t(v[i+1])))return false;o+=char(std::stoi(v.substr(i,2),nullptr,16));}return true;};
 WifiSettings s;
 while(std::getline(f,line)){
  auto eq=line.find('=');if(eq==std::string::npos)continue;
  auto key=line.substr(0,eq),value=line.substr(eq+1);
  if(key=="enabled")s.enabled=value=="1";
  else if(key=="ssid"&&!unhex(value,s.ssid)){error="INVALID WI-FI SETTINGS";return false;}
  else if(key=="pass"&&!unhex(value,s.passphrase)){error="INVALID WI-FI SETTINGS";return false;}
 }
 if(s.ssid.size()>32||s.passphrase.size()>63){error="INVALID WI-FI SETTINGS";return false;}
 out=s;return true;
}
}
