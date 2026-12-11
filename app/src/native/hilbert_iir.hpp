// SPDX-License-Identifier: GPL-3.0-only
// Signalsmith's Hilbert IIR, Copyright (c) 2024 Geraint Luff / Signalsmith Audio Ltd., 0BSD
// (https://github.com/Signalsmith-Audio/hilbert-iir): a 12-pole complex IIR giving the analytic signal, as FREQ
// SHIFTER ported it (freq_shifter.cpp). Shared with ATTIC's SHIFT (attic_shift_dsp.cpp): one implementation.
#pragma once
#include <algorithm>
#include <array>
#include <cmath>
namespace amalthea {
constexpr int HilbertOrder=12;
// Signalsmith Hilbert IIR (design.py output), complex-input form, unwrapped as upstream.
struct HilbertIir {
 std::array<float,HilbertOrder> cR,cI,pR,pI,sR{},sI{};float direct=0;
 explicit HilbertIir(double rate=44100){
  static const double coeffs[HilbertOrder][2]={
   {-0.000224352093802,0.00543499018201},{0.0107500557815,-0.0173890685681},{-0.0456795873917,0.0229166931429},
   {0.11282500582,0.00278413661237},{-0.208067578452,-0.104628958675},{0.28717837501,0.33619239719},
   {-0.254675294431,-0.683033899655},{0.0481081835026,0.954061589374},{0.227861357867,-0.891273574569},
   {-0.365411839137,0.525088317271},{0.280729061131,-0.155131206606},{-0.0935061787728,0.00512245855404}};
  static const double poles[HilbertOrder][2]={
   {-0.00495335976478,0.0092579876872},{-0.017859491302,0.0273493725543},{-0.0413714373155,0.0744756910287},
   {-0.0882148408885,0.178349677457},{-0.17922965812,0.39601340223},{-0.338261800753,0.829229533354},
   {-0.557688699732,1.61298538328},{-0.735157736148,2.79987398682},{-0.719057381172,4.16396166128},
   {-0.517871025209,5.29724826804},{-0.280197469471,5.99598602388},{-0.0852751354531,6.3048492377}};
  const double passbandGain=2,freqFactor=std::min(0.46,20000/rate);
  direct=float(0.000262057212648*2*passbandGain*freqFactor);
  for(int i=0;i<HilbertOrder;i++){
   cR[i]=float(coeffs[i][0]*freqFactor*passbandGain);cI[i]=float(coeffs[i][1]*freqFactor*passbandGain);
   double m=std::exp(poles[i][0]*freqFactor),a=poles[i][1]*freqFactor;pR[i]=float(m*std::cos(a));pI[i]=float(m*std::sin(a));
  }
 }
 void clear(){sR.fill(0);sI.fill(0);}
 void process(float xr,float xi,float&yr,float&yi){
  float r=xr*direct,im=xi*direct;
  for(int i=0;i<HilbertOrder;i++){
   float nr=sR[i]*pR[i]-sI[i]*pI[i]+xr*cR[i]-xi*cI[i];
   float ni=sR[i]*pI[i]+sI[i]*pR[i]+xr*cI[i]+xi*cR[i];
   sR[i]=std::fabs(nr)<1e-25f?0:nr;sI[i]=std::fabs(ni)<1e-25f?0:ni;r+=sR[i];im+=sI[i];
  }
  yr=r;yi=im;
 }
};
}
