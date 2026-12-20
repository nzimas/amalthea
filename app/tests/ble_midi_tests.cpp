// BLE-MIDI without a radio: packets, the Brick's GATT server and the GATT client that finds a
// controller's MIDI characteristic, played against each other.
#include "ble_midi.hpp"
#include <cstdio>
#include <cstdlib>
#include <deque>
#include <vector>
using namespace amalthea::ble;
static void check(bool b,const char *m){if(!b){fprintf(stderr,"FAIL: %s\n",m);exit(1);}}
using Bytes=std::vector<uint8_t>;
static std::vector<Message> parse(Parser &p,const Bytes &b){std::vector<Message> out;p.packet(b.data(),b.size(),[&](const Message &m){out.push_back(m);});return out;}

int main(){
  {   // OXI One: each packet full of its latest message, the same until there is another
    auto m=[](Bytes b,int stamp){Message q;q.bytes=std::move(b);q.timestamp=uint16_t(stamp);return q;};
    Repeats r;std::vector<Bytes> heard;auto hear=[&](Bytes b,int stamp){if(!r.again(m(b,stamp)))heard.push_back(b);};
    const Bytes on{0x90,0x4d,0x4b},off{0x80,0x4d,0},tick{0xf8};
    for(int p=0;p<40;p++){hear(tick,p*300+7);for(int k=0;k<45;k++)hear(on,p*300);}for(int p=40;p<60;p++)for(int k=0;k<45;k++)hear(off,p*30);hear(on,9000%8192);
    int ons=0,offs=0,ticks=0;for(auto &b:heard){ons+=b==on;offs+=b==off;ticks+=b==tick;}
    check(ons==2&&offs==1&&ticks==40,"a pad held for 12 s is struck once and let go once; the clock goes on");
    Repeats d;int hits=0;for(int k=0;k<8;k++)hits+=!d.again(m(on,k*125));check(hits==8,"a device that does not repeat: eight strokes without a note off are eight");
  }
  {
    Parser p;
    auto m=parse(p,{0x80,0x80,0x90,60,100});
    check(m.size()==1&&m[0].bytes==Bytes({0x90,60,100}),"a note on");
    m=parse(p,{0x81,0x85,0x90,60,100,61,90,0x86,62,80});
    check(m.size()==3&&m[1].bytes==Bytes({0x90,61,90})&&m[2].bytes==Bytes({0x90,62,80}),"running status, with and without a new timestamp");
    check(m[0].timestamp==(1<<7|5)&&m[2].timestamp==(1<<7|6),"13-bit timestamps");
    m=parse(p,{0x80,0x80,0xb0,7,0x81,0xf8,100});
    check(m.size()==2&&m[0].bytes==Bytes({0xf8})&&m[1].bytes==Bytes({0xb0,7,100}),"a clock inside a control change");
    m=parse(p,{0x80,0x80,0xf0,1,2});check(m.empty(),"SysEx waits for its end");
    m=parse(p,{0x80,3,4,0x81,0xf7});
    check(m.size()==1&&m[0].bytes==Bytes({0xf0,1,2,3,4,0xf7}),"SysEx across packets");
    m=parse(p,{0x80,0x80,0xc0,5,0x80,0xfa,0x81,0xd0,9});
    check(m.size()==3&&m[0].bytes==Bytes({0xc0,5})&&m[1].bytes==Bytes({0xfa})&&m[2].bytes==Bytes({0xd0,9}),"two-byte messages and start");
    m=parse(p,{0x80,0xfe,0x80,0x01});
    check(m.empty(),"a stray timestamp and data start nothing");
    m=parse(p,{0x80,0xff,0x90,1,2,0x80,0x90,3,4});
    check(m.size()==2&&m[1].timestamp==(1<<7),"the low timestamp wrapping carries into the high bits");
  }
  {
    Packer k;k.limit=12;
    uint8_t on[3]={0x90,64,127},off[3]={0x80,64,0},clock[1]={0xf8};
    k.add(on,3,1000);k.add(clock,1,1001);k.add(off,3,1002);k.add(clock,1,1003);
    auto packets=k.take();
    check(packets.size()==2,"messages spill into a second packet at the limit");
    for(auto &q:packets)check(q.size()<=12,"no packet exceeds its limit");
    Parser p;std::vector<Message> all;
    for(auto &q:packets)for(auto &m:parse(p,q))all.push_back(m);
    check(all.size()==4&&all[0].bytes==Bytes({0x90,64,127})&&all[2].bytes==Bytes({0x80,64,0})&&all[3].bytes==Bytes({0xf8}),"packed messages read back");
    check(all[0].timestamp==(1000&0x1fff)&&all[3].timestamp==(1003&0x1fff),"timestamps read back");
    k.add(on,3,127);k.add(on,3,128);check(k.take().size()==2,"a new high timestamp starts a new packet");
  }
  {
    check(advertisesMidi(advertisingData().data(),advertisingData().size()),"the Brick advertises the MIDI service");
    auto r=scanResponse("AMALTHEA");check(advertisedName(r.data(),r.size())=="AMALTHEA","and its name");
    Bytes other{2,0x01,0x06,3,0x03,0x0f,0x18};check(!advertisesMidi(other.data(),other.size()),"a battery service is not MIDI");
    Bytes broken{40,0x07,1};check(!advertisesMidi(broken.data(),broken.size())&&advertisedName(broken.data(),broken.size()).empty(),"a truncated field is ignored");
  }
  {
    // The Brick as central against the Brick as peripheral: discovery, subscription, MIDI both ways.
    std::deque<std::pair<int,Bytes>> wire;
    Link brick(Link::Role::Peripheral,"AMALTHEA",[&](const Bytes &b){wire.push_back({1,b});});
    Link pad(Link::Role::Central,"AMALTHEA",[&](const Bytes &b){wire.push_back({0,b});});
    std::vector<Message> toBrick,toPad;Parser a,b;
    brick.midi=[&](const uint8_t *p,size_t n){a.packet(p,n,[&](const Message &m){toBrick.push_back(m);});};
    pad.midi=[&](const uint8_t *p,size_t n){b.packet(p,n,[&](const Message &m){toPad.push_back(m);});};
    auto flow=[&]{for(int guard=0;!wire.empty()&&guard<200;guard++){auto [to,bytes]=wire.front();wire.pop_front();(to==0?brick:pad).receive(bytes.data(),bytes.size());}check(wire.empty(),"the exchange settles");};
    check(!brick.canSendMidi(),"nothing is notified before the peer subscribes");
    pad.start();flow();
    check(pad.state==Link::State::Ready,"the central finds and subscribes to the MIDI characteristic");
    check(pad.valueHandle==handle::MidiValue&&pad.configHandle==handle::MidiConfig,"with the server's handles");
    check(brick.subscribed&&brick.canSendMidi(),"the peripheral sees the subscription");
    check(pad.mtu==Link::LocalMtu&&brick.mtu==Link::LocalMtu,"both sides agree on the MTU");
    Packer k;uint8_t note[3]={0x91,48,64};k.add(note,3,5);
    for(auto &q:k.take())check(brick.sendMidi(q),"notify");
    flow();check(toPad.size()==1&&toPad[0].bytes==Bytes({0x91,48,64}),"a note from the Brick reaches the central");
    uint8_t start[1]={0xfa};k.add(start,1,6);
    for(auto &q:k.take())check(pad.sendMidi(q),"write without response");
    flow();check(toBrick.size()==1&&toBrick[0].bytes==Bytes({0xfa}),"a start reaches the Brick");
    // Requests the Brick does not serve are refused, commands are not answered.
    Bytes unknown{0x16,1,0,0,0};brick.receive(unknown.data(),unknown.size());
    check(wire.size()==1&&wire.back().second[0]==op::Error&&wire.back().second[4]==att::RequestNotSupported,"an unknown request gets an error");
    wire.clear();Bytes signedWrite{0xd2,1,0};brick.receive(signedWrite.data(),signedWrite.size());check(wire.empty(),"an unknown command gets no answer");
    wire.clear();pad.localName="Studio iPad";brick.askName();flow();
    check(brick.peerName=="STUDIO IPAD","the Brick reads the name of what connected to it, in capitals");
    Bytes name{op::ReadReq,uint8_t(handle::Name),0};brick.receive(name.data(),name.size());
    check(wire.size()==1&&Bytes(wire.back().second.begin()+1,wire.back().second.end())==Bytes({'A','M','A','L','T','H','E','A'}),"the device name reads");
  }
  {
    // A controller that wants encryption before it accepts the subscription.
    Bytes last;Link pad(Link::Role::Central,"AMALTHEA",[&](const Bytes &b){last=b;});
    Link server(Link::Role::Peripheral,"PAD",[](const Bytes &){});
    std::deque<Bytes> replies;
    pad.start();
    for(int guard=0;guard<20&&pad.state!=Link::State::NeedsSecurity;guard++){
      Bytes request=last;
      if(request[0]==op::WriteReq){Bytes e{op::Error,op::WriteReq,request[1],request[2],att::InsufficientEncryption};pad.receive(e.data(),e.size());break;}
      Bytes reply;Link responder(Link::Role::Peripheral,"PAD",[&](const Bytes &b){reply=b;});responder.receive(request.data(),request.size());
      pad.receive(reply.data(),reply.size());
    }
    check(pad.state==Link::State::NeedsSecurity,"an encryption error asks for a secure link");
    // A device without the MIDI service.
    Link plain(Link::Role::Central,"AMALTHEA",[&](const Bytes &b){last=b;});plain.start();
    Bytes mtu{op::MtuRsp,23,0};plain.receive(mtu.data(),mtu.size());
    check(last[0]==op::FindByTypeReq,"looks for the MIDI service");
    Bytes none{op::Error,op::FindByTypeReq,1,0,att::AttributeNotFound};plain.receive(none.data(),none.size());
    check(plain.state==Link::State::NoMidi,"no MIDI service, no MIDI");
  }
  puts("ble midi ok");
}
