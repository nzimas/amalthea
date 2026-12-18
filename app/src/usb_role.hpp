#pragma once
#include <string>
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
};
class BrickUsbRole {
 UsbRolePolicy policy;double next=0;int previousPower=0;std::string error;
 double sinkSince=-1,emptySince=-1,holdUntil=0,holdFor=8; bool cycling=false; // computer detection while hosting SOURCE-only
 // The port is one and several parts take turns at it (FX RACK / LIFEBLOOD / PLEXUS, the OUTBOX 8): who wants it now.
 bool claimed=false,dualTry=false;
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
