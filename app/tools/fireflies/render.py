import numpy as np, math, sys, wave, json
SR=48000; CR=1000; P=2*math.pi
OUT=sys.argv[1]
def midi(n): return 440*2**((n-69)/12)
# ---------- coupled fireflies. theta in turns; a voice fires each time mult*theta crosses an integer
def pulses(rates,mults,T,pull,seed):
    r=np.random.default_rng(seed); n=len(rates); th=r.random(n); w=np.array(rates); m=np.array(mults)
    ev=[[] for _ in rates]; R=[]
    for k in range(int(T*CR)):
        t=k/CR; z=np.exp(1j*P*th); R.append(abs(z.mean()))
        d=w+pull(t,th,z)/P; nt=th+np.maximum(d,.15*w)/CR
        for i in np.nonzero(np.floor(nt*m)>np.floor(th*m))[0]:
            a=(math.floor(nt[i]*m[i])-th[i]*m[i])/((nt[i]-th[i])*m[i]); ev[i].append(t+a/CR)
        th=nt
    return ev,np.array(R)
def allpull(K):
    def f(t,th,z):
        q=z.mean(); return K(t)*np.imag(q*np.conj(z))
    return f
# ---------- one train. Pitch fixed inside a layer; a new pitch is a new layer that fades in on a beat
def grain(f,cyc,kind,frac):
    L=cyc/f; n=int(L*SR)+2; t=(np.arange(n)-frac)/SR; x=np.clip(t/L,0,1)
    if kind=='bell': w=np.sin(np.pi*x)**2
    elif kind=='pluck': w=np.minimum(x/.06,1)**2*np.exp(-5*x)*(1-x)
    else: w=np.sin(np.pi*x)
    return np.sin(P*f*t)*w*((t>=0)&(t<=L))
