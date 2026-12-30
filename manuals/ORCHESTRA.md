# ORCHESTRA

ORCHESTRA is a loop player for live performance. Its seats hold loops recorded from the other appliances, and they play
from the SD card. [PARLIAMENT](parliament.html) runs an engine in each seat, so every seat costs processor time. Here an appliance costs
nothing once its loop is recorded, so seats can pile up, to 64.

It needs an SD card for sessions. Without one, loops stay in memory until a card appears.

<img src="assets/screens/orchestra-hall.png" width="1024" height="768" alt="HALL: eight seats, each loop a ring with its own shape, number of bars in the middle" loading="lazy">

## First loops

1. Open ORCHESTRA, on the home screen's third page. HALL shows four empty seats.
2. Press **Enter** on a seat. Choose an appliance and press **Enter** again: it opens over the seat, with its own pages.
3. Find a sound. **FUNC + Play** raises LOOP RECORDER.
4. Choose how many bars (their steps are the sequence's own), then press **Play**. Recording starts on the next bar and ends by itself.
5. Press **Back**. The loop is in its seat and plays on.
6. Do the same in the next seat. **+**, above the first row, adds seats.

Root and scale are free until the first loop is recorded. After that they stay locked for as long as any seat holds a loop, because loops keep
the key they were recorded in. Tempo stays free, except while a take is recorded: loops go on at the tempo they were recorded in, and a seat shows
its own where it isn't the session's. [FIT](#how-a-loop-is-played) makes a loop follow.

## HALL

A loop is drawn as a ring with the shape of its own sound. The number is its bars, and the hand is where it plays. A blinking ring
waits for its bar.

| To | Do this |
| --- | --- |
| Choose a seat | Cross, or F1 / F2 |
| Take away last seat, or add one | Up from first row, then Enter on − or + |
| Open an appliance over the seat | Enter, then Enter on the appliance |
| Start or stop the seat's loop, on the bar | Play |
| Start or stop all of them | SHIFT + Play |
| Clear the seat (asks first): its loop goes, and undo brings it back | SHIFT + B |
| Draw how the loop is played | Hold X |
| Seat's settings | B |
| LIFEBLOOD over the seats | Y |
| MIXER | FUNC + Bank |
| SNAPSHOTS, SESSIONS | Bank, SHIFT + Bank |
| Undo, redo | FUNC + F1, FUNC + F2 |

<img src="assets/screens/orchestra-choose.png" width="1024" height="768" alt="Appliances to choose from, TRACKER, DRUMATIC and GRANOLA among them" loading="lazy">

Loops come from TRACKER, DRUMATIC, GRANOLA, ARSONIST, ATTIC, PLEXUS, UNIVERSE, VAULT, FIREFLIES and [SEANCE](seance.html).

## Recording a loop

An open appliance keeps its pages and gestures, at ORCHESTRA's tempo and key. **Play** alone plays it without recording.

- **FUNC + Play** raises LOOP RECORDER. Left / right halve or double the bars, up / down take one away or add one. A loop can be 120 seconds
  long.
- **Bars have as many steps as the sequence.** With a sequence of 14 steps, LOOP RECORDER shows 14 STEPS and counts bars of 14, so the loop closes
  where the sequence does. ARSONIST in 7/8 gets bars of 7/8. A sequence of several bars is offered whole. ATTIC, PLEXUS, UNIVERSE and GRANOLA's
  clouds have no single sequence, so their bars have 16. FIREFLIES offers one breath, or one round.
  SEANCE offers as many bars as its section lasts.
- **Play** starts the sequence on the next bar and records it. A small ring in the corner counts bars, and you can go on playing the
  appliance meanwhile.
- Recording ends with the last bar. The appliance stops, its seat plays the loop without a gap, and the small ring turns from red
  to green.
- **Back** returns to HALL. **FUNC + Play** records another take in its place, and undo brings the earlier one back.
- **Play** during a take drops it. **Back** during a take leaves it running.

<img src="assets/screens/orchestra-recording.png" width="1024" height="768" alt="CS-80's panel in a seat with LOOP RECORDER's red ring in the corner, bar 3" loading="lazy">

<img src="assets/screens/orchestra-steps.png" width="1024" height="768" alt="LOOP RECORDER raised over CS-80: 8 bars of 14 steps" loading="lazy">

A loop of 14-step bars goes round at its own length against loops of 16, and drifts against them as the sequence itself would. Started again, it starts on the bar. Its ring says how
many bars and how many steps, as in 3 x 14.

**Tails.** There is no overdub. No note begins after the last bar, and only the release of notes already played is kept, up to 20
seconds. It is laid over the start of the loop, so it is heard from the second pass on. A sound that never dies away crosses into the
start instead.

**Delay and reverb.** Loops are recorded without master DELAY and REVERB. The seat takes over the appliance's sends, so you can still
change them afterwards. An appliance's own effects are part of the loop.

**SEANCE over a seat.** Choose a section, then **FUNC + Play** and **Play**. The take starts on the next bar, from that section. SEANCE is LIVE here, in
ORCHESTRA's key, and goes round after its last section. Its ROOM becomes the seat's REVERB send, so the loop is dry of it.

## How a loop is played

A new session plays every loop as it was recorded. B on a seat opens five tabs that change it. SHIFT + F1 / F2 choose the tab, F1 / F2 the seat, up /
down the setting, left / right its value. Hold X to draw the tab shown. In HALL, hold X draws one or two ideas from all of
them.

Every playhead is drawn on the ring, where it reads. All of it stays on the grid: switch it off and the loop is where it would have been.

**MIX** has LEVEL, PAN, DELAY, REVERB and OUT.

**PLAY**

| Setting | What it is |
| --- | --- |
| DIRECTION | FORWARD, BACKWARD, PING-PONG, RANDOM (beats out of order) or DRUNK (never more than two beats from its place) |
| SPEED | 1/8 to X4 of the loop's tempo |
| FIT | ON plays the loop at the session's tempo and on its beat, whatever tempo it was recorded in. Pitch is kept, or follows with STRETCH off |
| STRETCH | ON keeps the pitch at any SPEED. OFF lets pitch follow, as on tape |
| FADE IN, FADE OUT | Up to 60 seconds. Play raises the loop, stop lowers it |

STRETCH uses SELEBI, a method published in 2026 that treats hits apart from everything else. It takes time to work out, so a simple
stretch plays within moments while REFINING counts up under the ring, and the better one takes over in the same place. The result is
kept on the card, so it is made once.

<img src="assets/screens/orchestra-play.png" width="1024" height="768" alt="PLAY tab: DIRECTION FORWARD, SPEED 2/3, STRETCH ON, FADE IN 2 seconds" loading="lazy">

**WANDER** takes the playhead off its path:

- **BELLS** cuts the loop in slices, and neighbours change places each round, as bell ringers do, until all are home again.
- **CRAWL** repeats one slice a few times, then goes to the next.
- **WINDOW** repeats a fragment, from a bar to 1/32. JUMP moves it.

**COPIES** adds playheads:

- **OUTBURST:** the playhead multiplies at the end of a bar, up to eight, and the downbeat finds one again.
- **SLIP:** a second playhead falls a step further away every so many bars, until both are together again.
- **RELAY:** for a moment the seat plays another seat's loop, from where that one is.
- **HOCKET:** two to four playheads in different places, one heard at a time, passed from left to right.

<img src="assets/screens/orchestra-copies.png" width="1024" height="768" alt="COPIES tab: OUTBURST with four heads, all of them on the ring" loading="lazy">

**GLITCH** has INTENSITY, how much of a bar is disturbed, and COMPLEXITY, how varied that is. It starts from even repeats and goes on to
turns, jumps, gaps and crowds. The downbeat stays clean until INTENSITY passes 90%.

## Mixer and CLARITY

FUNC + Bank opens MIXER, with eight seats a page.

CLARITY, in SESSION SETTINGS (Enter on SESSIONS), keeps many loops from turning to mud. It knows what each loop holds and acts only while
several play:

- Low end belongs to the loop with most of it, and the others step back.
- All but the fullest loop give up a little around 300 Hz, more as more of them play.
- DELAY and REVERB get no low end.

It starts at 60. At 0 it is off.

<img src="assets/screens/orchestra-mixer.png" width="1024" height="768" alt="MIXER: eight faders in each loop's colour, small rings above them" loading="lazy">

## Compressor

SESSION SETTINGS has a COMP tab, for the whole mix before DELAY and REVERB return. It is OFF in every new session, and loops are recorded without it.

| Setting | What it is |
| --- | --- |
| COMPRESSOR | ON or OFF |
| PROFILE | Sets the five knobs below. Turn one by hand and it reads CUSTOM |
| THRESHOLD, RATIO | Level it starts from, -34 to -0.4 dB, and how far it holds back, 1:1 to 20:1 |
| ATTACK, RELEASE | 0.1 to 100 ms, and 10 ms to 2 s |
| MAKEUP | 0 to 18 dB after it |

Six profiles are in every appliance: GLUE, CLEAN, PUNCH, TIGHT, LEVEL and LOUD. Six are ORCHESTRA's own: CHAMBER, HALL, FILM, TAPE LOOP, MINIMAL and TUTTI.
Sessions and snapshots keep them. A session saved before this setting existed opens with its compressor ON, at the values it had.

## LIFEBLOOD

**Y** opens [LIFEBLOOD](lifeblood.html) over the seats and switches it on. Its networks can cut and distort, so if loops sound rougher
than you recorded them, look there first. Play on its pages is BYPASS. Seats keep their OUTs with it on, and an effect plays on the OUT of a seat that
feeds it.

## Snapshots and sessions

There are 64 **snapshots** and 64 **sessions**: hold Bank stores, tap recalls. A snapshot is the whole machine: seats, loops, how each is played, what is playing,
mix, effects and LIFEBLOOD. It changes on the bar, and loops present in both play on undisturbed.

Sessions are on the SD card, beside their loops, so a card carries both to another Brick. **Loops that no saved session uses are
deleted from the card the next time you open ORCHESTRA.** So save the session if you want to keep them.

Loops are WAV files of 44.1 kHz, 16-bit, in `AMALTHEA/ORCHESTRA/LOOPS`, and loop without a seam in any sampler. A minute takes about 21 MB.

Undo and redo go twenty steps back. Playing and stopping is not a step.

## Limits

We tested 64 loops at once on a computer. How many the Brick and your card can play together depends on the card and we haven't
measured it. When a stretched loop doesn't fit in memory, the seat says TOO LONG and plays at its own speed.
