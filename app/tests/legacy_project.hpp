#pragma once
#include "core.hpp"
namespace amalthea {
inline void legacyCrc(std::vector<uint8_t> &b){uint32_t crc=~0u;for(size_t i=12;i<b.size();i++){crc^=b[i];for(int j=0;j<8;j++)crc=(crc>>1)^(0xedb88320u&uint32_t(-int(crc&1)));}crc=~crc;for(int j=0;j<4;j++)b[8+j]=(crc>>(8*j))&255;}
// A current payload as AMAL42 wrote it, without the twenty-first slot (AMAL43), as AMAL41 did, without the twentieth (AMAL42), as AMAL40 did, without the nineteenth (AMAL41), as AMAL39 did, without the eighteenth slot (AMAL40), as AMAL38 did, without the seventeenth either, and as AMAL37 did, without the sixteenth (fixtures that need these play none of them).
inline std::vector<uint8_t> twentySlotBytes(std::vector<uint8_t> b){if(b[4]==43){b.erase(b.end()-Tracks-5*(1+Tracks),b.end()-Tracks);b[4]=42;legacyCrc(b);}return b;}   // (the tracks' ownership bytes follow it)
inline std::vector<uint8_t> nineteenSlotBytes(std::vector<uint8_t> b){b=twentySlotBytes(std::move(b));if(b[4]==42){b.erase(b.end()-Tracks-5*(1+Tracks),b.end()-Tracks);b[4]=41;legacyCrc(b);}return b;}   // (the tracks' ownership bytes follow it)
inline std::vector<uint8_t> eighteenSlotBytes(std::vector<uint8_t> b){b=nineteenSlotBytes(std::move(b));if(b[4]==41){b.erase(b.end()-Tracks-5*(1+Tracks),b.end()-Tracks);b[4]=40;legacyCrc(b);}return b;}
inline std::vector<uint8_t> seventeenSlotBytes(std::vector<uint8_t> b){b=eighteenSlotBytes(std::move(b));if(b[4]==40){b.erase(b.end()-Tracks-5*(1+Tracks),b.end()-Tracks);b[4]=39;legacyCrc(b);}return b;}
inline std::vector<uint8_t> sixteenSlotBytes(std::vector<uint8_t> b){b=seventeenSlotBytes(std::move(b));if(b[4]==39){b.resize(b.size()-5*(1+Tracks)-Tracks);b[4]=38;legacyCrc(b);}return b;}
inline std::vector<uint8_t> fifteenSlotBytes(std::vector<uint8_t> b){b=sixteenSlotBytes(std::move(b));if(b[4]==38){b.resize(b.size()-5*(1+Tracks));b[4]=37;legacyCrc(b);}return b;}
// A fifteen-slot payload rewritten as AMAL25 with the twelve slots it had
// before OBRADOR, RINGS and PLAITS. Other payloads are returned unchanged.
inline std::vector<uint8_t> twelveSlotBytes(std::vector<uint8_t> b) {
 b=fifteenSlotBytes(std::move(b));
 if(b[4]==37){b.resize(b.size()-2);b[4]=36;}   // the compressor's ON / OFF and MAKEUP (AMAL37)
 if(b[4]==36){b.resize(b.size()-Tracks);b[4]=35;}   // the tracks' OUT (AMAL36; fixtures hold none)
 if(b[4]==35){b.resize(b.size()-2);b[4]=34;}   // RANDOM EVERY STEP (AMAL35; fixtures hold none)
 if(b[4]==34){b.resize(b.size()-2);b[4]=33;}   // FX LFOs (AMAL34; fixtures hold none)
 if(b[4]==33){b.resize(b.size()-2);b[4]=32;}   // MOD REPEATS (AMAL33; fixtures hold none)
 if(b[4]==32){b.resize(b.size()-Tracks*3-4);b[4]=31;}   // the MOD 2 column (AMAL32; fixtures hold no cells)
 if(b[4]==31){b.resize(b.size()-5);b[4]=30;}   // CHORD and ARP MOD cells (AMAL31; fixtures hold none)
 if(b[4]==30){b.resize(b.size()-3);b[4]=29;}   // SHUFFLE MOD cells (AMAL30; fixtures hold none)
 if(b[4]==29){b.resize(b.size()-2);b[4]=28;}   // RANDOM MOD targets (AMAL29; fixtures hold none)
 if(b[4]==28){b.resize(b.size()-2);b[4]=27;}   // per-parameter conditions (AMAL28; fixtures hold none)
 if(b[4]==27){b.resize(b.size()-2);b[4]=26;}   // RANDOM FX cells (AMAL27; fixtures hold none)
 if(b[4]!=26)return b;
 constexpr int Old=12;
 const size_t patches=12+8+Tracks*(3+MaxRows*11)+2;
 const size_t macroBytes=MacroCount*MacroParameters+Tracks*(MacroCount+1+MacroCount*MacroParameters);
 const size_t tp=patches+BankSlots*5+MasterModules*4+Tracks*6+Tracks*2*InsertSettingsBytes+Tracks*6*3+4+Tracks*2*7+4+macroBytes+EventConditionBytes;
 for(int t=Tracks-1;t>=0;t--){
  size_t i=tp+t*(2+BankSlots*5);
  b[i+1]&=uint8_t((1u<<(Old-8))-1);
  b.erase(b.begin()+i+2+Old*5,b.begin()+i+2+BankSlots*5);
 }
 b.erase(b.begin()+patches+Old*5,b.begin()+patches+BankSlots*5);
 for(int t=0;t<Tracks;t++)for(int r=0;r<MaxRows;r++){
  auto i=12+8+t*(3+MaxRows*11)+3+r*11+2;
  if(b[i]!=NoInstrument&&b[i]>=Old)b[i]=Old-1;
 }
 const size_t settings=patches+Old*5+MasterModules*4;
 for(int t=0;t<Tracks;t++)if(b[settings+t*6+3]>=Old)b[settings+t*6+3]=Old-1;
 b[4]=25;legacyCrc(b);
 return b;
}
constexpr int LegacyTrackPatchBytes=Tracks*(1+8*5);
inline std::vector<uint8_t> legacyBankBytes(std::vector<uint8_t> b) {
 b=twelveSlotBytes(b);constexpr int Instruments=12,TrackPatchBytes=Tracks*(2+Instruments*5);
 if(b[4]>=24)b.resize(b.size()-2); // row variations (AMAL24; fixtures hold none)
 if(b[4]>=23)b.resize(b.size()-2-Tracks*2*NativeCount*NativeParams); // native profiles (AMAL23)
 if(b[4]>=22)b.resize(b.size()-ModulationSettingsBytes); // flanger/phaser profiles
 if(b[4]>=21)b.resize(b.size()-Tracks*MaxRows*2); // FX lengths
 if(b[4]>=20)b.resize(b.size()-Tracks*MaxRows);   // note lengths
 if(b[4]>=19)b.resize(b.size()-2);   // compressor sidechain
 if(b[4]>=17)b.resize(b.size()-PortSettingsBytes);
 if(b[4]>=16)b.resize(b.size()-NoteLockBytes-FilterSettingsBytes);
 const size_t tail=b.size()-TrackPatchBytes;
 std::vector<uint8_t> banks;
 for(int t=0;t<Tracks;t++) {
  auto i=tail+t*(2+Instruments*5);
  banks.push_back(b[i]);
  banks.insert(banks.end(),b.begin()+i+2,b.begin()+i+2+8*5);
 }
 b.resize(tail);b.insert(b.end(),banks.begin(),banks.end());
 const size_t patches=12+8+Tracks*(3+MaxRows*11)+2;
 b.erase(b.begin()+patches+8*5,b.begin()+patches+Instruments*5);
 // Old fixtures have only eight instrument numbers.
 for(int t=0;t<Tracks;t++)for(int r=0;r<MaxRows;r++){
  auto i=12+8+t*(3+MaxRows*11)+3+r*11+2;
  if(b[i]!=NoInstrument)b[i]%=8;
 }
 const size_t settings=patches+8*5+MasterModules*4;
 for(int t=0;t<Tracks;t++)b[settings+t*6+3]%=8;
 b[4]=14;
 uint32_t crc=~0u;for(size_t i=12;i<b.size();i++){crc^=b[i];for(int j=0;j<8;j++)crc=(crc>>1)^(0xedb88320u&uint32_t(-int(crc&1)));}
 crc=~crc;for(int j=0;j<4;j++)b[8+j]=(crc>>(8*j))&255;
 return b;
}
// A current payload rewritten as AMAL17 with eleven instrument slots.
inline std::vector<uint8_t> elevenSlotBytes(std::vector<uint8_t> b) {
 b=twelveSlotBytes(b);constexpr int Instruments=12,TrackPatchBytes=Tracks*(2+Instruments*5);
 if(b[4]>=24)b.resize(b.size()-2); // row variations (AMAL24; fixtures hold none)
 if(b[4]>=23)b.resize(b.size()-2-Tracks*2*NativeCount*NativeParams); // native profiles (AMAL23)
 if(b[4]>=22)b.resize(b.size()-ModulationSettingsBytes); // flanger/phaser profiles (AMAL22)
 if(b[4]>=21)b.resize(b.size()-Tracks*MaxRows*2); // FX lengths (AMAL21)
 if(b[4]>=20)b.resize(b.size()-Tracks*MaxRows);   // note lengths (AMAL20)
 if(b[4]>=19)b.resize(b.size()-2);   // compressor sidechain (AMAL19)
 const size_t after=NoteLockBytes+FilterSettingsBytes+PortSettingsBytes;
 const size_t tp=b.size()-after-TrackPatchBytes;
 for(int t=Tracks-1;t>=0;t--){
  size_t i=tp+t*(2+Instruments*5);
  b[i+1]&=uint8_t(~(1u<<(11-8)));
  b.erase(b.begin()+i+2+11*5,b.begin()+i+2+12*5);
 }
 const size_t patches=12+8+Tracks*(3+MaxRows*11)+2;
 b.erase(b.begin()+patches+11*5,b.begin()+patches+12*5);
 for(int t=0;t<Tracks;t++)for(int r=0;r<MaxRows;r++){
  auto i=12+8+t*(3+MaxRows*11)+3+r*11+2;
  if(b[i]!=NoInstrument&&b[i]>=11)b[i]=10;
 }
 const size_t settings=patches+11*5+MasterModules*4;
 for(int t=0;t<Tracks;t++)if(b[settings+t*6+3]>=11)b[settings+t*6+3]=10;
 b[4]=17;
 uint32_t crc=~0u;for(size_t i=12;i<b.size();i++){crc^=b[i];for(int j=0;j<8;j++)crc=(crc>>1)^(0xedb88320u&uint32_t(-int(crc&1)));}
 crc=~crc;for(int j=0;j<4;j++)b[8+j]=(crc>>(8*j))&255;
 return b;
}
}
