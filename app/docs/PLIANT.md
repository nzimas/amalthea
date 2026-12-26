## PLIANT

VCS3's chassis with another engine: modules, pin matrix and joystick stay, oscillators are gone. Sound comes from a body of 128 masses on springs, read at the pitch of the key.
Four voices play on one body. 214 recipes in seventeen families. Black panel, white lettering. It needs no file on the SD card.

Our own design and code. It is not modelled after an instrument.

### How it sounds

- **Body:** a ring of masses joined by springs. A key strikes it; it swings slowly, a few times a second, and settles. TENSION, STIFFNESS and FRICTION say how it moves, HARDENING makes far swings
  stiffer, WEB ties masses that are not neighbours, WEAVE says which: PLAIN, COIL, MIRROR, TANGLE.
- **Readers:** three of them go round the body once for each cycle of the note. What they pass is the waveform, so timbre is the shape the body has at that moment, and pitch is exact however it moves.
  ROUTE is the order they take the masses in: ROUND, TWICE, THRICE, FIVE, BACK, LEAP, ARC, KNOT. BEND leans on one half of the way round. SLOPE is how steep the body is under the reader.
- All voices share the body. A new key strikes what the last one left moving.
- **The matrix** can push the body with anything, sound included, at two places (PUSH A, PUSH B). BODY A and BODY B bring back how it stands there.

This is scanned synthesis, which Bill Verplank, Max Mathews and Rob Shaw described in 2000, with more than one reader and with sound fed back into the body.

### Its three pages

- **First:** readers, body as it moves, strike, noise, TIDE (slow oscillator), INPUT, ring modulator.
- **Second:** matrix, pin under the hand, stick.
- **Third:** envelope, drive, fold, filter, SHIVER, SMEAR, outputs, keyboard.

The page follows the hand.

### Matrix

Sixteen rows go into sixteen columns. White column names take sound, amber ones move a control.

| | |
| --- | --- |
| ENTER on an empty hole | a wire goes in |
| ENTER on a pin | its settings; BACK returns to the hole |
| SHIFT + LEFT / RIGHT | pin before, pin after |
| X | another pin there; on a setting, that setting |
| X held | another matrix |

A pin has six settings.

| Setting | |
| --- | --- |
| MADE OF | WIRE passes everything. DIODE passes the upper half. FOLD bends loud parts back. DELAY holds it for 0.02 to 90 ms, different left and right. TIMES multiplies it by another row. NONE takes the pin out |
| A, B | depth, -100 to +100, on each of two matrices |
| TIME | of a DELAY; for others a lag of up to half a second |
| BY | a row that opens and closes the pin; for TIMES, the other factor |
| RHYTHM | sixteen sixteenths, fifteen patterns; the pin is there on the lit ones |

- **Stick across** goes from matrix A to B: every pin moves from one depth to the other at once. **Stick up and down** is a row.
- On the panel a pin's size is its depth, its colour what it is made of, and a hollow one turns the signal over. One with a rhythm dims when it is off.
- Loops are allowed anywhere. Each is held by a soft limit inside.

### What else is inside

- INPUT takes VELOCITY, TOUCH, WHEEL, HEIGHT of the note, INTERVAL from the last one, CHANCE (a new value for each note), time SINCE the last one, or loudness of the OUTPUT.
- Filter: LOW, BAND, HIGH, TWIN, 20 Hz to 20 kHz.
- **SHIVER** is a short modulated delay with feedback of either sign, 0.4 to 40 ms: chorus, comb, tube. **SMEAR** is a diffuse tail of 0.15 to 12 s, with FREEZE. Both are rows and columns of the matrix, so
  they can push the body or be pushed by it: that is why they are inside. Delay and reverb after the instrument are the appliance's own.
- Rhythms follow the tempo in VAULT, PARLIAMENT and GRANOLA.

### Draws

- Draws leave output levels and VOLUME alone. A new tone or matrix is played before it is kept, and refused when nearly silent.
- **No glides:** a slow row on a reader's place would bend its pitch, so recipes and draws where it bends by more than 60 cents are refused.
- MODULATION moves only what the patch uses. The right stick on the Brick Pro may also take the depth of pins.
- A session stores only the pins that are there.

### Recipes

BASS, SUB BASS, LEAD, PLUCK, BELLS, METAL, KEYS, PAD, BOWED PAD, VOICES, DRONE, FEEDBACK DRONE, SEQUENCES, ARPEGGIOS, RHYTHM SEQUENCE, PERCUSSION, TEXTURE.

### Proof

- `vault_pliant_tests`: pitch, what each kind of pin does to a signal, A to B, BY, rhythms, loops at full depth, high notes, one voice and four, sessions, every recipe heard, whole and silent in the end.
- Of 1600 draws with fixed seeds none is nearly silent.
- Eight keys held on four voices take at most 2.8% of one core of the Mac, of the recipes tried. **Not measured on either Brick.**
- Recipes were made by measuring renders. **Nobody has listened to them yet.**

