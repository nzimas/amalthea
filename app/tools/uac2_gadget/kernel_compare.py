"""Is a module built for one vendor kernel safe on another? Reads both images (a raw arm64 Image, or an Android
boot.img, either one gzipped), takes their symbol tables and compares every function, addresses aside.

  python3 -I kernel_compare.py KNOWN_IMAGE OTHER_IMAGE MODULE.ko

"changed imports []" and the same configuration: the module fits. (A function listed as changed elsewhere is often only
an address split differently; look at it before believing it.)
"""
import gzip,struct,sys,zlib,re,pickle
def image(path):
    d=gzip.open(path).read() if path.endswith('.gz') else open(path,'rb').read()
    if d[:8]==b'ANDROID!':
        ksz,ka,rsz,ra,ssz,sa,ta,pg=struct.unpack('<8I',d[8:40]); print('android boot: kernel',ksz,'page',pg); d=d[pg:pg+ksz]
    if d[:2]==b'\x1f\x8b': d=zlib.decompressobj(31).decompress(d)
    print('image',len(d),'magic',d[56:60]); m=re.search(rb'Linux version [^\n]*',d); print(m.group()[:150]); return d
def config(d):
    i=d.find(b'IKCFG_ST'); return zlib.decompressobj(31).decompress(d[i+8:]) if i>0 else b''
def kallsyms(d):
    tok=b''.join(bytes([c])+b'\0' for c in range(ord('0'),ord('9')+1)); pos=-1; best=None
    for m in re.finditer(re.escape(tok),d):
        p=m.start(); # walk back 48 tokens
        q=p; n=0
        while n<48:
            e=d.rfind(b'\0',0,q-1); q=e+1; n+=1
            if p-q>2000: break
        # alignment
        for tt in range(q-0,q+1):
            t=[];x=tt
            for k in range(256):
                e=d.index(b'\0',x); t.append(d[x:e]); x=e+1
            idx=(x+7)&~7
            # token_index: u16[256], first 0
            for cand in range(x,x+300):
                v=struct.unpack_from('<256H',d,cand)
                if v[0]==0 and v[1]==len(t[0])+1 and all(v[i+1]-v[i]==len(t[i])+1 for i in range(255)): best=(tt,t)
        if best: break
    tt,t=best
    # markers: before the token table, u64 ascending starting 0; find num_syms by walking names
    # search backwards for num_syms: u64 N, followed (aligned 256?) by names
    for p in range((tt-8)&~7,0,-8):
        N=struct.unpack_from('<Q',d,p)[0]
        if not 20000<N<200000: continue
        base=struct.unpack_from('<Q',d,p-8)[0]; 
        for al in (8,16,64,256):
            q=(p+8+al-1)&~(al-1); x=q;ok=True;names=[]
            for k in range(N):
                L=d[x]
                if L==0 or x+L+1>tt: ok=False;break
                names.append((x+1,L)); x+=L+1
            if ok and tt-x<8*(N//256+4)+600: 
                off=None
                for z in range(p-8 if base>>40==0xffffff else p,0,-8):
                    if z<p-8-4*N-600: break
                for back in (8,16,64,256):
                    for z in range(0,600,8):
                        o=p-8-z-4*N
                        v=struct.unpack_from('<%di'%N,d,o)
                        rb=[struct.unpack_from('<Q',d,p-8-w)[0] for w in range(0,600,8) if struct.unpack_from('<Q',d,p-8-w)[0]>>32==0xffffff80]
                        u=struct.unpack_from('<%dI'%N,d,o)
                        if rb and all(u[i]<=u[i+1] for i in range(N-1)):
                            return [(rb[0]+u[i],b''.join(t[c] for c in d[a:a+L]).decode()) for i,(a,L) in enumerate(names)],rb[0]
    raise SystemExit('no kallsyms')

import subprocess
K=[]
for p in sys.argv[1:3]:
    d=image(p); s,b=kallsyms(d); K.append((d,s,b,config(d).replace(b'\r',b'').split(b'\n')))
print('configuration differs in',sorted(set(K[0][3])^set(K[1][3])))
A,B=K[0][:3],K[1][:3]
def funcs(K):
    d,s,b=K; s=sorted(s,key=lambda x:x[0]); out={}; ad=sorted({a for a,n in s})
    nx=dict(zip(ad,ad[1:]+[ad[-1]+4]))
    for a,n in s:
        if n[0] in 'tTwW' : out.setdefault(n[1:],[]).append((a,nx[a]-a))
    return out
fa,fb=funcs(A),funcs(B)
def norm(K,f):
    d,_,b=K; a,n=f; o=a-b; w=struct.unpack('<%dI'%(n//4),d[o:o+n//4*4]); page=set(); out=[]
    for x in w:
        rn=(x>>5)&31; rd=x&31
        if x&0x7c000000==0x14000000: y=x&0xfc000000            # b, bl
        elif x&0x9f000000 in(0x90000000,0x10000000): y=x&0x9f00001f; page.add(rd)  # adrp, adr
        elif x&0xff000010==0x54000000: y=x                      # local branch
        elif x&0xffc00000==0x91000000 and rn in page: y=x&~(0xfff<<10)   # add :lo12:
        elif x&0x3b000000==0x39000000 and rn in page: y=x&~(0xfff<<10)   # ldr/str :lo12:
        else: y=x
        out.append(y)
    while out and out[-1] in(0,0xd503201f): out.pop()
    return out
def same(n):
    if n not in fa or n not in fb: return None
    x=[norm(A,f) for f in fa[n]]; y=[norm(B,f) for f in fb[n]]
    return x==y
ko=sys.argv[3]
u=[l.split()[-1] for l in subprocess.run(['nm','-u',ko],capture_output=True,text=True).stdout.splitlines() if l.strip()]
print('imports',len(u),'missing',[n for n in u if not any(n==x[1][1:] for x in B[1])])
print('data imports',[n for n in u if n not in fb])
print('changed imports',[n for n in u if same(n) is False])
common=[n for n in fa if n in fb]; ch=[n for n in common if same(n) is False]
print('functions',len(common),'changed',len(ch)); print(sorted(ch)[:150])
print('only 804',sorted(set(fa)-set(fb))[:40]); print('only 913',sorted(set(fb)-set(fa))[:40])
