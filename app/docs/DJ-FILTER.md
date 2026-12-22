# The DJ filter (Brick Pro)

(The right stick works in ATTIC: docs/ATTIC.md, "The right stick".)

The Brick Pro's left stick, turned in a circle like a knob, is a filter on the sound. The Brick has no sticks and does
not have it.

## Using it

- Push the stick to its rim and turn it. Counter-clockwise is the low pass, clockwise the band pass and then the high
  pass. Neutral is in the middle of the travel, with a dead zone of about 30 degrees.
- A turn and a half goes from neutral to either end. The stick's position near the centre means nothing: let it go and
  the filter stays where it was left.
- Click the left stick to lock the filter to the part chosen on screen. Click again to unlock.

| Appliance | Locks to |
| --- | --- |
| TRACKER | the track chosen |
| GRANOLA | the track chosen |
| ARSONIST | the member chosen |
| ATTIC | the module chosen (a source: only the sound it adds; a processor: everything leaving it) |
| PARLIAMENT | the seat open, else the seat chosen |
| ORCHESTRA | the seat open, else the seat chosen |

Other appliances have nothing to lock to: the filter stays on the whole output. Going to another appliance or home
unlocks it.

## How it works

- One value, -1 to +1, set by the stick (`DjKnob`) and read by the audio without locks (`DjFilterControl`).
- The filter (`DjFilter`) is two state-variable filter stages per channel. The value is smoothed over about 25 ms and
  the coefficients follow it every 16 frames.
  - Below neutral: a low pass from 20 kHz down to 50 Hz (exponential), Q from 0.707 to 3.
  - Above neutral: a high-pass edge rising from 20 Hz to 8 kHz, Q to 2.7, in series with a low-pass edge that closes
    from 20 kHz to 1.5 kHz at half way (the band pass) and opens again to 20 kHz at the end (the high pass).
  - The filtered signal is faded in over the first 4% of travel, so neutral is a true bypass, bit for bit.
- Unlocked, it runs on the appliance's output in the audio thread (src/main.cpp). Locked, each appliance runs its own
  filter on the part: TRACKER after the track's inserts, GRANOLA on the track's lane, ARSONIST on the member before its
  pan and sends, ATTIC after the module, PARLIAMENT on the seat's lane. A seat's hosted appliance does not filter its
  own parts.
- The value is not saved in sessions or snapshots.
- Tests: tests/dj_filter_tests.cpp (neutral bypass, the three responses, the knob's direction and ends).