def train(buf,v,beats,T,opn,rng):
    # opn(t) 0 = tick .. 1 = steady tone
    N=int(T*CR); seq=v['notes']; hold=v.get('hold',10**9); xf=v.get('xf',.05)
    layers=[]; 
    for j,b in enumerate(beats):
        k=(j//hold)%len(seq)
        if not layers or layers[-1][0]!=k: layers.append([k,b])
    for li,(k,start) in enumerate(layers):
        end=layers[li+1][1] if li+1<len(layers) else T
        f0=midi(seq[k]); bs=[b for b in beats if start-1e-9<=b<end]
        env=0.; bright=0.; bi=0; t=start; form=1.; acc=1.
        nextb=bs[0]; grid=start; last=start; atk=0.
        while t<min(end+xf,T-.05):
            if bi<len(bs) and t>=bs[bi]-1e-9:
                o=opn(bs[bi]); 
                if env<.05: t=bs[bi]
                acc=v['amp']*10**(18*(1-o)**2*v.get('lift',0)/20)*(1 if rng.random()>v.get('ghost',0) else .25)
                form=v.get('formset',[1.])[int(rng.integers(len(v.get('formset',[1.]))))]
                target=1.; start_env=env; tb=bs[bi]; bi+=1; bright=1.
                D=(.35/f0)*(v.get('len',1.)*900*f0/110)**min(o/.75,1)     # one burst .. long
                floor=max(0,(o-.6)/.4)*.75; A=v.get('atk',.002)+.12*max(0,o-.5)*2
                lastacc=acc
            s=t-tb; a=min(1,(s+1e-4)/A) if start_env>.05 or v.get('atk',0)>.01 else 1.
            e=floor+(1-floor)*math.exp(-max(0,s)/D); env=start_env+(e-start_env)*a if a<1 else e
            br=math.exp(-s/(v.get('bdec',.5)*max(D,.02)))
            fade=1.
            if li and t-start<xf: fade*=math.sin(.5*math.pi*(t-start)/xf) if start_env>.05 or xf>.1 else 1
            if t>end: fade*=math.cos(.5*math.pi*min(1,(t-end)/xf))
            g=env*fade*acc
            if g>.002:
                pos=t*SR; i0=int(pos); fr=pos-i0
                for (mode,x,amp,cyc,kind,sp) in v['forms']:
                    f=x*f0 if mode=='r' else x*form
                    hi=mode=='h'; amp=amp*(1.8+min(1.6,max(0,f-1000)/2500)) if hi else amp
                    y=grain(f,cyc,kind,fr)*g*amp*((.25+.75*br) if hi else 1)
                    p=min(max(v['pan']+sp,-1),1); q=(p+1)*math.pi/4
                    buf[0,i0:i0+len(y)]+=y*math.cos(q); buf[1,i0:i0+len(y)]+=y*math.sin(q)
            nt=t+1/f0
            quiet=env<.004 and s>A
            if quiet and bi<len(bs): nt=max(nt,bs[bi])
            elif bi<len(bs) and t<bs[bi]<nt and env<.05: nt=bs[bi]
            elif bi>=len(bs) and quiet: break
            t=nt
def save(name,buf,R=None,ev=None,T=0):
    x=buf-buf.mean(1,keepdims=True)
    n=int(.03*SR); fo=int(1.5*SR); x[:,-fo:]*=np.linspace(1,0,fo)**2
    rms=np.sqrt((x**2).mean()); x=x*(10**(-19/20)/rms); x=np.tanh(x*.9)/.9 if abs(x).max()>.85 else x
    pk=abs(x).max(); x*=min(1,.89/pk)
    w=wave.open(f"{OUT}/{name}.wav",'wb'); w.setnchannels(2); w.setsampwidth(2); w.setframerate(SR)
    w.writeframes((x.T*32767+np.random.default_rng(0).uniform(-.5,.5,x.T.shape)).round().astype('<i2').tobytes()); w.close()
    print(name,"%.0fs peak %.1f dB rms %.1f dB"%(x.shape[1]/SR,20*math.log10(abs(x).max()),20*math.log10(np.sqrt((x**2).mean()))),
      "R per 10 s:",[] if R is None else [round(float(R[i:i+10*CR].mean()),2) for i in range(0,len(R),10*CR)],
      "min gap in a voice ms",[] if ev is None else [int(1000*min(np.diff(e))) for e in ev if len(e)>1],flush=True)
    json.dump({'ev':ev,'R':None if R is None else R[::20].tolist()},open(f"{OUT}/{name}.json",'w'))
# ---------- the band: six bodies, each its own register, colour, place (D, F, A, C, E, G)
BAND=[
 dict(notes=[38,38,36,41],hold=16,amp=1.0,pan=0,len=.9,forms=[('r',1.,1.,1.,'bell',0),('r',2.,.6,2.,'bell',0),('h',420,.35,2,'pluck',0)],formset=[1,1.25,.8]),
 dict(notes=[57,60,57,55],hold=12,amp=.55,pan=-.55,len=.5,forms=[('r',1.,.6,1.,'bell',0),('h',900,.7,4,'pluck',0),('h',2400,.25,5,'pluck',.1)],formset=[1,1.5,.75]),
 dict(notes=[65,64,69],hold=10,amp=.5,pan=.5,len=.6,forms=[('r',1.,.7,1.5,'bell',0),('h',1500,.55,6,'pluck',0)],formset=[1,1.33,2]),
 dict(notes=[74,76,72,79],hold=14,amp=.4,pan=-.25,len=.8,forms=[('r',1.,.8,2,'bell',0),('r',2.76,.45,7,'pluck',.2),('h',5200,.2,9,'pluck',-.2)],formset=[1,.8]),
 dict(notes=[50,53,48],hold=12,amp=.6,pan=.3,len=.4,forms=[('r',1.,.7,1.,'bell',0),('h',640,.8,3,'pluck',0),('h',1150,.5,4,'pluck',0)],formset=[1,1.2,1.5]),
 dict(notes=[84,81,86],hold=16,amp=.26,pan=.75,len=.7,forms=[('r',1.,.8,3,'bell',0),('r',1.51,.4,8,'pluck',-.2),('h',7000,.25,10,'pluck',0)],formset=[1,1.2]),
]
RATES=[1.80,1.88,1.95,2.03,2.11,2.20]; MULT=[.5,1,1,.5,1.5,1]
def band(name,T,pull,opn,seed=5,rates=RATES,mult=MULT,voices=BAND):
    ev,R=pulses(rates,mult,T,pull,seed); buf=np.zeros((2,int(T*SR)+SR)); rng=np.random.default_rng(seed)
    for i,(v,e) in enumerate(zip(voices,ev)): train(buf,v,e,T,opn if not isinstance(opn,list) else opn[i],rng)
    save(name,buf[:,:int(T*SR)],R,ev)
def steps(*s):
    def f(t):
        v=s[0][1]
        for a,b in s:
            if t>=a: v=b
        return v
    return f
short=[lambda t,o=o:o for o in (.44,.28,.31,.40,.24,.34)]
W=sys.argv[2:]
if '1' in W: band('1 free',44,allpull(lambda t:0),short)
if '2' in W: band('2 pulling',75,allpull(steps((0,0),(12,1.35),(30,1.9),(45,3.6),(60,-2.2))),short)
if '3' in W: band('3 breathing',84,allpull(lambda t: 3.2 if (t%28)>=13 else 0),short,seed=9)
if '4' in W:
    # camp A (0,1,4->idx 0,3,4) holds tight; camp B leans on A but is too fast to stay
    A=np.array([0,1,3]); B=np.array([2,4,5])
    def f(t,th,z):
        za=z[A].mean(); zb=z[B].mean(); d=np.zeros(6)
        d[A]=5*np.imag(za*np.conj(z[A])); d[B]=1.6*np.imag(zb*np.conj(z[B]))+.62*np.imag(za*np.conj(z[B])); return d
    band('4 two camps',64,f,short,seed=3,rates=[1.7,1.72,1.8,1.69,1.83,1.86],mult=[1,1,1.5,2,1.5,.75])
if '5' in W:
    def o(t): return .02+.98*(np.clip((t-8)/30,0,1) if t<52 else np.clip(1-(t-52)/12,0,1))
    V=[dict(v) for v in BAND]
    for v in V: v['hold']=v['hold']//2; v['xf']=.12; v['lift']=1
    band('5 tick to tone',72,allpull(lambda t:1.5+1.2*math.sin(P*t/23)),o,seed=11,rates=[r*.75 for r in RATES],mult=[.5,1,1,.5,1.5,1],voices=V)
if '6' in W:
    CH=[[38,45,36,43],[50,52,48,50],[57,55,60,59],[60,62,64,62],[65,67,67,69],[69,71,72,74],[76,74,76,79],[81,83,79,86]]
    V=[]
    for i,c in enumerate(CH):
        for s,dt in ((-1,-.045),(1,.05)):
            V.append(dict(notes=[n+dt for n in c],hold=3,amp=.75/(1+.22*i),pan=s*(.25+.09*i),atk=1.1,xf=2.2,len=30,bdec=.12,ghost=0,
              forms=[('r',1.,1.,2.,'bell',0),('r',2.,.45,3.,'bell',.15*s),('h',520+90*i,.4,3.,'bell',-.2*s),('h',1500+170*i,.16,6.,'bell',.2*s),('h',3600,.05,10,'bell',0)],
              formset=[1,1.22,.84,1.5]))
    rs=[.115+.007*((i*7)%16)/2 for i in range(16)]
    band('6 pad',88,allpull(lambda t:.22+.2*math.sin(P*t/60)),lambda t:.88,seed=21,rates=rs,mult=[1]*16,voices=V)
