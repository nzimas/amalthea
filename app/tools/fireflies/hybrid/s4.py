from lib import *
# INHERITANCE: who agrees takes on the other's colour, hit by hit. genes: broad spectrum in 28 bands, noise, decay, attack, stretch
T=44; plan=[(0,0,0),(11,2,7),(22,1,7),(33,1,7)]
hits,_=group([.80,.84,.88,.92,.96,1.0],T,plan,6)
F=np.geomspace(90,13000,28); G=lambda *p:sum(a*np.exp(-(np.log2(F/f)/w)**2) for f,a,w in p)+.004
env=[G((700,1,.35),(1150,.8,.3),(2600,.25,.3)),G((300,1,.35),(2300,.5,.25),(3000,.35,.25)),G((2800,.7,.8),(7000,.9,.9),(500,.25,.5)),
     G((180,1,.8),(420,.35,.6)),G((900,.5,1.6),(4000,.5,1.6)),G((450,1,.3),(800,.7,.3))]
prop=[[.04,.55,.05,0],[.03,.7,.06,0],[0,1.6,.002,.075],[.05,.9,.03,0],[1.,.22,.004,0],[.05,.5,.08,0]]
own=[np.concatenate([np.log(e),p]) for e,p in zip(env,prop)]; g=[o.copy() for o in own]; b=np.zeros((2,(T+4)*SR)); sp=[]
chords=[[38,57,69,50,62,65],[36,55,67,48,64,60],[41,57,72,53,60,65],[34,53,70,50,62,65]]
r=np.random.default_rng(3); ORD=[1,4,3,5,0,2]; k=np.arange(1,46)
for t,i,th in hits:
    lead=[None,None,0,2][min(3,int(t//11))]; near=[j for j in range(6) if j!=i and math.cos(P*(th[j]-th[i]))>.93]
    src=own[i]
    if near and lead!=i:
        if lead in near: src=g[lead]
        elif lead is None:
            j=min(near,key=ORD.index)
            if ORD.index(j)<ORD.index(i): src=g[j]
    g[i]+=.6*(src-g[i])
    no,de,ak,st=g[i][28:]; f0=hz(at(t,chords,5.5)[i]); f=f0*k*np.sqrt((1+st*k*k)/(1+st))
    am=np.exp(np.interp(np.log(f),np.log(F),g[i][:28]))*k**-.15; am[f>12500]=0
    y=partials(f,am/np.sqrt((am**2).sum())*(1-no),de*(f/f0)**-.2,min(3,de*4),atk=max(.002,ak),seed=i)
    N=y.shape[1]; q=np.fft.rfftfreq(N,1/SR); s=np.exp(np.interp(np.log(q+1),np.log(F),g[i][:28],left=-9,right=-9))
    nz=np.stack([np.fft.irfft(np.fft.rfft(r.standard_normal(N))*s,N) for _ in (0,1)]); nz/=np.sqrt((nz**2).mean())*1.6; x=np.arange(N)/SR
    put(b,t,y+nz*np.exp(-x/de)*np.minimum(x/max(.002,ak),1)*max(no,0)*.7,[0,-.5,.5,-.8,.8,.2][i]); sp.append((t,float(np.std([v[:28] for v in g],0).mean())))
save('4 inheritance',b,T,[(0,'free, six colours'),(11,'two families'),(22,'all take the voice'),(33,'all take the glass')],hits)
print('  spread of colour',[round(float(np.mean([s for t,s in sp if a+4<=t<a+11])),2) for a in(0,11,22,33)])
