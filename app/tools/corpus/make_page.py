"""A page to listen to corpus_lab's creatures beside their parents: one HTML file, sounds inside, nothing sent anywhere.
   python3 make_page.py <corpus_lab's folder> <samples> <page.html>      (needs ffmpeg)"""
import base64, html, json, subprocess, sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
made, samples, page = map(Path, sys.argv[1:4])   # modes: play modes' examples, beside list.tsv, if there are any
rows = [l.rstrip('\n').split('\t') for l in open(made / 'list.tsv')]
def sound(p):
    return base64.b64encode(subprocess.run(['ffmpeg', '-v', 'error', '-i', str(p), '-c:a', 'aac', '-b:a', '160k', '-f', 'adts', '-'], capture_output=True, check=True).stdout).decode()
modes = sorted((made / 'modes').glob('*.wav')) if (made / 'modes').is_dir() else []
names = sorted({q for r in rows for q in r[5:] if q != '-'})
with ThreadPoolExecutor(6) as pool:
    clips = dict(zip([r[0] for r in rows] + names + [m.stem for m in modes], pool.map(sound, [made / f'{r[0]}.wav' for r in rows] + [made / 'parents' / f'{n}.wav' for n in names] + modes)))
def title(n):
    for s in samples.rglob(n + '.txt'):
        for l in open(s, errors='replace'):
            if l.startswith('title='): return l[6:].strip()
    return ''
def card(r):
    roles = {'GRAFT': ['ATTACK', 'BODY', 'NOISE'], 'BODY': ['EXCITER', 'BODY'], 'GESTURE': ['LEADER'] + ['PIECE'] * 6, 'SPLICE': ['CUT'] * 7}[r[1]]
    parents = ''.join(f'<button data-s="{q}" title="{html.escape(title(q))}"><i>{role}</i>{html.escape(q.split()[0])}</button>' for role, q in zip(roles, r[5:]) if q != '-')
    return f'<section><button class="big {r[1].lower()}" data-s="{r[0]}"><b>{int(r[0])}</b><span>{r[2]}</span></button><div>{parents}</div></section>'
body = ''
for method in dict.fromkeys(r[1] for r in rows):
    for cur, label in (('0', 'CURATION OFF'), ('1', 'CURATION ON')):
        body += f'<h2 class="{method.lower()}">{method}<em>{label}</em></h2><main>' + ''.join(card(r) for r in rows if r[1] == method and r[3] == cur) + '</main>'
for name in dict.fromkeys(m.stem.split('-')[0] for m in modes):
    body += f'<h2 class="mode">{name}<em>PLAY MODE</em></h2><main>' + ''.join(f'<section><button class="big mode" data-s="{m.stem}"><b>{m.stem.split("-")[1]}</b><span>{name}</span></button></section>' for m in modes if m.stem.startswith(name)) + '</main>'
page.write_text('''<!doctype html><meta charset="utf-8"><meta name="viewport" content="width=device-width"><title>CORPUS</title><style>
*{box-sizing:border-box}body{background:#000;color:#fff;font:600 17px system-ui,sans-serif;max-width:1000px;margin:0 auto;padding:24px}h1{font-size:46px;margin:0 0 8px}
h2{font-size:26px;margin:34px 0 12px}h2 em{font-style:normal;color:#999;margin-left:14px;font-size:18px}.graft{--c:#ffb000}.body{--c:#35c9ff}.gesture{--c:#7ee35c}.splice{--c:#ff5d7a}.mode{--c:#c79bff}h2{color:var(--c)}h2 em{font-weight:500}
main{display:grid;grid-template-columns:repeat(auto-fit,minmax(280px,1fr));gap:14px}section{background:#141414;border-radius:6px;padding:12px}
button{font:inherit;color:#fff;background:#262626;border:3px solid transparent;border-radius:6px;cursor:pointer}.big{width:100%;height:110px;display:flex;align-items:center;gap:18px;padding:0 20px;font-size:26px}
.big b{font-size:58px;color:var(--c)}section div{display:flex;flex-wrap:wrap;gap:8px;margin-top:10px}section div button{flex:1;padding:10px 4px;font-size:16px}i{display:block;font-style:normal;font-size:12px;color:#aaa}
button.on{border-color:#fff;background:#444}button:focus-visible{outline:3px solid #fff}</style><h1>CORPUS</h1>''' + body + '<script>const S=' + json.dumps(clips) + ''';
let a=new Audio,on=null;const stop=()=>{a.pause();if(on)on.classList.remove("on");on=null};a.onended=stop;
document.querySelectorAll("button").forEach(b=>b.onclick=()=>{const same=on===b;stop();if(same)return;a.src="data:audio/aac;base64,"+S[b.dataset.s];a.play();on=b;b.classList.add("on")})</script>''')
