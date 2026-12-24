import wave,numpy as np,glob,json
for f in sorted(glob.glob('out/*.wav')):
    w=wave.open(f); x=np.frombuffer(w.readframes(w.getnframes()),'<i2').reshape(-1,2)/32768; sr=48000
    m=x.mean(1); n=5*sr
    seg=[m[i:i+n] for i in range(0,len(m)-n,n)]
    rms=[round(20*np.log10(np.sqrt((s**2).mean())+1e-9)) for s in seg]
    cen=[]; 
    for s in seg:
        S=abs(np.fft.rfft(s*np.hanning(n)))**2; q=np.fft.rfftfreq(n,1/sr); cen.append(int((S*q).sum()/S.sum()))
    S=abs(np.fft.rfft(m*np.hanning(len(m))))**2; q=np.fft.rfftfreq(len(m),1/sr); 
    bands=[round(100*S[(q>=a)&(q<b)].sum()/S.sum()) for a,b in((0,40),(40,150),(150,600),(600,2500),(2500,20000))]
    silent=np.mean([abs(m[i:i+480]).max()<.003 for i in range(0,len(m),480)])
    print(f[4:-4],'| clipped',int((abs(x)>.999).sum()),'| worst jump',round(float(abs(np.diff(m)).max()),2),'| L/R corr',round(float(np.corrcoef(x.T)[0,1]),2),'| quiet %.0f%%'%(100*silent),'\n   level/5s',rms,'\n   brightness/5s',cen,'\n   bands%',bands)
