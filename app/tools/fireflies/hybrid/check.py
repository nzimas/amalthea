import glob,numpy as np,json,wave,subprocess
from lib import SR,OUT
def load(f):
    w=wave.open(f); return np.frombuffer(w.readframes(w.getnframes()),'<i2').reshape(-1,2).T/32768
E_=np.geomspace(60,14000,31)
def feat(x):
    m=x.mean(0); n=4096; fr=np.lib.stride_tricks.sliding_window_view(m,n)[::1024]*np.hanning(n)
    S=abs(np.fft.rfft(fr))**2; q=np.fft.rfftfreq(n,1/SR); A=S.mean(0); cen=float((A*q).sum()/A.sum()); b=(q>100)&(q<8000)
    flat=float(np.exp(np.log(S[:,b]+1e-12).mean(1)).mean()/S[:,b].mean())
    bands=np.array([A[(q>=a)&(q<c)].sum()+1e-12 for a,c in zip(E_,E_[1:])]); bands=10*np.log10(bands/bands.sum())
    e=np.sqrt(np.convolve(m**2,np.ones(480)/480,'same')[::480]+1e-12); L=20*np.log10(e/e.max())
    n8=min(len(m),8*SR); W=abs(np.fft.rfft(m[:n8]*np.hanning(n8))); fq=np.fft.rfftfreq(n8,1/SR)
    pk=[k for k in range(5,len(W)-5) if 60<fq[k]<5000 and W[k]==W[k-5:k+6].max()]; pk=sorted(pk,key=lambda k:-W[k])[:24]
    s=12*np.log2(fq[pk]/440); off=float(abs(s-np.round(s)).mean())
    X=np.fft.rfft(m); X[:int(250*len(m)/SR)]=0; hp=np.fft.irfft(X,len(m)); e2=np.sqrt(np.convolve(hp**2,np.ones(960)/960,'same')[::480]+1e-9); rise=np.log(e2[4:]/e2[:-4]); cnt=0; lastk=-99
    for kk in range(1,len(rise)-1):
        if rise[kk]>.35 and rise[kk]>=rise[kk-1] and rise[kk]>rise[kk+1] and kk-lastk>8: cnt+=1; lastk=kk
    fl=np.maximum(0,np.diff(np.log(e))); d=((fl[1:-1]>.12)&(fl[1:-1]>=fl[:-2])&(fl[1:-1]>fl[2:])).sum()/(len(m)/SR)
    mod=abs(np.fft.rfft(e-e.mean())); mf=np.fft.rfftfreq(len(e),.01); rat=mod[(mf>12)&(mf<40)].max()/mod[(mf>.3)&(mf<12)].max()
    return dict(bright=round(cen),flat=round(flat,4),off_note=round(off,2),dyn=round(float(np.percentile(L,95)-np.percentile(L,10)),1),attacks=round(cnt/(len(m)/SR),1),fast=round(float(rat),2)),np.maximum(bands,-45)
V={}
for f in sorted(glob.glob(OUT+'/*.wav')):
    x=load(f); T=x.shape[1]/SR; st=json.load(open(f[:-4]+'.json'))['states']; nm=f.split('/')[-1][:-4]
    print('##',nm,'%.0fs clip %d corr %.2f quiet %.0f%%'%(T,(abs(x)>.999).sum(),np.corrcoef(x)[0,1],100*np.mean([abs(x[:,i:i+4800]).max()<.004 for i in range(0,x.shape[1],4800)])))
    B=[]
    for (s,l),(e,_) in zip(st,st[1:]+[(T-1,'')]):
        a,v=feat(x[:,int((s+2)*SR):int(e*SR)]); B.append(v); print('  %-26s'%l,a)
    print('   states apart dB',[round(float(np.sqrt(((B[i]-B[i+1])**2).mean())),1) for i in range(len(B)-1)]); V[nm]=feat(x)[1]
    subprocess.run(['ffmpeg','-y','-loglevel','error','-i',f,'-lavfi','showspectrumpic=s=1000x300:legend=0:scale=log:fscale=log:drange=70:stop=14000','-frames:v','1',f[:-4]+'.png'])
for f in sorted(glob.glob(OUT+'/../../pulses/out/*.wav')): V['plain '+f.split('/')[-1][:-4]]=feat(load(f))[1]
print('\nspectral distance dB')
for a in V: print('%-26s'%a,' '.join('%4.0f'%np.sqrt(((V[a]-V[c])**2).mean()) for c in V))
