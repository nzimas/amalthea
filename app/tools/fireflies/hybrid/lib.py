import numpy as np, math, wave, subprocess, re, json
SR=48000; P=2*math.pi; OUT='/private/tmp/claude-501/s/671634448487/scratchpad/hybrids/out'
def hz(n): return 440*2**((n-69)/12)
def group(rates,T,plan,seed,CR=500):
    """coupled pulses. plan = [(start, camps, pull)]; camps 0 = free, 1 = together, 2 / 3 = evenly placed camps.
    returns hits [(t, body, phases in turns)], and all phases (frames, bodies)"""
    r=np.random.default_rng(seed); w=np.array(rates); th=r.random(len(w)); H=np.empty((int(T*CR),len(w))); hits=[]
    for k in range(len(H)):
        t=k/CR; c,K=[(c,K) for s,c,K in plan if t>=s][-1]; H[k]=th; z=np.exp(1j*P*th); d=0*th
        if c: d=K*np.imag((z**c).mean()*np.conj(z**c))/c
        for j in range(1,c): d-=1.2*K*np.imag((z**j).mean()*np.conj(z**j))/j
        nt=th+np.clip(w+d/P,.45*w,1.8*w)/CR
        for i in np.nonzero(np.floor(nt)>np.floor(th))[0]:
            hits.append((t+(math.floor(th[i])+1-th[i])/(nt[i]-th[i])/CR,int(i),th.copy()))
        th=nt
    return sorted(hits,key=lambda h:h[0]),H
def moment(th,m): return np.exp(1j*P*np.outer(m,th)).mean(1)
def put(b,t,y,pan=0.):
    i=int(t*SR); q=(pan+1)*math.pi/4; y=y*np.array([[math.cos(q)],[math.sin(q)]])*1.414
    if i<b.shape[1]:
        y=y[:,:b.shape[1]-i]; b[:,i:i+y.shape[1]]+=y
def partials(f,a,dec,D,atk=.003,seed=0,wid=.5):
    """sum of decaying sines, each partial a little to one side: stereo"""
    f=np.asarray(f,float); a=np.asarray(a,float); dec=np.broadcast_to(dec,f.shape)
    ok=(f<15000)&(f>25)&(a>1e-4*a.max()); f,a,dec=f[ok],a[ok],dec[ok]
    n=int(D*SR); t=np.arange(n)/SR; r=np.random.default_rng(seed); ph=r.random(len(f))*P
    y=np.zeros((2,n)); pn=(1+wid*r.uniform(-1,1,len(f)))*math.pi/4
    for F,A,d,p,q in zip(f,a,dec,ph,pn):
        s=A*np.sin(P*F*t+p)*np.exp(-t/d); y[0]+=s*math.cos(q); y[1]+=s*math.sin(q)
    y*=np.sin(np.minimum(t/atk,1)*math.pi/2)**2; k=min(n,int(.03*SR)); y[:,-k:]*=np.linspace(1,0,k)
    return y
def at(t,seq,every): return seq[int(t/every)%len(seq)]
def lufs(p):
    e=subprocess.run(['ffmpeg','-hide_banner','-nostats','-i',p,'-af','ebur128','-f','null','-'],capture_output=True,text=True).stderr
    return float(re.findall(r'I:\s+(-?[\d.]+) LUFS',e)[-1])
def write(p,x):
    w=wave.open(p,'wb'); w.setnchannels(2); w.setsampwidth(2); w.setframerate(SR)
    d=np.random.default_rng(0).uniform(-.5,.5,x.T.shape)
    w.writeframes((x.T*32767+d).round().clip(-32767,32767).astype('<i2').tobytes()); w.close()
def save(name,b,T,states,hits=None):
    n=int(T*SR); x=b[:,:n]-b[:,:n].mean(1,keepdims=True); k=int(1.2*SR); x[:,-k:]*=np.linspace(1,0,k)**2
    x/=abs(x).max(); p=f'{OUT}/{name}.wav'
    for _ in range(3):
        write(p,x); x=x*10**((-20-lufs(p))/20); ov=abs(x)>.6
        x=np.where(ov,np.sign(x)*(.6+.28*np.tanh((abs(x)-.6)/.28)),x)
    write(p,x); json.dump({'states':states,'hits':[(h[0],h[1]) for h in hits or []]},open(p[:-4]+'.json','w'))
    print(name,'%.0f s, %.1f LUFS, peak %.1f dB'%(T,lufs(p),20*math.log10(abs(x).max())),flush=True)
