# HARVESTER

The fifth appliance. It finds sound on the open internet, cuts out the part worth having, and keeps
what the player chooses in the card's sample archive. That archive is the store the samplers of the
other appliances (TRACKER, VASCULAR) read.

It is a port of the macOS Sample Harvester. It analyses, gates and draws the same way, with a smaller
interface, and it adds spoken word. There are no descriptors on screen, and no key, scale or
harmonisation. A sample is shown as its waveform.

## Modes

**MUSIC** draws from the YouTube Music catalogue (through yt-dlp), from the Internet Archive's
netlabel, open-audio and 78 rpm collections, and, for field recordings and soundscapes, from Wikimedia
Commons. The desktop's QueryGenerator composes the queries from
its term pools. Results are filtered on metadata before any audio is fetched (wrong repertoire, talk
shapes, talk channels), ranked, and drawn with qualified randomness. A channel already heard in the
harvest counts against itself.

For each source, up to 150 s are fetched from somewhere inside the recording and analysed in one STFT
pass at 22.05 kHz:

- **Per frame:** level, centroid, bandwidth, flatness, flux, ACF pitch and salience, and 8 band energies.
- **Onsets and rhythmicity:** 0.55 × pulse + 0.20 × metrical + 0.25 × regularity, times the event guard.
- **Speech likelihood:** syllabic modulation, voicing and pitch contour.

96 candidate regions are drawn from the length buckets and gated. A region is refused when:

- its pulse is above PULSE,
- it is more than 40 % silent,
- its level is under −52 dBFS,
- it is trivial,
- or it reads as speech above 0.68.

The survivors are scored by CHARACTER and drawn with weight (score × (1 − diversity penalty))^(6 × (1 −
SURPRISE)). VARIETY sets how hard the diversity penalty pushes away from regions already in the harvest.

MUSIC's TYPE is **PASSAGES** (above) or **ONE-SHOTS**: single sounds, an attack and its decay. Each type
keeps its own MIN and MAX, in steps from 0.25 s to 60 s; passages default to 3–30 s, one-shots to
0.25–4 s. Passages draw their length from the desktop's weighted buckets, cut to the range.

ONE-SHOTS search by KIND: ANY, PERCUSSIVE, METAL, GLASS, WOOD, MACHINES, FOUND, ELECTRONIC or NOISE.
Queries sometimes carry how a sound was made (contact microphone, hydrophone, bowed, scraped, foley …).
The sources are:

- **Wikimedia Commons:** recorded sounds, no key. Every file comes as an MP3 transcode with its license
  and author.
- **The Internet Archive:** its sound-effect, foley, field-recording and found-sound items. These include
  the aporee sound maps, rich in machines and places.
- **YouTube:** sound-effect uploads.

Titles that look like music, kits, loops or talk are refused, and so is a stretch that reads as speech.

The cut works on the samples, not the 93 ms analysis frames:

- Each onset is located to the sample: the first sample past a tenth of the peak, less 2 ms.
- A hit needs 12 dB between the 50 ms before it and its first 30 ms, and a level above −45 dBFS.
- It ends where its 10 ms level falls 45 dB under its loudest block, at the next attack, or at MAX.
- A hit that would have to run into the next one to reach MIN is refused.
- Clean, naturally decaying hits score highest.
- One-shots fade in over 1 ms, so the attack is kept.

**VOICES** draws on spoken word about a TOPIC:

- YouTube: lectures, speeches, interviews, oral histories.
- The Internet Archive: old-time radio, LibriVox, radio programmes, podcasts.
- Podcasts: the iTunes directory and the RSS feeds it lists.
- Live talk radio: radio-browser.

Topic queries combine a subject with a spoken form (lecture, oral history, debate, archival recording …)
and sometimes an era, an institution, or the word for "speech" or "interview" in another language, so
the search reaches past the obvious.

The fetched stretch must first read as speech. Phrases are then cut at pauses:

- Speech activity is measured in the speech band, in 10 ms steps.
- Holes under 80 ms are bridged.
- A pause of clamp(1.6 × median, 0.3, 0.7) s ends a sentence; one of 0.09 s ends a word.
- The edges of the fetched stretch never count as pauses, so a word cut by the download is never used.
- Each cut is widened over soft onsets and word tails, never past the middle of the pause.

LENGTH chooses WORDS (0.35 to 2.2 s of speech), SENTENCE (1.8 to 9 s), PASSAGE (8 to 24 s) or MIXED.

Every sample is rendered the same way:

