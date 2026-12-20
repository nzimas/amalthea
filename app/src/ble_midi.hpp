#pragma once
// MIDI over Bluetooth LE (BLE-MIDI 1.0), the parts with no radio in them: the packet format,
// the GATT database the Brick serves (it is a BLE-MIDI device a phone or computer connects to)
// and the GATT client that finds and subscribes to a BLE-MIDI controller's characteristic.
// Each connection is one ATT channel; ble::Link answers the peer's requests and, when the Brick
// connected to the peer, discovers its MIDI characteristic. bluetooth.cpp owns the sockets.
#include <array>
#include <cstdint>
#include <functional>
#include <string>
#include <vector>
namespace amalthea::ble {

// 03B80E5A-EDE8-4B33-A751-6CE34EC4C700 and 7772E5DB-3868-4112-A1A9-F2669D106BF3, little endian
// as they travel in ATT and advertising data.
extern const std::array<uint8_t,16> MidiService, MidiCharacteristic;

// A complete MIDI message (SysEx arrives whole, up to MaxSysex bytes; longer ones are dropped).
struct Message { std::vector<uint8_t> bytes; uint16_t timestamp=0; };   // 13-bit milliseconds

// Decodes characteristic values. Running status and real-time bytes inside other messages are
// handled as the specification allows; SysEx may span packets.
class Parser {
public:
  static constexpr size_t MaxSysex=512;
  template<class F> void packet(const uint8_t *p,size_t n,F &&sink){
    run(p,n,[&](const Message &m){sink(m);});
  }
private:
  void run(const uint8_t *p,size_t n,const std::function<void(const Message &)> &sink);
  uint8_t running=0,message[3]{};int need=0,have=0;
  bool sysex=false,overflow=false;std::vector<uint8_t> sysexBytes;
  uint16_t high=0,stamp=0;
};

// OXI One fills every packet with its latest message, over and over (some 1500 times a second), until it has another: one pad
// held arrives as hundreds of note ons. Whether a message only says the last one again. Under one timestamp it always does; and
// once a device has shown that it repeats (three times under one timestamp, which nothing played can do), it does however long
// after, so a note held for a minute is struck once. Clock ticks: under one timestamp only.
class Repeats {
public:
  bool again(const Message &m);
private:
  std::vector<uint8_t> last;int stamp=-1,tick=-1,run=0;bool repeats=false;
};

// Bytes of a channel or system message (1..3), 0 if the status byte is not one.
int messageLength(uint8_t status);

// Packs outgoing messages (each a full message with status byte; no SysEx) into packets of at most
// `limit` bytes (ATT MTU - 3). Every message carries its own timestamp byte.
class Packer {
public:
  void add(const uint8_t *bytes,int n,uint32_t milliseconds);
  bool empty()const{return packets.empty();}
  std::vector<std::vector<uint8_t>> take(){auto out=std::move(packets);packets.clear();return out;}
  size_t limit=20;
private:
  std::vector<std::vector<uint8_t>> packets;
};

// The Brick's GATT database: GAP (device name), GATT, and the BLE-MIDI service with its one
// characteristic (read, write without response, notify) and its client configuration.
namespace handle { enum : uint16_t { Gap=1,NameDecl,Name,AppearanceDecl,Appearance,Gatt,Midi,MidiDecl,MidiValue,MidiConfig,Last=MidiConfig }; }

// ATT opcodes used here.
namespace op { enum : uint8_t { Error=0x01,MtuReq=0x02,MtuRsp=0x03,FindInfoReq=0x04,FindInfoRsp=0x05,FindByTypeReq=0x06,FindByTypeRsp=0x07,
  ReadByTypeReq=0x08,ReadByTypeRsp=0x09,ReadReq=0x0a,ReadRsp=0x0b,ReadBlobReq=0x0c,ReadBlobRsp=0x0d,ReadByGroupReq=0x10,ReadByGroupRsp=0x11,
  WriteReq=0x12,WriteRsp=0x13,Notify=0x1b,Indicate=0x1d,Confirm=0x1e,WriteCmd=0x52 }; }
namespace att { enum : uint8_t { InvalidHandle=0x01,ReadNotPermitted=0x02,WriteNotPermitted=0x03,InvalidPdu=0x04,InsufficientAuthentication=0x05,
  RequestNotSupported=0x06,InvalidOffset=0x07,AttributeNotFound=0x0a,InsufficientEncryption=0x0f }; }

// One ATT channel (one connection). Feed it every PDU the peer sends; it writes back through
// `send`. As central it then discovers the peer's MIDI characteristic and subscribes to it.
class Link {
public:
  enum class Role { Peripheral, Central };   // the Brick's role on this connection
  enum class State { Discovering, Subscribing, Ready, NoMidi, NeedsSecurity };
  Link(Role,std::string name,std::function<void(const std::vector<uint8_t>&)> send);
  void start();                                              // central: begin discovery
  void askName();                                            // peripheral: read the peer's device name
  std::string peerName;                                      // (once it answered)
  void receive(const uint8_t *pdu,size_t n);                 // a PDU from the peer
  // MIDI from the peer: the characteristic value it wrote (peripheral) or notified (central).
  std::function<void(const uint8_t *,size_t)> midi;
  // Send one MIDI packet to the peer: a notification (peripheral, once it subscribed) or a
  // write without response (central, once ready). False if the peer cannot take MIDI yet.
  bool sendMidi(const std::vector<uint8_t> &packet);
  bool canSendMidi()const{return role==Role::Peripheral?subscribed:state==State::Ready;}
  size_t payloadLimit()const{return mtu-3;}
  State state=State::Discovering;
  Role role;
  bool subscribed=false;   // peripheral: the peer enabled notifications
  uint16_t mtu=23;
  static constexpr uint16_t LocalMtu=185;
  std::string localName;
  // Central discovery results (handles on the peer).
  uint16_t serviceStart=0,serviceEnd=0,valueHandle=0,configHandle=0;
private:
  void serve(const uint8_t *p,size_t n);
  void client(const uint8_t *p,size_t n);
  void error(uint8_t request,uint16_t h,uint8_t code);
  void next();
  std::function<void(const std::vector<uint8_t>&)> out;
  enum class Step { Idle, Mtu, Service, Characteristics, Descriptors, Subscribe, Done, Name } step=Step::Idle;
  bool waiting=false;
  uint16_t searchFrom=0;
};

// Advertising data for the Brick: the 128-bit MIDI service (the flags field is the kernel's),
// and the scan response with its name.
std::vector<uint8_t> advertisingData();
std::vector<uint8_t> scanResponse(const std::string &name);
// From a scan: whether the advertisement (or scan response) lists the MIDI service, and the name.
bool advertisesMidi(const uint8_t *eir,size_t n);
std::string advertisedName(const uint8_t *eir,size_t n);

} // namespace amalthea::ble
