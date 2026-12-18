# PLEXUS

PLEXUS is a performance looper, recreated from the manual of the Glou-Glou Loupe. It records all the time into one long
memory, and a loop is a list of pieces of that memory. A function therefore never overwrites what was there, and UNDO
always has something to go back to. The longest loop is 300 seconds.

It has no sound of its own. It loops what is played into it: an instrument on the USB-C port or, inside
[PARLIAMENT](parliament.html), the other seats. You work the pedal yourself, or AUTO works it while you play.

<img src="assets/screens/plexus-panel.png" width="1024" height="768" alt="PLEXUS's panel: the display, the knobs, the loop as a waveform and the footswitches, AUTO switched on" loading="lazy">

## What goes in

- **On its own**, PLEXUS takes the sound of what is plugged into the USB-C port: an FM-1 (the stereo mix, or the tracks where
  its firmware sends them), the 12-STEP, DUELER on the SMC-Mixer, or another Brick running Amalthea. [USB AUDIO IN](manual.html#usb-audio-in) has to be
  ON, and it is off to begin with. The OUTBOX 8 isn't offered, because it would need the same port.
- **In PARLIAMENT** it takes the seats chosen on its INPUT page. A new PLEXUS seat hears every other seat and never itself.

**Enter** on AUDIO IN opens INPUT: which tracks or seats are heard, GAIN and MONO. While there is no loop yet, the
connected machine's clock gives the functions that start on the bar their bar. In PARLIAMENT it is PARLIAMENT's bar.

<img src="assets/screens/plexus-input.png" width="1024" height="768" alt="The INPUT page: eight tracks of a connected instrument, GAIN and MONO" loading="lazy">

## The first loop

1. Connect the instrument, open PLEXUS and press **A** to record.
2. Press **A** again where the loop should close. It plays at once.
3. Press **B** to overdub, and B again to stop overdubbing.
4. Tap **X** to undo. Hold FUNC and tap X for RESET, which clears the loop.

A still records from the moment it was pressed, although holding it does something else (AUTO): the last 1.5 seconds
played in are kept for that.

## The panel

| To | Do this |
| --- | --- |
| Move over the controls | Cross |
| Press a switch, for as long as Enter is held | Enter on it |
| Take hold of a knob: left / right turn it finely, up / down coarsely | Enter on it; Enter lets go |
| RECORD, OVERDUB, MULTIPLY | A, B, Y |
| REPLACE, INSERT, MUTRIG | FUNC + A, B, Y |
| READ FX | SHIFT + Y |
| UNDO the last layer | Tap X |
| RESET: clear the loop | FUNC + tap X |
| AUTO on or off | Hold A, or its switch |
| Start from the trig point, and stop | Play |
| Turn the knob under the cursor | F1 / F2 |
| SNAPSHOTS, SESSIONS, SETTINGS | Bank, SHIFT + Bank, FUNC + Bank |

The switches do what the Game says (see [Games](#games)), so after loading another Game a button can do something else;
its function is then printed under its name. With no loop the panel shows PLEXUS in large letters. With one, it shows the
loop's waveform: the playing head in red, the effect's head in blue, the trig point in orange and a line at each bar.

**DRY / LOOP** balances what you play against the loop. **DECAY** at its end keeps the loop for ever; turned down, every
pass is a little quieter than the one before.

## SCROLL

SCROLL goes back through the loop's earlier takes, each as it was a pass ago. Take hold of it with Enter, then
left / right go back and forward. The red figure beside it counts the takes back (0 is now), and the display shows how many
there are.

- **Enter** keeps the take you hear. What came after it is cleared, and so is UNDO.
- **L2** or **R2** goes back to now.
- A loop recorded once has nothing earlier. Only writing to the loop (OVERDUB, REPLACE, or DECAY below its end) makes takes.

<img src="assets/screens/plexus-scroll.png" width="1024" height="768" alt="SCROLL taken hold of: Scroll 2 / 5 on the display, a line showing where in the takes it is" loading="lazy">

## AUTO

AUTO is a second player at the pedal. It listens to what you play and works the pedal in time with the loop: it records,
overdubs, multiplies, inserts, plays backwards, overwrites, scrolls through the takes, undoes, bends the effects and changes
the Game. Part of it is judgement (what it hears, how full the loop is, what it did last) and part is chance.

- With no loop, it waits for a note and records from it.
- It records only when there is a signal. Steady faint hum isn't one, and neither is a single knock. The display says NO
  SIGNAL while it waits, and it goes on working with the loop it has.
- It loads the numbered Games, your own included, and draws new ones.
- Switched off, it leaves the loop and everything else as they are.

**Your own hands come first.** While AUTO is on the buttons do what the panel prints, whatever Game it has loaded. B goes in
and out of overdub at once, for example. AUTO can't end what you began or undo what you added. The display says YOU meanwhile.

**Hold X** when AUTO is doing something you don't like: it drops it at once and does something else.

**AUTO PACE**, in SETTINGS, sets how often it acts. At 0 % it does about two things a minute; at 50 % about fourteen; at 100 %
more than one a second.

## PAN

PAN is where the next layer goes in the stereo image. A layer is recorded in its place and stays there, so turning PAN later
moves only what comes after. The whole image moves: a stereo sound stays stereo, only narrower the further it goes.

While SCROLL stands in the past the knob reads TAKE, and sets the place of the take heard. AUTO gives each layer, and most of
the takes it scrolls to, a place of its own.

## RESAMPLE

RESAMPLE feeds the loop its own layers. While something records, one to three earlier overdubs, picked at random, are recorded
along with what you play. Each is taken by itself and not from the mix. It starts at a moment of its own on the grid, and now and then
it plays an octave up, an octave down or backwards.

Under the switch are two figures: the layers playing, and the layers there are. Snapshots and sessions keep the loop
but not its separate layers, so a loop recalled counts as one layer.

<img src="assets/screens/plexus-resample.png" width="1024" height="768" alt="RESAMPLE and AUTO on: two of five layers feeding the loop" loading="lazy">

## Games

A Game is what the nine switches do, with their effects, and the settings around them. Games 1 to 50 come with PLEXUS and
51 to 99 are yours. The pedal's manual doesn't print every value of its Games, so these are equivalents and not the pedal's own data.

**GAME EDIT** has two tabs. SWCH gives each switch its function, when it begins (at once, on the bar, on the quant clock or
rounded to a multiple of the loop) and whether it is pressed or held. PARAM has the rest: mix, feedback, filters, tempo, the expression pedal and so on.
Leaving it after a change asks which number to keep the Game as.

<img src="assets/screens/plexus-game.png" width="1024" height="768" alt="GAME EDIT, SWCH tab: nine switches, each with its function, its timing and how it is pressed" loading="lazy">

The functions are RECORD, OVERDUB, HALFDUB, REPLACE, SUBSTITUTE, INSERT, INSTUT, REVINS, MULTIPLY, STACK, MUTE, PAUSE,
MUTRIG, UNDO, TRIG, START, RESET and READ FX.

### Drawing Games

- **Hold X** draws what the cursor is on: a switch, a Game, an effect or a knob. (With AUTO on, it makes AUTO do something else.)
- **SHIFT + hold X** draws a whole new Game from one of thirty recipes.
- **FUNC + hold X** varies the Game there is.

No draw touches the loop. A drawn Game has no number until you save it, so the figure beside GAME shows --.

## READ FX

A second head reads the same memory beside the first, and the effects are what that head does: PITCH, GLIDE, REVERSE, STUTTER,
DRIFT, jumps back into the memory (HABIT, RABIT), REDUX, and an LFO of a hundred shapes on its position. One READ FX can use
all of them at once. **FX EDIT** opens them, and SHIFT + Enter there plays the effect while you edit it.

<img src="assets/screens/plexus-fx.png" width="1024" height="768" alt="FX EDIT: fifteen values of a READ FX, PITCH at +12" loading="lazy">

## Settings, snapshots and sessions

**SETTINGS** has three tabs. SETUP has LEVEL, PAN, AUTO PACE, and LOOP OUT and DRY OUT, the channels the loop and the dry sound
play on. INPUT is the page AUDIO IN opens. SPKR is the [SPEAKERS](manual.html#speakers) tab.

There are 64 **snapshots** and 64 **sessions**: hold Bank stores, tap recalls. Both hold the whole machine with its loop. The
snapshots of a session share 160 MB of loops, and each loop counts once; when there is no room left PLEXUS says MEMORY FULL.

[Undo and redo](manual.html#undo-and-redo) cover the Games, the knobs and the settings. The loop has the pedal's own UNDO, on X.

## PLEXUS in PARLIAMENT

PARLIAMENT seats two. A seat's loop is PLEXUS's own, and its bar is PARLIAMENT's. Two things differ: Y alone is LIFEBLOOD, so
MULTIPLY is worked on the panel, and F1 / F2 change seat.

## On the Brick Pro

The right stick is a pedal. Pushed up it is the expression pedal (EXP, which a Game sets to FEEDBACK, SWELL or TAILS), and left or right
is a step of SCROLL. Its click keeps the take heard. The left stick is the [DJ filter](manual.html#the-dj-filter).
