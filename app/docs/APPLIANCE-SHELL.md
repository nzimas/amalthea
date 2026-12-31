# Appliance shell and parameter randomization — 0.19.0

The current executable contains the appliance router and Tracker. Future appliances
can be routed from the home grid; the FX RACK tile currently opens a clearly labelled
development preview and does not claim USB audio processing support. No kernel,
bootloader or stock executable is changed. The existing boot helper displays the
new `assets/identity/ready.png`; the native renderer then displays the same identity
and the home grid. Enter retains physical code315.

UNDO / REDO (every appliance and view; src/undo.cpp): FUNC held, F1 undoes, F2 redoes (both keys lit green meanwhile). TRACKER's
own pages use FUNC + F1 / F2 for the rows: Shift-down, then FUNC-down there, which works everywhere. Twenty steps, the overlay naming each one. PLAY is never a step. A snapshot
recalled is undone whole, PLAY included. The history is the appliance's and starts again with a session loaded or new.

FUNC-down followed by Shift-down, with both held, opens Cancel/OK. Repeated key-down
messages cannot reopen it; the reverse modifier order cannot trigger it. OK opens
No/Yes save choice. Only explicit Yes schedules the normal atomic session-bank
save. The current active slot is used, falling back to the selected slot when there
is no active session. A failed save keeps the workspace open. No discards it and
returns home. Re-entry starts blank and stopped, with global device
preferences preserved: the TRACKER, GRANOLA and DRUMATIC keep nothing of the last visit (build 136; before it,
GRANOLA and DRUMATIC came back as they were left). PARLIAMENT (build 159) is the same: entered again, it starts with eight empty seats. ORCHESTRA too, with four. FIREFLIES starts with a new system.

A blank slate without leaving: every SESSIONS page (TRACKER, GRANOLA, DRUMATIC, PARLIAMENT) has a + above its slots. UP from
the top row of slots reaches it; DOWN, LEFT or RIGHT goes back. ENTER on + clears the appliance to the state it has
after a restart: nothing playing, no active session, LIFEBLOOD blank. The session files are not touched. While the
cursor is on +, the save and load gestures do nothing. Home/other tracker shortcuts cannot bypass exit prompts.

Event X taps modify only the selected tab's parameter in the pending event. The
pending random seed commits with Enter and is discarded with Cancel. Shift+hold X
changes only that parameter over the active column length, retaining other fields,
other columns, other tracks and hidden rows. The bulk action is a single checkpoint.
Its current-row result is copied into the pending event without disturbing other
pending fields. Notes retain existing onset/rest structure in bulk operation and
obey the chosen scale/root, including at the lower pitch boundary. Volume has a10%
floor. Condition choices remain positive occurrence/cycle pairs. FX RACK randomization
on its value tab retains the insert type and changes amount only.

Validation: all28 tests pass on Mac and ARM Linux. The new appliance/randomization
suite also passes on the Brick and under AddressSanitizer. Hardware UI verification
covered Enter into Tracker, F2 to Pan, tap X, Shift+hold X, FUNC→Shift, OK, No and the
return to home. Boot PNG display was verified through the real pic2fb helper.
The device binary and boot image checksums match their local release artifacts.
Existing live-bank files were neither saved nor loaded during QA; their checksums
remain unchanged. Save-before-exit was exercised using a separate temporary fixture.

## Engines come and go with their appliance

An appliance's audio is made when it opens and let go when it is left; the home screen, and SETTINGS opened from it, hold none (`Editor::atHome`). Each audio class has `wake()` (make what it needs, blank) and `rest()` (let all of it go; what the main loop gave it once, such as the recorder and the MIDI port, stays). `wakeEngines` and `restEngines` in `src/main.cpp` call them: PARLIAMENT and ORCHESTRA wake everything they host.

- `rest()` is only safe while the audio thread is out: `audio_door.hpp`. Closed, the audio thread plays silence.
- The home screen lets go one turn of the main loop after an appliance was left, so every `...Work` has stopped its own first.
- What appliances share goes too: ROMs (`vaultRest`), MORPHINE's waves (`morphineRest`), ATTIC's samples and GONG's responses, CORPUS (`CorpusStore::letGo`, once a creature under way is finished). They are read again when next asked for.
- A drawing kept from frame to frame is a `KeptCanvas` (`src/kept_canvas.hpp`), never a `static Canvas`: the home screen drops them all.
- A new appliance, or a new store that outlives a call, needs its own line in both functions and in `tests/engine_rest_tests.cpp`.
