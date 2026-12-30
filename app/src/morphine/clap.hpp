#pragma once
// Hand clap: an oscillator struck several times in a row over filtered noise, each stroke with its own tick.
#include "fade.hpp"
namespace amalthea::mor { namespace metal {
// As Tick, with a level that the voice sets at every stroke.
struct StrokeTick:Tick{ float scale=0.0157480314f;
  void strike(const Par&p,int o,float s){ scale=s; Tick::on(p,o); }
  void run(const Par&p,int o,float*mix){
    static const float G[10]={1,1,1,1,1,3,4,1,1.5f,1},T[10]={488,488,488,488,488,480,576,392,424,320}; static const i32 L[10]={40,40,40,40,40,72,104,664,36,20};
    if(p.i(o+12)||!live)return; i32 t=p.i(o); if(t<0||t>9)return; i32 len=rint32(R127*((float)p.i(o+8)*T[t]))+L[t]; if(!(len>pos)){ live=false; return; }
    float lv=G[t]*(scale*(float)p.i(o+4)); int n=N; if(pos+N>len){ n=len-pos; pos=len; } else pos+=N; float q=(float)pos*rcp((float)len),to=lv;
    switch(t){ case 1: to=lv*(rcp((float)len)*(float)pos); break; case 2: to=(q<=0.5f?1.f:-1.f)*lv; break; case 3: to=lv*(1.f-(q+q)); break;
      case 4: { float f=5.f*q; f=f-(float)(i32)f; float x=f<=0.5f?1.f-4.f*f:-3.f+4.f*f; float s=sinQ(x),d=s+s; to=lv*((d*cheb(1,s)-cheb(0,s))+0.699999988f*(cheb(3,s)*d-cheb(2,s))); break; }
      case 5: { float x; if(q<=0.5f)x=q+q; else { float e=q-0.5f; x=1.f-(e+e); } to=sinQ(x)*lv; break; }
      case 6: { float z=q-0.5f,g=49.9999962f*(z*z),g2=g*g,g3=g*g2,g5=g2*g3,g4=g2*g2,g6=g3*g3,g7=g*g6; float s=0.166666672f*g3+((1.f+g)+0.5f*g2); to=rcp(((0.00138888892f*g6)+(((0.0416666679f*g4)+s)+0.00833333377f*g5))+0.000198412701f*g7)*lv; break; }
      case 7: to=((rint32(q*20.f)&1)?1.f:0.f)*lv; break; default: break; }
    float d=rcp((float)n)*(to-v),x=v;
    if(t==8)for(int i=0;i<n;i++){ x=d+x; mix[i]=x*sgn+mix[i]; sgn=-sgn; } else if(t==9)for(int i=0;i<n;i++){ x=d+x; mix[i]=mix[i]+x*noise96[i]; } else for(int i=0;i<n;i++){ x=d+x; mix[i]=x+mix[i]; }
    v=to; } };

// Oscillator whose pitch jumps at every sample with the slow random values: far up, less far down. The pattern repeats in every block.
struct RoughOsc:WaveOsc{ static constexpr float UP=31.f,DOWN=0.96875f;
  void run(const Par&p,int o,const int16_t*tab,float incT,float ampT,float*out){
    float dinc=K64*(incT-inc),damp=K64*(ampT-amp),fT=target(p,o),dfr=K64*(fT-frame),i=inc,a=amp,f=frame; u32 h=ph; const float*rnd=noise96;
    for(int n=0;n<N;n++){ i=dinc+i; a=damp+a; f=dfr+f; u32 k=h>>21; const int16_t*w=tab+((size_t)(rint32(f)&255)<<11); float fr=4.76837386e-07f*(float)(h&0x1fffffu),r=rnd[n];
      out[n]=a*(fr*(float)w[(k+1)&2047]+(float)w[k]*(1.f-fr)); h+=toU32(i*(r*(r<0.f?DOWN:UP)+1.f)); }
    ph=h; amp=ampT; frame=fT; inc=incT; } };

// 188 = time between strokes, 192 = number of strokes before the last, 196 = irregularity, 200 = tail of the last,
// 204 = how far the strokes open the low pass, 140 = high pass of the noise, 36 = high pass of the whole.
struct Clap:Voice{ RoughOsc os; FadeNoise ns{0.00629921257f,2000.f}; StrokeTick tk;
  Filter noiseHigh{0.0490873866f,0.198650524f,0.787109375f},high{0.0196349546f,0.0788466111f,1.41796875f},low{0.0985582694f,2.41141772f,1.41796875f};
  i32 stroke=-1; float env=0.f,slope=0.f,level=0.f; bool sounding=false;
  static constexpr float DEPTH=0.699999988f,FLOOR=0.300000012f; // every stroke but the last keeps a floor
  u32*seed()override{ return &ns.seed; }
  void next(const Par&p){ i32 last=p.i(192); stroke++; if(stroke>last){ stroke=last+1; slope=env=level=0.f; sounding=false; return; }
    float q=R127*(float)p.i(188),uneven=(float)p.i(196),gap=q*(0.0399999991f*q),jitter=1.f+(uneven*fromBits(0x3ace69a0u))*noise96[0]; float scale=0.0157480314f;
    if(stroke==last){ gap=(float)p.i(200)*0.00393700786f+gap; level=1.f; } else { level=1.f+(0.00393700786f*uneven)*noise96[1]; scale=(level+level)/127.f; }
    slope=-1.f/(32000.f*(jitter*(0.00999999978f+gap))); env=1.f; tk.strike(p,160,scale); }
  void on(const Par&p,int note,int velo,bool)override{ base(note,velo); ns.start(p,128); auto&t=tb();
    os.on(p,64,t.ct(12*p.i(284))*(t.st(p.i(60))*((float)incBase*t.ct(p.i(4)))),true); stroke=-1; sounding=true; next(p); }
  void strokes(const Par&p,const float*n,float*x){ i32 last=p.i(192); bool early=stroke<last; float depth=early?DEPTH:1.f,floor=early?FLOOR:0.f; i32 left=(i32)(env*rcp(-slope));
    if(N<left){ float s=slope,g[4]={env,s+env,(s+s)+env,3.f*s+env},d=4.f*s; for(int i=0;i<N;i+=4)for(int k=0;k<4;k++){ x[i+k]=n[i+k]+((g[k]*depth+floor)*x[i+k])*level; g[k]+=d; } env=g[0]; return; }
    float e=env; int i=0; for(;i<left;i++){ e=slope+e; x[i]=level*((floor+depth*e)*x[i])+n[i]; }
    next(p); if(stroke>last){ for(;i<N;i++)x[i]=n[i]; return; } if(stroke==last){ depth=1.f; floor=0.f; }
    e=env; for(;i<N;i++){ e=slope+e; x[i]=n[i]+level*((floor+depth*e)*x[i]); } env=e; }
  void render(const Par&p,float*out)override{ FlushDenormals quiet; float x[N],n[N]; ns.block(p,128,n); noiseHigh.run<Pass::High>(noiseHigh.cutoff(p.i(140)),n);
    i32 w=p.i(64); const int16_t*tab=tb().table(w);
    if(sounding&&tab&&!p.i(100)&&stroke<=p.i(192)){ os.run(p,64,tab,pitchAt(p,284)*(float)incBase,loudTable(w)?6.10351562e-05f:3.05175781e-05f,x); strokes(p,n,x); }
    else std::memcpy(x,n,sizeof x);
    tk.run(p,160,x); high.run<Pass::High>(high.cutoff(p.i(36)),x); float k=R127*(float)p.i(204); low.run<Pass::Low>(low.lo+(low.hi-low.lo)*((1.f-k)+k*env),x);
    drive(p,124,x); eg.run(p,212,x,out,fromBits(0x3f198f7eu)); } };
} }
