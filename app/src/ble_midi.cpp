#include "ble_midi.hpp"
#include <algorithm>
#include <cstring>
namespace amalthea::ble {

const std::array<uint8_t,16> MidiService{0x00,0xc7,0xc4,0x4e,0xe3,0x6c,0x51,0xa7,0x33,0x4b,0xe8,0xed,0x5a,0x0e,0xb8,0x03};
const std::array<uint8_t,16> MidiCharacteristic{0xf3,0x6b,0x10,0x9d,0x66,0xf2,0xa9,0xa1,0x12,0x41,0x68,0x38,0xdb,0xe5,0x72,0x77};

int messageLength(uint8_t s){
  if(s<0x80)return 0;
  if(s<0xc0||(s>=0xe0&&s<0xf0))return 3;
  if(s<0xe0)return 2;
  switch(s){case 0xf1:case 0xf3:return 2;case 0xf2:return 3;case 0xf0:case 0xf7:return 0;default:return 1;}
}

void Parser::run(const uint8_t *p,size_t n,const std::function<void(const Message &)> &sink){
  // Header: bit 7 set, bit 6 clear, then the timestamp's high six bits.
  if(n<2||!(p[0]&0x80)||(p[0]&0x40))return;
  high=p[0]&0x3f;running=0;need=0;have=0;   // a packet starts afresh; only SysEx continues
  bool afterStamp=false;int lastLow=-1;
  auto emit=[&](const uint8_t *b,size_t len){Message m;m.bytes.assign(b,b+len);m.timestamp=stamp;sink(m);};
  auto status=[&](uint8_t s){
    if(s==0xf0){sysex=true;overflow=false;sysexBytes.assign(1,0xf0);running=0;need=0;return;}
    int len=messageLength(s);
    if(s>=0xf0){running=0;if(len==1){emit(&s,1);need=0;return;}if(len==0){need=0;return;}}
    else running=s;
    message[0]=s;have=1;need=len-1;
  };
  auto data=[&](uint8_t b){
    if(need>0){message[have++]=b;if(--need==0)emit(message,size_t(have));return;}
    if(running){message[0]=running;message[1]=b;have=2;need=messageLength(running)-2;if(need==0)emit(message,2);}
  };
  for(size_t i=1;i<n;i++){
    uint8_t b=p[i];
    if(afterStamp){
      afterStamp=false;
      if(b>=0xf8){emit(&b,1);continue;}   // real-time, even inside another message
      if(sysex){
        if(b==0xf7){if(!overflow){sysexBytes.push_back(0xf7);emit(sysexBytes.data(),sysexBytes.size());}sysex=false;sysexBytes.clear();continue;}
        sysex=false;sysexBytes.clear();   // another status cuts the SysEx short: dropped
      }
      if(b&0x80){status(b);continue;}
      need=0;data(b);continue;            // running status under a new timestamp
    }
    if(b&0x80){
      int low=b&0x7f;if(lastLow>=0&&low<lastLow)high=(high+1)&0x3f;lastLow=low;
      stamp=uint16_t(high<<7|low);afterStamp=true;continue;
    }
    if(sysex){if(sysexBytes.size()<MaxSysex)sysexBytes.push_back(b);else overflow=true;continue;}
    data(b);
  }
}

bool Repeats::again(const Message &m){
  if(m.bytes.empty())return false;
  if(m.bytes[0]==0xf8){const bool same=tick==int(m.timestamp);tick=m.timestamp;return same;}
  if(m.bytes!=last){last=m.bytes;stamp=m.timestamp;run=0;return false;}
  const bool together=stamp==int(m.timestamp);stamp=m.timestamp;
  if(!together)run=0;else if(++run>=3)repeats=true;
  return together||repeats;
}

void Packer::add(const uint8_t *bytes,int n,uint32_t ms){
  if(n<=0)return;
  uint8_t high=uint8_t(0x80|((ms>>7)&0x3f)),low=uint8_t(0x80|(ms&0x7f));
  if(packets.empty()||packets.back()[0]!=high||packets.back().size()+1+size_t(n)>limit)packets.push_back({high});
  auto &p=packets.back();p.push_back(low);p.insert(p.end(),bytes,bytes+n);
}

namespace {
void put16(std::vector<uint8_t> &v,uint16_t x){v.push_back(uint8_t(x));v.push_back(uint8_t(x>>8));}
uint16_t get16(const uint8_t *p){return uint16_t(p[0]|p[1]<<8);}
struct Attribute { uint16_t handle; std::vector<uint8_t> type; std::vector<uint8_t> value; uint16_t groupEnd=0; };
std::vector<uint8_t> uuid16(uint16_t u){return {uint8_t(u),uint8_t(u>>8)};}
std::vector<Attribute> database(const std::string &name,bool subscribed){
  std::vector<uint8_t> midiDecl{0x16};   // read, write without response, notify
  put16(midiDecl,handle::MidiValue);midiDecl.insert(midiDecl.end(),MidiCharacteristic.begin(),MidiCharacteristic.end());
  return {
    {handle::Gap,uuid16(0x2800),uuid16(0x1800),handle::Appearance},
    {handle::NameDecl,uuid16(0x2803),{0x02,uint8_t(handle::Name),0,0x00,0x2a}},
    {handle::Name,uuid16(0x2a00),std::vector<uint8_t>(name.begin(),name.end())},
    {handle::AppearanceDecl,uuid16(0x2803),{0x02,uint8_t(handle::Appearance),0,0x01,0x2a}},
    {handle::Appearance,uuid16(0x2a01),{0,0}},
    {handle::Gatt,uuid16(0x2800),uuid16(0x1801),handle::Gatt},
    {handle::Midi,uuid16(0x2800),std::vector<uint8_t>(MidiService.begin(),MidiService.end()),handle::MidiConfig},
    {handle::MidiDecl,uuid16(0x2803),midiDecl},
    {handle::MidiValue,std::vector<uint8_t>(MidiCharacteristic.begin(),MidiCharacteristic.end()),{}},
    {handle::MidiConfig,uuid16(0x2902),{uint8_t(subscribed),0}},
  };
}
bool securityError(uint8_t code){return code==att::InsufficientAuthentication||code==att::InsufficientEncryption;}
}

Link::Link(Role r,std::string name,std::function<void(const std::vector<uint8_t>&)> send):role(r),localName(std::move(name)),out(std::move(send)){
  if(role==Role::Peripheral)state=State::Ready;
}

void Link::error(uint8_t request,uint16_t h,uint8_t code){std::vector<uint8_t> r{op::Error,request};put16(r,h);r.push_back(code);out(r);}

void Link::receive(const uint8_t *p,size_t n){
  if(!n)return;
  switch(p[0]){
    case op::Error:case op::MtuRsp:case op::FindInfoRsp:case op::FindByTypeRsp:case op::ReadByTypeRsp:
    case op::ReadRsp:case op::ReadBlobRsp:case op::ReadByGroupRsp:case op::WriteRsp:
      client(p,n);return;
    case op::Notify:case op::Indicate:
      if(n>=3&&valueHandle&&get16(p+1)==valueHandle&&midi)midi(p+3,n-3);
      if(p[0]==op::Indicate)out({op::Confirm});
      return;
    default:serve(p,n);
  }
}

void Link::serve(const uint8_t *p,size_t n){
  const uint8_t o=p[0];
  const size_t limit=mtu;
  auto db=database(localName,subscribed);
  auto range=[&](uint16_t &start,uint16_t &end)->bool{
    if(n<5){error(o,0,att::InvalidPdu);return false;}
    start=get16(p+1);end=get16(p+3);
    if(!start||start>end){error(o,start,att::InvalidHandle);return false;}
    return true;
  };
  auto find=[&](uint16_t h)->const Attribute*{for(auto &a:db)if(a.handle==h)return &a;return nullptr;};
  switch(o){
    case op::MtuReq:{
      if(n<3){error(o,0,att::InvalidPdu);return;}
      mtu=uint16_t(std::clamp<int>(get16(p+1),23,LocalMtu));
      std::vector<uint8_t> r{op::MtuRsp};put16(r,LocalMtu);out(r);return;
    }
    case op::FindInfoReq:{
      uint16_t start,end;if(!range(start,end))return;
      std::vector<uint8_t> r{op::FindInfoRsp,0};
      for(auto &a:db){
        if(a.handle<start||a.handle>end)continue;
        uint8_t format=a.type.size()==2?1:2;
        if(!r[1])r[1]=format;else if(r[1]!=format)break;
        if(r.size()+2+a.type.size()>limit)break;
        put16(r,a.handle);r.insert(r.end(),a.type.begin(),a.type.end());
      }
      if(!r[1]){error(o,start,att::AttributeNotFound);return;}
      out(r);return;
    }
    case op::FindByTypeReq:{
      uint16_t start,end;if(!range(start,end))return;
      if(n<7){error(o,start,att::InvalidPdu);return;}
      std::vector<uint8_t> type(p+5,p+7),value(p+7,p+n),r{op::FindByTypeRsp};
      for(auto &a:db){
        if(a.handle<start||a.handle>end||a.type!=type||a.value!=value)continue;
        if(r.size()+4>limit)break;
        put16(r,a.handle);put16(r,a.groupEnd?a.groupEnd:a.handle);
      }
      if(r.size()==1){error(o,start,att::AttributeNotFound);return;}
      out(r);return;
    }
    case op::ReadByTypeReq:case op::ReadByGroupReq:{
      uint16_t start,end;if(!range(start,end))return;
      if(n!=7&&n!=21){error(o,start,att::InvalidPdu);return;}
      std::vector<uint8_t> type(p+5,p+n);
      const bool group=o==op::ReadByGroupReq;
      if(group&&type!=uuid16(0x2800)){error(o,start,att::AttributeNotFound);return;}   // (no secondary services)
      std::vector<uint8_t> r{uint8_t(group?op::ReadByGroupRsp:op::ReadByTypeRsp),0};
      for(auto &a:db){
        if(a.handle<start||a.handle>end||a.type!=type)continue;
        size_t len=std::min<size_t>(a.value.size(),std::min<size_t>(limit-(group?6:4),group?251:253));
        size_t entry=len+(group?4:2);
        if(!r[1])r[1]=uint8_t(entry);else if(r[1]!=entry)break;
        if(r.size()+entry>limit)break;
        put16(r,a.handle);if(group)put16(r,a.groupEnd);
        r.insert(r.end(),a.value.begin(),a.value.begin()+long(len));
      }
      if(!r[1]){error(o,start,att::AttributeNotFound);return;}
      out(r);return;
    }
    case op::ReadReq:case op::ReadBlobReq:{
      if(n<(o==op::ReadReq?3u:5u)){error(o,0,att::InvalidPdu);return;}
      uint16_t h=get16(p+1),offset=o==op::ReadBlobReq?get16(p+3):0;
      auto a=find(h);if(!a){error(o,h,att::InvalidHandle);return;}
      if(offset>a->value.size()){error(o,h,att::InvalidOffset);return;}
      std::vector<uint8_t> r{uint8_t(o==op::ReadReq?op::ReadRsp:op::ReadBlobRsp)};
      r.insert(r.end(),a->value.begin()+offset,a->value.begin()+long(std::min(a->value.size(),offset+limit-1)));
      out(r);return;
    }
    case op::WriteReq:case op::WriteCmd:{
      const bool command=o==op::WriteCmd;
      if(n<3){if(!command)error(o,0,att::InvalidPdu);return;}
      uint16_t h=get16(p+1);
      if(h==handle::MidiConfig){if(n>=4)subscribed=p[3]&1;}
      else if(h==handle::MidiValue){if(midi&&n>3)midi(p+3,n-3);}
      else {if(!command)error(o,h,find(h)?att::WriteNotPermitted:att::InvalidHandle);return;}
      if(!command)out({op::WriteRsp});
      return;
    }
    case op::Confirm:return;
    default:
      if(!(o&0x40))error(o,0,att::RequestNotSupported);   // commands get no answer
  }
}

void Link::start(){
  if(role!=Role::Central)return;
  state=State::Discovering;valueHandle=configHandle=serviceStart=serviceEnd=0;
  step=Step::Mtu;waiting=true;
  std::vector<uint8_t> r{op::MtuReq};put16(r,LocalMtu);out(r);
}

void Link::next(){
  std::vector<uint8_t> r;
  switch(step){
    case Step::Service:r={op::FindByTypeReq};put16(r,1);put16(r,0xffff);put16(r,0x2800);r.insert(r.end(),MidiService.begin(),MidiService.end());break;
    case Step::Characteristics:r={op::ReadByTypeReq};put16(r,searchFrom);put16(r,serviceEnd);put16(r,0x2803);break;
    case Step::Descriptors:r={op::FindInfoReq};put16(r,searchFrom);put16(r,serviceEnd);break;
    case Step::Subscribe:r={op::WriteReq};put16(r,configHandle);r.push_back(1);r.push_back(0);state=State::Subscribing;break;
    default:return;
  }
  waiting=true;out(r);
}

void Link::askName(){
  if(role!=Role::Peripheral||waiting)return;
  step=Step::Name;waiting=true;
  std::vector<uint8_t> r{op::ReadByTypeReq};put16(r,1);put16(r,0xffff);put16(r,0x2a00);out(r);
}

void Link::client(const uint8_t *p,size_t n){
  if(!waiting)return;
  if(step==Step::Name){
    waiting=false;step=Step::Done;
    if(p[0]==op::ReadByTypeRsp&&n>4&&p[1]>2&&size_t(p[1])+2<=n){
      peerName.clear();
      for(size_t i=4;i<size_t(p[1])+2;i++){char c=char(p[i]);peerName+=c>='a'&&c<='z'?char(c-32):c>=32&&c<127?c:' ';}
      while(!peerName.empty()&&peerName.back()==' ')peerName.pop_back();
    }
    return;
  }
  if(role!=Role::Central)return;
  waiting=false;
  auto noMidi=[&]{state=State::NoMidi;step=Step::Done;};
  if(p[0]==op::Error){
    uint8_t code=n>=5?p[4]:0;
    if(securityError(code)){state=State::NeedsSecurity;step=Step::Done;return;}
    switch(step){
      case Step::Mtu:mtu=23;step=Step::Service;next();return;
      case Step::Characteristics:case Step::Service:noMidi();return;
      case Step::Descriptors:if(!configHandle)noMidi();else {step=Step::Subscribe;next();}return;
      default:noMidi();return;
    }
  }
  switch(step){
    case Step::Mtu:
      if(p[0]==op::MtuRsp&&n>=3)mtu=uint16_t(std::clamp<int>(get16(p+1),23,LocalMtu));
      step=Step::Service;next();return;
    case Step::Service:
      if(p[0]!=op::FindByTypeRsp||n<5){noMidi();return;}
      serviceStart=get16(p+1);serviceEnd=get16(p+3);
      if(serviceEnd<serviceStart){noMidi();return;}
      step=Step::Characteristics;searchFrom=serviceStart;next();return;
    case Step::Characteristics:{
      if(p[0]!=op::ReadByTypeRsp||n<2||p[1]<7){noMidi();return;}
      size_t len=p[1];uint16_t last=searchFrom;
      for(size_t i=2;i+len<=n;i+=len){
        last=get16(p+i);
        if(len==21&&std::equal(MidiCharacteristic.begin(),MidiCharacteristic.end(),p+i+5)){valueHandle=get16(p+i+3);break;}
      }
      if(valueHandle){
        if(valueHandle>=serviceEnd){noMidi();return;}
        step=Step::Descriptors;searchFrom=uint16_t(valueHandle+1);next();return;
      }
      if(last>=serviceEnd){noMidi();return;}
      searchFrom=uint16_t(last+1);next();return;
    }
    case Step::Descriptors:{
      if(p[0]!=op::FindInfoRsp||n<2){noMidi();return;}
      size_t entry=p[1]==1?4:18;uint16_t last=searchFrom;
      for(size_t i=2;i+entry<=n;i+=entry){
        uint16_t h=get16(p+i);
        if(entry==4&&get16(p+i+2)==0x2803)break;              // the next characteristic: its descriptors are past ours
        last=h;
        if(entry==4&&get16(p+i+2)==0x2902){configHandle=h;break;}
      }
      if(configHandle){step=Step::Subscribe;next();return;}
      if(last>=serviceEnd||last<searchFrom){noMidi();return;}
      searchFrom=uint16_t(last+1);next();return;
    }
    case Step::Subscribe:
      if(p[0]!=op::WriteRsp){noMidi();return;}
      state=State::Ready;step=Step::Done;return;
    default:return;
  }
}

bool Link::sendMidi(const std::vector<uint8_t> &packet){
  if(!canSendMidi()||packet.size()>payloadLimit())return false;
  std::vector<uint8_t> r{uint8_t(role==Role::Peripheral?op::Notify:op::WriteCmd)};
  put16(r,role==Role::Peripheral?uint16_t(handle::MidiValue):valueHandle);
  r.insert(r.end(),packet.begin(),packet.end());out(r);return true;
}

std::vector<uint8_t> advertisingData(){
  std::vector<uint8_t> d{17,0x07};d.insert(d.end(),MidiService.begin(),MidiService.end());return d;
}
std::vector<uint8_t> scanResponse(const std::string &name){
  std::string n=name.substr(0,29);
  std::vector<uint8_t> d{uint8_t(n.size()+1),0x09};d.insert(d.end(),n.begin(),n.end());return d;
}
template<class F> static void eachField(const uint8_t *eir,size_t n,F &&f){
  for(size_t i=0;i<n;){
    size_t len=eir[i];if(!len||i+1+len>n)return;
    f(eir[i+1],eir+i+2,len-1);i+=len+1;
  }
}
bool advertisesMidi(const uint8_t *eir,size_t n){
  bool found=false;
  eachField(eir,n,[&](uint8_t type,const uint8_t *d,size_t len){
    if(type!=0x06&&type!=0x07)return;
    for(size_t i=0;i+16<=len;i+=16)if(std::equal(MidiService.begin(),MidiService.end(),d+i))found=true;
  });
  return found;
}
std::string advertisedName(const uint8_t *eir,size_t n){
  std::string complete,shortened;
  eachField(eir,n,[&](uint8_t type,const uint8_t *d,size_t len){
    if(type==0x09)complete.assign(reinterpret_cast<const char*>(d),len);
    if(type==0x08)shortened.assign(reinterpret_cast<const char*>(d),len);
  });
  return complete.empty()?shortened:complete;
}

} // namespace amalthea::ble
