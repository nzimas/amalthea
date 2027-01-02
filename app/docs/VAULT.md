# VAULT

VAULT holds classic synthesizers, recreated, each playable from a sequencer over MIDI. It is the thirteenth appliance, and
PARLIAMENT seats four of them. On its shelf: Yamaha's CS-80, since build 239, ARP's 2600, Biofield
and New England Digital's Synclavier. Each is also an ENGINE of GRANOLA's SYNTH (docs/GRANOLA.md).

A session holds one synthesizer. Enter VAULT and the shelf opens: LEFT / RIGHT a machine, ENTER takes it. It arrives with a
recipe and a sequence drawn, stopped, dry, with the key filter off. In PARLIAMENT, SETUP begins with SYNTH: it changes which synthesizer sits
there, and each is found again as it was left.

## Hands

| | |
| --- | --- |
| LEFT / RIGHT | next control on panel |
| UP / DOWN | moves its cap, held it goes faster |
| ENTER | a switch's next place. On a jack (ARP 2600, LUNA): a cable in hand, see there. On VCS3's matrix: the next pin, and there UP / DOWN go from hole to hole (docs/VCS3.md). On PLIANT's: a pin, then its settings (docs/PLIANT.md). On ACXEL's SOUND A and B: the card's samples (docs/ACXEL.md) |
| SHIFT + UP / DOWN | OCTAVE, -3 to +3: everything it plays from the next note on, MIDI and sequence alike. Also in SETTINGS, SEQ |
| SHIFT + LEFT / RIGHT | next section |
| FUNC + UP / DOWN | row above or below |
| F1 / F2 | section back, section on |
| FUNC + F1 / F2 | undo, redo, thirty steps |
| PLAY | its sequence |
| Y | LIFEBLOOD over the synthesizer, its one stereo input. BACK or F1 returns. In a seat, PARLIAMENT's |
| SHIFT + Y | RECIPES by family. LEFT / RIGHT, or F1 / F2: family. UP / DOWN: recipe, with SHIFT five on. Each is heard as you reach it, through PLAY or over MIDI. ENTER takes it, BACK leaves the sound as it was, FUNC + X held takes it varied |
| SHIFT + B held | new sequence: pitch, rhythm and modulation at once |
| X | this control, drawn anew. Held: its section. SHIFT + X held: new tone. FUNC + X held: variation |
| A | MIDI LEARN for this control. FUNC + A lets go of its CC |
| B | SETTINGS: SETUP, SEQ, MIDI, CC, FX, SPKR; F1 / F2 change the tab, in a seat too |
| Bottom middle | SNAPSHOTS, with SHIFT SESSIONS |
| Right stick (Brick Pro) | turned, 5 to 20 controls at once; its click draws them, SHIFT + click lets them go |

SHIFT + X held makes a tone of its own. It takes a recipe, crosses its rows, oscillators, filters, envelopes, ring and sub oscillator
with those of others, of its family and from elsewhere, then moves them. VOLUME is set by listening to it, so it is as loud as the
recipe it began from, and a tone that comes out silent is made again. It is named by family and number. Recipes themselves are in
SETUP, RECIPE.

FX holds REVERB and DELAY; SHIFT + F1 / F2 goes from one to the other. DELAY is the master delay of GRANOLA and PARLIAMENT, crossed from
side to side: MIX, TIME (20 ms to 2 s), FEEDBACK, TONE (dark, flat, bright). It comes before REVERB. A MIX goes from dry alone (0%) to wet
alone (100%); at 50% both are whole. REVERB is the Biofield's own, as in every appliance (docs/REVERB.md); it does nothing with LEVEL at 0%. Both are off in a new session, and SETUP has the amount of each. A seat
has PARLIAMENT's instead.

Draws start from recipes set by hand and never from chance alone. LEVEL, VOLUME, REVERB, DELAY, the foot switches and MIDI are the
performer's: no draw moves them, save VOLUME, which comes with a recipe so that recipes are equally loud. Snapshots hold the
whole machine with its sequence, PLAY, SCALE, ROOT, OCTAVE, LEVEL, REVERB, DELAY and LIFEBLOOD with its BYPASS. MIDI settings stay with the session, so a sequencer keeps its grip when
the sound is another.

LIFEBLOOD comes after LEVEL and before DELAY, and follows VAULT's TEMPO. Once opened, the synthesizer plays through it until VAULT is
left; PLAY on its pages is BYPASS. Its network and snapshots are saved beside the session, `slot-NN.lifeblood`.

## The right stick (Brick Pro)

As in ATTIC and UNIVERSE: turned in a circle like a knob, a turn and a half from the middle to either end.

- **Click** draws 5 to 20 controls, each with its own distance and direction, some up while others go down. In the middle they are
  where they were. **SHIFT + click** lets them go where they stand. Undo takes both back.
- It takes only controls MODULATION leaves alone, in any of its variations. When MODULATION is given one of them later, the stick
  lets go of it. With TARGETS at ALL nothing is left for it.
- Never a switch, VOLUME or PITCH, nor a control that does nothing just then (RING SPEED with RING at nothing).
- White frames mark what it holds. A control moved by hand or by a CC goes on from there. Snapshots and sessions keep it all.

## SEQ

Every synthesizer of VAULT has a sequence generator, alone and in a PARLIAMENT seat. SETTINGS, SEQ has three sides: PITCH, RHYTHM and
MODULATION. LEFT / RIGHT on the top line, or SHIFT + F1 / F2, goes from one to the next. Each has a die: ENTER on it, or X, rolls that
side and leaves the other two. SHIFT + B held rolls all three, from the panel or from SETTINGS. In PARLIAMENT's Seats view, SHIFT + A
held does it for the seat chosen. FUNC + F1 / F2 undo and redo. With SHIFT or FUNC, LEFT / RIGHT goes in larger steps.

**PITCH**

| | |
| --- | --- |
| SCOPE | ANY, LEAD, BASSLINE, CHORDS, ARPEGGIO, OSTINATO, PERCUSSION, DRONE, TWO HANDS, and PHRASE, the recipe's own. ANY picks one that suits the recipe |
| LINE | way of making notes, 63 in all: ten leads (SONG, CALL, ANSWER, ARCH, RUNS...), ten basses (ACID, WALKING, BERLIN...), ten kinds of chord, nine arpeggios, eight ostinati, six for drums, six drones, four for two hands |
| HARMONY, CHANGE | progression by degrees, and how long each chord stands. FREE: the seed's own progression, two to eight chords, each one that may follow the last. Draws take it about half the time. It runs on its own clock, so a short loop goes through a long progression |
| KEY | root note, C to B. SETUP's ROOT when its SCALE is on, else the sequence's own, drawn with the session. A seat takes PARLIAMENT's |
| SCALE | SETUP's when on, else the sequence's own, drawn with the session. A seat takes PARLIAMENT's |
| OCTAVE, RANGE | where it lies, how far it reaches |
| CYCLES | what a variation does. DRIFTS: a note or two change each time. ANSWERS: its end is another. MOVES: whole line up or down by degrees. OCTAVES: notes leap. TURNS: it starts elsewhere in itself. MIRRORS: its end upside down or backwards. LEARNS: another way through the line, from what usually follows what in it; first and last notes stay. FREE: any of these |
| VARIATION, EVERY | how much, and every how many cycles |

A drawn sequence stays in its register: RANGE at one octave, CYCLES at DRIFTS or ANSWERS, chords slower to move. One draw in eight travels: a wider
RANGE, and any of CYCLES, MOVES and OCTAVES included. All of it can still be set by hand.

**RHYTHM**: TEMPO (PARLIAMENT's in a seat), RHYTHM (67: bars written out, from SINGING to KOPANITSA, and four made by rule, EUCLID,
SYNCOPATED, SIEVE, SCATTER), LENGTH 1 to 64 steps, CLOCK 1/2 to 1/32 with triplets, DENSITY (50% as written; under it weakest notes go
first, over it strongest empty places fill first), SWING, GATE (95% and over: held to the next note), ACCENT, and its own VARIATION and
EVERY. How hard notes are rises and falls smoothly through eight cycles, further with ACCENT.

**MODULATION** moves the panel's controls from lanes of events. It is OFF, with TARGETS at OFF, in every new sequence and with every new tone (SHIFT + X); its own die leaves TARGETS where it is. TARGETS: none, one, or all of them. MOTION: STEPS, GLIDES, WAVES,
RAMPS, PULSES, BLOCKS or MIXED. DEPTH, PACE, SMOOTH, and its own VARIATION and EVERY. It moves around the values on the panel and never
writes them: STOP, and the panel is heard as it stands. A control moved by hand or by a CC takes its modulation along. VOLUME,
PITCH, the foot switches, LEVEL and REVERB stay the performer's. Switches turn on the half bar at the soonest. Feet go by octaves, so
nothing leaves the key.

Names are frames, never pieces. A RHYTHM says how dense a bar is, where it leans and how close its notes come; each seed strikes its
own bar in that manner. A timeline (SON CLAVE, SHIKO...) keeps its long and short steps and puts them in another order. A LINE says
how it moves; its cells, loops, voicings and turns are the seed's. Out of 60 seeds of one rhythm, 84% give a bar no other gave; of one
line, 95%. Scale, harmony, phrase form and cadence hold throughout.

How it works (`src/vault_seq.cpp`, our own code): nothing is stored but seeds and settings. Any cycle is worked out from them and its
number, the same each time, so a snapshot brings back every variation to come and the screen shows the very cycle that is heard. A line
is made at home first, motif before notes, with phrase form and cadence. A cycle's variation is laid over it, then harmony bends it:
strong notes of a lead go to the nearest chord tone, a bass follows the root, chords take the nearest inversion. After eight
variations home returns. A cycle never holds more than eight notes. With many TARGETS they share up to six motions and each goes
less far, so all of them at once is still one sound.

`vault_render seq SEED [cycles] [scope]` prints one, `tune SEED SECONDS FILE [scope] [recipe]` renders it, `survey N` measures N of each scope.

## MIDI

