from lib import *
# COLLISION: dry bodies; two hits that land close make a third thing, the product of both spectra
T=42; plan=[(0,0,0),(10,1,5),(21,2,6),(31,1,8)]
hits,_=group([.90,.95,1.0,1.04,1.09,1.13],T,plan,2)
b=np.zeros((2,(T+6)*SR)); J=np.array([1,3/2,2,5/2,3,4.5]); last=[]; W=.045; born=[]; k=np.arange(1,7)
A=[1.3**-k,1.0/k,(k%2)/k,.6**k,1/k**2,.75**k]
for t,i,th in hits:
    f=at(t,[73.42,65.41,87.31,73.42],5.25)*J[i]*2; r=np.array([1,2.76,5.4,8.93,13.3,18.6]) if t>=31 else k*1.
    put(b,t,partials(f*r,A[i]*.8,.035/np.sqrt(k),.3,atk=.001,seed=i),[0,-.4,.4,-.8,.8,.2][i])
    last=[q for q in last if t-q[0]<W and q[1]!=i]
    for (t2,j,f2) in last:
        c=1-(t-t2)/W; fs=[]; am=[]
        for p in range(6):
            for q in range(6):
                for s in ((1,-1),(1,),(-1,),(1,-1))[int(t>=10)+int(t>=21)+int(t>=31)]:
                    F=abs(r[p]*f+s*r[q]*f2)
                    if F>45: fs.append(F); am.append(A[i][p]*A[j][q]*(1 if p+q<9*c else .12))
        fs=np.array(fs); am=np.array(am); am/=np.sqrt((am**2).sum())
        put(b,t,partials(fs,am*(.15+.45*c),(.25+2.6*c)*(fs/200)**-.35,.6+4*c,atk=.004+.03*(1-c),seed=i*7+j,wid=.9)); born.append(t)
    last.append((t,i,f))
save('3 collision',b,T,[(0,'free, dry'),(10,'near, sums'),(21,'two camps, differences'),(31,'together, metal')],hits)
print('  third sounds per state',[sum(s<=x<e for x in born) for s,e in((0,10),(10,21),(21,31),(31,42))])
