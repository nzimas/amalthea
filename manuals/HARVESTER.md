# HARVESTER

HARVESTER finds sound on the open internet, cuts out the part worth having, and keeps the pieces you choose in the SD card's sample archive. [GRANOLA](granola.html)'s sample picker reads from that archive, and [ATTIC](attic.html)'s PLAY draws its sounds from its MUSIC shelf. On a PLAY's SAMPLE row you can also step through that shelf by hand, and each sound is heard at once.

It needs Wi-Fi and the SD card. Each harvest fetches recordings, analyses them, and cuts a number of samples that pass its tests; you listen to them, keep what you want, and replace the rest. There are no descriptors, keys or scales on screen: a sample is shown as its waveform.

<img src="assets/screens/harvester.png" width="1024" height="768" alt="HARVESTER: eight harvested passages as waveforms, three of them kept" loading="lazy">

## Opening and leaving

HARVESTER is on the first home page, in the middle of the bottom row. Select it and press **Enter**.

To leave, hold **FUNC** first, then also hold **Shift**, and confirm. HARVESTER asks only once and returns home, because there is nothing to save: kept samples are already in the archive. Its settings last until Amalthea restarts.

## Buttons

This manual names the Brick's buttons by what they do.

| Button | Name here | In HARVESTER |
| --- | --- | --- |
| D-pad | Cross | Choose a sample or a row; change a value |
| Start | Enter | Keep a sample, harvest, switch a source |
| Menu | Play | Listen to the chosen sample, or stop |
| Select | Bank | The LIBRARY; with Shift, the SOURCES |
| L1 | Shift | Hold for the SOURCES and for undo |
| R1 | FUNC | Hold for undo and for leaving |
| R2 | Home | Back to the HARVEST page |
| F1 / F2 | F1 / F2 | Switch shelves in the LIBRARY |
| X | X | Replace a sample; held, a new harvest |
| Y | Y | SETTINGS |

"Hold" means 0.8 s. A held button acts once, and letting it go does not act again.

## Modes

HARVESTER has two modes, MUSIC and VOICES, chosen in SETTINGS.

**MUSIC** draws from YouTube (with yt-dlp on the card), the Internet Archive and Wikimedia Commons. Its TYPE is PASSAGES or ONE-SHOTS.

- **PASSAGES** are stretches of recordings. Every candidate is gated against a beat, silence and speech, so what comes back has no pulse and no talking.
- **ONE-SHOTS** are single sounds, an attack and its decay, of a **KIND**: ANY, PERCUSSIVE, METAL, GLASS, WOOD, MACHINES, FOUND, ELECTRONIC or NOISE. They come from sound-effect, foley and field-recording collections, and from sound-effect uploads on YouTube.
- **MIN** and **MAX** set the length, in steps from 0.25 s to 60 s. Each TYPE keeps its own range: passages start at 3 to 30 s, one-shots at 0.25 to 4 s. MIN never passes MAX; moving one pushes the other.

PASSAGES have a **CHARACTER**. It is a test the sound must pass, not just a search word:

| CHARACTER | What passes |
| --- | --- |
| ANY | Anything that passes the common gates (no beat, little silence, no speech) |
| DRONE | A held note: steady, pitched, mostly on one note |
| TEXTURE | A busy surface, found or composed: rain, fire, insects, acousmatic and granular pieces |
| NOISE | Steady and unpitched, such as steady rain or a waterfall |
| SPARSE | Events with lulls between them |
| PITCHED | Clear notes |

DRONE, TEXTURE, NOISE and SPARSE mostly search recordings of the world: field recordings, and hours-long uploads cut from somewhere inside. A recording whose stretches fail the test is passed over for the next one. This is why a harvest of a strict character can take longer.

**VOICES** draws spoken word on a **TOPIC** (ANY, POLITICS, HISTORY, GEOGRAPHY, SCIENCE, SPACE, NATURE, PHILOSOPHY, RELIGION, ART, MUSIC, LITERATURE, WAR, ECONOMY, TECHNOLOGY, MEDICINE). It searches YouTube (lectures, speeches, interviews, oral histories), the Internet Archive (old-time radio, LibriVox, radio programmes), podcasts, and live talk radio. Phrases are cut at pauses, so a word is never split. **LENGTH** chooses WORDS (0.35 to 2.2 s), SENTENCE (1.8 to 9 s), PASSAGE (8 to 24 s) or MIXED.