Notes come in over Bluetooth MIDI, or over USB with USB AUDIO IN on (SETTINGS, MIDI, USB, or the device's USB tab), which makes the
Brick the host. OXI One has been played over Bluetooth. SEQ12 has DIN sockets alone: it needs a USB MIDI interface or a Bluetooth MIDI adapter. OXI One connects either way.

- **CHANNEL** ALL, or 1 to 16. With ALL, each channel's bend and pressure reach that channel's notes alone, so OXI One MkII's
  Channel Multiplex plays them one by one.
- **SCALE and ROOT** (SETUP) hold incoming notes to a key, nearest note first. OFF by default: OXI One does this itself, SEQ12 does
  not. In PARLIAMENT, SCALE ON takes PARLIAMENT's key.
- **PRESSURE** of a channel goes to ALL NOTES, to the LAST NOTE, or nowhere (EACH NOTE ONLY). Polyphonic pressure always reaches its note.
- **TOUCH CC** makes a control change the touch, for sequencers without aftertouch.
- **PROGRAM** change recalls SNAPSHOTS 1 to 64, or recipes, or nothing. It reaches the first 128 recipes; RECIPES reaches all.
- **MPE** on: channel 1 master, 2 to 16 a note each, CC 74 slides its filters.
- **PICKUP** on: a knob takes hold once it passes where the control stands.
- **KEEP** stores this MIDI setup for new sessions.

Every control has a CC from the start, can learn another, and has an NRPN with fourteen bits: MSB 16, LSB from the chart. Numbers with a
meaning of their own are not given away: 1 wheel (vibrato), 6 and 38 data, 7 volume, 11 expression, 64 sustain, 65 portamento, 66
sostenuto, 96 to 101. OXI One sends 105 to 107 as transport, so nothing sits there. Notes land where they fell inside the
audio block, one block later, so sixteenths keep their spacing.

`reference/VAULT-CS-80.oxiindef`, `VAULT-ARP-2600.oxiindef` and `VAULT-BIOFIELD.oxiindef` name every lane on OXI One. `vault_render cc FILE`,
`vault_render arp2600 cc FILE` and `vault_render biofield cc FILE` write them.

## CS-80

The panel is all that stands above its keys, black, wider than the screen. Performance levers rest at the top and are
pulled down for more, as on the instrument. Ninety-three controls in eighteen sections, twenty-two factory tones, 309 recipes in eighteen
families. Our own code throughout.

### What it is made of

Eight notes, two channels each. A channel is a sawtooth, a pulse with its own width modulation, noise, a high-pass then a low-pass filter
of twelve decibels, a sine that joins after both filters, and two amplifiers. After the sum of all: ring modulator, then
tremolo or chorus. Eight notes held cost 0.3% of one Mac core; on the Brick it is not measured yet.

### What is documented, and where

| | Law here | Source |
| --- | --- | --- |
| Filter cutoff | 1 kHz at 5 V for C an octave under middle C; follows the key; 22.6 Hz at the least | service manual, filter chip |
| Resonance | Q 0.5 to 5, never oscillates; lever and RESONANCE meet halfway; softer at high cutoffs | service manual; Haible's model |
| What moves the filters | low-pass, in lever volts: IL and AL 4.15, BRILLIANCE 2.66, touch 6.4, keyboard 2.76. High-pass: 0.47 of the envelope, 0.325 of the rest | resistors, service manual pages 39, 41 |
| Filter envelope | starts under the lever by IL, up by AL, settles on the lever, let go falls to IL again | owner's manual |
| Times | attack 1 ms to 1 s, decay and release 10 ms to 10 s, double for each volt | service manual |
| Level | LEVEL, both touches, keyboard and sub oscillator add as currents: touch opens a voice from nothing | page 41 |
| Initial touch | held with the note, sags over 3.3 s | keyboard circuit |
| BEND | starts five semitones' worth under, gone in 50 ms | page 17; its depth is inferred |
| Ring modulator | one for all; sine; its envelope raises SPEED by about 5.5 octaves, starts again only once all keys are up; MODULATION fades from sound to product | service manual |
| Tremolo, chorus | one delay line with two taps, four amplifiers moved by a quick and a slow sine, nine to one | overall diagram, page 56 |
| Portamento | 0.17 ms to 0.16 s a semitone | service manual |
| Levels | sine 1.00 V, square through open filters 0.80 V | adjustment procedure |
| Notes | eight, next free circuit in turn, a ninth key is silent | owner's manual |
| SUSTAIN I, II | I: ringing notes stay where they are when the ribbon moves. II: a new note ends them | owner's manual |
| Tones | levers of all twenty-two read off the manual's diagrams, to a third of a mark | owner's manual, pages 28 to 30 |

### What is inferred

No page read gives these: depth of vibrato and bend in cents (set so that DETUNE is one semitone, the others in the ratio of their
resistors: 1.07, 1.31, 5), octaves a volt at the filter (0.87), overshoot of the envelopes' attack, where the filters begin to bend, how
far the chorus moves its clock, full swing of the sub oscillator. Each is one constant at the top of `src/vault_cs80_dsp.cpp` or in
`src/vault_cs80.hpp`: a recording or a plug-in beside it settles them.

Every one of the sixteen circuits has its own fixed error in pitch, cutoff, time and level, and drifts a little.

Sources: [owner's and service manuals](https://synthfool.com/docs/Yamaha/CS_Series/), [adjustment
procedure](https://archive.org/details/sm_CS80_Adjustment_Procedures_and_updates), [overall
schematic](https://archive.org/details/cs80_circ4), Jürgen Haible's filter model. Teaching patches of the owner's manual are among the
recipes, marked M in `src/vault_cs80_recipes.inc`. For the later ones, pairings of factory tones documented on records, Yamaha's patch
charts for CS-10 and CS-30 and descriptions of published banks were starting points; their settings are our own.

### Chart

| Section | Control | CC | NRPN | Places |
| --- | --- | --- | --- | --- |
| SUSTAIN, PORTAMENTO | FOOT PEDAL | 26 | 16, 0 | 2 |
| SUSTAIN, PORTAMENTO | SUSTAIN | 27 | 16, 1 | |
| SUSTAIN, PORTAMENTO | PORTAMENTO | 5 | 16, 2 | |
| SUSTAIN, PORTAMENTO | SUSTAIN FOOT SWITCH | 28 | 16, 3 | 2 |
| SUSTAIN, PORTAMENTO | PORTAMENTO FOOT SWITCH | 37 | 16, 4 | 2 |
| SUSTAIN, PORTAMENTO | SUSTAIN MODE | 30 | 16, 5 | 2 |
| SUSTAIN, PORTAMENTO | PORTAMENTO, GLISSANDO | 29 | 16, 6 | 2 |
| TREMOLO, CHORUS | TREMOLO, CHORUS SPEED | 31 | 16, 7 | |
| TREMOLO, CHORUS | TREMOLO, CHORUS DEPTH | 33 | 16, 8 | |
| TREMOLO, CHORUS | TREMOLO | 34 | 16, 9 | 2 |
| TREMOLO, CHORUS | CHORUS | 35 | 16, 10 | 2 |
| TREMOLO, CHORUS | TREMOLO, CHORUS | 36 | 16, 11 | 2 |
| VCO I | I PWM SPEED | 40 | 16, 12 | |
| VCO I | I PWM | 41 | 16, 13 | |
| VCO I | I PULSE WIDTH | 42 | 16, 14 | |
| VCO I | I SQUARE | 43 | 16, 15 | 2 |
| VCO I | I SAWTOOTH | 44 | 16, 16 | 2 |
| VCO I | I NOISE | 45 | 16, 17 | |
| VCF I | I HPF | 46 | 16, 18 | |
| VCF I | I HPF RESONANCE | 47 | 16, 19 | |
| VCF I | I LPF | 48 | 16, 20 | |
| VCF I | I LPF RESONANCE | 49 | 16, 21 | |
| VCF I | I FILTER INITIAL LEVEL | 50 | 16, 22 | |
| VCF I | I FILTER ATTACK LEVEL | 51 | 16, 23 | |
| VCF I | I FILTER ATTACK | 52 | 16, 24 | |
| VCF I | I FILTER DECAY | 53 | 16, 25 | |
| VCF I | I FILTER RELEASE | 54 | 16, 26 | |
| VCA I | I VCF LEVEL | 55 | 16, 27 | |
| VCA I | I SINE | 56 | 16, 28 | |
| VCA I | I ATTACK | 57 | 16, 29 | |
| VCA I | I DECAY | 58 | 16, 30 | |
| VCA I | I SUSTAIN | 59 | 16, 31 | |
| VCA I | I RELEASE | 60 | 16, 32 | |
| VCA I | I LEVEL | 61 | 16, 33 | |
| TOUCH I | I INITIAL BRILLIANCE | 62 | 16, 34 | |
| TOUCH I | I INITIAL LEVEL | 63 | 16, 35 | |
| TOUCH I | I AFTER BRILLIANCE | 12 | 16, 36 | |
| TOUCH I | I AFTER LEVEL | 13 | 16, 37 | |
| VCO II | II PWM SPEED | 14 | 16, 38 | |
| VCO II | II PWM | 68 | 16, 39 | |
| VCO II | II PULSE WIDTH | 69 | 16, 40 | |
| VCO II | II SQUARE | 70 | 16, 41 | 2 |
| VCO II | II SAWTOOTH | 71 | 16, 42 | 2 |
| VCO II | II NOISE | 72 | 16, 43 | |
| VCF II | II HPF | 73 | 16, 44 | |
| VCF II | II HPF RESONANCE | 119 | 16, 45 | |
| VCF II | II LPF | 75 | 16, 46 | |
| VCF II | II LPF RESONANCE | 76 | 16, 47 | |
| VCF II | II FILTER INITIAL LEVEL | 77 | 16, 48 | |
| VCF II | II FILTER ATTACK LEVEL | 78 | 16, 49 | |
| VCF II | II FILTER ATTACK | 79 | 16, 50 | |
| VCF II | II FILTER DECAY | 80 | 16, 51 | |
| VCF II | II FILTER RELEASE | 81 | 16, 52 | |
| VCA II | II VCF LEVEL | 82 | 16, 53 | |
| VCA II | II SINE | 83 | 16, 54 | |
| VCA II | II ATTACK | 84 | 16, 55 | |
| VCA II | II DECAY | 85 | 16, 56 | |
| VCA II | II SUSTAIN | 86 | 16, 57 | |
| VCA II | II RELEASE | 87 | 16, 58 | |
| VCA II | II LEVEL | 88 | 16, 59 | |
| TOUCH II | II INITIAL BRILLIANCE | 89 | 16, 60 | |
| TOUCH II | II INITIAL LEVEL | 90 | 16, 61 | |
| TOUCH II | II AFTER BRILLIANCE | 91 | 16, 62 | |
| TOUCH II | II AFTER LEVEL | 92 | 16, 63 | |
| PITCH | PITCH | 93 | 16, 64 | |
| PITCH | FINE PITCH | 94 | 16, 65 | |
| PITCH | DETUNE CH II | 95 | 16, 66 | |
| RING MODULATOR | RING ATTACK TIME | 18 | 16, 67 | |
| RING MODULATOR | RING DECAY TIME | 19 | 16, 68 | |
| RING MODULATOR | RING DEPTH | 20 | 16, 69 | |
| RING MODULATOR | RING SPEED | 21 | 16, 70 | |
| RING MODULATOR | RING MODULATION | 22 | 16, 71 | |
| SUB OSCILLATOR | SUB OSCILLATOR | 104 | 16, 72 | 6 |
| SUB OSCILLATOR | SUB OSCILLATOR SPEED | 15 | 16, 73 | |
| SUB OSCILLATOR | SUB OSCILLATOR TO VCO | 16 | 16, 74 | |
| SUB OSCILLATOR | SUB OSCILLATOR TO VCF | 17 | 16, 75 | |
| SUB OSCILLATOR | SUB OSCILLATOR TO VCA | 108 | 16, 76 | |
| FEET | I FEET | 102 | 16, 77 | 6 |
| FEET | II FEET | 103 | 16, 78 | 6 |
| TONE SELECTOR | I TONE | 23 | 16, 79 | 12 |
| TONE SELECTOR | II TONE | 24 | 16, 80 | 12 |
| MIX | MIX | 8 | 16, 81 | |
| MIX | BRILLIANCE | 109 | 16, 82 | |
| MIX | RESONANCE | 110 | 16, 83 | |
| TOUCH RESPONSE | INITIAL PITCHBEND | 111 | 16, 84 | |
| TOUCH RESPONSE | AFTER TO SUB SPEED | 112 | 16, 85 | |
| TOUCH RESPONSE | AFTER TO SUB VCO | 113 | 16, 86 | |
| TOUCH RESPONSE | AFTER TO SUB VCF | 114 | 16, 87 | |
| KEYBOARD CONTROL | BRILLIANCE LOW | 115 | 16, 88 | |
| KEYBOARD CONTROL | BRILLIANCE HIGH | 116 | 16, 89 | |
| KEYBOARD CONTROL | LEVEL LOW | 117 | 16, 90 | |
| KEYBOARD CONTROL | LEVEL HIGH | 118 | 16, 91 | |
| KEYBOARD CONTROL | VOLUME | 25 | 16, 92 | |

## ARP 2600

One voice, or two notes with UPPER VOICE. The panel follows ARP's drawing, on black: every slider, jack and module box at its place, with the
keyboard's controls where the left speaker was. 124 controls in sixteen sections, forty-nine of them jacks, thirty-seven outputs to
plug in, 258 recipes in seventeen families. Our own code throughout.

### Cables

It is wired behind its panel, as ARP's is: the box under each jack says what arrives there. A cable plugged into the jack takes the place
of that wire. Any output goes to any jack, to as many as you like, sound and control alike.

| On a jack | |
| --- | --- |
| ENTER | takes a cable in hand. The arrows take it from output to output, ENTER plugs it in. ENTER on the output already there pulls it out, and the wire behind the panel is back. BACK puts it down |
| UP / DOWN | next output, without the trip |
| X | a cable some recipe has there, or any |

OPEN is a plug with nothing on its other end: it silences the wire. Cables hang over the panel in the colour of the module they come from.
Recipes, draws, variations, snapshots and sessions hold them like any other control. Jacks have no CC until LEARN gives one; each has
its NRPN.

### What it is made of

Everything runs at twice the sample rate, in step, in volts. So an oscillator bends another, or the filter, at the speed of sound, and a patch
may feed itself: a loop closes one sample late.

| | Law here | Source |
| --- | --- | --- |
| VCOs | one volt an octave; 10 Hz to 10 kHz, at L F 0.03 to 30 Hz, where keyboard CV is cut off. VCO 1: saw, square. VCO 2: triangle, sine, pulse. VCO 3: saw, pulse. VCO 2 has a saw besides, as later copies do | owner's manual |
| FM sliders | audio taper, through 100K, 220K and 470K: the first is strongest | service manual |
| VCF | two, on a switch. 4012: transistor ladder. 4072: four alike in a row, closing at 12 kHz, as ARP shipped from 1976. Both 24 dB an octave, 10 Hz to 10 kHz, sing from about half of RESONANCE on and then follow the keys | module schematics; US patent 4,011,466 |
| VCA | INITIAL GAIN, LINEAR and EXPONENTIAL add up; EXPONENTIAL is 10 dB a volt, so decays there are short | owner's manual |
| Envelopes | ADSR and AR, 10 V. Gate from the keyboard, or from the S/H clock | owner's manual |
| Ring modulator | A times B over five volts. AUDIO blocks what stands still, D C lets it through | owner's manual |
| Sample & hold | its noise comes filtered, its clock drives the electronic switch too | owner's manual |
| Reverberator | two springs, one a side, where low sounds run ahead of high ones | by ear |
| Keyboard | that of the 3620: duophonic, LFO with delayed vibrato, repeat, single or multiple triggers | 3620 service manual |

A patch that plays by itself plays while a key is down or PLAY is on, and stops after them.

Not on the original: KEY PRIORITY, velocity to filter and amplifier (VEL F, VEL A), velocity and pressure as outputs, the OPEN plug.
There is no oscillator sync: the original has none.

### What is inferred

Where the filters and the amplifier begin to bend, how far RESONANCE goes past singing, shape of the envelopes' curves, size of the
springs, drift. Constants stand at the top of `src/vault_arp2600_dsp.cpp`, laws of the sliders in `src/vault_arp2600.hpp`. On the Mac its voice
costs about 1% of a core; on the Brick it is not measured yet.

Sources: [owner's manual](https://archive.org/details/ETC1424), [service
manual](https://archive.org/details/arp-2600-service-manual), [module schematics](https://till.com/arptech/modmain.htm). Techniques of
the owner's manual and of published patch books were starting points for recipes; settings and names are our own.

### Chart

| Section | Control | CC | NRPN | Places |
| --- | --- | --- | --- | --- |
| PREAMPLIFIER | PREAMP GAIN | 12 | 16, 0 |  |
| PREAMPLIFIER | PREAMP RANGE | 13 | 16, 1 | 3 |
| PREAMPLIFIER | PREAMP IN | learn | 16, 2 | jack |
| ENVELOPE FOLLOWER | ENVELOPE FOLLOWER LEVEL | 14 | 16, 3 |  |
| ENVELOPE FOLLOWER | ENVELOPE FOLLOWER IN | learn | 16, 4 | jack |
| RING MODULATOR | RING MODULATOR INPUT | 15 | 16, 5 | 2 |
| RING MODULATOR | RING MODULATOR VCO 1 | 16 | 16, 6 |  |
| RING MODULATOR | RING MODULATOR VCO 2 | 17 | 16, 7 |  |
| RING MODULATOR | RING MODULATOR IN 1 | learn | 16, 8 | jack |
| RING MODULATOR | RING MODULATOR IN 2 | learn | 16, 9 | jack |
| VCO 1 | VCO 1 FREQUENCY | 18 | 16, 10 |  |
| VCO 1 | VCO 1 FINE TUNE | 19 | 16, 11 |  |
| VCO 1 | VCO 1 RANGE | 20 | 16, 12 | 2 |
| VCO 1 | VCO 1 FM, S/H | 21 | 16, 13 |  |
| VCO 1 | VCO 1 FM, ADSR | 22 | 16, 14 |  |
| VCO 1 | VCO 1 FM, VCO 2 | 23 | 16, 15 |  |
| VCO 1 | VCO 1 KBD CV IN | learn | 16, 16 | jack |
| VCO 1 | VCO 1 FM IN 1 | learn | 16, 17 | jack |
| VCO 1 | VCO 1 FM IN 2 | learn | 16, 18 | jack |
| VCO 1 | VCO 1 FM IN 3 | learn | 16, 19 | jack |
| VCO 2 | VCO 2 FREQUENCY | 24 | 16, 20 |  |
| VCO 2 | VCO 2 FINE TUNE | 26 | 16, 21 |  |
| VCO 2 | VCO 2 PULSE WIDTH | 27 | 16, 22 |  |
| VCO 2 | VCO 2 RANGE | 28 | 16, 23 | 2 |
| VCO 2 | VCO 2 FM, S/H | 29 | 16, 24 |  |
| VCO 2 | VCO 2 FM, ADSR | 30 | 16, 25 |  |
| VCO 2 | VCO 2 FM, VCO 1 | 31 | 16, 26 |  |
| VCO 2 | VCO 2 PULSE WIDTH MODULATION | 33 | 16, 27 |  |
| VCO 2 | VCO 2 KBD CV IN | learn | 16, 28 | jack |
| VCO 2 | VCO 2 FM IN 1 | learn | 16, 29 | jack |
| VCO 2 | VCO 2 FM IN 2 | learn | 16, 30 | jack |
| VCO 2 | VCO 2 FM IN 3 | learn | 16, 31 | jack |
| VCO 2 | VCO 2 PULSE WIDTH IN | learn | 16, 32 | jack |
| VCO 3 | VCO 3 FREQUENCY | 34 | 16, 33 |  |
| VCO 3 | VCO 3 FINE TUNE | 35 | 16, 34 |  |
| VCO 3 | VCO 3 PULSE WIDTH | 36 | 16, 35 |  |
| VCO 3 | VCO 3 RANGE | 37 | 16, 36 | 2 |
| VCO 3 | VCO 3 FM, NOISE | 39 | 16, 37 |  |
| VCO 3 | VCO 3 FM, ADSR | 40 | 16, 38 |  |
| VCO 3 | VCO 3 FM, VCO 2 | 41 | 16, 39 |  |
| VCO 3 | VCO 3 KBD CV IN | learn | 16, 40 | jack |
| VCO 3 | VCO 3 FM IN 1 | learn | 16, 41 | jack |
| VCO 3 | VCO 3 FM IN 2 | learn | 16, 42 | jack |
| VCO 3 | VCO 3 FM IN 3 | learn | 16, 43 | jack |
| VCF | VCF FREQUENCY | 74 | 16, 44 |  |
| VCF | VCF FINE TUNE | 42 | 16, 45 |  |
| VCF | VCF RESONANCE | 71 | 16, 46 |  |
| VCF | VCF TYPE | 43 | 16, 47 | 2 |
| VCF | VCF IN, RING MOD | 44 | 16, 48 |  |
| VCF | VCF IN, VCO 1 | 45 | 16, 49 |  |
| VCF | VCF IN, VCO 2 | 46 | 16, 50 |  |
| VCF | VCF IN, VCO 3 | 47 | 16, 51 |  |
| VCF | VCF IN, NOISE | 48 | 16, 52 |  |
| VCF | VCF FROM ADSR | 49 | 16, 53 |  |
| VCF | VCF FROM VCO 2 | 50 | 16, 54 |  |
| VCF | VCF AUDIO IN 1 | learn | 16, 55 | jack |
| VCF | VCF AUDIO IN 2 | learn | 16, 56 | jack |
| VCF | VCF AUDIO IN 3 | learn | 16, 57 | jack |
| VCF | VCF AUDIO IN 4 | learn | 16, 58 | jack |
| VCF | VCF AUDIO IN 5 | learn | 16, 59 | jack |
| VCF | VCF KBD CV IN | learn | 16, 60 | jack |
| VCF | VCF CONTROL IN 1 | learn | 16, 61 | jack |
| VCF | VCF CONTROL IN 2 | learn | 16, 62 | jack |
| ENVELOPES | ATTACK | 73 | 16, 63 |  |
| ENVELOPES | DECAY | 75 | 16, 64 |  |
| ENVELOPES | SUSTAIN | 79 | 16, 65 |  |
| ENVELOPES | RELEASE | 72 | 16, 66 |  |
| ENVELOPES | AR ATTACK | 51 | 16, 67 |  |
| ENVELOPES | AR RELEASE | 52 | 16, 68 |  |
| ENVELOPES | GATE FROM | 53 | 16, 69 | 2 |
| ENVELOPES | MANUAL START | 54 | 16, 70 | 2 |
| ENVELOPES | S/H GATE IN | learn | 16, 71 | jack |
| VCA | VCA INITIAL GAIN | 55 | 16, 72 |  |
| VCA | VCA IN, VCF | 56 | 16, 73 |  |
| VCA | VCA IN, RING MOD | 57 | 16, 74 |  |
| VCA | VCA FROM AR | 58 | 16, 75 |  |
| VCA | VCA FROM ADSR | 59 | 16, 76 |  |
| VCA | VCA AUDIO IN 1 | learn | 16, 77 | jack |
| VCA | VCA AUDIO IN 2 | learn | 16, 78 | jack |
| VCA | VCA LINEAR IN | learn | 16, 79 | jack |
| VCA | VCA EXP IN | learn | 16, 80 | jack |
| MIXER, REVERB | PAN | 10 | 16, 81 |  |
| MIXER, REVERB | MIXER, VCF | 60 | 16, 82 |  |
| MIXER, REVERB | MIXER, VCA | 61 | 16, 83 |  |
| MIXER, REVERB | SPRING LEFT | 62 | 16, 84 |  |
| MIXER, REVERB | SPRING RIGHT | 63 | 16, 85 |  |
| MIXER, REVERB | LEFT IN | learn | 16, 86 | jack |
| MIXER, REVERB | PAN IN | learn | 16, 87 | jack |
| MIXER, REVERB | RIGHT IN | learn | 16, 88 | jack |
| MIXER, REVERB | MIXER IN 1 | learn | 16, 89 | jack |
| MIXER, REVERB | MIXER IN 2 | learn | 16, 90 | jack |
| MIXER, REVERB | SPRING IN | learn | 16, 91 | jack |
| KEYBOARD | PORTAMENTO | 5 | 16, 92 |  |
| KEYBOARD | TRIGGER | 67 | 16, 93 | 2 |
| KEYBOARD | REPEAT | 68 | 16, 94 | 3 |
| KEYBOARD | LFO SPEED | 69 | 16, 95 |  |
| KEYBOARD | VIBRATO DELAY | 70 | 16, 96 |  |
| KEYBOARD | VIBRATO DEPTH | 76 | 16, 97 |  |
| KEYBOARD | VELOCITY TO VCF | 77 | 16, 98 |  |
| KEYBOARD | VELOCITY TO VCA | 78 | 16, 99 |  |
| KEYBOARD | KEY PRIORITY | 80 | 16, 100 | 3 |
| KEYBOARD | TUNING | 81 | 16, 101 |  |
| KEYBOARD | VIBRATO IN | learn | 16, 102 | jack |
| NOISE | NOISE COLOUR | 82 | 16, 103 |  |
| NOISE | NOISE LEVEL | 83 | 16, 104 |  |
| VOLTAGE PROCESSORS | PROCESSOR 2, -10 V | 84 | 16, 105 |  |
| VOLTAGE PROCESSORS | PROCESSOR 4, KBD CV | 85 | 16, 106 |  |
| VOLTAGE PROCESSORS | PROCESSOR 6, +10 V | 86 | 16, 107 |  |
| VOLTAGE PROCESSORS | LAG TIME | 87 | 16, 108 |  |
| VOLTAGE PROCESSORS | PROCESSOR IN 1 | learn | 16, 109 | jack |
| VOLTAGE PROCESSORS | PROCESSOR IN 2 | learn | 16, 110 | jack |
| VOLTAGE PROCESSORS | PROCESSOR IN 3 | learn | 16, 111 | jack |
| VOLTAGE PROCESSORS | PROCESSOR IN 4 | learn | 16, 112 | jack |
| VOLTAGE PROCESSORS | PROCESSOR IN 5 | learn | 16, 113 | jack |
| VOLTAGE PROCESSORS | PROCESSOR IN 6 | learn | 16, 114 | jack |
| VOLTAGE PROCESSORS | LAG IN | learn | 16, 115 | jack |
| SAMPLE & HOLD | S/H LEVEL | 88 | 16, 116 |  |
| SAMPLE & HOLD | CLOCK RATE | 89 | 16, 117 |  |
| SAMPLE & HOLD | S/H IN | learn | 16, 118 | jack |
| SAMPLE & HOLD | EXT CLOCK IN | learn | 16, 119 | jack |
| ELECTRONIC SWITCH | SWITCH IN A | learn | 16, 120 | jack |
| ELECTRONIC SWITCH | SWITCH IN B | learn | 16, 121 | jack |
| ELECTRONIC SWITCH | SWITCH IN C | learn | 16, 122 | jack |
| VOLUME | VOLUME | 25 | 16, 123 |  |

## BIOFIELD

Modeled after the Blofeld: three oscillators with wavetables, two filters, four envelopes, three LFOs, a matrix of sixteen, two effects.
Black panel, white lettering. 223 controls, 484 recipes in eighteen families, 16 voices.

### Its panel

A control is where the instrument has it: in the matrix on the right, on the dial under its column, with its lamp lit; or on a page of
the display, on one of the two dials under it. The display draws what is being turned: a wave in its table, the filter's curve, an
envelope, an LFO, the mixer, five slots of the modulation matrix. LEFT / RIGHT goes through the controls. FUNC + UP / DOWN goes to the same
control of the next oscillator, filter, envelope, LFO or matrix slot. UP / DOWN moves one of the display's own steps, 0 to 127 or -64 to
+63. Lamps under the logo are voices.

### What it is made of

Part of its DSP is translated from the original (`src/vault_biofield_core*`, written by a tool, never by hand), and checked against it: patches
at random gave the same samples. It runs 32 samples a turn, integers of 24 bits, its own order of voices.

Around it (`src/vault_biofield_dsp.cpp`), ours: notes and controls arrive as the instrument's own messages and parameters; each key of an MPE
controller bends alone, by a hook at the voice's pitch; SYSTEM VOLUME comes after the program.

### Its recipes

484 in eighteen families (`src/vault_biofield_recipes.inc`). What is clocked stands at 120 BPM. None has delay or reverb, since Amalthea has
its own, and draws never choose them either. Both remain on the panel for whoever wants them.

### Its MODULATION

SEQ moves few controls here, chosen by the patch: pulse width and wave of oscillators that are heard, detune of a unisono, cutoff,
resonance, envelope amount and drive of filters in use, decays, speeds of LFOs at work, mix of an effect that is on. Never an attack,
a level, noise, pitch, or anything at rest. A cutoff moves in proportion to where it stands.

The first ten TARGETS are chosen with care, with VARIATION at 0, so the same ones stay. TARGETS and VARIATION go further by hand: past ten,
the remaining controls follow, idle ones last.

A drawn rhythm suits the sound's attack: where notes would end before the sound has risen, GATE goes up to 100, then CLOCK slows.

### What is not from the instrument

- **Wave memory.** Shapes 5 to 72 are made by formula from what each name says (`src/vault_biofield_waves.cpp`). No recipe uses them. Shapes
  73 to 123 are wavetables as Surge XT distributes them.
- **Left out:** samples, arpeggiator (SEQ plays), Clk. Delay, clocked LFO speeds. Triple FX is without its choice of drive curve.
- **Pace of messages.** Notes and controls arrive one after another, as by cable. Sent all at once, a key's pressure could land in a comb filter
  that had not begun, which then wrote over the instrument's memory.
- **Comb filters share 24 delay slots,** two a voice for each. When they run out, an older voice gives up its own. The program recognised that voice
  by a word which also holds pressure, and could take nobody's; ours looks in its list of owners.
- **A spoiled memory is mended.** Should the program ever go where it has no code, the instrument starts again with the same settings and keys.
  The tests play long sessions, and it never happens there.
- Cost on the Brick has not been measured. On a Mac eight notes take about 1% of a core.

### Chart

| Section | Control | CC | NRPN | Places |
| --- | --- | --- | --- | --- |
| OSCILLATOR 1 | OSC 1 SHAPE | 31 | 16, 0 | 124 |
| OSCILLATOR 1 | OSC 1 SEMITONE | 28 | 16, 1 | 0 |
| OSCILLATOR 1 | OSC 1 DETUNE | 29 | 16, 2 | 0 |
| OSCILLATOR 1 | OSC 1 LEVEL | 52 | 16, 3 | 0 |
| OSCILLATOR 1 | OSC 1 OCTAVE | 27 | 16, 4 | 9 |
| OSCILLATOR 1 | OSC 1 BALANCE | 53 | 16, 5 | 0 |
| OSCILLATOR 1 | OSC 1 PULSEWIDTH | 33 | 16, 6 | 0 |
| OSCILLATOR 1 | OSC 1 PWM AMOUNT | 34 | 16, 7 | 0 |
| OSCILLATOR 1 | OSC 1 PWM SOURCE | -1 | 16, 8 | 31 |
| OSCILLATOR 1 | OSC 1 BRILLIANCE | -1 | 16, 9 | 0 |
| OSCILLATOR 1 | OSC 1 FM SOURCE | -1 | 16, 10 | 12 |
| OSCILLATOR 1 | OSC 1 FM AMOUNT | 30 | 16, 11 | 0 |
| OSCILLATOR 1 | OSC 1 KEYTRACK | -1 | 16, 12 | 0 |
| OSCILLATOR 2 | OSC 2 SHAPE | 39 | 16, 13 | 124 |
| OSCILLATOR 2 | OSC 2 SEMITONE | 36 | 16, 14 | 0 |
| OSCILLATOR 2 | OSC 2 DETUNE | 37 | 16, 15 | 0 |
| OSCILLATOR 2 | OSC 2 LEVEL | 56 | 16, 16 | 0 |
| OSCILLATOR 2 | OSC 2 OCTAVE | 35 | 16, 17 | 9 |
| OSCILLATOR 2 | OSC 2 BALANCE | 57 | 16, 18 | 0 |
| OSCILLATOR 2 | OSC 2 PULSEWIDTH | 40 | 16, 19 | 0 |
| OSCILLATOR 2 | OSC 2 PWM AMOUNT | 41 | 16, 20 | 0 |
| OSCILLATOR 2 | OSC 2 PWM SOURCE | -1 | 16, 21 | 31 |
| OSCILLATOR 2 | OSC 2 BRILLIANCE | -1 | 16, 22 | 0 |
| OSCILLATOR 2 | OSC 2 FM SOURCE | -1 | 16, 23 | 12 |
| OSCILLATOR 2 | OSC 2 FM AMOUNT | -1 | 16, 24 | 0 |
| OSCILLATOR 2 | OSC 2 KEYTRACK | -1 | 16, 25 | 0 |
| OSCILLATOR 3 | OSC 3 SHAPE | 46 | 16, 26 | 5 |
| OSCILLATOR 3 | OSC 3 SEMITONE | 43 | 16, 27 | 0 |
| OSCILLATOR 3 | OSC 3 DETUNE | 44 | 16, 28 | 0 |
| OSCILLATOR 3 | OSC 3 LEVEL | 58 | 16, 29 | 0 |
| OSCILLATOR 3 | OSC 3 OCTAVE | 42 | 16, 30 | 9 |
| OSCILLATOR 3 | OSC 3 BALANCE | 59 | 16, 31 | 0 |
| OSCILLATOR 3 | OSC 3 PULSEWIDTH | 47 | 16, 32 | 0 |
| OSCILLATOR 3 | OSC 3 PWM AMOUNT | 48 | 16, 33 | 0 |
| OSCILLATOR 3 | OSC 3 PWM SOURCE | -1 | 16, 34 | 31 |
| OSCILLATOR 3 | OSC 3 BRILLIANCE | -1 | 16, 35 | 0 |
| OSCILLATOR 3 | OSC 3 FM SOURCE | -1 | 16, 36 | 12 |
| OSCILLATOR 3 | OSC 3 FM AMOUNT | 45 | 16, 37 | 0 |
| OSCILLATOR 3 | OSC 3 KEYTRACK | -1 | 16, 38 | 0 |
| OSC COMMON | OSC 2 SYNC TO OSC 3 | 49 | 16, 39 | 2 |
| OSC COMMON | PITCH SOURCE | -1 | 16, 40 | 31 |
| OSC COMMON | PITCH AMOUNT | 50 | 16, 41 | 0 |
| OSC COMMON | ALLOCATION | -1 | 16, 42 | 2 |
| OSC COMMON | UNISONO | -1 | 16, 43 | 6 |
| OSC COMMON | UNISONO DETUNE | -1 | 16, 44 | 0 |
| OSC COMMON | GLIDE | -1 | 16, 45 | 2 |
| OSC COMMON | GLIDE RATE | 5 | 16, 46 | 0 |
| OSC COMMON | GLIDE MODE | 51 | 16, 47 | 4 |
| RING MOD, NOISE | RING MOD LEVEL | 54 | 16, 48 | 0 |
| RING MOD, NOISE | RING MOD BALANCE | 55 | 16, 49 | 0 |
| RING MOD, NOISE | NOISE LEVEL | 60 | 16, 50 | 0 |
| RING MOD, NOISE | NOISE BALANCE | 61 | 16, 51 | 0 |
| RING MOD, NOISE | NOISE COLOUR | 62 | 16, 52 | 0 |
| FILTER 1 | FILTER 1 CUTOFF | 69 | 16, 53 | 0 |
| FILTER 1 | FILTER 1 RESONANCE | 70 | 16, 54 | 0 |
| FILTER 1 | FILTER 1 TYPE | 68 | 16, 55 | 12 |
| FILTER 1 | FILTER 1 ENV AMOUNT | 73 | 16, 56 | 0 |
| FILTER 1 | FILTER 1 KEYTRACK | 72 | 16, 57 | 0 |
| FILTER 1 | FILTER 1 ENV VELOCITY | 74 | 16, 58 | 0 |
| FILTER 1 | FILTER 1 MOD SOURCE | -1 | 16, 59 | 31 |
| FILTER 1 | FILTER 1 MOD AMOUNT | 75 | 16, 60 | 0 |
| FILTER 1 | FILTER 1 FM SOURCE | -1 | 16, 61 | 12 |
| FILTER 1 | FILTER 1 FM AMOUNT | 76 | 16, 62 | 0 |
| FILTER 1 | FILTER 1 DRIVE | 71 | 16, 63 | 0 |
| FILTER 1 | FILTER 1 DRIVE CURVE | -1 | 16, 64 | 13 |
| FILTER 1 | FILTER 1 PAN | 77 | 16, 65 | 0 |
| FILTER 1 | FILTER 1 PAN SOURCE | -1 | 16, 66 | 31 |
| FILTER 1 | FILTER 1 PAN AMOUNT | 78 | 16, 67 | 0 |
| FILTER 2 | FILTER 2 CUTOFF | 80 | 16, 68 | 0 |
| FILTER 2 | FILTER 2 RESONANCE | 81 | 16, 69 | 0 |
| FILTER 2 | FILTER 2 TYPE | 79 | 16, 70 | 12 |
| FILTER 2 | FILTER 2 ENV AMOUNT | 84 | 16, 71 | 0 |
| FILTER 2 | FILTER 2 KEYTRACK | 83 | 16, 72 | 0 |
| FILTER 2 | FILTER 2 ENV VELOCITY | 85 | 16, 73 | 0 |
| FILTER 2 | FILTER 2 MOD SOURCE | -1 | 16, 74 | 31 |
| FILTER 2 | FILTER 2 MOD AMOUNT | 86 | 16, 75 | 0 |
| FILTER 2 | FILTER 2 FM SOURCE | -1 | 16, 76 | 12 |
| FILTER 2 | FILTER 2 FM AMOUNT | 87 | 16, 77 | 0 |
| FILTER 2 | FILTER 2 DRIVE | 82 | 16, 78 | 0 |
| FILTER 2 | FILTER 2 DRIVE CURVE | -1 | 16, 79 | 13 |
| FILTER 2 | FILTER 2 PAN | 88 | 16, 80 | 0 |
| FILTER 2 | FILTER 2 PAN SOURCE | -1 | 16, 81 | 31 |
| FILTER 2 | FILTER 2 PAN AMOUNT | 89 | 16, 82 | 0 |
| FILTER 2 | FILTER ROUTING | 67 | 16, 83 | 2 |
| FILTER ENV | FILTER ENV ATTACK | 95 | 16, 84 | 0 |
| FILTER ENV | FILTER ENV DECAY | 12 | 16, 85 | 0 |
| FILTER ENV | FILTER ENV SUSTAIN | 9 | 16, 86 | 0 |
| FILTER ENV | FILTER ENV RELEASE | 8 | 16, 87 | 0 |
| FILTER ENV | FILTER ENV MODE | -1 | 16, 88 | 5 |
| FILTER ENV | FILTER ENV ATTACK LEVEL | -1 | 16, 89 | 0 |
| FILTER ENV | FILTER ENV DECAY 2 | -1 | 16, 90 | 0 |
| FILTER ENV | FILTER ENV SUSTAIN 2 | -1 | 16, 91 | 0 |
| AMP ENV | AMP ENV ATTACK | 13 | 16, 92 | 0 |
| AMP ENV | AMP ENV DECAY | 102 | 16, 93 | 0 |
| AMP ENV | AMP ENV SUSTAIN | 103 | 16, 94 | 0 |
| AMP ENV | AMP ENV RELEASE | 14 | 16, 95 | 0 |
| AMP ENV | AMP ENV MODE | -1 | 16, 96 | 5 |
| AMP ENV | AMP ENV ATTACK LEVEL | -1 | 16, 97 | 0 |
| AMP ENV | AMP ENV DECAY 2 | 104 | 16, 98 | 0 |
| AMP ENV | AMP ENV SUSTAIN 2 | -1 | 16, 99 | 0 |
| ENV 3 | ENV 3 ATTACK | -1 | 16, 100 | 0 |
| ENV 3 | ENV 3 DECAY | 108 | 16, 101 | 0 |
| ENV 3 | ENV 3 SUSTAIN | 109 | 16, 102 | 0 |
| ENV 3 | ENV 3 RELEASE | 112 | 16, 103 | 0 |
| ENV 3 | ENV 3 MODE | -1 | 16, 104 | 5 |
| ENV 3 | ENV 3 ATTACK LEVEL | -1 | 16, 105 | 0 |
| ENV 3 | ENV 3 DECAY 2 | 110 | 16, 106 | 0 |
| ENV 3 | ENV 3 SUSTAIN 2 | 111 | 16, 107 | 0 |
| ENV 4 | ENV 4 ATTACK | 113 | 16, 108 | 0 |
| ENV 4 | ENV 4 DECAY | 114 | 16, 109 | 0 |
| ENV 4 | ENV 4 SUSTAIN | 115 | 16, 110 | 0 |
| ENV 4 | ENV 4 RELEASE | 118 | 16, 111 | 0 |
| ENV 4 | ENV 4 MODE | -1 | 16, 112 | 5 |
| ENV 4 | ENV 4 ATTACK LEVEL | -1 | 16, 113 | 0 |
| ENV 4 | ENV 4 DECAY 2 | 116 | 16, 114 | 0 |
| ENV 4 | ENV 4 SUSTAIN 2 | 117 | 16, 115 | 0 |
| LFO 1 | LFO 1 SHAPE | 15 | 16, 116 | 6 |
| LFO 1 | LFO 1 SPEED | 16 | 16, 117 | 0 |
| LFO 1 | LFO 1 SYNC | 17 | 16, 118 | 2 |
| LFO 1 | LFO 1 START PHASE | -1 | 16, 119 | 0 |
| LFO 1 | LFO 1 KEYTRACK | -1 | 16, 120 | 0 |
| LFO 1 | LFO 1 DELAY | 18 | 16, 121 | 0 |
| LFO 1 | LFO 1 FADE | -1 | 16, 122 | 0 |
| LFO 2 | LFO 2 SHAPE | 19 | 16, 123 | 6 |
| LFO 2 | LFO 2 SPEED | 20 | 16, 124 | 0 |
| LFO 2 | LFO 2 SYNC | 21 | 16, 125 | 2 |
| LFO 2 | LFO 2 START PHASE | -1 | 16, 126 | 0 |
| LFO 2 | LFO 2 KEYTRACK | -1 | 16, 127 | 0 |
| LFO 2 | LFO 2 DELAY | 22 | 16, 128 | 0 |
| LFO 2 | LFO 2 FADE | -1 | 16, 129 | 0 |
| LFO 3 | LFO 3 SHAPE | 23 | 16, 130 | 6 |
| LFO 3 | LFO 3 SPEED | 24 | 16, 131 | 0 |
| LFO 3 | LFO 3 SYNC | 25 | 16, 132 | 2 |
| LFO 3 | LFO 3 START PHASE | -1 | 16, 133 | 0 |
| LFO 3 | LFO 3 KEYTRACK | -1 | 16, 134 | 0 |
| LFO 3 | LFO 3 DELAY | 26 | 16, 135 | 0 |
| LFO 3 | LFO 3 FADE | -1 | 16, 136 | 0 |
| MATRIX | MATRIX 1 SOURCE | -1 | 16, 137 | 31 |
| MATRIX | MATRIX 1 AMOUNT | -1 | 16, 138 | 0 |
| MATRIX | MATRIX 1 DESTINATION | -1 | 16, 139 | 54 |
| MATRIX | MATRIX 2 SOURCE | -1 | 16, 140 | 31 |
| MATRIX | MATRIX 2 AMOUNT | -1 | 16, 141 | 0 |
| MATRIX | MATRIX 2 DESTINATION | -1 | 16, 142 | 54 |
| MATRIX | MATRIX 3 SOURCE | -1 | 16, 143 | 31 |
| MATRIX | MATRIX 3 AMOUNT | -1 | 16, 144 | 0 |
| MATRIX | MATRIX 3 DESTINATION | -1 | 16, 145 | 54 |
| MATRIX | MATRIX 4 SOURCE | -1 | 16, 146 | 31 |
| MATRIX | MATRIX 4 AMOUNT | -1 | 16, 147 | 0 |
| MATRIX | MATRIX 4 DESTINATION | -1 | 16, 148 | 54 |
| MATRIX | MATRIX 5 SOURCE | -1 | 16, 149 | 31 |
| MATRIX | MATRIX 5 AMOUNT | -1 | 16, 150 | 0 |
| MATRIX | MATRIX 5 DESTINATION | -1 | 16, 151 | 54 |
| MATRIX | MATRIX 6 SOURCE | -1 | 16, 152 | 31 |
| MATRIX | MATRIX 6 AMOUNT | -1 | 16, 153 | 0 |
| MATRIX | MATRIX 6 DESTINATION | -1 | 16, 154 | 54 |
| MATRIX | MATRIX 7 SOURCE | -1 | 16, 155 | 31 |
| MATRIX | MATRIX 7 AMOUNT | -1 | 16, 156 | 0 |
| MATRIX | MATRIX 7 DESTINATION | -1 | 16, 157 | 54 |
| MATRIX | MATRIX 8 SOURCE | -1 | 16, 158 | 31 |
| MATRIX | MATRIX 8 AMOUNT | -1 | 16, 159 | 0 |
| MATRIX | MATRIX 8 DESTINATION | -1 | 16, 160 | 54 |
| MATRIX | MATRIX 9 SOURCE | -1 | 16, 161 | 31 |
| MATRIX | MATRIX 9 AMOUNT | -1 | 16, 162 | 0 |
| MATRIX | MATRIX 9 DESTINATION | -1 | 16, 163 | 54 |
| MATRIX | MATRIX 10 SOURCE | -1 | 16, 164 | 31 |
| MATRIX | MATRIX 10 AMOUNT | -1 | 16, 165 | 0 |
| MATRIX | MATRIX 10 DESTINATION | -1 | 16, 166 | 54 |
| MATRIX | MATRIX 11 SOURCE | -1 | 16, 167 | 31 |
| MATRIX | MATRIX 11 AMOUNT | -1 | 16, 168 | 0 |
| MATRIX | MATRIX 11 DESTINATION | -1 | 16, 169 | 54 |
| MATRIX | MATRIX 12 SOURCE | -1 | 16, 170 | 31 |
| MATRIX | MATRIX 12 AMOUNT | -1 | 16, 171 | 0 |
| MATRIX | MATRIX 12 DESTINATION | -1 | 16, 172 | 54 |
| MATRIX | MATRIX 13 SOURCE | -1 | 16, 173 | 31 |
| MATRIX | MATRIX 13 AMOUNT | -1 | 16, 174 | 0 |
| MATRIX | MATRIX 13 DESTINATION | -1 | 16, 175 | 54 |
| MATRIX | MATRIX 14 SOURCE | -1 | 16, 176 | 31 |
| MATRIX | MATRIX 14 AMOUNT | -1 | 16, 177 | 0 |
| MATRIX | MATRIX 14 DESTINATION | -1 | 16, 178 | 54 |
| MATRIX | MATRIX 15 SOURCE | -1 | 16, 179 | 31 |
| MATRIX | MATRIX 15 AMOUNT | -1 | 16, 180 | 0 |
| MATRIX | MATRIX 15 DESTINATION | -1 | 16, 181 | 54 |
| MATRIX | MATRIX 16 SOURCE | -1 | 16, 182 | 31 |
| MATRIX | MATRIX 16 AMOUNT | -1 | 16, 183 | 0 |
| MATRIX | MATRIX 16 DESTINATION | -1 | 16, 184 | 54 |
| MODIFIERS | MODIFIER 1 SOURCE A | -1 | 16, 185 | 31 |
| MODIFIERS | MODIFIER 1 SOURCE B | -1 | 16, 186 | 31 |
| MODIFIERS | MODIFIER 1 OPERATION | -1 | 16, 187 | 8 |
| MODIFIERS | MODIFIER 1 CONSTANT | -1 | 16, 188 | 0 |
| MODIFIERS | MODIFIER 2 SOURCE A | -1 | 16, 189 | 31 |
| MODIFIERS | MODIFIER 2 SOURCE B | -1 | 16, 190 | 31 |
| MODIFIERS | MODIFIER 2 OPERATION | -1 | 16, 191 | 8 |
| MODIFIERS | MODIFIER 2 CONSTANT | -1 | 16, 192 | 0 |
| MODIFIERS | MODIFIER 3 SOURCE A | -1 | 16, 193 | 31 |
| MODIFIERS | MODIFIER 3 SOURCE B | -1 | 16, 194 | 31 |
| MODIFIERS | MODIFIER 3 OPERATION | -1 | 16, 195 | 8 |
| MODIFIERS | MODIFIER 3 CONSTANT | -1 | 16, 196 | 0 |
| MODIFIERS | MODIFIER 4 SOURCE A | -1 | 16, 197 | 31 |
| MODIFIERS | MODIFIER 4 SOURCE B | -1 | 16, 198 | 31 |
| MODIFIERS | MODIFIER 4 OPERATION | -1 | 16, 199 | 8 |
| MODIFIERS | MODIFIER 4 CONSTANT | -1 | 16, 200 | 0 |
| AMPLIFIER | AMP VOLUME | 90 | 16, 201 | 0 |
| AMPLIFIER | AMP VELOCITY | 91 | 16, 202 | 0 |
| AMPLIFIER | AMP MOD SOURCE | -1 | 16, 203 | 31 |
| AMPLIFIER | AMP MOD AMOUNT | 92 | 16, 204 | 0 |
| EFFECT 1 | EFFECT 1 TYPE | -1 | 16, 205 | 6 |
| EFFECT 1 | EFFECT 1 MIX | 93 | 16, 206 | 0 |
| EFFECT 1 | EFFECT 1 PARAMETER 1 | -1 | 16, 207 | 0 |
| EFFECT 1 | EFFECT 1 PARAMETER 2 | -1 | 16, 208 | 0 |
| EFFECT 1 | EFFECT 1 PARAMETER 3 | -1 | 16, 209 | 0 |
| EFFECT 1 | EFFECT 1 PARAMETER 4 | -1 | 16, 210 | 0 |
| EFFECT 1 | EFFECT 1 PARAMETER 5 | -1 | 16, 211 | 0 |
| EFFECT 1 | EFFECT 1 PARAMETER 6 | -1 | 16, 212 | 0 |
| EFFECT 2 | EFFECT 2 TYPE | -1 | 16, 213 | 8 |
| EFFECT 2 | EFFECT 2 MIX | 94 | 16, 214 | 0 |
| EFFECT 2 | EFFECT 2 PARAMETER 1 | -1 | 16, 215 | 0 |
| EFFECT 2 | EFFECT 2 PARAMETER 2 | -1 | 16, 216 | 0 |
| EFFECT 2 | EFFECT 2 PARAMETER 3 | -1 | 16, 217 | 0 |
| EFFECT 2 | EFFECT 2 PARAMETER 4 | -1 | 16, 218 | 0 |
| EFFECT 2 | EFFECT 2 PARAMETER 5 | -1 | 16, 219 | 0 |
| EFFECT 2 | EFFECT 2 PARAMETER 6 | -1 | 16, 220 | 0 |
| EFFECT 2 | EFFECT 2 PARAMETER 7 | -1 | 16, 221 | 0 |
| SYSTEM VOLUME | SYSTEM VOLUME | 10 | 16, 222 | 0 |

## SYNCLAVIER

New England Digital's Synclavier, 1980: digital synthesis by partial timbres. Black panel, white lettering, red display. 237 controls, 252
recipes in fourteen families, 32 voices. A recreation, not a copy of one instrument: what follows says what is known, and from where.

### What it is made of

A sound is up to four partial timbres. Each has a carrier, a waveform put together from 24 harmonics, each with its level; one modulator, a sine,
at a ratio to the carrier (FM RATIO, 0 to 31 by thousandths); a volume envelope and a harmonic envelope, which is how deep the modulator goes. Both envelopes
have DELAY, ATTACK, PEAK, INITIAL DECAY, SUSTAIN and FINAL DECAY. No filter. What rings like glass or metal does so by ratios that are not
whole numbers and by harmonic envelopes that fall faster than the volume.

A partial also has tuning, chorus, vibrato (twelve waves), eleven stereo places and movements, DECAY ADJUST (longer toward the bottom), HARMONIC ADJUST
(brighter toward the top), and TIMBRE FRAMES: up to eight waves in turn, each spliced into the next over two voices.

The engine (`src/vault_synclavier_dsp.cpp`) has the instrument's two layers: a voice card, and above it a control program which sets its
registers. A note's pitch goes in 1024 parts of an octave. **The voice card is not the instrument's to the bit.** Its waves of 256 points and 8 bits,
FM by whole points and envelopes of 250 steps were in build 251, as inferred from its registers, and put a hiss 25 to 45 dB under each
tone, which records made with the instrument do not have. Since build 252 waves, FM, envelopes, vibrato and glides have no steps: what is left between the partials of a tone is 80 dB
down and more, in most of its range. It is worked out at two, four or eight times the rate. On the highest notes, FM too deep for that is held back.

### Its panel

Four PARTIAL SELECT buttons, lit where a partial sounds; the display; the wave of the partial at hand; its two envelopes; rows of buttons; its 24
harmonics; what is common to all. LEFT / RIGHT goes through the controls. FUNC + UP / DOWN goes a row up or down. ENTER on a knob goes to the
same control of the next partial; on a switch it steps the switch. Lamps are voices.

### What is documented

- **New England Digital's own source and tables,** published by Synclavier Digital under the MIT licence in 2017 (notice in
  `third_party/synclavier`): how a pitch becomes a rate, its table of ratios and its sine, how a wave is computed and brought up to full
  range, how times become the interpolators' numbers, exponential decays in steps of 10 ms, DECAY ADJUST, HARMONIC ADJUST, vibrato, PORTAMENTO,
  stereo modes, splicing of frames, let go in the middle of a splice, phases that begin at zero, 24 harmonics, 8 to 32 voices.
- **The manuals** of Synclavier II and of today's Synclavier Go: ranges and names of the panel, what each button does.

### What is inferred

From gmcnaught's MiSTer recreation of the hardware (MIT), not from New England Digital: the interpolators' clock of 333 1/3 kHz, the chain of
dividers, meaning of some registers, pan of equal power.

### What is guessed

- The modulator's sine in its ROM: taken as a pure sine.
- How the instrument keeps its own steps from being heard. Here there are none.
- Converters without faults, output filters flat, absolute levels, exact steps of the pan. No schematic of these was at hand.
- **It was never compared with a real Synclavier,** nor with a recording of one known patch. It was compared with a separate model of
  the voice card, register by register: partials within some .1 dB, before its steps were taken out.

### What is ours

- The recipes, all of them. None comes from New England Digital's libraries, or anybody's; those were used only to check levels and times.
- Waves of TIMBRE FRAMES are made by rule from a partial's wave (OPENING, CLIMBING, HOLLOW, GLASS and others). On the instrument each frame is
  typed in, or resynthesised from a recording. One splice time serves all frames of a partial.
- HARMONIC PHASES is a choice of rules for all harmonics; on the instrument each has its phase.
- MIDI, pedals, pressure, what velocity does, and how a voice is taken when 32 are not enough.
- **Left out:** resynthesis, sampling, recorder, ARPEGGIATE and REPEAT (SEQ plays), New England Digital's keyboard scales.

### Its MODULATION

As on Biofield: the first ten TARGETS are chosen among partials that sound; never attacks, delays, levels, ratios or tuning; VARIATION
at 0. By hand, as many as wanted. No recipe has a delay or reverb, and the instrument has none.

### Cost

Eight held notes take at most 0.9% of a Mac core, 0.4% on average. On the Brick it is not measured yet.

### Chart

| Section | Control | CC | NRPN | Places |
| --- | --- | --- | --- | --- |
| PARTIAL 1 VOLUME ENVELOPE | PARTIAL 1 VOLUME DELAY | learn | 16, 0 |  |
| PARTIAL 1 VOLUME ENVELOPE | PARTIAL 1 VOLUME ATTACK | 5 | 16, 1 |  |
| PARTIAL 1 VOLUME ENVELOPE | PARTIAL 1 VOLUME INITIAL DECAY | 8 | 16, 2 |  |
| PARTIAL 1 VOLUME ENVELOPE | PARTIAL 1 VOLUME FINAL DECAY | 9 | 16, 3 |  |
| PARTIAL 1 VOLUME ENVELOPE | PARTIAL 1 VOLUME PEAK | 10 | 16, 4 |  |
| PARTIAL 1 VOLUME ENVELOPE | PARTIAL 1 VOLUME SUSTAIN | 12 | 16, 5 |  |
| PARTIAL 1 HARMONIC ENVELOPE | PARTIAL 1 HARMONIC DELAY | learn | 16, 6 |  |
| PARTIAL 1 HARMONIC ENVELOPE | PARTIAL 1 HARMONIC ATTACK | 13 | 16, 7 |  |
| PARTIAL 1 HARMONIC ENVELOPE | PARTIAL 1 HARMONIC INITIAL DECAY | 14 | 16, 8 |  |
| PARTIAL 1 HARMONIC ENVELOPE | PARTIAL 1 HARMONIC FINAL DECAY | 15 | 16, 9 |  |
| PARTIAL 1 HARMONIC ENVELOPE | PARTIAL 1 HARMONIC PEAK | 16 | 16, 10 |  |
| PARTIAL 1 HARMONIC ENVELOPE | PARTIAL 1 HARMONIC SUSTAIN | 17 | 16, 11 |  |
| PARTIAL 1 TUNING | PARTIAL 1 FM RATIO | 18 | 16, 12 |  |
| PARTIAL 1 TUNING | PARTIAL 1 FM RATIO FINE | 19 | 16, 13 |  |
| PARTIAL 1 TUNING | PARTIAL 1 PITCH | learn | 16, 14 | 4 |
| PARTIAL 1 TUNING | PARTIAL 1 TUNING | 20 | 16, 15 |  |
| PARTIAL 1 TUNING | PARTIAL 1 FINE TUNING | learn | 16, 16 |  |
| PARTIAL 1 TUNING | PARTIAL 1 CHORUS | 21 | 16, 17 |  |
| PARTIAL 1 VOLUME | PARTIAL 1 VOLUME | 22 | 16, 18 |  |
| PARTIAL 1 VOLUME | PARTIAL 1 DECAY ADJUST | learn | 16, 19 |  |
| PARTIAL 1 VOLUME | PARTIAL 1 HARMONIC ADJUST | learn | 16, 20 |  |
| PARTIAL 1 VIBRATO | PARTIAL 1 VIBRATO WAVE | learn | 16, 21 | 12 |
| PARTIAL 1 VIBRATO | PARTIAL 1 VIBRATO RATE | 23 | 16, 22 |  |
| PARTIAL 1 VIBRATO | PARTIAL 1 VIBRATO DEPTH | 24 | 16, 23 |  |
| PARTIAL 1 VIBRATO | PARTIAL 1 VIBRATO ATTACK | learn | 16, 24 |  |
| PARTIAL 1 STEREO | PARTIAL 1 STEREO MODE | learn | 16, 25 | 12 |
| PARTIAL 1 STEREO | PARTIAL 1 PAN | 25 | 16, 26 |  |
| PARTIAL 1 STEREO | PARTIAL 1 STEREO RATE | learn | 16, 27 |  |
| PARTIAL 1 STEREO | PARTIAL 1 STEREO DEPTH | learn | 16, 28 |  |
| PARTIAL 1 TIMBRE FRAMES | PARTIAL 1 FRAMES | learn | 16, 29 | 15 |
| PARTIAL 1 TIMBRE FRAMES | PARTIAL 1 FRAME WAVES | learn | 16, 30 | 18 |
| PARTIAL 1 TIMBRE FRAMES | PARTIAL 1 SPLICE TIME | 26 | 16, 31 |  |
| PARTIAL 1 HARMONICS | PARTIAL 1 HARMONIC 1 | learn | 16, 32 |  |
| PARTIAL 1 HARMONICS | PARTIAL 1 HARMONIC 2 | learn | 16, 33 |  |
| PARTIAL 1 HARMONICS | PARTIAL 1 HARMONIC 3 | learn | 16, 34 |  |
| PARTIAL 1 HARMONICS | PARTIAL 1 HARMONIC 4 | learn | 16, 35 |  |
| PARTIAL 1 HARMONICS | PARTIAL 1 HARMONIC 5 | learn | 16, 36 |  |
| PARTIAL 1 HARMONICS | PARTIAL 1 HARMONIC 6 | learn | 16, 37 |  |
| PARTIAL 1 HARMONICS | PARTIAL 1 HARMONIC 7 | learn | 16, 38 |  |
| PARTIAL 1 HARMONICS | PARTIAL 1 HARMONIC 8 | learn | 16, 39 |  |
| PARTIAL 1 HARMONICS | PARTIAL 1 HARMONIC 9 | learn | 16, 40 |  |
| PARTIAL 1 HARMONICS | PARTIAL 1 HARMONIC 10 | learn | 16, 41 |  |
| PARTIAL 1 HARMONICS | PARTIAL 1 HARMONIC 11 | learn | 16, 42 |  |
| PARTIAL 1 HARMONICS | PARTIAL 1 HARMONIC 12 | learn | 16, 43 |  |
| PARTIAL 1 HARMONICS | PARTIAL 1 HARMONIC 13 | learn | 16, 44 |  |
| PARTIAL 1 HARMONICS | PARTIAL 1 HARMONIC 14 | learn | 16, 45 |  |
| PARTIAL 1 HARMONICS | PARTIAL 1 HARMONIC 15 | learn | 16, 46 |  |
| PARTIAL 1 HARMONICS | PARTIAL 1 HARMONIC 16 | learn | 16, 47 |  |
| PARTIAL 1 HARMONICS | PARTIAL 1 HARMONIC 17 | learn | 16, 48 |  |
| PARTIAL 1 HARMONICS | PARTIAL 1 HARMONIC 18 | learn | 16, 49 |  |
| PARTIAL 1 HARMONICS | PARTIAL 1 HARMONIC 19 | learn | 16, 50 |  |
| PARTIAL 1 HARMONICS | PARTIAL 1 HARMONIC 20 | learn | 16, 51 |  |
| PARTIAL 1 HARMONICS | PARTIAL 1 HARMONIC 21 | learn | 16, 52 |  |
| PARTIAL 1 HARMONICS | PARTIAL 1 HARMONIC 22 | learn | 16, 53 |  |
| PARTIAL 1 HARMONICS | PARTIAL 1 HARMONIC 23 | learn | 16, 54 |  |
| PARTIAL 1 HARMONICS | PARTIAL 1 HARMONIC 24 | learn | 16, 55 |  |
| PARTIAL 2 VOLUME ENVELOPE | PARTIAL 2 VOLUME DELAY | learn | 16, 56 |  |
| PARTIAL 2 VOLUME ENVELOPE | PARTIAL 2 VOLUME ATTACK | 27 | 16, 57 |  |
| PARTIAL 2 VOLUME ENVELOPE | PARTIAL 2 VOLUME INITIAL DECAY | 28 | 16, 58 |  |
| PARTIAL 2 VOLUME ENVELOPE | PARTIAL 2 VOLUME FINAL DECAY | 29 | 16, 59 |  |
| PARTIAL 2 VOLUME ENVELOPE | PARTIAL 2 VOLUME PEAK | 30 | 16, 60 |  |
| PARTIAL 2 VOLUME ENVELOPE | PARTIAL 2 VOLUME SUSTAIN | 31 | 16, 61 |  |
| PARTIAL 2 HARMONIC ENVELOPE | PARTIAL 2 HARMONIC DELAY | learn | 16, 62 |  |
| PARTIAL 2 HARMONIC ENVELOPE | PARTIAL 2 HARMONIC ATTACK | 33 | 16, 63 |  |
| PARTIAL 2 HARMONIC ENVELOPE | PARTIAL 2 HARMONIC INITIAL DECAY | 34 | 16, 64 |  |
| PARTIAL 2 HARMONIC ENVELOPE | PARTIAL 2 HARMONIC FINAL DECAY | 35 | 16, 65 |  |
| PARTIAL 2 HARMONIC ENVELOPE | PARTIAL 2 HARMONIC PEAK | 36 | 16, 66 |  |
| PARTIAL 2 HARMONIC ENVELOPE | PARTIAL 2 HARMONIC SUSTAIN | 37 | 16, 67 |  |
| PARTIAL 2 TUNING | PARTIAL 2 FM RATIO | 39 | 16, 68 |  |
| PARTIAL 2 TUNING | PARTIAL 2 FM RATIO FINE | 40 | 16, 69 |  |
| PARTIAL 2 TUNING | PARTIAL 2 PITCH | learn | 16, 70 | 4 |
| PARTIAL 2 TUNING | PARTIAL 2 TUNING | 41 | 16, 71 |  |
| PARTIAL 2 TUNING | PARTIAL 2 FINE TUNING | learn | 16, 72 |  |
| PARTIAL 2 TUNING | PARTIAL 2 CHORUS | 42 | 16, 73 |  |
| PARTIAL 2 VOLUME | PARTIAL 2 VOLUME | 43 | 16, 74 |  |
| PARTIAL 2 VOLUME | PARTIAL 2 DECAY ADJUST | learn | 16, 75 |  |
| PARTIAL 2 VOLUME | PARTIAL 2 HARMONIC ADJUST | learn | 16, 76 |  |
| PARTIAL 2 VIBRATO | PARTIAL 2 VIBRATO WAVE | learn | 16, 77 | 12 |
| PARTIAL 2 VIBRATO | PARTIAL 2 VIBRATO RATE | 44 | 16, 78 |  |
| PARTIAL 2 VIBRATO | PARTIAL 2 VIBRATO DEPTH | 45 | 16, 79 |  |
| PARTIAL 2 VIBRATO | PARTIAL 2 VIBRATO ATTACK | learn | 16, 80 |  |
| PARTIAL 2 STEREO | PARTIAL 2 STEREO MODE | learn | 16, 81 | 12 |
| PARTIAL 2 STEREO | PARTIAL 2 PAN | 46 | 16, 82 |  |
| PARTIAL 2 STEREO | PARTIAL 2 STEREO RATE | learn | 16, 83 |  |
| PARTIAL 2 STEREO | PARTIAL 2 STEREO DEPTH | learn | 16, 84 |  |
| PARTIAL 2 TIMBRE FRAMES | PARTIAL 2 FRAMES | learn | 16, 85 | 15 |
| PARTIAL 2 TIMBRE FRAMES | PARTIAL 2 FRAME WAVES | learn | 16, 86 | 18 |
| PARTIAL 2 TIMBRE FRAMES | PARTIAL 2 SPLICE TIME | 47 | 16, 87 |  |
| PARTIAL 2 HARMONICS | PARTIAL 2 HARMONIC 1 | learn | 16, 88 |  |
| PARTIAL 2 HARMONICS | PARTIAL 2 HARMONIC 2 | learn | 16, 89 |  |
| PARTIAL 2 HARMONICS | PARTIAL 2 HARMONIC 3 | learn | 16, 90 |  |
| PARTIAL 2 HARMONICS | PARTIAL 2 HARMONIC 4 | learn | 16, 91 |  |
| PARTIAL 2 HARMONICS | PARTIAL 2 HARMONIC 5 | learn | 16, 92 |  |
| PARTIAL 2 HARMONICS | PARTIAL 2 HARMONIC 6 | learn | 16, 93 |  |
| PARTIAL 2 HARMONICS | PARTIAL 2 HARMONIC 7 | learn | 16, 94 |  |
| PARTIAL 2 HARMONICS | PARTIAL 2 HARMONIC 8 | learn | 16, 95 |  |
| PARTIAL 2 HARMONICS | PARTIAL 2 HARMONIC 9 | learn | 16, 96 |  |
| PARTIAL 2 HARMONICS | PARTIAL 2 HARMONIC 10 | learn | 16, 97 |  |
| PARTIAL 2 HARMONICS | PARTIAL 2 HARMONIC 11 | learn | 16, 98 |  |
| PARTIAL 2 HARMONICS | PARTIAL 2 HARMONIC 12 | learn | 16, 99 |  |
| PARTIAL 2 HARMONICS | PARTIAL 2 HARMONIC 13 | learn | 16, 100 |  |
| PARTIAL 2 HARMONICS | PARTIAL 2 HARMONIC 14 | learn | 16, 101 |  |
| PARTIAL 2 HARMONICS | PARTIAL 2 HARMONIC 15 | learn | 16, 102 |  |
| PARTIAL 2 HARMONICS | PARTIAL 2 HARMONIC 16 | learn | 16, 103 |  |
| PARTIAL 2 HARMONICS | PARTIAL 2 HARMONIC 17 | learn | 16, 104 |  |
| PARTIAL 2 HARMONICS | PARTIAL 2 HARMONIC 18 | learn | 16, 105 |  |
| PARTIAL 2 HARMONICS | PARTIAL 2 HARMONIC 19 | learn | 16, 106 |  |
| PARTIAL 2 HARMONICS | PARTIAL 2 HARMONIC 20 | learn | 16, 107 |  |
| PARTIAL 2 HARMONICS | PARTIAL 2 HARMONIC 21 | learn | 16, 108 |  |
| PARTIAL 2 HARMONICS | PARTIAL 2 HARMONIC 22 | learn | 16, 109 |  |
| PARTIAL 2 HARMONICS | PARTIAL 2 HARMONIC 23 | learn | 16, 110 |  |
| PARTIAL 2 HARMONICS | PARTIAL 2 HARMONIC 24 | learn | 16, 111 |  |
| PARTIAL 3 VOLUME ENVELOPE | PARTIAL 3 VOLUME DELAY | learn | 16, 112 |  |
| PARTIAL 3 VOLUME ENVELOPE | PARTIAL 3 VOLUME ATTACK | 48 | 16, 113 |  |
| PARTIAL 3 VOLUME ENVELOPE | PARTIAL 3 VOLUME INITIAL DECAY | 49 | 16, 114 |  |
| PARTIAL 3 VOLUME ENVELOPE | PARTIAL 3 VOLUME FINAL DECAY | 50 | 16, 115 |  |
| PARTIAL 3 VOLUME ENVELOPE | PARTIAL 3 VOLUME PEAK | 51 | 16, 116 |  |
| PARTIAL 3 VOLUME ENVELOPE | PARTIAL 3 VOLUME SUSTAIN | 52 | 16, 117 |  |
| PARTIAL 3 HARMONIC ENVELOPE | PARTIAL 3 HARMONIC DELAY | learn | 16, 118 |  |
| PARTIAL 3 HARMONIC ENVELOPE | PARTIAL 3 HARMONIC ATTACK | 53 | 16, 119 |  |
| PARTIAL 3 HARMONIC ENVELOPE | PARTIAL 3 HARMONIC INITIAL DECAY | 54 | 16, 120 |  |
| PARTIAL 3 HARMONIC ENVELOPE | PARTIAL 3 HARMONIC FINAL DECAY | 55 | 16, 121 |  |
| PARTIAL 3 HARMONIC ENVELOPE | PARTIAL 3 HARMONIC PEAK | 56 | 16, 122 |  |
| PARTIAL 3 HARMONIC ENVELOPE | PARTIAL 3 HARMONIC SUSTAIN | 57 | 16, 123 |  |
| PARTIAL 3 TUNING | PARTIAL 3 FM RATIO | 58 | 16, 124 |  |
| PARTIAL 3 TUNING | PARTIAL 3 FM RATIO FINE | 59 | 16, 125 |  |
| PARTIAL 3 TUNING | PARTIAL 3 PITCH | learn | 16, 126 | 4 |
| PARTIAL 3 TUNING | PARTIAL 3 TUNING | 60 | 16, 127 |  |
| PARTIAL 3 TUNING | PARTIAL 3 FINE TUNING | learn | 16, 128 |  |
| PARTIAL 3 TUNING | PARTIAL 3 CHORUS | 61 | 16, 129 |  |
| PARTIAL 3 VOLUME | PARTIAL 3 VOLUME | 62 | 16, 130 |  |
| PARTIAL 3 VOLUME | PARTIAL 3 DECAY ADJUST | learn | 16, 131 |  |
| PARTIAL 3 VOLUME | PARTIAL 3 HARMONIC ADJUST | learn | 16, 132 |  |
| PARTIAL 3 VIBRATO | PARTIAL 3 VIBRATO WAVE | learn | 16, 133 | 12 |
| PARTIAL 3 VIBRATO | PARTIAL 3 VIBRATO RATE | 63 | 16, 134 |  |
| PARTIAL 3 VIBRATO | PARTIAL 3 VIBRATO DEPTH | 68 | 16, 135 |  |
| PARTIAL 3 VIBRATO | PARTIAL 3 VIBRATO ATTACK | learn | 16, 136 |  |
| PARTIAL 3 STEREO | PARTIAL 3 STEREO MODE | learn | 16, 137 | 12 |
| PARTIAL 3 STEREO | PARTIAL 3 PAN | 69 | 16, 138 |  |
| PARTIAL 3 STEREO | PARTIAL 3 STEREO RATE | learn | 16, 139 |  |
| PARTIAL 3 STEREO | PARTIAL 3 STEREO DEPTH | learn | 16, 140 |  |
| PARTIAL 3 TIMBRE FRAMES | PARTIAL 3 FRAMES | learn | 16, 141 | 15 |
| PARTIAL 3 TIMBRE FRAMES | PARTIAL 3 FRAME WAVES | learn | 16, 142 | 18 |
| PARTIAL 3 TIMBRE FRAMES | PARTIAL 3 SPLICE TIME | 70 | 16, 143 |  |
| PARTIAL 3 HARMONICS | PARTIAL 3 HARMONIC 1 | learn | 16, 144 |  |
| PARTIAL 3 HARMONICS | PARTIAL 3 HARMONIC 2 | learn | 16, 145 |  |
| PARTIAL 3 HARMONICS | PARTIAL 3 HARMONIC 3 | learn | 16, 146 |  |
| PARTIAL 3 HARMONICS | PARTIAL 3 HARMONIC 4 | learn | 16, 147 |  |
| PARTIAL 3 HARMONICS | PARTIAL 3 HARMONIC 5 | learn | 16, 148 |  |
| PARTIAL 3 HARMONICS | PARTIAL 3 HARMONIC 6 | learn | 16, 149 |  |
| PARTIAL 3 HARMONICS | PARTIAL 3 HARMONIC 7 | learn | 16, 150 |  |
| PARTIAL 3 HARMONICS | PARTIAL 3 HARMONIC 8 | learn | 16, 151 |  |
| PARTIAL 3 HARMONICS | PARTIAL 3 HARMONIC 9 | learn | 16, 152 |  |
| PARTIAL 3 HARMONICS | PARTIAL 3 HARMONIC 10 | learn | 16, 153 |  |
| PARTIAL 3 HARMONICS | PARTIAL 3 HARMONIC 11 | learn | 16, 154 |  |
| PARTIAL 3 HARMONICS | PARTIAL 3 HARMONIC 12 | learn | 16, 155 |  |
| PARTIAL 3 HARMONICS | PARTIAL 3 HARMONIC 13 | learn | 16, 156 |  |
| PARTIAL 3 HARMONICS | PARTIAL 3 HARMONIC 14 | learn | 16, 157 |  |
| PARTIAL 3 HARMONICS | PARTIAL 3 HARMONIC 15 | learn | 16, 158 |  |
| PARTIAL 3 HARMONICS | PARTIAL 3 HARMONIC 16 | learn | 16, 159 |  |
| PARTIAL 3 HARMONICS | PARTIAL 3 HARMONIC 17 | learn | 16, 160 |  |
| PARTIAL 3 HARMONICS | PARTIAL 3 HARMONIC 18 | learn | 16, 161 |  |
| PARTIAL 3 HARMONICS | PARTIAL 3 HARMONIC 19 | learn | 16, 162 |  |
| PARTIAL 3 HARMONICS | PARTIAL 3 HARMONIC 20 | learn | 16, 163 |  |
| PARTIAL 3 HARMONICS | PARTIAL 3 HARMONIC 21 | learn | 16, 164 |  |
| PARTIAL 3 HARMONICS | PARTIAL 3 HARMONIC 22 | learn | 16, 165 |  |
| PARTIAL 3 HARMONICS | PARTIAL 3 HARMONIC 23 | learn | 16, 166 |  |
| PARTIAL 3 HARMONICS | PARTIAL 3 HARMONIC 24 | learn | 16, 167 |  |
| PARTIAL 4 VOLUME ENVELOPE | PARTIAL 4 VOLUME DELAY | learn | 16, 168 |  |
| PARTIAL 4 VOLUME ENVELOPE | PARTIAL 4 VOLUME ATTACK | 71 | 16, 169 |  |
| PARTIAL 4 VOLUME ENVELOPE | PARTIAL 4 VOLUME INITIAL DECAY | 72 | 16, 170 |  |
| PARTIAL 4 VOLUME ENVELOPE | PARTIAL 4 VOLUME FINAL DECAY | 73 | 16, 171 |  |
| PARTIAL 4 VOLUME ENVELOPE | PARTIAL 4 VOLUME PEAK | 75 | 16, 172 |  |
| PARTIAL 4 VOLUME ENVELOPE | PARTIAL 4 VOLUME SUSTAIN | 76 | 16, 173 |  |
| PARTIAL 4 HARMONIC ENVELOPE | PARTIAL 4 HARMONIC DELAY | learn | 16, 174 |  |
| PARTIAL 4 HARMONIC ENVELOPE | PARTIAL 4 HARMONIC ATTACK | 77 | 16, 175 |  |
| PARTIAL 4 HARMONIC ENVELOPE | PARTIAL 4 HARMONIC INITIAL DECAY | 78 | 16, 176 |  |
| PARTIAL 4 HARMONIC ENVELOPE | PARTIAL 4 HARMONIC FINAL DECAY | 79 | 16, 177 |  |
| PARTIAL 4 HARMONIC ENVELOPE | PARTIAL 4 HARMONIC PEAK | 80 | 16, 178 |  |
| PARTIAL 4 HARMONIC ENVELOPE | PARTIAL 4 HARMONIC SUSTAIN | 81 | 16, 179 |  |
| PARTIAL 4 TUNING | PARTIAL 4 FM RATIO | 82 | 16, 180 |  |
| PARTIAL 4 TUNING | PARTIAL 4 FM RATIO FINE | 83 | 16, 181 |  |
| PARTIAL 4 TUNING | PARTIAL 4 PITCH | learn | 16, 182 | 4 |
| PARTIAL 4 TUNING | PARTIAL 4 TUNING | 84 | 16, 183 |  |
| PARTIAL 4 TUNING | PARTIAL 4 FINE TUNING | learn | 16, 184 |  |
| PARTIAL 4 TUNING | PARTIAL 4 CHORUS | 85 | 16, 185 |  |
| PARTIAL 4 VOLUME | PARTIAL 4 VOLUME | 86 | 16, 186 |  |
| PARTIAL 4 VOLUME | PARTIAL 4 DECAY ADJUST | learn | 16, 187 |  |
| PARTIAL 4 VOLUME | PARTIAL 4 HARMONIC ADJUST | learn | 16, 188 |  |
| PARTIAL 4 VIBRATO | PARTIAL 4 VIBRATO WAVE | learn | 16, 189 | 12 |
| PARTIAL 4 VIBRATO | PARTIAL 4 VIBRATO RATE | 87 | 16, 190 |  |
| PARTIAL 4 VIBRATO | PARTIAL 4 VIBRATO DEPTH | 88 | 16, 191 |  |
| PARTIAL 4 VIBRATO | PARTIAL 4 VIBRATO ATTACK | learn | 16, 192 |  |
| PARTIAL 4 STEREO | PARTIAL 4 STEREO MODE | learn | 16, 193 | 12 |
| PARTIAL 4 STEREO | PARTIAL 4 PAN | 89 | 16, 194 |  |
| PARTIAL 4 STEREO | PARTIAL 4 STEREO RATE | learn | 16, 195 |  |
| PARTIAL 4 STEREO | PARTIAL 4 STEREO DEPTH | learn | 16, 196 |  |
| PARTIAL 4 TIMBRE FRAMES | PARTIAL 4 FRAMES | learn | 16, 197 | 15 |
| PARTIAL 4 TIMBRE FRAMES | PARTIAL 4 FRAME WAVES | learn | 16, 198 | 18 |
| PARTIAL 4 TIMBRE FRAMES | PARTIAL 4 SPLICE TIME | 90 | 16, 199 |  |
| PARTIAL 4 HARMONICS | PARTIAL 4 HARMONIC 1 | learn | 16, 200 |  |
| PARTIAL 4 HARMONICS | PARTIAL 4 HARMONIC 2 | learn | 16, 201 |  |
| PARTIAL 4 HARMONICS | PARTIAL 4 HARMONIC 3 | learn | 16, 202 |  |
| PARTIAL 4 HARMONICS | PARTIAL 4 HARMONIC 4 | learn | 16, 203 |  |
| PARTIAL 4 HARMONICS | PARTIAL 4 HARMONIC 5 | learn | 16, 204 |  |
| PARTIAL 4 HARMONICS | PARTIAL 4 HARMONIC 6 | learn | 16, 205 |  |
| PARTIAL 4 HARMONICS | PARTIAL 4 HARMONIC 7 | learn | 16, 206 |  |
| PARTIAL 4 HARMONICS | PARTIAL 4 HARMONIC 8 | learn | 16, 207 |  |
| PARTIAL 4 HARMONICS | PARTIAL 4 HARMONIC 9 | learn | 16, 208 |  |
| PARTIAL 4 HARMONICS | PARTIAL 4 HARMONIC 10 | learn | 16, 209 |  |
| PARTIAL 4 HARMONICS | PARTIAL 4 HARMONIC 11 | learn | 16, 210 |  |
| PARTIAL 4 HARMONICS | PARTIAL 4 HARMONIC 12 | learn | 16, 211 |  |
| PARTIAL 4 HARMONICS | PARTIAL 4 HARMONIC 13 | learn | 16, 212 |  |
| PARTIAL 4 HARMONICS | PARTIAL 4 HARMONIC 14 | learn | 16, 213 |  |
| PARTIAL 4 HARMONICS | PARTIAL 4 HARMONIC 15 | learn | 16, 214 |  |
| PARTIAL 4 HARMONICS | PARTIAL 4 HARMONIC 16 | learn | 16, 215 |  |
| PARTIAL 4 HARMONICS | PARTIAL 4 HARMONIC 17 | learn | 16, 216 |  |
| PARTIAL 4 HARMONICS | PARTIAL 4 HARMONIC 18 | learn | 16, 217 |  |
| PARTIAL 4 HARMONICS | PARTIAL 4 HARMONIC 19 | learn | 16, 218 |  |
| PARTIAL 4 HARMONICS | PARTIAL 4 HARMONIC 20 | learn | 16, 219 |  |
| PARTIAL 4 HARMONICS | PARTIAL 4 HARMONIC 21 | learn | 16, 220 |  |
| PARTIAL 4 HARMONICS | PARTIAL 4 HARMONIC 22 | learn | 16, 221 |  |
| PARTIAL 4 HARMONICS | PARTIAL 4 HARMONIC 23 | learn | 16, 222 |  |
| PARTIAL 4 HARMONICS | PARTIAL 4 HARMONIC 24 | learn | 16, 223 |  |
| REAL TIME EFFECTS | VELOCITY TO VOLUME | 91 | 16, 224 |  |
| REAL TIME EFFECTS | VELOCITY TO HARMONICS | 92 | 16, 225 |  |
| REAL TIME EFFECTS | PRESSURE TO VOLUME | 93 | 16, 226 |  |
| REAL TIME EFFECTS | PRESSURE TO HARMONICS | 94 | 16, 227 |  |
| REAL TIME EFFECTS | PRESSURE TO VIBRATO | 95 | 16, 228 |  |
| TIMBRE | DECAYS | learn | 16, 229 | 2 |
| TIMBRE | HARMONIC PHASES | learn | 16, 230 | 5 |
| TIMBRE | POLYPHONY | learn | 16, 231 | 2 |
| TIMBRE | PORTAMENTO | learn | 16, 232 | 3 |
| TIMBRE | PORTAMENTO RATE | 102 | 16, 233 |  |
| TIMBRE | TIMBRE CHORUS | 103 | 16, 234 |  |
| CONTROL | OVERALL TUNING | learn | 16, 235 |  |
| CONTROL | VOLUME | 104 | 16, 236 |  |

## VCS3

The ninth machine, with its own page: docs/VCS3.md. `more5` before any of `vault_render`'s commands means it, `vcs3` for `tools/vault_loudness.py`.

A pin matrix is a section of `VcPin` controls: switches whose places are pins. `across` and `row` say where the hand goes. A draw of the section takes another recipe's
matrix as long as this patch's knobs make a sound of it. `fine` refuses what a machine will not have drawn: here, a slow slope on a pitch.

## PLIANT

The tenth machine, with its own page: docs/PLIANT.md. `more6` before any of `vault_render`'s commands means it, `pliant` for `tools/vault_loudness.py`.

Its matrix has 1792 controls: seven for each hole. A machine like that tells the shelf which of them a session may leave out (`spare`), which stand in the CC list (`listed`), how the matrix and
one pin are drawn (`redraw`, `redrawPin`), what the stick may take (`stick`), where SHIFT + LEFT / RIGHT and BACK go (`skip`, `back`). An engine that keeps time is told where the music is by `beat`.

## FIZMO

The eleventh machine, with its own page: docs/FIZMO.md. It needs two files on the card. `more7` before any of `vault_render`'s commands means it. An engine that has to wait before a sound is
all there (its effects load for a third of a second) says how with `settle`, which is called where nothing is heard: in offline renderings and in GRANOLA's lines.

## JD-990

The twelfth machine, with its own page: docs/JD-990.md. It needs four files on the card. `more8` before any of `vault_render`'s commands means it. LEVEL for each recipe is written by the
kit it was made with, not by `tools/vault_loudness.py`, as for Fizmo.

## ACXEL

The thirteenth machine, with its own page: docs/ACXEL.md. It needs no file on the card. `more9` before any of `vault_render`'s commands means it. A machine whose controls can take a sample of the
player's says which with `takes`; ENTER there lists the card's samples, `src/vault_takes.cpp` takes the chosen one apart on its own thread, and the patch keeps what it found (`VaultPatch::sound`).

## GENDYN

The fourteenth machine, with its own page: docs/GENDYN.md. It needs no file on the card. `more10` before any of `vault_render`'s commands means it. Its waves as they sound are in
`VaultState::View::wave`, point by point, for the page.

## LUNA

The fifteenth machine. It needs no file on the card. `more11` before any of `vault_render`'s commands means it. Its sockets take cables as the ARP 2600's do. Its lamps, and
where its two sequences stand, are in `VaultState::View::form`.

## STEAMPIPE

The sixteenth machine. It needs no file on the card. `more12` before any of `vault_render`'s commands means it. A draw can put its pipe out of tune, so it says with `tuned` what is set
again after one. What is in the pipe is in `VaultState::View::form`.

## MASK1

The seventeenth machine. It needs no file on the card. `more13` before any of `vault_render`'s commands means it. `src/mask1_core.*` is its sound by itself, held against
the instrument's own code by `tools/mask1_check.cpp`; the newest note's masks, LFOs and envelopes are in `VaultState::View::voice`, from the ninth on.

## For the next machine

A machine is a table of controls, its recipes, a panel and an engine (`VaultMachine` in `src/vault.hpp`, `VaultEngine` in
`src/vault_dsp.hpp`). Draws, MIDI, LEARN, key filter, snapshots, sessions, undo and PARLIAMENT's seats come with the shelf. Sessions
name controls by their ids: ids never change, recipes are only ever added.

`vault_render` (Mac) measures every recipe (`check`), renders one (`wav`), plays a sound by its levers (`patch`), draws the pages
(`screens`). `arp2600`, `biofield` or `synclavier` before any of these means that one; `biofield tables` surveys its waves, `biofield faults` and
`synclavier faults` their recipes' spelling.
`pitch` says which note each recipe gives. `check` and `loud` take a first recipe and a step, so parts run at once. After a change of sound or
recipes, run `tools/vault_loudness.py` with its path, and `arp2600`, `biofield` or `synclavier` for that one.

GRANOLA takes a new machine from the same table: its families give the kind of line, its phrases the register, `rise` how long notes are
held. An engine whose cost goes by its voices should answer `voices()`. `granola_vault_tests` tests whatever is on the shelf.
