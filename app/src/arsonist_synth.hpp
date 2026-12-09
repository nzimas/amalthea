#pragma once
// ARSONIST's electronic members (arsonist_synth.cpp): VAP, the TRACKER's virtual-analog voice, playing recipes written
// for the band (acid and beef basses, twirling arpeggios, leads, pads), and the FM DRUM machine, a kit of Bigorna's
// drum recipes that joins the DRUMS in the industrial feels. Both are built off the audio thread and played on it,
// 32 frames (ENG_BLK, ARSONIST's chunk) a block, stereo interleaved.
#include <cstdint>
namespace amalthea {

struct ArsVap;
ArsVap *arsVapNew(int recipe, uint32_t seed);
void arsVapFree(ArsVap *);
int32_t arsVapClock(const ArsVap *);
// A note `start` frames on the voice's clock, `length` frames long (a mono recipe glides into a note that starts
// before the last one ends). False: the queue is full.
bool arsVapNote(ArsVap *, int32_t start, int32_t length, int note, int velocity);
void arsVapRelease(ArsVap *);   // every note let go (STOP)
void arsVapBlock(ArsVap *, float *stereo);
// LFOS (build 163): its tone moved, each offset -1 .. 1 of the travel (0.5 a full route): CUTOFF (exponential, 4
// octaves a full route), SHAPE 1, SHAPE 2, PW 1, PW 2, MIX, NOISE -- never its pitch. Never allocates.
constexpr int ArsVapDests = 7;
void arsVapModulate(ArsVap *, const float *offset);

// The FM kit: seven sounds (kick, snare, closed and open hat, cymbal, tom, rim), drawn from a seed.
struct ArsFmKit;
ArsFmKit *arsFmKitNew(uint32_t seed);
void arsFmKitFree(ArsFmKit *);
int32_t arsFmKitClock(const ArsFmKit *);
void arsFmKitHit(ArsFmKit *, int piece, int32_t start, int velocity);   // piece: ArsDrum
void arsFmKitBlock(ArsFmKit *, float *stereo);
} // namespace amalthea
