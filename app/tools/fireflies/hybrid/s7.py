from lib import *
# THE UNITED ENGINE. one function, five draws. Only the numbers change.
M=np.arange(1,33); F=np.geomspace(80,13000,28); lF=np.log(F)
OBJ=dict(string=M*1.,glass=M**1.62,plate=1+.83*(M-1)**1.18,
 bell=np.array([1,2,2.4,3,4,5.04,6,6.72,8,9.6,10.7,12,13.4,16,17.1,19.2,20,21.6,24,25.3,27,28.8,30,32,33.9,36,38,40,43,45,48,50]))
G=lambda *p:np.log(sum(a*np.exp(-(np.log2(F/f)/w)**2) for f,a,w in p)+.004)
COL=[G((700,1,.35),(1150,.8,.3),(2600,.25,.3)),G((300,1,.35),(2300,.5,.25)),G((2800,.7,.9),(7000,.9,.9)),G((180,1,.9),(420,.35,.6)),G((450,1,.4),(850,.7,.3)),G((900,.6,1.8),(4000,.5,1.4))]
D=[ # start, camps, pull, object, atk, dec, place, memory, share, fuse, noise, tilt, octave, chord
 dict(t=0,c=0,K=0,obj='string',atk=.002,dec=.17,place=.2,mem=0,share=0,fuse=0,noise=0,oct=0,name='free: dry, spoken'),
 dict(t=9,c=2,K=7,obj='bell',atk=.002,dec=1.3,place=1,mem=.2,share=.2,fuse=.25,noise=0,oct=0,name='two camps: hollow bells'),
 dict(t=18,c=1,K=7,obj='string',atk=.7,dec=1.9,place=.35,mem=.85,share=1,fuse=0,noise=0,oct=-1,name='together: long pad'),
 dict(t=27,c=0,K=0,obj='plate',atk=.02,dec=.35,place=.3,mem=0,share=.3,fuse=0,noise=1,oct=-1,name='scattered: breath, rubble'),
 dict(t=36,c=3,K=7,obj='glass',atk=.004,dec=2.4,place=1,mem=.3,share=.6,fuse=.35,noise=0,oct=1,name='three camps: glass')]
T=45; hits,_=group([.86,.90,.94,.98,1.02,1.06],T,[(d['t'],d['c'],d['K']) for d in D],7)
b=np.zeros((2,(T+6)*SR)); r=np.random.default_rng(2); own=[c.copy() for c in COL]; g=[c.copy() for c in COL]; ring=np.zeros(32,complex); last=[]; cost=[]
chords=[[38,57,65,50,60,69],[36,55,64,52,60,67],[34,53,62,50,57,69]]; PAN=[0,-.5,.5,-.8,.8,.2]
for t,i,th in hits:
    d=[d for d in D if d['t']<=t][-1]; z=moment(th-th[i],M); R=abs(moment(th,[1])[0])
    ring=ring*d['mem']+moment(th-t*.96,M)*(1-d['mem']); amp=(1-d['place'])+d['place']*(abs((1-d['mem'])*z+d['mem']*abs(ring))**1.2+.02)   # where they stand, and what the ring remembers
    near=[j for j in range(6) if j!=i and math.cos(P*(th[j]-th[i]))>.93]; src=own[i]
    if near and min(near)<i: src=(1-d['share'])*own[i]+d['share']*g[min(near)]                 # colour passes on
    g[i]+=.7*(src-g[i]); f0=hz(at(t,chords,9)[i]+12*d['oct']); f=f0*OBJ[d['obj']]
    a=amp*np.exp(np.interp(np.log(f),lF,g[i]))*M**-.2; a[f>12500]=0; a/=np.sqrt((a**2).sum())
    nz=d['noise']*max(0,1-R*1.1); dec=d['dec']*(f/f0)**-.3; L=min(4.5,d['dec']*4+d['atk'])
    y=partials(f,a*(1-nz),dec,L,atk=d['atk'],seed=i,wid=.7)
    if nz>.02:                                                                                 # disagreement is noise, in steps
        N=y.shape[1]; q=np.fft.rfftfreq(N,1/SR); S=np.zeros(len(q))
        for F_,A_ in zip(f,a):
            if A_>.01: s=max(3,F_*[.5,.22,.07][int(np.searchsorted([.35,.6],R))]); lo,hi=np.searchsorted(q,[F_-4*s,F_+4*s]); S[lo:hi]+=A_*np.exp(-((q[lo:hi]-F_)/s)**2/2)/math.sqrt(s)
        n=np.stack([np.fft.irfft(S*np.exp(1j*r.random(len(q))*P),N) for _ in(0,1)]); x=np.arange(N)/SR
        y=y+n/np.sqrt((n**2).mean())*nz*.6*np.minimum(x/d['atk'],1)*np.exp(-x/d['dec'])
    put(b,t,y*(1.6 if d['dec']<.1 else 1),PAN[i]); last=[q for q in last if t-q[0]<.045 and q[1]!=i]
    if d['fuse']:
        for t2,j,fb,ab in last:                                                                # two that land together make a third
            c=1-(t-t2)/.045; p=np.argsort(-a)[:5]; q=np.argsort(-ab)[:5]; fs=(f[p][:,None]+fb[q]).ravel(); am=(a[p][:,None]*ab[q]).ravel()
            if am.max()>0: put(b,t,partials(fs,am/np.sqrt((am**2).sum())*d['fuse']*c,1.8*c+.2,4,atk=.02,seed=i+j,wid=.9))
    last.append((t,i,f,a))
save('7 united engine',b,T,[(d['t'],d['name']) for d in D],hits)
