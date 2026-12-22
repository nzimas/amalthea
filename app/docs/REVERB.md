# The master REVERB

Since build 250 every appliance with a master REVERB has the same one: TRACKER, GRANOLA, DRUMATIC, ARSONIST, PARLIAMENT, ATTIC,
UNIVERSE and VAULT. It is the reverb of VAULT's Biofield. Before it there was TAL-Reverb-III
(docs/TAL-REVERB-AND-TAILS.md). SPACE, the insert, stays CloudSeed; VAULT's synthesizers keep the effects of their own panels.

## Where it comes from

Part of Biofield's DSP is translated from the original it is modeled after (docs/VAULT.md, BIOFIELD). Its reverb is two routines of that: one
plays sixteen frames, one turns seven controls into coefficients. A tool takes both, and the tables they read, into
`src/biofield_reverb_core.inc`, with memories folded to what they touch. That file is never edited by hand.

Inside: both inputs summed, a filter (Lowpass, Highpass), six allpasses (Diffusion), then twelve taps of a line of 24576 words, each
with a filter (Damping) and a gain (Decay), mixed into one another and out to two sides. Size and Shape place the taps.

`BiofieldReverb` (`src/biofield_reverb.*`) is that and nothing more: 24-bit words, 44.1 kHz, sixteen frames at a time. One thing is ours: the
program begins its sound anew when a control moves; here what rings goes on ringing.

## As a master bus

`MasterReverb` is one instance an appliance, fed by sends. Around the instrument's part:

| Control | What it does |
| --- | --- |
| DECAY | the instrument's Decay, set to ring as long as the reverb before it did: 0% 0.7 s, 20% 1.9 s, 35% 5.3 s, 50% 11 s, 80% 34 s, 100% over two minutes |
| PREDELAY | 0 to 1 s, before it (it answers some 10 ms later by itself) |
| LOW, HIGH (TRACKER: LOW TONE, HIGH TONE) | two shelves before it, 0 to -18 dB; TRACKER's LOW FREQ and HIGH FREQ move them |
| WIDTH | after it, from mono to its full width |
| LEVEL (RETURN, MIX) | as before |

Its other controls stand where they suit most sounds: Size 53, Shape 64, Diffusion 100, Damping 110, Highpass 0. DECAY at 35%,
where every appliance starts, is its Decay, 100. Lowpass is open, since HIGH does that. The controls are those there were, with the
same ranges, so sessions and snapshots load as they are and keep their lengths; loudness is matched where appliances start.

It is played 18 dB lower than full scale inside, for a mix can be louder than one instrument, and brought up after. Its own rounding
goes round for ever at -91 dBFS and below; there it falls asleep, and costs nothing until something comes. It adds 16 frames of
latency.

## Checks

`biofield_reverb_tests`:

- `exact`: the whole program plays chords with its reverb on, eight settings. `BiofieldReverb`, given the same input, returns the same
  words as the program's routine, and the whole program's reverb memory holds the same words too.
- `master`: width, predelay, shelves, lengths, no clicks when DECAY turns, nothing allocated, no bad number stays.
- `sleep`: silent in the end.

Cost on the Mac (`benchmark_reverb`): 0.39% of a core; TAL took 0.30%. Not measured on the Brick.
