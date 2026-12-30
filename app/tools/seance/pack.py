#!/usr/bin/env python3
"""SEANCE's own recordings: a choice from VSCO 2 Community Edition (Versilian Studios, CC0), packed into
assets/seance/sounds.bin, which goes inside the application.  Usage: pack.py <VSCO-2-CE folder>

The file: a line "SEANCE1 <sounds>", a line a sound "<set>|<name>|<bytes>|<seconds>", an empty line, then the sounds one after
another, each Opus in WebM. A sound begins at its attack; its level is brought to -1 dB, its tail faded where it is cut."""
import json, os, subprocess, sys, tempfile
from concurrent.futures import ThreadPoolExecutor
LIB = sys.argv[1]
ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
P, V, M = 'Percussion/', 'VSCO 1 Percussion/', 'Miscellania Raw/Misc 1/'
def many(folder, names): return [(folder + f + '.wav', n) for f, n in names]
CB, UR, CE = 'Strings/Solo Contrabass/', 'Keys/Upright Nr1/UR1_', 'Strings/Cello Section/'
SETS = {
 'GONGS': many(P, [('gongscrape_mf', 'gong scraped'), ('gongscrape_pp', 'gong scraped softly'), ('gongHit_mf', 'gong'), ('gongHit_p', 'gong soft'), ('gongHit_f', 'gong loud'), ('susCymb1-bow-1', 'cymbal bowed'), ('susCymb1-bow-3', 'cymbal bowed again'), ('susCymb1-scrape1_v1', 'cymbal scraped'), ('susCymb1-scrape2_v1', 'cymbal scraped again'), ('susCymb1-hit_mp_rr1', 'cymbal'), ('susCymb1-cresc-Short_v1', 'cymbal rolled')]),
 'CONTRABASS': many(CB, [('SusNV/BKCtbss_SusNV_E0_v1_rr1', 'low E soft'), ('SusNV/BKCtbss_SusNV_E0_v3_rr1', 'low E loud'), ('SusNV/BKCtbss_SusNV_F#1_v1_rr1', 'F sharp'), ('SusNV/BKCtbss_SusNV_A1_v1_rr1', 'A'), ('SusNV/BKCtbss_SusNV_E2_v1_rr1', 'high E'), ('SusNV/BKCtbss_SusNV_B2_v1_rr1', 'high B'), ('Trem/BKCtbss_Trem_E1_v1_rr1', 'E trembling'), ('Trem/BKCtbss_Trem_B2_v1_rr1', 'B trembling'), ('Pizz/BKCtbss_Pizz_E0_v3_rr1', 'low E plucked'), ('Pizz/BKCtbss_Pizz_F#1_v1_rr1', 'F sharp plucked'), ('Pizz/BKCtbss_Pizz_B2_v1_rr1', 'B plucked'), ('Spic/BKCtbss_Spic_E1_v3_rr1', 'E thrown'), ('Spic/BKCtbss_Spic_A1_v1_rr1', 'A thrown')]),
 'PIANO': many(UR, [('C1_f_RR1', 'low C loud'), ('C1_pp_RR1', 'low C soft'), ('G1_mf_RR1', 'low G'), ('C2_mf_RR1', 'C'), ('G2_f_RR1', 'G loud'), ('C3_pp_RR1', 'C soft'), ('G3_mf_RR1', 'G'), ('C4_mf_RR1', 'middle C'), ('G4_pp_RR1', 'high G soft'), ('C5_mf_RR1', 'high C'), ('G5_mf_RR1', 'higher G'), ('C6_pp_RR1', 'higher C soft'), ('G7_f_RR1', 'top G')]),
 'HARP': many('Strings/Harp/KSHarp_', [('E1_f', 'low E'), ('B1_mf', 'low B'), ('D2_mf', 'D'), ('A2_mf', 'A'), ('E3_mf', 'E'), ('B3_mf', 'B'), ('D4_mf', 'high D'), ('A4_mf', 'high A'), ('E5_mf', 'high E'), ('B5_mf', 'high B'), ('D6_mf', 'top D')]),
 'CELLOS': many(CE, [('susvib/susvib_C1_v1_1', 'low C soft'), ('susvib/susvib_C1_v3_1', 'low C loud'), ('susvib/susvib_G1_v1_1', 'G'), ('susvib/susvib_D2_v3_1', 'D loud'), ('susvib/susvib_A2_v1_1', 'A'), ('susvib/susvib_E3_v1_1', 'E'), ('trem/trem_C1_v2_1', 'low C trembling'), ('trem/trem_G1_v1_1', 'G trembling'), ('trem/trem_D2_v1_1', 'D trembling'), ('trem/trem_A2_v1_1', 'A trembling'), ('trem/trem_D4_v1_1', 'high D trembling')]),
 'VIOLAS': many('Strings/Viola Section/trem/Violas_trem_', [('C2_v1_rr1', 'C trembling'), ('G2_v1_rr1', 'G trembling'), ('D3_v1_rr1', 'D trembling'), ('A3_v1_rr1', 'A trembling'), ('E4_v2_rr1', 'E trembling loud'), ('D5_v1_rr1', 'high D trembling')]) + many('Strings/Violin Section/susVib/VlnEns_susVib_', [('G2_v1', 'violins, G'), ('D3_v1', 'violins, D'), ('A3_v1', 'violins, A'), ('E4_v1', 'violins, E'), ('D5_v1', 'violins, high D')]),
 'FLUTE': many('Woodwinds/Flute/', [('susNV/LDFlute_susNV_C3_v1_1', 'low C'), ('susNV/LDFlute_susNV_E3_v3_1', 'E loud'), ('susNV/LDFlute_susNV_A3_v1_1', 'A'), ('susNV/LDFlute_susNV_E4_v1_1', 'high E'), ('susNV/LDFlute_susNV_A4_v1_1', 'high A'), ('susNV/LDFlute_susNV_E5_v1_1', 'top E'), ('stac/LDFlute_stac_C4_v1_rr1', 'C tongued')]),
 'BASSOON': many('Woodwinds/Bassoon/sus/PSBassoon_', [('A#0_v1_1', 'low B flat soft'), ('A#0_v2_1', 'low B flat loud'), ('F1_v1_1', 'F'), ('A#1_v2_1', 'B flat loud'), ('C2_v1_1', 'C'), ('G2_v1_1', 'G'), ('C3_v1_1', 'high C'), ('D#3_v1_1', 'high E flat'), ('G#3_v1_1', 'high A flat')]),
 'CLARINET': many('Woodwinds/Clarinet/susLong/DCClar_susLong_', [('D2_v1_rr1_sum', 'low D soft'), ('D2_v3_rr1_sum', 'low D loud'), ('F2_v1_rr1_sum', 'F'), ('A#2_v2_rr1_sum', 'B flat'), ('D3_v1_rr1_sum', 'D'), ('F3_v1_rr1_sum', 'high F'), ('A#3_v1_rr1_sum', 'high B flat'), ('D4_v2_rr1_sum', 'high D'), ('F4_v1_rr1_sum', 'top F')]),
 'BRASS': many('Brass/', [('Tuba/sus/Tuba3_sus_F0_v1_rr1_Mid', 'tuba, low F'), ('Tuba/sus/Tuba3_sus_A#0_v2_rr1_Mid', 'tuba, low B flat'), ('Tuba/sus/Tuba3_sus_F1_v1_rr1_Mid', 'tuba, F'), ('Tuba/sus/Tuba3_sus_D2_v1_rr1_Mid', 'tuba, D'), ('F Horn/mute/MOHorn_mute_F2_v1_1', 'muted horn, F'), ('F Horn/mute/MOHorn_mute_A#1_v2_1', 'muted horn, B flat'), ('F Horn/mute/MOHorn_mute_C3_v1_1', 'muted horn, C'), ('F Horn/mute/MOHorn_mute_D4_v1_1', 'muted horn, high D'), ('OldTrombone/Sustain/Trombone_Sustain_A#1_v1_1', 'trombone, B flat soft'), ('OldTrombone/Sustain/Trombone_Sustain_C3_v4_1', 'trombone, C loud')]),
 'ORGAN': many('Keys/Organ/Quiet/NT5_', [('PedalQuiet_064_rr1', 'pedal'), ('PedalQuiet_073_rr1', 'pedal higher'), ('PedalQuiet_085_rr1', 'pedal high'), ('Man3Quiet_122_rr1', 'low pipe'), ('Man3Quiet_131_rr1', 'pipe'), ('Man3Quiet_143_rr1', 'middle pipe'), ('Man3Quiet_155_rr1', 'high pipe'), ('Man3Quiet_170_rr1', 'small pipe')]) + many('Keys/Organ/Loud/Rode_', [('Pedal_01', 'open pedal'), ('Man3Open_13', 'open pipe')]),
 'SKINS': many(P, [('bassdrum_rub1_v1', 'skin rubbed'), ('bassdrum_rub2_v1', 'skin rubbed long'), ('bassdrum_rub3_v1', 'skin rubbed hard'), ('bassdrum_rub4_v1', 'skin rubbed slowly'), ('BDrumNewhit_v2_rr1_Sum', 'bass drum soft'), ('BDrumNewhit_v5_rr1_Sum', 'bass drum'), ('Tumba-HitN_v2_rr1_Sum', 'tumba'), ('Conga-HitN_v1_rr1_Sum', 'conga'), ('Quinto-HitN_v2_rr1_Sum', 'quinto'), ('Snare2-taps_v1_rr1_Sum', 'snare tapped')]) + many(M, [('timp_snare_pp', 'timpani on a snare')]),
 'GLASS': many(M, [('glass_break', 'glass broken'), ('glass_break3', 'glass broken again'), ('glass_break5', 'splinters'), ('glass_break7', 'glass falling'), ('bubbles', 'bubbles'), ('bubbles2', 'bubbles again'), ('ambience1', 'a room')]) + many(P, [('Triangle3-Hit_v2_rr1_Sum', 'triangle'), ('Triangle6-Roll_v2_rr1_Sum', 'triangle rolled'), ('BellTree_Stroke1_v1_Sum', 'bell tree'), ('BellTree_Stroke3_v1_Sum', 'bell tree slow')]),
 'CHAINS': many(M, [('chain_grind', 'chain dragged'), ('chain_loop', 'chain'), ('brick_scrape', 'brick scraped'), ('brick_scrape2', 'brick scraped again'), ('metal_hit1', 'metal'), ('metal_hit5', 'metal, low'), ('metal_hit9', 'metal, dull'), ('metal_hit13', 'metal, long'), ('cymb_gong', 'cymbal on a gong'), ('cymbgong_weird', 'gong, bent over')]) + many(P, [('Anvil_Hit1_v2_Sum', 'anvil'), ('BrakeDrum1_Hammer_v2_Sum', 'brake drum')]),
 'WOOD': many(V + 'varWood/', [('guiro_superlong', 'guiro, very long'), ('guiro_long', 'guiro'), ('ratchet1', 'ratchet'), ('vibraslap1', 'vibraslap'), ('wood_click_f', 'wood'), ('wood_click3', 'wood, high'), ('claves_mf', 'claves'), ('maraca_shake', 'maraca'), ('slapstick_quiet1', 'slapstick')]) + many(P, [('LogDrumLo_MedM_v2_rr1_Sum', 'log drum, low'), ('LogDrumHi_MedM_v2_rr1_Sum', 'log drum, high')]),
}
def info(path):
    out = subprocess.run(['ffprobe', '-v', 'error', '-show_entries', 'format=duration', '-of', 'csv=p=0', path], capture_output=True, text=True)
    return float(out.stdout.strip() or 0)