- 44.1 kHz stereo, 24-bit;
- DC removed, then a 20 Hz high-pass (pre-rolled, so it has settled at the cut);
- one static gain to −1 dBFS, at most +24 dB;
- fades of 10 / 20 ms for MUSIC and 5 / 10 ms for VOICES.

## Screens and keys

| Page | Keys |
|---|---|
| HARVEST | Arrows choose a sample. ENTER keeps it (again: gives it back), or harvests when there is nothing yet. PLAY auditions. X replaces the chosen sample; hold X for a whole new harvest. Y opens SETTINGS. Bottom-middle opens the LIBRARY. |
| SETTINGS (Y) | Up / down for a row, left / right for its value. PASSAGES: MODE, TYPE, CHARACTER, MIN, MAX, PULSE, SURPRISE, VARIETY, COUNT. ONE-SHOTS: MODE, TYPE, KIND, MIN, MAX, SURPRISE, VARIETY, COUNT. VOICES: MODE, TOPIC, LENGTH, SURPRISE, COUNT. ENTER on COUNT harvests. |
| SOURCES (Shift + bottom-middle, from any page) | Arrows choose; ENTER switches a source on or off: YOUTUBE, ARCHIVE, COMMONS (MUSIC), PODCASTS and RADIO (VOICES). YOUTUBE is marked NOT ON CARD without yt-dlp. With nothing left for the mode, a harvest says NO SOURCE. |
| LIBRARY | F1 / F2 switch between the MUSIC and VOICES shelves. Arrows choose. PLAY auditions. X deletes (YES / NO, NO first). |

A, B and HOME go back to HARVEST. The exit (R1 + L1) asks once and goes straight home: kept samples
are already in the archive, and there is no session. Settings last until the app restarts.

## The archive

```
<card>/AMALTHEA/HARVESTER/FRESH/F12.wav       the current harvest (cleared by the next one)
<card>/AMALTHEA/SAMPLES/MUSIC/M0012 DRONE.wav  kept MUSIC
<card>/AMALTHEA/SAMPLES/VOICES/V0007 HISTORY.wav kept VOICES
```

Every WAV has a `.txt` sidecar beside it, with `mode`, `label`, `source`, `title`, `url`, `author` and
`license` (when the source gives them, as Commons does), `at` (seconds into the source), `seconds` and
`peaks` (the 48-column thumbnail). Samplers list a shelf with
`harvestLibrary(cardRoot, voices)` (harvester.hpp). A WAV dropped onto a shelf by hand is measured once
and given a sidecar.

## YouTube on the Brick

The Brick has no Python, so HARVESTER runs yt-dlp's own standalone `yt-dlp_linux_aarch64` from the card:

1. Put the file at `<card>/AMALTHEA/HARVESTER/yt-dlp`.
2. HARVESTER copies it to `/mnt/UDISK/amalthea-linux/harvester/` (the card's file system may not run
   programs) whenever the card's copy is newer.
3. It writes the two libraries yt-dlp's loader needs and the Brick lacks:
   - `libz.so.1` from the Ubuntu 20.04 build image, which needs only GLIBC_2.17;
   - `libutil.so.1`, built from `tools/harvester/libutil.c` with only public glibc calls.

   Both are embedded in the app.
4. To update yt-dlp, replace the file on the card.

The Brick has no resolver (no `/etc/resolv.conf`, no `libnss_dns`), and its loopback interface starts
down. HARVESTER raises `lo` and runs a CONNECT proxy on 127.0.0.1 that resolves names with the app's
own DNS, then passes yt-dlp `--proxy`.

- **Searches:** one yt-dlp run per refill carries four queries, since start-up (about 5 s on the Brick,
  with the one-file build unpacking to `/mnt/UDISK`) is the expensive part.
- **Downloads:** yt-dlp writes the Opus/WebM stream to stdout. HARVESTER closes the pipe once it has
  enough (3.5 MB for MUSIC, itag 251; 4.5 MB for VOICES, itag 249, which reaches several times further
  into a long talk).
- **Decoding:** a flat EBML scan and libopus, linked statically. MP3 sources use minimp3.

yt-dlp client choice is left to yt-dlp. Forcing the `android_vr` client stopped working in late 2026.
Without yt-dlp on the card, HARVESTER still harvests from the other sources.

## Tools

- `harvest_tests`: analysis, gates, phrase cuts, render, WAV, URL / JSON / RSS, and the controls.
- `harvest_cli <music|shots|voices> <count> <card> <helper-root> [yt-dlp|-] [topic|kind|character]`: a live
  end-to-end harvest without the screen (Mac, or the Brick over adb).
