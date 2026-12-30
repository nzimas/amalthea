#pragma once
// From the 113 values of a patch to the parameter block each voice reads.
#include "core.hpp"
namespace amalthea::mor {
struct Layout{ u32 code; bool two; int tick,noise,sweep,sweep2,clap,eg,span=5; }; // byte offsets, 0 = absent
inline const Layout&layoutOf(u32 code){ static const Layout L[]={
  {0x0000,false,128,144,176,0,0,188},{0x0001,true,168,184,216,228,0,240},{0x0002,true,168,184,216,228,0,240},{0x0900,true,168,184,216,228,0,240},
  {0x0100,true,168,184,216,0,0,228,8},{0x0101,true,168,184,0,0,0,216,8},{0x0102,true,0,168,200,0,0,212,8},{0x0200,true,200,168,216,0,0,228,8},{0x0201,false,160,128,176,0,0,188,8},
  {0x0202,true,0,0,0,0,0,168,8},{0x0300,true,0,168,200,0,0,212},{0x0301,false,0,128,160,0,0,172},{0x0400,true,200,168,216,0,0,228,2},{0x0401,true,0,0,0,0,0,168,2},{0x0402,true,0,168,200,0,0,212,2},
  {0x0500,false,128,144,176,0,0,188,8},{0x0600,false,160,128,0,0,188,212},{0x0700,true,168,184,216,0,0,228,3},{0x0701,true,0,0,0,0,0,168,3},{0x0800,false,160,128,176,0,0,188},{0x0901,true,168,184,0,0,0,216,8},{0x0a00,true,0,0,0,0,0,168,8}};
  for(const Layout&l:L)if(l.code==code)return l; return L[0]; }
inline Par buildPar(const int16_t*s){ Par p{}; const Layout&l=layoutOf((uint16_t)s[1]); auto put=[&](int o,int k){ p.set(o,s[k]); };
  static const int G[][2]={{16,4},{18,8},{19,12},{3,16},{2,20},{4,24},{13,28},{8,32},{9,36},{10,40},{11,44},{12,48},{14,52},{15,56},{17,60}}; for(auto&g:G)put(g[1],g[0]);
  for(int k=0;k<(l.two?2:1);k++){ int o=64+40*k,q=20+10*k; p.set(o,std::clamp<int>(s[q],0,63)); p.set(o+4,std::min(s[q+2],s[q+4])); p.set(o+8,std::max(s[q+2],s[q+4])); p.set(o+12,127-s[q+3]); put(o+16,q+1); for(int j=0;j<5;j++)put(o+20+4*j,q+5+j); }
  int o=l.two?144:104; for(int k=0;k<5;k++)put(o+4*k,94+k); put(o+20,100);
  if(l.tick)for(int k=0;k<4;k++)put(l.tick+4*k,48+k);
  if(l.noise)for(int k=0;k<8;k++)put(l.noise+4*k,40+k);
  int sw=52; for(int w:{l.sweep,l.sweep2}){ if(w){ put(w,sw+1); put(w+4,sw); put(w+8,sw+2); } sw+=3; }
  if(l.clap)for(int k=0;k<5;k++)put(l.clap+4*k,58+k);
  int e=l.eg; put(e,94); put(e+4,95); put(e+8,97); put(e+12,96); put(e+16,98); p.set(e+24,l.span);
  const float*r=tb().rate; auto q=[](int v){ return std::clamp(v,0,127); }; p.setf(e+32,r[q(s[94])]); p.setf(e+36,r[q(s[95])]); p.setf(e+40,r[q(s[97])]);
  float c=0.1f*(float)s[98],x=c*c*9.f+1.f; p.setf(e+44,s[98]>0?rcp(x):x); p.setf(e+48,1.f); p.setf(e+52,R127*(float)s[96]); p.setf(e+56,(float)l.span); p.setf(e+60,1.f); return p; }
}