def peak_of(path):
    for l in subprocess.run(['ffmpeg', '-hide_banner', '-i', path, '-af', 'volumedetect', '-f', 'null', '-'], capture_output=True, text=True).stderr.splitlines():
        if 'max_volume' in l: return float(l.split('max_volume:')[1].split()[0])
    return -99.0
def one(job):
    where, file, name = job; path = os.path.join(LIB, file)
    if not os.path.isfile(path): return (where, name, None, file)
    with tempfile.TemporaryDirectory() as t:
        clean = f'{t}/a.wav'; peak = peak_of(path)   # (levelled before it is trimmed: some are recorded very softly)
        subprocess.run(['ffmpeg', '-v', 'error', '-y', '-i', path, '-af', f'volume={-peak}dB,silenceremove=start_periods=1:start_threshold=-45dB:start_silence=0.01,atrim=0:9', '-ar', '48000', '-ac', '2', '-c:a', 'pcm_f32le', clean], check=True)
        long = info(clean); peak = peak_of(clean)
        if long < .08: return (where, name, None, f'{file}: {long:.2f} s left')
        fade = min(1.5, long * .3) if long > 8.9 else .03
        subprocess.run(['ffmpeg', '-v', 'error', '-y', '-i', clean, '-af', f'volume={-1.5 - peak}dB,afade=t=out:st={max(0, long - fade)}:d={fade}', '-c:a', 'libopus', '-b:a', '96k', '-map_metadata', '-1', '-fflags', '+bitexact', '-f', 'webm', f'{t}/a.webm'], check=True)
        return (where, name, open(f'{t}/a.webm', 'rb').read(), long)
jobs = [(s, f, n) for s, l in SETS.items() for f, n in l]
with ThreadPoolExecutor(6) as pool: done = list(pool.map(one, jobs))
gone = [d[3] for d in done if d[2] is None]
if gone: sys.exit('not there, or empty:\n' + '\n'.join(gone))
os.makedirs(f'{ROOT}/assets/seance', exist_ok=True)
with open(f'{ROOT}/assets/seance/sounds.bin', 'wb') as o:
    o.write(f'SEANCE1 {len(done)}\n'.encode()); [o.write(f'{s}|{n}|{len(b)}|{t:.2f}\n'.encode()) for s, n, b, t in done]; o.write(b'\n'); [o.write(b) for _, _, b, _ in done]
print(len(done), 'sounds,', len(SETS), 'sets,', round(sum(d[3] for d in done)), 's,', os.path.getsize(f'{ROOT}/assets/seance/sounds.bin'), 'bytes')
