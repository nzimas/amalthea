from lib import *
# THE GROUP IS THE WAVE: the bodies' places round the ring, read at a fixed pitch. harmonic m = moment m of the group
T=44; plan=[(0,0,0),(9,1,2.5),(18,2,4),(27,3,5),(36,1,1.2)]
_,H=group([.40,.405,.41,.42,.425,.43],T,plan,8)
CR=500; n=T*SR; tt=np.arange(n)/SR; M=np.arange(1,25); b=np.zeros((2,n)); ct=np.arange(len(H))/CR
Z=np.exp(1j*P*(H-.415*ct[:,None])); L=175; w=np.hanning(L); w/=w.sum()
A=np.stack([np.convolve(np.pad((Z**m).mean(1),(L//2,L-1-L//2),'edge'),w,'valid') for m in M])
B=A*(M**-.35*np.exp(-M/11))[:,None]; B[0]+=.10; B/=np.sqrt((abs(B)**2).sum(0))**.8
fr=np.arange(0,len(ct),CR); u=ct%1; u=np.clip((u-.3)/.7,0,1); j=np.minimum(ct.astype(int),len(fr)-1); j2=np.minimum(j+1,len(fr)-1); B=B[:,fr[j]]*(1-u)+B[:,fr[j2]]*u
chords=[[38,50,57,60,65],[36,48,55,64,67],[41,53,57,60,67],[34,50,53,62,65]]; step=T/4
for v in range(5):
    for c,ch in enumerate(chords):
        s,e=c*step,(c+1)*step; up=(tt-s+.9)/1.8 if c else (tt+.01)/1.5
        g=np.sin(np.clip(up,0,1)*math.pi/2)*np.sin(np.clip((e+.9-tt)/1.8,0,1)*math.pi/2)
        ix=np.nonzero(g>0)[0]; ix=slice(ix[0],ix[-1]+1); x=tt[ix]; f=hz(ch[v])
        for k,m in enumerate(M):
            if f*m>13000: break
            re_=np.interp(x,ct,B[k].real); im=np.interp(x,ct,B[k].imag)
            for side in (0,1):
                o=P*m*(f*x+.05*side*(1+v*.3)); b[side,ix]+=(re_*np.sin(o)+im*np.cos(o))*g[ix]*[.8,.6,.5,.45,.38][v]
save('2 the group is the wave',b,T,[(0,'free'),(9,'together'),(18,'two camps'),(27,'three camps'),(36,'loose')])
