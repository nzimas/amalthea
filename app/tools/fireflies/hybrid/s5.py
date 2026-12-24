from lib import *
# ORDER: scattered = breath and rubble, agreeing = tone. each hit picks one of five steps, so no partial ever moves
T=42; plan=[(0,0,0),(10,1,.9),(20,1,1.5),(31,1,9)]
hits,_=group([.52,.56,.6,.65,.69,.74],T,plan,12)
b=np.zeros((2,(T+6)*SR)); r=np.random.default_rng(1); chords=[[38,45,50,57,62,65],[34,46,53,57,60,65],[31,43,50,58,62,69]]; lv=[]
D=3.6; N=int(D*SR); fr=np.fft.rfftfreq(N,1/SR); x=np.arange(N)/SR; k=np.arange(1,26)
for t,i,th in hits:
    R=abs(moment(th,[1])[0]); q=int(np.searchsorted([.35,.6,.8,.95],R)); lv.append((t,q)); f0=hz(at(t,chords,7)[i]); S=np.zeros(len(fr))
    f=f0*(k*1. if q>=3 else (k**1.31)*(1+.03*np.sin(k*12.9))); bw=[.5,.22,.07,.006,.0006][q]; top=[900,1500,2300,1300,9000][q]
    for m,F in zip(k,f):
        if F>12000: break
        s=max(F*bw,.25); lo,hi=np.searchsorted(fr,[F-4*s,F+4*s])
        S[lo:hi]+=np.exp(-((fr[lo:hi]-F)/s)**2/2)/math.sqrt(s)*m**(-.2 if q==4 else -.5)/(1+(F/top)**2)
    y=np.stack([np.fft.irfft(S*np.exp(1j*r.random(len(fr))*P),N) for _ in(0,1)])
    if q>=3: y=.75*y+.25*y[::-1]
    y/=np.sqrt((y**2).mean()); ak=[.004,.02,.12,.35,.01][q]; de=[.10,.28,.6,1.3,1.6][q]
    put(b,t,y*np.sin(np.minimum(x/ak,1)*math.pi/2)*np.exp(-np.maximum(0,x-ak)/de)*np.minimum(1,(D-x)/.2)*[.75,.6,.5,.42,.4][q])
save('5 order',b,T,[(0,'scattered'),(10,'leaning'),(20,'half agreed'),(31,'agreed')],hits)
print('  steps',[np.bincount([q for t,q in lv if a<=t<e],minlength=5).tolist() for a,e in((0,10),(10,20),(20,31),(31,42))])
