# HARVESTER

HARVESTER finds sound on the open internet, cuts out the part worth having, and keeps the pieces you choose in the SD card's sample archive. [GRANOLA](granola.html)'s sample picker reads from that archive, its [CORPUS](granola.html#corpus) breeds instruments out of it, and [ATTIC](attic.html)'s PLAY draws its sounds from its MUSIC shelf. On a PLAY's SAMPLE row you can also step through that shelf by hand, and each sound is heard at once.

It needs Wi-Fi and the SD card. Each harvest fetches recordings, analyses them, and cuts a number of samples that pass its tests; you listen to them, keep what you want, and replace the rest. There are no descriptors, keys or scales on screen: a sample is shown as its waveform.

<img src="assets/screens/harvester.png" width="1024" height="768" alt="HARVESTER: eight harvested passages as waveforms, three of them kept" loading="lazy">

## Opening and leaving

HARVESTER is on the first home page, in the middle of the bottom row. Select it and press **Enter**.

To leave, hold **FUNC** first, then also hold **Shift**, and confirm. HARVESTER asks only once and returns home, because there is nothing to save: kept samples are already in the archive. Its settings last until Amalthea restarts.

## Buttons

This manual names the Brick's buttons by what they do.

| Button | Name here | In HARVESTER |
| --- | --- | --- |
| D-pad | Cross | Choose sample or row; change value |
| Start | Enter | Keep sample, harvest, switch source |
| Menu | Play | Listen to chosen sample, or stop |
| Select | Bank | LIBRARY; with Shift, SOURCES |
| L1 | Shift | Hold for SOURCES and for undo |
| R1 | FUNC | Hold for undo and for leaving |
| R2 | Home | Back to HARVEST page |
| F1 / F2 | F1 / F2 | Switch shelves in LIBRARY |
| X | X | Replace sample; held, new harvest |
| Y | Y | SETTINGS |

"Hold" means 0.8 s. A held button acts once, and letting it go does not act again.

## Modes

HARVESTER has two modes, MUSIC and VOICES, chosen in SETTINGS.

**MUSIC** draws from YouTube ([with yt-dlp on card](#youtube)), Internet Archive, Wikimedia Commons and chosen radio [stations](#stations). Its TYPE is PASSAGES or ONE-SHOTS.

- **PASSAGES** are stretches of recordings. Every candidate is gated against a beat, silence and speech, so what comes back has no pulse and no talking.
- **ONE-SHOTS** are single sounds, an attack and its decay, of a **KIND**: ANY, PERCUSSIVE, METAL, GLASS, WOOD, MACHINES, FOUND, ELECTRONIC or NOISE. They come from sound-effect, foley and field-recording collections, and from sound-effect uploads on YouTube.
- **MIN** and **MAX** set length, in steps from 0.25 s to 60 s. Each TYPE keeps its own range: passages start at 3 to 30 s, one-shots at 0.25 to 4 s. MIN never passes MAX; moving one pushes the other.

PASSAGES have a **CHARACTER**. It is a test the sound must pass, not just a search word:

| CHARACTER | What passes |
| --- | --- |
| ANY | Anything that passes common gates (no beat, little silence, no speech) |
| DRONE | Held note: steady, pitched, mostly on one note |
| TEXTURE | Busy surface, found or composed: rain, fire, insects, acousmatic and granular pieces |
| NOISE | Steady and unpitched, such as steady rain or waterfall |
| SPARSE | Events with lulls between them |
| PITCHED | Clear notes |

DRONE, TEXTURE, NOISE and SPARSE mostly search recordings of the world: field recordings, and hours-long uploads cut from somewhere inside. A recording whose stretches fail the test is passed over for the next one. This is why a harvest of a strict character can take longer.

**VOICES** draws spoken word on a **TOPIC** (ANY, POLITICS, HISTORY, GEOGRAPHY, SCIENCE, SPACE, NATURE, PHILOSOPHY, RELIGION, ART, MUSIC, LITERATURE, WAR, ECONOMY, TECHNOLOGY, MEDICINE). It searches YouTube (lectures, speeches, interviews, oral histories), Internet Archive (old-time radio, LibriVox, radio programmes), podcasts, and live talk radio. Phrases are cut at pauses, so a word is never split. **LENGTH** chooses WORDS (0.35 to 2.2 s), SENTENCE (1.8 to 9 s), PASSAGE (8 to 24 s) or MIXED.

Every sample is rendered the same way: 44.1 kHz stereo, 24-bit, DC removed, 20 Hz high-pass, one gain to −1 dBFS (at most +24 dB), and short fades at each end.

## Pages

### HARVEST

The main page shows current harvest as tiles, one waveform each; kept samples are marked.

| To | Do this |
| --- | --- |
| Choose sample | Cross |
| Listen to it, or stop | Play |
| Keep it (again: give it back) | Enter |
| Harvest, when there is nothing yet | Enter |
| Replace chosen sample with new one | X |
| Whole new harvest | Hold X |
| SETTINGS | Y |
| LIBRARY | Bank |
| SOURCES | Shift + Bank |

A kept sample cannot be replaced with X: give it back first with Enter. While one sample plays, moving the cursor plays the next one.

A new harvest clears the previous one. Samples you kept stay in the archive; the rest are gone.

### SETTINGS (Y)

Up / down choose row, left / right change its value. Each change shows its value large.

- PASSAGES: MODE, TYPE, CHARACTER, MIN, MAX, COUNT.
- ONE-SHOTS: MODE, TYPE, KIND, MIN, MAX, COUNT.
- VOICES: MODE, TOPIC, LENGTH, COUNT.

**COUNT** is how many samples a harvest brings: 4, 8 or 12. **Enter** on COUNT starts a harvest and returns to HARVEST page. Y, A or B return without harvesting.

### SOURCES (Shift + Bank)

**Shift + Bank** opens it from any page. Six tiles, lit when on: YOUTUBE, ARCHIVE and COMMONS above, STATIONS, PODCASTS and RADIO below. Cross chooses one, **Enter** switches it on or off.

<img src="assets/screens/harvester-sources.png" width="1024" height="768" alt="SOURCES: six tiles, YOUTUBE, ARCHIVE and COMMONS above, STATIONS, PODCASTS and RADIO below" loading="lazy">

| Source | What it is | Used by |
| --- | --- | --- |
| YOUTUBE | YouTube, through yt-dlp | MUSIC and VOICES |
| ARCHIVE | Internet Archive | MUSIC and VOICES |
| COMMONS | Wikimedia Commons | MUSIC |
| STATIONS | Chosen radio stations, heard live | MUSIC, PASSAGES only |
| PODCASTS | Podcasts | VOICES |
| RADIO | Live talk radio | VOICES |

YOUTUBE is marked NOT ON CARD until yt-dlp is on the card: [YouTube](#youtube) says how to put it there. With no source left for the mode, a harvest says NO SOURCE. Shift + Bank again, Bank, A or B return to HARVEST.

### LIBRARY (Bank)

LIBRARY shows the samples kept in the archive. **F1 / F2** switch between MUSIC and VOICES shelves. Cross chooses a sample, and **Play** (or Enter) listens to it. **X** deletes it after a YES / NO question, which starts on NO. Deleting the last sample of a folder removes the folder. Bank, A or B return to HARVEST.

## Stations

STATIONS listens to 14 radio stations and networks of experimental, electroacoustic, drone and field-recording music: Resonance Extra, NAISA Radio, Wave Farm, Radio Tsonami, DriftConditions, The Lake Radio, electro-music, Noise Radio, ETX.FM, Dark Ambient Radio, NTS, Radio Caprice, radio aporee, and Locus Sonus' open microphones. Some play music and some carry the world. DRONE, TEXTURE, NOISE and SPARSE go to both, ANY and PITCHED mostly to music.

What it hears passes the same tests as any other source: no beat, no speech, and the CHARACTER you chose. What you keep goes into that CHARACTER's folder.

- **It plays in real time.** HARVESTER listens for 40 to 70 seconds, so one sample can take most of a minute.
- **Each stream is heard once per harvest.** When all have been, they come round again.
- **Titles** are kept in the sample's `.txt` when the station sends them.
- **PASSAGES only.** ONE-SHOTS leaves STATIONS out, because a station can't be asked for a KIND.

With every source on, about a quarter of MUSIC's attempts go to STATIONS. To harvest without them, switch the tile off in SOURCES.

## Archive on card

Kept samples live in `AMALTHEA/SAMPLES/MUSIC` and `AMALTHEA/SAMPLES/VOICES`, each in a folder named for the CHARACTER (MUSIC) or TOPIC (VOICES) it was harvested through:

```
AMALTHEA/SAMPLES/MUSIC/DRONE/M0012 DRONE.wav
AMALTHEA/SAMPLES/VOICES/HISTORY/V0007 HISTORY.wav
```

The numbers run across the whole shelf: M0012 is the twelfth MUSIC sample kept, whatever its folder. Each WAV has a `.txt` beside it saying where it came from: source, title, address, author and licence where the source gives them, and the point in the recording it was cut from.

Samples kept by builds before 113 are moved into their folders the first time HARVESTER gets ready. A WAV you put on a shelf yourself stays where it is, and is measured once and given a `.txt` of its own.

## YouTube

YOUTUBE needs yt-dlp, a separate program that isn't part of Amalthea. Until it is on the card, SOURCES marks the tile NOT ON CARD. The Brick cannot run its Python version, so HARVESTER uses the standalone build for 64-bit ARM Linux.

1. Download `yt-dlp_linux_aarch64` from [yt-dlp's releases](https://github.com/yt-dlp/yt-dlp/releases/latest).
2. Put the SD card in a computer, or connect the Brick and switch on **USB DRIVE** in global [SETTINGS](manual.html#settings), USB tab.
3. Copy the file into `AMALTHEA/HARVESTER` on the card, and rename it `yt-dlp`, without an extension.
4. Eject the card and open HARVESTER.

HARVESTER copies it to the Brick's internal storage whenever the card's copy is newer. To update yt-dlp, replace the file on the card.

Without it, HARVESTER uses the other sources. HARVESTER never searches YouTube Music, whose catalogue answers sound searches with songs.

## Undo and redo

HARVESTER remembers its last twenty changes to its settings. **FUNC + F1** undoes and **FUNC + F2** redoes. Or hold **Shift**, then also hold **FUNC**: F1 and F2 light green. **F1** undoes last change and **F2** redoes it. A popup names what came back. Keeping, giving back and deleting samples are file operations and are not undone.
