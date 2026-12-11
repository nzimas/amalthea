// au_render: renders GRM Tools Atelier (the installed Audio Unit) offline, for ATTIC's reference measurements.
// usage: au_render patch.grmtools out.wav seconds channels [input: silence|impulse|noise|sine:HZ|wav:PATH] [sr]
//        au_render --dump-state out.bin   (writes the plug-in's default state, to learn its format)
// The patch XML is given to the plug-in as its saved state; nothing of Atelier's code is used here.
#import <AudioToolbox/AudioToolbox.h>
#import <Foundation/Foundation.h>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <random>
#include <string>
#include <vector>

static AudioUnit au;
static int gChannels = 2;
static double gRate = 48000;
static std::string gInput = "silence";
static std::vector<float> gWav; static int gWavCh = 1;
static long long gFrame = 0;
static std::mt19937 rng(1);

static float inputSample(long long n, int ch) {
  if (gInput == "silence") return 0;
  if (gInput == "impulse") return n == (long long)(gRate / 2) ? 1.f : 0.f;   // half a second in: the state settles first
  if (gInput == "noise") { std::uniform_real_distribution<float> d(-0.5f, 0.5f); return d(rng); }
  if (gInput.rfind("sine:", 0) == 0) return 0.5f * (float)std::sin(2 * M_PI * std::stod(gInput.substr(5)) * n / gRate);
  if (gInput.rfind("wav:", 0) == 0) { long long i = n * gWavCh + (ch % gWavCh); return i < (long long)gWav.size() ? gWav[i] : 0; }
  return 0;
}

static OSStatus renderInput(void *, AudioUnitRenderActionFlags *, const AudioTimeStamp *, UInt32, UInt32 frames, AudioBufferList *io) {
  for (UInt32 b = 0; b < io->mNumberBuffers; b++) {
    float *p = (float *)io->mBuffers[b].mData;
    for (UInt32 i = 0; i < frames; i++) p[i] = inputSample(gFrame + i, b);
  }
  return noErr;
}

static void writeWav(const char *path, const std::vector<float> &inter, int ch, int sr) {
  FILE *f = fopen(path, "wb");
  uint32_t dataBytes = inter.size() * 4, riff = 36 + dataBytes; uint16_t fmt = 3, c = ch, bits = 32, align = ch * 4;
  uint32_t rate = sr, br = sr * ch * 4, fmtLen = 16;
  fwrite("RIFF", 1, 4, f); fwrite(&riff, 4, 1, f); fwrite("WAVEfmt ", 1, 8, f); fwrite(&fmtLen, 4, 1, f);
  fwrite(&fmt, 2, 1, f); fwrite(&c, 2, 1, f); fwrite(&rate, 4, 1, f); fwrite(&br, 4, 1, f); fwrite(&align, 2, 1, f); fwrite(&bits, 2, 1, f);
  fwrite("data", 1, 4, f); fwrite(&dataBytes, 4, 1, f); fwrite(inter.data(), 4, inter.size(), f); fclose(f);
}

static bool readWav(const char *path) {   // float32 or int16 WAV
  NSData *d = [NSData dataWithContentsOfFile:@(path)]; if (!d) return false;
  const uint8_t *p = (const uint8_t *)d.bytes; size_t n = d.length, i = 12; int fmt = 1, bits = 16;
  while (i + 8 <= n) {
    uint32_t len; memcpy(&len, p + i + 4, 4);
    if (!memcmp(p + i, "fmt ", 4)) { uint16_t v; memcpy(&v, p + i + 8, 2); fmt = v; memcpy(&v, p + i + 10, 2); gWavCh = v; memcpy(&v, p + i + 22, 2); bits = v; }
    if (!memcmp(p + i, "data", 4)) {
      const uint8_t *s = p + i + 8;
      if (fmt == 3 && bits == 32) { gWav.resize(len / 4); memcpy(gWav.data(), s, len); }
      else if (bits == 16) { gWav.resize(len / 2); for (size_t k = 0; k < gWav.size(); k++) { int16_t v; memcpy(&v, s + 2 * k, 2); gWav[k] = v / 32768.f; } }
      else if (bits == 24) { gWav.resize(len / 3); for (size_t k = 0; k < gWav.size(); k++) { int v = (s[3*k] << 8) | (s[3*k+1] << 16) | (s[3*k+2] << 24); gWav[k] = (v >> 8) / 8388608.f; } }
      return true;
    }
    i += 8 + len + (len & 1);
  }
  return false;
}

static void check(OSStatus e, const char *what) { if (e) { fprintf(stderr, "%s failed: %d\n", what, (int)e); exit(1); } }

