#pragma once
// A Kaiser-windowed sinc interpolator, shared by the USB input (FX RACK, LIFEBLOOD) and the
// OUTBOX 8 output (44.1 kHz to 48 kHz).
#include <algorithm>
#include <cmath>
#include <vector>
namespace amalthea {
// The USB input is read at a fractional position (the FM1's clock and the Brick's differ by
// some ppm, and a 48 kHz FM1 is converted). Linear interpolation was a moving low-pass: half
// way between samples -2.4 dB at 10 kHz and -11 dB at 18 kHz, swept several times a second
// as the position drifted. A 32-tap Kaiser-windowed sinc (beta 6) stays within 0.005 dB to
// 18 kHz at every position; 512 phases, interpolated linearly between neighbours.
constexpr int SincTaps=32,SincHalf=SincTaps/2,SincPhases=512;
struct SincTable {
 std::vector<float> h;double cutoff=-1;
 static double bessel0(double x){double sum=1,term=1;for(int k=1;k<40;k++){term*=(x/(2*k))*(x/(2*k));sum+=term;}return sum;}
 // cutoff: the passband edge as a share of the input's Nyquist (1 for 44.1 kHz in, 44.1/48 below for 48 kHz).
 void build(double c){
  if(c==cutoff)return;cutoff=c;h.assign(size_t(SincPhases+1)*SincTaps,0.f);const double beta=6,norm=bessel0(beta);
  for(int p=0;p<=SincPhases;p++){double f=double(p)/SincPhases,sum=0;float*row=&h[size_t(p)*SincTaps];
   for(int k=0;k<SincTaps;k++){double n=k-(SincHalf-1)-f,x=n*c,sinc=std::abs(x)<1e-9?1:std::sin(M_PI*x)/(M_PI*x),w=n/SincHalf;
    double v=c*sinc*bessel0(beta*std::sqrt(std::max(0.0,1-w*w)))/norm;row[k]=float(v);sum+=v;}
   for(int k=0;k<SincTaps;k++)row[k]=float(row[k]/sum);   // unity at DC for every position
  }
 }
 // Taps for fraction f (0..1) of the way from sample SincHalf-1 to SincHalf of the window.
 void taps(double f,float*out)const{double x=f*SincPhases;int p=std::min(SincPhases-1,int(x));float m=float(x-p);const float*a=&h[size_t(p)*SincTaps],*b=a+SincTaps;
  for(int k=0;k<SincTaps;k++)out[k]=a[k]+m*(b[k]-a[k]);}
};
}