Every sample is rendered the same way: 44.1 kHz stereo, 24-bit, DC removed, a 20 Hz high-pass, one gain to −1 dBFS (at most +24 dB), and short fades at each end.

## Pages

### HARVEST

The main page shows the current harvest as tiles, one waveform each; kept samples are marked.

| To | Do this |
| --- | --- |
| Choose a sample | The cross |
| Listen to it, or stop | Play |
| Keep it (again: give it back) | Enter |
| Harvest, when there is nothing yet | Enter |
| Replace the chosen sample with a new one | X |
| A whole new harvest | Hold X |
| SETTINGS | Y |
| The LIBRARY | Bank |
| SOURCES | Shift + Bank |

A kept sample cannot be replaced with X: give it back first with Enter. While one sample plays, moving the cursor plays the next one.

A new harvest clears the previous one. Samples you kept stay in the archive; the rest are gone.

### SETTINGS (Y)

Up / down choose a row, left / right change its value. Each change shows its value large.

- PASSAGES: MODE, TYPE, CHARACTER, MIN, MAX, COUNT.
- ONE-SHOTS: MODE, TYPE, KIND, MIN, MAX, COUNT.
- VOICES: MODE, TOPIC, LENGTH, COUNT.

**COUNT** is how many samples a harvest brings: 4, 8 or 12. **Enter** on COUNT starts a harvest and returns to the HARVEST page. Y, A or B return without harvesting.

### SOURCES (Shift + Bank)

Five switches: YOUTUBE, ARCHIVE and COMMONS (used by MUSIC) above, PODCASTS and RADIO (used by VOICES) below. The cross chooses one, **Enter** switches it on or off. YOUTUBE is marked NOT ON CARD when yt-dlp is missing. With no source left for the mode, a harvest says NO SOURCE. Shift + Bank again, Bank, A or B return to HARVEST.

### LIBRARY (Bank)

The LIBRARY shows the samples kept in the archive. **F1 / F2** switch between the MUSIC and VOICES shelves. The cross chooses a sample, and **Play** (or Enter) listens to it. **X** deletes it after a YES / NO question, which starts on NO. Deleting the last sample of a folder removes the folder. Bank, A or B return to HARVEST.

## The archive on the card

Kept samples live in `AMALTHEA/SAMPLES/MUSIC` and `AMALTHEA/SAMPLES/VOICES`, each in a folder named for the CHARACTER (MUSIC) or TOPIC (VOICES) it was harvested through:

```
AMALTHEA/SAMPLES/MUSIC/DRONE/M0012 DRONE.wav
AMALTHEA/SAMPLES/VOICES/HISTORY/V0007 HISTORY.wav
```

The numbers run across the whole shelf: M0012 is the twelfth MUSIC sample kept, whatever its folder. Each WAV has a `.txt` beside it saying where it came from: the source, title, address, author and licence where the source gives them, and the point in the recording it was cut from.

Samples kept by builds before 113 are moved into their folders the first time HARVESTER gets ready. A WAV you put on a shelf yourself stays where it is, and is measured once and given a `.txt` of its own.

## YouTube

The Brick cannot run yt-dlp's Python version, so HARVESTER uses yt-dlp's standalone build for 64-bit ARM Linux. Put `yt-dlp_linux_aarch64` on the card at `AMALTHEA/HARVESTER/yt-dlp`. HARVESTER copies it to the Brick's internal storage whenever the card's copy is newer. To update yt-dlp, replace the file on the card.

Without it, HARVESTER uses the other sources. HARVESTER never searches YouTube Music, whose catalogue answers sound searches with songs.

## Undo and redo

HARVESTER remembers its last twenty changes to its settings. Hold **Shift**, then also hold **FUNC**: F1 and F2 light green. **F1** undoes the last change and **F2** redoes it. A popup names what came back. Keeping, giving back and deleting samples are file operations and are not undone.
