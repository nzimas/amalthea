# HARVESTER

The fifth appliance. It finds sound on the open internet, cuts out the part worth having, and keeps
what the player chooses in the card's sample archive. That archive is the store the samplers of the
other appliances (TRACKER, VASCULAR) read.

It is a port of the macOS Sample Harvester. It analyses, gates and draws the same way, with a smaller
interface, and it adds spoken word. There are no descriptors on screen, and no key, scale or
harmonisation. A sample is shown as its waveform.

## Modes

**MUSIC** draws from all of YouTube (through yt-dlp; never the YouTube Music catalogue, whose "songs"
answer "granular texture" with ambient songs), from the Internet Archive's
netlabel, open-audio and 78 rpm collections, for field recordings and soundscapes from Wikimedia
Commons, and from chosen radio stations (STATIONS, below). The desktop's QueryGenerator composes the queries from
its term pools. Results are filtered on metadata before any audio is fetched (wrong repertoire, talk
shapes, talk channels), ranked, and drawn with qualified randomness. A channel already heard in the
harvest counts against itself.

For each source, up to 150 s are fetched from somewhere inside the recording and analysed in one STFT
pass at 22.05 kHz:

- **Per frame:** level, centroid, bandwidth, flatness, flux, ACF pitch and salience, and 8 band energies.
- **Onsets and rhythmicity:** 0.55 × pulse + 0.20 × metrical + 0.25 × regularity, times the event guard.
- **Speech likelihood:** syllabic modulation, voicing and pitch contour.

**CHARACTER** says what kind of sound to bring back, and it is enforced twice:

1. **The search asks for it.** Every query on every source (YouTube, the Archive, Commons) is built
   from that character's own names for music and for recorded sounds. DRONE, TEXTURE, NOISE and
   SPARSE mostly search recordings of the world (YouTube with sound words, hours-long uploads cut from
   inside; only the Archive's field recordings; Commons), and music of that character less often.
   Within a harvest, a way of searching whose recordings keep failing the test is tried less. TEXTURE
   searches music half the time, by its own names only (acousmatic, GRM, IRCAM, granular synthesis,
   modular; Parmegiani, Bayle, Xenakis, Wishart, Smalley, Vaggione, Roads, Tutschku …). TEXTURE asks
   for "granular texture", "microsound", "rain", "crackling fire", "cicadas"; DRONE for "long tones",
   "tanpura drone", "transformer hum". A refusing word the search itself asked for ("white noise" for
   NOISE) does not refuse the result.
2. **The sound must pass its test.** 96 candidate regions are drawn from the length buckets. A region is
   cut only if it passes the common gates *and* the character's test; a source with no passing region
   is dropped and the next one tried (up to 16 sources per sample).

The common gates refuse a region with a beat (rhythmicity above 0.35; 0.6 for PITCHED and TEXTURE,
whose melodies and electroacoustic gestures move in time without one; songs read 0.67 and up), more than 40 %
silence (80 % for SPARSE), a level under −52 dBFS, nothing happening at all, or speech (above 0.68). A
recording where more than half the regions have a beat, more than a quarter read as speech, or fewer than
one in sixteen pass the character's test, is not used at all.

| CHARACTER | The test (per region) |
|---|---|
| ANY | the common gates only |
| DRONE | a held note: silence ≤ 3 %, ≤ 0.8 onsets/s, ≥ 70 % of it pitched, ≥ 50 % of the pitch on one note (any octave), harmonicity ≥ 0.55, flicker ≤ 2 dB, drift ≤ 2.5 dB |
| TEXTURE | a busy surface, found or composed (rain, fire, frogs; acousmatic, granular, modular): silence ≤ 15 %, drift ≤ 4.5 dB, no clear line or held note (pitch stability ≤ 0.55, harmonicity ≤ 0.75), and either busy in detail (grain ≥ 4.3, flicker ≥ 2 dB or ≥ 2.5 onsets/s) or a smooth mass whose colour keeps changing (drift ≥ 2 dB, pitch stability ≤ 0.4, harmonicity ≤ 0.6) |
| NOISE | steady, broadband, unpitched: silence ≤ 5 %, noisiness ≥ 0.42, harmonicity ≤ 0.3, pitch stability ≤ 0.1, flicker ≤ 1.3 dB, grain < 4.3 |
| SPARSE | events with lulls between: 40–90 % of it 15 dB or more under the loud moments, 0.12–2.5 onsets/s |
| PITCHED | clear notes: ≥ 50 % pitched, harmonicity ≥ 0.65, pitch stability ≥ 0.55, noisiness ≤ 0.45 |

*Flicker* is how far the level jumps about its own one-second average. *Drift* is how far the balance of
the 8 bands wanders from block to block (one sound throughout stays near 1 dB). *Grain* is the crest
of the signal's first difference (steady noise ≈ 3.7; rain on a roof, fire and frying score higher).
Steady rain and a waterfall are NOISE; rain drumming on a roof and crackling fire are TEXTURE. The
numbers live in `Limits` in harvest_dsp.cpp. They were calibrated on about 40 labelled field
recordings and pieces (tanpura, organ, power-station hum, waterfalls, rain, fire, frogs, cicadas,
markets, traffic, orchestra) with `harvest_probe`.

Among the passing regions, those that fit more squarely are likelier, and one close to a sample already
in this harvest is pushed back so a harvest does not repeat itself. There are no knobs for either.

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

### STATIONS

Radio stations chosen one by one, listened to live. They serve MUSIC's PASSAGES. ONE-SHOTS leave them
out, since a station cannot be asked for a KIND.

| Station | Streams |
|---|---|
| Resonance Extra, NAISA Radio, Radio Tsonami, DriftConditions, The Lake Radio, Noise Radio, ETX.FM, Dark Ambient Radio | one each |
| Wave Farm | Standing Wave, Here Goes; from the world: Listening Apiary, Pond Station, Solar Radio, Traffic Sax, Weather Warlock |
| electro-music | Experimental, Ambience, Chez Mosc, Mk II |
| NTS | Slow Focus; from the world: Field Recordings |
| Radio Caprice | Musique Concrete, Avant-garde Classical, Drone, Experimental, Improvisation, Dark Ambient; from the world: Field Recording |
| radio aporee | field recordings |
| Locus Sonus | open microphones on now, six at random per search, from its own list |

- **Two kinds:** stations that play music, and those that carry the world. DRONE, TEXTURE, NOISE and SPARSE
  go to both; ANY and PITCHED mostly to music. About a quarter of MUSIC's attempts go to STATIONS while
  every source is on.
- **Same tests:** a stretch passes the common gates and its CHARACTER's test, or is dropped. CHARACTERs a
  station passed when it was tried make it likelier to be asked, nothing more.
- **Real time:** a station sends a burst, then plays as it plays. HARVESTER takes 40 s (MIN + 10 s when that
  is longer, 70 s at most), so a sample from a station can take most of a minute.
- **Turns:** each stream is heard once per harvest. When all have been, they come round again.
- **Titles:** where a station sends what is playing, the sidecar has it: `title=NOISE RADIO: artist - piece`.
  When the piece changes while HARVESTER listens, both are there.
- **Credit:** Locus Sonus asks to be named, and the sidecar's `author` does so.
- **Client name:** stations see `stream-client/1.0`.

The list is `Table` in `src/harvest_stations.cpp`. Pond Station and Solar Radio run on daylight and are
silent at night. SomaFM is left out: its terms forbid recording.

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
| SETTINGS (Y) | Up / down for a row, left / right for its value. PASSAGES: MODE, TYPE, CHARACTER, MIN, MAX, COUNT. ONE-SHOTS: MODE, TYPE, KIND, MIN, MAX, COUNT. VOICES: MODE, TOPIC, LENGTH, COUNT. ENTER on COUNT harvests. |
| SOURCES (Shift + bottom-middle, from any page) | Arrows choose; ENTER switches a source on or off: YOUTUBE, ARCHIVE, COMMONS and STATIONS (MUSIC), PODCASTS and RADIO (VOICES). YOUTUBE is marked NOT ON CARD without yt-dlp. With nothing left for the mode, a harvest says NO SOURCE. |
| LIBRARY | F1 / F2 switch between the MUSIC and VOICES shelves. Arrows choose. PLAY auditions. X deletes (YES / NO, NO first). |

A, B and HOME go back to HARVEST. The exit (R1 + L1) asks once and goes straight home: kept samples
are already in the archive, and there is no session. Settings last until the app restarts.

## The archive

```
<card>/AMALTHEA/HARVESTER/FRESH/F12.wav       the current harvest (cleared by the next one)
<card>/AMALTHEA/SAMPLES/MUSIC/DRONE/M0012 DRONE.wav      kept MUSIC, in its CHARACTER's folder
<card>/AMALTHEA/SAMPLES/VOICES/HISTORY/V0007 HISTORY.wav kept VOICES, in its TOPIC's folder
```

Since build 113 a kept sample goes into a folder named for the CHARACTER (MUSIC) or TOPIC (VOICES) it
was harvested through, so a card's samples can be found and managed by character, on the Brick
(GRANOLA's picker has a shelf for each folder) and on a computer. Numbers still run across the whole
shelf (M0012 is the twelfth MUSIC sample kept, whatever its folder). Samples kept by older builds sit
loose on their shelf: the HARVESTER moves each into its folder (with its sidecar) when it gets ready
and when the LIBRARY opens (`harvestSortArchive`). Its label comes from the sidecar, else from the file's
name. A WAV put on a shelf by hand (no archive number) is left where it is. Deleting the last sample of
a folder removes the folder. GRANOLA sessions that name a sample where it used to be find it by its
file name under `AMALTHEA/SAMPLES`; the session file itself is not rewritten.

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
- **Decoding:** a flat EBML scan and libopus, linked statically. MP3 sources use minimp3; AAC stations use FAAD2
  (`third_party/faad2`, GPL).

yt-dlp client choice is left to yt-dlp. Forcing the `android_vr` client stopped working in late 2026.
Without yt-dlp on the card, HARVESTER still harvests from the other sources.

## Tools

- `harvest_tests`: analysis, gates, phrase cuts, render, WAV, URL / JSON / RSS,
  AAC, station titles, the station list, and the controls.
- `harvest_cli <music|shots|voices> <count> <card> <helper-root> [yt-dlp|-] [topic|kind|character]`: a live
  end-to-end harvest without the screen (Mac, or the Brick over adb). With `HARVEST_DEBUG=1` it prints
  every source tried, how many regions passed the CHARACTER's test, and the measures.
- `harvest_probe <seconds> <wav>…`: how HARVESTER hears a recording, window by window. `PROBE_REGIONS=<n>`
  also runs the harvester's own 96-region draw for CHARACTER n (1 DRONE … 5 PITCHED); `PROBE_SUMMARY=1` prints only the medians.