int main(int argc, char **argv) {
  @autoreleasepool {
    AudioComponentDescription desc = {'aumf', 'Atel', 'GrmT', 0, 0};
    AudioComponent comp = AudioComponentFindNext(nullptr, &desc);
    if (!comp) { fprintf(stderr, "Atelier AU not found\n"); return 1; }
    check(AudioComponentInstanceNew(comp, &au), "instantiate");
    bool dump = argc >= 3 && !strcmp(argv[1], "--dump-state");
    if (!dump && argc < 5) { fprintf(stderr, "usage: au_render patch out.wav seconds channels [input] [sr]\n"); return 1; }
    if (!dump) { gChannels = atoi(argv[4]); if (argc > 5) gInput = argv[5]; if (argc > 6) gRate = atof(argv[6]); }
    if (gInput.rfind("wav:", 0) == 0 && !readWav(gInput.c_str() + 4)) { fprintf(stderr, "can't read input wav\n"); return 1; }

    AudioStreamBasicDescription f = {};
    f.mSampleRate = gRate; f.mFormatID = kAudioFormatLinearPCM;
    f.mFormatFlags = kAudioFormatFlagsNativeFloatPacked | kAudioFormatFlagIsNonInterleaved;
    f.mBytesPerPacket = 4; f.mFramesPerPacket = 1; f.mBytesPerFrame = 4; f.mChannelsPerFrame = gChannels; f.mBitsPerChannel = 32;
    check(AudioUnitSetProperty(au, kAudioUnitProperty_StreamFormat, kAudioUnitScope_Input, 0, &f, sizeof f), "input format");
    check(AudioUnitSetProperty(au, kAudioUnitProperty_StreamFormat, kAudioUnitScope_Output, 0, &f, sizeof f), "output format");
    UInt32 maxFrames = 512;
    AudioUnitSetProperty(au, kAudioUnitProperty_MaximumFramesPerSlice, kAudioUnitScope_Global, 0, &maxFrames, sizeof maxFrames);
    AURenderCallbackStruct cb = {renderInput, nullptr};
    check(AudioUnitSetProperty(au, kAudioUnitProperty_SetRenderCallback, kAudioUnitScope_Input, 0, &cb, sizeof cb), "callback");
    UInt32 offline = 1; AudioUnitSetProperty(au, kAudioUnitProperty_OfflineRender, kAudioUnitScope_Global, 0, &offline, sizeof offline);
    check(AudioUnitInitialize(au), "initialize");

    CFPropertyListRef state = nullptr; UInt32 sz = sizeof state;
    check(AudioUnitGetProperty(au, kAudioUnitProperty_ClassInfo, kAudioUnitScope_Global, 0, &state, &sz), "get state");
    NSMutableDictionary *dict = [(__bridge NSDictionary *)state mutableCopy];
    if (dump) {
      NSData *js = dict[@"jucePluginState"];
      [js writeToFile:@(argv[2]) atomically:YES];
      NSLog(@"state keys: %@", dict.allKeys);
      return 0;
    }
    // The plug-in's state is the patch XML itself (seen with --dump-state).
    NSData *blob = [NSData dataWithContentsOfFile:@(argv[1])];
    if (!blob) { fprintf(stderr, "can't read patch\n"); return 1; }
    dict[@"jucePluginState"] = blob;
    CFPropertyListRef newState = (__bridge CFPropertyListRef)dict;
    check(AudioUnitSetProperty(au, kAudioUnitProperty_ClassInfo, kAudioUnitScope_Global, 0, &newState, sizeof newState), "set state");

    double seconds = atof(argv[3]); long long total = (long long)(seconds * gRate);
    std::vector<float> out((size_t)total * gChannels);
    std::vector<std::vector<float>> bufs(gChannels, std::vector<float>(maxFrames));
    AudioBufferList *abl = (AudioBufferList *)calloc(1, sizeof(AudioBufferList) + sizeof(AudioBuffer) * gChannels);
    AudioTimeStamp ts = {}; ts.mFlags = kAudioTimeStampSampleTimeValid;
    while (gFrame < total) {
      UInt32 n = (UInt32)std::min<long long>(maxFrames, total - gFrame);
      abl->mNumberBuffers = gChannels;
      for (int c = 0; c < gChannels; c++) { abl->mBuffers[c].mNumberChannels = 1; abl->mBuffers[c].mDataByteSize = n * 4; abl->mBuffers[c].mData = bufs[c].data(); }
      AudioUnitRenderActionFlags fl = 0; ts.mSampleTime = gFrame;
      check(AudioUnitRender(au, &fl, &ts, 0, n, abl), "render");
      for (UInt32 i = 0; i < n; i++) for (int c = 0; c < gChannels; c++) out[(gFrame + i) * gChannels + c] = bufs[c][i];
      gFrame += n;
    }
    writeWav(argv[2], out, gChannels, (int)gRate);
    double peak = 0, ss = 0; for (float v : out) { peak = std::max(peak, (double)std::fabs(v)); ss += v * v; }
    fprintf(stderr, "rendered %.1f s, %d ch: peak %.4f rms %.5f\n", seconds, gChannels, peak, std::sqrt(ss / out.size()));
  }
  return 0;
}
