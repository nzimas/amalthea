# Audrey II and DaisySP

AUDREY (src/audrey_dsp.cpp) is a transcription of the Audrey II firmware's engine and controls, and of the DaisySP
pieces it uses. Nothing here is compiled from these projects: the code was translated into src/audrey_dsp.cpp, which
says what changed and why.

- Audrey II, https://github.com/Synthux-Academy/Audrey-II at e8a1854e880b0551e7a66660d2ff9e9c644db119. MIT
  (LICENSE-Audrey-II). Concept and firmware by Nick Donaldson (Infrasonic Audio), visual and hardware design by Roey
  Tsemah. Taken: FeedbackSynthEngine, FeedbackSynthControls, KarplusString, EchoDelay, BiquadFilters, DSPUtils,
  ParameterRegistry, SmoothedValue.
- DaisySP, https://github.com/electro-smith/DaisySP at 2c72eaf9eac5fc0dca1919d65d606da907832618. MIT (LICENSE-DaisySP).
  Taken: DelayLine, DcBlock, CrossFade, Overdrive, WhiteNoise, Limiter, and fmap, fonepole, mtof, SoftClip, SoftLimit.
- DaisySP-LGPL at c89d380c62620d6fee9105c5035e081c9b7ea843. LGPL 2.1 (LICENSE-DaisySP-LGPL), Sean Costello, Istvan
  Varga, Paul Batchelor. Taken: ReverbSc, Tone. Amalthea is GPLv3, which the LGPL allows.
