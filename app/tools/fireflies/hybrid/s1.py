from lib import *
# ONE BELL: every hit strikes one shared round object with the whole group's arrangement; mode m rings by |moment m|
T=40; plan=[(0,0,0),(10,1,7),(20,2,7),(30,3,7)]
hits,_=group([.93,.96,1.0,1.03,1.06,1.10],T,plan,4)
b=np.zeros((2,(T+6)*SR)); M=np.arange(1,31)
R=dict(glass=M**1.62,plate=1+.83*(M-1)**1.18,
 bell=np.array([1,2,2.4,3,4,5.04,6,6.72,8,9.6,10.7,12,13.4,16,17.1,19.2,20,21.6,24,25.3,27,28.8,30,32,33.9,36,38,40,43,45]))
for t,i,th in hits:
    a=abs(moment(th-th[i],M)); n=at(t,[38,45,41,43],5)+[0,12,7,19,24,12][i]
    obj=['glass','bell','plate','glass'][min(3,int(t//10))]
    amp=(a**1.3+.015)*M**(-.8 if obj=='glass' else -.55); amp/=np.sqrt((amp**2).sum())
    dec={'glass':2.2,'bell':1.6,'plate':.5}[obj]*M**-.45*(1 if i<4 else .7)
    put(b,t,partials(hz(n)*R[obj],amp*(1 if i<3 else .5),dec,2 if obj=='plate' else 4.5,atk=.002,seed=i,wid=.8),[0,-.4,.4,-.7,.7,.15][i])
save('1 one bell',b,T,[(0,'free, glass'),(10,'together, bell'),(20,'two camps, plate'),(30,'three camps, glass')],hits)
