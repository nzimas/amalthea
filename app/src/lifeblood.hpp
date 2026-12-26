#pragma once
// LIFEBLOOD: the FM1's audio through a generated network of the shared inserts.
// Vertex 0 is IN (a stereo FM1), vertex 1 is OUT, vertex 2+k is effect node slot k and
// vertex 9+t is input track t+1 (an FM1 firmware sending separate tracks: 6, or 3 for Norilsk;
// GRANOLA's six tracks; the TRACKER's twelve).
// Signal flows only from a lower rank to a higher one (IN has rank 0, OUT the
// highest), so every network is acyclic: no edge can ever form a feedback loop.
// Node slots keep their index for life, so the audio keeps each node's processor
// (and its tail) while vessels grow and wither around it.
#include "core.hpp"
#include "lifeblood_master.hpp"
#include "snapshot_bank.hpp"
#include <array>
#include <bitset>
#include <string>
namespace amalthea {
constexpr int LifebloodMaxNodes=7,LifebloodTracks=12,LifebloodLanes=LifebloodTracks,LifebloodGranolaLanes=6,LifebloodFm1Tracks=6,LifebloodUsbTracks=8,LifebloodTrackBase=2+LifebloodMaxNodes,LifebloodVertices=LifebloodTrackBase+LifebloodTracks;
// LifebloodUsbTracks: the most separate tracks a USB device sends (the DUELER firmware's eight strips);
// LifebloodFm1Tracks: the FM1 firmwares' six, whose pans and effects state LIFEBLOOD mirrors.
constexpr int LifebloodSnapshots=64,LifebloodSessionSlots=64;
constexpr int LifebloodIn=0,LifebloodOut=1,LifebloodFloor=2;
constexpr bool lifebloodNodeVertex(int v){return v>=2&&v<LifebloodTrackBase;}
constexpr bool lifebloodInput(int v){return v==LifebloodIn||v>=LifebloodTrackBase;}
// PATH (after Vascular): ABSTRACT grows textures and spaces; RHYTHMIC grows cuts, gates
// and permutations, every effect clearly wet. ANY (the default) takes either path each
// time X grows a network. Append only (sessions store the number).
enum LifebloodPath : uint8_t { PathAbstract, PathRhythmic, PathAny, LifebloodPaths };
const char *lifebloodPathName(int);
// CHARACTER: the recipe X grows networks from. ANY draws one of the others each time.
// CUT: stutters, slicers and repeaters; GATE: rhythmic gates and chops; MAYHEM: cuts into
// destruction; INDUSTRIAL: gated, driven and filtered. Append only (sessions store the number).
enum LifebloodCharacter : uint8_t { CharacterAny, CharacterDrift, CharacterGrit, CharacterSpace, CharacterPulse, CharacterBloom,
 CharacterCut, CharacterGate, CharacterMayhem, CharacterIndustrial, LifebloodCharacters };
// The RHYTHMIC path's recipes (built around cuts and gates); the rest are ABSTRACT.
constexpr bool lifebloodRhythmic(int c){return c==CharacterPulse||(c>=CharacterCut&&c<=CharacterIndustrial);}
constexpr bool lifebloodOnPath(int c,int path){return c>CharacterAny&&c<LifebloodCharacters&&(path==PathAny||lifebloodRhythmic(c)==(path==PathRhythmic));}
// The concrete path a network follows: PATH itself, or under ANY the one its CHARACTER implies.
constexpr int lifebloodPathFor(int path,int c){return path!=PathAny?path:lifebloodRhythmic(c)?PathRhythmic:PathAbstract;}
const char *lifebloodCharacterName(int);
// The families recipes reason about (after Vascular's effect characters).
enum class LifebloodFamily : uint8_t { Space, Time, Texture, Color, Drive, Motion, Rhythm };
LifebloodFamily lifebloodFamily(FxType);
int lifebloodHarshness(FxType);   // 0 smooth, 1 edged, 2 abrasive
int lifebloodCost(FxType);        // relative CPU weight (light inserts 1)
struct LifebloodNode {
 bool active=false;
 Effect effect{};InsertSettings settings{};
 float x=.5f,y=.5f;   // position in the field, 0..1 (IN and OUT have fixed places)
 uint8_t rank=1;      // flow order among the active nodes: 1 .. LifebloodMaxNodes
};
struct LifebloodNetwork {
 uint8_t character=CharacterAny;   // the recipe that grew it
 uint8_t inputs=0;                 // 0: one stereo IN; 1..12: that many track inputs
 // Runtime (not saved): the tracks heard recently. Vessels only ever start from these.
 uint16_t heard=0xffff;
 std::array<LifebloodNode,LifebloodMaxNodes> node{};
 // link[from][to]: edge gain 0..100 (0 = no edge). Only from lower to higher rank.
 std::array<std::array<uint8_t,LifebloodVertices>,LifebloodVertices> link{};
 // SPEAKERS (GRANOLA's six lanes; elsewhere one an input): which output lane each vessel into OUT drains into (1..12;
 // 0 not drawn yet). The lanes sum to OUT; GRANOLA sends lane k where track k is mapped. A track
 // passing straight keeps its own lane; every other vertex's lane is drawn (lifebloodAssignLanes).
 std::array<uint8_t,LifebloodVertices> lane{};
 int laneOf(int v)const{return v>=LifebloodTrackBase?v-LifebloodTrackBase:lane[size_t(v)]?lane[size_t(v)]-1:0;}
 // Runtime topology identity (not saved): a new value makes the audio crossfade
 // from the old processors to fresh ones.
 uint32_t generation=0;
 int count()const{int n=0;for(auto&k:node)n+=k.active;return n;}
 bool live(int v)const{return v==LifebloodIn?inputs==0:v==LifebloodOut?true:lifebloodNodeVertex(v)?node[v-2].active:v<LifebloodVertices&&v-LifebloodTrackBase<inputs;}
 // An input a vessel may start from: the stereo IN, or a track that is heard (all of
 // them while none is).
 bool source(int v)const{if(v==LifebloodIn)return inputs==0;if(v<LifebloodTrackBase||v-LifebloodTrackBase>=inputs)return false;
  uint16_t all=uint16_t((1u<<inputs)-1);return (heard&all)?bool(heard>>(v-LifebloodTrackBase)&1):true;}
 int rank(int v)const{return lifebloodInput(v)?0:v==LifebloodOut?255:node[v-2].rank;}
 float x(int v)const{return lifebloodInput(v)?.06f:v==LifebloodOut?.94f:node[v-2].x;}
 float y(int v)const{if(v>=LifebloodTrackBase)return .1f+.8f*(v-LifebloodTrackBase+.5f)/std::max<int>(1,inputs);return v<2?.5f:node[v-2].y;}
};
// The blank network: IN straight to OUT, the input passing dry.
LifebloodNetwork blankLifeblood();
struct LifebloodRecipe { uint8_t character=CharacterAny,maxNodes=6,path=PathAny,inputs=0;uint16_t heard=0xffff; };
// X: a new network grown from the recipe. Deterministic for a given seed.
LifebloodNetwork growLifeblood(const LifebloodRecipe&,uint32_t&seed,const DeviceSettings&);
// A: new vessels between the same nodes (types and parameters kept), after Vascular's
// rewire: nodes in a new random flow order, each hung from IN or an earlier node,
// some merging again, every loose end draining into OUT. Dormant nodes stay unlinked.
void rewireLifeblood(LifebloodNetwork&,uint32_t&seed,unsigned dormant=0);
// Move the network onto `inputs` (0 stereo IN, else that many tracks): vessels from
// the old inputs are spread over the heard tracks at random (some tracks pass straight
// to OUT), so only sounding channels are routed.
void lifebloodSetInputs(LifebloodNetwork&,int inputs,uint16_t heard,uint32_t&seed);
// FIREFLIES: onto `inputs` inputs with every vessel there is left as it is. From the stereo IN: every input takes every
// vessel IN had, so their sum is what IN was. gone: the input taken away (those after it move down one, with their vessels
// and lanes); otherwise inputs come and go at the end. A new one gets a vessel of its own.
void lifebloodMoveInputs(LifebloodNetwork&,int inputs,uint32_t&seed,int gone=-1);
// Every node draining into OUT plays in the lane of an input that feeds it (one heard, where one is), so on that
// track's OUT (every appliance but GRANOLA). True when a lane changed.
bool lifebloodInputLanes(LifebloodNetwork&,uint32_t&seed);
// A heard track with no vessel at all passes straight to OUT. True when one was added.
bool lifebloodConnectHeard(LifebloodNetwork&,uint32_t&seed);
// OUTBOX 8 lanes: every vertex draining into OUT without a lane (or with one outside `allowed`,
// bit k for lane k+1) draws one from `allowed` (all six when 0). True when a lane changed.
bool lifebloodAssignLanes(LifebloodNetwork&,uint32_t&seed,uint8_t allowed);
// Forget the drawn lanes (A rewires them along with the vessels).
void lifebloodClearLanes(LifebloodNetwork&);
// Y: new parameters for every node, keeping the types and the connections.
void reseedLifeblood(LifebloodNetwork&,uint32_t&seed,int path=PathAny);
// New parameters for one node, inside its family's bounds.
void reseedLifebloodNode(LifebloodNetwork&,int slot,uint32_t&seed,int path=PathAny);
// Every edge goes up in rank between live vertices, OUT is reachable from IN and
// every active node lies on a path from IN to OUT.
bool lifebloodValid(const LifebloodNetwork&);
// Wire any node that lost its inputs or outputs back into the flow.
void lifebloodRepair(LifebloodNetwork&,uint32_t&seed);

// ANGIOGENESIS (B): nodes drift and bounce through the field while, one mutation
// at a time, vessels sprout and wither, nodes bud from a host or are absorbed
// (their inputs joined to their outputs) and single nodes redraw their parameters.
// Runtime state, never saved.
struct Angiogenesis {
 bool active=false;
 std::array<float,LifebloodMaxNodes> vx{},vy{};
 std::array<float,LifebloodMaxNodes> wither{};   // > 0: a pruned node fading out
 float timer=0;int startCost=0;uint32_t seed=0x5eed1e55;uint8_t path=PathAny;
 void start(const LifebloodNetwork&);
 // Advance by dt seconds at GROWTH 0..100 (6..120 mutations a minute), never
 // above maxNodes. Returns true when the network changed.
 bool step(LifebloodNetwork&,float dt,int growth,int maxNodes,const DeviceSettings&);
};

struct LifebloodSession {
 LifebloodNetwork network=blankLifeblood();
 SnapshotBank<LifebloodNetwork,LifebloodSnapshots> snapshots;
 std::bitset<LifebloodSnapshots> stored{};
 int activeSnapshot=-1;
 uint32_t snapshotEdits=0;   // a snapshot stored (counted; the undo history's stamp)
 // Session settings.
 uint16_t tempo=120;               // tempo-synced effects; external MIDI clock overrides
 uint8_t character=CharacterAny;   // recipe X grows from
 uint8_t maxNodes=6;               // 3 .. LifebloodMaxNodes
 uint8_t growth=40;                // angiogenesis speed
 uint8_t mix=50;                   // network wet; the rest is the dry input (half by default)
 uint8_t path=PathAny;            // ANY, ABSTRACT or RHYTHMIC recipes
 uint32_t seed=0x11feb10d;
 LifebloodMaster master{};        // COMP and EQ tabs: the mastering stage
 uint8_t fadeIn=0,fadeOut=0;      // seconds the effects take to come in over what plays, and to leave it (0: at once)
 Angiogenesis angiogenesis{};      // runtime only
};
// LIFEBLOOD as a GRANOLA snapshot holds it: the network and the session settings, not its own snapshots.
struct LifebloodState {
 LifebloodNetwork network=blankLifeblood();
 uint16_t tempo=120;uint8_t character=CharacterAny,maxNodes=6,growth=40,mix=50,path=PathAny;uint32_t seed=0x11feb10d;
 LifebloodMaster master{};
 uint8_t fadeIn=0,fadeOut=0;
};
// Taken from a session (a node still fading out of angiogenesis left out), put back (the network's
// generation bumped by the caller), and as one line of text (hex) for GRANOLA's session file.
LifebloodState lifebloodState(const LifebloodSession&);
void lifebloodApply(LifebloodSession&,const LifebloodState&);
std::string lifebloodStateText(const LifebloodState&);
bool lifebloodStateFromText(const std::string&,LifebloodState&);
// Session settings tabs (F1 / F2, two shown at a time): GENERAL (TEMPO, PATH, CHARACTER,
// NODES, GROWTH, MIX, FADE IN, FADE OUT), COMP and EQ.
constexpr int LifebloodFadeMost=90;
constexpr int LifebloodSettingsFields=8,LifebloodSettingsTabs=3;
int lifebloodSettingsFieldCount(int tab);
std::string lifebloodFadeText(int seconds);
std::string lifebloodPath(const std::string&root,int slot);
bool saveLifeblood(const LifebloodSession&,const std::string&path,std::string&error);
bool loadLifeblood(LifebloodSession&,const std::string&path,std::string&error);
std::array<uint8_t,LifebloodSessionSlots> scanLifeblood(const std::string&root);
// Short node label for the field (e.g. "SPACE", "QDLY").
const char *lifebloodLabel(FxType);
}
