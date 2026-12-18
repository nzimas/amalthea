#pragma once
#include <vector>
#include "core.hpp"
#include "snapshot_bank.hpp"
#include "walk.h"
#include <bitset>
namespace amalthea {
constexpr int FxChannels=6,FxSlots=12,FxLocks=128;
struct FxRackStep {bool enabled=false;std::bitset<FxLocks> locks{};std::array<uint8_t,FxLocks> values{};};
struct FxRackSlot {
 Effect effect{};InsertSettings settings{};
 uint8_t length=16,clock=3,direction=0,density=45,complexity=50;bool sequenced=false;
 uint16_t tempo=0; // internal-clock BPM for this slot; 0 follows the session tempo
 std::array<FxRackStep,16> steps{};
};
struct FxRack {
 std::array<FxRackSlot,FxSlots> slots{};
 std::array<uint8_t,FxChannels> levels{{80,80,80,80,80,80}};
 std::array<bool,FxChannels> bypass{}; // true: both slots skipped, channel passes dry at its level
 uint32_t seed=0x179adb41;
 uint16_t tempo=120;bool running=false;uint64_t reset=0;
};
// SNAPSHOTS: the whole rack, PLAY too, 64 a session. Apart from the rack, which the audio is sent whole.
constexpr int FxSnapshots=64;
struct FxBank {
 SnapshotBank<FxRack,FxSnapshots> snapshots;std::bitset<FxSnapshots> stored{};
 int active=-1;
};
int fxParameterKey(FxType,int module,int field);
void resolveFxStep(const FxRackSlot&,int step,Effect&,InsertSettings&);
bool randomizeFxSequence(FxRack&,int slot);
int fxSlotTempo(const FxRack&,int slot);
// Name and displayed value of one row of the slot parameter page (row 0 is
// EFFECT in default edit, TRIGGER in step edit; row n is parameter field n-1).
void fxParameterDisplay(const FxRackSlot&,bool defaultEdit,int step,int page,int row,std::string&name,std::string&value);
void randomizeFxSlot(FxRack&,int slot,bool parametersOnly,const DeviceSettings&);
// A playable random value and parameter set for an effect (its type unchanged).
void randomizeFxParameters(Effect&,InsertSettings&,uint32_t&seed);
// Keep a random draw within the Brick's audio budget. Measured there with random
// parameters, QDELAY reached 2.7 ms and MATRIX 7.4 ms of a 5.8 ms block. QDELAY becomes
// a tape and stereo delay (timing, repeats, width, swing, modulation and tape stay as
// drawn; pre-distortion, diffusion, crusher, shifter, phaser, ducking and EQ return to
// their defaults, off); MATRIX keeps its two delay nodes on its default delay type.
void boundInsertCost(Effect&,InsertSettings&);
// The FM1's MIDI clock (24 pulses a beat). The tempo is counted over the last pulses
// (up to 96, about two seconds), not taken from single intervals: USB delivers pulses
// in bursts, several at one timestamp, and an interval average would read them slow.
// `tempo` is that count rounded to a whole BPM (the FM1's tempo is whole), held until
// the count moves more than 0.6 BPM away, so the effects are not retuned on jitter.
struct MidiClock {
 static constexpr int Window=97;
 double bpm=0,last=0;uint64_t ticks=0;bool locked=false,running=false,reset=false,stopped=false;int tempo=0;
 std::array<double,Window> times{};int count=0,head=0,settle=0;
 void byte(uint8_t,double seconds);
 void expire(double seconds);
};
// Channel messages from the FM1: CC 10 on channel t+1 is the pan of track t (BIGORNA's
// default OUT channels; it sends pan there with SEND CC). The USB stems are taken before
// the FM1's pan, so LIFEBLOOD places each one where the FM1 does. -1: not heard yet.
struct MidiTrackPan {
 uint8_t status=0,data=0;bool second=false,sysex=false;
 std::array<int8_t,8> pan{{-1,-1,-1,-1,-1,-1,-1,-1}};   // CC 10 on channels 1 .. 8 (the FM1 sends six)
 bool byte(uint8_t);   // true when a pan changed
};
// A received CC 10 value as a stereo position 0 (left) .. 1 (right); 64 is the centre.
float midiPanPosition(int value);
// BIGORNA's effects state (build 122, USB TRACKS): SysEx F0 7D 46 42 <kind> .. F7, 7-bit bytes,
// 14-bit values high byte first. Its stems are taken before the sends, so LIFEBLOOD runs the same
// effects (bigorna_master) from this state.
//   1 the effects: version 1, CHORUS 7, DELAY 8, REVERB 7, COMP 8 (0..127), the tempo x 10
//   2 each track's CHORUS, DELAY, REVERB send in force, Q15 / 2 (16383: all of it)
//   3 each return's ducking gain (CHORUS, DELAY, REVERB), Q16 / 4 (16383: none)
struct Fm1FxMessage {
 uint8_t kind=0;
 std::array<uint8_t,30> fx{};            // kind 1: CHORUS, DELAY, REVERB, COMP
 int bpm10=1200;
 std::array<int32_t,18> sends{};          // kind 2: track t's chorus, delay, reverb at t*3 .. : Q15
 std::array<int32_t,3> duck{{65536,65536,65536}};   // kind 3: Q16
};
struct MidiFxMirror {
 std::array<uint8_t,48> buf{};int n=0;bool in=false;Fm1FxMessage msg;
 bool byte(uint8_t);   // true when msg holds a complete message
};
struct UsbMapping {int count=0,offset=0;bool stereo=false;};
// The USB sources LIFEBLOOD knows by name (fm1Name): the FM1 firmwares 1..4, then the M-Vave pads
// and mixer: 5 12-STEP (12-step program, "Pocket Drums" on USB, six tracks), 6 DUELER (eight
// strips; a provisional name, its USB names in fm1Firmware). 0: another class-compliant source.
constexpr int UsbTwelveStep=5,UsbSmcMixer=6,UsbBrick=7,UsbSources=8;   // (7: another Brick running Amalthea, its USB audio out)
// What a device's capture channels carry: 2 is always one stereo mix; the firmware's own track
// count is that many mono tracks; two more than it is the mix pair, then the tracks.
UsbMapping fm1Mapping(int firmware,int channels);
// The rates to ask a capture device for, in order: 44.1 kHz (the Brick's own), 48 kHz, then the
// device's own (the BR25 firmwares run at 24 kHz). min / max: what the device advertises.
std::vector<int> usbCaptureRates(unsigned min,unsigned max);
const char* fm1Name(int firmware);
int fm1Firmware(const std::string&);
// bank: the session's snapshots (null: none written, none read).
bool saveFxRack(const FxRack&,const std::string&,std::string&,const FxBank*bank=nullptr);
std::string fxSessionPath(const std::string&root,int slot);
std::array<uint8_t,64> scanFxSessions(const std::string&root);
bool loadFxRack(FxRack&,const std::string&,std::string&,FxBank*bank=nullptr);
}
