#pragma once
#include <string>
#include <vector>
#include "usb_audio_out.hpp"
namespace amalthea {
enum class UsbRoleAction { None, Host, Device };
// Pure policy: never switch while a laptop is attached. Host ownership is scoped to FX.
struct UsbRolePolicy {
 bool owned=false;double detachedSince=-1;
 static int status(bool active,const std::string&role,const std::string&link){
  if(role=="usb_host")return 3;
  if(!active)return 0;
  // Device mode by itself does not mean a laptop is connected.
  return link=="not attached"?2:link.empty()?0:1;
 }
 UsbRoleAction update(bool active,const std::string&role,const std::string&link,double now){
  if(!active){detachedSince=-1;return owned&&role=="usb_host"?UsbRoleAction::Device:UsbRoleAction::None;}
  if((role!="usb_device"&&role!="usb_null")||link!="not attached"){detachedSince=-1;return UsbRoleAction::None;}
  if(detachedSince<0)detachedSince=now;
  return now-detachedSince>=3?UsbRoleAction::Host:UsbRoleAction::None;
 }
 // The vendor kernel turns the port host by itself when a computer takes over 3 s to configure us (a composite
 // device with audio does at times), and leaves it so: the Brick gone from the computer until a reboot. A host role
 // that nobody here asked for, with no device on it, goes back.
 static bool stray(const std::string&role,bool owned,bool ownedElsewhere,bool device){return role=="usb_host"&&!owned&&!ownedElsewhere&&!device;}
 // Hosting, and something takes power from the port yet is no USB device: a computer, or a phone that would host us.
 // Seconds to wait before the port is given to it. (Bus-powered gear starts up first, an FM1 among it.)
 static double yieldAfter(bool sourceOnly){return sourceOnly?4:10;}
 // A phone that let us host it is a USB device like any other (files, ADB, tethering), but plays nothing: it is there to
 // hear us. Given: the interface classes of all that is on the port, and whether any of it is Elektron's (an OUTBOX 8 out
 // of its class-compliant mode). Audio and MIDI (01) are gear; keyboards, drives, hubs and firmware loaders stay too.
 static bool phone(const std::vector<int>&interfaces,bool elektron){
  bool other=false;
  for(int c:interfaces){if(c==0x01)return false;other|=c!=0x03&&c!=0x08&&c!=0x09&&c!=0xfe;}
  return other&&!elektron;
 }
 // The USB-C mode. A phone hosts only a pure sink, so the port is one while it is given back, and stays one
 // until whatever took it is unplugged: changing the mode under a connection drops it.
 static TypeCMode typeC(bool active,bool owned,bool sourceOnly,bool dual,bool yielded){
  if(yielded&&!owned)return TypeCMode::Sink;
  if(owned&&sourceOnly&&active&&!dual)return TypeCMode::Source;
  return active||owned?TypeCMode::Drp:TypeCMode::Sink;
 }
};
class BrickUsbRole {
 UsbRolePolicy policy;double next=0;int previousPower=0;std::string error;
 double sinkSince=-1,emptySince=-1,straySince=-1,holdUntil=0,holdFor=8; bool cycling=false; // computer detection while hosting SOURCE-only
 // The port is one and several parts take turns at it (FX RACK / LIFEBLOOD / PLEXUS, the OUTBOX 8): who wants it now.
 bool claimed=false,dualTry=false,yielded=false;
 bool toPhone=false;double phoneSince=-1,apartSince=-1;   // the port was given to a phone; one seen; the link down since
 void claim(bool active);
 bool restore();
 void applyTypeC(TypeCMode mode);
public:
 int state=0; // 0 idle/unsupported, 1 device link present, 2 settling before host, 3 host, 4 error
 // Host as SOURCE only: for a device with its own power that would otherwise take the host role.
 bool sourceOnly=false;
 // SETTINGS > USB is shown: hosting stays on with nothing found (no breaks for a computer), as SOURCE and as dual-role
 // by turns, so whatever is plugged in is met.
 bool hold=false;
 BrickUsbRole();~BrickUsbRole();
 void poll(bool active,double now);
 const std::string&failure()const{return error;}
};
}
