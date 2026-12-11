// SPDX-License-Identifier: GPL-3.0-only
// Mutable Instruments Warps' cross-modulation core, Copyright 2014 Emilie Gillet (emilie.o.gillet@gmail.com),
// MIT licence (https://github.com/pichenettes/eurorack/tree/master/warps), as ported in warps.cpp: the wavefolder
// and crossfade tables, the 4x Kaiser oversamplers, the input amplifier and the six algorithms. Shared by the WARPS
// insert (warps.cpp) and ATTIC's WARPS module (attic_warps_dsp.cpp): one implementation, not a copy.
#pragma once
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <iterator>
#include <vector>
namespace amalthea {
namespace warps_xmod {
constexpr float Rate=44100.f;
constexpr int Over=4,OverTaps=48; // cross-modulation oversampling

// A one-pole coefficient tuned per 96 kHz sample, converted to keep its time constant.
inline float perSample(float c96){return 1-std::pow(1-c96,96000.f/Rate);}
inline float softLimit(float x){return x*(27+x*x)/(27+9*x*x);}
inline float softClip(float x){return x<-3?-1:x>3?1:softLimit(x);}
// Per-sample constants (96 kHz values converted).
const float kLimiterUp=perSample(.05f),kLimiterDown=perSample(.00002f),kDuckUp=perSample(.01f),kDuckDown=perSample(.0001f),
 kSawLp=perSample(.3f),kPulseLp=perSample(.25f),kGateUp=perSample(.1f),kGateDown=perSample(.0001f),kFeedbackLp=perSample(.2f);
inline float interpolate(const float*t,float index,float size){index*=size;int i=int(index);float f=index-float(i);return t[i]+(t[i+1]-t[i])*f;}
inline float clip16(float x){return std::clamp(x,-1.f,32767.f/32768);}
inline int16_t toShort(float x){return int16_t(std::clamp(int32_t(x*32768),-32768,32767));}
struct Ramp {   // stmlib ParameterInterpolator
 float*state,value,step;
 Ramp(float*s,float target,int n):state(s),value(*s),step((target-*s)/float(n)){}
 ~Ramp(){*state=value;}
 float next(){value+=step;return value;}
};

// The timbre.raw transfer curve of the wavefolder, every 8th of its 4097 points.
const float timbre513[]={
-.40976,-.40927,-.40881,-.40836,-.40787,-.40738,-.40692,-.40643,-.40591,-.40543,-.40491,-.40442,-.40390,-.40338,-.40283,-.40231,
-.40176,-.40121,-.40067,-.40009,-.39954,-.39896,-.39838,-.39780,-.39719,-.39658,-.39597,-.39536,-.39471,-.39407,-.39343,-.39279,
-.39212,-.39145,-.39075,-.39008,-.38937,-.38864,-.38791,-.38718,-.38644,-.38568,-.38489,-.38409,-.38330,-.38248,-.38165,-.38083,
-.37994,-.37909,-.37817,-.37729,-.37634,-.37540,-.37445,-.37344,-.37244,-.37143,-.37036,-.36929,-.36819,-.36707,-.36591,-.36472,
-.36349,-.36227,-.36099,-.35965,-.35831,-.35693,-.35550,-.35400,-.35248,-.35089,-.34927,-.34760,-.34586,-.34402,-.34216,-.34018,
-.33813,-.33603,-.33380,-.33145,-.32901,-.32645,-.32373,-.32086,-.31781,-.31458,-.31113,-.30740,-.30341,-.29907,-.29437,-.28922,
-.28351,-.27719,-.27005,-.26196,-.25269,-.24188,-.22922,-.21417,-.19632,-.17529,-.15112,-.12427,-.09546,-.06552,-.03503,-.00436,
.02615,.05627,.08563,.11371,.13986,.16342,.18390,.20102,.21475,.22470,.22900,.22485,.21414,.20026,.18430,.16626,
.14630,.12469,.10187,.07812,.05386,.02930,.00458,-.02011,-.04465,-.06891,-.09268,-.11569,-.13757,-.15799,-.17654,-.19315,
-.20770,-.22040,-.23141,-.24103,-.24942,-.25684,-.26337,-.26917,-.27429,-.27878,-.28253,-.28519,-.28506,-.28021,-.27316,-.26489,
-.25534,-.24414,-.23083,-.21487,-.19565,-.17285,-.14645,-.11716,-.08582,-.05331,-.02023,.01297,.04593,.07828,.10947,.13873,
.16522,.18826,.20767,.22366,.23669,.24698,.25357,.25308,.24402,.23264,.21933,.20370,.18542,.16431,.14059,.11472,
.08740,.05911,.03040,.00143,-.02747,-.05615,-.08432,-.11157,-.13736,-.16110,-.18228,-.20071,-.21649,-.22989,-.24130,-.25110,
-.25952,-.26685,-.27310,-.27811,-.27869,-.27390,-.26660,-.25830,-.24875,-.23767,-.22461,-.20920,-.19098,-.16974,-.14560,-.11899,
-.09064,-.06119,-.03113,-.00085,.02945,.05948,.08896,.11737,.14407,.16840,.18979,.20810,.22351,.23654,.24759,.25702,
.26514,.27164,.26855,.26093,.25226,.24234,.23087,.21741,.20166,.18326,.16214,.13849,.11282,.08563,.05765,.02905,
.00037,-.02847,-.05698,-.08511,-.11230,-.13818,-.16196,-.18320,-.20160,-.21741,-.23083,-.24234,-.25220,-.26083,-.26840,-.27048,
-.26508,-.25699,-.24750,-.23645,-.22336,-.20792,-.18964,-.16837,-.14417,-.11761,-.08932,-.05994,-.02994,.00034,.03064,.06067,
.09015,.11853,.14520,.16946,.19080,.20914,.22461,.23767,.24878,.25836,.26663,.27393,.27954,.27838,.27325,.26703,
.25970,.25137,.24158,.23022,.21683,.20114,.18268,.16156,.13779,.11209,.08481,.05673,.02805,-.00082,-.02979,-.05847,
-.08673,-.11404,-.13992,-.16367,-.18484,-.20328,-.21899,-.23239,-.24380,-.25223,-.25357,-.24695,-.23666,-.22372,-.20776,-.18851,
-.16556,-.13922,-.10995,-.07886,-.04642,-.01352,.01978,.05283,.08548,.11691,.14648,.17297,.19592,.21506,.23099,.24420,
.25540,.26492,.27316,.28033,.28497,.28506,.28250,.27878,.27429,.26917,.26337,.25681,.24942,.24100,.23141,.22040,
.20776,.19324,.17673,.15823,.13794,.11612,.09314,.06943,.04517,.02063,-.00406,-.02875,-.05338,-.07764,-.10144,-.12433,
-.14603,-.16608,-.18420,-.20023,-.21420,-.22552,-.23007,-.22519,-.21512,-.20135,-.18427,-.16379,-.14023,-.11407,-.08600,-.05667,
-.02658,.00394,.03458,.06503,.09494,.12369,.15051,.17474,.19583,.21381,.22897,.24173,.25256,.26190,.27002,.27716,
.28351,.28922,.29440,.29910,.30344,.30743,.31113,.31461,.31784,.32089,.32376,.32648,.32904,.33148,.33383,.33606,
.33820,.34021,.34219,.34406,.34589,.34763,.34930,.35092,.35251,.35403,.35550,.35693,.35834,.35968,.36099,.36227,
.36353,.36475,.36594,.36707,.36819,.36929,.37039,.37143,.37247,.37347,.37445,.37543,.37637,.37729,.37820,.37912,
.37997,.38083,.38168,.38251,.38333,.38412,.38492,.38568,.38644,.38721,.38794,.38867,.38937,.39011,.39078,.39148,
.39215,.39282,.39346,.39410,.39474,.39539,.39600,.39661,.39722,.39780,.39841,.39899,.39957,.40012,.40070,.40125,
.40179,.40231,.40286,.40338,.40390,.40442,.40494,.40546,.40594,.40643,.40692,.40741,.40790,.40839,.40884,.40930,
.40976
};

struct Tables {
 float sine[1282],xfadeIn[258],xfadeOut[258],fold[4098],wave[6][1026];
 Tables(){
  for(int i=0;i<1281;i++)sine[i]=float(std::sin(i/1024.0*2*M_PI));sine[1281]=sine[1280];
  for(int i=0;i<257;i++){double t=std::clamp(1.04*i/257.0-.02,0.0,1.0)*M_PI/2;xfadeIn[i]=float(std::sin(t)*std::sqrt(.5));xfadeOut[i]=float(std::cos(t)*std::sqrt(.5));}
  xfadeIn[257]=xfadeIn[256];xfadeOut[257]=xfadeOut[256];
  // timbre.raw at full resolution (Hermite between the stored points).
  static_assert(std::size(timbre513)==513);
  std::vector<float> timbre(4097);
  for(int i=0;i<4097;i++){int k=std::min(i/8,511);float f=(i-k*8)/8.f;auto at=[&](int j){return timbre513[std::clamp(j,0,512)];};
   float xm1=k?at(k-1):2*at(0)-at(1),x0=at(k),x1=at(k+1),x2=k+2<=512?at(k+2):2*at(512)-at(511);
   float c=(x1-xm1)*.5f,v=x0-x1,w=c+v,a=w+v+(x2-x0)*.5f,b=w+a;timbre[i]=((a*f-b)*f+c)*f+x0;}
  for(int i=0;i<=4096;i++){double t=i/4096.0,x=2*t-1,bump=std::exp(-x*x*4);bump*=bump;
   x=x*bump+(1-bump)*((t+std::pow(t,1.3))-1);x*=8;x=x/(1+std::fabs(x));
   double value=(x+1)*.5*4095;int vi=std::clamp(int(value),0,4095);double vf=value-vi;
   fold[i]=float((timbre[vi]+(timbre[vi+1]-timbre[vi])*vf)*2.2);}
  fold[4097]=fold[4096];
  // Quadrature wavetables (waveforms.py): sine, harmonics, buzzy, each with its Hilbert pair.
  for(int s=0;s<3;s++){double peak=0;
   for(int k=0;k<=1024;k++){double t=k/1024.0*2*M_PI,i=0,q=0;
    auto add=[&](double a,int h,double ph){i+=a*std::sin(h*t+ph);q+=a*std::cos(h*t+ph);};
    if(s==0)add(-1,1,0);else if(s==1){add(-1,1,0);add(-.5,2,0);add(.5,5,0);}else for(int n=0;n<7;n++)add(std::sin(1.123*n),1+n,1.012*n);
    wave[2*s][k]=float(i);wave[2*s+1][k]=float(q);peak=std::max({peak,std::fabs(i),std::fabs(q)});}
   for(int c=0;c<2;c++){for(int k=0;k<=1024;k++)wave[2*s+c][k]=float(wave[2*s+c][k]/peak);wave[2*s+c][1025]=wave[2*s+c][1024];}}
 }
};

// Kaiser-windowed sinc low-pass (replacing the remez sample-rate conversion tables).
inline double besselI0(double x){double s=1,t=1;for(int k=1;k<40;k++){t*=(x/(2*k))*(x/(2*k));s+=t;}return s;}
inline void designLowpass(float*c,int n,double cutoff,double gain){
 const double beta=5;double sum=0;std::vector<double> h{};h.resize(size_t(n));
 for(int i=0;i<n;i++){double m=i-(n-1)/2.0,r=2.0*i/(n-1)-1;double s=m==0?2*cutoff:std::sin(2*M_PI*cutoff*m)/(M_PI*m);
  h[size_t(i)]=s*besselI0(beta*std::sqrt(std::max(0.0,1-r*r)))/besselI0(beta);sum+=h[size_t(i)];}
 for(int i=0;i<n;i++)c[i]=float(h[size_t(i)]*gain/sum);
}
template<int K,int T> struct Upsampler {
 static constexpr int N=T/K;float c[K][N],x[2*N]{};int at=0;   // coefficients by phase
 void init(double cutoff){float h[T];designLowpass(h,T,cutoff/K,K);for(int k=0;k<K;k++)for(int j=0;j<N;j++)c[k][j]=h[j*K+k];}
 void clear(){std::fill(std::begin(x),std::end(x),0.f);at=0;}
 static constexpr int delay(){return T/K/2;}
 void process(const float*in,float*out,int n){
  for(int s=0;s<n;s++){at=at?at-1:N-1;x[at]=x[at+N]=in[s];const float*h=x+at;
   for(int k=0;k<K;k++){float y=0;for(int j=0;j<N;j++)y+=h[j]*c[k][j];*out++=y;}}
 }
};
template<int K,int T> struct Downsampler {
 float c[T],x[2*T]{};int at=0;
 void init(double cutoff){designLowpass(c,T,cutoff,1);}
 void clear(){std::fill(std::begin(x),std::end(x),0.f);at=0;}
 static constexpr int delay(){return T/2;}
 void process(const float*in,float*out,int n){
  for(int s=0;s<n;s+=K){for(int k=0;k<K;k++){at=at?at-1:T-1;x[at]=x[at+T]=in[s+k];}
   const float*h=x+at;float y=0;for(int j=0;j<T;j++)y+=h[j]*c[j];*out++=y;}
 }
};

struct Amplifier {   // input VCA with noise gate and soft saturation
 float level=0,drive=0,preGain=0,postGain=0;
 void clear(){level=drive=preGain=postGain=0;}
 void process(float target,float limit,const float*in,float*out,int n){
  {float lv=level;for(int i=0;i<n;i++){float s=in[i],e=s*s-lv;lv+=e*(e>0?kGateUp:kGateDown);s*=lv<=.0001f?(1/.0001f)*lv:1;out[i]=s;}level=lv;}
  drive=target;   // the raw output (Warps' aux sum) is not used here
  float d2=target*target,a=target*.5f,b=d2*d2*target*24,pre=a+(b-a)*d2,squished=target*(2-target);
  float post=1/softClip(.33f+squished*(pre-.33f));
  Ramp pg(&preGain,pre,n),qg(&postGain,post,n);
  for(int i=0;i<n;i++){float x=pg.next()*out[i],y=softClip(x)*qg.next();out[i]=x+(y-x)*limit;}
 }
};

// Warps' cross-modulation algorithms (modulator.cc): x1 the modulator, x2 the carrier, p the skewed TIMBRE.
// 0 crossfade, 1 fold, 2 analog (diode) ring, 3 digital ring, 4 XOR, 5 comparator.
inline float diode(float x){float s=x>0?1.f:-1.f,d=std::fabs(x)-.667f;d+=std::fabs(d);d*=d;return .04324765822726063f*d*s;}
inline float xfade(const Tables&T,float a,float b,float p){return a*interpolate(T.xfadeIn,p,256)+b*interpolate(T.xfadeOut,p,256);}
template<int algorithm> inline float xmod(const Tables&T,float x1,float x2,float p){
 switch(algorithm){
  case 0:return xfade(T,x1,x2,p);
  case 1:{float sum=(x1+x2+x1*x2*.25f)*(.02f+p);const float scale=2048/((1+1+.25f)*1.02f);
   float index=std::clamp(sum*scale,-2048.f,2047.999f);int i=int(std::floor(index));float f=index-float(i);const float*t=T.fold+2048;return t[i]+(t[i+1]-t[i])*f;}
  case 2:{float c=x2*2,ring=diode(x1+c)+diode(x1-c);ring*=4+p*24;return softLimit(ring);}
  case 3:{float ring=4*x1*x2*(1+p*8);return ring/(1+std::fabs(ring));}
  case 4:{float mod=float(int16_t(toShort(x1)^toShort(x2)))/32768,sum=(x1+x2)*.7f;return sum+(mod-sum)*p;}
  case 5:{float x=p*2.995f;int xi=int(x);float xf=x-float(xi);
   float direct=x1<x2?x1:x2,window=std::fabs(x1)>std::fabs(x2)?x1:x2,window2=std::fabs(x1)>std::fabs(x2)?std::fabs(x1):-std::fabs(x2),threshold=x2>.05f?x2:x1;
   float seq[4]={direct,threshold,window,window2};return seq[xi]+(seq[xi+1]-seq[xi])*xf;}
  default:return x1;
 }
}
} // namespace warps_xmod
} // namespace amalthea
