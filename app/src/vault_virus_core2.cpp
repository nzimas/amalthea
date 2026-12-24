// SPDX-License-Identifier: GPL-3.0-or-later
// The Virus C's own synthesis program, translated from its DSP56362 code by ~/tools/virus_re/gen/gen.py. Never edited by hand.
#include "vault_virus_core.hpp"
namespace virus {
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r6=r6;S.n0=n0;S.n1=n1;S.n2=n2;S.n4=n4;S.n5=n5;S.n6=n6;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r6=S.r6;n0=S.n0;n1=S.n1;n2=S.n2;n4=S.n4;n5=S.n5;n6=S.n6;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_a5e_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r6=S.r6;u32 n0=S.n0;u32 n1=S.n1;u32 n2=S.n2;u32 n4=S.n4;u32 n5=S.n5;u32 n6=S.n6;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lca71=0;int lca75=0;int lc29de3=0;int lc29e06=0;int lc29e3d=0;
{S.ret=0xa5f;SPILL;S.call(r2,2);if(S.skip){S.skip=0;return;}FILL;}
{int t1=X[0x2ce22];r2=(t1)&0xffffff;}
goto L29dee;
La63:;{S.ret=0xa64;SPILL;S.call(r2,2);if(S.skip){S.skip=0;return;}FILL;}
{u32 t1=r0;{u32&r=t1;r=(r+0x8)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{int t1=x0;X[0x905]=t1;}
{u32 t1=r0;{u32&r=t1;r=(r+0xc)&0xffffff;}int t2=X[aty(t1)];y1=t2;}
{int t1=X[aty(r0)];x0=t1;}
{int t1=X[atx(r3)];u32 t2=r4;int t3=X[aty(t2)];r4=(r4+n4)&0xffffff;a=(i64)(t1)<<32;y0=t3;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=y1;u32 t4=r4;r0=(r0+1)&0xffffff;r4=(r4-1)&0xffffff;b=(i64)(t2)<<32;X[toy(t4)]=t3;}
{r4=(r4-n4)&0xffffff;fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;}
{u32 t1=r0;int t2=X[atx(t1)],t3=X[aty(t1)];r0=(r0-1)&0xffffff;x1=t2;x0=t3;}
{u32 t1=r4;int t2=X[aty(t1)];r4=(r4+1)&0xffffff;y0=t2;}
if((fe>>55)!=(fe>>63)){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
{int t1=X[0x2ce2e];y0=t1;}
lca71=y0&0xffffff;if(!lca71)goto Lab2;
La73:;{int t1=X[0x2ce2d];y0=t1;}
lca75=y0&0xffffff;if(!lca75)goto Lab1;
La77:;{int t1=lim(b);int t2=X[aty(r5)];b=((i64)x0<<32);X[tox(r0)]=t1;y1=t2;}
switch(S.over[0]){case 0xe5aab:goto L1000a78;case 0xe5b39:goto L2000a78;default:SPILL;S.trap(0xa78,S.over[0]);return;}
La79:;switch(S.over[1]){case 0xc0ac3:goto L1000a79;case 0xfcb170:goto L2000a79;default:SPILL;S.trap(0xa79,S.over[1]);return;}
La7a:;{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r5;int t4=X[aty(t3)];r0=(r0+n0)&0xffffff;r5=(r5+1)&0xffffff;{u64 q=((i64)y1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r5;int t2=X[atx(t1)],t3=X[aty(t1)];r5=(r5-1)&0xffffff;x1=t2;x0=t3;}
{int t1=lim(a);u32 t2=r4;int t3=lim(a);r4=(r4+n4)&0xffffff;a=((i64)x0<<32);X[tox(t2)]=t1;y1=t3;}
if(!((fe>>55)!=(fe>>63)))goto La8a;
{r0=(r0-n0)&0xffffff;}
switch(S.over[2]){case 0x0:goto L1000a7f;case 0xd0bb9:goto L2000a7f;default:SPILL;S.trap(0xa7f,S.over[2]);return;}
La80:;{int t1=X[atx(r4)];int t2=lim(b);x1=t1;y1=t2;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r4)];r0=(r0+n0)&0xffffff;x0=t2;b=(i64)(t3)<<32;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r5;int t4=X[aty(t3)];r1=(r1+n1)&0xffffff;r5=(r5+1)&0xffffff;fv=b==INT64_MIN;b=(i64)(0-(u64)b);fz=fe=b;x0=t2;y0=t4;}
{u32 t1=r5;int t2=X[atx(t1)];r5=(r5-1)&0xffffff;y0=t2;}
{r5=(r5-1)&0xffffff;}
{int t1=lim(b);u32 t2=r4;r4=(r4-1)&0xffffff;{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;X[toy(t2)]=t1;}
{int t1=x1;u32 t2=r5;r5=(r5+n5)&0xffffff;fv=__builtin_sub_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;X[tox(t2)]=t1;}
{int t1=X[atx(r0)],t2=X[aty(r0)];fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;x1=t1;x0=t2;}
switch(S.over[3]){case 0x0:goto L1000a88;case 0xc0b0b:goto L2000a88;default:SPILL;S.trap(0xa88,S.over[3]);return;}
La89:;goto La90;
La8a:;{u32 t1=r5;int t2=X[atx(t1)];r5=(r5-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;a=rnd(a,0);fz=fe=a;y0=t2;}
if(fz==0){b=((i64)y0<<32);}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;fv=b==INT64_MIN;b=(i64)(0-(u64)b);fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r1=(r1+n1)&0xffffff;r4=(r4-1)&0xffffff;{u64 q=((i64)x1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x0=t2;y0=t4;}
{int t1=y1;u32 t2=r5;r5=(r5+n5)&0xffffff;fv=__builtin_add_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;X[tox(t2)]=t1;}
switch(S.over[4]){case 0xd0c73:goto L1000a8f;case 0x42e058:goto L2000a8f;case 0x42e0be:goto L3000a8f;default:SPILL;S.trap(0xa8f,S.over[4]);return;}
La90:;{u32 t1=r4;int t2=X[atx(t1)];r4=(r4-1)&0xffffff;a=((i64)x1<<32);x1=t2;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);r4=(r4+1)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t2)<<32;y1=t3;}
if((fe>>55)!=(fe>>63)){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
switch(S.over[5]){case 0xeda99:goto L1000a93;case 0xedaeb:goto L2000a93;default:SPILL;S.trap(0xa93,S.over[5]);return;}
La94:;{int t1=lim(a);u32 t2=r0;int t3=y1;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;X[toy(r4)]=t3;}
{int t1=X[atx(r0)],t2=X[aty(r0)];b=(i64)(t1)<<32;a=(i64)(t2)<<32;}
{r1=(r1-1)&0xffffff;}
{r5=(r5-n5)&0xffffff;}
goto Laa7;
La99:;switch(S.over[6]){case 0xd0ced:goto L1000a99;case 0xd0cf0:goto L2000a99;case 0xd0cf4:goto L3000a99;case 0x891800:goto L4000a99;case 0x89182e:goto L5000a99;default:SPILL;S.trap(0xa99,S.over[6]);return;}
La9a:;{u32 t1=r1;int t2=X[atx(t1)];int t3=X[aty(r5)];r1=(r1+n1)&0xffffff;x0=t2;y0=t3;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(b);r5=(r5+1)&0xffffff;b=((i64)y0<<32);x1=t2;y0=t3;}
{u32 t1=r5;int t2=X[aty(t1)];r5=(r5+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;y0=t2;}
{u32 t1=r1;int t2=X[aty(t1)];r1=(r1-1)&0xffffff;{u64 q=((i64)x1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;a=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)],t3=X[aty(t1)];r5=(r5-1)&0xffffff;{u64 q=((i64)x1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x1=t2;x0=t3;}
switch(S.over[7]){case 0x0:goto L1000a9f;case 0xfdbd7:goto L2000a9f;default:SPILL;S.trap(0xa9f,S.over[7]);return;}
Laa0:;{int t1=sx(b>>32);b=((i64)x0<<32);y1=t1;}
{u32 t1=r5;int t2=X[atx(t1)];r5=(r5-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;b=rnd(b,0);fz=fe=b;y0=t2;}
if(fz==0){a=((i64)y0<<32);}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1-n1)&0xffffff;{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t2;}
{int t1=X[aty(r0)];fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;b=(i64)(t1)<<32;}
{int t1=y1;u32 t2=r5;r5=(r5-n5)&0xffffff;X[toy(t2)]=t1;}
Laa7:;switch(S.over[8]){case 0xc0b32:goto L1000aa7;case 0x4b5014:goto L2000aa7;default:SPILL;S.trap(0xaa7,S.over[8]);return;}
Laa8:;switch(S.over[9]){case 0xc0b46:goto L1000aa8;case 0xe09800:goto L2000aa8;default:SPILL;S.trap(0xaa8,S.over[9]);return;}
Laa9:;{int t1=lim(a);u32 t2=r0;int t3=X[aty(t2)];r0=(r0-n0)&0xffffff;{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x1=t1;y0=t3;}
Laaa:;switch(S.over[10]){case 0xc0b21:goto L1000aaa;case 0x4dd0aa:goto L2000aaa;default:SPILL;S.trap(0xaaa,S.over[10]);return;}
Laab:;{u32 t1=r0;int t2=X[atx(t1)],t3=X[aty(t1)];r0=(r0+1)&0xffffff;a=((i64)x1<<32);y1=t2;y0=t3;}
{int t1=lim(b);int t2=lim(b);u32 t3=r0;r0=(r0-1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)y1*x1<<9),&a);fz=fe=a;x0=t1;X[toy(t3)]=t2;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r4=(r4-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;b=(i64)(t2)<<32;y1=t4;}
{int t1=x1;u32 t2=r0;u32 t3=r4;int t4=X[aty(t3)];r0=(r0-1)&0xffffff;r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;X[tox(t2)]=t1;y0=t4;}
if((fe>>55)!=(fe>>63)){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
Lab0:;switch(S.over[11]){case 0x18a300:goto L1000ab0;case 0xbac300:goto L2000ab0;default:SPILL;S.trap(0xab0,S.over[11]);return;}
Lab1:;switch(S.over[12]){case 0x0:goto L1000ab1;case 0x4e5e00:goto L2000ab1;default:SPILL;S.trap(0xab1,S.over[12]);return;}
Lab2:;{r4=(r4+n4)&0xffffff;}
{int t1=X[aty(r4)];y0=t1;}
{int t1=y0;u32 t2=r0;{u32&r=t2;r=(r+0xc)&0xffffff;}X[toy(t2)]=t1;}
{int t1=Y[0x904];x0=t1;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0xe)&0xffffff;}X[tox(t2)]=t1;}
{int t1=Y[0x907];x0=t1;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0xe)&0xffffff;}X[toy(t2)]=t1;}
{int t1=X[0x2ce2d];a=(i64)(t1)<<32;}
{x0=2;}
{int t1=X[0x3];{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;r0=(t1)&0xffffff;}
if(fz==0)goto L29dc7;
SPILL;return;
Lac3:;{u32 t1=r1;int t2=X[atx(t1)];int t3=lim(a);r1=(r1-1)&0xffffff;b=(i64)(t2)<<32;y0=t3;}
{u32 t1=r1;int t2=X[atx(t1)],t3=X[aty(t1)];r1=(r1+1)&0xffffff;{u64 q=((i64)y1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x1=t2;x0=t3;}
{int t1=X[aty(r1)];fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x0=t1;}
{{i64 s=b;int n=5;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{int t1=lim(a);u32 t2=r4;r4=(r4+n4)&0xffffff;{u64 q=((i64)y1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;X[tox(t2)]=t1;}
{int t1=lim(b);r2=(t1)&0xffffff;}
if(!((fe>>55)!=(fe>>63)))goto Lad8;
switch(S.over[13]){case 0x0:goto L1000aca;case 0xd0bc8:goto L2000aca;default:SPILL;S.trap(0xaca,S.over[13]);return;}
Lacb:;{{u32 s=(b>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2+1)&0xffffff;{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;x0=t2;}
{int t1=X[atx(r2)];a=((i64)x0<<32);y1=t1;}
{int t1=sx(b>>8);x1=t1;}
{int t1=X[atx(r4)];fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;y0=t1;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r4)];r0=(r0+n0)&0xffffff;fv=__builtin_add_overflow(a,((i64)y1*x1<<9),&a);fz=fe=a;x1=t2;b=(i64)(t3)<<32;}
{u32 t1=r1;int t2=X[aty(t1)];r1=(r1-1)&0xffffff;fv=b==INT64_MIN;b=(i64)(0-(u64)b);fz=fe=b;y1=t2;}
{int t1=y0;u32 t2=r5;r5=(r5+n5)&0xffffff;X[tox(t2)]=t1;}
switch(S.over[14]){case 0xd0cfb:goto L1000ad3;case 0xa38900:goto L2000ad3;default:SPILL;S.trap(0xad3,S.over[14]);return;}
Lad4:;{int t1=lim(a);fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;y0=t1;}
{int t1=X[atx(r0)],t2=X[aty(r0)];fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;x1=t1;x0=t2;}
switch(S.over[15]){case 0x0:goto L1000ad6;case 0xc0b0b:goto L2000ad6;default:SPILL;S.trap(0xad6,S.over[15]);return;}
Lad7:;goto La90;
Lad8:;{{u32 s=(b>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{u32 t1=r2;int t2=X[atx(t1)];int t3=lim(a);r2=(r2+1)&0xffffff;{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;x0=t2;y0=t3;}
{int t1=X[atx(r2)];a=((i64)x0<<32);y1=t1;}
{int t1=sx(b>>8);b=((i64)x1*y0<<9);fv=0;fz=fe=b;x1=t1;}
{fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;}
{int t1=y0;u32 t2=r5;r5=(r5+n5)&0xffffff;fv=__builtin_add_overflow(a,((i64)y1*x1<<9),&a);fz=fe=a;X[tox(t2)]=t1;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r0=(r0+n0)&0xffffff;r4=(r4-1)&0xffffff;x1=t2;y1=t4;}
switch(S.over[16]){case 0xd0c79:goto L1000adf;case 0x14d978:goto L2000adf;case 0x14d9be:goto L3000adf;default:SPILL;S.trap(0xadf,S.over[16]);return;}
Lae0:;switch(S.over[17]){case 0xc0cff:goto L1000ae0;case 0x42e0ea:goto L2000ae0;default:SPILL;S.trap(0xae0,S.over[17]);return;}
Lae1:;switch(S.over[18]){case 0x0:goto L1000ae1;case 0xc0a90:goto L2000ae1;default:SPILL;S.trap(0xae1,S.over[18]);return;}
Lae2:;{u32 t1=r4;int t2=X[atx(t1)];r4=(r4-1)&0xffffff;a=((i64)x1<<32);x1=t2;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);r4=(r4+1)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t2)<<32;y1=t3;}
if((fe>>55)!=(fe>>63)){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
if((fe>>55)!=(fe>>63))goto Laeb;
{int t1=lim(a);u32 t2=r0;int t3=y1;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;X[toy(r4)]=t3;}
{int t1=X[atx(r0)],t2=X[aty(r0)];b=(i64)(t1)<<32;a=(i64)(t2)<<32;}
{r1=(r1-1)&0xffffff;}
{r5=(r5-n5)&0xffffff;}
goto Laa7;
Laeb:;switch(S.over[19]){case 0xd0ced:goto L1000aeb;case 0xd0cf0:goto L2000aeb;case 0xd0cf4:goto L3000aeb;case 0x891800:goto L4000aeb;case 0x89182e:goto L5000aeb;default:SPILL;S.trap(0xaeb,S.over[19]);return;}
Laec:;{u32 t1=r1;int t2=X[atx(t1)];int t3=X[aty(r5)];r1=(r1+n1)&0xffffff;x0=t2;y1=t3;}
{u32 t1=r1;int t2=X[atx(t1)];int t3=lim(b);r1=(r1-1)&0xffffff;b=((i64)y1<<32);a=(i64)(t2)<<32;y0=t3;}
{u32 t1=r1;int t2=X[atx(t1)],t3=X[aty(t1)];r1=(r1+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x1=t2;x0=t3;}
{int t1=X[atx(r5)];fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;y1=t1;}
{{i64 s=a;int n=5;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{u32 t1=r1;int t2=X[aty(t1)];r1=(r1-n1)&0xffffff;{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;y0=t2;}
{int t1=lim(a);{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r2=(t1)&0xffffff;}
switch(S.over[20]){case 0x0:goto L1000af3;case 0xfdbeb:goto L2000af3;default:SPILL;S.trap(0xaf3,S.over[20]);return;}
Laf4:;{int t1=sx(b>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;X[toy(r5)]=t1;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2+1)&0xffffff;{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;x0=t2;}

{int t1=sx(a>>8);a=((i64)x0<<32);y1=t1;}
{int t1=X[atx(r2)];fv=__builtin_sub_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;x0=t1;}
{r1=(r1-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;}
{u32 t1=r5;int t2=X[aty(t1)];r5=(r5-n5)&0xffffff;x0=t2;}
{int t1=lim(a);a=((i64)x1*x0<<9);fv=0;fz=fe=a;x0=t1;}
{int t1=X[aty(r0)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;b=(i64)(t1)<<32;}
goto Laa7;
Lafe:;switch(S.over[21]){case 0x0:goto L1000afe;case 0xd0be6:goto L2000afe;default:SPILL;S.trap(0xafe,S.over[21]);return;}
Laff:;{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r5;int t4=X[aty(t3)];r0=(r0-1)&0xffffff;r5=(r5+1)&0xffffff;x0=t2;y0=t4;}
{x0=8323072;}
{int t1=x0;u32 t2=r0;u32 t3=r5;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r5=(r5+1)&0xffffff;X[tox(t2)]=t1;y0=t4;}
{int t1=X[0x2ce28];y0=t1;}
{u32 t1=r1;int t2=X[aty(t1)];r1=(r1-1)&0xffffff;x0=t2;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1-n1)&0xffffff;x1=t2;}
{u32 t1=r5;int t2=X[atx(t1)];r5=(r5-1)&0xffffff;a=(i64)(t2)<<32;}
{r5=(r5-1)&0xffffff;}
{int t1=y0;u32 t2=r5;r5=(r5-n5)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;X[toy(t2)]=t1;}
{int t1=X[aty(r0)];fv=__builtin_sub_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;b=(i64)(t1)<<32;}
goto Laa7;
Lb0b:;{r0=(r0+1)&0xffffff;}
{r1=(r1+n1)&0xffffff;}
{int t1=lim(b);X[toy(r4)]=t1;}
switch(S.over[22]){case 0x0:goto L1000b0e;case 0xc0afe:goto L2000b0e;default:SPILL;S.trap(0xb0e,S.over[22]);return;}
Lb0f:;switch(S.over[23]){case 0x0:goto L1000b0f;case 0xd0bf7:goto L2000b0f;default:SPILL;S.trap(0xb0f,S.over[23]);return;}
Lb10:;{r0=(r0-1)&0xffffff;}
{x0=8323072;}
{int t1=x0;u32 t2=r0;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=X[0x2ce28];x0=t1;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1-1)&0xffffff;a=(i64)(t2)<<32;}
{u32 t1=r1;int t2=X[atx(t1)],t3=X[aty(t1)];r1=(r1+1)&0xffffff;y1=t2;y0=t3;}
{u32 t1=r1;int t2=X[aty(t1)];r1=(r1-n1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;y0=t2;}
{{i64 s=a;int n=5;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{int t1=x0;u32 t2=r5;r5=(r5-n5)&0xffffff;X[toy(t2)]=t1;}
{int t1=lim(a);r2=(t1)&0xffffff;}
{r1=(r1-1)&0xffffff;}


{int t1=X[atx(r2)];a=((i64)x0*y1<<9);fv=0;fz=fe=a;x0=t1;}
{int t1=X[aty(r0)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;b=(i64)(t1)<<32;}
goto Laa7;
Lb21:;{r0=(r0-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;}
{r0=(r0-1)&0xffffff;}
{int t1=lim(b);{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;y0=t1;}
{int t1=X[atx(r0)],t2=X[aty(r0)];{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;x1=t1;x0=t2;}
{int t1=y0;u32 t2=r0;r0=(r0-1)&0xffffff;{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;X[toy(t2)]=t1;}
{int t1=X[atx(r0)],t2=X[aty(r0)];{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;y1=t1;y0=t2;}
{int t1=x1;X[toy(r0)]=t1;}
{int t1=y0;u32 t2=r0;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r0;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;}
{fv=__builtin_add_overflow(b,((i64)y1*524288<<9),&b);fz=fe=b;}
{fv=__builtin_add_overflow(b,((i64)y0*2097152<<9),&b);fz=fe=b;}
{fv=__builtin_add_overflow(b,((i64)x1*524288<<9),&b);fz=fe=b;}
{fv=__builtin_add_overflow(b,((i64)x1*2097152<<9),&b);fz=fe=b;}
{fv=__builtin_add_overflow(b,((i64)x0*2097152<<9),&b);fz=fe=b;}
{r0=(r0+1)&0xffffff;}
{u32 t1=r0;int t2=X[aty(t1)];r0=(r0-1)&0xffffff;x1=t2;}
goto Laab;
Lb32:;{u32 t1=r0;int t2=lim(b),t3=lim(a);r0=(r0-1)&0xffffff;{u64 q=b;fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;X[tox(t1)]=t2;X[toy(t1)]=t3;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0-n0)&0xffffff;x0=t2;}
{r0=(r0+1)&0xffffff;}
{int t1=lim(a);u32 t2=r0;int t3=X[aty(t2)];r0=(r0+1)&0xffffff;a=b;x1=t1;y0=t3;}
{int t1=X[atx(r0)],t2=X[aty(r0)];fv=__builtin_add_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;y1=t1;y0=t2;}
{u32 t1=r4;int t2=X[aty(t1)];r4=(r4-1)&0xffffff;b=(i64)(t2)<<32;}
goto Lb3c;
Lb39:;{r0=(r0+1)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)],t3=X[aty(t1)];r0=(r0+1)&0xffffff;y1=t2;y0=t3;}
{int t1=X[atx(r0)],t2=X[aty(r0)];b=(i64)(t1)<<32;a=(i64)(t2)<<32;}
Lb3c:;{u32 t1=r0;int t2=lim(b),t3=lim(a);r0=(r0-1)&0xffffff;{u64 q=((i64)y1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;X[tox(t1)]=t2;X[toy(t1)]=t3;}
{u32 t1=r0;int t2=y1,t3=y0;r0=(r0-1)&0xffffff;{u64 q=((i64)y0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;X[tox(t1)]=t2;X[toy(t1)]=t3;}
{int t1=lim(b);b=((i64)y1<<32);x1=t1;}
{int t1=X[atx(r0)];int t2=lim(a);a=((i64)y0<<32);x0=t1;y0=t2;}
{u32 t1=r4;int t2=X[aty(t1)];r4=(r4-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;y1=t2;}
{int t1=X[aty(r0)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;y0=t1;}
{int t1=lim(b);b=((i64)x0<<32);X[tox(r6)]=t1;}
{u32 t1=r4;int t2=X[aty(t1)];r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;y0=t2;}
if((fe>>55)!=(fe>>63)){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
goto Lab0;
Lb46:;{u32 t1=r0;int t2=X[atx(t1)];int t3=lim(a);r0=(r0+1)&0xffffff;x0=t2;y1=t3;}
{u32 t1=r4;int t2=X[aty(t1)];r4=(r4-n4)&0xffffff;fv=__builtin_add_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4-1)&0xffffff;x1=t2;}
{int t1=lim(b);u32 t2=r0;int t3=X[aty(t2)];r0=(r0-n0)&0xffffff;b=((i64)x1*y0<<9);fv=0;fz=fe=b;x0=t1;y1=t3;}
{int t1=X[aty(r4)];a=((i64)y0*x0<<9);fv=0;fz=fe=a;x1=t1;}
{{i64 s=a;int n=2;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+n4)&0xffffff;fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;y0=t2;}
{int t1=lim(a);{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;x0=t1;}
{fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x0=0;}
goto Laaa;
Lcff:;{r4=(r4-1)&0xffffff;}
{int t1=lim(a);u32 t2=r4;r4=(r4+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=X[atx(r0)],t2=X[aty(r0)];fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;x1=t1;x0=t2;}
goto La90;
L29dc7:;{int t1=X[0x2ce26];x0=t1;}
{int t1=X[0x2ce27];a=(i64)(t1)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;b=(i64)(8388607)<<32;}
if((fz<0)!=fv){a=((i64)x0<<32);}
{int t1=X[0x2f050];{u64 q=a;fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=t1;}
{a=((i64)x0<<32);}
{{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}

{int t1=lim(a);a=((i64)x0<<32);x1=t1;}
{{u64 q=b;fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=0;}
if((fz<0)!=fv){a=((i64)x0<<32);}

{int t1=lim(a);y1=t1;}
{u32 t1=r6;{u32&r=t1;r=agu(r,sx(0x1),m6);}r2=((int)t1)&0xffffff;}
{int t1=sx(n6);n2=(t1)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x29)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=X[aty(r6)];y0=t1;}
{a=((i64)y0<<32);}
{fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;}
{int t1=X[aty(r2)];fv=__builtin_add_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;x0=t1;}
{int t1=x0;b=(i64)(t1)<<32;}
{int t1=lim(a);u32 t2=r6;r6=agu(r6,sx(n6),m6);fv=__builtin_sub_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;X[toy(t2)]=t1;}
{int t1=X[aty(r6)];fv=__builtin_add_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;y0=t1;}
{a=((i64)y0<<32);}
lc29de3=63;if(!lc29de3)goto L29deb;
L29de5:;{int t1=lim(b);u32 t2=r2;r2=(r2+n2)&0xffffff;fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;X[toy(t2)]=t1;}
{int t1=X[aty(r2)];fv=__builtin_add_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;x0=t1;}
{int t1=x0;b=(i64)(t1)<<32;}
{int t1=lim(a);u32 t2=r6;r6=agu(r6,sx(n6),m6);fv=__builtin_sub_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;X[toy(t2)]=t1;}
{int t1=X[aty(r6)];fv=__builtin_add_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;y0=t1;}
{a=((i64)y0<<32);} E29de3:if(--lc29de3>0)goto L29de5;
L29deb:;{int t1=lim(b);u32 t2=r2;r2=(r2+n2)&0xffffff;X[toy(t2)]=t1;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x29)&0xffffff;}X[tox(t2)]=t1;}
SPILL;return;
L29dee:;{int t1=X[0x2ce23];a=(i64)(t1)<<32;}
{int t1=X[0x2ce2d];fz=fe=a;fv=0;a=(i64)(t1)<<32;}
if(fz!=0)goto La63;
{{u64 q=((i64)2<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0)goto La63;
{int t1=X[0x2ce21];a=(i64)(t1)<<32;}
{{u64 q=((i64)2911<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0)goto L29e31;
{r4=(2304)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0xc)&0xffffff;}int t2=X[aty(t1)];y1=t2;}
{int t1=X[aty(r0)];x0=t1;}
{int t1=X[atx(r3)];u32 t2=r4;int t3=X[aty(t2)];r4=(r4+1)&0xffffff;a=(i64)(t1)<<32;y0=t3;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=y1;u32 t4=r4;r0=(r0+1)&0xffffff;r4=(r4-1)&0xffffff;b=(i64)(t2)<<32;X[toy(t4)]=t3;}
{r4=(r4-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;}
{u32 t1=r0;int t2=X[atx(t1)],t3=X[aty(t1)];r0=(r0-1)&0xffffff;x1=t2;x0=t3;}
{u32 t1=r4;int t2=X[aty(t1)];r4=(r4+1)&0xffffff;y0=t2;}
if((fe>>55)!=(fe>>63)){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
{int t1=X[0x2ce2d];y0=t1;}
lc29e06=y0&0xffffff;if(!lc29e06)goto L29e27;
L29e08:;{int t1=lim(b);int t2=X[aty(r5)];b=((i64)x0<<32);X[tox(r0)]=t1;y1=t2;}
if(!((fe>>55)!=(fe>>63)))goto L29e21;
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r5;int t4=X[aty(t3)];r1=(r1-1)&0xffffff;r5=(r5+1)&0xffffff;{u64 q=((i64)y1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t2)<<32;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r5;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r5=(r5+1)&0xffffff;{u64 q=((i64)y1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r5;int t2=X[atx(t1)],t3=X[aty(t1)];r5=(r5-1)&0xffffff;x1=t2;x0=t3;}
{int t1=lim(a);u32 t2=r4;int t3=lim(a);r4=(r4+1)&0xffffff;a=((i64)x0<<32);X[tox(t2)]=t1;y1=t3;}
if(!((fe>>55)!=(fe>>63)))goto L29e1b;
{r0=(r0-1)&0xffffff;}
switch(S.over[24]){case 0x0:goto L1029e10;case 0xd0bb9:goto L2029e10;default:SPILL;S.trap(0x29e10,S.over[24]);return;}
L29e11:;{r4=(r4+1)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r5;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r5=(r5+1)&0xffffff;x0=t2;y0=t4;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);r4=(r4-1)&0xffffff;x1=t2;y1=t3;}
{u32 t1=r1;int t2=X[atx(t1)];int t3=X[aty(r4)];r1=(r1+1)&0xffffff;x0=t2;b=(i64)(t3)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];r5=(r5-1)&0xffffff;fv=b==INT64_MIN;b=(i64)(0-(u64)b);fz=fe=b;y0=t2;}
{r5=(r5-1)&0xffffff;}
{int t1=lim(b);u32 t2=r4;r4=(r4-1)&0xffffff;{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;X[toy(t2)]=t1;}
{int t1=x1;fv=__builtin_sub_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;X[tox(r5)]=t1;}
{u32 t1=r0;int t2=X[aty(t1)];r0=(r0-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;x1=t2;}
goto L29e21;
L29e1b:;{u32 t1=r5;int t2=X[atx(t1)];r5=(r5-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;a=rnd(a,0);fz=fe=a;y0=t2;}
if(fz==0){b=((i64)y0<<32);}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;fv=b==INT64_MIN;b=(i64)(0-(u64)b);fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r1=(r1+1)&0xffffff;r4=(r4-1)&0xffffff;{u64 q=((i64)x1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x0=t2;y0=t4;}
{int t1=y1;fv=__builtin_add_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;X[tox(r5)]=t1;}
switch(S.over[25]){case 0xd0c7f:goto L1029e20;case 0x4dd058:goto L2029e20;case 0x4dd0be:goto L3029e20;default:SPILL;S.trap(0x29e20,S.over[25]);return;}
L29e21:;{u32 t1=r0;int t2=X[atx(t1)],t3=X[aty(t1)];r0=(r0+1)&0xffffff;a=((i64)x1<<32);y1=t2;y0=t3;}
{int t1=lim(b);int t2=lim(b);u32 t3=r0;r0=(r0-1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)y1*x1<<9),&a);fz=fe=a;x0=t1;X[toy(t3)]=t2;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r4=(r4-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;b=(i64)(t2)<<32;y1=t4;}
{int t1=x1;u32 t2=r0;u32 t3=r4;int t4=X[aty(t3)];r0=(r0-1)&0xffffff;r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;X[tox(t2)]=t1;y0=t4;}
if((fe>>55)!=(fe>>63)){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
{int t1=X[atx(r3)];int t2=lim(a);u32 t3=r6;r6=agu(r6,sx(1),m6);a=(i64)(t1)<<32;X[toy(t3)]=t2;} E29e06:if(--lc29e06>0)goto L29e08;
L29e27:;{r4=(r4+1)&0xffffff;}
{int t1=X[aty(r4)];y0=t1;}
{int t1=y0;u32 t2=r0;{u32&r=t2;r=(r+0xc)&0xffffff;}X[toy(t2)]=t1;}
{int t1=Y[0x904];x0=t1;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0xe)&0xffffff;}X[tox(t2)]=t1;}
{int t1=Y[0x907];x0=t1;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0xe)&0xffffff;}X[toy(t2)]=t1;}
SPILL;return;
L29e31:;{r4=(2304)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0xc)&0xffffff;}int t2=X[aty(t1)];y1=t2;}
{int t1=X[aty(r0)];x0=t1;}
{int t1=X[atx(r3)];u32 t2=r4;int t3=X[aty(t2)];r4=(r4+1)&0xffffff;a=(i64)(t1)<<32;y0=t3;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=y1;u32 t4=r4;r0=(r0+1)&0xffffff;r4=(r4-1)&0xffffff;b=(i64)(t2)<<32;X[toy(t4)]=t3;}
{r4=(r4-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;}
{u32 t1=r0;int t2=X[atx(t1)],t3=X[aty(t1)];r0=(r0-1)&0xffffff;x1=t2;x0=t3;}
{u32 t1=r4;int t2=X[aty(t1)];r4=(r4+1)&0xffffff;y0=t2;}
if((fe>>55)!=(fe>>63)){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
{int t1=X[0x2ce2d];y0=t1;}
lc29e3d=y0&0xffffff;if(!lc29e3d)goto L29e64;
L29e3f:;{int t1=lim(b);int t2=X[aty(r5)];b=((i64)x0<<32);X[tox(r0)]=t1;y1=t2;}
if(!((fe>>55)!=(fe>>63)))goto L29e5e;
{u32 t1=r1;int t2=X[atx(t1)];int t3=lim(a);r1=(r1-1)&0xffffff;b=(i64)(t2)<<32;y0=t3;}
{u32 t1=r1;int t2=X[atx(t1)],t3=X[aty(t1)];r1=(r1+1)&0xffffff;{u64 q=((i64)y1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x1=t2;x0=t3;}
{int t1=X[aty(r1)];fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x0=t1;}
{{i64 s=b;int n=5;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{int t1=lim(a);u32 t2=r4;r4=(r4+1)&0xffffff;{u64 q=((i64)y1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;X[tox(t2)]=t1;}
{int t1=lim(b);r2=(t1)&0xffffff;}
if(!((fe>>55)!=(fe>>63)))goto L29e55;
switch(S.over[26]){case 0x0:goto L1029e48;case 0xd0bc8:goto L2029e48;default:SPILL;S.trap(0x29e48,S.over[26]);return;}
L29e49:;{r4=(r4+1)&0xffffff;{u32 s=(b>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2+1)&0xffffff;{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;x0=t2;}
{int t1=X[atx(r2)];a=((i64)x0<<32);y1=t1;}
{int t1=sx(b>>8);x1=t1;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4-1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;y0=t2;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r4)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y1*x1<<9),&a);fz=fe=a;x1=t2;b=(i64)(t3)<<32;}
{u32 t1=r1;int t2=X[aty(t1)];r1=(r1-1)&0xffffff;fv=b==INT64_MIN;b=(i64)(0-(u64)b);fz=fe=b;y1=t2;}
{int t1=y0;X[tox(r5)]=t1;}
{u32 t1=r1;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r4;r1=(r1+1)&0xffffff;r4=(r4-1)&0xffffff;x0=t2;X[toy(t4)]=t3;}
{int t1=lim(a);fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;y0=t1;}
{u32 t1=r0;int t2=X[aty(t1)];r0=(r0-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;x1=t2;}
goto L29e5e;
L29e55:;{{u32 s=(b>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{u32 t1=r2;int t2=X[atx(t1)];int t3=lim(a);r2=(r2+1)&0xffffff;{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;x0=t2;y0=t3;}
{int t1=X[atx(r2)];a=((i64)x0<<32);y1=t1;}
{int t1=sx(b>>8);b=((i64)x1*y0<<9);fv=0;fz=fe=b;x1=t1;}
{fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;}
{int t1=y0;fv=__builtin_add_overflow(a,((i64)y1*x1<<9),&a);fz=fe=a;X[tox(r5)]=t1;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r4=(r4-1)&0xffffff;x1=t2;y1=t4;}
switch(S.over[27]){case 0xd0c85:goto L1029e5c;case 0x14e178:goto L2029e5c;case 0x14e1be:goto L3029e5c;default:SPILL;S.trap(0x29e5c,S.over[27]);return;}
L29e5d:;{u32 t1=r0;int t2=X[aty(t1)];r0=(r0-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;x1=t2;}
L29e5e:;{u32 t1=r0;int t2=X[atx(t1)],t3=X[aty(t1)];r0=(r0+1)&0xffffff;a=((i64)x1<<32);y1=t2;y0=t3;}
{int t1=lim(b);int t2=lim(b);u32 t3=r0;r0=(r0-1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)y1*x1<<9),&a);fz=fe=a;x0=t1;X[toy(t3)]=t2;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r4=(r4-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;b=(i64)(t2)<<32;y1=t4;}
{int t1=x1;u32 t2=r0;u32 t3=r4;int t4=X[aty(t3)];r0=(r0-1)&0xffffff;r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;X[tox(t2)]=t1;y0=t4;}
if((fe>>55)!=(fe>>63)){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
{int t1=X[atx(r3)];int t2=lim(a);u32 t3=r6;r6=agu(r6,sx(1),m6);a=(i64)(t1)<<32;X[toy(t3)]=t2;} E29e3d:if(--lc29e3d>0)goto L29e3f;
L29e64:;{r4=(r4+1)&0xffffff;}
{int t1=X[aty(r4)];y0=t1;}
{int t1=y0;u32 t2=r0;{u32&r=t2;r=(r+0xc)&0xffffff;}X[toy(t2)]=t1;}
{int t1=Y[0x904];x0=t1;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0xe)&0xffffff;}X[tox(t2)]=t1;}
{int t1=Y[0x907];x0=t1;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0xe)&0xffffff;}X[toy(t2)]=t1;}
SPILL;return;
L1000a78:;if(!((fe>>55)!=(fe>>63)))goto Laab; goto La79;
L1000a79:;goto Lac3;
L1000a7f:; goto La80;
L1000a88:; goto La89;
L1000a8f:;{SPILL;f_c73_1(S);FILL;} goto La90;
L1000a93:;if((fe>>55)!=(fe>>63))goto La99; goto La94;
L1000a99:;{SPILL;f_ced_1(S);FILL;} goto La9a;
L1000a9f:; goto Laa0;
L1000aa7:;goto Lb32;
L1000aa8:;goto Lb46;
L1000aaa:;goto Lb21;
L1000ab0:;{int t1=X[atx(r3)];int t2=lim(a);a=(i64)(t1)<<32;y0=t2;} Ea75:if(--lca75>0)goto La77; goto Lab1;
L1000ab1:; Ea71:if(--lca71>0)goto La73; goto Lab2;
L1000aca:; goto Lacb;
L1000ad3:;{SPILL;f_cfb_1(S);FILL;} goto Lad4;
L1000ad6:; goto Lad7;
L1000adf:;{SPILL;f_c79_1(S);FILL;} goto Lae0;
L1000ae0:;goto Lcff;
L1000ae1:; goto Lae2;
L1000aeb:;{SPILL;f_ced_1(S);FILL;} goto Laec;
L1000af3:; goto Laf4;
L1000afe:; goto Laff;
L1000b0e:; goto Lb0f;
L1000b0f:; goto Lb10;
L1029e10:; goto L29e11;
L1029e20:;{SPILL;f_c7f_1(S);FILL;} goto L29e21;
L1029e48:; goto L29e49;
L1029e5c:;{SPILL;f_c85_1(S);FILL;} goto L29e5d;
L2000a78:;if(!((fe>>55)!=(fe>>63)))goto Lb39; goto La79;
L2000a79:;{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r5;int t4=X[aty(t3)];r1=(r1-1)&0xffffff;r5=(r5+1)&0xffffff;{u64 q=((i64)y1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t2)<<32;y0=t4;} goto La7a;
L2000a7f:;{SPILL;f_bb9_1(S);FILL;} goto La80;
L2000a88:;goto Lb0b;
L2000a8f:;{int t1=X[atx(r0)],t2=X[aty(r0)];{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x1=t1;x0=t2;} goto La90;
L2000a93:;if((fe>>55)!=(fe>>63))goto Laeb; goto La94;
L2000a99:;{SPILL;f_cf0_1(S);FILL;} goto La9a;
L2000a9f:;if((fe>>55)!=(fe>>63)){SPILL;f_bd7_1(S);FILL;} goto Laa0;
L2000aa7:;{u32 t1=r0;int t2=lim(b),t3=lim(a);r0=(r0-1)&0xffffff;{u64 q=b;fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;X[tox(t1)]=t2;X[toy(t1)]=t3;} goto Laa8;
L2000aa8:;{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r4=(r4-1)&0xffffff;x0=t2;y0=t4;} goto Laa9;
L2000aaa:;{u32 t1=r0;int t2=X[aty(t1)];r0=(r0-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;x1=t2;} goto Laab;
L2000ab0:;{int t1=X[atx(r3)];int t2=lim(a);u32 t3=r6;r6=agu(r6,sx(1),m6);a=(i64)(t1)<<32;X[toy(t3)]=t2;} goto Ea75; goto Lab1;
L2000ab1:;{int t1=y0;u32 t2=r6;r6=agu(r6,sx(1),m6);X[toy(t2)]=t1;} goto Ea71; goto Lab2;
L2000aca:;{SPILL;f_bc8_1(S);FILL;} goto Lacb;
L2000ad3:;{u32 t1=r1;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r4;r1=(r1+n1)&0xffffff;r4=(r4-1)&0xffffff;x0=t2;X[toy(t4)]=t3;} goto Lad4;
L2000ad6:;goto Lb0b;
L2000adf:;{int t1=lim(a);u32 t2=r1;int t3=X[aty(t2)];r1=(r1+1)&0xffffff;{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x1=t1;y0=t3;} goto Lae0;
L2000ae0:;{int t1=X[atx(r0)],t2=X[aty(r0)];fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;x1=t1;x0=t2;} goto Lae1;
L2000ae1:;goto La90;
L2000aeb:;{SPILL;f_cf0_1(S);FILL;} goto Laec;
L2000af3:;if((fe>>55)!=(fe>>63)){SPILL;f_beb_1(S);FILL;} goto Laf4;
L2000afe:;{SPILL;f_be6_1(S);FILL;} goto Laff;
L2000b0e:;goto Lafe;
L2000b0f:;{SPILL;f_bf7_1(S);FILL;} goto Lb10;
L2029e10:;{SPILL;f_bb9_1(S);FILL;} goto L29e11;
L2029e20:;{u32 t1=r0;int t2=X[aty(t1)];r0=(r0-1)&0xffffff;{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x1=t2;} goto L29e21;
L2029e48:;{SPILL;f_bc8_1(S);FILL;} goto L29e49;
L2029e5c:;{int t1=lim(a);int t2=X[aty(r1)];{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x1=t1;y0=t2;} goto L29e5d;
L3000a8f:;{int t1=X[atx(r0)],t2=X[aty(r0)];fv=__builtin_sub_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;x1=t1;x0=t2;} goto La90;
L3000a99:;{SPILL;f_cf4_2(S);FILL;} goto La9a;
L3000adf:;{int t1=lim(a);u32 t2=r1;int t3=X[aty(t2)];r1=(r1+1)&0xffffff;fv=__builtin_sub_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;x1=t1;y0=t3;} goto Lae0;
L3000aeb:;{SPILL;f_cf4_2(S);FILL;} goto Laec;
L3029e20:;{u32 t1=r0;int t2=X[aty(t1)];r0=(r0-1)&0xffffff;fv=__builtin_sub_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;x1=t2;} goto L29e21;
L3029e5c:;{int t1=lim(a);int t2=X[aty(r1)];fv=__builtin_sub_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;x1=t1;y0=t2;} goto L29e5d;
L4000a99:;{int t1=lim(a);u32 t2=r0;int t3=y1;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;X[toy(r4)]=t3;} goto La9a;
L4000aeb:;{int t1=lim(a);u32 t2=r0;int t3=y1;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;X[toy(r4)]=t3;} goto Laec;
L5000a99:;{int t1=lim(a);u32 t2=r0;int t3=y1;r0=(r0+1)&0xffffff;fv=b==INT64_MIN;b=mag(b);fz=fe=b;X[tox(t2)]=t1;X[toy(r4)]=t3;} goto La9a;
L5000aeb:;{int t1=lim(a);u32 t2=r0;int t3=y1;r0=(r0+1)&0xffffff;fv=b==INT64_MIN;b=mag(b);fz=fe=b;X[tox(t2)]=t1;X[toy(r4)]=t3;} goto Laec;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r6=r6;S.n0=n0;S.n1=n1;S.n2=n2;S.n4=n4;S.n5=n5;S.n6=n6;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r6=S.r6;n0=S.n0;n1=S.n1;n2=S.n2;n4=S.n4;n5=S.n5;n6=S.n6;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_a63_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r6=S.r6;u32 n0=S.n0;u32 n1=S.n1;u32 n2=S.n2;u32 n4=S.n4;u32 n5=S.n5;u32 n6=S.n6;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lca71=0;int lca75=0;int lc29de3=0;
{S.ret=0xa64;SPILL;S.call(r2,2);if(S.skip){S.skip=0;return;}FILL;}
{u32 t1=r0;{u32&r=t1;r=(r+0x8)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{int t1=x0;X[0x905]=t1;}
{u32 t1=r0;{u32&r=t1;r=(r+0xc)&0xffffff;}int t2=X[aty(t1)];y1=t2;}
{int t1=X[aty(r0)];x0=t1;}
{int t1=X[atx(r3)];u32 t2=r4;int t3=X[aty(t2)];r4=(r4+n4)&0xffffff;a=(i64)(t1)<<32;y0=t3;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=y1;u32 t4=r4;r0=(r0+1)&0xffffff;r4=(r4-1)&0xffffff;b=(i64)(t2)<<32;X[toy(t4)]=t3;}
{r4=(r4-n4)&0xffffff;fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;}
{u32 t1=r0;int t2=X[atx(t1)],t3=X[aty(t1)];r0=(r0-1)&0xffffff;x1=t2;x0=t3;}
{u32 t1=r4;int t2=X[aty(t1)];r4=(r4+1)&0xffffff;y0=t2;}
if((fe>>55)!=(fe>>63)){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
{int t1=X[0x2ce2e];y0=t1;}
lca71=y0&0xffffff;if(!lca71)goto Lab2;
La73:;{int t1=X[0x2ce2d];y0=t1;}
lca75=y0&0xffffff;if(!lca75)goto Lab1;
La77:;{int t1=lim(b);int t2=X[aty(r5)];b=((i64)x0<<32);X[tox(r0)]=t1;y1=t2;}
switch(S.over[0]){case 0xe5aab:goto L1000a78;case 0xe5b39:goto L2000a78;default:SPILL;S.trap(0xa78,S.over[0]);return;}
La79:;switch(S.over[1]){case 0xc0ac3:goto L1000a79;case 0xfcb170:goto L2000a79;default:SPILL;S.trap(0xa79,S.over[1]);return;}
La7a:;{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r5;int t4=X[aty(t3)];r0=(r0+n0)&0xffffff;r5=(r5+1)&0xffffff;{u64 q=((i64)y1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r5;int t2=X[atx(t1)],t3=X[aty(t1)];r5=(r5-1)&0xffffff;x1=t2;x0=t3;}
{int t1=lim(a);u32 t2=r4;int t3=lim(a);r4=(r4+n4)&0xffffff;a=((i64)x0<<32);X[tox(t2)]=t1;y1=t3;}
if(!((fe>>55)!=(fe>>63)))goto La8a;
{r0=(r0-n0)&0xffffff;}
switch(S.over[2]){case 0x0:goto L1000a7f;case 0xd0bb9:goto L2000a7f;default:SPILL;S.trap(0xa7f,S.over[2]);return;}
La80:;{int t1=X[atx(r4)];int t2=lim(b);x1=t1;y1=t2;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r4)];r0=(r0+n0)&0xffffff;x0=t2;b=(i64)(t3)<<32;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r5;int t4=X[aty(t3)];r1=(r1+n1)&0xffffff;r5=(r5+1)&0xffffff;fv=b==INT64_MIN;b=(i64)(0-(u64)b);fz=fe=b;x0=t2;y0=t4;}
{u32 t1=r5;int t2=X[atx(t1)];r5=(r5-1)&0xffffff;y0=t2;}
{r5=(r5-1)&0xffffff;}
{int t1=lim(b);u32 t2=r4;r4=(r4-1)&0xffffff;{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;X[toy(t2)]=t1;}
{int t1=x1;u32 t2=r5;r5=(r5+n5)&0xffffff;fv=__builtin_sub_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;X[tox(t2)]=t1;}
{int t1=X[atx(r0)],t2=X[aty(r0)];fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;x1=t1;x0=t2;}
switch(S.over[3]){case 0x0:goto L1000a88;case 0xc0b0b:goto L2000a88;default:SPILL;S.trap(0xa88,S.over[3]);return;}
La89:;goto La90;
La8a:;{u32 t1=r5;int t2=X[atx(t1)];r5=(r5-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;a=rnd(a,0);fz=fe=a;y0=t2;}
if(fz==0){b=((i64)y0<<32);}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;fv=b==INT64_MIN;b=(i64)(0-(u64)b);fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r1=(r1+n1)&0xffffff;r4=(r4-1)&0xffffff;{u64 q=((i64)x1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x0=t2;y0=t4;}
{int t1=y1;u32 t2=r5;r5=(r5+n5)&0xffffff;fv=__builtin_add_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;X[tox(t2)]=t1;}
switch(S.over[4]){case 0xd0c73:goto L1000a8f;case 0x42e058:goto L2000a8f;case 0x42e0be:goto L3000a8f;default:SPILL;S.trap(0xa8f,S.over[4]);return;}
La90:;{u32 t1=r4;int t2=X[atx(t1)];r4=(r4-1)&0xffffff;a=((i64)x1<<32);x1=t2;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);r4=(r4+1)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t2)<<32;y1=t3;}
if((fe>>55)!=(fe>>63)){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
switch(S.over[5]){case 0xeda99:goto L1000a93;case 0xedaeb:goto L2000a93;default:SPILL;S.trap(0xa93,S.over[5]);return;}
La94:;{int t1=lim(a);u32 t2=r0;int t3=y1;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;X[toy(r4)]=t3;}
{int t1=X[atx(r0)],t2=X[aty(r0)];b=(i64)(t1)<<32;a=(i64)(t2)<<32;}
{r1=(r1-1)&0xffffff;}
{r5=(r5-n5)&0xffffff;}
goto Laa7;
La99:;switch(S.over[6]){case 0xd0ced:goto L1000a99;case 0xd0cf0:goto L2000a99;case 0xd0cf4:goto L3000a99;case 0x891800:goto L4000a99;case 0x89182e:goto L5000a99;default:SPILL;S.trap(0xa99,S.over[6]);return;}
La9a:;{u32 t1=r1;int t2=X[atx(t1)];int t3=X[aty(r5)];r1=(r1+n1)&0xffffff;x0=t2;y0=t3;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(b);r5=(r5+1)&0xffffff;b=((i64)y0<<32);x1=t2;y0=t3;}
{u32 t1=r5;int t2=X[aty(t1)];r5=(r5+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;y0=t2;}
{u32 t1=r1;int t2=X[aty(t1)];r1=(r1-1)&0xffffff;{u64 q=((i64)x1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;a=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)],t3=X[aty(t1)];r5=(r5-1)&0xffffff;{u64 q=((i64)x1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x1=t2;x0=t3;}
switch(S.over[7]){case 0x0:goto L1000a9f;case 0xfdbd7:goto L2000a9f;default:SPILL;S.trap(0xa9f,S.over[7]);return;}
Laa0:;{int t1=sx(b>>32);b=((i64)x0<<32);y1=t1;}
{u32 t1=r5;int t2=X[atx(t1)];r5=(r5-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;b=rnd(b,0);fz=fe=b;y0=t2;}
if(fz==0){a=((i64)y0<<32);}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1-n1)&0xffffff;{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t2;}
{int t1=X[aty(r0)];fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;b=(i64)(t1)<<32;}
{int t1=y1;u32 t2=r5;r5=(r5-n5)&0xffffff;X[toy(t2)]=t1;}
Laa7:;switch(S.over[8]){case 0xc0b32:goto L1000aa7;case 0x4b5014:goto L2000aa7;default:SPILL;S.trap(0xaa7,S.over[8]);return;}
Laa8:;switch(S.over[9]){case 0xc0b46:goto L1000aa8;case 0xe09800:goto L2000aa8;default:SPILL;S.trap(0xaa8,S.over[9]);return;}
Laa9:;{int t1=lim(a);u32 t2=r0;int t3=X[aty(t2)];r0=(r0-n0)&0xffffff;{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x1=t1;y0=t3;}
Laaa:;switch(S.over[10]){case 0xc0b21:goto L1000aaa;case 0x4dd0aa:goto L2000aaa;default:SPILL;S.trap(0xaaa,S.over[10]);return;}
Laab:;{u32 t1=r0;int t2=X[atx(t1)],t3=X[aty(t1)];r0=(r0+1)&0xffffff;a=((i64)x1<<32);y1=t2;y0=t3;}
{int t1=lim(b);int t2=lim(b);u32 t3=r0;r0=(r0-1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)y1*x1<<9),&a);fz=fe=a;x0=t1;X[toy(t3)]=t2;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r4=(r4-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;b=(i64)(t2)<<32;y1=t4;}
{int t1=x1;u32 t2=r0;u32 t3=r4;int t4=X[aty(t3)];r0=(r0-1)&0xffffff;r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;X[tox(t2)]=t1;y0=t4;}
if((fe>>55)!=(fe>>63)){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
Lab0:;switch(S.over[11]){case 0x18a300:goto L1000ab0;case 0xbac300:goto L2000ab0;default:SPILL;S.trap(0xab0,S.over[11]);return;}
Lab1:;switch(S.over[12]){case 0x0:goto L1000ab1;case 0x4e5e00:goto L2000ab1;default:SPILL;S.trap(0xab1,S.over[12]);return;}
Lab2:;{r4=(r4+n4)&0xffffff;}
{int t1=X[aty(r4)];y0=t1;}
{int t1=y0;u32 t2=r0;{u32&r=t2;r=(r+0xc)&0xffffff;}X[toy(t2)]=t1;}
{int t1=Y[0x904];x0=t1;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0xe)&0xffffff;}X[tox(t2)]=t1;}
{int t1=Y[0x907];x0=t1;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0xe)&0xffffff;}X[toy(t2)]=t1;}
{int t1=X[0x2ce2d];a=(i64)(t1)<<32;}
{x0=2;}
{int t1=X[0x3];{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;r0=(t1)&0xffffff;}
if(fz==0)goto L29dc7;
SPILL;return;
Lac3:;{u32 t1=r1;int t2=X[atx(t1)];int t3=lim(a);r1=(r1-1)&0xffffff;b=(i64)(t2)<<32;y0=t3;}
{u32 t1=r1;int t2=X[atx(t1)],t3=X[aty(t1)];r1=(r1+1)&0xffffff;{u64 q=((i64)y1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x1=t2;x0=t3;}
{int t1=X[aty(r1)];fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x0=t1;}
{{i64 s=b;int n=5;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{int t1=lim(a);u32 t2=r4;r4=(r4+n4)&0xffffff;{u64 q=((i64)y1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;X[tox(t2)]=t1;}
{int t1=lim(b);r2=(t1)&0xffffff;}
if(!((fe>>55)!=(fe>>63)))goto Lad8;
switch(S.over[13]){case 0x0:goto L1000aca;case 0xd0bc8:goto L2000aca;default:SPILL;S.trap(0xaca,S.over[13]);return;}
Lacb:;{{u32 s=(b>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2+1)&0xffffff;{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;x0=t2;}
{int t1=X[atx(r2)];a=((i64)x0<<32);y1=t1;}
{int t1=sx(b>>8);x1=t1;}
{int t1=X[atx(r4)];fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;y0=t1;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r4)];r0=(r0+n0)&0xffffff;fv=__builtin_add_overflow(a,((i64)y1*x1<<9),&a);fz=fe=a;x1=t2;b=(i64)(t3)<<32;}
{u32 t1=r1;int t2=X[aty(t1)];r1=(r1-1)&0xffffff;fv=b==INT64_MIN;b=(i64)(0-(u64)b);fz=fe=b;y1=t2;}
{int t1=y0;u32 t2=r5;r5=(r5+n5)&0xffffff;X[tox(t2)]=t1;}
switch(S.over[14]){case 0xd0cfb:goto L1000ad3;case 0xa38900:goto L2000ad3;default:SPILL;S.trap(0xad3,S.over[14]);return;}
Lad4:;{int t1=lim(a);fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;y0=t1;}
{int t1=X[atx(r0)],t2=X[aty(r0)];fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;x1=t1;x0=t2;}
switch(S.over[15]){case 0x0:goto L1000ad6;case 0xc0b0b:goto L2000ad6;default:SPILL;S.trap(0xad6,S.over[15]);return;}
Lad7:;goto La90;
Lad8:;{{u32 s=(b>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{u32 t1=r2;int t2=X[atx(t1)];int t3=lim(a);r2=(r2+1)&0xffffff;{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;x0=t2;y0=t3;}
{int t1=X[atx(r2)];a=((i64)x0<<32);y1=t1;}
{int t1=sx(b>>8);b=((i64)x1*y0<<9);fv=0;fz=fe=b;x1=t1;}
{fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;}
{int t1=y0;u32 t2=r5;r5=(r5+n5)&0xffffff;fv=__builtin_add_overflow(a,((i64)y1*x1<<9),&a);fz=fe=a;X[tox(t2)]=t1;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r0=(r0+n0)&0xffffff;r4=(r4-1)&0xffffff;x1=t2;y1=t4;}
switch(S.over[16]){case 0xd0c79:goto L1000adf;case 0x14d978:goto L2000adf;case 0x14d9be:goto L3000adf;default:SPILL;S.trap(0xadf,S.over[16]);return;}
Lae0:;switch(S.over[17]){case 0xc0cff:goto L1000ae0;case 0x42e0ea:goto L2000ae0;default:SPILL;S.trap(0xae0,S.over[17]);return;}
Lae1:;switch(S.over[18]){case 0x0:goto L1000ae1;case 0xc0a90:goto L2000ae1;default:SPILL;S.trap(0xae1,S.over[18]);return;}
Lae2:;{u32 t1=r4;int t2=X[atx(t1)];r4=(r4-1)&0xffffff;a=((i64)x1<<32);x1=t2;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);r4=(r4+1)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t2)<<32;y1=t3;}
if((fe>>55)!=(fe>>63)){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
if((fe>>55)!=(fe>>63))goto Laeb;
{int t1=lim(a);u32 t2=r0;int t3=y1;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;X[toy(r4)]=t3;}
{int t1=X[atx(r0)],t2=X[aty(r0)];b=(i64)(t1)<<32;a=(i64)(t2)<<32;}
{r1=(r1-1)&0xffffff;}
{r5=(r5-n5)&0xffffff;}
goto Laa7;
Laeb:;switch(S.over[19]){case 0xd0ced:goto L1000aeb;case 0xd0cf0:goto L2000aeb;case 0xd0cf4:goto L3000aeb;case 0x891800:goto L4000aeb;case 0x89182e:goto L5000aeb;default:SPILL;S.trap(0xaeb,S.over[19]);return;}
Laec:;{u32 t1=r1;int t2=X[atx(t1)];int t3=X[aty(r5)];r1=(r1+n1)&0xffffff;x0=t2;y1=t3;}
{u32 t1=r1;int t2=X[atx(t1)];int t3=lim(b);r1=(r1-1)&0xffffff;b=((i64)y1<<32);a=(i64)(t2)<<32;y0=t3;}
{u32 t1=r1;int t2=X[atx(t1)],t3=X[aty(t1)];r1=(r1+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x1=t2;x0=t3;}
{int t1=X[atx(r5)];fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;y1=t1;}
{{i64 s=a;int n=5;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{u32 t1=r1;int t2=X[aty(t1)];r1=(r1-n1)&0xffffff;{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;y0=t2;}
{int t1=lim(a);{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r2=(t1)&0xffffff;}
switch(S.over[20]){case 0x0:goto L1000af3;case 0xfdbeb:goto L2000af3;default:SPILL;S.trap(0xaf3,S.over[20]);return;}
Laf4:;{int t1=sx(b>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;X[toy(r5)]=t1;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2+1)&0xffffff;{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;x0=t2;}

{int t1=sx(a>>8);a=((i64)x0<<32);y1=t1;}
{int t1=X[atx(r2)];fv=__builtin_sub_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;x0=t1;}
{r1=(r1-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;}
{u32 t1=r5;int t2=X[aty(t1)];r5=(r5-n5)&0xffffff;x0=t2;}
{int t1=lim(a);a=((i64)x1*x0<<9);fv=0;fz=fe=a;x0=t1;}
{int t1=X[aty(r0)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;b=(i64)(t1)<<32;}
goto Laa7;
Lafe:;switch(S.over[21]){case 0x0:goto L1000afe;case 0xd0be6:goto L2000afe;default:SPILL;S.trap(0xafe,S.over[21]);return;}
Laff:;{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r5;int t4=X[aty(t3)];r0=(r0-1)&0xffffff;r5=(r5+1)&0xffffff;x0=t2;y0=t4;}
{x0=8323072;}
{int t1=x0;u32 t2=r0;u32 t3=r5;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r5=(r5+1)&0xffffff;X[tox(t2)]=t1;y0=t4;}
{int t1=X[0x2ce28];y0=t1;}
{u32 t1=r1;int t2=X[aty(t1)];r1=(r1-1)&0xffffff;x0=t2;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1-n1)&0xffffff;x1=t2;}
{u32 t1=r5;int t2=X[atx(t1)];r5=(r5-1)&0xffffff;a=(i64)(t2)<<32;}
{r5=(r5-1)&0xffffff;}
{int t1=y0;u32 t2=r5;r5=(r5-n5)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;X[toy(t2)]=t1;}
{int t1=X[aty(r0)];fv=__builtin_sub_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;b=(i64)(t1)<<32;}
goto Laa7;
Lb0b:;{r0=(r0+1)&0xffffff;}
{r1=(r1+n1)&0xffffff;}
{int t1=lim(b);X[toy(r4)]=t1;}
switch(S.over[22]){case 0x0:goto L1000b0e;case 0xc0afe:goto L2000b0e;default:SPILL;S.trap(0xb0e,S.over[22]);return;}
Lb0f:;switch(S.over[23]){case 0x0:goto L1000b0f;case 0xd0bf7:goto L2000b0f;default:SPILL;S.trap(0xb0f,S.over[23]);return;}
Lb10:;{r0=(r0-1)&0xffffff;}
{x0=8323072;}
{int t1=x0;u32 t2=r0;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=X[0x2ce28];x0=t1;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1-1)&0xffffff;a=(i64)(t2)<<32;}
{u32 t1=r1;int t2=X[atx(t1)],t3=X[aty(t1)];r1=(r1+1)&0xffffff;y1=t2;y0=t3;}
{u32 t1=r1;int t2=X[aty(t1)];r1=(r1-n1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;y0=t2;}
{{i64 s=a;int n=5;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{int t1=x0;u32 t2=r5;r5=(r5-n5)&0xffffff;X[toy(t2)]=t1;}
{int t1=lim(a);r2=(t1)&0xffffff;}
{r1=(r1-1)&0xffffff;}


{int t1=X[atx(r2)];a=((i64)x0*y1<<9);fv=0;fz=fe=a;x0=t1;}
{int t1=X[aty(r0)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;b=(i64)(t1)<<32;}
goto Laa7;
Lb21:;{r0=(r0-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;}
{r0=(r0-1)&0xffffff;}
{int t1=lim(b);{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;y0=t1;}
{int t1=X[atx(r0)],t2=X[aty(r0)];{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;x1=t1;x0=t2;}
{int t1=y0;u32 t2=r0;r0=(r0-1)&0xffffff;{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;X[toy(t2)]=t1;}
{int t1=X[atx(r0)],t2=X[aty(r0)];{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;y1=t1;y0=t2;}
{int t1=x1;X[toy(r0)]=t1;}
{int t1=y0;u32 t2=r0;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r0;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;}
{fv=__builtin_add_overflow(b,((i64)y1*524288<<9),&b);fz=fe=b;}
{fv=__builtin_add_overflow(b,((i64)y0*2097152<<9),&b);fz=fe=b;}
{fv=__builtin_add_overflow(b,((i64)x1*524288<<9),&b);fz=fe=b;}
{fv=__builtin_add_overflow(b,((i64)x1*2097152<<9),&b);fz=fe=b;}
{fv=__builtin_add_overflow(b,((i64)x0*2097152<<9),&b);fz=fe=b;}
{r0=(r0+1)&0xffffff;}
{u32 t1=r0;int t2=X[aty(t1)];r0=(r0-1)&0xffffff;x1=t2;}
goto Laab;
Lb32:;{u32 t1=r0;int t2=lim(b),t3=lim(a);r0=(r0-1)&0xffffff;{u64 q=b;fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;X[tox(t1)]=t2;X[toy(t1)]=t3;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0-n0)&0xffffff;x0=t2;}
{r0=(r0+1)&0xffffff;}
{int t1=lim(a);u32 t2=r0;int t3=X[aty(t2)];r0=(r0+1)&0xffffff;a=b;x1=t1;y0=t3;}
{int t1=X[atx(r0)],t2=X[aty(r0)];fv=__builtin_add_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;y1=t1;y0=t2;}
{u32 t1=r4;int t2=X[aty(t1)];r4=(r4-1)&0xffffff;b=(i64)(t2)<<32;}
goto Lb3c;
Lb39:;{r0=(r0+1)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)],t3=X[aty(t1)];r0=(r0+1)&0xffffff;y1=t2;y0=t3;}
{int t1=X[atx(r0)],t2=X[aty(r0)];b=(i64)(t1)<<32;a=(i64)(t2)<<32;}
Lb3c:;{u32 t1=r0;int t2=lim(b),t3=lim(a);r0=(r0-1)&0xffffff;{u64 q=((i64)y1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;X[tox(t1)]=t2;X[toy(t1)]=t3;}
{u32 t1=r0;int t2=y1,t3=y0;r0=(r0-1)&0xffffff;{u64 q=((i64)y0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;X[tox(t1)]=t2;X[toy(t1)]=t3;}
{int t1=lim(b);b=((i64)y1<<32);x1=t1;}
{int t1=X[atx(r0)];int t2=lim(a);a=((i64)y0<<32);x0=t1;y0=t2;}
{u32 t1=r4;int t2=X[aty(t1)];r4=(r4-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;y1=t2;}
{int t1=X[aty(r0)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;y0=t1;}
{int t1=lim(b);b=((i64)x0<<32);X[tox(r6)]=t1;}
{u32 t1=r4;int t2=X[aty(t1)];r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;y0=t2;}
if((fe>>55)!=(fe>>63)){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
goto Lab0;
Lb46:;{u32 t1=r0;int t2=X[atx(t1)];int t3=lim(a);r0=(r0+1)&0xffffff;x0=t2;y1=t3;}
{u32 t1=r4;int t2=X[aty(t1)];r4=(r4-n4)&0xffffff;fv=__builtin_add_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4-1)&0xffffff;x1=t2;}
{int t1=lim(b);u32 t2=r0;int t3=X[aty(t2)];r0=(r0-n0)&0xffffff;b=((i64)x1*y0<<9);fv=0;fz=fe=b;x0=t1;y1=t3;}
{int t1=X[aty(r4)];a=((i64)y0*x0<<9);fv=0;fz=fe=a;x1=t1;}
{{i64 s=a;int n=2;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+n4)&0xffffff;fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;y0=t2;}
{int t1=lim(a);{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;x0=t1;}
{fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x0=0;}
goto Laaa;
Lcff:;{r4=(r4-1)&0xffffff;}
{int t1=lim(a);u32 t2=r4;r4=(r4+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=X[atx(r0)],t2=X[aty(r0)];fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;x1=t1;x0=t2;}
goto La90;
L29dc7:;{int t1=X[0x2ce26];x0=t1;}
{int t1=X[0x2ce27];a=(i64)(t1)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;b=(i64)(8388607)<<32;}
if((fz<0)!=fv){a=((i64)x0<<32);}
{int t1=X[0x2f050];{u64 q=a;fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=t1;}
{a=((i64)x0<<32);}
{{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}

{int t1=lim(a);a=((i64)x0<<32);x1=t1;}
{{u64 q=b;fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=0;}
if((fz<0)!=fv){a=((i64)x0<<32);}

{int t1=lim(a);y1=t1;}
{u32 t1=r6;{u32&r=t1;r=agu(r,sx(0x1),m6);}r2=((int)t1)&0xffffff;}
{int t1=sx(n6);n2=(t1)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x29)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=X[aty(r6)];y0=t1;}
{a=((i64)y0<<32);}
{fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;}
{int t1=X[aty(r2)];fv=__builtin_add_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;x0=t1;}
{int t1=x0;b=(i64)(t1)<<32;}
{int t1=lim(a);u32 t2=r6;r6=agu(r6,sx(n6),m6);fv=__builtin_sub_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;X[toy(t2)]=t1;}
{int t1=X[aty(r6)];fv=__builtin_add_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;y0=t1;}
{a=((i64)y0<<32);}
lc29de3=63;if(!lc29de3)goto L29deb;
L29de5:;{int t1=lim(b);u32 t2=r2;r2=(r2+n2)&0xffffff;fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;X[toy(t2)]=t1;}
{int t1=X[aty(r2)];fv=__builtin_add_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;x0=t1;}
{int t1=x0;b=(i64)(t1)<<32;}
{int t1=lim(a);u32 t2=r6;r6=agu(r6,sx(n6),m6);fv=__builtin_sub_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;X[toy(t2)]=t1;}
{int t1=X[aty(r6)];fv=__builtin_add_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;y0=t1;}
{a=((i64)y0<<32);} E29de3:if(--lc29de3>0)goto L29de5;
L29deb:;{int t1=lim(b);u32 t2=r2;r2=(r2+n2)&0xffffff;X[toy(t2)]=t1;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x29)&0xffffff;}X[tox(t2)]=t1;}
SPILL;return;
L1000a78:;if(!((fe>>55)!=(fe>>63)))goto Laab; goto La79;
L1000a79:;goto Lac3;
L1000a7f:; goto La80;
L1000a88:; goto La89;
L1000a8f:;{SPILL;f_c73_1(S);FILL;} goto La90;
L1000a93:;if((fe>>55)!=(fe>>63))goto La99; goto La94;
L1000a99:;{SPILL;f_ced_1(S);FILL;} goto La9a;
L1000a9f:; goto Laa0;
L1000aa7:;goto Lb32;
L1000aa8:;goto Lb46;
L1000aaa:;goto Lb21;
L1000ab0:;{int t1=X[atx(r3)];int t2=lim(a);a=(i64)(t1)<<32;y0=t2;} Ea75:if(--lca75>0)goto La77; goto Lab1;
L1000ab1:; Ea71:if(--lca71>0)goto La73; goto Lab2;
L1000aca:; goto Lacb;
L1000ad3:;{SPILL;f_cfb_1(S);FILL;} goto Lad4;
L1000ad6:; goto Lad7;
L1000adf:;{SPILL;f_c79_1(S);FILL;} goto Lae0;
L1000ae0:;goto Lcff;
L1000ae1:; goto Lae2;
L1000aeb:;{SPILL;f_ced_1(S);FILL;} goto Laec;
L1000af3:; goto Laf4;
L1000afe:; goto Laff;
L1000b0e:; goto Lb0f;
L1000b0f:; goto Lb10;
L2000a78:;if(!((fe>>55)!=(fe>>63)))goto Lb39; goto La79;
L2000a79:;{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r5;int t4=X[aty(t3)];r1=(r1-1)&0xffffff;r5=(r5+1)&0xffffff;{u64 q=((i64)y1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t2)<<32;y0=t4;} goto La7a;
L2000a7f:;{SPILL;f_bb9_1(S);FILL;} goto La80;
L2000a88:;goto Lb0b;
L2000a8f:;{int t1=X[atx(r0)],t2=X[aty(r0)];{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x1=t1;x0=t2;} goto La90;
L2000a93:;if((fe>>55)!=(fe>>63))goto Laeb; goto La94;
L2000a99:;{SPILL;f_cf0_1(S);FILL;} goto La9a;
L2000a9f:;if((fe>>55)!=(fe>>63)){SPILL;f_bd7_1(S);FILL;} goto Laa0;
L2000aa7:;{u32 t1=r0;int t2=lim(b),t3=lim(a);r0=(r0-1)&0xffffff;{u64 q=b;fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;X[tox(t1)]=t2;X[toy(t1)]=t3;} goto Laa8;
L2000aa8:;{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r4=(r4-1)&0xffffff;x0=t2;y0=t4;} goto Laa9;
L2000aaa:;{u32 t1=r0;int t2=X[aty(t1)];r0=(r0-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;x1=t2;} goto Laab;
L2000ab0:;{int t1=X[atx(r3)];int t2=lim(a);u32 t3=r6;r6=agu(r6,sx(1),m6);a=(i64)(t1)<<32;X[toy(t3)]=t2;} goto Ea75; goto Lab1;
L2000ab1:;{int t1=y0;u32 t2=r6;r6=agu(r6,sx(1),m6);X[toy(t2)]=t1;} goto Ea71; goto Lab2;
L2000aca:;{SPILL;f_bc8_1(S);FILL;} goto Lacb;
L2000ad3:;{u32 t1=r1;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r4;r1=(r1+n1)&0xffffff;r4=(r4-1)&0xffffff;x0=t2;X[toy(t4)]=t3;} goto Lad4;
L2000ad6:;goto Lb0b;
L2000adf:;{int t1=lim(a);u32 t2=r1;int t3=X[aty(t2)];r1=(r1+1)&0xffffff;{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x1=t1;y0=t3;} goto Lae0;
L2000ae0:;{int t1=X[atx(r0)],t2=X[aty(r0)];fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;x1=t1;x0=t2;} goto Lae1;
L2000ae1:;goto La90;
L2000aeb:;{SPILL;f_cf0_1(S);FILL;} goto Laec;
L2000af3:;if((fe>>55)!=(fe>>63)){SPILL;f_beb_1(S);FILL;} goto Laf4;
L2000afe:;{SPILL;f_be6_1(S);FILL;} goto Laff;
L2000b0e:;goto Lafe;
L2000b0f:;{SPILL;f_bf7_1(S);FILL;} goto Lb10;
L3000a8f:;{int t1=X[atx(r0)],t2=X[aty(r0)];fv=__builtin_sub_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;x1=t1;x0=t2;} goto La90;
L3000a99:;{SPILL;f_cf4_2(S);FILL;} goto La9a;
L3000adf:;{int t1=lim(a);u32 t2=r1;int t3=X[aty(t2)];r1=(r1+1)&0xffffff;fv=__builtin_sub_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;x1=t1;y0=t3;} goto Lae0;
L3000aeb:;{SPILL;f_cf4_2(S);FILL;} goto Laec;
L4000a99:;{int t1=lim(a);u32 t2=r0;int t3=y1;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;X[toy(r4)]=t3;} goto La9a;
L4000aeb:;{int t1=lim(a);u32 t2=r0;int t3=y1;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;X[toy(r4)]=t3;} goto Laec;
L5000a99:;{int t1=lim(a);u32 t2=r0;int t3=y1;r0=(r0+1)&0xffffff;fv=b==INT64_MIN;b=mag(b);fz=fe=b;X[tox(t2)]=t1;X[toy(r4)]=t3;} goto La9a;
L5000aeb:;{int t1=lim(a);u32 t2=r0;int t3=y1;r0=(r0+1)&0xffffff;fv=b==INT64_MIN;b=mag(b);fz=fe=b;X[tox(t2)]=t1;X[toy(r4)]=t3;} goto Laec;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r6=r6;S.n0=n0;S.n1=n1;S.n2=n2;S.n4=n4;S.n5=n5;S.n6=n6;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r6=S.r6;n0=S.n0;n1=S.n1;n2=S.n2;n4=S.n4;n5=S.n5;n6=S.n6;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_a8a_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r6=S.r6;u32 n0=S.n0;u32 n1=S.n1;u32 n2=S.n2;u32 n4=S.n4;u32 n5=S.n5;u32 n6=S.n6;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc29de3=0;
{u32 t1=r5;int t2=X[atx(t1)];r5=(r5-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;a=rnd(a,0);fz=fe=a;y0=t2;}
if(fz==0){b=((i64)y0<<32);}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;fv=b==INT64_MIN;b=(i64)(0-(u64)b);fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r1=(r1+n1)&0xffffff;r4=(r4-1)&0xffffff;{u64 q=((i64)x1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x0=t2;y0=t4;}
{int t1=y1;u32 t2=r5;r5=(r5+n5)&0xffffff;fv=__builtin_add_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;X[tox(t2)]=t1;}
switch(S.over[4]){case 0xd0c73:goto L1000a8f;case 0x42e058:goto L2000a8f;case 0x42e0be:goto L3000a8f;default:SPILL;S.trap(0xa8f,S.over[4]);return;}
La90:;{u32 t1=r4;int t2=X[atx(t1)];r4=(r4-1)&0xffffff;a=((i64)x1<<32);x1=t2;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);r4=(r4+1)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t2)<<32;y1=t3;}
if((fe>>55)!=(fe>>63)){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
switch(S.over[5]){case 0xeda99:goto L1000a93;case 0xedaeb:goto L2000a93;default:SPILL;S.trap(0xa93,S.over[5]);return;}
La94:;{int t1=lim(a);u32 t2=r0;int t3=y1;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;X[toy(r4)]=t3;}
{int t1=X[atx(r0)],t2=X[aty(r0)];b=(i64)(t1)<<32;a=(i64)(t2)<<32;}
{r1=(r1-1)&0xffffff;}
{r5=(r5-n5)&0xffffff;}
goto Laa7;
La99:;switch(S.over[6]){case 0xd0ced:goto L1000a99;case 0xd0cf0:goto L2000a99;case 0xd0cf4:goto L3000a99;case 0x891800:goto L4000a99;case 0x89182e:goto L5000a99;default:SPILL;S.trap(0xa99,S.over[6]);return;}
La9a:;{u32 t1=r1;int t2=X[atx(t1)];int t3=X[aty(r5)];r1=(r1+n1)&0xffffff;x0=t2;y0=t3;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(b);r5=(r5+1)&0xffffff;b=((i64)y0<<32);x1=t2;y0=t3;}
{u32 t1=r5;int t2=X[aty(t1)];r5=(r5+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;y0=t2;}
{u32 t1=r1;int t2=X[aty(t1)];r1=(r1-1)&0xffffff;{u64 q=((i64)x1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;a=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)],t3=X[aty(t1)];r5=(r5-1)&0xffffff;{u64 q=((i64)x1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x1=t2;x0=t3;}
switch(S.over[7]){case 0x0:goto L1000a9f;case 0xfdbd7:goto L2000a9f;default:SPILL;S.trap(0xa9f,S.over[7]);return;}
Laa0:;{int t1=sx(b>>32);b=((i64)x0<<32);y1=t1;}
{u32 t1=r5;int t2=X[atx(t1)];r5=(r5-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;b=rnd(b,0);fz=fe=b;y0=t2;}
if(fz==0){a=((i64)y0<<32);}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1-n1)&0xffffff;{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t2;}
{int t1=X[aty(r0)];fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;b=(i64)(t1)<<32;}
{int t1=y1;u32 t2=r5;r5=(r5-n5)&0xffffff;X[toy(t2)]=t1;}
Laa7:;switch(S.over[8]){case 0xc0b32:goto L1000aa7;case 0x4b5014:goto L2000aa7;default:SPILL;S.trap(0xaa7,S.over[8]);return;}
Laa8:;switch(S.over[9]){case 0xc0b46:goto L1000aa8;case 0xe09800:goto L2000aa8;default:SPILL;S.trap(0xaa8,S.over[9]);return;}
Laa9:;{int t1=lim(a);u32 t2=r0;int t3=X[aty(t2)];r0=(r0-n0)&0xffffff;{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x1=t1;y0=t3;}
Laaa:;switch(S.over[10]){case 0xc0b21:goto L1000aaa;case 0x4dd0aa:goto L2000aaa;default:SPILL;S.trap(0xaaa,S.over[10]);return;}
Laab:;{u32 t1=r0;int t2=X[atx(t1)],t3=X[aty(t1)];r0=(r0+1)&0xffffff;a=((i64)x1<<32);y1=t2;y0=t3;}
{int t1=lim(b);int t2=lim(b);u32 t3=r0;r0=(r0-1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)y1*x1<<9),&a);fz=fe=a;x0=t1;X[toy(t3)]=t2;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r4=(r4-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;b=(i64)(t2)<<32;y1=t4;}
{int t1=x1;u32 t2=r0;u32 t3=r4;int t4=X[aty(t3)];r0=(r0-1)&0xffffff;r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;X[tox(t2)]=t1;y0=t4;}
if((fe>>55)!=(fe>>63)){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
Lab0:;switch(S.over[11]){case 0x18a300:goto L1000ab0;case 0xbac300:goto L2000ab0;default:SPILL;S.trap(0xab0,S.over[11]);return;}
Lab1:;switch(S.over[12]){case 0x0:goto L1000ab1;case 0x4e5e00:goto L2000ab1;default:SPILL;S.trap(0xab1,S.over[12]);return;}
Lab2:;{r4=(r4+n4)&0xffffff;}
{int t1=X[aty(r4)];y0=t1;}
{int t1=y0;u32 t2=r0;{u32&r=t2;r=(r+0xc)&0xffffff;}X[toy(t2)]=t1;}
{int t1=Y[0x904];x0=t1;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0xe)&0xffffff;}X[tox(t2)]=t1;}
{int t1=Y[0x907];x0=t1;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0xe)&0xffffff;}X[toy(t2)]=t1;}
{int t1=X[0x2ce2d];a=(i64)(t1)<<32;}
{x0=2;}
{int t1=X[0x3];{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;r0=(t1)&0xffffff;}
if(fz==0)goto L29dc7;
SPILL;return;
Laeb:;switch(S.over[19]){case 0xd0ced:goto L1000aeb;case 0xd0cf0:goto L2000aeb;case 0xd0cf4:goto L3000aeb;case 0x891800:goto L4000aeb;case 0x89182e:goto L5000aeb;default:SPILL;S.trap(0xaeb,S.over[19]);return;}
Laec:;{u32 t1=r1;int t2=X[atx(t1)];int t3=X[aty(r5)];r1=(r1+n1)&0xffffff;x0=t2;y1=t3;}
{u32 t1=r1;int t2=X[atx(t1)];int t3=lim(b);r1=(r1-1)&0xffffff;b=((i64)y1<<32);a=(i64)(t2)<<32;y0=t3;}
{u32 t1=r1;int t2=X[atx(t1)],t3=X[aty(t1)];r1=(r1+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x1=t2;x0=t3;}
{int t1=X[atx(r5)];fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;y1=t1;}
{{i64 s=a;int n=5;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{u32 t1=r1;int t2=X[aty(t1)];r1=(r1-n1)&0xffffff;{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;y0=t2;}
{int t1=lim(a);{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r2=(t1)&0xffffff;}
switch(S.over[20]){case 0x0:goto L1000af3;case 0xfdbeb:goto L2000af3;default:SPILL;S.trap(0xaf3,S.over[20]);return;}
Laf4:;{int t1=sx(b>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;X[toy(r5)]=t1;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2+1)&0xffffff;{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;x0=t2;}

{int t1=sx(a>>8);a=((i64)x0<<32);y1=t1;}
{int t1=X[atx(r2)];fv=__builtin_sub_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;x0=t1;}
{r1=(r1-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;}
{u32 t1=r5;int t2=X[aty(t1)];r5=(r5-n5)&0xffffff;x0=t2;}
{int t1=lim(a);a=((i64)x1*x0<<9);fv=0;fz=fe=a;x0=t1;}
{int t1=X[aty(r0)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;b=(i64)(t1)<<32;}
goto Laa7;
Lb21:;{r0=(r0-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;}
{r0=(r0-1)&0xffffff;}
{int t1=lim(b);{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;y0=t1;}
{int t1=X[atx(r0)],t2=X[aty(r0)];{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;x1=t1;x0=t2;}
{int t1=y0;u32 t2=r0;r0=(r0-1)&0xffffff;{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;X[toy(t2)]=t1;}
{int t1=X[atx(r0)],t2=X[aty(r0)];{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;y1=t1;y0=t2;}
{int t1=x1;X[toy(r0)]=t1;}
{int t1=y0;u32 t2=r0;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r0;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;}
{fv=__builtin_add_overflow(b,((i64)y1*524288<<9),&b);fz=fe=b;}
{fv=__builtin_add_overflow(b,((i64)y0*2097152<<9),&b);fz=fe=b;}
{fv=__builtin_add_overflow(b,((i64)x1*524288<<9),&b);fz=fe=b;}
{fv=__builtin_add_overflow(b,((i64)x1*2097152<<9),&b);fz=fe=b;}
{fv=__builtin_add_overflow(b,((i64)x0*2097152<<9),&b);fz=fe=b;}
{r0=(r0+1)&0xffffff;}
{u32 t1=r0;int t2=X[aty(t1)];r0=(r0-1)&0xffffff;x1=t2;}
goto Laab;
Lb32:;{u32 t1=r0;int t2=lim(b),t3=lim(a);r0=(r0-1)&0xffffff;{u64 q=b;fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;X[tox(t1)]=t2;X[toy(t1)]=t3;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0-n0)&0xffffff;x0=t2;}
{r0=(r0+1)&0xffffff;}
{int t1=lim(a);u32 t2=r0;int t3=X[aty(t2)];r0=(r0+1)&0xffffff;a=b;x1=t1;y0=t3;}
{int t1=X[atx(r0)],t2=X[aty(r0)];fv=__builtin_add_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;y1=t1;y0=t2;}
{u32 t1=r4;int t2=X[aty(t1)];r4=(r4-1)&0xffffff;b=(i64)(t2)<<32;}
goto Lb3c;
Lb3c:;{u32 t1=r0;int t2=lim(b),t3=lim(a);r0=(r0-1)&0xffffff;{u64 q=((i64)y1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;X[tox(t1)]=t2;X[toy(t1)]=t3;}
{u32 t1=r0;int t2=y1,t3=y0;r0=(r0-1)&0xffffff;{u64 q=((i64)y0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;X[tox(t1)]=t2;X[toy(t1)]=t3;}
{int t1=lim(b);b=((i64)y1<<32);x1=t1;}
{int t1=X[atx(r0)];int t2=lim(a);a=((i64)y0<<32);x0=t1;y0=t2;}
{u32 t1=r4;int t2=X[aty(t1)];r4=(r4-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;y1=t2;}
{int t1=X[aty(r0)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;y0=t1;}
{int t1=lim(b);b=((i64)x0<<32);X[tox(r6)]=t1;}
{u32 t1=r4;int t2=X[aty(t1)];r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;y0=t2;}
if((fe>>55)!=(fe>>63)){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
goto Lab0;
Lb46:;{u32 t1=r0;int t2=X[atx(t1)];int t3=lim(a);r0=(r0+1)&0xffffff;x0=t2;y1=t3;}
{u32 t1=r4;int t2=X[aty(t1)];r4=(r4-n4)&0xffffff;fv=__builtin_add_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4-1)&0xffffff;x1=t2;}
{int t1=lim(b);u32 t2=r0;int t3=X[aty(t2)];r0=(r0-n0)&0xffffff;b=((i64)x1*y0<<9);fv=0;fz=fe=b;x0=t1;y1=t3;}
{int t1=X[aty(r4)];a=((i64)y0*x0<<9);fv=0;fz=fe=a;x1=t1;}
{{i64 s=a;int n=2;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+n4)&0xffffff;fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;y0=t2;}
{int t1=lim(a);{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;x0=t1;}
{fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x0=0;}
goto Laaa;
L29dc7:;{int t1=X[0x2ce26];x0=t1;}
{int t1=X[0x2ce27];a=(i64)(t1)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;b=(i64)(8388607)<<32;}
if((fz<0)!=fv){a=((i64)x0<<32);}
{int t1=X[0x2f050];{u64 q=a;fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=t1;}
{a=((i64)x0<<32);}
{{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}

{int t1=lim(a);a=((i64)x0<<32);x1=t1;}
{{u64 q=b;fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=0;}
if((fz<0)!=fv){a=((i64)x0<<32);}

{int t1=lim(a);y1=t1;}
{u32 t1=r6;{u32&r=t1;r=agu(r,sx(0x1),m6);}r2=((int)t1)&0xffffff;}
{int t1=sx(n6);n2=(t1)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x29)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=X[aty(r6)];y0=t1;}
{a=((i64)y0<<32);}
{fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;}
{int t1=X[aty(r2)];fv=__builtin_add_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;x0=t1;}
{int t1=x0;b=(i64)(t1)<<32;}
{int t1=lim(a);u32 t2=r6;r6=agu(r6,sx(n6),m6);fv=__builtin_sub_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;X[toy(t2)]=t1;}
{int t1=X[aty(r6)];fv=__builtin_add_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;y0=t1;}
{a=((i64)y0<<32);}
lc29de3=63;if(!lc29de3)goto L29deb;
L29de5:;{int t1=lim(b);u32 t2=r2;r2=(r2+n2)&0xffffff;fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;X[toy(t2)]=t1;}
{int t1=X[aty(r2)];fv=__builtin_add_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;x0=t1;}
{int t1=x0;b=(i64)(t1)<<32;}
{int t1=lim(a);u32 t2=r6;r6=agu(r6,sx(n6),m6);fv=__builtin_sub_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;X[toy(t2)]=t1;}
{int t1=X[aty(r6)];fv=__builtin_add_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;y0=t1;}
{a=((i64)y0<<32);} E29de3:if(--lc29de3>0)goto L29de5;
L29deb:;{int t1=lim(b);u32 t2=r2;r2=(r2+n2)&0xffffff;X[toy(t2)]=t1;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x29)&0xffffff;}X[tox(t2)]=t1;}
SPILL;return;
L1000a8f:;{SPILL;f_c73_1(S);FILL;} goto La90;
L1000a93:;if((fe>>55)!=(fe>>63))goto La99; goto La94;
L1000a99:;{SPILL;f_ced_1(S);FILL;} goto La9a;
L1000a9f:; goto Laa0;
L1000aa7:;goto Lb32;
L1000aa8:;goto Lb46;
L1000aaa:;goto Lb21;
L1000ab0:;{int t1=X[atx(r3)];int t2=lim(a);a=(i64)(t1)<<32;y0=t2;} goto Lab1;
L1000ab1:; goto Lab2;
L1000aeb:;{SPILL;f_ced_1(S);FILL;} goto Laec;
L1000af3:; goto Laf4;
L2000a8f:;{int t1=X[atx(r0)],t2=X[aty(r0)];{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x1=t1;x0=t2;} goto La90;
L2000a93:;if((fe>>55)!=(fe>>63))goto Laeb; goto La94;
L2000a99:;{SPILL;f_cf0_1(S);FILL;} goto La9a;
L2000a9f:;if((fe>>55)!=(fe>>63)){SPILL;f_bd7_1(S);FILL;} goto Laa0;
L2000aa7:;{u32 t1=r0;int t2=lim(b),t3=lim(a);r0=(r0-1)&0xffffff;{u64 q=b;fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;X[tox(t1)]=t2;X[toy(t1)]=t3;} goto Laa8;
L2000aa8:;{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r4=(r4-1)&0xffffff;x0=t2;y0=t4;} goto Laa9;
L2000aaa:;{u32 t1=r0;int t2=X[aty(t1)];r0=(r0-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;x1=t2;} goto Laab;
L2000ab0:;{int t1=X[atx(r3)];int t2=lim(a);u32 t3=r6;r6=agu(r6,sx(1),m6);a=(i64)(t1)<<32;X[toy(t3)]=t2;} goto Lab1;
L2000ab1:;{int t1=y0;u32 t2=r6;r6=agu(r6,sx(1),m6);X[toy(t2)]=t1;} goto Lab2;
L2000aeb:;{SPILL;f_cf0_1(S);FILL;} goto Laec;
L2000af3:;if((fe>>55)!=(fe>>63)){SPILL;f_beb_1(S);FILL;} goto Laf4;
L3000a8f:;{int t1=X[atx(r0)],t2=X[aty(r0)];fv=__builtin_sub_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;x1=t1;x0=t2;} goto La90;
L3000a99:;{SPILL;f_cf4_2(S);FILL;} goto La9a;
L3000aeb:;{SPILL;f_cf4_2(S);FILL;} goto Laec;
L4000a99:;{int t1=lim(a);u32 t2=r0;int t3=y1;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;X[toy(r4)]=t3;} goto La9a;
L4000aeb:;{int t1=lim(a);u32 t2=r0;int t3=y1;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;X[toy(r4)]=t3;} goto Laec;
L5000a99:;{int t1=lim(a);u32 t2=r0;int t3=y1;r0=(r0+1)&0xffffff;fv=b==INT64_MIN;b=mag(b);fz=fe=b;X[tox(t2)]=t1;X[toy(r4)]=t3;} goto La9a;
L5000aeb:;{int t1=lim(a);u32 t2=r0;int t3=y1;r0=(r0+1)&0xffffff;fv=b==INT64_MIN;b=mag(b);fz=fe=b;X[tox(t2)]=t1;X[toy(r4)]=t3;} goto Laec;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r6=r6;S.n0=n0;S.n1=n1;S.n2=n2;S.n4=n4;S.n5=n5;S.n6=n6;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r6=S.r6;n0=S.n0;n1=S.n1;n2=S.n2;n4=S.n4;n5=S.n5;n6=S.n6;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_a99_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r6=S.r6;u32 n0=S.n0;u32 n1=S.n1;u32 n2=S.n2;u32 n4=S.n4;u32 n5=S.n5;u32 n6=S.n6;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc29de3=0;
switch(S.over[6]){case 0xd0ced:goto L1000a99;case 0xd0cf0:goto L2000a99;case 0xd0cf4:goto L3000a99;case 0x891800:goto L4000a99;case 0x89182e:goto L5000a99;default:SPILL;S.trap(0xa99,S.over[6]);return;}
La9a:;{u32 t1=r1;int t2=X[atx(t1)];int t3=X[aty(r5)];r1=(r1+n1)&0xffffff;x0=t2;y0=t3;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(b);r5=(r5+1)&0xffffff;b=((i64)y0<<32);x1=t2;y0=t3;}
{u32 t1=r5;int t2=X[aty(t1)];r5=(r5+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;y0=t2;}
{u32 t1=r1;int t2=X[aty(t1)];r1=(r1-1)&0xffffff;{u64 q=((i64)x1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;a=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)],t3=X[aty(t1)];r5=(r5-1)&0xffffff;{u64 q=((i64)x1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x1=t2;x0=t3;}
switch(S.over[7]){case 0x0:goto L1000a9f;case 0xfdbd7:goto L2000a9f;default:SPILL;S.trap(0xa9f,S.over[7]);return;}
Laa0:;{int t1=sx(b>>32);b=((i64)x0<<32);y1=t1;}
{u32 t1=r5;int t2=X[atx(t1)];r5=(r5-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;b=rnd(b,0);fz=fe=b;y0=t2;}
if(fz==0){a=((i64)y0<<32);}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1-n1)&0xffffff;{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t2;}
{int t1=X[aty(r0)];fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;b=(i64)(t1)<<32;}
{int t1=y1;u32 t2=r5;r5=(r5-n5)&0xffffff;X[toy(t2)]=t1;}
switch(S.over[8]){case 0xc0b32:goto L1000aa7;case 0x4b5014:goto L2000aa7;default:SPILL;S.trap(0xaa7,S.over[8]);return;}
Laa8:;switch(S.over[9]){case 0xc0b46:goto L1000aa8;case 0xe09800:goto L2000aa8;default:SPILL;S.trap(0xaa8,S.over[9]);return;}
Laa9:;{int t1=lim(a);u32 t2=r0;int t3=X[aty(t2)];r0=(r0-n0)&0xffffff;{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x1=t1;y0=t3;}
Laaa:;switch(S.over[10]){case 0xc0b21:goto L1000aaa;case 0x4dd0aa:goto L2000aaa;default:SPILL;S.trap(0xaaa,S.over[10]);return;}
Laab:;{u32 t1=r0;int t2=X[atx(t1)],t3=X[aty(t1)];r0=(r0+1)&0xffffff;a=((i64)x1<<32);y1=t2;y0=t3;}
{int t1=lim(b);int t2=lim(b);u32 t3=r0;r0=(r0-1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)y1*x1<<9),&a);fz=fe=a;x0=t1;X[toy(t3)]=t2;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r4=(r4-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;b=(i64)(t2)<<32;y1=t4;}
{int t1=x1;u32 t2=r0;u32 t3=r4;int t4=X[aty(t3)];r0=(r0-1)&0xffffff;r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;X[tox(t2)]=t1;y0=t4;}
if((fe>>55)!=(fe>>63)){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
Lab0:;switch(S.over[11]){case 0x18a300:goto L1000ab0;case 0xbac300:goto L2000ab0;default:SPILL;S.trap(0xab0,S.over[11]);return;}
Lab1:;switch(S.over[12]){case 0x0:goto L1000ab1;case 0x4e5e00:goto L2000ab1;default:SPILL;S.trap(0xab1,S.over[12]);return;}
Lab2:;{r4=(r4+n4)&0xffffff;}
{int t1=X[aty(r4)];y0=t1;}
{int t1=y0;u32 t2=r0;{u32&r=t2;r=(r+0xc)&0xffffff;}X[toy(t2)]=t1;}
{int t1=Y[0x904];x0=t1;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0xe)&0xffffff;}X[tox(t2)]=t1;}
{int t1=Y[0x907];x0=t1;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0xe)&0xffffff;}X[toy(t2)]=t1;}
{int t1=X[0x2ce2d];a=(i64)(t1)<<32;}
{x0=2;}
{int t1=X[0x3];{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;r0=(t1)&0xffffff;}
if(fz==0)goto L29dc7;
SPILL;return;
Lb21:;{r0=(r0-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;}
{r0=(r0-1)&0xffffff;}
{int t1=lim(b);{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;y0=t1;}
{int t1=X[atx(r0)],t2=X[aty(r0)];{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;x1=t1;x0=t2;}
{int t1=y0;u32 t2=r0;r0=(r0-1)&0xffffff;{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;X[toy(t2)]=t1;}
{int t1=X[atx(r0)],t2=X[aty(r0)];{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;y1=t1;y0=t2;}
{int t1=x1;X[toy(r0)]=t1;}
{int t1=y0;u32 t2=r0;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r0;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;}
{fv=__builtin_add_overflow(b,((i64)y1*524288<<9),&b);fz=fe=b;}
{fv=__builtin_add_overflow(b,((i64)y0*2097152<<9),&b);fz=fe=b;}
{fv=__builtin_add_overflow(b,((i64)x1*524288<<9),&b);fz=fe=b;}
{fv=__builtin_add_overflow(b,((i64)x1*2097152<<9),&b);fz=fe=b;}
{fv=__builtin_add_overflow(b,((i64)x0*2097152<<9),&b);fz=fe=b;}
{r0=(r0+1)&0xffffff;}
{u32 t1=r0;int t2=X[aty(t1)];r0=(r0-1)&0xffffff;x1=t2;}
goto Laab;
Lb32:;{u32 t1=r0;int t2=lim(b),t3=lim(a);r0=(r0-1)&0xffffff;{u64 q=b;fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;X[tox(t1)]=t2;X[toy(t1)]=t3;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0-n0)&0xffffff;x0=t2;}
{r0=(r0+1)&0xffffff;}
{int t1=lim(a);u32 t2=r0;int t3=X[aty(t2)];r0=(r0+1)&0xffffff;a=b;x1=t1;y0=t3;}
{int t1=X[atx(r0)],t2=X[aty(r0)];fv=__builtin_add_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;y1=t1;y0=t2;}
{u32 t1=r4;int t2=X[aty(t1)];r4=(r4-1)&0xffffff;b=(i64)(t2)<<32;}
goto Lb3c;
Lb3c:;{u32 t1=r0;int t2=lim(b),t3=lim(a);r0=(r0-1)&0xffffff;{u64 q=((i64)y1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;X[tox(t1)]=t2;X[toy(t1)]=t3;}
{u32 t1=r0;int t2=y1,t3=y0;r0=(r0-1)&0xffffff;{u64 q=((i64)y0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;X[tox(t1)]=t2;X[toy(t1)]=t3;}
{int t1=lim(b);b=((i64)y1<<32);x1=t1;}
{int t1=X[atx(r0)];int t2=lim(a);a=((i64)y0<<32);x0=t1;y0=t2;}
{u32 t1=r4;int t2=X[aty(t1)];r4=(r4-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;y1=t2;}
{int t1=X[aty(r0)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;y0=t1;}
{int t1=lim(b);b=((i64)x0<<32);X[tox(r6)]=t1;}
{u32 t1=r4;int t2=X[aty(t1)];r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;y0=t2;}
if((fe>>55)!=(fe>>63)){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
goto Lab0;
Lb46:;{u32 t1=r0;int t2=X[atx(t1)];int t3=lim(a);r0=(r0+1)&0xffffff;x0=t2;y1=t3;}
{u32 t1=r4;int t2=X[aty(t1)];r4=(r4-n4)&0xffffff;fv=__builtin_add_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4-1)&0xffffff;x1=t2;}
{int t1=lim(b);u32 t2=r0;int t3=X[aty(t2)];r0=(r0-n0)&0xffffff;b=((i64)x1*y0<<9);fv=0;fz=fe=b;x0=t1;y1=t3;}
{int t1=X[aty(r4)];a=((i64)y0*x0<<9);fv=0;fz=fe=a;x1=t1;}
{{i64 s=a;int n=2;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+n4)&0xffffff;fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;y0=t2;}
{int t1=lim(a);{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;x0=t1;}
{fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x0=0;}
goto Laaa;
L29dc7:;{int t1=X[0x2ce26];x0=t1;}
{int t1=X[0x2ce27];a=(i64)(t1)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;b=(i64)(8388607)<<32;}
if((fz<0)!=fv){a=((i64)x0<<32);}
{int t1=X[0x2f050];{u64 q=a;fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=t1;}
{a=((i64)x0<<32);}
{{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}

{int t1=lim(a);a=((i64)x0<<32);x1=t1;}
{{u64 q=b;fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=0;}
if((fz<0)!=fv){a=((i64)x0<<32);}

{int t1=lim(a);y1=t1;}
{u32 t1=r6;{u32&r=t1;r=agu(r,sx(0x1),m6);}r2=((int)t1)&0xffffff;}
{int t1=sx(n6);n2=(t1)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x29)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=X[aty(r6)];y0=t1;}
{a=((i64)y0<<32);}
{fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;}
{int t1=X[aty(r2)];fv=__builtin_add_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;x0=t1;}
{int t1=x0;b=(i64)(t1)<<32;}
{int t1=lim(a);u32 t2=r6;r6=agu(r6,sx(n6),m6);fv=__builtin_sub_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;X[toy(t2)]=t1;}
{int t1=X[aty(r6)];fv=__builtin_add_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;y0=t1;}
{a=((i64)y0<<32);}
lc29de3=63;if(!lc29de3)goto L29deb;
L29de5:;{int t1=lim(b);u32 t2=r2;r2=(r2+n2)&0xffffff;fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;X[toy(t2)]=t1;}
{int t1=X[aty(r2)];fv=__builtin_add_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;x0=t1;}
{int t1=x0;b=(i64)(t1)<<32;}
{int t1=lim(a);u32 t2=r6;r6=agu(r6,sx(n6),m6);fv=__builtin_sub_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;X[toy(t2)]=t1;}
{int t1=X[aty(r6)];fv=__builtin_add_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;y0=t1;}
{a=((i64)y0<<32);} E29de3:if(--lc29de3>0)goto L29de5;
L29deb:;{int t1=lim(b);u32 t2=r2;r2=(r2+n2)&0xffffff;X[toy(t2)]=t1;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x29)&0xffffff;}X[tox(t2)]=t1;}
SPILL;return;
L1000a99:;{SPILL;f_ced_1(S);FILL;} goto La9a;
L1000a9f:; goto Laa0;
L1000aa7:;goto Lb32;
L1000aa8:;goto Lb46;
L1000aaa:;goto Lb21;
L1000ab0:;{int t1=X[atx(r3)];int t2=lim(a);a=(i64)(t1)<<32;y0=t2;} goto Lab1;
L1000ab1:; goto Lab2;
L2000a99:;{SPILL;f_cf0_1(S);FILL;} goto La9a;
L2000a9f:;if((fe>>55)!=(fe>>63)){SPILL;f_bd7_1(S);FILL;} goto Laa0;
L2000aa7:;{u32 t1=r0;int t2=lim(b),t3=lim(a);r0=(r0-1)&0xffffff;{u64 q=b;fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;X[tox(t1)]=t2;X[toy(t1)]=t3;} goto Laa8;
L2000aa8:;{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r4=(r4-1)&0xffffff;x0=t2;y0=t4;} goto Laa9;
L2000aaa:;{u32 t1=r0;int t2=X[aty(t1)];r0=(r0-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;x1=t2;} goto Laab;
L2000ab0:;{int t1=X[atx(r3)];int t2=lim(a);u32 t3=r6;r6=agu(r6,sx(1),m6);a=(i64)(t1)<<32;X[toy(t3)]=t2;} goto Lab1;
L2000ab1:;{int t1=y0;u32 t2=r6;r6=agu(r6,sx(1),m6);X[toy(t2)]=t1;} goto Lab2;
L3000a99:;{SPILL;f_cf4_2(S);FILL;} goto La9a;
L4000a99:;{int t1=lim(a);u32 t2=r0;int t3=y1;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;X[toy(r4)]=t3;} goto La9a;
L5000a99:;{int t1=lim(a);u32 t2=r0;int t3=y1;r0=(r0+1)&0xffffff;fv=b==INT64_MIN;b=mag(b);fz=fe=b;X[tox(t2)]=t1;X[toy(r4)]=t3;} goto La9a;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_ac2_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r6=r6;S.n0=n0;S.n1=n1;S.n2=n2;S.n4=n4;S.n5=n5;S.n6=n6;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r6=S.r6;n0=S.n0;n1=S.n1;n2=S.n2;n4=S.n4;n5=S.n5;n6=S.n6;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_ac3_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r6=S.r6;u32 n0=S.n0;u32 n1=S.n1;u32 n2=S.n2;u32 n4=S.n4;u32 n5=S.n5;u32 n6=S.n6;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc29de3=0;
goto Lac3;
La90:;{u32 t1=r4;int t2=X[atx(t1)];r4=(r4-1)&0xffffff;a=((i64)x1<<32);x1=t2;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);r4=(r4+1)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t2)<<32;y1=t3;}
if((fe>>55)!=(fe>>63)){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
switch(S.over[5]){case 0xeda99:goto L1000a93;case 0xedaeb:goto L2000a93;default:SPILL;S.trap(0xa93,S.over[5]);return;}
La94:;{int t1=lim(a);u32 t2=r0;int t3=y1;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;X[toy(r4)]=t3;}
{int t1=X[atx(r0)],t2=X[aty(r0)];b=(i64)(t1)<<32;a=(i64)(t2)<<32;}
{r1=(r1-1)&0xffffff;}
{r5=(r5-n5)&0xffffff;}
goto Laa7;
La99:;switch(S.over[6]){case 0xd0ced:goto L1000a99;case 0xd0cf0:goto L2000a99;case 0xd0cf4:goto L3000a99;case 0x891800:goto L4000a99;case 0x89182e:goto L5000a99;default:SPILL;S.trap(0xa99,S.over[6]);return;}
La9a:;{u32 t1=r1;int t2=X[atx(t1)];int t3=X[aty(r5)];r1=(r1+n1)&0xffffff;x0=t2;y0=t3;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(b);r5=(r5+1)&0xffffff;b=((i64)y0<<32);x1=t2;y0=t3;}
{u32 t1=r5;int t2=X[aty(t1)];r5=(r5+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;y0=t2;}
{u32 t1=r1;int t2=X[aty(t1)];r1=(r1-1)&0xffffff;{u64 q=((i64)x1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;a=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)],t3=X[aty(t1)];r5=(r5-1)&0xffffff;{u64 q=((i64)x1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x1=t2;x0=t3;}
switch(S.over[7]){case 0x0:goto L1000a9f;case 0xfdbd7:goto L2000a9f;default:SPILL;S.trap(0xa9f,S.over[7]);return;}
Laa0:;{int t1=sx(b>>32);b=((i64)x0<<32);y1=t1;}
{u32 t1=r5;int t2=X[atx(t1)];r5=(r5-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;b=rnd(b,0);fz=fe=b;y0=t2;}
if(fz==0){a=((i64)y0<<32);}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1-n1)&0xffffff;{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t2;}
{int t1=X[aty(r0)];fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;b=(i64)(t1)<<32;}
{int t1=y1;u32 t2=r5;r5=(r5-n5)&0xffffff;X[toy(t2)]=t1;}
Laa7:;switch(S.over[8]){case 0xc0b32:goto L1000aa7;case 0x4b5014:goto L2000aa7;default:SPILL;S.trap(0xaa7,S.over[8]);return;}
Laa8:;switch(S.over[9]){case 0xc0b46:goto L1000aa8;case 0xe09800:goto L2000aa8;default:SPILL;S.trap(0xaa8,S.over[9]);return;}
Laa9:;{int t1=lim(a);u32 t2=r0;int t3=X[aty(t2)];r0=(r0-n0)&0xffffff;{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x1=t1;y0=t3;}
Laaa:;switch(S.over[10]){case 0xc0b21:goto L1000aaa;case 0x4dd0aa:goto L2000aaa;default:SPILL;S.trap(0xaaa,S.over[10]);return;}
Laab:;{u32 t1=r0;int t2=X[atx(t1)],t3=X[aty(t1)];r0=(r0+1)&0xffffff;a=((i64)x1<<32);y1=t2;y0=t3;}
{int t1=lim(b);int t2=lim(b);u32 t3=r0;r0=(r0-1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)y1*x1<<9),&a);fz=fe=a;x0=t1;X[toy(t3)]=t2;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r4=(r4-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;b=(i64)(t2)<<32;y1=t4;}
{int t1=x1;u32 t2=r0;u32 t3=r4;int t4=X[aty(t3)];r0=(r0-1)&0xffffff;r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;X[tox(t2)]=t1;y0=t4;}
if((fe>>55)!=(fe>>63)){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
Lab0:;switch(S.over[11]){case 0x18a300:goto L1000ab0;case 0xbac300:goto L2000ab0;default:SPILL;S.trap(0xab0,S.over[11]);return;}
Lab1:;switch(S.over[12]){case 0x0:goto L1000ab1;case 0x4e5e00:goto L2000ab1;default:SPILL;S.trap(0xab1,S.over[12]);return;}
Lab2:;{r4=(r4+n4)&0xffffff;}
{int t1=X[aty(r4)];y0=t1;}
{int t1=y0;u32 t2=r0;{u32&r=t2;r=(r+0xc)&0xffffff;}X[toy(t2)]=t1;}
{int t1=Y[0x904];x0=t1;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0xe)&0xffffff;}X[tox(t2)]=t1;}
{int t1=Y[0x907];x0=t1;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0xe)&0xffffff;}X[toy(t2)]=t1;}
{int t1=X[0x2ce2d];a=(i64)(t1)<<32;}
{x0=2;}
{int t1=X[0x3];{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;r0=(t1)&0xffffff;}
if(fz==0)goto L29dc7;
SPILL;return;
Lac3:;{u32 t1=r1;int t2=X[atx(t1)];int t3=lim(a);r1=(r1-1)&0xffffff;b=(i64)(t2)<<32;y0=t3;}
{u32 t1=r1;int t2=X[atx(t1)],t3=X[aty(t1)];r1=(r1+1)&0xffffff;{u64 q=((i64)y1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x1=t2;x0=t3;}
{int t1=X[aty(r1)];fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x0=t1;}
{{i64 s=b;int n=5;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{int t1=lim(a);u32 t2=r4;r4=(r4+n4)&0xffffff;{u64 q=((i64)y1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;X[tox(t2)]=t1;}
{int t1=lim(b);r2=(t1)&0xffffff;}
if(!((fe>>55)!=(fe>>63)))goto Lad8;
switch(S.over[13]){case 0x0:goto L1000aca;case 0xd0bc8:goto L2000aca;default:SPILL;S.trap(0xaca,S.over[13]);return;}
Lacb:;{{u32 s=(b>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2+1)&0xffffff;{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;x0=t2;}
{int t1=X[atx(r2)];a=((i64)x0<<32);y1=t1;}
{int t1=sx(b>>8);x1=t1;}
{int t1=X[atx(r4)];fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;y0=t1;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r4)];r0=(r0+n0)&0xffffff;fv=__builtin_add_overflow(a,((i64)y1*x1<<9),&a);fz=fe=a;x1=t2;b=(i64)(t3)<<32;}
{u32 t1=r1;int t2=X[aty(t1)];r1=(r1-1)&0xffffff;fv=b==INT64_MIN;b=(i64)(0-(u64)b);fz=fe=b;y1=t2;}
{int t1=y0;u32 t2=r5;r5=(r5+n5)&0xffffff;X[tox(t2)]=t1;}
switch(S.over[14]){case 0xd0cfb:goto L1000ad3;case 0xa38900:goto L2000ad3;default:SPILL;S.trap(0xad3,S.over[14]);return;}
Lad4:;{int t1=lim(a);fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;y0=t1;}
{int t1=X[atx(r0)],t2=X[aty(r0)];fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;x1=t1;x0=t2;}
switch(S.over[15]){case 0x0:goto L1000ad6;case 0xc0b0b:goto L2000ad6;default:SPILL;S.trap(0xad6,S.over[15]);return;}
Lad7:;goto La90;
Lad8:;{{u32 s=(b>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{u32 t1=r2;int t2=X[atx(t1)];int t3=lim(a);r2=(r2+1)&0xffffff;{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;x0=t2;y0=t3;}
{int t1=X[atx(r2)];a=((i64)x0<<32);y1=t1;}
{int t1=sx(b>>8);b=((i64)x1*y0<<9);fv=0;fz=fe=b;x1=t1;}
{fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;}
{int t1=y0;u32 t2=r5;r5=(r5+n5)&0xffffff;fv=__builtin_add_overflow(a,((i64)y1*x1<<9),&a);fz=fe=a;X[tox(t2)]=t1;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r0=(r0+n0)&0xffffff;r4=(r4-1)&0xffffff;x1=t2;y1=t4;}
switch(S.over[16]){case 0xd0c79:goto L1000adf;case 0x14d978:goto L2000adf;case 0x14d9be:goto L3000adf;default:SPILL;S.trap(0xadf,S.over[16]);return;}
Lae0:;switch(S.over[17]){case 0xc0cff:goto L1000ae0;case 0x42e0ea:goto L2000ae0;default:SPILL;S.trap(0xae0,S.over[17]);return;}
Lae1:;switch(S.over[18]){case 0x0:goto L1000ae1;case 0xc0a90:goto L2000ae1;default:SPILL;S.trap(0xae1,S.over[18]);return;}
Lae2:;{u32 t1=r4;int t2=X[atx(t1)];r4=(r4-1)&0xffffff;a=((i64)x1<<32);x1=t2;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);r4=(r4+1)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t2)<<32;y1=t3;}
if((fe>>55)!=(fe>>63)){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
if((fe>>55)!=(fe>>63))goto Laeb;
{int t1=lim(a);u32 t2=r0;int t3=y1;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;X[toy(r4)]=t3;}
{int t1=X[atx(r0)],t2=X[aty(r0)];b=(i64)(t1)<<32;a=(i64)(t2)<<32;}
{r1=(r1-1)&0xffffff;}
{r5=(r5-n5)&0xffffff;}
goto Laa7;
Laeb:;switch(S.over[19]){case 0xd0ced:goto L1000aeb;case 0xd0cf0:goto L2000aeb;case 0xd0cf4:goto L3000aeb;case 0x891800:goto L4000aeb;case 0x89182e:goto L5000aeb;default:SPILL;S.trap(0xaeb,S.over[19]);return;}
Laec:;{u32 t1=r1;int t2=X[atx(t1)];int t3=X[aty(r5)];r1=(r1+n1)&0xffffff;x0=t2;y1=t3;}
{u32 t1=r1;int t2=X[atx(t1)];int t3=lim(b);r1=(r1-1)&0xffffff;b=((i64)y1<<32);a=(i64)(t2)<<32;y0=t3;}
{u32 t1=r1;int t2=X[atx(t1)],t3=X[aty(t1)];r1=(r1+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x1=t2;x0=t3;}
{int t1=X[atx(r5)];fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;y1=t1;}
{{i64 s=a;int n=5;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{u32 t1=r1;int t2=X[aty(t1)];r1=(r1-n1)&0xffffff;{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;y0=t2;}
{int t1=lim(a);{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r2=(t1)&0xffffff;}
switch(S.over[20]){case 0x0:goto L1000af3;case 0xfdbeb:goto L2000af3;default:SPILL;S.trap(0xaf3,S.over[20]);return;}
Laf4:;{int t1=sx(b>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;X[toy(r5)]=t1;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2+1)&0xffffff;{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;x0=t2;}

{int t1=sx(a>>8);a=((i64)x0<<32);y1=t1;}
{int t1=X[atx(r2)];fv=__builtin_sub_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;x0=t1;}
{r1=(r1-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;}
{u32 t1=r5;int t2=X[aty(t1)];r5=(r5-n5)&0xffffff;x0=t2;}
{int t1=lim(a);a=((i64)x1*x0<<9);fv=0;fz=fe=a;x0=t1;}
{int t1=X[aty(r0)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;b=(i64)(t1)<<32;}
goto Laa7;
Lafe:;switch(S.over[21]){case 0x0:goto L1000afe;case 0xd0be6:goto L2000afe;default:SPILL;S.trap(0xafe,S.over[21]);return;}
Laff:;{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r5;int t4=X[aty(t3)];r0=(r0-1)&0xffffff;r5=(r5+1)&0xffffff;x0=t2;y0=t4;}
{x0=8323072;}
{int t1=x0;u32 t2=r0;u32 t3=r5;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r5=(r5+1)&0xffffff;X[tox(t2)]=t1;y0=t4;}
{int t1=X[0x2ce28];y0=t1;}
{u32 t1=r1;int t2=X[aty(t1)];r1=(r1-1)&0xffffff;x0=t2;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1-n1)&0xffffff;x1=t2;}
{u32 t1=r5;int t2=X[atx(t1)];r5=(r5-1)&0xffffff;a=(i64)(t2)<<32;}
{r5=(r5-1)&0xffffff;}
{int t1=y0;u32 t2=r5;r5=(r5-n5)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;X[toy(t2)]=t1;}
{int t1=X[aty(r0)];fv=__builtin_sub_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;b=(i64)(t1)<<32;}
goto Laa7;
Lb0b:;{r0=(r0+1)&0xffffff;}
{r1=(r1+n1)&0xffffff;}
{int t1=lim(b);X[toy(r4)]=t1;}
switch(S.over[22]){case 0x0:goto L1000b0e;case 0xc0afe:goto L2000b0e;default:SPILL;S.trap(0xb0e,S.over[22]);return;}
Lb0f:;switch(S.over[23]){case 0x0:goto L1000b0f;case 0xd0bf7:goto L2000b0f;default:SPILL;S.trap(0xb0f,S.over[23]);return;}
Lb10:;{r0=(r0-1)&0xffffff;}
{x0=8323072;}
{int t1=x0;u32 t2=r0;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=X[0x2ce28];x0=t1;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1-1)&0xffffff;a=(i64)(t2)<<32;}
{u32 t1=r1;int t2=X[atx(t1)],t3=X[aty(t1)];r1=(r1+1)&0xffffff;y1=t2;y0=t3;}
{u32 t1=r1;int t2=X[aty(t1)];r1=(r1-n1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;y0=t2;}
{{i64 s=a;int n=5;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{int t1=x0;u32 t2=r5;r5=(r5-n5)&0xffffff;X[toy(t2)]=t1;}
{int t1=lim(a);r2=(t1)&0xffffff;}
{r1=(r1-1)&0xffffff;}


{int t1=X[atx(r2)];a=((i64)x0*y1<<9);fv=0;fz=fe=a;x0=t1;}
{int t1=X[aty(r0)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;b=(i64)(t1)<<32;}
goto Laa7;
Lb21:;{r0=(r0-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;}
{r0=(r0-1)&0xffffff;}
{int t1=lim(b);{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;y0=t1;}
{int t1=X[atx(r0)],t2=X[aty(r0)];{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;x1=t1;x0=t2;}
{int t1=y0;u32 t2=r0;r0=(r0-1)&0xffffff;{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;X[toy(t2)]=t1;}
{int t1=X[atx(r0)],t2=X[aty(r0)];{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;y1=t1;y0=t2;}
{int t1=x1;X[toy(r0)]=t1;}
{int t1=y0;u32 t2=r0;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r0;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;}
{fv=__builtin_add_overflow(b,((i64)y1*524288<<9),&b);fz=fe=b;}
{fv=__builtin_add_overflow(b,((i64)y0*2097152<<9),&b);fz=fe=b;}
{fv=__builtin_add_overflow(b,((i64)x1*524288<<9),&b);fz=fe=b;}
{fv=__builtin_add_overflow(b,((i64)x1*2097152<<9),&b);fz=fe=b;}
{fv=__builtin_add_overflow(b,((i64)x0*2097152<<9),&b);fz=fe=b;}
{r0=(r0+1)&0xffffff;}
{u32 t1=r0;int t2=X[aty(t1)];r0=(r0-1)&0xffffff;x1=t2;}
goto Laab;
Lb32:;{u32 t1=r0;int t2=lim(b),t3=lim(a);r0=(r0-1)&0xffffff;{u64 q=b;fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;X[tox(t1)]=t2;X[toy(t1)]=t3;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0-n0)&0xffffff;x0=t2;}
{r0=(r0+1)&0xffffff;}
{int t1=lim(a);u32 t2=r0;int t3=X[aty(t2)];r0=(r0+1)&0xffffff;a=b;x1=t1;y0=t3;}
{int t1=X[atx(r0)],t2=X[aty(r0)];fv=__builtin_add_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;y1=t1;y0=t2;}
{u32 t1=r4;int t2=X[aty(t1)];r4=(r4-1)&0xffffff;b=(i64)(t2)<<32;}
goto Lb3c;
Lb3c:;{u32 t1=r0;int t2=lim(b),t3=lim(a);r0=(r0-1)&0xffffff;{u64 q=((i64)y1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;X[tox(t1)]=t2;X[toy(t1)]=t3;}
{u32 t1=r0;int t2=y1,t3=y0;r0=(r0-1)&0xffffff;{u64 q=((i64)y0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;X[tox(t1)]=t2;X[toy(t1)]=t3;}
{int t1=lim(b);b=((i64)y1<<32);x1=t1;}
{int t1=X[atx(r0)];int t2=lim(a);a=((i64)y0<<32);x0=t1;y0=t2;}
{u32 t1=r4;int t2=X[aty(t1)];r4=(r4-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;y1=t2;}
{int t1=X[aty(r0)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;y0=t1;}
{int t1=lim(b);b=((i64)x0<<32);X[tox(r6)]=t1;}
{u32 t1=r4;int t2=X[aty(t1)];r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;y0=t2;}
if((fe>>55)!=(fe>>63)){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
goto Lab0;
Lb46:;{u32 t1=r0;int t2=X[atx(t1)];int t3=lim(a);r0=(r0+1)&0xffffff;x0=t2;y1=t3;}
{u32 t1=r4;int t2=X[aty(t1)];r4=(r4-n4)&0xffffff;fv=__builtin_add_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4-1)&0xffffff;x1=t2;}
{int t1=lim(b);u32 t2=r0;int t3=X[aty(t2)];r0=(r0-n0)&0xffffff;b=((i64)x1*y0<<9);fv=0;fz=fe=b;x0=t1;y1=t3;}
{int t1=X[aty(r4)];a=((i64)y0*x0<<9);fv=0;fz=fe=a;x1=t1;}
{{i64 s=a;int n=2;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+n4)&0xffffff;fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;y0=t2;}
{int t1=lim(a);{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;x0=t1;}
{fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x0=0;}
goto Laaa;
Lcff:;{r4=(r4-1)&0xffffff;}
{int t1=lim(a);u32 t2=r4;r4=(r4+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=X[atx(r0)],t2=X[aty(r0)];fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;x1=t1;x0=t2;}
goto La90;
L29dc7:;{int t1=X[0x2ce26];x0=t1;}
{int t1=X[0x2ce27];a=(i64)(t1)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;b=(i64)(8388607)<<32;}
if((fz<0)!=fv){a=((i64)x0<<32);}
{int t1=X[0x2f050];{u64 q=a;fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=t1;}
{a=((i64)x0<<32);}
{{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}

{int t1=lim(a);a=((i64)x0<<32);x1=t1;}
{{u64 q=b;fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=0;}
if((fz<0)!=fv){a=((i64)x0<<32);}

{int t1=lim(a);y1=t1;}
{u32 t1=r6;{u32&r=t1;r=agu(r,sx(0x1),m6);}r2=((int)t1)&0xffffff;}
{int t1=sx(n6);n2=(t1)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x29)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=X[aty(r6)];y0=t1;}
{a=((i64)y0<<32);}
{fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;}
{int t1=X[aty(r2)];fv=__builtin_add_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;x0=t1;}
{int t1=x0;b=(i64)(t1)<<32;}
{int t1=lim(a);u32 t2=r6;r6=agu(r6,sx(n6),m6);fv=__builtin_sub_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;X[toy(t2)]=t1;}
{int t1=X[aty(r6)];fv=__builtin_add_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;y0=t1;}
{a=((i64)y0<<32);}
lc29de3=63;if(!lc29de3)goto L29deb;
L29de5:;{int t1=lim(b);u32 t2=r2;r2=(r2+n2)&0xffffff;fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;X[toy(t2)]=t1;}
{int t1=X[aty(r2)];fv=__builtin_add_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;x0=t1;}
{int t1=x0;b=(i64)(t1)<<32;}
{int t1=lim(a);u32 t2=r6;r6=agu(r6,sx(n6),m6);fv=__builtin_sub_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;X[toy(t2)]=t1;}
{int t1=X[aty(r6)];fv=__builtin_add_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;y0=t1;}
{a=((i64)y0<<32);} E29de3:if(--lc29de3>0)goto L29de5;
L29deb:;{int t1=lim(b);u32 t2=r2;r2=(r2+n2)&0xffffff;X[toy(t2)]=t1;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x29)&0xffffff;}X[tox(t2)]=t1;}
SPILL;return;
L1000a93:;if((fe>>55)!=(fe>>63))goto La99; goto La94;
L1000a99:;{SPILL;f_ced_1(S);FILL;} goto La9a;
L1000a9f:; goto Laa0;
L1000aa7:;goto Lb32;
L1000aa8:;goto Lb46;
L1000aaa:;goto Lb21;
L1000ab0:;{int t1=X[atx(r3)];int t2=lim(a);a=(i64)(t1)<<32;y0=t2;} goto Lab1;
L1000ab1:; goto Lab2;
L1000aca:; goto Lacb;
L1000ad3:;{SPILL;f_cfb_1(S);FILL;} goto Lad4;
L1000ad6:; goto Lad7;
L1000adf:;{SPILL;f_c79_1(S);FILL;} goto Lae0;
L1000ae0:;goto Lcff;
L1000ae1:; goto Lae2;
L1000aeb:;{SPILL;f_ced_1(S);FILL;} goto Laec;
L1000af3:; goto Laf4;
L1000afe:; goto Laff;
L1000b0e:; goto Lb0f;
L1000b0f:; goto Lb10;
L2000a93:;if((fe>>55)!=(fe>>63))goto Laeb; goto La94;
L2000a99:;{SPILL;f_cf0_1(S);FILL;} goto La9a;
L2000a9f:;if((fe>>55)!=(fe>>63)){SPILL;f_bd7_1(S);FILL;} goto Laa0;
L2000aa7:;{u32 t1=r0;int t2=lim(b),t3=lim(a);r0=(r0-1)&0xffffff;{u64 q=b;fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;X[tox(t1)]=t2;X[toy(t1)]=t3;} goto Laa8;
L2000aa8:;{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r4=(r4-1)&0xffffff;x0=t2;y0=t4;} goto Laa9;
L2000aaa:;{u32 t1=r0;int t2=X[aty(t1)];r0=(r0-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;x1=t2;} goto Laab;
L2000ab0:;{int t1=X[atx(r3)];int t2=lim(a);u32 t3=r6;r6=agu(r6,sx(1),m6);a=(i64)(t1)<<32;X[toy(t3)]=t2;} goto Lab1;
L2000ab1:;{int t1=y0;u32 t2=r6;r6=agu(r6,sx(1),m6);X[toy(t2)]=t1;} goto Lab2;
L2000aca:;{SPILL;f_bc8_1(S);FILL;} goto Lacb;
L2000ad3:;{u32 t1=r1;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r4;r1=(r1+n1)&0xffffff;r4=(r4-1)&0xffffff;x0=t2;X[toy(t4)]=t3;} goto Lad4;
L2000ad6:;goto Lb0b;
L2000adf:;{int t1=lim(a);u32 t2=r1;int t3=X[aty(t2)];r1=(r1+1)&0xffffff;{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x1=t1;y0=t3;} goto Lae0;
L2000ae0:;{int t1=X[atx(r0)],t2=X[aty(r0)];fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;x1=t1;x0=t2;} goto Lae1;
L2000ae1:;goto La90;
L2000aeb:;{SPILL;f_cf0_1(S);FILL;} goto Laec;
L2000af3:;if((fe>>55)!=(fe>>63)){SPILL;f_beb_1(S);FILL;} goto Laf4;
L2000afe:;{SPILL;f_be6_1(S);FILL;} goto Laff;
L2000b0e:;goto Lafe;
L2000b0f:;{SPILL;f_bf7_1(S);FILL;} goto Lb10;
L3000a99:;{SPILL;f_cf4_2(S);FILL;} goto La9a;
L3000adf:;{int t1=lim(a);u32 t2=r1;int t3=X[aty(t2)];r1=(r1+1)&0xffffff;fv=__builtin_sub_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;x1=t1;y0=t3;} goto Lae0;
L3000aeb:;{SPILL;f_cf4_2(S);FILL;} goto Laec;
L4000a99:;{int t1=lim(a);u32 t2=r0;int t3=y1;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;X[toy(r4)]=t3;} goto La9a;
L4000aeb:;{int t1=lim(a);u32 t2=r0;int t3=y1;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;X[toy(r4)]=t3;} goto Laec;
L5000a99:;{int t1=lim(a);u32 t2=r0;int t3=y1;r0=(r0+1)&0xffffff;fv=b==INT64_MIN;b=mag(b);fz=fe=b;X[tox(t2)]=t1;X[toy(r4)]=t3;} goto La9a;
L5000aeb:;{int t1=lim(a);u32 t2=r0;int t3=y1;r0=(r0+1)&0xffffff;fv=b==INT64_MIN;b=mag(b);fz=fe=b;X[tox(t2)]=t1;X[toy(r4)]=t3;} goto Laec;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r6=r6;S.n0=n0;S.n1=n1;S.n2=n2;S.n4=n4;S.n5=n5;S.n6=n6;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r6=S.r6;n0=S.n0;n1=S.n1;n2=S.n2;n4=S.n4;n5=S.n5;n6=S.n6;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_ad8_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r6=S.r6;u32 n0=S.n0;u32 n1=S.n1;u32 n2=S.n2;u32 n4=S.n4;u32 n5=S.n5;u32 n6=S.n6;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc29de3=0;
goto Lad8;
La90:;{u32 t1=r4;int t2=X[atx(t1)];r4=(r4-1)&0xffffff;a=((i64)x1<<32);x1=t2;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);r4=(r4+1)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t2)<<32;y1=t3;}
if((fe>>55)!=(fe>>63)){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
switch(S.over[5]){case 0xeda99:goto L1000a93;case 0xedaeb:goto L2000a93;default:SPILL;S.trap(0xa93,S.over[5]);return;}
La94:;{int t1=lim(a);u32 t2=r0;int t3=y1;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;X[toy(r4)]=t3;}
{int t1=X[atx(r0)],t2=X[aty(r0)];b=(i64)(t1)<<32;a=(i64)(t2)<<32;}
{r1=(r1-1)&0xffffff;}
{r5=(r5-n5)&0xffffff;}
goto Laa7;
La99:;switch(S.over[6]){case 0xd0ced:goto L1000a99;case 0xd0cf0:goto L2000a99;case 0xd0cf4:goto L3000a99;case 0x891800:goto L4000a99;case 0x89182e:goto L5000a99;default:SPILL;S.trap(0xa99,S.over[6]);return;}
La9a:;{u32 t1=r1;int t2=X[atx(t1)];int t3=X[aty(r5)];r1=(r1+n1)&0xffffff;x0=t2;y0=t3;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(b);r5=(r5+1)&0xffffff;b=((i64)y0<<32);x1=t2;y0=t3;}
{u32 t1=r5;int t2=X[aty(t1)];r5=(r5+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;y0=t2;}
{u32 t1=r1;int t2=X[aty(t1)];r1=(r1-1)&0xffffff;{u64 q=((i64)x1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;a=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)],t3=X[aty(t1)];r5=(r5-1)&0xffffff;{u64 q=((i64)x1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x1=t2;x0=t3;}
switch(S.over[7]){case 0x0:goto L1000a9f;case 0xfdbd7:goto L2000a9f;default:SPILL;S.trap(0xa9f,S.over[7]);return;}
Laa0:;{int t1=sx(b>>32);b=((i64)x0<<32);y1=t1;}
{u32 t1=r5;int t2=X[atx(t1)];r5=(r5-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;b=rnd(b,0);fz=fe=b;y0=t2;}
if(fz==0){a=((i64)y0<<32);}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1-n1)&0xffffff;{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t2;}
{int t1=X[aty(r0)];fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;b=(i64)(t1)<<32;}
{int t1=y1;u32 t2=r5;r5=(r5-n5)&0xffffff;X[toy(t2)]=t1;}
Laa7:;switch(S.over[8]){case 0xc0b32:goto L1000aa7;case 0x4b5014:goto L2000aa7;default:SPILL;S.trap(0xaa7,S.over[8]);return;}
Laa8:;switch(S.over[9]){case 0xc0b46:goto L1000aa8;case 0xe09800:goto L2000aa8;default:SPILL;S.trap(0xaa8,S.over[9]);return;}
Laa9:;{int t1=lim(a);u32 t2=r0;int t3=X[aty(t2)];r0=(r0-n0)&0xffffff;{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x1=t1;y0=t3;}
Laaa:;switch(S.over[10]){case 0xc0b21:goto L1000aaa;case 0x4dd0aa:goto L2000aaa;default:SPILL;S.trap(0xaaa,S.over[10]);return;}
Laab:;{u32 t1=r0;int t2=X[atx(t1)],t3=X[aty(t1)];r0=(r0+1)&0xffffff;a=((i64)x1<<32);y1=t2;y0=t3;}
{int t1=lim(b);int t2=lim(b);u32 t3=r0;r0=(r0-1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)y1*x1<<9),&a);fz=fe=a;x0=t1;X[toy(t3)]=t2;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r4=(r4-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;b=(i64)(t2)<<32;y1=t4;}
{int t1=x1;u32 t2=r0;u32 t3=r4;int t4=X[aty(t3)];r0=(r0-1)&0xffffff;r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;X[tox(t2)]=t1;y0=t4;}
if((fe>>55)!=(fe>>63)){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
Lab0:;switch(S.over[11]){case 0x18a300:goto L1000ab0;case 0xbac300:goto L2000ab0;default:SPILL;S.trap(0xab0,S.over[11]);return;}
Lab1:;switch(S.over[12]){case 0x0:goto L1000ab1;case 0x4e5e00:goto L2000ab1;default:SPILL;S.trap(0xab1,S.over[12]);return;}
Lab2:;{r4=(r4+n4)&0xffffff;}
{int t1=X[aty(r4)];y0=t1;}
{int t1=y0;u32 t2=r0;{u32&r=t2;r=(r+0xc)&0xffffff;}X[toy(t2)]=t1;}
{int t1=Y[0x904];x0=t1;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0xe)&0xffffff;}X[tox(t2)]=t1;}
{int t1=Y[0x907];x0=t1;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0xe)&0xffffff;}X[toy(t2)]=t1;}
{int t1=X[0x2ce2d];a=(i64)(t1)<<32;}
{x0=2;}
{int t1=X[0x3];{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;r0=(t1)&0xffffff;}
if(fz==0)goto L29dc7;
SPILL;return;
Lad8:;{{u32 s=(b>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{u32 t1=r2;int t2=X[atx(t1)];int t3=lim(a);r2=(r2+1)&0xffffff;{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;x0=t2;y0=t3;}
{int t1=X[atx(r2)];a=((i64)x0<<32);y1=t1;}
{int t1=sx(b>>8);b=((i64)x1*y0<<9);fv=0;fz=fe=b;x1=t1;}
{fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;}
{int t1=y0;u32 t2=r5;r5=(r5+n5)&0xffffff;fv=__builtin_add_overflow(a,((i64)y1*x1<<9),&a);fz=fe=a;X[tox(t2)]=t1;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r0=(r0+n0)&0xffffff;r4=(r4-1)&0xffffff;x1=t2;y1=t4;}
switch(S.over[16]){case 0xd0c79:goto L1000adf;case 0x14d978:goto L2000adf;case 0x14d9be:goto L3000adf;default:SPILL;S.trap(0xadf,S.over[16]);return;}
Lae0:;switch(S.over[17]){case 0xc0cff:goto L1000ae0;case 0x42e0ea:goto L2000ae0;default:SPILL;S.trap(0xae0,S.over[17]);return;}
Lae1:;switch(S.over[18]){case 0x0:goto L1000ae1;case 0xc0a90:goto L2000ae1;default:SPILL;S.trap(0xae1,S.over[18]);return;}
Lae2:;{u32 t1=r4;int t2=X[atx(t1)];r4=(r4-1)&0xffffff;a=((i64)x1<<32);x1=t2;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);r4=(r4+1)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t2)<<32;y1=t3;}
if((fe>>55)!=(fe>>63)){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
if((fe>>55)!=(fe>>63))goto Laeb;
{int t1=lim(a);u32 t2=r0;int t3=y1;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;X[toy(r4)]=t3;}
{int t1=X[atx(r0)],t2=X[aty(r0)];b=(i64)(t1)<<32;a=(i64)(t2)<<32;}
{r1=(r1-1)&0xffffff;}
{r5=(r5-n5)&0xffffff;}
goto Laa7;
Laeb:;switch(S.over[19]){case 0xd0ced:goto L1000aeb;case 0xd0cf0:goto L2000aeb;case 0xd0cf4:goto L3000aeb;case 0x891800:goto L4000aeb;case 0x89182e:goto L5000aeb;default:SPILL;S.trap(0xaeb,S.over[19]);return;}
Laec:;{u32 t1=r1;int t2=X[atx(t1)];int t3=X[aty(r5)];r1=(r1+n1)&0xffffff;x0=t2;y1=t3;}
{u32 t1=r1;int t2=X[atx(t1)];int t3=lim(b);r1=(r1-1)&0xffffff;b=((i64)y1<<32);a=(i64)(t2)<<32;y0=t3;}
{u32 t1=r1;int t2=X[atx(t1)],t3=X[aty(t1)];r1=(r1+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x1=t2;x0=t3;}
{int t1=X[atx(r5)];fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;y1=t1;}
{{i64 s=a;int n=5;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{u32 t1=r1;int t2=X[aty(t1)];r1=(r1-n1)&0xffffff;{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;y0=t2;}
{int t1=lim(a);{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r2=(t1)&0xffffff;}
switch(S.over[20]){case 0x0:goto L1000af3;case 0xfdbeb:goto L2000af3;default:SPILL;S.trap(0xaf3,S.over[20]);return;}
Laf4:;{int t1=sx(b>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;X[toy(r5)]=t1;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2+1)&0xffffff;{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;x0=t2;}

{int t1=sx(a>>8);a=((i64)x0<<32);y1=t1;}
{int t1=X[atx(r2)];fv=__builtin_sub_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;x0=t1;}
{r1=(r1-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;}
{u32 t1=r5;int t2=X[aty(t1)];r5=(r5-n5)&0xffffff;x0=t2;}
{int t1=lim(a);a=((i64)x1*x0<<9);fv=0;fz=fe=a;x0=t1;}
{int t1=X[aty(r0)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;b=(i64)(t1)<<32;}
goto Laa7;
Lb21:;{r0=(r0-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;}
{r0=(r0-1)&0xffffff;}
{int t1=lim(b);{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;y0=t1;}
{int t1=X[atx(r0)],t2=X[aty(r0)];{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;x1=t1;x0=t2;}
{int t1=y0;u32 t2=r0;r0=(r0-1)&0xffffff;{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;X[toy(t2)]=t1;}
{int t1=X[atx(r0)],t2=X[aty(r0)];{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;y1=t1;y0=t2;}
{int t1=x1;X[toy(r0)]=t1;}
{int t1=y0;u32 t2=r0;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r0;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;}
{fv=__builtin_add_overflow(b,((i64)y1*524288<<9),&b);fz=fe=b;}
{fv=__builtin_add_overflow(b,((i64)y0*2097152<<9),&b);fz=fe=b;}
{fv=__builtin_add_overflow(b,((i64)x1*524288<<9),&b);fz=fe=b;}
{fv=__builtin_add_overflow(b,((i64)x1*2097152<<9),&b);fz=fe=b;}
{fv=__builtin_add_overflow(b,((i64)x0*2097152<<9),&b);fz=fe=b;}
{r0=(r0+1)&0xffffff;}
{u32 t1=r0;int t2=X[aty(t1)];r0=(r0-1)&0xffffff;x1=t2;}
goto Laab;
Lb32:;{u32 t1=r0;int t2=lim(b),t3=lim(a);r0=(r0-1)&0xffffff;{u64 q=b;fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;X[tox(t1)]=t2;X[toy(t1)]=t3;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0-n0)&0xffffff;x0=t2;}
{r0=(r0+1)&0xffffff;}
{int t1=lim(a);u32 t2=r0;int t3=X[aty(t2)];r0=(r0+1)&0xffffff;a=b;x1=t1;y0=t3;}
{int t1=X[atx(r0)],t2=X[aty(r0)];fv=__builtin_add_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;y1=t1;y0=t2;}
{u32 t1=r4;int t2=X[aty(t1)];r4=(r4-1)&0xffffff;b=(i64)(t2)<<32;}
goto Lb3c;
Lb3c:;{u32 t1=r0;int t2=lim(b),t3=lim(a);r0=(r0-1)&0xffffff;{u64 q=((i64)y1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;X[tox(t1)]=t2;X[toy(t1)]=t3;}
{u32 t1=r0;int t2=y1,t3=y0;r0=(r0-1)&0xffffff;{u64 q=((i64)y0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;X[tox(t1)]=t2;X[toy(t1)]=t3;}
{int t1=lim(b);b=((i64)y1<<32);x1=t1;}
{int t1=X[atx(r0)];int t2=lim(a);a=((i64)y0<<32);x0=t1;y0=t2;}
{u32 t1=r4;int t2=X[aty(t1)];r4=(r4-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;y1=t2;}
{int t1=X[aty(r0)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;y0=t1;}
{int t1=lim(b);b=((i64)x0<<32);X[tox(r6)]=t1;}
{u32 t1=r4;int t2=X[aty(t1)];r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;y0=t2;}
if((fe>>55)!=(fe>>63)){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
goto Lab0;
Lb46:;{u32 t1=r0;int t2=X[atx(t1)];int t3=lim(a);r0=(r0+1)&0xffffff;x0=t2;y1=t3;}
{u32 t1=r4;int t2=X[aty(t1)];r4=(r4-n4)&0xffffff;fv=__builtin_add_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4-1)&0xffffff;x1=t2;}
{int t1=lim(b);u32 t2=r0;int t3=X[aty(t2)];r0=(r0-n0)&0xffffff;b=((i64)x1*y0<<9);fv=0;fz=fe=b;x0=t1;y1=t3;}
{int t1=X[aty(r4)];a=((i64)y0*x0<<9);fv=0;fz=fe=a;x1=t1;}
{{i64 s=a;int n=2;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+n4)&0xffffff;fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;y0=t2;}
{int t1=lim(a);{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;x0=t1;}
{fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x0=0;}
goto Laaa;
Lcff:;{r4=(r4-1)&0xffffff;}
{int t1=lim(a);u32 t2=r4;r4=(r4+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=X[atx(r0)],t2=X[aty(r0)];fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;x1=t1;x0=t2;}
goto La90;
L29dc7:;{int t1=X[0x2ce26];x0=t1;}
{int t1=X[0x2ce27];a=(i64)(t1)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;b=(i64)(8388607)<<32;}
if((fz<0)!=fv){a=((i64)x0<<32);}
{int t1=X[0x2f050];{u64 q=a;fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=t1;}
{a=((i64)x0<<32);}
{{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}

{int t1=lim(a);a=((i64)x0<<32);x1=t1;}
{{u64 q=b;fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=0;}
if((fz<0)!=fv){a=((i64)x0<<32);}

{int t1=lim(a);y1=t1;}
{u32 t1=r6;{u32&r=t1;r=agu(r,sx(0x1),m6);}r2=((int)t1)&0xffffff;}
{int t1=sx(n6);n2=(t1)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x29)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=X[aty(r6)];y0=t1;}
{a=((i64)y0<<32);}
{fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;}
{int t1=X[aty(r2)];fv=__builtin_add_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;x0=t1;}
{int t1=x0;b=(i64)(t1)<<32;}
{int t1=lim(a);u32 t2=r6;r6=agu(r6,sx(n6),m6);fv=__builtin_sub_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;X[toy(t2)]=t1;}
{int t1=X[aty(r6)];fv=__builtin_add_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;y0=t1;}
{a=((i64)y0<<32);}
lc29de3=63;if(!lc29de3)goto L29deb;
L29de5:;{int t1=lim(b);u32 t2=r2;r2=(r2+n2)&0xffffff;fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;X[toy(t2)]=t1;}
{int t1=X[aty(r2)];fv=__builtin_add_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;x0=t1;}
{int t1=x0;b=(i64)(t1)<<32;}
{int t1=lim(a);u32 t2=r6;r6=agu(r6,sx(n6),m6);fv=__builtin_sub_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;X[toy(t2)]=t1;}
{int t1=X[aty(r6)];fv=__builtin_add_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;y0=t1;}
{a=((i64)y0<<32);} E29de3:if(--lc29de3>0)goto L29de5;
L29deb:;{int t1=lim(b);u32 t2=r2;r2=(r2+n2)&0xffffff;X[toy(t2)]=t1;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x29)&0xffffff;}X[tox(t2)]=t1;}
SPILL;return;
L1000a93:;if((fe>>55)!=(fe>>63))goto La99; goto La94;
L1000a99:;{SPILL;f_ced_1(S);FILL;} goto La9a;
L1000a9f:; goto Laa0;
L1000aa7:;goto Lb32;
L1000aa8:;goto Lb46;
L1000aaa:;goto Lb21;
L1000ab0:;{int t1=X[atx(r3)];int t2=lim(a);a=(i64)(t1)<<32;y0=t2;} goto Lab1;
L1000ab1:; goto Lab2;
L1000adf:;{SPILL;f_c79_1(S);FILL;} goto Lae0;
L1000ae0:;goto Lcff;
L1000ae1:; goto Lae2;
L1000aeb:;{SPILL;f_ced_1(S);FILL;} goto Laec;
L1000af3:; goto Laf4;
L2000a93:;if((fe>>55)!=(fe>>63))goto Laeb; goto La94;
L2000a99:;{SPILL;f_cf0_1(S);FILL;} goto La9a;
L2000a9f:;if((fe>>55)!=(fe>>63)){SPILL;f_bd7_1(S);FILL;} goto Laa0;
L2000aa7:;{u32 t1=r0;int t2=lim(b),t3=lim(a);r0=(r0-1)&0xffffff;{u64 q=b;fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;X[tox(t1)]=t2;X[toy(t1)]=t3;} goto Laa8;
L2000aa8:;{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r4=(r4-1)&0xffffff;x0=t2;y0=t4;} goto Laa9;
L2000aaa:;{u32 t1=r0;int t2=X[aty(t1)];r0=(r0-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;x1=t2;} goto Laab;
L2000ab0:;{int t1=X[atx(r3)];int t2=lim(a);u32 t3=r6;r6=agu(r6,sx(1),m6);a=(i64)(t1)<<32;X[toy(t3)]=t2;} goto Lab1;
L2000ab1:;{int t1=y0;u32 t2=r6;r6=agu(r6,sx(1),m6);X[toy(t2)]=t1;} goto Lab2;
L2000adf:;{int t1=lim(a);u32 t2=r1;int t3=X[aty(t2)];r1=(r1+1)&0xffffff;{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x1=t1;y0=t3;} goto Lae0;
L2000ae0:;{int t1=X[atx(r0)],t2=X[aty(r0)];fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;x1=t1;x0=t2;} goto Lae1;
L2000ae1:;goto La90;
L2000aeb:;{SPILL;f_cf0_1(S);FILL;} goto Laec;
L2000af3:;if((fe>>55)!=(fe>>63)){SPILL;f_beb_1(S);FILL;} goto Laf4;
L3000a99:;{SPILL;f_cf4_2(S);FILL;} goto La9a;
L3000adf:;{int t1=lim(a);u32 t2=r1;int t3=X[aty(t2)];r1=(r1+1)&0xffffff;fv=__builtin_sub_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;x1=t1;y0=t3;} goto Lae0;
L3000aeb:;{SPILL;f_cf4_2(S);FILL;} goto Laec;
L4000a99:;{int t1=lim(a);u32 t2=r0;int t3=y1;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;X[toy(r4)]=t3;} goto La9a;
L4000aeb:;{int t1=lim(a);u32 t2=r0;int t3=y1;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;X[toy(r4)]=t3;} goto Laec;
L5000a99:;{int t1=lim(a);u32 t2=r0;int t3=y1;r0=(r0+1)&0xffffff;fv=b==INT64_MIN;b=mag(b);fz=fe=b;X[tox(t2)]=t1;X[toy(r4)]=t3;} goto La9a;
L5000aeb:;{int t1=lim(a);u32 t2=r0;int t3=y1;r0=(r0+1)&0xffffff;fv=b==INT64_MIN;b=mag(b);fz=fe=b;X[tox(t2)]=t1;X[toy(r4)]=t3;} goto Laec;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r6=r6;S.n0=n0;S.n1=n1;S.n2=n2;S.n4=n4;S.n5=n5;S.n6=n6;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r6=S.r6;n0=S.n0;n1=S.n1;n2=S.n2;n4=S.n4;n5=S.n5;n6=S.n6;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_aeb_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r6=S.r6;u32 n0=S.n0;u32 n1=S.n1;u32 n2=S.n2;u32 n4=S.n4;u32 n5=S.n5;u32 n6=S.n6;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc29de3=0;
goto Laeb;
Laa7:;switch(S.over[8]){case 0xc0b32:goto L1000aa7;case 0x4b5014:goto L2000aa7;default:SPILL;S.trap(0xaa7,S.over[8]);return;}
Laa8:;switch(S.over[9]){case 0xc0b46:goto L1000aa8;case 0xe09800:goto L2000aa8;default:SPILL;S.trap(0xaa8,S.over[9]);return;}
Laa9:;{int t1=lim(a);u32 t2=r0;int t3=X[aty(t2)];r0=(r0-n0)&0xffffff;{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x1=t1;y0=t3;}
Laaa:;switch(S.over[10]){case 0xc0b21:goto L1000aaa;case 0x4dd0aa:goto L2000aaa;default:SPILL;S.trap(0xaaa,S.over[10]);return;}
Laab:;{u32 t1=r0;int t2=X[atx(t1)],t3=X[aty(t1)];r0=(r0+1)&0xffffff;a=((i64)x1<<32);y1=t2;y0=t3;}
{int t1=lim(b);int t2=lim(b);u32 t3=r0;r0=(r0-1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)y1*x1<<9),&a);fz=fe=a;x0=t1;X[toy(t3)]=t2;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r4=(r4-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;b=(i64)(t2)<<32;y1=t4;}
{int t1=x1;u32 t2=r0;u32 t3=r4;int t4=X[aty(t3)];r0=(r0-1)&0xffffff;r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;X[tox(t2)]=t1;y0=t4;}
if((fe>>55)!=(fe>>63)){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
Lab0:;switch(S.over[11]){case 0x18a300:goto L1000ab0;case 0xbac300:goto L2000ab0;default:SPILL;S.trap(0xab0,S.over[11]);return;}
Lab1:;switch(S.over[12]){case 0x0:goto L1000ab1;case 0x4e5e00:goto L2000ab1;default:SPILL;S.trap(0xab1,S.over[12]);return;}
Lab2:;{r4=(r4+n4)&0xffffff;}
{int t1=X[aty(r4)];y0=t1;}
{int t1=y0;u32 t2=r0;{u32&r=t2;r=(r+0xc)&0xffffff;}X[toy(t2)]=t1;}
{int t1=Y[0x904];x0=t1;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0xe)&0xffffff;}X[tox(t2)]=t1;}
{int t1=Y[0x907];x0=t1;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0xe)&0xffffff;}X[toy(t2)]=t1;}
{int t1=X[0x2ce2d];a=(i64)(t1)<<32;}
{x0=2;}
{int t1=X[0x3];{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;r0=(t1)&0xffffff;}
if(fz==0)goto L29dc7;
SPILL;return;
Laeb:;switch(S.over[19]){case 0xd0ced:goto L1000aeb;case 0xd0cf0:goto L2000aeb;case 0xd0cf4:goto L3000aeb;case 0x891800:goto L4000aeb;case 0x89182e:goto L5000aeb;default:SPILL;S.trap(0xaeb,S.over[19]);return;}
Laec:;{u32 t1=r1;int t2=X[atx(t1)];int t3=X[aty(r5)];r1=(r1+n1)&0xffffff;x0=t2;y1=t3;}
{u32 t1=r1;int t2=X[atx(t1)];int t3=lim(b);r1=(r1-1)&0xffffff;b=((i64)y1<<32);a=(i64)(t2)<<32;y0=t3;}
{u32 t1=r1;int t2=X[atx(t1)],t3=X[aty(t1)];r1=(r1+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x1=t2;x0=t3;}
{int t1=X[atx(r5)];fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;y1=t1;}
{{i64 s=a;int n=5;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{u32 t1=r1;int t2=X[aty(t1)];r1=(r1-n1)&0xffffff;{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;y0=t2;}
{int t1=lim(a);{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r2=(t1)&0xffffff;}
switch(S.over[20]){case 0x0:goto L1000af3;case 0xfdbeb:goto L2000af3;default:SPILL;S.trap(0xaf3,S.over[20]);return;}
Laf4:;{int t1=sx(b>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;X[toy(r5)]=t1;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2+1)&0xffffff;{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;x0=t2;}

{int t1=sx(a>>8);a=((i64)x0<<32);y1=t1;}
{int t1=X[atx(r2)];fv=__builtin_sub_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;x0=t1;}
{r1=(r1-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;}
{u32 t1=r5;int t2=X[aty(t1)];r5=(r5-n5)&0xffffff;x0=t2;}
{int t1=lim(a);a=((i64)x1*x0<<9);fv=0;fz=fe=a;x0=t1;}
{int t1=X[aty(r0)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;b=(i64)(t1)<<32;}
goto Laa7;
Lb21:;{r0=(r0-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;}
{r0=(r0-1)&0xffffff;}
{int t1=lim(b);{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;y0=t1;}
{int t1=X[atx(r0)],t2=X[aty(r0)];{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;x1=t1;x0=t2;}
{int t1=y0;u32 t2=r0;r0=(r0-1)&0xffffff;{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;X[toy(t2)]=t1;}
{int t1=X[atx(r0)],t2=X[aty(r0)];{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;y1=t1;y0=t2;}
{int t1=x1;X[toy(r0)]=t1;}
{int t1=y0;u32 t2=r0;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r0;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;}
{fv=__builtin_add_overflow(b,((i64)y1*524288<<9),&b);fz=fe=b;}
{fv=__builtin_add_overflow(b,((i64)y0*2097152<<9),&b);fz=fe=b;}
{fv=__builtin_add_overflow(b,((i64)x1*524288<<9),&b);fz=fe=b;}
{fv=__builtin_add_overflow(b,((i64)x1*2097152<<9),&b);fz=fe=b;}
{fv=__builtin_add_overflow(b,((i64)x0*2097152<<9),&b);fz=fe=b;}
{r0=(r0+1)&0xffffff;}
{u32 t1=r0;int t2=X[aty(t1)];r0=(r0-1)&0xffffff;x1=t2;}
goto Laab;
Lb32:;{u32 t1=r0;int t2=lim(b),t3=lim(a);r0=(r0-1)&0xffffff;{u64 q=b;fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;X[tox(t1)]=t2;X[toy(t1)]=t3;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0-n0)&0xffffff;x0=t2;}
{r0=(r0+1)&0xffffff;}
{int t1=lim(a);u32 t2=r0;int t3=X[aty(t2)];r0=(r0+1)&0xffffff;a=b;x1=t1;y0=t3;}
{int t1=X[atx(r0)],t2=X[aty(r0)];fv=__builtin_add_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;y1=t1;y0=t2;}
{u32 t1=r4;int t2=X[aty(t1)];r4=(r4-1)&0xffffff;b=(i64)(t2)<<32;}
goto Lb3c;
Lb3c:;{u32 t1=r0;int t2=lim(b),t3=lim(a);r0=(r0-1)&0xffffff;{u64 q=((i64)y1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;X[tox(t1)]=t2;X[toy(t1)]=t3;}
{u32 t1=r0;int t2=y1,t3=y0;r0=(r0-1)&0xffffff;{u64 q=((i64)y0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;X[tox(t1)]=t2;X[toy(t1)]=t3;}
{int t1=lim(b);b=((i64)y1<<32);x1=t1;}
{int t1=X[atx(r0)];int t2=lim(a);a=((i64)y0<<32);x0=t1;y0=t2;}
{u32 t1=r4;int t2=X[aty(t1)];r4=(r4-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;y1=t2;}
{int t1=X[aty(r0)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;y0=t1;}
{int t1=lim(b);b=((i64)x0<<32);X[tox(r6)]=t1;}
{u32 t1=r4;int t2=X[aty(t1)];r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;y0=t2;}
if((fe>>55)!=(fe>>63)){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
goto Lab0;
Lb46:;{u32 t1=r0;int t2=X[atx(t1)];int t3=lim(a);r0=(r0+1)&0xffffff;x0=t2;y1=t3;}
{u32 t1=r4;int t2=X[aty(t1)];r4=(r4-n4)&0xffffff;fv=__builtin_add_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4-1)&0xffffff;x1=t2;}
{int t1=lim(b);u32 t2=r0;int t3=X[aty(t2)];r0=(r0-n0)&0xffffff;b=((i64)x1*y0<<9);fv=0;fz=fe=b;x0=t1;y1=t3;}
{int t1=X[aty(r4)];a=((i64)y0*x0<<9);fv=0;fz=fe=a;x1=t1;}
{{i64 s=a;int n=2;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+n4)&0xffffff;fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;y0=t2;}
{int t1=lim(a);{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;x0=t1;}
{fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x0=0;}
goto Laaa;
L29dc7:;{int t1=X[0x2ce26];x0=t1;}
{int t1=X[0x2ce27];a=(i64)(t1)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;b=(i64)(8388607)<<32;}
if((fz<0)!=fv){a=((i64)x0<<32);}
{int t1=X[0x2f050];{u64 q=a;fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=t1;}
{a=((i64)x0<<32);}
{{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}

{int t1=lim(a);a=((i64)x0<<32);x1=t1;}
{{u64 q=b;fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=0;}
if((fz<0)!=fv){a=((i64)x0<<32);}

{int t1=lim(a);y1=t1;}
{u32 t1=r6;{u32&r=t1;r=agu(r,sx(0x1),m6);}r2=((int)t1)&0xffffff;}
{int t1=sx(n6);n2=(t1)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x29)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=X[aty(r6)];y0=t1;}
{a=((i64)y0<<32);}
{fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;}
{int t1=X[aty(r2)];fv=__builtin_add_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;x0=t1;}
{int t1=x0;b=(i64)(t1)<<32;}
{int t1=lim(a);u32 t2=r6;r6=agu(r6,sx(n6),m6);fv=__builtin_sub_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;X[toy(t2)]=t1;}
{int t1=X[aty(r6)];fv=__builtin_add_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;y0=t1;}
{a=((i64)y0<<32);}
lc29de3=63;if(!lc29de3)goto L29deb;
L29de5:;{int t1=lim(b);u32 t2=r2;r2=(r2+n2)&0xffffff;fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;X[toy(t2)]=t1;}
{int t1=X[aty(r2)];fv=__builtin_add_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;x0=t1;}
{int t1=x0;b=(i64)(t1)<<32;}
{int t1=lim(a);u32 t2=r6;r6=agu(r6,sx(n6),m6);fv=__builtin_sub_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;X[toy(t2)]=t1;}
{int t1=X[aty(r6)];fv=__builtin_add_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;y0=t1;}
{a=((i64)y0<<32);} E29de3:if(--lc29de3>0)goto L29de5;
L29deb:;{int t1=lim(b);u32 t2=r2;r2=(r2+n2)&0xffffff;X[toy(t2)]=t1;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x29)&0xffffff;}X[tox(t2)]=t1;}
SPILL;return;
L1000aa7:;goto Lb32;
L1000aa8:;goto Lb46;
L1000aaa:;goto Lb21;
L1000ab0:;{int t1=X[atx(r3)];int t2=lim(a);a=(i64)(t1)<<32;y0=t2;} goto Lab1;
L1000ab1:; goto Lab2;
L1000aeb:;{SPILL;f_ced_1(S);FILL;} goto Laec;
L1000af3:; goto Laf4;
L2000aa7:;{u32 t1=r0;int t2=lim(b),t3=lim(a);r0=(r0-1)&0xffffff;{u64 q=b;fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;X[tox(t1)]=t2;X[toy(t1)]=t3;} goto Laa8;
L2000aa8:;{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r4=(r4-1)&0xffffff;x0=t2;y0=t4;} goto Laa9;
L2000aaa:;{u32 t1=r0;int t2=X[aty(t1)];r0=(r0-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;x1=t2;} goto Laab;
L2000ab0:;{int t1=X[atx(r3)];int t2=lim(a);u32 t3=r6;r6=agu(r6,sx(1),m6);a=(i64)(t1)<<32;X[toy(t3)]=t2;} goto Lab1;
L2000ab1:;{int t1=y0;u32 t2=r6;r6=agu(r6,sx(1),m6);X[toy(t2)]=t1;} goto Lab2;
L2000aeb:;{SPILL;f_cf0_1(S);FILL;} goto Laec;
L2000af3:;if((fe>>55)!=(fe>>63)){SPILL;f_beb_1(S);FILL;} goto Laf4;
L3000aeb:;{SPILL;f_cf4_2(S);FILL;} goto Laec;
L4000aeb:;{int t1=lim(a);u32 t2=r0;int t3=y1;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;X[toy(r4)]=t3;} goto Laec;
L5000aeb:;{int t1=lim(a);u32 t2=r0;int t3=y1;r0=(r0+1)&0xffffff;fv=b==INT64_MIN;b=mag(b);fz=fe=b;X[tox(t2)]=t1;X[toy(r4)]=t3;} goto Laec;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r6=r6;S.n0=n0;S.n1=n1;S.n2=n2;S.n4=n4;S.n5=n5;S.n6=n6;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r6=S.r6;n0=S.n0;n1=S.n1;n2=S.n2;n4=S.n4;n5=S.n5;n6=S.n6;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_afe_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r6=S.r6;u32 n0=S.n0;u32 n1=S.n1;u32 n2=S.n2;u32 n4=S.n4;u32 n5=S.n5;u32 n6=S.n6;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc29de3=0;
goto Lafe;
Laa7:;switch(S.over[8]){case 0xc0b32:goto L1000aa7;case 0x4b5014:goto L2000aa7;default:SPILL;S.trap(0xaa7,S.over[8]);return;}
Laa8:;switch(S.over[9]){case 0xc0b46:goto L1000aa8;case 0xe09800:goto L2000aa8;default:SPILL;S.trap(0xaa8,S.over[9]);return;}
Laa9:;{int t1=lim(a);u32 t2=r0;int t3=X[aty(t2)];r0=(r0-n0)&0xffffff;{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x1=t1;y0=t3;}
Laaa:;switch(S.over[10]){case 0xc0b21:goto L1000aaa;case 0x4dd0aa:goto L2000aaa;default:SPILL;S.trap(0xaaa,S.over[10]);return;}
Laab:;{u32 t1=r0;int t2=X[atx(t1)],t3=X[aty(t1)];r0=(r0+1)&0xffffff;a=((i64)x1<<32);y1=t2;y0=t3;}
{int t1=lim(b);int t2=lim(b);u32 t3=r0;r0=(r0-1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)y1*x1<<9),&a);fz=fe=a;x0=t1;X[toy(t3)]=t2;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r4=(r4-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;b=(i64)(t2)<<32;y1=t4;}
{int t1=x1;u32 t2=r0;u32 t3=r4;int t4=X[aty(t3)];r0=(r0-1)&0xffffff;r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;X[tox(t2)]=t1;y0=t4;}
if((fe>>55)!=(fe>>63)){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
Lab0:;switch(S.over[11]){case 0x18a300:goto L1000ab0;case 0xbac300:goto L2000ab0;default:SPILL;S.trap(0xab0,S.over[11]);return;}
Lab1:;switch(S.over[12]){case 0x0:goto L1000ab1;case 0x4e5e00:goto L2000ab1;default:SPILL;S.trap(0xab1,S.over[12]);return;}
Lab2:;{r4=(r4+n4)&0xffffff;}
{int t1=X[aty(r4)];y0=t1;}
{int t1=y0;u32 t2=r0;{u32&r=t2;r=(r+0xc)&0xffffff;}X[toy(t2)]=t1;}
{int t1=Y[0x904];x0=t1;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0xe)&0xffffff;}X[tox(t2)]=t1;}
{int t1=Y[0x907];x0=t1;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0xe)&0xffffff;}X[toy(t2)]=t1;}
{int t1=X[0x2ce2d];a=(i64)(t1)<<32;}
{x0=2;}
{int t1=X[0x3];{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;r0=(t1)&0xffffff;}
if(fz==0)goto L29dc7;
SPILL;return;
Lafe:;switch(S.over[21]){case 0x0:goto L1000afe;case 0xd0be6:goto L2000afe;default:SPILL;S.trap(0xafe,S.over[21]);return;}
Laff:;{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r5;int t4=X[aty(t3)];r0=(r0-1)&0xffffff;r5=(r5+1)&0xffffff;x0=t2;y0=t4;}
{x0=8323072;}
{int t1=x0;u32 t2=r0;u32 t3=r5;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r5=(r5+1)&0xffffff;X[tox(t2)]=t1;y0=t4;}
{int t1=X[0x2ce28];y0=t1;}
{u32 t1=r1;int t2=X[aty(t1)];r1=(r1-1)&0xffffff;x0=t2;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1-n1)&0xffffff;x1=t2;}
{u32 t1=r5;int t2=X[atx(t1)];r5=(r5-1)&0xffffff;a=(i64)(t2)<<32;}
{r5=(r5-1)&0xffffff;}
{int t1=y0;u32 t2=r5;r5=(r5-n5)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;X[toy(t2)]=t1;}
{int t1=X[aty(r0)];fv=__builtin_sub_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;b=(i64)(t1)<<32;}
goto Laa7;
Lb21:;{r0=(r0-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;}
{r0=(r0-1)&0xffffff;}
{int t1=lim(b);{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;y0=t1;}
{int t1=X[atx(r0)],t2=X[aty(r0)];{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;x1=t1;x0=t2;}
{int t1=y0;u32 t2=r0;r0=(r0-1)&0xffffff;{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;X[toy(t2)]=t1;}
{int t1=X[atx(r0)],t2=X[aty(r0)];{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;y1=t1;y0=t2;}
{int t1=x1;X[toy(r0)]=t1;}
{int t1=y0;u32 t2=r0;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r0;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;}
{fv=__builtin_add_overflow(b,((i64)y1*524288<<9),&b);fz=fe=b;}
{fv=__builtin_add_overflow(b,((i64)y0*2097152<<9),&b);fz=fe=b;}
{fv=__builtin_add_overflow(b,((i64)x1*524288<<9),&b);fz=fe=b;}
{fv=__builtin_add_overflow(b,((i64)x1*2097152<<9),&b);fz=fe=b;}
{fv=__builtin_add_overflow(b,((i64)x0*2097152<<9),&b);fz=fe=b;}
{r0=(r0+1)&0xffffff;}
{u32 t1=r0;int t2=X[aty(t1)];r0=(r0-1)&0xffffff;x1=t2;}
goto Laab;
Lb32:;{u32 t1=r0;int t2=lim(b),t3=lim(a);r0=(r0-1)&0xffffff;{u64 q=b;fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;X[tox(t1)]=t2;X[toy(t1)]=t3;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0-n0)&0xffffff;x0=t2;}
{r0=(r0+1)&0xffffff;}
{int t1=lim(a);u32 t2=r0;int t3=X[aty(t2)];r0=(r0+1)&0xffffff;a=b;x1=t1;y0=t3;}
{int t1=X[atx(r0)],t2=X[aty(r0)];fv=__builtin_add_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;y1=t1;y0=t2;}
{u32 t1=r4;int t2=X[aty(t1)];r4=(r4-1)&0xffffff;b=(i64)(t2)<<32;}
goto Lb3c;
Lb3c:;{u32 t1=r0;int t2=lim(b),t3=lim(a);r0=(r0-1)&0xffffff;{u64 q=((i64)y1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;X[tox(t1)]=t2;X[toy(t1)]=t3;}
{u32 t1=r0;int t2=y1,t3=y0;r0=(r0-1)&0xffffff;{u64 q=((i64)y0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;X[tox(t1)]=t2;X[toy(t1)]=t3;}
{int t1=lim(b);b=((i64)y1<<32);x1=t1;}
{int t1=X[atx(r0)];int t2=lim(a);a=((i64)y0<<32);x0=t1;y0=t2;}
{u32 t1=r4;int t2=X[aty(t1)];r4=(r4-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;y1=t2;}
{int t1=X[aty(r0)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;y0=t1;}
{int t1=lim(b);b=((i64)x0<<32);X[tox(r6)]=t1;}
{u32 t1=r4;int t2=X[aty(t1)];r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;y0=t2;}
if((fe>>55)!=(fe>>63)){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
goto Lab0;
Lb46:;{u32 t1=r0;int t2=X[atx(t1)];int t3=lim(a);r0=(r0+1)&0xffffff;x0=t2;y1=t3;}
{u32 t1=r4;int t2=X[aty(t1)];r4=(r4-n4)&0xffffff;fv=__builtin_add_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4-1)&0xffffff;x1=t2;}
{int t1=lim(b);u32 t2=r0;int t3=X[aty(t2)];r0=(r0-n0)&0xffffff;b=((i64)x1*y0<<9);fv=0;fz=fe=b;x0=t1;y1=t3;}
{int t1=X[aty(r4)];a=((i64)y0*x0<<9);fv=0;fz=fe=a;x1=t1;}
{{i64 s=a;int n=2;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+n4)&0xffffff;fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;y0=t2;}
{int t1=lim(a);{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;x0=t1;}
{fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x0=0;}
goto Laaa;
L29dc7:;{int t1=X[0x2ce26];x0=t1;}
{int t1=X[0x2ce27];a=(i64)(t1)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;b=(i64)(8388607)<<32;}
if((fz<0)!=fv){a=((i64)x0<<32);}
{int t1=X[0x2f050];{u64 q=a;fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=t1;}
{a=((i64)x0<<32);}
{{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}

{int t1=lim(a);a=((i64)x0<<32);x1=t1;}
{{u64 q=b;fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=0;}
if((fz<0)!=fv){a=((i64)x0<<32);}

{int t1=lim(a);y1=t1;}
{u32 t1=r6;{u32&r=t1;r=agu(r,sx(0x1),m6);}r2=((int)t1)&0xffffff;}
{int t1=sx(n6);n2=(t1)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x29)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=X[aty(r6)];y0=t1;}
{a=((i64)y0<<32);}
{fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;}
{int t1=X[aty(r2)];fv=__builtin_add_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;x0=t1;}
{int t1=x0;b=(i64)(t1)<<32;}
{int t1=lim(a);u32 t2=r6;r6=agu(r6,sx(n6),m6);fv=__builtin_sub_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;X[toy(t2)]=t1;}
{int t1=X[aty(r6)];fv=__builtin_add_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;y0=t1;}
{a=((i64)y0<<32);}
lc29de3=63;if(!lc29de3)goto L29deb;
L29de5:;{int t1=lim(b);u32 t2=r2;r2=(r2+n2)&0xffffff;fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;X[toy(t2)]=t1;}
{int t1=X[aty(r2)];fv=__builtin_add_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;x0=t1;}
{int t1=x0;b=(i64)(t1)<<32;}
{int t1=lim(a);u32 t2=r6;r6=agu(r6,sx(n6),m6);fv=__builtin_sub_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;X[toy(t2)]=t1;}
{int t1=X[aty(r6)];fv=__builtin_add_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;y0=t1;}
{a=((i64)y0<<32);} E29de3:if(--lc29de3>0)goto L29de5;
L29deb:;{int t1=lim(b);u32 t2=r2;r2=(r2+n2)&0xffffff;X[toy(t2)]=t1;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x29)&0xffffff;}X[tox(t2)]=t1;}
SPILL;return;
L1000aa7:;goto Lb32;
L1000aa8:;goto Lb46;
L1000aaa:;goto Lb21;
L1000ab0:;{int t1=X[atx(r3)];int t2=lim(a);a=(i64)(t1)<<32;y0=t2;} goto Lab1;
L1000ab1:; goto Lab2;
L1000afe:; goto Laff;
L2000aa7:;{u32 t1=r0;int t2=lim(b),t3=lim(a);r0=(r0-1)&0xffffff;{u64 q=b;fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;X[tox(t1)]=t2;X[toy(t1)]=t3;} goto Laa8;
L2000aa8:;{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r4=(r4-1)&0xffffff;x0=t2;y0=t4;} goto Laa9;
L2000aaa:;{u32 t1=r0;int t2=X[aty(t1)];r0=(r0-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;x1=t2;} goto Laab;
L2000ab0:;{int t1=X[atx(r3)];int t2=lim(a);u32 t3=r6;r6=agu(r6,sx(1),m6);a=(i64)(t1)<<32;X[toy(t3)]=t2;} goto Lab1;
L2000ab1:;{int t1=y0;u32 t2=r6;r6=agu(r6,sx(1),m6);X[toy(t2)]=t1;} goto Lab2;
L2000afe:;{SPILL;f_be6_1(S);FILL;} goto Laff;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r6=r6;S.n0=n0;S.n1=n1;S.n2=n2;S.n4=n4;S.n5=n5;S.n6=n6;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r6=S.r6;n0=S.n0;n1=S.n1;n2=S.n2;n4=S.n4;n5=S.n5;n6=S.n6;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_b0b_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r6=S.r6;u32 n0=S.n0;u32 n1=S.n1;u32 n2=S.n2;u32 n4=S.n4;u32 n5=S.n5;u32 n6=S.n6;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc29de3=0;
goto Lb0b;
Laa7:;switch(S.over[8]){case 0xc0b32:goto L1000aa7;case 0x4b5014:goto L2000aa7;default:SPILL;S.trap(0xaa7,S.over[8]);return;}
Laa8:;switch(S.over[9]){case 0xc0b46:goto L1000aa8;case 0xe09800:goto L2000aa8;default:SPILL;S.trap(0xaa8,S.over[9]);return;}
Laa9:;{int t1=lim(a);u32 t2=r0;int t3=X[aty(t2)];r0=(r0-n0)&0xffffff;{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x1=t1;y0=t3;}
Laaa:;switch(S.over[10]){case 0xc0b21:goto L1000aaa;case 0x4dd0aa:goto L2000aaa;default:SPILL;S.trap(0xaaa,S.over[10]);return;}
Laab:;{u32 t1=r0;int t2=X[atx(t1)],t3=X[aty(t1)];r0=(r0+1)&0xffffff;a=((i64)x1<<32);y1=t2;y0=t3;}
{int t1=lim(b);int t2=lim(b);u32 t3=r0;r0=(r0-1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)y1*x1<<9),&a);fz=fe=a;x0=t1;X[toy(t3)]=t2;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r4=(r4-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;b=(i64)(t2)<<32;y1=t4;}
{int t1=x1;u32 t2=r0;u32 t3=r4;int t4=X[aty(t3)];r0=(r0-1)&0xffffff;r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;X[tox(t2)]=t1;y0=t4;}
if((fe>>55)!=(fe>>63)){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
Lab0:;switch(S.over[11]){case 0x18a300:goto L1000ab0;case 0xbac300:goto L2000ab0;default:SPILL;S.trap(0xab0,S.over[11]);return;}
Lab1:;switch(S.over[12]){case 0x0:goto L1000ab1;case 0x4e5e00:goto L2000ab1;default:SPILL;S.trap(0xab1,S.over[12]);return;}
Lab2:;{r4=(r4+n4)&0xffffff;}
{int t1=X[aty(r4)];y0=t1;}
{int t1=y0;u32 t2=r0;{u32&r=t2;r=(r+0xc)&0xffffff;}X[toy(t2)]=t1;}
{int t1=Y[0x904];x0=t1;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0xe)&0xffffff;}X[tox(t2)]=t1;}
{int t1=Y[0x907];x0=t1;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0xe)&0xffffff;}X[toy(t2)]=t1;}
{int t1=X[0x2ce2d];a=(i64)(t1)<<32;}
{x0=2;}
{int t1=X[0x3];{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;r0=(t1)&0xffffff;}
if(fz==0)goto L29dc7;
SPILL;return;
Lafe:;switch(S.over[21]){case 0x0:goto L1000afe;case 0xd0be6:goto L2000afe;default:SPILL;S.trap(0xafe,S.over[21]);return;}
Laff:;{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r5;int t4=X[aty(t3)];r0=(r0-1)&0xffffff;r5=(r5+1)&0xffffff;x0=t2;y0=t4;}
{x0=8323072;}
{int t1=x0;u32 t2=r0;u32 t3=r5;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r5=(r5+1)&0xffffff;X[tox(t2)]=t1;y0=t4;}
{int t1=X[0x2ce28];y0=t1;}
{u32 t1=r1;int t2=X[aty(t1)];r1=(r1-1)&0xffffff;x0=t2;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1-n1)&0xffffff;x1=t2;}
{u32 t1=r5;int t2=X[atx(t1)];r5=(r5-1)&0xffffff;a=(i64)(t2)<<32;}
{r5=(r5-1)&0xffffff;}
{int t1=y0;u32 t2=r5;r5=(r5-n5)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;X[toy(t2)]=t1;}
{int t1=X[aty(r0)];fv=__builtin_sub_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;b=(i64)(t1)<<32;}
goto Laa7;
Lb0b:;{r0=(r0+1)&0xffffff;}
{r1=(r1+n1)&0xffffff;}
{int t1=lim(b);X[toy(r4)]=t1;}
switch(S.over[22]){case 0x0:goto L1000b0e;case 0xc0afe:goto L2000b0e;default:SPILL;S.trap(0xb0e,S.over[22]);return;}
Lb0f:;switch(S.over[23]){case 0x0:goto L1000b0f;case 0xd0bf7:goto L2000b0f;default:SPILL;S.trap(0xb0f,S.over[23]);return;}
Lb10:;{r0=(r0-1)&0xffffff;}
{x0=8323072;}
{int t1=x0;u32 t2=r0;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=X[0x2ce28];x0=t1;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1-1)&0xffffff;a=(i64)(t2)<<32;}
{u32 t1=r1;int t2=X[atx(t1)],t3=X[aty(t1)];r1=(r1+1)&0xffffff;y1=t2;y0=t3;}
{u32 t1=r1;int t2=X[aty(t1)];r1=(r1-n1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;y0=t2;}
{{i64 s=a;int n=5;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{int t1=x0;u32 t2=r5;r5=(r5-n5)&0xffffff;X[toy(t2)]=t1;}
{int t1=lim(a);r2=(t1)&0xffffff;}
{r1=(r1-1)&0xffffff;}


{int t1=X[atx(r2)];a=((i64)x0*y1<<9);fv=0;fz=fe=a;x0=t1;}
{int t1=X[aty(r0)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;b=(i64)(t1)<<32;}
goto Laa7;
Lb21:;{r0=(r0-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;}
{r0=(r0-1)&0xffffff;}
{int t1=lim(b);{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;y0=t1;}
{int t1=X[atx(r0)],t2=X[aty(r0)];{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;x1=t1;x0=t2;}
{int t1=y0;u32 t2=r0;r0=(r0-1)&0xffffff;{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;X[toy(t2)]=t1;}
{int t1=X[atx(r0)],t2=X[aty(r0)];{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;y1=t1;y0=t2;}
{int t1=x1;X[toy(r0)]=t1;}
{int t1=y0;u32 t2=r0;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r0;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;}
{fv=__builtin_add_overflow(b,((i64)y1*524288<<9),&b);fz=fe=b;}
{fv=__builtin_add_overflow(b,((i64)y0*2097152<<9),&b);fz=fe=b;}
{fv=__builtin_add_overflow(b,((i64)x1*524288<<9),&b);fz=fe=b;}
{fv=__builtin_add_overflow(b,((i64)x1*2097152<<9),&b);fz=fe=b;}
{fv=__builtin_add_overflow(b,((i64)x0*2097152<<9),&b);fz=fe=b;}
{r0=(r0+1)&0xffffff;}
{u32 t1=r0;int t2=X[aty(t1)];r0=(r0-1)&0xffffff;x1=t2;}
goto Laab;
Lb32:;{u32 t1=r0;int t2=lim(b),t3=lim(a);r0=(r0-1)&0xffffff;{u64 q=b;fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;X[tox(t1)]=t2;X[toy(t1)]=t3;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0-n0)&0xffffff;x0=t2;}
{r0=(r0+1)&0xffffff;}
{int t1=lim(a);u32 t2=r0;int t3=X[aty(t2)];r0=(r0+1)&0xffffff;a=b;x1=t1;y0=t3;}
{int t1=X[atx(r0)],t2=X[aty(r0)];fv=__builtin_add_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;y1=t1;y0=t2;}
{u32 t1=r4;int t2=X[aty(t1)];r4=(r4-1)&0xffffff;b=(i64)(t2)<<32;}
goto Lb3c;
Lb3c:;{u32 t1=r0;int t2=lim(b),t3=lim(a);r0=(r0-1)&0xffffff;{u64 q=((i64)y1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;X[tox(t1)]=t2;X[toy(t1)]=t3;}
{u32 t1=r0;int t2=y1,t3=y0;r0=(r0-1)&0xffffff;{u64 q=((i64)y0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;X[tox(t1)]=t2;X[toy(t1)]=t3;}
{int t1=lim(b);b=((i64)y1<<32);x1=t1;}
{int t1=X[atx(r0)];int t2=lim(a);a=((i64)y0<<32);x0=t1;y0=t2;}
{u32 t1=r4;int t2=X[aty(t1)];r4=(r4-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;y1=t2;}
{int t1=X[aty(r0)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;y0=t1;}
{int t1=lim(b);b=((i64)x0<<32);X[tox(r6)]=t1;}
{u32 t1=r4;int t2=X[aty(t1)];r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;y0=t2;}
if((fe>>55)!=(fe>>63)){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
goto Lab0;
Lb46:;{u32 t1=r0;int t2=X[atx(t1)];int t3=lim(a);r0=(r0+1)&0xffffff;x0=t2;y1=t3;}
{u32 t1=r4;int t2=X[aty(t1)];r4=(r4-n4)&0xffffff;fv=__builtin_add_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4-1)&0xffffff;x1=t2;}
{int t1=lim(b);u32 t2=r0;int t3=X[aty(t2)];r0=(r0-n0)&0xffffff;b=((i64)x1*y0<<9);fv=0;fz=fe=b;x0=t1;y1=t3;}
{int t1=X[aty(r4)];a=((i64)y0*x0<<9);fv=0;fz=fe=a;x1=t1;}
{{i64 s=a;int n=2;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+n4)&0xffffff;fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;y0=t2;}
{int t1=lim(a);{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;x0=t1;}
{fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x0=0;}
goto Laaa;
L29dc7:;{int t1=X[0x2ce26];x0=t1;}
{int t1=X[0x2ce27];a=(i64)(t1)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;b=(i64)(8388607)<<32;}
if((fz<0)!=fv){a=((i64)x0<<32);}
{int t1=X[0x2f050];{u64 q=a;fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=t1;}
{a=((i64)x0<<32);}
{{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}

{int t1=lim(a);a=((i64)x0<<32);x1=t1;}
{{u64 q=b;fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=0;}
if((fz<0)!=fv){a=((i64)x0<<32);}

{int t1=lim(a);y1=t1;}
{u32 t1=r6;{u32&r=t1;r=agu(r,sx(0x1),m6);}r2=((int)t1)&0xffffff;}
{int t1=sx(n6);n2=(t1)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x29)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=X[aty(r6)];y0=t1;}
{a=((i64)y0<<32);}
{fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;}
{int t1=X[aty(r2)];fv=__builtin_add_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;x0=t1;}
{int t1=x0;b=(i64)(t1)<<32;}
{int t1=lim(a);u32 t2=r6;r6=agu(r6,sx(n6),m6);fv=__builtin_sub_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;X[toy(t2)]=t1;}
{int t1=X[aty(r6)];fv=__builtin_add_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;y0=t1;}
{a=((i64)y0<<32);}
lc29de3=63;if(!lc29de3)goto L29deb;
L29de5:;{int t1=lim(b);u32 t2=r2;r2=(r2+n2)&0xffffff;fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;X[toy(t2)]=t1;}
{int t1=X[aty(r2)];fv=__builtin_add_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;x0=t1;}
{int t1=x0;b=(i64)(t1)<<32;}
{int t1=lim(a);u32 t2=r6;r6=agu(r6,sx(n6),m6);fv=__builtin_sub_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;X[toy(t2)]=t1;}
{int t1=X[aty(r6)];fv=__builtin_add_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;y0=t1;}
{a=((i64)y0<<32);} E29de3:if(--lc29de3>0)goto L29de5;
L29deb:;{int t1=lim(b);u32 t2=r2;r2=(r2+n2)&0xffffff;X[toy(t2)]=t1;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x29)&0xffffff;}X[tox(t2)]=t1;}
SPILL;return;
L1000aa7:;goto Lb32;
L1000aa8:;goto Lb46;
L1000aaa:;goto Lb21;
L1000ab0:;{int t1=X[atx(r3)];int t2=lim(a);a=(i64)(t1)<<32;y0=t2;} goto Lab1;
L1000ab1:; goto Lab2;
L1000afe:; goto Laff;
L1000b0e:; goto Lb0f;
L1000b0f:; goto Lb10;
L2000aa7:;{u32 t1=r0;int t2=lim(b),t3=lim(a);r0=(r0-1)&0xffffff;{u64 q=b;fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;X[tox(t1)]=t2;X[toy(t1)]=t3;} goto Laa8;
L2000aa8:;{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r4=(r4-1)&0xffffff;x0=t2;y0=t4;} goto Laa9;
L2000aaa:;{u32 t1=r0;int t2=X[aty(t1)];r0=(r0-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;x1=t2;} goto Laab;
L2000ab0:;{int t1=X[atx(r3)];int t2=lim(a);u32 t3=r6;r6=agu(r6,sx(1),m6);a=(i64)(t1)<<32;X[toy(t3)]=t2;} goto Lab1;
L2000ab1:;{int t1=y0;u32 t2=r6;r6=agu(r6,sx(1),m6);X[toy(t2)]=t1;} goto Lab2;
L2000afe:;{SPILL;f_be6_1(S);FILL;} goto Laff;
L2000b0e:;goto Lafe;
L2000b0f:;{SPILL;f_bf7_1(S);FILL;} goto Lb10;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r2=r2;S.r3=r3;S.r4=r4;S.r6=r6;S.n2=n2;S.n4=n4;S.n6=n6;S.m0=m0;S.m2=m2;S.m3=m3;S.m4=m4;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r2=S.r2;r3=S.r3;r4=S.r4;r6=S.r6;n2=S.n2;n4=S.n4;n6=S.n6;m0=S.m0;m2=S.m2;m3=S.m3;m4=S.m4;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_b21_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r6=S.r6;u32 n2=S.n2;u32 n4=S.n4;u32 n6=S.n6;u32 m0=S.m0;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc29de3=0;
goto Lb21;
Laab:;{u32 t1=r0;int t2=X[atx(t1)],t3=X[aty(t1)];r0=(r0+1)&0xffffff;a=((i64)x1<<32);y1=t2;y0=t3;}
{int t1=lim(b);int t2=lim(b);u32 t3=r0;r0=(r0-1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)y1*x1<<9),&a);fz=fe=a;x0=t1;X[toy(t3)]=t2;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r4=(r4-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;b=(i64)(t2)<<32;y1=t4;}
{int t1=x1;u32 t2=r0;u32 t3=r4;int t4=X[aty(t3)];r0=(r0-1)&0xffffff;r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;X[tox(t2)]=t1;y0=t4;}
if((fe>>55)!=(fe>>63)){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
switch(S.over[11]){case 0x18a300:goto L1000ab0;case 0xbac300:goto L2000ab0;default:SPILL;S.trap(0xab0,S.over[11]);return;}
Lab1:;switch(S.over[12]){case 0x0:goto L1000ab1;case 0x4e5e00:goto L2000ab1;default:SPILL;S.trap(0xab1,S.over[12]);return;}
Lab2:;{r4=(r4+n4)&0xffffff;}
{int t1=X[aty(r4)];y0=t1;}
{int t1=y0;u32 t2=r0;{u32&r=t2;r=(r+0xc)&0xffffff;}X[toy(t2)]=t1;}
{int t1=Y[0x904];x0=t1;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0xe)&0xffffff;}X[tox(t2)]=t1;}
{int t1=Y[0x907];x0=t1;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0xe)&0xffffff;}X[toy(t2)]=t1;}
{int t1=X[0x2ce2d];a=(i64)(t1)<<32;}
{x0=2;}
{int t1=X[0x3];{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;r0=(t1)&0xffffff;}
if(fz==0)goto L29dc7;
SPILL;return;
Lb21:;{r0=(r0-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;}
{r0=(r0-1)&0xffffff;}
{int t1=lim(b);{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;y0=t1;}
{int t1=X[atx(r0)],t2=X[aty(r0)];{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;x1=t1;x0=t2;}
{int t1=y0;u32 t2=r0;r0=(r0-1)&0xffffff;{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;X[toy(t2)]=t1;}
{int t1=X[atx(r0)],t2=X[aty(r0)];{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;y1=t1;y0=t2;}
{int t1=x1;X[toy(r0)]=t1;}
{int t1=y0;u32 t2=r0;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r0;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;}
{fv=__builtin_add_overflow(b,((i64)y1*524288<<9),&b);fz=fe=b;}
{fv=__builtin_add_overflow(b,((i64)y0*2097152<<9),&b);fz=fe=b;}
{fv=__builtin_add_overflow(b,((i64)x1*524288<<9),&b);fz=fe=b;}
{fv=__builtin_add_overflow(b,((i64)x1*2097152<<9),&b);fz=fe=b;}
{fv=__builtin_add_overflow(b,((i64)x0*2097152<<9),&b);fz=fe=b;}
{r0=(r0+1)&0xffffff;}
{u32 t1=r0;int t2=X[aty(t1)];r0=(r0-1)&0xffffff;x1=t2;}
goto Laab;
L29dc7:;{int t1=X[0x2ce26];x0=t1;}
{int t1=X[0x2ce27];a=(i64)(t1)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;b=(i64)(8388607)<<32;}
if((fz<0)!=fv){a=((i64)x0<<32);}
{int t1=X[0x2f050];{u64 q=a;fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=t1;}
{a=((i64)x0<<32);}
{{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}

{int t1=lim(a);a=((i64)x0<<32);x1=t1;}
{{u64 q=b;fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=0;}
if((fz<0)!=fv){a=((i64)x0<<32);}

{int t1=lim(a);y1=t1;}
{u32 t1=r6;{u32&r=t1;r=agu(r,sx(0x1),m6);}r2=((int)t1)&0xffffff;}
{int t1=sx(n6);n2=(t1)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x29)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=X[aty(r6)];y0=t1;}
{a=((i64)y0<<32);}
{fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;}
{int t1=X[aty(r2)];fv=__builtin_add_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;x0=t1;}
{int t1=x0;b=(i64)(t1)<<32;}
{int t1=lim(a);u32 t2=r6;r6=agu(r6,sx(n6),m6);fv=__builtin_sub_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;X[toy(t2)]=t1;}
{int t1=X[aty(r6)];fv=__builtin_add_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;y0=t1;}
{a=((i64)y0<<32);}
lc29de3=63;if(!lc29de3)goto L29deb;
L29de5:;{int t1=lim(b);u32 t2=r2;r2=(r2+n2)&0xffffff;fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;X[toy(t2)]=t1;}
{int t1=X[aty(r2)];fv=__builtin_add_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;x0=t1;}
{int t1=x0;b=(i64)(t1)<<32;}
{int t1=lim(a);u32 t2=r6;r6=agu(r6,sx(n6),m6);fv=__builtin_sub_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;X[toy(t2)]=t1;}
{int t1=X[aty(r6)];fv=__builtin_add_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;y0=t1;}
{a=((i64)y0<<32);} E29de3:if(--lc29de3>0)goto L29de5;
L29deb:;{int t1=lim(b);u32 t2=r2;r2=(r2+n2)&0xffffff;X[toy(t2)]=t1;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x29)&0xffffff;}X[tox(t2)]=t1;}
SPILL;return;
L1000ab0:;{int t1=X[atx(r3)];int t2=lim(a);a=(i64)(t1)<<32;y0=t2;} goto Lab1;
L1000ab1:; goto Lab2;
L2000ab0:;{int t1=X[atx(r3)];int t2=lim(a);u32 t3=r6;r6=agu(r6,sx(1),m6);a=(i64)(t1)<<32;X[toy(t3)]=t2;} goto Lab1;
L2000ab1:;{int t1=y0;u32 t2=r6;r6=agu(r6,sx(1),m6);X[toy(t2)]=t1;} goto Lab2;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r2=r2;S.r3=r3;S.r4=r4;S.r6=r6;S.n0=n0;S.n2=n2;S.n4=n4;S.n6=n6;S.m0=m0;S.m2=m2;S.m3=m3;S.m4=m4;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r2=S.r2;r3=S.r3;r4=S.r4;r6=S.r6;n0=S.n0;n2=S.n2;n4=S.n4;n6=S.n6;m0=S.m0;m2=S.m2;m3=S.m3;m4=S.m4;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_b32_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r6=S.r6;u32 n0=S.n0;u32 n2=S.n2;u32 n4=S.n4;u32 n6=S.n6;u32 m0=S.m0;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc29de3=0;
goto Lb32;
Lab0:;switch(S.over[11]){case 0x18a300:goto L1000ab0;case 0xbac300:goto L2000ab0;default:SPILL;S.trap(0xab0,S.over[11]);return;}
Lab1:;switch(S.over[12]){case 0x0:goto L1000ab1;case 0x4e5e00:goto L2000ab1;default:SPILL;S.trap(0xab1,S.over[12]);return;}
Lab2:;{r4=(r4+n4)&0xffffff;}
{int t1=X[aty(r4)];y0=t1;}
{int t1=y0;u32 t2=r0;{u32&r=t2;r=(r+0xc)&0xffffff;}X[toy(t2)]=t1;}
{int t1=Y[0x904];x0=t1;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0xe)&0xffffff;}X[tox(t2)]=t1;}
{int t1=Y[0x907];x0=t1;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0xe)&0xffffff;}X[toy(t2)]=t1;}
{int t1=X[0x2ce2d];a=(i64)(t1)<<32;}
{x0=2;}
{int t1=X[0x3];{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;r0=(t1)&0xffffff;}
if(fz==0)goto L29dc7;
SPILL;return;
Lb32:;{u32 t1=r0;int t2=lim(b),t3=lim(a);r0=(r0-1)&0xffffff;{u64 q=b;fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;X[tox(t1)]=t2;X[toy(t1)]=t3;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0-n0)&0xffffff;x0=t2;}
{r0=(r0+1)&0xffffff;}
{int t1=lim(a);u32 t2=r0;int t3=X[aty(t2)];r0=(r0+1)&0xffffff;a=b;x1=t1;y0=t3;}
{int t1=X[atx(r0)],t2=X[aty(r0)];fv=__builtin_add_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;y1=t1;y0=t2;}
{u32 t1=r4;int t2=X[aty(t1)];r4=(r4-1)&0xffffff;b=(i64)(t2)<<32;}
goto Lb3c;
Lb3c:;{u32 t1=r0;int t2=lim(b),t3=lim(a);r0=(r0-1)&0xffffff;{u64 q=((i64)y1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;X[tox(t1)]=t2;X[toy(t1)]=t3;}
{u32 t1=r0;int t2=y1,t3=y0;r0=(r0-1)&0xffffff;{u64 q=((i64)y0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;X[tox(t1)]=t2;X[toy(t1)]=t3;}
{int t1=lim(b);b=((i64)y1<<32);x1=t1;}
{int t1=X[atx(r0)];int t2=lim(a);a=((i64)y0<<32);x0=t1;y0=t2;}
{u32 t1=r4;int t2=X[aty(t1)];r4=(r4-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;y1=t2;}
{int t1=X[aty(r0)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;y0=t1;}
{int t1=lim(b);b=((i64)x0<<32);X[tox(r6)]=t1;}
{u32 t1=r4;int t2=X[aty(t1)];r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;y0=t2;}
if((fe>>55)!=(fe>>63)){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
goto Lab0;
L29dc7:;{int t1=X[0x2ce26];x0=t1;}
{int t1=X[0x2ce27];a=(i64)(t1)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;b=(i64)(8388607)<<32;}
if((fz<0)!=fv){a=((i64)x0<<32);}
{int t1=X[0x2f050];{u64 q=a;fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=t1;}
{a=((i64)x0<<32);}
{{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}

{int t1=lim(a);a=((i64)x0<<32);x1=t1;}
{{u64 q=b;fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=0;}
if((fz<0)!=fv){a=((i64)x0<<32);}

{int t1=lim(a);y1=t1;}
{u32 t1=r6;{u32&r=t1;r=agu(r,sx(0x1),m6);}r2=((int)t1)&0xffffff;}
{int t1=sx(n6);n2=(t1)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x29)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=X[aty(r6)];y0=t1;}
{a=((i64)y0<<32);}
{fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;}
{int t1=X[aty(r2)];fv=__builtin_add_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;x0=t1;}
{int t1=x0;b=(i64)(t1)<<32;}
{int t1=lim(a);u32 t2=r6;r6=agu(r6,sx(n6),m6);fv=__builtin_sub_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;X[toy(t2)]=t1;}
{int t1=X[aty(r6)];fv=__builtin_add_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;y0=t1;}
{a=((i64)y0<<32);}
lc29de3=63;if(!lc29de3)goto L29deb;
L29de5:;{int t1=lim(b);u32 t2=r2;r2=(r2+n2)&0xffffff;fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;X[toy(t2)]=t1;}
{int t1=X[aty(r2)];fv=__builtin_add_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;x0=t1;}
{int t1=x0;b=(i64)(t1)<<32;}
{int t1=lim(a);u32 t2=r6;r6=agu(r6,sx(n6),m6);fv=__builtin_sub_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;X[toy(t2)]=t1;}
{int t1=X[aty(r6)];fv=__builtin_add_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;y0=t1;}
{a=((i64)y0<<32);} E29de3:if(--lc29de3>0)goto L29de5;
L29deb:;{int t1=lim(b);u32 t2=r2;r2=(r2+n2)&0xffffff;X[toy(t2)]=t1;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x29)&0xffffff;}X[tox(t2)]=t1;}
SPILL;return;
L1000ab0:;{int t1=X[atx(r3)];int t2=lim(a);a=(i64)(t1)<<32;y0=t2;} goto Lab1;
L1000ab1:; goto Lab2;
L2000ab0:;{int t1=X[atx(r3)];int t2=lim(a);u32 t3=r6;r6=agu(r6,sx(1),m6);a=(i64)(t1)<<32;X[toy(t3)]=t2;} goto Lab1;
L2000ab1:;{int t1=y0;u32 t2=r6;r6=agu(r6,sx(1),m6);X[toy(t2)]=t1;} goto Lab2;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r2=r2;S.r3=r3;S.r4=r4;S.r6=r6;S.n2=n2;S.n4=n4;S.n6=n6;S.m0=m0;S.m2=m2;S.m3=m3;S.m4=m4;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r2=S.r2;r3=S.r3;r4=S.r4;r6=S.r6;n2=S.n2;n4=S.n4;n6=S.n6;m0=S.m0;m2=S.m2;m3=S.m3;m4=S.m4;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_b39_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r6=S.r6;u32 n2=S.n2;u32 n4=S.n4;u32 n6=S.n6;u32 m0=S.m0;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc29de3=0;
goto Lb39;
Lab0:;switch(S.over[11]){case 0x18a300:goto L1000ab0;case 0xbac300:goto L2000ab0;default:SPILL;S.trap(0xab0,S.over[11]);return;}
Lab1:;switch(S.over[12]){case 0x0:goto L1000ab1;case 0x4e5e00:goto L2000ab1;default:SPILL;S.trap(0xab1,S.over[12]);return;}
Lab2:;{r4=(r4+n4)&0xffffff;}
{int t1=X[aty(r4)];y0=t1;}
{int t1=y0;u32 t2=r0;{u32&r=t2;r=(r+0xc)&0xffffff;}X[toy(t2)]=t1;}
{int t1=Y[0x904];x0=t1;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0xe)&0xffffff;}X[tox(t2)]=t1;}
{int t1=Y[0x907];x0=t1;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0xe)&0xffffff;}X[toy(t2)]=t1;}
{int t1=X[0x2ce2d];a=(i64)(t1)<<32;}
{x0=2;}
{int t1=X[0x3];{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;r0=(t1)&0xffffff;}
if(fz==0)goto L29dc7;
SPILL;return;
Lb39:;{r0=(r0+1)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)],t3=X[aty(t1)];r0=(r0+1)&0xffffff;y1=t2;y0=t3;}
{int t1=X[atx(r0)],t2=X[aty(r0)];b=(i64)(t1)<<32;a=(i64)(t2)<<32;}
{u32 t1=r0;int t2=lim(b),t3=lim(a);r0=(r0-1)&0xffffff;{u64 q=((i64)y1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;X[tox(t1)]=t2;X[toy(t1)]=t3;}
{u32 t1=r0;int t2=y1,t3=y0;r0=(r0-1)&0xffffff;{u64 q=((i64)y0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;X[tox(t1)]=t2;X[toy(t1)]=t3;}
{int t1=lim(b);b=((i64)y1<<32);x1=t1;}
{int t1=X[atx(r0)];int t2=lim(a);a=((i64)y0<<32);x0=t1;y0=t2;}
{u32 t1=r4;int t2=X[aty(t1)];r4=(r4-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;y1=t2;}
{int t1=X[aty(r0)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;y0=t1;}
{int t1=lim(b);b=((i64)x0<<32);X[tox(r6)]=t1;}
{u32 t1=r4;int t2=X[aty(t1)];r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;y0=t2;}
if((fe>>55)!=(fe>>63)){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
goto Lab0;
L29dc7:;{int t1=X[0x2ce26];x0=t1;}
{int t1=X[0x2ce27];a=(i64)(t1)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;b=(i64)(8388607)<<32;}
if((fz<0)!=fv){a=((i64)x0<<32);}
{int t1=X[0x2f050];{u64 q=a;fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=t1;}
{a=((i64)x0<<32);}
{{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}

{int t1=lim(a);a=((i64)x0<<32);x1=t1;}
{{u64 q=b;fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=0;}
if((fz<0)!=fv){a=((i64)x0<<32);}

{int t1=lim(a);y1=t1;}
{u32 t1=r6;{u32&r=t1;r=agu(r,sx(0x1),m6);}r2=((int)t1)&0xffffff;}
{int t1=sx(n6);n2=(t1)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x29)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=X[aty(r6)];y0=t1;}
{a=((i64)y0<<32);}
{fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;}
{int t1=X[aty(r2)];fv=__builtin_add_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;x0=t1;}
{int t1=x0;b=(i64)(t1)<<32;}
{int t1=lim(a);u32 t2=r6;r6=agu(r6,sx(n6),m6);fv=__builtin_sub_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;X[toy(t2)]=t1;}
{int t1=X[aty(r6)];fv=__builtin_add_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;y0=t1;}
{a=((i64)y0<<32);}
lc29de3=63;if(!lc29de3)goto L29deb;
L29de5:;{int t1=lim(b);u32 t2=r2;r2=(r2+n2)&0xffffff;fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;X[toy(t2)]=t1;}
{int t1=X[aty(r2)];fv=__builtin_add_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;x0=t1;}
{int t1=x0;b=(i64)(t1)<<32;}
{int t1=lim(a);u32 t2=r6;r6=agu(r6,sx(n6),m6);fv=__builtin_sub_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;X[toy(t2)]=t1;}
{int t1=X[aty(r6)];fv=__builtin_add_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;y0=t1;}
{a=((i64)y0<<32);} E29de3:if(--lc29de3>0)goto L29de5;
L29deb:;{int t1=lim(b);u32 t2=r2;r2=(r2+n2)&0xffffff;X[toy(t2)]=t1;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x29)&0xffffff;}X[tox(t2)]=t1;}
SPILL;return;
L1000ab0:;{int t1=X[atx(r3)];int t2=lim(a);a=(i64)(t1)<<32;y0=t2;} goto Lab1;
L1000ab1:; goto Lab2;
L2000ab0:;{int t1=X[atx(r3)];int t2=lim(a);u32 t3=r6;r6=agu(r6,sx(1),m6);a=(i64)(t1)<<32;X[toy(t3)]=t2;} goto Lab1;
L2000ab1:;{int t1=y0;u32 t2=r6;r6=agu(r6,sx(1),m6);X[toy(t2)]=t1;} goto Lab2;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r2=r2;S.r3=r3;S.r4=r4;S.r6=r6;S.n0=n0;S.n2=n2;S.n4=n4;S.n6=n6;S.m0=m0;S.m2=m2;S.m3=m3;S.m4=m4;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r2=S.r2;r3=S.r3;r4=S.r4;r6=S.r6;n0=S.n0;n2=S.n2;n4=S.n4;n6=S.n6;m0=S.m0;m2=S.m2;m3=S.m3;m4=S.m4;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_b46_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r6=S.r6;u32 n0=S.n0;u32 n2=S.n2;u32 n4=S.n4;u32 n6=S.n6;u32 m0=S.m0;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc29de3=0;
goto Lb46;
Laaa:;switch(S.over[10]){case 0xc0b21:goto L1000aaa;case 0x4dd0aa:goto L2000aaa;default:SPILL;S.trap(0xaaa,S.over[10]);return;}
Laab:;{u32 t1=r0;int t2=X[atx(t1)],t3=X[aty(t1)];r0=(r0+1)&0xffffff;a=((i64)x1<<32);y1=t2;y0=t3;}
{int t1=lim(b);int t2=lim(b);u32 t3=r0;r0=(r0-1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)y1*x1<<9),&a);fz=fe=a;x0=t1;X[toy(t3)]=t2;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r4=(r4-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;b=(i64)(t2)<<32;y1=t4;}
{int t1=x1;u32 t2=r0;u32 t3=r4;int t4=X[aty(t3)];r0=(r0-1)&0xffffff;r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;X[tox(t2)]=t1;y0=t4;}
if((fe>>55)!=(fe>>63)){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
switch(S.over[11]){case 0x18a300:goto L1000ab0;case 0xbac300:goto L2000ab0;default:SPILL;S.trap(0xab0,S.over[11]);return;}
Lab1:;switch(S.over[12]){case 0x0:goto L1000ab1;case 0x4e5e00:goto L2000ab1;default:SPILL;S.trap(0xab1,S.over[12]);return;}
Lab2:;{r4=(r4+n4)&0xffffff;}
{int t1=X[aty(r4)];y0=t1;}
{int t1=y0;u32 t2=r0;{u32&r=t2;r=(r+0xc)&0xffffff;}X[toy(t2)]=t1;}
{int t1=Y[0x904];x0=t1;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0xe)&0xffffff;}X[tox(t2)]=t1;}
{int t1=Y[0x907];x0=t1;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0xe)&0xffffff;}X[toy(t2)]=t1;}
{int t1=X[0x2ce2d];a=(i64)(t1)<<32;}
{x0=2;}
{int t1=X[0x3];{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;r0=(t1)&0xffffff;}
if(fz==0)goto L29dc7;
SPILL;return;
Lb21:;{r0=(r0-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;}
{r0=(r0-1)&0xffffff;}
{int t1=lim(b);{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;y0=t1;}
{int t1=X[atx(r0)],t2=X[aty(r0)];{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;x1=t1;x0=t2;}
{int t1=y0;u32 t2=r0;r0=(r0-1)&0xffffff;{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;X[toy(t2)]=t1;}
{int t1=X[atx(r0)],t2=X[aty(r0)];{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;y1=t1;y0=t2;}
{int t1=x1;X[toy(r0)]=t1;}
{int t1=y0;u32 t2=r0;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r0;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;}
{fv=__builtin_add_overflow(b,((i64)y1*524288<<9),&b);fz=fe=b;}
{fv=__builtin_add_overflow(b,((i64)y0*2097152<<9),&b);fz=fe=b;}
{fv=__builtin_add_overflow(b,((i64)x1*524288<<9),&b);fz=fe=b;}
{fv=__builtin_add_overflow(b,((i64)x1*2097152<<9),&b);fz=fe=b;}
{fv=__builtin_add_overflow(b,((i64)x0*2097152<<9),&b);fz=fe=b;}
{r0=(r0+1)&0xffffff;}
{u32 t1=r0;int t2=X[aty(t1)];r0=(r0-1)&0xffffff;x1=t2;}
goto Laab;
Lb46:;{u32 t1=r0;int t2=X[atx(t1)];int t3=lim(a);r0=(r0+1)&0xffffff;x0=t2;y1=t3;}
{u32 t1=r4;int t2=X[aty(t1)];r4=(r4-n4)&0xffffff;fv=__builtin_add_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4-1)&0xffffff;x1=t2;}
{int t1=lim(b);u32 t2=r0;int t3=X[aty(t2)];r0=(r0-n0)&0xffffff;b=((i64)x1*y0<<9);fv=0;fz=fe=b;x0=t1;y1=t3;}
{int t1=X[aty(r4)];a=((i64)y0*x0<<9);fv=0;fz=fe=a;x1=t1;}
{{i64 s=a;int n=2;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+n4)&0xffffff;fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;y0=t2;}
{int t1=lim(a);{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;x0=t1;}
{fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x0=0;}
goto Laaa;
L29dc7:;{int t1=X[0x2ce26];x0=t1;}
{int t1=X[0x2ce27];a=(i64)(t1)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;b=(i64)(8388607)<<32;}
if((fz<0)!=fv){a=((i64)x0<<32);}
{int t1=X[0x2f050];{u64 q=a;fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=t1;}
{a=((i64)x0<<32);}
{{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}

{int t1=lim(a);a=((i64)x0<<32);x1=t1;}
{{u64 q=b;fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=0;}
if((fz<0)!=fv){a=((i64)x0<<32);}

{int t1=lim(a);y1=t1;}
{u32 t1=r6;{u32&r=t1;r=agu(r,sx(0x1),m6);}r2=((int)t1)&0xffffff;}
{int t1=sx(n6);n2=(t1)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x29)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=X[aty(r6)];y0=t1;}
{a=((i64)y0<<32);}
{fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;}
{int t1=X[aty(r2)];fv=__builtin_add_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;x0=t1;}
{int t1=x0;b=(i64)(t1)<<32;}
{int t1=lim(a);u32 t2=r6;r6=agu(r6,sx(n6),m6);fv=__builtin_sub_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;X[toy(t2)]=t1;}
{int t1=X[aty(r6)];fv=__builtin_add_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;y0=t1;}
{a=((i64)y0<<32);}
lc29de3=63;if(!lc29de3)goto L29deb;
L29de5:;{int t1=lim(b);u32 t2=r2;r2=(r2+n2)&0xffffff;fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;X[toy(t2)]=t1;}
{int t1=X[aty(r2)];fv=__builtin_add_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;x0=t1;}
{int t1=x0;b=(i64)(t1)<<32;}
{int t1=lim(a);u32 t2=r6;r6=agu(r6,sx(n6),m6);fv=__builtin_sub_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;X[toy(t2)]=t1;}
{int t1=X[aty(r6)];fv=__builtin_add_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;y0=t1;}
{a=((i64)y0<<32);} E29de3:if(--lc29de3>0)goto L29de5;
L29deb:;{int t1=lim(b);u32 t2=r2;r2=(r2+n2)&0xffffff;X[toy(t2)]=t1;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x29)&0xffffff;}X[tox(t2)]=t1;}
SPILL;return;
L1000aaa:;goto Lb21;
L1000ab0:;{int t1=X[atx(r3)];int t2=lim(a);a=(i64)(t1)<<32;y0=t2;} goto Lab1;
L1000ab1:; goto Lab2;
L2000aaa:;{u32 t1=r0;int t2=X[aty(t1)];r0=(r0-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;x1=t2;} goto Laab;
L2000ab0:;{int t1=X[atx(r3)];int t2=lim(a);u32 t3=r6;r6=agu(r6,sx(1),m6);a=(i64)(t1)<<32;X[toy(t3)]=t2;} goto Lab1;
L2000ab1:;{int t1=y0;u32 t2=r6;r6=agu(r6,sx(1),m6);X[toy(t2)]=t1;} goto Lab2;
}
#undef SPILL
#undef FILL
#define SPILL S.x0=x0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL x0=S.x0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_b50_2(State& S){
int x0=S.x0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{int t1=Y[0x904];x0=t1;}
{int t1=x0;X[0x904]=t1;}
{x0=-216720;}
{int t1=x0;S.over[1]=t1&0xffffff;}
{x0=854969;}
{int t1=x0;S.over[2]=t1&0xffffff;}
{int t1=x0;S.over[24]=t1&0xffffff;X[0x29e10]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.x0=x0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL x0=S.x0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_b5f_2(State& S){
int x0=S.x0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{x0=789187;}
{int t1=x0;S.over[1]=t1&0xffffff;}
{x0=854984;}
{int t1=x0;S.over[13]=t1&0xffffff;}
{int t1=x0;S.over[26]=t1&0xffffff;X[0x29e48]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_b6a_2(State& S){
i64 a=S.a;int x0=S.x0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{x0=973465;}
{int t1=x0;S.over[5]=t1&0xffffff;}
{x0=789136;}
{int t1=x0;S.over[18]=t1&0xffffff;}
{int t1=X[0x2ce1e];a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;x0=0;}
if(fz==0)goto Lb84;
{int t1=x0;S.over[7]=t1&0xffffff;}
{x0=789259;}
{SPILL;f_ba7_2(S);FILL;}
{x0=789246;}
{int t1=x0;S.over[22]=t1&0xffffff;}
{x0=855014;}
{int t1=x0;S.over[21]=t1&0xffffff;}
SPILL;return;
Lb84:;{SPILL;f_ba7_2(S);FILL;}
{x0=1039319;}
{int t1=x0;S.over[7]=t1&0xffffff;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.x0=x0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL x0=S.x0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_b84_2(State& S){
int x0=S.x0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{SPILL;f_ba7_2(S);FILL;}
{x0=1039319;}
{int t1=x0;S.over[7]=t1&0xffffff;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_b8a_2(State& S){
i64 a=S.a;int x0=S.x0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{x0=973547;}
{int t1=x0;S.over[5]=t1&0xffffff;}
{x0=0;}
{int t1=x0;S.over[18]=t1&0xffffff;}
{int t1=X[0x2ce1e];a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;x0=0;}
if(fz==0)goto Lba1;
{int t1=x0;S.over[20]=t1&0xffffff;}
{int t1=x0;S.over[22]=t1&0xffffff;}
{x0=789259;}
{SPILL;f_ba7_2(S);FILL;}
{x0=855031;}
{int t1=x0;S.over[23]=t1&0xffffff;}
SPILL;return;
Lba1:;{SPILL;f_ba7_2(S);FILL;}
{x0=1039339;}
{int t1=x0;S.over[20]=t1&0xffffff;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.x0=x0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL x0=S.x0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_ba1_2(State& S){
int x0=S.x0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{SPILL;f_ba7_2(S);FILL;}
{x0=1039339;}
{int t1=x0;S.over[20]=t1&0xffffff;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.x0=x0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL x0=S.x0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_ba7_2(State& S){
int x0=S.x0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{int t1=x0;S.over[3]=t1&0xffffff;}
{int t1=x0;S.over[15]=t1&0xffffff;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r6=r6;S.n0=n0;S.n1=n1;S.n2=n2;S.n4=n4;S.n5=n5;S.n6=n6;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r6=S.r6;n0=S.n0;n1=S.n1;n2=S.n2;n4=S.n4;n5=S.n5;n6=S.n6;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_bac_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r6=S.r6;u32 n0=S.n0;u32 n1=S.n1;u32 n2=S.n2;u32 n4=S.n4;u32 n5=S.n5;u32 n6=S.n6;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc29de3=0;
goto Lbac;
La90:;{u32 t1=r4;int t2=X[atx(t1)];r4=(r4-1)&0xffffff;a=((i64)x1<<32);x1=t2;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);r4=(r4+1)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t2)<<32;y1=t3;}
if((fe>>55)!=(fe>>63)){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
switch(S.over[5]){case 0xeda99:goto L1000a93;case 0xedaeb:goto L2000a93;default:SPILL;S.trap(0xa93,S.over[5]);return;}
La94:;{int t1=lim(a);u32 t2=r0;int t3=y1;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;X[toy(r4)]=t3;}
{int t1=X[atx(r0)],t2=X[aty(r0)];b=(i64)(t1)<<32;a=(i64)(t2)<<32;}
{r1=(r1-1)&0xffffff;}
{r5=(r5-n5)&0xffffff;}
goto Laa7;
La99:;switch(S.over[6]){case 0xd0ced:goto L1000a99;case 0xd0cf0:goto L2000a99;case 0xd0cf4:goto L3000a99;case 0x891800:goto L4000a99;case 0x89182e:goto L5000a99;default:SPILL;S.trap(0xa99,S.over[6]);return;}
La9a:;{u32 t1=r1;int t2=X[atx(t1)];int t3=X[aty(r5)];r1=(r1+n1)&0xffffff;x0=t2;y0=t3;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(b);r5=(r5+1)&0xffffff;b=((i64)y0<<32);x1=t2;y0=t3;}
{u32 t1=r5;int t2=X[aty(t1)];r5=(r5+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;y0=t2;}
{u32 t1=r1;int t2=X[aty(t1)];r1=(r1-1)&0xffffff;{u64 q=((i64)x1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;a=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)],t3=X[aty(t1)];r5=(r5-1)&0xffffff;{u64 q=((i64)x1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x1=t2;x0=t3;}
switch(S.over[7]){case 0x0:goto L1000a9f;case 0xfdbd7:goto L2000a9f;default:SPILL;S.trap(0xa9f,S.over[7]);return;}
Laa0:;{int t1=sx(b>>32);b=((i64)x0<<32);y1=t1;}
{u32 t1=r5;int t2=X[atx(t1)];r5=(r5-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;b=rnd(b,0);fz=fe=b;y0=t2;}
if(fz==0){a=((i64)y0<<32);}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1-n1)&0xffffff;{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t2;}
{int t1=X[aty(r0)];fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;b=(i64)(t1)<<32;}
{int t1=y1;u32 t2=r5;r5=(r5-n5)&0xffffff;X[toy(t2)]=t1;}
Laa7:;switch(S.over[8]){case 0xc0b32:goto L1000aa7;case 0x4b5014:goto L2000aa7;default:SPILL;S.trap(0xaa7,S.over[8]);return;}
Laa8:;switch(S.over[9]){case 0xc0b46:goto L1000aa8;case 0xe09800:goto L2000aa8;default:SPILL;S.trap(0xaa8,S.over[9]);return;}
Laa9:;{int t1=lim(a);u32 t2=r0;int t3=X[aty(t2)];r0=(r0-n0)&0xffffff;{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x1=t1;y0=t3;}
Laaa:;switch(S.over[10]){case 0xc0b21:goto L1000aaa;case 0x4dd0aa:goto L2000aaa;default:SPILL;S.trap(0xaaa,S.over[10]);return;}
Laab:;{u32 t1=r0;int t2=X[atx(t1)],t3=X[aty(t1)];r0=(r0+1)&0xffffff;a=((i64)x1<<32);y1=t2;y0=t3;}
{int t1=lim(b);int t2=lim(b);u32 t3=r0;r0=(r0-1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)y1*x1<<9),&a);fz=fe=a;x0=t1;X[toy(t3)]=t2;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r4=(r4-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;b=(i64)(t2)<<32;y1=t4;}
{int t1=x1;u32 t2=r0;u32 t3=r4;int t4=X[aty(t3)];r0=(r0-1)&0xffffff;r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;X[tox(t2)]=t1;y0=t4;}
if((fe>>55)!=(fe>>63)){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
Lab0:;switch(S.over[11]){case 0x18a300:goto L1000ab0;case 0xbac300:goto L2000ab0;default:SPILL;S.trap(0xab0,S.over[11]);return;}
Lab1:;switch(S.over[12]){case 0x0:goto L1000ab1;case 0x4e5e00:goto L2000ab1;default:SPILL;S.trap(0xab1,S.over[12]);return;}
Lab2:;{r4=(r4+n4)&0xffffff;}
{int t1=X[aty(r4)];y0=t1;}
{int t1=y0;u32 t2=r0;{u32&r=t2;r=(r+0xc)&0xffffff;}X[toy(t2)]=t1;}
{int t1=Y[0x904];x0=t1;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0xe)&0xffffff;}X[tox(t2)]=t1;}
{int t1=Y[0x907];x0=t1;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0xe)&0xffffff;}X[toy(t2)]=t1;}
{int t1=X[0x2ce2d];a=(i64)(t1)<<32;}
{x0=2;}
{int t1=X[0x3];{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;r0=(t1)&0xffffff;}
if(fz==0)goto L29dc7;
SPILL;return;
Lac3:;{u32 t1=r1;int t2=X[atx(t1)];int t3=lim(a);r1=(r1-1)&0xffffff;b=(i64)(t2)<<32;y0=t3;}
{u32 t1=r1;int t2=X[atx(t1)],t3=X[aty(t1)];r1=(r1+1)&0xffffff;{u64 q=((i64)y1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x1=t2;x0=t3;}
{int t1=X[aty(r1)];fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x0=t1;}
{{i64 s=b;int n=5;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{int t1=lim(a);u32 t2=r4;r4=(r4+n4)&0xffffff;{u64 q=((i64)y1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;X[tox(t2)]=t1;}
{int t1=lim(b);r2=(t1)&0xffffff;}
if(!((fe>>55)!=(fe>>63)))goto Lad8;
switch(S.over[13]){case 0x0:goto L1000aca;case 0xd0bc8:goto L2000aca;default:SPILL;S.trap(0xaca,S.over[13]);return;}
Lacb:;{{u32 s=(b>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2+1)&0xffffff;{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;x0=t2;}
{int t1=X[atx(r2)];a=((i64)x0<<32);y1=t1;}
{int t1=sx(b>>8);x1=t1;}
{int t1=X[atx(r4)];fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;y0=t1;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r4)];r0=(r0+n0)&0xffffff;fv=__builtin_add_overflow(a,((i64)y1*x1<<9),&a);fz=fe=a;x1=t2;b=(i64)(t3)<<32;}
{u32 t1=r1;int t2=X[aty(t1)];r1=(r1-1)&0xffffff;fv=b==INT64_MIN;b=(i64)(0-(u64)b);fz=fe=b;y1=t2;}
{int t1=y0;u32 t2=r5;r5=(r5+n5)&0xffffff;X[tox(t2)]=t1;}
switch(S.over[14]){case 0xd0cfb:goto L1000ad3;case 0xa38900:goto L2000ad3;default:SPILL;S.trap(0xad3,S.over[14]);return;}
Lad4:;{int t1=lim(a);fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;y0=t1;}
{int t1=X[atx(r0)],t2=X[aty(r0)];fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;x1=t1;x0=t2;}
switch(S.over[15]){case 0x0:goto L1000ad6;case 0xc0b0b:goto L2000ad6;default:SPILL;S.trap(0xad6,S.over[15]);return;}
Lad7:;goto La90;
Lad8:;{{u32 s=(b>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{u32 t1=r2;int t2=X[atx(t1)];int t3=lim(a);r2=(r2+1)&0xffffff;{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;x0=t2;y0=t3;}
{int t1=X[atx(r2)];a=((i64)x0<<32);y1=t1;}
{int t1=sx(b>>8);b=((i64)x1*y0<<9);fv=0;fz=fe=b;x1=t1;}
{fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;}
{int t1=y0;u32 t2=r5;r5=(r5+n5)&0xffffff;fv=__builtin_add_overflow(a,((i64)y1*x1<<9),&a);fz=fe=a;X[tox(t2)]=t1;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r0=(r0+n0)&0xffffff;r4=(r4-1)&0xffffff;x1=t2;y1=t4;}
switch(S.over[16]){case 0xd0c79:goto L1000adf;case 0x14d978:goto L2000adf;case 0x14d9be:goto L3000adf;default:SPILL;S.trap(0xadf,S.over[16]);return;}
Lae0:;switch(S.over[17]){case 0xc0cff:goto L1000ae0;case 0x42e0ea:goto L2000ae0;default:SPILL;S.trap(0xae0,S.over[17]);return;}
Lae1:;switch(S.over[18]){case 0x0:goto L1000ae1;case 0xc0a90:goto L2000ae1;default:SPILL;S.trap(0xae1,S.over[18]);return;}
Lae2:;{u32 t1=r4;int t2=X[atx(t1)];r4=(r4-1)&0xffffff;a=((i64)x1<<32);x1=t2;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);r4=(r4+1)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t2)<<32;y1=t3;}
if((fe>>55)!=(fe>>63)){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
if((fe>>55)!=(fe>>63))goto Laeb;
{int t1=lim(a);u32 t2=r0;int t3=y1;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;X[toy(r4)]=t3;}
{int t1=X[atx(r0)],t2=X[aty(r0)];b=(i64)(t1)<<32;a=(i64)(t2)<<32;}
{r1=(r1-1)&0xffffff;}
{r5=(r5-n5)&0xffffff;}
goto Laa7;
Laeb:;switch(S.over[19]){case 0xd0ced:goto L1000aeb;case 0xd0cf0:goto L2000aeb;case 0xd0cf4:goto L3000aeb;case 0x891800:goto L4000aeb;case 0x89182e:goto L5000aeb;default:SPILL;S.trap(0xaeb,S.over[19]);return;}
Laec:;{u32 t1=r1;int t2=X[atx(t1)];int t3=X[aty(r5)];r1=(r1+n1)&0xffffff;x0=t2;y1=t3;}
{u32 t1=r1;int t2=X[atx(t1)];int t3=lim(b);r1=(r1-1)&0xffffff;b=((i64)y1<<32);a=(i64)(t2)<<32;y0=t3;}
{u32 t1=r1;int t2=X[atx(t1)],t3=X[aty(t1)];r1=(r1+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x1=t2;x0=t3;}
{int t1=X[atx(r5)];fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;y1=t1;}
{{i64 s=a;int n=5;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{u32 t1=r1;int t2=X[aty(t1)];r1=(r1-n1)&0xffffff;{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;y0=t2;}
{int t1=lim(a);{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r2=(t1)&0xffffff;}
switch(S.over[20]){case 0x0:goto L1000af3;case 0xfdbeb:goto L2000af3;default:SPILL;S.trap(0xaf3,S.over[20]);return;}
Laf4:;{int t1=sx(b>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;X[toy(r5)]=t1;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2+1)&0xffffff;{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;x0=t2;}

{int t1=sx(a>>8);a=((i64)x0<<32);y1=t1;}
{int t1=X[atx(r2)];fv=__builtin_sub_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;x0=t1;}
{r1=(r1-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;}
{u32 t1=r5;int t2=X[aty(t1)];r5=(r5-n5)&0xffffff;x0=t2;}
{int t1=lim(a);a=((i64)x1*x0<<9);fv=0;fz=fe=a;x0=t1;}
{int t1=X[aty(r0)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;b=(i64)(t1)<<32;}
goto Laa7;
Lafe:;switch(S.over[21]){case 0x0:goto L1000afe;case 0xd0be6:goto L2000afe;default:SPILL;S.trap(0xafe,S.over[21]);return;}
Laff:;{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r5;int t4=X[aty(t3)];r0=(r0-1)&0xffffff;r5=(r5+1)&0xffffff;x0=t2;y0=t4;}
{x0=8323072;}
{int t1=x0;u32 t2=r0;u32 t3=r5;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r5=(r5+1)&0xffffff;X[tox(t2)]=t1;y0=t4;}
{int t1=X[0x2ce28];y0=t1;}
{u32 t1=r1;int t2=X[aty(t1)];r1=(r1-1)&0xffffff;x0=t2;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1-n1)&0xffffff;x1=t2;}
{u32 t1=r5;int t2=X[atx(t1)];r5=(r5-1)&0xffffff;a=(i64)(t2)<<32;}
{r5=(r5-1)&0xffffff;}
{int t1=y0;u32 t2=r5;r5=(r5-n5)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;X[toy(t2)]=t1;}
{int t1=X[aty(r0)];fv=__builtin_sub_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;b=(i64)(t1)<<32;}
goto Laa7;
Lb0b:;{r0=(r0+1)&0xffffff;}
{r1=(r1+n1)&0xffffff;}
{int t1=lim(b);X[toy(r4)]=t1;}
switch(S.over[22]){case 0x0:goto L1000b0e;case 0xc0afe:goto L2000b0e;default:SPILL;S.trap(0xb0e,S.over[22]);return;}
Lb0f:;switch(S.over[23]){case 0x0:goto L1000b0f;case 0xd0bf7:goto L2000b0f;default:SPILL;S.trap(0xb0f,S.over[23]);return;}
Lb10:;{r0=(r0-1)&0xffffff;}
{x0=8323072;}
{int t1=x0;u32 t2=r0;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=X[0x2ce28];x0=t1;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1-1)&0xffffff;a=(i64)(t2)<<32;}
{u32 t1=r1;int t2=X[atx(t1)],t3=X[aty(t1)];r1=(r1+1)&0xffffff;y1=t2;y0=t3;}
{u32 t1=r1;int t2=X[aty(t1)];r1=(r1-n1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;y0=t2;}
{{i64 s=a;int n=5;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{int t1=x0;u32 t2=r5;r5=(r5-n5)&0xffffff;X[toy(t2)]=t1;}
{int t1=lim(a);r2=(t1)&0xffffff;}
{r1=(r1-1)&0xffffff;}


{int t1=X[atx(r2)];a=((i64)x0*y1<<9);fv=0;fz=fe=a;x0=t1;}
{int t1=X[aty(r0)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;b=(i64)(t1)<<32;}
goto Laa7;
Lb21:;{r0=(r0-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;}
{r0=(r0-1)&0xffffff;}
{int t1=lim(b);{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;y0=t1;}
{int t1=X[atx(r0)],t2=X[aty(r0)];{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;x1=t1;x0=t2;}
{int t1=y0;u32 t2=r0;r0=(r0-1)&0xffffff;{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;X[toy(t2)]=t1;}
{int t1=X[atx(r0)],t2=X[aty(r0)];{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;y1=t1;y0=t2;}
{int t1=x1;X[toy(r0)]=t1;}
{int t1=y0;u32 t2=r0;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r0;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;}
{fv=__builtin_add_overflow(b,((i64)y1*524288<<9),&b);fz=fe=b;}
{fv=__builtin_add_overflow(b,((i64)y0*2097152<<9),&b);fz=fe=b;}
{fv=__builtin_add_overflow(b,((i64)x1*524288<<9),&b);fz=fe=b;}
{fv=__builtin_add_overflow(b,((i64)x1*2097152<<9),&b);fz=fe=b;}
{fv=__builtin_add_overflow(b,((i64)x0*2097152<<9),&b);fz=fe=b;}
{r0=(r0+1)&0xffffff;}
{u32 t1=r0;int t2=X[aty(t1)];r0=(r0-1)&0xffffff;x1=t2;}
goto Laab;
Lb32:;{u32 t1=r0;int t2=lim(b),t3=lim(a);r0=(r0-1)&0xffffff;{u64 q=b;fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;X[tox(t1)]=t2;X[toy(t1)]=t3;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0-n0)&0xffffff;x0=t2;}
{r0=(r0+1)&0xffffff;}
{int t1=lim(a);u32 t2=r0;int t3=X[aty(t2)];r0=(r0+1)&0xffffff;a=b;x1=t1;y0=t3;}
{int t1=X[atx(r0)],t2=X[aty(r0)];fv=__builtin_add_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;y1=t1;y0=t2;}
{u32 t1=r4;int t2=X[aty(t1)];r4=(r4-1)&0xffffff;b=(i64)(t2)<<32;}
goto Lb3c;
Lb3c:;{u32 t1=r0;int t2=lim(b),t3=lim(a);r0=(r0-1)&0xffffff;{u64 q=((i64)y1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;X[tox(t1)]=t2;X[toy(t1)]=t3;}
{u32 t1=r0;int t2=y1,t3=y0;r0=(r0-1)&0xffffff;{u64 q=((i64)y0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;X[tox(t1)]=t2;X[toy(t1)]=t3;}
{int t1=lim(b);b=((i64)y1<<32);x1=t1;}
{int t1=X[atx(r0)];int t2=lim(a);a=((i64)y0<<32);x0=t1;y0=t2;}
{u32 t1=r4;int t2=X[aty(t1)];r4=(r4-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;y1=t2;}
{int t1=X[aty(r0)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;y0=t1;}
{int t1=lim(b);b=((i64)x0<<32);X[tox(r6)]=t1;}
{u32 t1=r4;int t2=X[aty(t1)];r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;y0=t2;}
if((fe>>55)!=(fe>>63)){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
goto Lab0;
Lb46:;{u32 t1=r0;int t2=X[atx(t1)];int t3=lim(a);r0=(r0+1)&0xffffff;x0=t2;y1=t3;}
{u32 t1=r4;int t2=X[aty(t1)];r4=(r4-n4)&0xffffff;fv=__builtin_add_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4-1)&0xffffff;x1=t2;}
{int t1=lim(b);u32 t2=r0;int t3=X[aty(t2)];r0=(r0-n0)&0xffffff;b=((i64)x1*y0<<9);fv=0;fz=fe=b;x0=t1;y1=t3;}
{int t1=X[aty(r4)];a=((i64)y0*x0<<9);fv=0;fz=fe=a;x1=t1;}
{{i64 s=a;int n=2;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+n4)&0xffffff;fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;y0=t2;}
{int t1=lim(a);{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;x0=t1;}
{fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x0=0;}
goto Laaa;
Lbac:;{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r5;int t4=X[aty(t3)];r1=(r1-1)&0xffffff;r5=(r5+1)&0xffffff;{u64 q=((i64)y1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t2)<<32;y0=t4;}
goto Lac3;
Lcff:;{r4=(r4-1)&0xffffff;}
{int t1=lim(a);u32 t2=r4;r4=(r4+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=X[atx(r0)],t2=X[aty(r0)];fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;x1=t1;x0=t2;}
goto La90;
L29dc7:;{int t1=X[0x2ce26];x0=t1;}
{int t1=X[0x2ce27];a=(i64)(t1)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;b=(i64)(8388607)<<32;}
if((fz<0)!=fv){a=((i64)x0<<32);}
{int t1=X[0x2f050];{u64 q=a;fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=t1;}
{a=((i64)x0<<32);}
{{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}

{int t1=lim(a);a=((i64)x0<<32);x1=t1;}
{{u64 q=b;fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=0;}
if((fz<0)!=fv){a=((i64)x0<<32);}

{int t1=lim(a);y1=t1;}
{u32 t1=r6;{u32&r=t1;r=agu(r,sx(0x1),m6);}r2=((int)t1)&0xffffff;}
{int t1=sx(n6);n2=(t1)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x29)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=X[aty(r6)];y0=t1;}
{a=((i64)y0<<32);}
{fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;}
{int t1=X[aty(r2)];fv=__builtin_add_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;x0=t1;}
{int t1=x0;b=(i64)(t1)<<32;}
{int t1=lim(a);u32 t2=r6;r6=agu(r6,sx(n6),m6);fv=__builtin_sub_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;X[toy(t2)]=t1;}
{int t1=X[aty(r6)];fv=__builtin_add_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;y0=t1;}
{a=((i64)y0<<32);}
lc29de3=63;if(!lc29de3)goto L29deb;
L29de5:;{int t1=lim(b);u32 t2=r2;r2=(r2+n2)&0xffffff;fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;X[toy(t2)]=t1;}
{int t1=X[aty(r2)];fv=__builtin_add_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;x0=t1;}
{int t1=x0;b=(i64)(t1)<<32;}
{int t1=lim(a);u32 t2=r6;r6=agu(r6,sx(n6),m6);fv=__builtin_sub_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;X[toy(t2)]=t1;}
{int t1=X[aty(r6)];fv=__builtin_add_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;y0=t1;}
{a=((i64)y0<<32);} E29de3:if(--lc29de3>0)goto L29de5;
L29deb:;{int t1=lim(b);u32 t2=r2;r2=(r2+n2)&0xffffff;X[toy(t2)]=t1;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x29)&0xffffff;}X[tox(t2)]=t1;}
SPILL;return;
L1000a93:;if((fe>>55)!=(fe>>63))goto La99; goto La94;
L1000a99:;{SPILL;f_ced_1(S);FILL;} goto La9a;
L1000a9f:; goto Laa0;
L1000aa7:;goto Lb32;
L1000aa8:;goto Lb46;
L1000aaa:;goto Lb21;
L1000ab0:;{int t1=X[atx(r3)];int t2=lim(a);a=(i64)(t1)<<32;y0=t2;} goto Lab1;
L1000ab1:; goto Lab2;
L1000aca:; goto Lacb;
L1000ad3:;{SPILL;f_cfb_1(S);FILL;} goto Lad4;
L1000ad6:; goto Lad7;
L1000adf:;{SPILL;f_c79_1(S);FILL;} goto Lae0;
L1000ae0:;goto Lcff;
L1000ae1:; goto Lae2;
L1000aeb:;{SPILL;f_ced_1(S);FILL;} goto Laec;
L1000af3:; goto Laf4;
L1000afe:; goto Laff;
L1000b0e:; goto Lb0f;
L1000b0f:; goto Lb10;
L2000a93:;if((fe>>55)!=(fe>>63))goto Laeb; goto La94;
L2000a99:;{SPILL;f_cf0_1(S);FILL;} goto La9a;
L2000a9f:;if((fe>>55)!=(fe>>63)){SPILL;f_bd7_1(S);FILL;} goto Laa0;
L2000aa7:;{u32 t1=r0;int t2=lim(b),t3=lim(a);r0=(r0-1)&0xffffff;{u64 q=b;fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;X[tox(t1)]=t2;X[toy(t1)]=t3;} goto Laa8;
L2000aa8:;{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r4=(r4-1)&0xffffff;x0=t2;y0=t4;} goto Laa9;
L2000aaa:;{u32 t1=r0;int t2=X[aty(t1)];r0=(r0-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;x1=t2;} goto Laab;
L2000ab0:;{int t1=X[atx(r3)];int t2=lim(a);u32 t3=r6;r6=agu(r6,sx(1),m6);a=(i64)(t1)<<32;X[toy(t3)]=t2;} goto Lab1;
L2000ab1:;{int t1=y0;u32 t2=r6;r6=agu(r6,sx(1),m6);X[toy(t2)]=t1;} goto Lab2;
L2000aca:;{SPILL;f_bc8_1(S);FILL;} goto Lacb;
L2000ad3:;{u32 t1=r1;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r4;r1=(r1+n1)&0xffffff;r4=(r4-1)&0xffffff;x0=t2;X[toy(t4)]=t3;} goto Lad4;
L2000ad6:;goto Lb0b;
L2000adf:;{int t1=lim(a);u32 t2=r1;int t3=X[aty(t2)];r1=(r1+1)&0xffffff;{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x1=t1;y0=t3;} goto Lae0;
L2000ae0:;{int t1=X[atx(r0)],t2=X[aty(r0)];fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;x1=t1;x0=t2;} goto Lae1;
L2000ae1:;goto La90;
L2000aeb:;{SPILL;f_cf0_1(S);FILL;} goto Laec;
L2000af3:;if((fe>>55)!=(fe>>63)){SPILL;f_beb_1(S);FILL;} goto Laf4;
L2000afe:;{SPILL;f_be6_1(S);FILL;} goto Laff;
L2000b0e:;goto Lafe;
L2000b0f:;{SPILL;f_bf7_1(S);FILL;} goto Lb10;
L3000a99:;{SPILL;f_cf4_2(S);FILL;} goto La9a;
L3000adf:;{int t1=lim(a);u32 t2=r1;int t3=X[aty(t2)];r1=(r1+1)&0xffffff;fv=__builtin_sub_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;x1=t1;y0=t3;} goto Lae0;
L3000aeb:;{SPILL;f_cf4_2(S);FILL;} goto Laec;
L4000a99:;{int t1=lim(a);u32 t2=r0;int t3=y1;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;X[toy(r4)]=t3;} goto La9a;
L4000aeb:;{int t1=lim(a);u32 t2=r0;int t3=y1;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;X[toy(r4)]=t3;} goto Laec;
L5000a99:;{int t1=lim(a);u32 t2=r0;int t3=y1;r0=(r0+1)&0xffffff;fv=b==INT64_MIN;b=mag(b);fz=fe=b;X[tox(t2)]=t1;X[toy(r4)]=t3;} goto La9a;
L5000aeb:;{int t1=lim(a);u32 t2=r0;int t3=y1;r0=(r0+1)&0xffffff;fv=b==INT64_MIN;b=mag(b);fz=fe=b;X[tox(t2)]=t1;X[toy(r4)]=t3;} goto Laec;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r6=r6;S.n0=n0;S.n1=n1;S.n2=n2;S.n4=n4;S.n5=n5;S.n6=n6;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r6=S.r6;n0=S.n0;n1=S.n1;n2=S.n2;n4=S.n4;n5=S.n5;n6=S.n6;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_bae_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r6=S.r6;u32 n0=S.n0;u32 n1=S.n1;u32 n2=S.n2;u32 n4=S.n4;u32 n5=S.n5;u32 n6=S.n6;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc29de3=0;
goto Lbae;
La99:;switch(S.over[6]){case 0xd0ced:goto L1000a99;case 0xd0cf0:goto L2000a99;case 0xd0cf4:goto L3000a99;case 0x891800:goto L4000a99;case 0x89182e:goto L5000a99;default:SPILL;S.trap(0xa99,S.over[6]);return;}
La9a:;{u32 t1=r1;int t2=X[atx(t1)];int t3=X[aty(r5)];r1=(r1+n1)&0xffffff;x0=t2;y0=t3;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(b);r5=(r5+1)&0xffffff;b=((i64)y0<<32);x1=t2;y0=t3;}
{u32 t1=r5;int t2=X[aty(t1)];r5=(r5+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;y0=t2;}
{u32 t1=r1;int t2=X[aty(t1)];r1=(r1-1)&0xffffff;{u64 q=((i64)x1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;a=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)],t3=X[aty(t1)];r5=(r5-1)&0xffffff;{u64 q=((i64)x1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x1=t2;x0=t3;}
switch(S.over[7]){case 0x0:goto L1000a9f;case 0xfdbd7:goto L2000a9f;default:SPILL;S.trap(0xa9f,S.over[7]);return;}
Laa0:;{int t1=sx(b>>32);b=((i64)x0<<32);y1=t1;}
{u32 t1=r5;int t2=X[atx(t1)];r5=(r5-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;b=rnd(b,0);fz=fe=b;y0=t2;}
if(fz==0){a=((i64)y0<<32);}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1-n1)&0xffffff;{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t2;}
{int t1=X[aty(r0)];fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;b=(i64)(t1)<<32;}
{int t1=y1;u32 t2=r5;r5=(r5-n5)&0xffffff;X[toy(t2)]=t1;}
Laa7:;switch(S.over[8]){case 0xc0b32:goto L1000aa7;case 0x4b5014:goto L2000aa7;default:SPILL;S.trap(0xaa7,S.over[8]);return;}
Laa8:;switch(S.over[9]){case 0xc0b46:goto L1000aa8;case 0xe09800:goto L2000aa8;default:SPILL;S.trap(0xaa8,S.over[9]);return;}
Laa9:;{int t1=lim(a);u32 t2=r0;int t3=X[aty(t2)];r0=(r0-n0)&0xffffff;{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x1=t1;y0=t3;}
Laaa:;switch(S.over[10]){case 0xc0b21:goto L1000aaa;case 0x4dd0aa:goto L2000aaa;default:SPILL;S.trap(0xaaa,S.over[10]);return;}
Laab:;{u32 t1=r0;int t2=X[atx(t1)],t3=X[aty(t1)];r0=(r0+1)&0xffffff;a=((i64)x1<<32);y1=t2;y0=t3;}
{int t1=lim(b);int t2=lim(b);u32 t3=r0;r0=(r0-1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)y1*x1<<9),&a);fz=fe=a;x0=t1;X[toy(t3)]=t2;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r4=(r4-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;b=(i64)(t2)<<32;y1=t4;}
{int t1=x1;u32 t2=r0;u32 t3=r4;int t4=X[aty(t3)];r0=(r0-1)&0xffffff;r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;X[tox(t2)]=t1;y0=t4;}
if((fe>>55)!=(fe>>63)){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
Lab0:;switch(S.over[11]){case 0x18a300:goto L1000ab0;case 0xbac300:goto L2000ab0;default:SPILL;S.trap(0xab0,S.over[11]);return;}
Lab1:;switch(S.over[12]){case 0x0:goto L1000ab1;case 0x4e5e00:goto L2000ab1;default:SPILL;S.trap(0xab1,S.over[12]);return;}
Lab2:;{r4=(r4+n4)&0xffffff;}
{int t1=X[aty(r4)];y0=t1;}
{int t1=y0;u32 t2=r0;{u32&r=t2;r=(r+0xc)&0xffffff;}X[toy(t2)]=t1;}
{int t1=Y[0x904];x0=t1;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0xe)&0xffffff;}X[tox(t2)]=t1;}
{int t1=Y[0x907];x0=t1;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0xe)&0xffffff;}X[toy(t2)]=t1;}
{int t1=X[0x2ce2d];a=(i64)(t1)<<32;}
{x0=2;}
{int t1=X[0x3];{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;r0=(t1)&0xffffff;}
if(fz==0)goto L29dc7;
SPILL;return;
Laeb:;switch(S.over[19]){case 0xd0ced:goto L1000aeb;case 0xd0cf0:goto L2000aeb;case 0xd0cf4:goto L3000aeb;case 0x891800:goto L4000aeb;case 0x89182e:goto L5000aeb;default:SPILL;S.trap(0xaeb,S.over[19]);return;}
Laec:;{u32 t1=r1;int t2=X[atx(t1)];int t3=X[aty(r5)];r1=(r1+n1)&0xffffff;x0=t2;y1=t3;}
{u32 t1=r1;int t2=X[atx(t1)];int t3=lim(b);r1=(r1-1)&0xffffff;b=((i64)y1<<32);a=(i64)(t2)<<32;y0=t3;}
{u32 t1=r1;int t2=X[atx(t1)],t3=X[aty(t1)];r1=(r1+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x1=t2;x0=t3;}
{int t1=X[atx(r5)];fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;y1=t1;}
{{i64 s=a;int n=5;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{u32 t1=r1;int t2=X[aty(t1)];r1=(r1-n1)&0xffffff;{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;y0=t2;}
{int t1=lim(a);{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r2=(t1)&0xffffff;}
switch(S.over[20]){case 0x0:goto L1000af3;case 0xfdbeb:goto L2000af3;default:SPILL;S.trap(0xaf3,S.over[20]);return;}
Laf4:;{int t1=sx(b>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;X[toy(r5)]=t1;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2+1)&0xffffff;{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;x0=t2;}

{int t1=sx(a>>8);a=((i64)x0<<32);y1=t1;}
{int t1=X[atx(r2)];fv=__builtin_sub_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;x0=t1;}
{r1=(r1-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;}
{u32 t1=r5;int t2=X[aty(t1)];r5=(r5-n5)&0xffffff;x0=t2;}
{int t1=lim(a);a=((i64)x1*x0<<9);fv=0;fz=fe=a;x0=t1;}
{int t1=X[aty(r0)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;b=(i64)(t1)<<32;}
goto Laa7;
Lafe:;switch(S.over[21]){case 0x0:goto L1000afe;case 0xd0be6:goto L2000afe;default:SPILL;S.trap(0xafe,S.over[21]);return;}
Laff:;{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r5;int t4=X[aty(t3)];r0=(r0-1)&0xffffff;r5=(r5+1)&0xffffff;x0=t2;y0=t4;}
{x0=8323072;}
{int t1=x0;u32 t2=r0;u32 t3=r5;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r5=(r5+1)&0xffffff;X[tox(t2)]=t1;y0=t4;}
{int t1=X[0x2ce28];y0=t1;}
{u32 t1=r1;int t2=X[aty(t1)];r1=(r1-1)&0xffffff;x0=t2;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1-n1)&0xffffff;x1=t2;}
{u32 t1=r5;int t2=X[atx(t1)];r5=(r5-1)&0xffffff;a=(i64)(t2)<<32;}
{r5=(r5-1)&0xffffff;}
{int t1=y0;u32 t2=r5;r5=(r5-n5)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;X[toy(t2)]=t1;}
{int t1=X[aty(r0)];fv=__builtin_sub_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;b=(i64)(t1)<<32;}
goto Laa7;
Lb0b:;{r0=(r0+1)&0xffffff;}
{r1=(r1+n1)&0xffffff;}
{int t1=lim(b);X[toy(r4)]=t1;}
switch(S.over[22]){case 0x0:goto L1000b0e;case 0xc0afe:goto L2000b0e;default:SPILL;S.trap(0xb0e,S.over[22]);return;}
Lb0f:;switch(S.over[23]){case 0x0:goto L1000b0f;case 0xd0bf7:goto L2000b0f;default:SPILL;S.trap(0xb0f,S.over[23]);return;}
Lb10:;{r0=(r0-1)&0xffffff;}
{x0=8323072;}
{int t1=x0;u32 t2=r0;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=X[0x2ce28];x0=t1;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1-1)&0xffffff;a=(i64)(t2)<<32;}
{u32 t1=r1;int t2=X[atx(t1)],t3=X[aty(t1)];r1=(r1+1)&0xffffff;y1=t2;y0=t3;}
{u32 t1=r1;int t2=X[aty(t1)];r1=(r1-n1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;y0=t2;}
{{i64 s=a;int n=5;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{int t1=x0;u32 t2=r5;r5=(r5-n5)&0xffffff;X[toy(t2)]=t1;}
{int t1=lim(a);r2=(t1)&0xffffff;}
{r1=(r1-1)&0xffffff;}


{int t1=X[atx(r2)];a=((i64)x0*y1<<9);fv=0;fz=fe=a;x0=t1;}
{int t1=X[aty(r0)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;b=(i64)(t1)<<32;}
goto Laa7;
Lb21:;{r0=(r0-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;}
{r0=(r0-1)&0xffffff;}
{int t1=lim(b);{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;y0=t1;}
{int t1=X[atx(r0)],t2=X[aty(r0)];{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;x1=t1;x0=t2;}
{int t1=y0;u32 t2=r0;r0=(r0-1)&0xffffff;{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;X[toy(t2)]=t1;}
{int t1=X[atx(r0)],t2=X[aty(r0)];{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;y1=t1;y0=t2;}
{int t1=x1;X[toy(r0)]=t1;}
{int t1=y0;u32 t2=r0;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r0;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;}
{fv=__builtin_add_overflow(b,((i64)y1*524288<<9),&b);fz=fe=b;}
{fv=__builtin_add_overflow(b,((i64)y0*2097152<<9),&b);fz=fe=b;}
{fv=__builtin_add_overflow(b,((i64)x1*524288<<9),&b);fz=fe=b;}
{fv=__builtin_add_overflow(b,((i64)x1*2097152<<9),&b);fz=fe=b;}
{fv=__builtin_add_overflow(b,((i64)x0*2097152<<9),&b);fz=fe=b;}
{r0=(r0+1)&0xffffff;}
{u32 t1=r0;int t2=X[aty(t1)];r0=(r0-1)&0xffffff;x1=t2;}
goto Laab;
Lb32:;{u32 t1=r0;int t2=lim(b),t3=lim(a);r0=(r0-1)&0xffffff;{u64 q=b;fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;X[tox(t1)]=t2;X[toy(t1)]=t3;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0-n0)&0xffffff;x0=t2;}
{r0=(r0+1)&0xffffff;}
{int t1=lim(a);u32 t2=r0;int t3=X[aty(t2)];r0=(r0+1)&0xffffff;a=b;x1=t1;y0=t3;}
{int t1=X[atx(r0)],t2=X[aty(r0)];fv=__builtin_add_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;y1=t1;y0=t2;}
{u32 t1=r4;int t2=X[aty(t1)];r4=(r4-1)&0xffffff;b=(i64)(t2)<<32;}
goto Lb3c;
Lb3c:;{u32 t1=r0;int t2=lim(b),t3=lim(a);r0=(r0-1)&0xffffff;{u64 q=((i64)y1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;X[tox(t1)]=t2;X[toy(t1)]=t3;}
{u32 t1=r0;int t2=y1,t3=y0;r0=(r0-1)&0xffffff;{u64 q=((i64)y0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;X[tox(t1)]=t2;X[toy(t1)]=t3;}
{int t1=lim(b);b=((i64)y1<<32);x1=t1;}
{int t1=X[atx(r0)];int t2=lim(a);a=((i64)y0<<32);x0=t1;y0=t2;}
{u32 t1=r4;int t2=X[aty(t1)];r4=(r4-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;y1=t2;}
{int t1=X[aty(r0)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;y0=t1;}
{int t1=lim(b);b=((i64)x0<<32);X[tox(r6)]=t1;}
{u32 t1=r4;int t2=X[aty(t1)];r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;y0=t2;}
if((fe>>55)!=(fe>>63)){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
goto Lab0;
Lb46:;{u32 t1=r0;int t2=X[atx(t1)];int t3=lim(a);r0=(r0+1)&0xffffff;x0=t2;y1=t3;}
{u32 t1=r4;int t2=X[aty(t1)];r4=(r4-n4)&0xffffff;fv=__builtin_add_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4-1)&0xffffff;x1=t2;}
{int t1=lim(b);u32 t2=r0;int t3=X[aty(t2)];r0=(r0-n0)&0xffffff;b=((i64)x1*y0<<9);fv=0;fz=fe=b;x0=t1;y1=t3;}
{int t1=X[aty(r4)];a=((i64)y0*x0<<9);fv=0;fz=fe=a;x1=t1;}
{{i64 s=a;int n=2;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+n4)&0xffffff;fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;y0=t2;}
{int t1=lim(a);{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;x0=t1;}
{fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x0=0;}
goto Laaa;
Lbae:;{SPILL;f_bb9_1(S);FILL;}
{SPILL;f_bc8_1(S);FILL;}
if((fe>>55)!=(fe>>63))goto La99;
if((fe>>55)!=(fe>>63))goto Laeb;
if((fe>>55)!=(fe>>63)){SPILL;f_bd7_1(S);FILL;}
if((fe>>55)!=(fe>>63)){SPILL;f_beb_1(S);FILL;}
{SPILL;f_be6_1(S);FILL;}
{SPILL;f_bf7_1(S);FILL;}
goto Lb0b;
L29dc7:;{int t1=X[0x2ce26];x0=t1;}
{int t1=X[0x2ce27];a=(i64)(t1)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;b=(i64)(8388607)<<32;}
if((fz<0)!=fv){a=((i64)x0<<32);}
{int t1=X[0x2f050];{u64 q=a;fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=t1;}
{a=((i64)x0<<32);}
{{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}

{int t1=lim(a);a=((i64)x0<<32);x1=t1;}
{{u64 q=b;fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=0;}
if((fz<0)!=fv){a=((i64)x0<<32);}

{int t1=lim(a);y1=t1;}
{u32 t1=r6;{u32&r=t1;r=agu(r,sx(0x1),m6);}r2=((int)t1)&0xffffff;}
{int t1=sx(n6);n2=(t1)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x29)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=X[aty(r6)];y0=t1;}
{a=((i64)y0<<32);}
{fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;}
{int t1=X[aty(r2)];fv=__builtin_add_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;x0=t1;}
{int t1=x0;b=(i64)(t1)<<32;}
{int t1=lim(a);u32 t2=r6;r6=agu(r6,sx(n6),m6);fv=__builtin_sub_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;X[toy(t2)]=t1;}
{int t1=X[aty(r6)];fv=__builtin_add_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;y0=t1;}
{a=((i64)y0<<32);}
lc29de3=63;if(!lc29de3)goto L29deb;
L29de5:;{int t1=lim(b);u32 t2=r2;r2=(r2+n2)&0xffffff;fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;X[toy(t2)]=t1;}
{int t1=X[aty(r2)];fv=__builtin_add_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;x0=t1;}
{int t1=x0;b=(i64)(t1)<<32;}
{int t1=lim(a);u32 t2=r6;r6=agu(r6,sx(n6),m6);fv=__builtin_sub_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;X[toy(t2)]=t1;}
{int t1=X[aty(r6)];fv=__builtin_add_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;y0=t1;}
{a=((i64)y0<<32);} E29de3:if(--lc29de3>0)goto L29de5;
L29deb:;{int t1=lim(b);u32 t2=r2;r2=(r2+n2)&0xffffff;X[toy(t2)]=t1;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x29)&0xffffff;}X[tox(t2)]=t1;}
SPILL;return;
L1000a99:;{SPILL;f_ced_1(S);FILL;} goto La9a;
L1000a9f:; goto Laa0;
L1000aa7:;goto Lb32;
L1000aa8:;goto Lb46;
L1000aaa:;goto Lb21;
L1000ab0:;{int t1=X[atx(r3)];int t2=lim(a);a=(i64)(t1)<<32;y0=t2;} goto Lab1;
L1000ab1:; goto Lab2;
L1000aeb:;{SPILL;f_ced_1(S);FILL;} goto Laec;
L1000af3:; goto Laf4;
L1000afe:; goto Laff;
L1000b0e:; goto Lb0f;
L1000b0f:; goto Lb10;
L2000a99:;{SPILL;f_cf0_1(S);FILL;} goto La9a;
L2000a9f:;if((fe>>55)!=(fe>>63)){SPILL;f_bd7_1(S);FILL;} goto Laa0;
L2000aa7:;{u32 t1=r0;int t2=lim(b),t3=lim(a);r0=(r0-1)&0xffffff;{u64 q=b;fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;X[tox(t1)]=t2;X[toy(t1)]=t3;} goto Laa8;
L2000aa8:;{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r4=(r4-1)&0xffffff;x0=t2;y0=t4;} goto Laa9;
L2000aaa:;{u32 t1=r0;int t2=X[aty(t1)];r0=(r0-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;x1=t2;} goto Laab;
L2000ab0:;{int t1=X[atx(r3)];int t2=lim(a);u32 t3=r6;r6=agu(r6,sx(1),m6);a=(i64)(t1)<<32;X[toy(t3)]=t2;} goto Lab1;
L2000ab1:;{int t1=y0;u32 t2=r6;r6=agu(r6,sx(1),m6);X[toy(t2)]=t1;} goto Lab2;
L2000aeb:;{SPILL;f_cf0_1(S);FILL;} goto Laec;
L2000af3:;if((fe>>55)!=(fe>>63)){SPILL;f_beb_1(S);FILL;} goto Laf4;
L2000afe:;{SPILL;f_be6_1(S);FILL;} goto Laff;
L2000b0e:;goto Lafe;
L2000b0f:;{SPILL;f_bf7_1(S);FILL;} goto Lb10;
L3000a99:;{SPILL;f_cf4_2(S);FILL;} goto La9a;
L3000aeb:;{SPILL;f_cf4_2(S);FILL;} goto Laec;
L4000a99:;{int t1=lim(a);u32 t2=r0;int t3=y1;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;X[toy(r4)]=t3;} goto La9a;
L4000aeb:;{int t1=lim(a);u32 t2=r0;int t3=y1;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;X[toy(r4)]=t3;} goto Laec;
L5000a99:;{int t1=lim(a);u32 t2=r0;int t3=y1;r0=(r0+1)&0xffffff;fv=b==INT64_MIN;b=mag(b);fz=fe=b;X[tox(t2)]=t1;X[toy(r4)]=t3;} goto La9a;
L5000aeb:;{int t1=lim(a);u32 t2=r0;int t3=y1;r0=(r0+1)&0xffffff;fv=b==INT64_MIN;b=mag(b);fz=fe=b;X[tox(t2)]=t1;X[toy(r4)]=t3;} goto Laec;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r6=r6;S.n0=n0;S.n1=n1;S.n2=n2;S.n4=n4;S.n5=n5;S.n6=n6;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r6=S.r6;n0=S.n0;n1=S.n1;n2=S.n2;n4=S.n4;n5=S.n5;n6=S.n6;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_bb7_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r6=S.r6;u32 n0=S.n0;u32 n1=S.n1;u32 n2=S.n2;u32 n4=S.n4;u32 n5=S.n5;u32 n6=S.n6;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc29de3=0;
goto Lbb7;
Laa7:;switch(S.over[8]){case 0xc0b32:goto L1000aa7;case 0x4b5014:goto L2000aa7;default:SPILL;S.trap(0xaa7,S.over[8]);return;}
Laa8:;switch(S.over[9]){case 0xc0b46:goto L1000aa8;case 0xe09800:goto L2000aa8;default:SPILL;S.trap(0xaa8,S.over[9]);return;}
Laa9:;{int t1=lim(a);u32 t2=r0;int t3=X[aty(t2)];r0=(r0-n0)&0xffffff;{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x1=t1;y0=t3;}
Laaa:;switch(S.over[10]){case 0xc0b21:goto L1000aaa;case 0x4dd0aa:goto L2000aaa;default:SPILL;S.trap(0xaaa,S.over[10]);return;}
Laab:;{u32 t1=r0;int t2=X[atx(t1)],t3=X[aty(t1)];r0=(r0+1)&0xffffff;a=((i64)x1<<32);y1=t2;y0=t3;}
{int t1=lim(b);int t2=lim(b);u32 t3=r0;r0=(r0-1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)y1*x1<<9),&a);fz=fe=a;x0=t1;X[toy(t3)]=t2;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r4=(r4-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;b=(i64)(t2)<<32;y1=t4;}
{int t1=x1;u32 t2=r0;u32 t3=r4;int t4=X[aty(t3)];r0=(r0-1)&0xffffff;r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;X[tox(t2)]=t1;y0=t4;}
if((fe>>55)!=(fe>>63)){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
Lab0:;switch(S.over[11]){case 0x18a300:goto L1000ab0;case 0xbac300:goto L2000ab0;default:SPILL;S.trap(0xab0,S.over[11]);return;}
Lab1:;switch(S.over[12]){case 0x0:goto L1000ab1;case 0x4e5e00:goto L2000ab1;default:SPILL;S.trap(0xab1,S.over[12]);return;}
Lab2:;{r4=(r4+n4)&0xffffff;}
{int t1=X[aty(r4)];y0=t1;}
{int t1=y0;u32 t2=r0;{u32&r=t2;r=(r+0xc)&0xffffff;}X[toy(t2)]=t1;}
{int t1=Y[0x904];x0=t1;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0xe)&0xffffff;}X[tox(t2)]=t1;}
{int t1=Y[0x907];x0=t1;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0xe)&0xffffff;}X[toy(t2)]=t1;}
{int t1=X[0x2ce2d];a=(i64)(t1)<<32;}
{x0=2;}
{int t1=X[0x3];{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;r0=(t1)&0xffffff;}
if(fz==0)goto L29dc7;
SPILL;return;
Lafe:;switch(S.over[21]){case 0x0:goto L1000afe;case 0xd0be6:goto L2000afe;default:SPILL;S.trap(0xafe,S.over[21]);return;}
Laff:;{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r5;int t4=X[aty(t3)];r0=(r0-1)&0xffffff;r5=(r5+1)&0xffffff;x0=t2;y0=t4;}
{x0=8323072;}
{int t1=x0;u32 t2=r0;u32 t3=r5;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r5=(r5+1)&0xffffff;X[tox(t2)]=t1;y0=t4;}
{int t1=X[0x2ce28];y0=t1;}
{u32 t1=r1;int t2=X[aty(t1)];r1=(r1-1)&0xffffff;x0=t2;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1-n1)&0xffffff;x1=t2;}
{u32 t1=r5;int t2=X[atx(t1)];r5=(r5-1)&0xffffff;a=(i64)(t2)<<32;}
{r5=(r5-1)&0xffffff;}
{int t1=y0;u32 t2=r5;r5=(r5-n5)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;X[toy(t2)]=t1;}
{int t1=X[aty(r0)];fv=__builtin_sub_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;b=(i64)(t1)<<32;}
goto Laa7;
Lb21:;{r0=(r0-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;}
{r0=(r0-1)&0xffffff;}
{int t1=lim(b);{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;y0=t1;}
{int t1=X[atx(r0)],t2=X[aty(r0)];{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;x1=t1;x0=t2;}
{int t1=y0;u32 t2=r0;r0=(r0-1)&0xffffff;{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;X[toy(t2)]=t1;}
{int t1=X[atx(r0)],t2=X[aty(r0)];{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;y1=t1;y0=t2;}
{int t1=x1;X[toy(r0)]=t1;}
{int t1=y0;u32 t2=r0;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r0;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;}
{fv=__builtin_add_overflow(b,((i64)y1*524288<<9),&b);fz=fe=b;}
{fv=__builtin_add_overflow(b,((i64)y0*2097152<<9),&b);fz=fe=b;}
{fv=__builtin_add_overflow(b,((i64)x1*524288<<9),&b);fz=fe=b;}
{fv=__builtin_add_overflow(b,((i64)x1*2097152<<9),&b);fz=fe=b;}
{fv=__builtin_add_overflow(b,((i64)x0*2097152<<9),&b);fz=fe=b;}
{r0=(r0+1)&0xffffff;}
{u32 t1=r0;int t2=X[aty(t1)];r0=(r0-1)&0xffffff;x1=t2;}
goto Laab;
Lb32:;{u32 t1=r0;int t2=lim(b),t3=lim(a);r0=(r0-1)&0xffffff;{u64 q=b;fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;X[tox(t1)]=t2;X[toy(t1)]=t3;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0-n0)&0xffffff;x0=t2;}
{r0=(r0+1)&0xffffff;}
{int t1=lim(a);u32 t2=r0;int t3=X[aty(t2)];r0=(r0+1)&0xffffff;a=b;x1=t1;y0=t3;}
{int t1=X[atx(r0)],t2=X[aty(r0)];fv=__builtin_add_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;y1=t1;y0=t2;}
{u32 t1=r4;int t2=X[aty(t1)];r4=(r4-1)&0xffffff;b=(i64)(t2)<<32;}
goto Lb3c;
Lb3c:;{u32 t1=r0;int t2=lim(b),t3=lim(a);r0=(r0-1)&0xffffff;{u64 q=((i64)y1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;X[tox(t1)]=t2;X[toy(t1)]=t3;}
{u32 t1=r0;int t2=y1,t3=y0;r0=(r0-1)&0xffffff;{u64 q=((i64)y0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;X[tox(t1)]=t2;X[toy(t1)]=t3;}
{int t1=lim(b);b=((i64)y1<<32);x1=t1;}
{int t1=X[atx(r0)];int t2=lim(a);a=((i64)y0<<32);x0=t1;y0=t2;}
{u32 t1=r4;int t2=X[aty(t1)];r4=(r4-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;y1=t2;}
{int t1=X[aty(r0)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;y0=t1;}
{int t1=lim(b);b=((i64)x0<<32);X[tox(r6)]=t1;}
{u32 t1=r4;int t2=X[aty(t1)];r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;y0=t2;}
if((fe>>55)!=(fe>>63)){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
goto Lab0;
Lb46:;{u32 t1=r0;int t2=X[atx(t1)];int t3=lim(a);r0=(r0+1)&0xffffff;x0=t2;y1=t3;}
{u32 t1=r4;int t2=X[aty(t1)];r4=(r4-n4)&0xffffff;fv=__builtin_add_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4-1)&0xffffff;x1=t2;}
{int t1=lim(b);u32 t2=r0;int t3=X[aty(t2)];r0=(r0-n0)&0xffffff;b=((i64)x1*y0<<9);fv=0;fz=fe=b;x0=t1;y1=t3;}
{int t1=X[aty(r4)];a=((i64)y0*x0<<9);fv=0;fz=fe=a;x1=t1;}
{{i64 s=a;int n=2;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+n4)&0xffffff;fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;y0=t2;}
{int t1=lim(a);{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;x0=t1;}
{fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x0=0;}
goto Laaa;
Lbb7:;goto Lafe;
L29dc7:;{int t1=X[0x2ce26];x0=t1;}
{int t1=X[0x2ce27];a=(i64)(t1)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;b=(i64)(8388607)<<32;}
if((fz<0)!=fv){a=((i64)x0<<32);}
{int t1=X[0x2f050];{u64 q=a;fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=t1;}
{a=((i64)x0<<32);}
{{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}

{int t1=lim(a);a=((i64)x0<<32);x1=t1;}
{{u64 q=b;fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=0;}
if((fz<0)!=fv){a=((i64)x0<<32);}

{int t1=lim(a);y1=t1;}
{u32 t1=r6;{u32&r=t1;r=agu(r,sx(0x1),m6);}r2=((int)t1)&0xffffff;}
{int t1=sx(n6);n2=(t1)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x29)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=X[aty(r6)];y0=t1;}
{a=((i64)y0<<32);}
{fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;}
{int t1=X[aty(r2)];fv=__builtin_add_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;x0=t1;}
{int t1=x0;b=(i64)(t1)<<32;}
{int t1=lim(a);u32 t2=r6;r6=agu(r6,sx(n6),m6);fv=__builtin_sub_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;X[toy(t2)]=t1;}
{int t1=X[aty(r6)];fv=__builtin_add_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;y0=t1;}
{a=((i64)y0<<32);}
lc29de3=63;if(!lc29de3)goto L29deb;
L29de5:;{int t1=lim(b);u32 t2=r2;r2=(r2+n2)&0xffffff;fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;X[toy(t2)]=t1;}
{int t1=X[aty(r2)];fv=__builtin_add_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;x0=t1;}
{int t1=x0;b=(i64)(t1)<<32;}
{int t1=lim(a);u32 t2=r6;r6=agu(r6,sx(n6),m6);fv=__builtin_sub_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;X[toy(t2)]=t1;}
{int t1=X[aty(r6)];fv=__builtin_add_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;y0=t1;}
{a=((i64)y0<<32);} E29de3:if(--lc29de3>0)goto L29de5;
L29deb:;{int t1=lim(b);u32 t2=r2;r2=(r2+n2)&0xffffff;X[toy(t2)]=t1;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x29)&0xffffff;}X[tox(t2)]=t1;}
SPILL;return;
L1000aa7:;goto Lb32;
L1000aa8:;goto Lb46;
L1000aaa:;goto Lb21;
L1000ab0:;{int t1=X[atx(r3)];int t2=lim(a);a=(i64)(t1)<<32;y0=t2;} goto Lab1;
L1000ab1:; goto Lab2;
L1000afe:; goto Laff;
L2000aa7:;{u32 t1=r0;int t2=lim(b),t3=lim(a);r0=(r0-1)&0xffffff;{u64 q=b;fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;X[tox(t1)]=t2;X[toy(t1)]=t3;} goto Laa8;
L2000aa8:;{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r4=(r4-1)&0xffffff;x0=t2;y0=t4;} goto Laa9;
L2000aaa:;{u32 t1=r0;int t2=X[aty(t1)];r0=(r0-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;x1=t2;} goto Laab;
L2000ab0:;{int t1=X[atx(r3)];int t2=lim(a);u32 t3=r6;r6=agu(r6,sx(1),m6);a=(i64)(t1)<<32;X[toy(t3)]=t2;} goto Lab1;
L2000ab1:;{int t1=y0;u32 t2=r6;r6=agu(r6,sx(1),m6);X[toy(t2)]=t1;} goto Lab2;
L2000afe:;{SPILL;f_be6_1(S);FILL;} goto Laff;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r6=r6;S.n0=n0;S.n1=n1;S.n2=n2;S.n4=n4;S.n5=n5;S.n6=n6;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r6=S.r6;n0=S.n0;n1=S.n1;n2=S.n2;n4=S.n4;n5=S.n5;n6=S.n6;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_bb8_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r6=S.r6;u32 n0=S.n0;u32 n1=S.n1;u32 n2=S.n2;u32 n4=S.n4;u32 n5=S.n5;u32 n6=S.n6;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc29de3=0;
goto Lbb8;
La90:;{u32 t1=r4;int t2=X[atx(t1)];r4=(r4-1)&0xffffff;a=((i64)x1<<32);x1=t2;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);r4=(r4+1)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t2)<<32;y1=t3;}
if((fe>>55)!=(fe>>63)){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
switch(S.over[5]){case 0xeda99:goto L1000a93;case 0xedaeb:goto L2000a93;default:SPILL;S.trap(0xa93,S.over[5]);return;}
La94:;{int t1=lim(a);u32 t2=r0;int t3=y1;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;X[toy(r4)]=t3;}
{int t1=X[atx(r0)],t2=X[aty(r0)];b=(i64)(t1)<<32;a=(i64)(t2)<<32;}
{r1=(r1-1)&0xffffff;}
{r5=(r5-n5)&0xffffff;}
goto Laa7;
La99:;switch(S.over[6]){case 0xd0ced:goto L1000a99;case 0xd0cf0:goto L2000a99;case 0xd0cf4:goto L3000a99;case 0x891800:goto L4000a99;case 0x89182e:goto L5000a99;default:SPILL;S.trap(0xa99,S.over[6]);return;}
La9a:;{u32 t1=r1;int t2=X[atx(t1)];int t3=X[aty(r5)];r1=(r1+n1)&0xffffff;x0=t2;y0=t3;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(b);r5=(r5+1)&0xffffff;b=((i64)y0<<32);x1=t2;y0=t3;}
{u32 t1=r5;int t2=X[aty(t1)];r5=(r5+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;y0=t2;}
{u32 t1=r1;int t2=X[aty(t1)];r1=(r1-1)&0xffffff;{u64 q=((i64)x1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;a=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)],t3=X[aty(t1)];r5=(r5-1)&0xffffff;{u64 q=((i64)x1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x1=t2;x0=t3;}
switch(S.over[7]){case 0x0:goto L1000a9f;case 0xfdbd7:goto L2000a9f;default:SPILL;S.trap(0xa9f,S.over[7]);return;}
Laa0:;{int t1=sx(b>>32);b=((i64)x0<<32);y1=t1;}
{u32 t1=r5;int t2=X[atx(t1)];r5=(r5-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;b=rnd(b,0);fz=fe=b;y0=t2;}
if(fz==0){a=((i64)y0<<32);}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1-n1)&0xffffff;{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t2;}
{int t1=X[aty(r0)];fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;b=(i64)(t1)<<32;}
{int t1=y1;u32 t2=r5;r5=(r5-n5)&0xffffff;X[toy(t2)]=t1;}
Laa7:;switch(S.over[8]){case 0xc0b32:goto L1000aa7;case 0x4b5014:goto L2000aa7;default:SPILL;S.trap(0xaa7,S.over[8]);return;}
Laa8:;switch(S.over[9]){case 0xc0b46:goto L1000aa8;case 0xe09800:goto L2000aa8;default:SPILL;S.trap(0xaa8,S.over[9]);return;}
Laa9:;{int t1=lim(a);u32 t2=r0;int t3=X[aty(t2)];r0=(r0-n0)&0xffffff;{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x1=t1;y0=t3;}
Laaa:;switch(S.over[10]){case 0xc0b21:goto L1000aaa;case 0x4dd0aa:goto L2000aaa;default:SPILL;S.trap(0xaaa,S.over[10]);return;}
Laab:;{u32 t1=r0;int t2=X[atx(t1)],t3=X[aty(t1)];r0=(r0+1)&0xffffff;a=((i64)x1<<32);y1=t2;y0=t3;}
{int t1=lim(b);int t2=lim(b);u32 t3=r0;r0=(r0-1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)y1*x1<<9),&a);fz=fe=a;x0=t1;X[toy(t3)]=t2;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r4=(r4-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;b=(i64)(t2)<<32;y1=t4;}
{int t1=x1;u32 t2=r0;u32 t3=r4;int t4=X[aty(t3)];r0=(r0-1)&0xffffff;r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;X[tox(t2)]=t1;y0=t4;}
if((fe>>55)!=(fe>>63)){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
Lab0:;switch(S.over[11]){case 0x18a300:goto L1000ab0;case 0xbac300:goto L2000ab0;default:SPILL;S.trap(0xab0,S.over[11]);return;}
Lab1:;switch(S.over[12]){case 0x0:goto L1000ab1;case 0x4e5e00:goto L2000ab1;default:SPILL;S.trap(0xab1,S.over[12]);return;}
Lab2:;{r4=(r4+n4)&0xffffff;}
{int t1=X[aty(r4)];y0=t1;}
{int t1=y0;u32 t2=r0;{u32&r=t2;r=(r+0xc)&0xffffff;}X[toy(t2)]=t1;}
{int t1=Y[0x904];x0=t1;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0xe)&0xffffff;}X[tox(t2)]=t1;}
{int t1=Y[0x907];x0=t1;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0xe)&0xffffff;}X[toy(t2)]=t1;}
{int t1=X[0x2ce2d];a=(i64)(t1)<<32;}
{x0=2;}
{int t1=X[0x3];{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;r0=(t1)&0xffffff;}
if(fz==0)goto L29dc7;
SPILL;return;
Laeb:;switch(S.over[19]){case 0xd0ced:goto L1000aeb;case 0xd0cf0:goto L2000aeb;case 0xd0cf4:goto L3000aeb;case 0x891800:goto L4000aeb;case 0x89182e:goto L5000aeb;default:SPILL;S.trap(0xaeb,S.over[19]);return;}
Laec:;{u32 t1=r1;int t2=X[atx(t1)];int t3=X[aty(r5)];r1=(r1+n1)&0xffffff;x0=t2;y1=t3;}
{u32 t1=r1;int t2=X[atx(t1)];int t3=lim(b);r1=(r1-1)&0xffffff;b=((i64)y1<<32);a=(i64)(t2)<<32;y0=t3;}
{u32 t1=r1;int t2=X[atx(t1)],t3=X[aty(t1)];r1=(r1+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x1=t2;x0=t3;}
{int t1=X[atx(r5)];fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;y1=t1;}
{{i64 s=a;int n=5;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{u32 t1=r1;int t2=X[aty(t1)];r1=(r1-n1)&0xffffff;{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;y0=t2;}
{int t1=lim(a);{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r2=(t1)&0xffffff;}
switch(S.over[20]){case 0x0:goto L1000af3;case 0xfdbeb:goto L2000af3;default:SPILL;S.trap(0xaf3,S.over[20]);return;}
Laf4:;{int t1=sx(b>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;X[toy(r5)]=t1;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2+1)&0xffffff;{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;x0=t2;}

{int t1=sx(a>>8);a=((i64)x0<<32);y1=t1;}
{int t1=X[atx(r2)];fv=__builtin_sub_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;x0=t1;}
{r1=(r1-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;}
{u32 t1=r5;int t2=X[aty(t1)];r5=(r5-n5)&0xffffff;x0=t2;}
{int t1=lim(a);a=((i64)x1*x0<<9);fv=0;fz=fe=a;x0=t1;}
{int t1=X[aty(r0)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;b=(i64)(t1)<<32;}
goto Laa7;
Lb21:;{r0=(r0-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;}
{r0=(r0-1)&0xffffff;}
{int t1=lim(b);{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;y0=t1;}
{int t1=X[atx(r0)],t2=X[aty(r0)];{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;x1=t1;x0=t2;}
{int t1=y0;u32 t2=r0;r0=(r0-1)&0xffffff;{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;X[toy(t2)]=t1;}
{int t1=X[atx(r0)],t2=X[aty(r0)];{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;y1=t1;y0=t2;}
{int t1=x1;X[toy(r0)]=t1;}
{int t1=y0;u32 t2=r0;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r0;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;}
{fv=__builtin_add_overflow(b,((i64)y1*524288<<9),&b);fz=fe=b;}
{fv=__builtin_add_overflow(b,((i64)y0*2097152<<9),&b);fz=fe=b;}
{fv=__builtin_add_overflow(b,((i64)x1*524288<<9),&b);fz=fe=b;}
{fv=__builtin_add_overflow(b,((i64)x1*2097152<<9),&b);fz=fe=b;}
{fv=__builtin_add_overflow(b,((i64)x0*2097152<<9),&b);fz=fe=b;}
{r0=(r0+1)&0xffffff;}
{u32 t1=r0;int t2=X[aty(t1)];r0=(r0-1)&0xffffff;x1=t2;}
goto Laab;
Lb32:;{u32 t1=r0;int t2=lim(b),t3=lim(a);r0=(r0-1)&0xffffff;{u64 q=b;fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;X[tox(t1)]=t2;X[toy(t1)]=t3;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0-n0)&0xffffff;x0=t2;}
{r0=(r0+1)&0xffffff;}
{int t1=lim(a);u32 t2=r0;int t3=X[aty(t2)];r0=(r0+1)&0xffffff;a=b;x1=t1;y0=t3;}
{int t1=X[atx(r0)],t2=X[aty(r0)];fv=__builtin_add_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;y1=t1;y0=t2;}
{u32 t1=r4;int t2=X[aty(t1)];r4=(r4-1)&0xffffff;b=(i64)(t2)<<32;}
goto Lb3c;
Lb3c:;{u32 t1=r0;int t2=lim(b),t3=lim(a);r0=(r0-1)&0xffffff;{u64 q=((i64)y1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;X[tox(t1)]=t2;X[toy(t1)]=t3;}
{u32 t1=r0;int t2=y1,t3=y0;r0=(r0-1)&0xffffff;{u64 q=((i64)y0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;X[tox(t1)]=t2;X[toy(t1)]=t3;}
{int t1=lim(b);b=((i64)y1<<32);x1=t1;}
{int t1=X[atx(r0)];int t2=lim(a);a=((i64)y0<<32);x0=t1;y0=t2;}
{u32 t1=r4;int t2=X[aty(t1)];r4=(r4-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;y1=t2;}
{int t1=X[aty(r0)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;y0=t1;}
{int t1=lim(b);b=((i64)x0<<32);X[tox(r6)]=t1;}
{u32 t1=r4;int t2=X[aty(t1)];r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;y0=t2;}
if((fe>>55)!=(fe>>63)){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
goto Lab0;
Lb46:;{u32 t1=r0;int t2=X[atx(t1)];int t3=lim(a);r0=(r0+1)&0xffffff;x0=t2;y1=t3;}
{u32 t1=r4;int t2=X[aty(t1)];r4=(r4-n4)&0xffffff;fv=__builtin_add_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4-1)&0xffffff;x1=t2;}
{int t1=lim(b);u32 t2=r0;int t3=X[aty(t2)];r0=(r0-n0)&0xffffff;b=((i64)x1*y0<<9);fv=0;fz=fe=b;x0=t1;y1=t3;}
{int t1=X[aty(r4)];a=((i64)y0*x0<<9);fv=0;fz=fe=a;x1=t1;}
{{i64 s=a;int n=2;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+n4)&0xffffff;fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;y0=t2;}
{int t1=lim(a);{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;x0=t1;}
{fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x0=0;}
goto Laaa;
Lbb8:;goto La90;
L29dc7:;{int t1=X[0x2ce26];x0=t1;}
{int t1=X[0x2ce27];a=(i64)(t1)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;b=(i64)(8388607)<<32;}
if((fz<0)!=fv){a=((i64)x0<<32);}
{int t1=X[0x2f050];{u64 q=a;fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=t1;}
{a=((i64)x0<<32);}
{{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}

{int t1=lim(a);a=((i64)x0<<32);x1=t1;}
{{u64 q=b;fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=0;}
if((fz<0)!=fv){a=((i64)x0<<32);}

{int t1=lim(a);y1=t1;}
{u32 t1=r6;{u32&r=t1;r=agu(r,sx(0x1),m6);}r2=((int)t1)&0xffffff;}
{int t1=sx(n6);n2=(t1)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x29)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=X[aty(r6)];y0=t1;}
{a=((i64)y0<<32);}
{fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;}
{int t1=X[aty(r2)];fv=__builtin_add_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;x0=t1;}
{int t1=x0;b=(i64)(t1)<<32;}
{int t1=lim(a);u32 t2=r6;r6=agu(r6,sx(n6),m6);fv=__builtin_sub_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;X[toy(t2)]=t1;}
{int t1=X[aty(r6)];fv=__builtin_add_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;y0=t1;}
{a=((i64)y0<<32);}
lc29de3=63;if(!lc29de3)goto L29deb;
L29de5:;{int t1=lim(b);u32 t2=r2;r2=(r2+n2)&0xffffff;fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;X[toy(t2)]=t1;}
{int t1=X[aty(r2)];fv=__builtin_add_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;x0=t1;}
{int t1=x0;b=(i64)(t1)<<32;}
{int t1=lim(a);u32 t2=r6;r6=agu(r6,sx(n6),m6);fv=__builtin_sub_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;X[toy(t2)]=t1;}
{int t1=X[aty(r6)];fv=__builtin_add_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;y0=t1;}
{a=((i64)y0<<32);} E29de3:if(--lc29de3>0)goto L29de5;
L29deb:;{int t1=lim(b);u32 t2=r2;r2=(r2+n2)&0xffffff;X[toy(t2)]=t1;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x29)&0xffffff;}X[tox(t2)]=t1;}
SPILL;return;
L1000a93:;if((fe>>55)!=(fe>>63))goto La99; goto La94;
L1000a99:;{SPILL;f_ced_1(S);FILL;} goto La9a;
L1000a9f:; goto Laa0;
L1000aa7:;goto Lb32;
L1000aa8:;goto Lb46;
L1000aaa:;goto Lb21;
L1000ab0:;{int t1=X[atx(r3)];int t2=lim(a);a=(i64)(t1)<<32;y0=t2;} goto Lab1;
L1000ab1:; goto Lab2;
L1000aeb:;{SPILL;f_ced_1(S);FILL;} goto Laec;
L1000af3:; goto Laf4;
L2000a93:;if((fe>>55)!=(fe>>63))goto Laeb; goto La94;
L2000a99:;{SPILL;f_cf0_1(S);FILL;} goto La9a;
L2000a9f:;if((fe>>55)!=(fe>>63)){SPILL;f_bd7_1(S);FILL;} goto Laa0;
L2000aa7:;{u32 t1=r0;int t2=lim(b),t3=lim(a);r0=(r0-1)&0xffffff;{u64 q=b;fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;X[tox(t1)]=t2;X[toy(t1)]=t3;} goto Laa8;
L2000aa8:;{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r4=(r4-1)&0xffffff;x0=t2;y0=t4;} goto Laa9;
L2000aaa:;{u32 t1=r0;int t2=X[aty(t1)];r0=(r0-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;x1=t2;} goto Laab;
L2000ab0:;{int t1=X[atx(r3)];int t2=lim(a);u32 t3=r6;r6=agu(r6,sx(1),m6);a=(i64)(t1)<<32;X[toy(t3)]=t2;} goto Lab1;
L2000ab1:;{int t1=y0;u32 t2=r6;r6=agu(r6,sx(1),m6);X[toy(t2)]=t1;} goto Lab2;
L2000aeb:;{SPILL;f_cf0_1(S);FILL;} goto Laec;
L2000af3:;if((fe>>55)!=(fe>>63)){SPILL;f_beb_1(S);FILL;} goto Laf4;
L3000a99:;{SPILL;f_cf4_2(S);FILL;} goto La9a;
L3000aeb:;{SPILL;f_cf4_2(S);FILL;} goto Laec;
L4000a99:;{int t1=lim(a);u32 t2=r0;int t3=y1;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;X[toy(r4)]=t3;} goto La9a;
L4000aeb:;{int t1=lim(a);u32 t2=r0;int t3=y1;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;X[toy(r4)]=t3;} goto Laec;
L5000a99:;{int t1=lim(a);u32 t2=r0;int t3=y1;r0=(r0+1)&0xffffff;fv=b==INT64_MIN;b=mag(b);fz=fe=b;X[tox(t2)]=t1;X[toy(r4)]=t3;} goto La9a;
L5000aeb:;{int t1=lim(a);u32 t2=r0;int t3=y1;r0=(r0+1)&0xffffff;fv=b==INT64_MIN;b=mag(b);fz=fe=b;X[tox(t2)]=t1;X[toy(r4)]=t3;} goto Laec;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.r1=r1;S.r5=r5;S.m1=m1;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;r1=S.r1;r5=S.r5;m1=S.m1;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_bb9_1(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;u32 r1=S.r1;u32 r5=S.r5;u32 m1=S.m1;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto Lbb9;
L128:;SPILL;return;
Lbb9:;{r1=(r1+1)&0xffffff;}
{r5=(r5-1)&0xffffff;}
{SPILL;f_9a8_1(S);FILL;}
{u32 t1=r1;int t2=X[aty(t1)];r1=(r1-1)&0xffffff;b=(i64)(t2)<<32;}
{r5=(r5+1)&0xffffff;}
{int t1=X[0x2ce30];a=(i64)(t1)<<32;}
{x0=1048576;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x0=0;}
if((fz!=0&&(fz<0)==fv))goto L128;
{int t1=x0;S.over[2]=t1&0xffffff;}
{int t1=x0;S.over[24]=t1&0xffffff;X[0x29e10]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.b=b;S.x0=x0;S.r2=r2;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL b=S.b;x0=S.x0;r2=S.r2;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_bc8_1(State& S){
i64 b=S.b;int x0=S.x0;u32 r2=S.r2;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{int t1=sx(r2);X[0x2ce29]=t1;}
{int t1=sx(b>>8);X[0x2ce2a]=t1;}
{SPILL;f_9a8_1(S);FILL;}
{int t1=X[0x2ce29];r2=(t1)&0xffffff;}
{int t1=X[0x2ce2a];set0(b,t1);}
{x0=0;}
{int t1=x0;S.over[13]=t1&0xffffff;}
{int t1=x0;S.over[26]=t1&0xffffff;X[0x29e48]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.x1=x1;S.y0=y0;S.r1=r1;S.r5=r5;S.m1=m1;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;x1=S.x1;y0=S.y0;r1=S.r1;r5=S.r5;m1=S.m1;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_bd7_1(State& S){
i64 a=S.a;int x0=S.x0;int x1=S.x1;int y0=S.y0;u32 r1=S.r1;u32 r5=S.r5;u32 m1=S.m1;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{r1=(r1+1)&0xffffff;}
{r5=(r5-1)&0xffffff;}
{SPILL;f_9d1_1(S);FILL;}
{int t1=X[0x2ce31];a=(i64)(t1)<<32;}
{x0=1048576;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x0=0;}
if((fz!=0&&(fz<0)==fv))goto Lbe1;
{int t1=x0;S.over[7]=t1&0xffffff;}
Lbe1:;{r5=(r5+1)&0xffffff;}
{u32 t1=r5;int t2=X[aty(t1)];r5=(r5+1)&0xffffff;y0=t2;}
{u32 t1=r1;int t2=X[aty(t1)];r1=(r1-1)&0xffffff;a=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)],t3=X[aty(t1)];r5=(r5-1)&0xffffff;x1=t2;x0=t3;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.x0=x0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL x0=S.x0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_be6_1(State& S){
int x0=S.x0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{SPILL;f_9d1_1(S);FILL;}
{x0=0;}
{int t1=x0;S.over[21]=t1&0xffffff;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r1=r1;S.r2=r2;S.r5=r5;S.n1=n1;S.m1=m1;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r1=S.r1;r2=S.r2;r5=S.r5;n1=S.n1;m1=S.m1;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_beb_1(State& S){
i64 a=S.a;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r1=S.r1;u32 r2=S.r2;u32 r5=S.r5;u32 n1=S.n1;u32 m1=S.m1;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{r1=(r1+n1)&0xffffff;}
{SPILL;f_9d1_1(S);FILL;}
{x0=0;}
{int t1=x0;S.over[20]=t1&0xffffff;}
{u32 t1=r1;int t2=X[atx(t1)];int t3=X[aty(r5)];r1=(r1-1)&0xffffff;a=(i64)(t2)<<32;y1=t3;}
{u32 t1=r1;int t2=X[atx(t1)],t3=X[aty(t1)];r1=(r1+1)&0xffffff;x1=t2;x0=t3;}
{fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;}
{{i64 s=a;int n=5;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{u32 t1=r1;int t2=X[aty(t1)];r1=(r1-n1)&0xffffff;y0=t2;}
{int t1=lim(a);r2=(t1)&0xffffff;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.x0=x0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL x0=S.x0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_bf7_1(State& S){
int x0=S.x0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{SPILL;f_9d1_1(S);FILL;}
{x0=0;}
{int t1=x0;S.over[23]=t1&0xffffff;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.x1=x1;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL x1=S.x1;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_bfc_1(State& S){
int x1=S.x1;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{x1=2896;}
{int t1=x1;X[0x2ce21]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.x1=x1;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL x1=S.x1;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_c01_1(State& S){
int x1=S.x1;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{x1=2911;}
{int t1=x1;X[0x2ce21]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.x1=x1;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL x1=S.x1;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_c06_1(State& S){
int x1=S.x1;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{x1=2922;}
{int t1=x1;X[0x2ce22]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.x1=x1;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL x1=S.x1;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_c0b_1(State& S){
int x1=S.x1;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{x1=2954;}
{int t1=x1;X[0x2ce22]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_c10_1(State& S){
i64 a=S.a;int x0=S.x0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto Lc10;
L128:;SPILL;return;
Lc10:;{x0=940715;}
{int t1=x0;S.over[0]=t1&0xffffff;}
{x0=4935700;}
{int t1=x0;S.over[8]=t1&0xffffff;}
{int t1=X[0x2f058];a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;x0=128;}
if(fz==0)goto L128;
{int t1=X[0x2ce2e];a=(i64)(t1)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0)goto L29ed2;
SPILL;return;
L29ed2:;{x0=128;}
{int t1=x0;X[0x2ce2e]=t1;}
{x0=2;}
{int t1=x0;X[0x2ce2d]=t1;}
{x0=49152;}
{int t1=x0;X[0x2ce2f]=t1;}
{x0=789281;}
{int t1=x0;S.over[10]=t1&0xffffff;}
{x0=1614592;}
{int t1=x0;S.over[11]=t1&0xffffff;}
{x0=5135872;}
{int t1=x0;S.over[12]=t1&0xffffff;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_c22_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.x0=x0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL x0=S.x0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_c23_1(State& S){
int x0=S.x0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{x0=940857;}
{int t1=x0;S.over[0]=t1&0xffffff;}
{x0=789298;}
{int t1=x0;S.over[8]=t1&0xffffff;}
{x0=65536;}
{int t1=x0;X[0x2ce23]=t1;}
goto L29eeb;
L29eeb:;{x0=1;}
{int t1=x0;X[0x2ce2e]=t1;}
{x0=128;}
{int t1=x0;X[0x2ce2d]=t1;}
{x0=0;}
{int t1=x0;X[0x2ce2f]=t1;}
{x0=5099690;}
{int t1=x0;S.over[10]=t1&0xffffff;}
{x0=-4537600;}
{int t1=x0;S.over[11]=t1&0xffffff;}
{x0=0;}
{int t1=x0;S.over[12]=t1&0xffffff;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r2=r2;S.r3=r3;S.r4=r4;S.r6=r6;S.n0=n0;S.n2=n2;S.n4=n4;S.n6=n6;S.m0=m0;S.m2=m2;S.m3=m3;S.m4=m4;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r2=S.r2;r3=S.r3;r4=S.r4;r6=S.r6;n0=S.n0;n2=S.n2;n4=S.n4;n6=S.n6;m0=S.m0;m2=S.m2;m3=S.m3;m4=S.m4;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_c30_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r6=S.r6;u32 n0=S.n0;u32 n2=S.n2;u32 n4=S.n4;u32 n6=S.n6;u32 m0=S.m0;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc29de3=0;
goto Lc30;
Laab:;{u32 t1=r0;int t2=X[atx(t1)],t3=X[aty(t1)];r0=(r0+1)&0xffffff;a=((i64)x1<<32);y1=t2;y0=t3;}
{int t1=lim(b);int t2=lim(b);u32 t3=r0;r0=(r0-1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)y1*x1<<9),&a);fz=fe=a;x0=t1;X[toy(t3)]=t2;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r4=(r4-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;b=(i64)(t2)<<32;y1=t4;}
{int t1=x1;u32 t2=r0;u32 t3=r4;int t4=X[aty(t3)];r0=(r0-1)&0xffffff;r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;X[tox(t2)]=t1;y0=t4;}
if((fe>>55)!=(fe>>63)){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
Lab0:;switch(S.over[11]){case 0x18a300:goto L1000ab0;case 0xbac300:goto L2000ab0;default:SPILL;S.trap(0xab0,S.over[11]);return;}
Lab1:;switch(S.over[12]){case 0x0:goto L1000ab1;case 0x4e5e00:goto L2000ab1;default:SPILL;S.trap(0xab1,S.over[12]);return;}
Lab2:;{r4=(r4+n4)&0xffffff;}
{int t1=X[aty(r4)];y0=t1;}
{int t1=y0;u32 t2=r0;{u32&r=t2;r=(r+0xc)&0xffffff;}X[toy(t2)]=t1;}
{int t1=Y[0x904];x0=t1;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0xe)&0xffffff;}X[tox(t2)]=t1;}
{int t1=Y[0x907];x0=t1;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0xe)&0xffffff;}X[toy(t2)]=t1;}
{int t1=X[0x2ce2d];a=(i64)(t1)<<32;}
{x0=2;}
{int t1=X[0x3];{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;r0=(t1)&0xffffff;}
if(fz==0)goto L29dc7;
SPILL;return;
Lb32:;{u32 t1=r0;int t2=lim(b),t3=lim(a);r0=(r0-1)&0xffffff;{u64 q=b;fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;X[tox(t1)]=t2;X[toy(t1)]=t3;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0-n0)&0xffffff;x0=t2;}
{r0=(r0+1)&0xffffff;}
{int t1=lim(a);u32 t2=r0;int t3=X[aty(t2)];r0=(r0+1)&0xffffff;a=b;x1=t1;y0=t3;}
{int t1=X[atx(r0)],t2=X[aty(r0)];fv=__builtin_add_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;y1=t1;y0=t2;}
{u32 t1=r4;int t2=X[aty(t1)];r4=(r4-1)&0xffffff;b=(i64)(t2)<<32;}
goto Lb3c;
Lb39:;{r0=(r0+1)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)],t3=X[aty(t1)];r0=(r0+1)&0xffffff;y1=t2;y0=t3;}
{int t1=X[atx(r0)],t2=X[aty(r0)];b=(i64)(t1)<<32;a=(i64)(t2)<<32;}
Lb3c:;{u32 t1=r0;int t2=lim(b),t3=lim(a);r0=(r0-1)&0xffffff;{u64 q=((i64)y1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;X[tox(t1)]=t2;X[toy(t1)]=t3;}
{u32 t1=r0;int t2=y1,t3=y0;r0=(r0-1)&0xffffff;{u64 q=((i64)y0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;X[tox(t1)]=t2;X[toy(t1)]=t3;}
{int t1=lim(b);b=((i64)y1<<32);x1=t1;}
{int t1=X[atx(r0)];int t2=lim(a);a=((i64)y0<<32);x0=t1;y0=t2;}
{u32 t1=r4;int t2=X[aty(t1)];r4=(r4-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;y1=t2;}
{int t1=X[aty(r0)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;y0=t1;}
{int t1=lim(b);b=((i64)x0<<32);X[tox(r6)]=t1;}
{u32 t1=r4;int t2=X[aty(t1)];r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;y0=t2;}
if((fe>>55)!=(fe>>63)){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
goto Lab0;
Lc30:;if(!((fe>>55)!=(fe>>63)))goto Laab;
if(!((fe>>55)!=(fe>>63)))goto Lb39;
{u32 t1=r0;int t2=lim(b),t3=lim(a);r0=(r0-1)&0xffffff;{u64 q=b;fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;X[tox(t1)]=t2;X[toy(t1)]=t3;}
goto Lb32;
L29dc7:;{int t1=X[0x2ce26];x0=t1;}
{int t1=X[0x2ce27];a=(i64)(t1)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;b=(i64)(8388607)<<32;}
if((fz<0)!=fv){a=((i64)x0<<32);}
{int t1=X[0x2f050];{u64 q=a;fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=t1;}
{a=((i64)x0<<32);}
{{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}

{int t1=lim(a);a=((i64)x0<<32);x1=t1;}
{{u64 q=b;fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=0;}
if((fz<0)!=fv){a=((i64)x0<<32);}

{int t1=lim(a);y1=t1;}
{u32 t1=r6;{u32&r=t1;r=agu(r,sx(0x1),m6);}r2=((int)t1)&0xffffff;}
{int t1=sx(n6);n2=(t1)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x29)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=X[aty(r6)];y0=t1;}
{a=((i64)y0<<32);}
{fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;}
{int t1=X[aty(r2)];fv=__builtin_add_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;x0=t1;}
{int t1=x0;b=(i64)(t1)<<32;}
{int t1=lim(a);u32 t2=r6;r6=agu(r6,sx(n6),m6);fv=__builtin_sub_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;X[toy(t2)]=t1;}
{int t1=X[aty(r6)];fv=__builtin_add_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;y0=t1;}
{a=((i64)y0<<32);}
lc29de3=63;if(!lc29de3)goto L29deb;
L29de5:;{int t1=lim(b);u32 t2=r2;r2=(r2+n2)&0xffffff;fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;X[toy(t2)]=t1;}
{int t1=X[aty(r2)];fv=__builtin_add_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;x0=t1;}
{int t1=x0;b=(i64)(t1)<<32;}
{int t1=lim(a);u32 t2=r6;r6=agu(r6,sx(n6),m6);fv=__builtin_sub_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;X[toy(t2)]=t1;}
{int t1=X[aty(r6)];fv=__builtin_add_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;y0=t1;}
{a=((i64)y0<<32);} E29de3:if(--lc29de3>0)goto L29de5;
L29deb:;{int t1=lim(b);u32 t2=r2;r2=(r2+n2)&0xffffff;X[toy(t2)]=t1;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x29)&0xffffff;}X[tox(t2)]=t1;}
SPILL;return;
L1000ab0:;{int t1=X[atx(r3)];int t2=lim(a);a=(i64)(t1)<<32;y0=t2;} goto Lab1;
L1000ab1:; goto Lab2;
L2000ab0:;{int t1=X[atx(r3)];int t2=lim(a);u32 t3=r6;r6=agu(r6,sx(1),m6);a=(i64)(t1)<<32;X[toy(t3)]=t2;} goto Lab1;
L2000ab1:;{int t1=y0;u32 t2=r6;r6=agu(r6,sx(1),m6);X[toy(t2)]=t1;} goto Lab2;
}
#undef SPILL
#undef FILL
#define SPILL S.x0=x0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL x0=S.x0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_c34_1(State& S){
int x0=S.x0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{x0=4382808;}
{int t1=x0;S.over[4]=t1&0xffffff;}
{x0=1366392;}
{int t1=x0;S.over[16]=t1&0xffffff;}
{x0=5099608;}
{int t1=x0;S.over[25]=t1&0xffffff;X[0x29e20]=t1;}
{x0=1368440;}
{int t1=x0;S.over[27]=t1&0xffffff;X[0x29e5c]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.x0=x0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL x0=S.x0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_c45_1(State& S){
int x0=S.x0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{x0=4382910;}
{int t1=x0;S.over[4]=t1&0xffffff;}
{x0=1366462;}
{int t1=x0;S.over[16]=t1&0xffffff;}
{x0=5099710;}
{int t1=x0;S.over[25]=t1&0xffffff;X[0x29e20]=t1;}
{x0=1368510;}
{int t1=x0;S.over[27]=t1&0xffffff;X[0x29e5c]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.x0=x0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL x0=S.x0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_c56_1(State& S){
int x0=S.x0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{x0=855155;}
{int t1=x0;S.over[4]=t1&0xffffff;}
{x0=855161;}
{int t1=x0;S.over[16]=t1&0xffffff;}
{x0=855167;}
{int t1=x0;S.over[25]=t1&0xffffff;X[0x29e20]=t1;}
{x0=855173;}
{int t1=x0;S.over[27]=t1&0xffffff;X[0x29e5c]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.m0=m0;S.m1=m1;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;m0=S.m0;m1=S.m1;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_c67_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 m0=S.m0;u32 m1=S.m1;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{int t1=X[atx(r0)],t2=X[aty(r0)];{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x1=t1;x0=t2;}
{int t1=X[atx(r0)],t2=X[aty(r0)];fv=__builtin_sub_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;x1=t1;x0=t2;}
{SPILL;f_c73_1(S);FILL;}
{int t1=lim(a);u32 t2=r1;int t3=X[aty(t2)];r1=(r1+1)&0xffffff;{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x1=t1;y0=t3;}
{int t1=lim(a);u32 t2=r1;int t3=X[aty(t2)];r1=(r1+1)&0xffffff;fv=__builtin_sub_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;x1=t1;y0=t3;}
{SPILL;f_c79_1(S);FILL;}
{u32 t1=r0;int t2=X[aty(t1)];r0=(r0-1)&0xffffff;{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x1=t2;}
{u32 t1=r0;int t2=X[aty(t1)];r0=(r0-1)&0xffffff;fv=__builtin_sub_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;x1=t2;}
{SPILL;f_c7f_1(S);FILL;}
{int t1=lim(a);int t2=X[aty(r1)];{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x1=t1;y0=t2;}
{int t1=lim(a);int t2=X[aty(r1)];fv=__builtin_sub_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;x1=t1;y0=t2;}
{SPILL;f_c85_1(S);FILL;}
{a=((i64)y0<<32);}
{fv=a==INT64_MIN;a=mag(a);fz=fe=a;}

{int t1=lim(a);{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;y0=t1;}
{int t1=X[atx(r0)],t2=X[aty(r0)];fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;x1=t1;x0=t2;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.m0=m0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;m0=S.m0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_c73_1(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 m0=S.m0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{a=((i64)y0<<32);}
{fv=a==INT64_MIN;a=mag(a);fz=fe=a;}

{int t1=lim(a);{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;y0=t1;}
{int t1=X[atx(r0)],t2=X[aty(r0)];fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;x1=t1;x0=t2;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x1=x1;S.y0=y0;S.y1=y1;S.r1=r1;S.m1=m1;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x1=S.x1;y0=S.y0;y1=S.y1;r1=S.r1;m1=S.m1;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_c79_1(State& S){
i64 a=S.a;i64 b=S.b;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r1=S.r1;u32 m1=S.m1;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{int t1=lim(a);a=((i64)y1<<32);x1=t1;}
{fv=a==INT64_MIN;a=mag(a);fz=fe=a;}

{int t1=lim(a);{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;y1=t1;}
{u32 t1=r1;int t2=X[aty(t1)];r1=(r1+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;y0=t2;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.m0=m0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;m0=S.m0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_c7f_1(State& S){
i64 a=S.a;i64 b=S.b;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 m0=S.m0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{a=((i64)y0<<32);}
{fv=a==INT64_MIN;a=mag(a);fz=fe=a;}

{int t1=lim(a);{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;y0=t1;}
{u32 t1=r0;int t2=X[aty(t1)];r0=(r0-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;x1=t2;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x1=x1;S.y0=y0;S.y1=y1;S.r1=r1;S.m1=m1;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x1=S.x1;y0=S.y0;y1=S.y1;r1=S.r1;m1=S.m1;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_c85_1(State& S){
i64 a=S.a;i64 b=S.b;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r1=S.r1;u32 m1=S.m1;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{int t1=lim(a);a=((i64)y1<<32);x1=t1;}
{fv=a==INT64_MIN;a=mag(a);fz=fe=a;}

{int t1=lim(a);{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;y1=t1;}
{int t1=X[aty(r1)];fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;y0=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_c8b_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{fz=fe=b;fv=0;}
if(fz!=0)goto Lc9c;
Lc8d:;{x0=-7792594;}
{int t1=x0;S.over[6]=t1&0xffffff;}
{int t1=x0;S.over[19]=t1&0xffffff;}
{x0=-6059776;}
{int t1=x0;S.over[14]=t1&0xffffff;}
{x0=4382954;}
{int t1=x0;S.over[17]=t1&0xffffff;}
SPILL;return;
Lc9c:;{fz=fe=a;fv=0;}
if(fz==0)goto Lc8d;
{SPILL;f_c8d_2(S);FILL;}
{x0=855277;}
{int t1=x0;S.over[6]=t1&0xffffff;}
{int t1=x0;S.over[19]=t1&0xffffff;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.x0=x0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL x0=S.x0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_c8d_2(State& S){
int x0=S.x0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{x0=-7792594;}
{int t1=x0;S.over[6]=t1&0xffffff;}
{int t1=x0;S.over[19]=t1&0xffffff;}
{x0=-6059776;}
{int t1=x0;S.over[14]=t1&0xffffff;}
{x0=4382954;}
{int t1=x0;S.over[17]=t1&0xffffff;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_c9c_2(State& S){
i64 a=S.a;int x0=S.x0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto Lc9c;
Lc8d:;{x0=-7792594;}
{int t1=x0;S.over[6]=t1&0xffffff;}
{int t1=x0;S.over[19]=t1&0xffffff;}
{x0=-6059776;}
{int t1=x0;S.over[14]=t1&0xffffff;}
{x0=4382954;}
{int t1=x0;S.over[17]=t1&0xffffff;}
SPILL;return;
Lc9c:;{fz=fe=a;fv=0;}
if(fz==0)goto Lc8d;
{SPILL;f_c8d_2(S);FILL;}
{x0=855277;}
{int t1=x0;S.over[6]=t1&0xffffff;}
{int t1=x0;S.over[19]=t1&0xffffff;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_ca6_2(State& S){
i64 a=S.a;int x0=S.x0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto Lca6;
Lc8d:;{x0=-7792594;}
{int t1=x0;S.over[6]=t1&0xffffff;}
{int t1=x0;S.over[19]=t1&0xffffff;}
{x0=-6059776;}
{int t1=x0;S.over[14]=t1&0xffffff;}
{x0=4382954;}
{int t1=x0;S.over[17]=t1&0xffffff;}
SPILL;return;
Lca6:;{fz=fe=a;fv=0;}
if(fz==0)goto Lc8d;
{SPILL;f_c8d_2(S);FILL;}
{x0=855280;}
{int t1=x0;S.over[6]=t1&0xffffff;}
{int t1=x0;S.over[19]=t1&0xffffff;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_cb0_2(State& S){
i64 a=S.a;int x0=S.x0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto Lcb0;
Lc8d:;{x0=-7792594;}
{int t1=x0;S.over[6]=t1&0xffffff;}
{int t1=x0;S.over[19]=t1&0xffffff;}
{x0=-6059776;}
{int t1=x0;S.over[14]=t1&0xffffff;}
{x0=4382954;}
{int t1=x0;S.over[17]=t1&0xffffff;}
SPILL;return;
Lcb0:;{fz=fe=a;fv=0;}
if(fz==0)goto Lc8d;
{SPILL;f_c8d_2(S);FILL;}
{x0=-7792640;}
{int t1=x0;S.over[19]=t1&0xffffff;}
{int t1=x0;S.over[6]=t1&0xffffff;}
{x0=855291;}
{int t1=x0;S.over[14]=t1&0xffffff;}
{x0=789759;}
{int t1=x0;S.over[17]=t1&0xffffff;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_cc2_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto Lcc2;
Lc8d:;{x0=-7792594;}
{int t1=x0;S.over[6]=t1&0xffffff;}
{int t1=x0;S.over[19]=t1&0xffffff;}
{x0=-6059776;}
{int t1=x0;S.over[14]=t1&0xffffff;}
{x0=4382954;}
{int t1=x0;S.over[17]=t1&0xffffff;}
SPILL;return;
Lcc2:;{{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;b=(i64)(239232)<<32;}
goto Lce0;
Lce0:;{int t1=lim(a);X[0x2ce1c]=t1;}
{int t1=lim(b);X[0x2ce1d]=t1;}
if(fz==0)goto Lc8d;
{SPILL;f_c8d_2(S);FILL;}
{x0=855284;}
{int t1=x0;S.over[6]=t1&0xffffff;}
{int t1=x0;S.over[19]=t1&0xffffff;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.n2=n2;S.m0=m0;S.m2=m2;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;n2=S.n2;m0=S.m0;m2=S.m2;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_cc5_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 n2=S.n2;u32 m0=S.m0;u32 m2=S.m2;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto Lcc5;
Lc8d:;{x0=-7792594;}
{int t1=x0;S.over[6]=t1&0xffffff;}
{int t1=x0;S.over[19]=t1&0xffffff;}
{x0=-6059776;}
{int t1=x0;S.over[14]=t1&0xffffff;}
{x0=4382954;}
{int t1=x0;S.over[17]=t1&0xffffff;}
SPILL;return;
Lcc5:;{{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{u32 t1=r4;{u32&r=t1;r=(r+0xe)&0xffffff;}int t2=X[aty(t1)];r2=(t2)&0xffffff;}
{int v=sx(r2);fc=v>>20&1;r2=(sx(v&~0x100000))&0xffffff;}
if(!fc)goto Lcce;
{int t1=sx(r1);X[0x8e2]=t1;}
{int t1=sx(r1);Y[0x8e2]=t1;}
Lcce:;{int v=sx(r2);fc=v>>21&1;r2=(sx(v&~0x200000))&0xffffff;}
if(!fc)goto Lcd4;
{int t1=sx(r1);X[0x8e3]=t1;}
{int t1=sx(r1);Y[0x8e3]=t1;}
Lcd4:;{int v=sx(r2);fc=v>>22&1;r2=(sx(v&~0x400000))&0xffffff;}
if(!fc)goto Lcdd;
{n2=(128)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x5)&0xffffff;}int t2=X[aty(t1)];b=(i64)(t2)<<32;}
{fz=fe=b;fv=0;}
{u32 t1=r2;{u32&r=t1;r=(r+n2)&0xffffff;}r5=((int)t1)&0xffffff;}
if((fz!=0&&(fz<0)==fv)){r2=r5;}

Lcdd:;{int t1=sx(r2);b=(i64)(t1)<<32;}
{{u64 q=((i64)2816<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{int t1=lim(a);X[0x2ce1c]=t1;}
{int t1=lim(b);X[0x2ce1d]=t1;}
if(fz==0)goto Lc8d;
{SPILL;f_c8d_2(S);FILL;}
{x0=855284;}
{int t1=x0;S.over[6]=t1&0xffffff;}
{int t1=x0;S.over[19]=t1&0xffffff;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.y0=y0;S.y1=y1;S.r0=r0;S.r4=r4;S.m0=m0;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;y0=S.y0;y1=S.y1;r0=S.r0;r4=S.r4;m0=S.m0;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_ced_1(State& S){
i64 a=S.a;i64 b=S.b;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r4=S.r4;u32 m0=S.m0;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;y0=4194304;}
{int t1=lim(a);u32 t2=r0;int t3=y1;r0=(r0+1)&0xffffff;{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;X[tox(t2)]=t1;X[toy(r4)]=t3;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.y0=y0;S.y1=y1;S.r0=r0;S.r4=r4;S.m0=m0;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;y0=S.y0;y1=S.y1;r0=S.r0;r4=S.r4;m0=S.m0;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_cf0_1(State& S){
i64 a=S.a;i64 b=S.b;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r4=S.r4;u32 m0=S.m0;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{fv=b==INT64_MIN;b=mag(b);fz=fe=b;y0=4194304;}
{{u64 q=((i64)y0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{int t1=lim(a);u32 t2=r0;int t3=y1;r0=(r0+1)&0xffffff;{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;X[tox(t2)]=t1;X[toy(r4)]=t3;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.y1=y1;S.r0=r0;S.r4=r4;S.r6=r6;S.n6=n6;S.m0=m0;S.m4=m4;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;y1=S.y1;r0=S.r0;r4=S.r4;r6=S.r6;n6=S.n6;m0=S.m0;m4=S.m4;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_cf4_1(State& S){
i64 a=S.a;i64 b=S.b;int y1=S.y1;u32 r0=S.r0;u32 r4=S.r4;u32 r6=S.r6;u32 n6=S.n6;u32 m0=S.m0;u32 m4=S.m4;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{int t1=X[0x2ce1d];n6=(t1)&0xffffff;}
{int t1=lim(a);u32 t2=r0;int t3=y1;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;X[toy(r4)]=t3;}

{u32 t1=r6;{u32&r=t1;r=modu(r,sx(n6),0x7f);}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{n6=(2)&0xffffff;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.y1=y1;S.r0=r0;S.r4=r4;S.r6=r6;S.n6=n6;S.m0=m0;S.m4=m4;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;y1=S.y1;r0=S.r0;r4=S.r4;r6=S.r6;n6=S.n6;m0=S.m0;m4=S.m4;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_cf4_2(State& S){
i64 a=S.a;i64 b=S.b;int y1=S.y1;u32 r0=S.r0;u32 r4=S.r4;u32 r6=S.r6;u32 n6=S.n6;u32 m0=S.m0;u32 m4=S.m4;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{int t1=X[0x2ce1d];n6=(t1)&0xffffff;}
{int t1=lim(a);u32 t2=r0;int t3=y1;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;X[toy(r4)]=t3;}

{u32 t1=r6;{u32&r=t1;r=agu(r,sx(n6),m6);}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{n6=(2)&0xffffff;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.r1=r1;S.r4=r4;S.n1=n1;S.m1=m1;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;r1=S.r1;r4=S.r4;n1=S.n1;m1=S.m1;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_cfb_1(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;u32 r1=S.r1;u32 r4=S.r4;u32 n1=S.n1;u32 m1=S.m1;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{u32 t1=r1;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r4;r1=(r1+n1)&0xffffff;r4=(r4-1)&0xffffff;x0=t2;X[toy(t4)]=t3;}
{r4=(r4-1)&0xffffff;}
{int t1=lim(a);u32 t2=r4;r4=(r4+1)&0xffffff;X[tox(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r6=r6;S.n0=n0;S.n1=n1;S.n2=n2;S.n4=n4;S.n5=n5;S.n6=n6;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r6=S.r6;n0=S.n0;n1=S.n1;n2=S.n2;n4=S.n4;n5=S.n5;n6=S.n6;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_cff_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r6=S.r6;u32 n0=S.n0;u32 n1=S.n1;u32 n2=S.n2;u32 n4=S.n4;u32 n5=S.n5;u32 n6=S.n6;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc29de3=0;
goto Lcff;
La90:;{u32 t1=r4;int t2=X[atx(t1)];r4=(r4-1)&0xffffff;a=((i64)x1<<32);x1=t2;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);r4=(r4+1)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t2)<<32;y1=t3;}
if((fe>>55)!=(fe>>63)){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
switch(S.over[5]){case 0xeda99:goto L1000a93;case 0xedaeb:goto L2000a93;default:SPILL;S.trap(0xa93,S.over[5]);return;}
La94:;{int t1=lim(a);u32 t2=r0;int t3=y1;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;X[toy(r4)]=t3;}
{int t1=X[atx(r0)],t2=X[aty(r0)];b=(i64)(t1)<<32;a=(i64)(t2)<<32;}
{r1=(r1-1)&0xffffff;}
{r5=(r5-n5)&0xffffff;}
goto Laa7;
La99:;switch(S.over[6]){case 0xd0ced:goto L1000a99;case 0xd0cf0:goto L2000a99;case 0xd0cf4:goto L3000a99;case 0x891800:goto L4000a99;case 0x89182e:goto L5000a99;default:SPILL;S.trap(0xa99,S.over[6]);return;}
La9a:;{u32 t1=r1;int t2=X[atx(t1)];int t3=X[aty(r5)];r1=(r1+n1)&0xffffff;x0=t2;y0=t3;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(b);r5=(r5+1)&0xffffff;b=((i64)y0<<32);x1=t2;y0=t3;}
{u32 t1=r5;int t2=X[aty(t1)];r5=(r5+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;y0=t2;}
{u32 t1=r1;int t2=X[aty(t1)];r1=(r1-1)&0xffffff;{u64 q=((i64)x1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;a=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)],t3=X[aty(t1)];r5=(r5-1)&0xffffff;{u64 q=((i64)x1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x1=t2;x0=t3;}
switch(S.over[7]){case 0x0:goto L1000a9f;case 0xfdbd7:goto L2000a9f;default:SPILL;S.trap(0xa9f,S.over[7]);return;}
Laa0:;{int t1=sx(b>>32);b=((i64)x0<<32);y1=t1;}
{u32 t1=r5;int t2=X[atx(t1)];r5=(r5-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;b=rnd(b,0);fz=fe=b;y0=t2;}
if(fz==0){a=((i64)y0<<32);}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1-n1)&0xffffff;{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t2;}
{int t1=X[aty(r0)];fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;b=(i64)(t1)<<32;}
{int t1=y1;u32 t2=r5;r5=(r5-n5)&0xffffff;X[toy(t2)]=t1;}
Laa7:;switch(S.over[8]){case 0xc0b32:goto L1000aa7;case 0x4b5014:goto L2000aa7;default:SPILL;S.trap(0xaa7,S.over[8]);return;}
Laa8:;switch(S.over[9]){case 0xc0b46:goto L1000aa8;case 0xe09800:goto L2000aa8;default:SPILL;S.trap(0xaa8,S.over[9]);return;}
Laa9:;{int t1=lim(a);u32 t2=r0;int t3=X[aty(t2)];r0=(r0-n0)&0xffffff;{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x1=t1;y0=t3;}
Laaa:;switch(S.over[10]){case 0xc0b21:goto L1000aaa;case 0x4dd0aa:goto L2000aaa;default:SPILL;S.trap(0xaaa,S.over[10]);return;}
Laab:;{u32 t1=r0;int t2=X[atx(t1)],t3=X[aty(t1)];r0=(r0+1)&0xffffff;a=((i64)x1<<32);y1=t2;y0=t3;}
{int t1=lim(b);int t2=lim(b);u32 t3=r0;r0=(r0-1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)y1*x1<<9),&a);fz=fe=a;x0=t1;X[toy(t3)]=t2;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r4=(r4-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;b=(i64)(t2)<<32;y1=t4;}
{int t1=x1;u32 t2=r0;u32 t3=r4;int t4=X[aty(t3)];r0=(r0-1)&0xffffff;r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;X[tox(t2)]=t1;y0=t4;}
if((fe>>55)!=(fe>>63)){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
Lab0:;switch(S.over[11]){case 0x18a300:goto L1000ab0;case 0xbac300:goto L2000ab0;default:SPILL;S.trap(0xab0,S.over[11]);return;}
Lab1:;switch(S.over[12]){case 0x0:goto L1000ab1;case 0x4e5e00:goto L2000ab1;default:SPILL;S.trap(0xab1,S.over[12]);return;}
Lab2:;{r4=(r4+n4)&0xffffff;}
{int t1=X[aty(r4)];y0=t1;}
{int t1=y0;u32 t2=r0;{u32&r=t2;r=(r+0xc)&0xffffff;}X[toy(t2)]=t1;}
{int t1=Y[0x904];x0=t1;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0xe)&0xffffff;}X[tox(t2)]=t1;}
{int t1=Y[0x907];x0=t1;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0xe)&0xffffff;}X[toy(t2)]=t1;}
{int t1=X[0x2ce2d];a=(i64)(t1)<<32;}
{x0=2;}
{int t1=X[0x3];{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;r0=(t1)&0xffffff;}
if(fz==0)goto L29dc7;
SPILL;return;
Laeb:;switch(S.over[19]){case 0xd0ced:goto L1000aeb;case 0xd0cf0:goto L2000aeb;case 0xd0cf4:goto L3000aeb;case 0x891800:goto L4000aeb;case 0x89182e:goto L5000aeb;default:SPILL;S.trap(0xaeb,S.over[19]);return;}
Laec:;{u32 t1=r1;int t2=X[atx(t1)];int t3=X[aty(r5)];r1=(r1+n1)&0xffffff;x0=t2;y1=t3;}
{u32 t1=r1;int t2=X[atx(t1)];int t3=lim(b);r1=(r1-1)&0xffffff;b=((i64)y1<<32);a=(i64)(t2)<<32;y0=t3;}
{u32 t1=r1;int t2=X[atx(t1)],t3=X[aty(t1)];r1=(r1+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x1=t2;x0=t3;}
{int t1=X[atx(r5)];fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;y1=t1;}
{{i64 s=a;int n=5;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{u32 t1=r1;int t2=X[aty(t1)];r1=(r1-n1)&0xffffff;{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;y0=t2;}
{int t1=lim(a);{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r2=(t1)&0xffffff;}
switch(S.over[20]){case 0x0:goto L1000af3;case 0xfdbeb:goto L2000af3;default:SPILL;S.trap(0xaf3,S.over[20]);return;}
Laf4:;{int t1=sx(b>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;X[toy(r5)]=t1;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2+1)&0xffffff;{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;x0=t2;}

{int t1=sx(a>>8);a=((i64)x0<<32);y1=t1;}
{int t1=X[atx(r2)];fv=__builtin_sub_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;x0=t1;}
{r1=(r1-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;}
{u32 t1=r5;int t2=X[aty(t1)];r5=(r5-n5)&0xffffff;x0=t2;}
{int t1=lim(a);a=((i64)x1*x0<<9);fv=0;fz=fe=a;x0=t1;}
{int t1=X[aty(r0)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;b=(i64)(t1)<<32;}
goto Laa7;
Lb21:;{r0=(r0-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;}
{r0=(r0-1)&0xffffff;}
{int t1=lim(b);{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;y0=t1;}
{int t1=X[atx(r0)],t2=X[aty(r0)];{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;x1=t1;x0=t2;}
{int t1=y0;u32 t2=r0;r0=(r0-1)&0xffffff;{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;X[toy(t2)]=t1;}
{int t1=X[atx(r0)],t2=X[aty(r0)];{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;y1=t1;y0=t2;}
{int t1=x1;X[toy(r0)]=t1;}
{int t1=y0;u32 t2=r0;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r0;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;}
{fv=__builtin_add_overflow(b,((i64)y1*524288<<9),&b);fz=fe=b;}
{fv=__builtin_add_overflow(b,((i64)y0*2097152<<9),&b);fz=fe=b;}
{fv=__builtin_add_overflow(b,((i64)x1*524288<<9),&b);fz=fe=b;}
{fv=__builtin_add_overflow(b,((i64)x1*2097152<<9),&b);fz=fe=b;}
{fv=__builtin_add_overflow(b,((i64)x0*2097152<<9),&b);fz=fe=b;}
{r0=(r0+1)&0xffffff;}
{u32 t1=r0;int t2=X[aty(t1)];r0=(r0-1)&0xffffff;x1=t2;}
goto Laab;
Lb32:;{u32 t1=r0;int t2=lim(b),t3=lim(a);r0=(r0-1)&0xffffff;{u64 q=b;fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;X[tox(t1)]=t2;X[toy(t1)]=t3;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0-n0)&0xffffff;x0=t2;}
{r0=(r0+1)&0xffffff;}
{int t1=lim(a);u32 t2=r0;int t3=X[aty(t2)];r0=(r0+1)&0xffffff;a=b;x1=t1;y0=t3;}
{int t1=X[atx(r0)],t2=X[aty(r0)];fv=__builtin_add_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;y1=t1;y0=t2;}
{u32 t1=r4;int t2=X[aty(t1)];r4=(r4-1)&0xffffff;b=(i64)(t2)<<32;}
goto Lb3c;
Lb3c:;{u32 t1=r0;int t2=lim(b),t3=lim(a);r0=(r0-1)&0xffffff;{u64 q=((i64)y1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;X[tox(t1)]=t2;X[toy(t1)]=t3;}
{u32 t1=r0;int t2=y1,t3=y0;r0=(r0-1)&0xffffff;{u64 q=((i64)y0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;X[tox(t1)]=t2;X[toy(t1)]=t3;}
{int t1=lim(b);b=((i64)y1<<32);x1=t1;}
{int t1=X[atx(r0)];int t2=lim(a);a=((i64)y0<<32);x0=t1;y0=t2;}
{u32 t1=r4;int t2=X[aty(t1)];r4=(r4-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;y1=t2;}
{int t1=X[aty(r0)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;y0=t1;}
{int t1=lim(b);b=((i64)x0<<32);X[tox(r6)]=t1;}
{u32 t1=r4;int t2=X[aty(t1)];r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;y0=t2;}
if((fe>>55)!=(fe>>63)){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
goto Lab0;
Lb46:;{u32 t1=r0;int t2=X[atx(t1)];int t3=lim(a);r0=(r0+1)&0xffffff;x0=t2;y1=t3;}
{u32 t1=r4;int t2=X[aty(t1)];r4=(r4-n4)&0xffffff;fv=__builtin_add_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4-1)&0xffffff;x1=t2;}
{int t1=lim(b);u32 t2=r0;int t3=X[aty(t2)];r0=(r0-n0)&0xffffff;b=((i64)x1*y0<<9);fv=0;fz=fe=b;x0=t1;y1=t3;}
{int t1=X[aty(r4)];a=((i64)y0*x0<<9);fv=0;fz=fe=a;x1=t1;}
{{i64 s=a;int n=2;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+n4)&0xffffff;fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;y0=t2;}
{int t1=lim(a);{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;x0=t1;}
{fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x0=0;}
goto Laaa;
Lcff:;{r4=(r4-1)&0xffffff;}
{int t1=lim(a);u32 t2=r4;r4=(r4+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=X[atx(r0)],t2=X[aty(r0)];fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;x1=t1;x0=t2;}
goto La90;
L29dc7:;{int t1=X[0x2ce26];x0=t1;}
{int t1=X[0x2ce27];a=(i64)(t1)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;b=(i64)(8388607)<<32;}
if((fz<0)!=fv){a=((i64)x0<<32);}
{int t1=X[0x2f050];{u64 q=a;fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=t1;}
{a=((i64)x0<<32);}
{{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}

{int t1=lim(a);a=((i64)x0<<32);x1=t1;}
{{u64 q=b;fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=0;}
if((fz<0)!=fv){a=((i64)x0<<32);}

{int t1=lim(a);y1=t1;}
{u32 t1=r6;{u32&r=t1;r=agu(r,sx(0x1),m6);}r2=((int)t1)&0xffffff;}
{int t1=sx(n6);n2=(t1)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x29)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=X[aty(r6)];y0=t1;}
{a=((i64)y0<<32);}
{fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;}
{int t1=X[aty(r2)];fv=__builtin_add_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;x0=t1;}
{int t1=x0;b=(i64)(t1)<<32;}
{int t1=lim(a);u32 t2=r6;r6=agu(r6,sx(n6),m6);fv=__builtin_sub_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;X[toy(t2)]=t1;}
{int t1=X[aty(r6)];fv=__builtin_add_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;y0=t1;}
{a=((i64)y0<<32);}
lc29de3=63;if(!lc29de3)goto L29deb;
L29de5:;{int t1=lim(b);u32 t2=r2;r2=(r2+n2)&0xffffff;fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;X[toy(t2)]=t1;}
{int t1=X[aty(r2)];fv=__builtin_add_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;x0=t1;}
{int t1=x0;b=(i64)(t1)<<32;}
{int t1=lim(a);u32 t2=r6;r6=agu(r6,sx(n6),m6);fv=__builtin_sub_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;X[toy(t2)]=t1;}
{int t1=X[aty(r6)];fv=__builtin_add_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;y0=t1;}
{a=((i64)y0<<32);} E29de3:if(--lc29de3>0)goto L29de5;
L29deb:;{int t1=lim(b);u32 t2=r2;r2=(r2+n2)&0xffffff;X[toy(t2)]=t1;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x29)&0xffffff;}X[tox(t2)]=t1;}
SPILL;return;
L1000a93:;if((fe>>55)!=(fe>>63))goto La99; goto La94;
L1000a99:;{SPILL;f_ced_1(S);FILL;} goto La9a;
L1000a9f:; goto Laa0;
L1000aa7:;goto Lb32;
L1000aa8:;goto Lb46;
L1000aaa:;goto Lb21;
L1000ab0:;{int t1=X[atx(r3)];int t2=lim(a);a=(i64)(t1)<<32;y0=t2;} goto Lab1;
L1000ab1:; goto Lab2;
L1000aeb:;{SPILL;f_ced_1(S);FILL;} goto Laec;
L1000af3:; goto Laf4;
L2000a93:;if((fe>>55)!=(fe>>63))goto Laeb; goto La94;
L2000a99:;{SPILL;f_cf0_1(S);FILL;} goto La9a;
L2000a9f:;if((fe>>55)!=(fe>>63)){SPILL;f_bd7_1(S);FILL;} goto Laa0;
L2000aa7:;{u32 t1=r0;int t2=lim(b),t3=lim(a);r0=(r0-1)&0xffffff;{u64 q=b;fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;X[tox(t1)]=t2;X[toy(t1)]=t3;} goto Laa8;
L2000aa8:;{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r4=(r4-1)&0xffffff;x0=t2;y0=t4;} goto Laa9;
L2000aaa:;{u32 t1=r0;int t2=X[aty(t1)];r0=(r0-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;x1=t2;} goto Laab;
L2000ab0:;{int t1=X[atx(r3)];int t2=lim(a);u32 t3=r6;r6=agu(r6,sx(1),m6);a=(i64)(t1)<<32;X[toy(t3)]=t2;} goto Lab1;
L2000ab1:;{int t1=y0;u32 t2=r6;r6=agu(r6,sx(1),m6);X[toy(t2)]=t1;} goto Lab2;
L2000aeb:;{SPILL;f_cf0_1(S);FILL;} goto Laec;
L2000af3:;if((fe>>55)!=(fe>>63)){SPILL;f_beb_1(S);FILL;} goto Laf4;
L3000a99:;{SPILL;f_cf4_2(S);FILL;} goto La9a;
L3000aeb:;{SPILL;f_cf4_2(S);FILL;} goto Laec;
L4000a99:;{int t1=lim(a);u32 t2=r0;int t3=y1;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;X[toy(r4)]=t3;} goto La9a;
L4000aeb:;{int t1=lim(a);u32 t2=r0;int t3=y1;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;X[toy(r4)]=t3;} goto Laec;
L5000a99:;{int t1=lim(a);u32 t2=r0;int t3=y1;r0=(r0+1)&0xffffff;fv=b==INT64_MIN;b=mag(b);fz=fe=b;X[tox(t2)]=t1;X[toy(r4)]=t3;} goto La9a;
L5000aeb:;{int t1=lim(a);u32 t2=r0;int t3=y1;r0=(r0+1)&0xffffff;fv=b==INT64_MIN;b=mag(b);fz=fe=b;X[tox(t2)]=t1;X[toy(r4)]=t3;} goto Laec;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r6=r6;S.n0=n0;S.n1=n1;S.n2=n2;S.n4=n4;S.n5=n5;S.n6=n6;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r6=S.r6;n0=S.n0;n1=S.n1;n2=S.n2;n4=S.n4;n5=S.n5;n6=S.n6;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_d03_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r6=S.r6;u32 n0=S.n0;u32 n1=S.n1;u32 n2=S.n2;u32 n4=S.n4;u32 n5=S.n5;u32 n6=S.n6;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc29de3=0;
goto Ld03;
La90:;{u32 t1=r4;int t2=X[atx(t1)];r4=(r4-1)&0xffffff;a=((i64)x1<<32);x1=t2;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);r4=(r4+1)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t2)<<32;y1=t3;}
if((fe>>55)!=(fe>>63)){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
switch(S.over[5]){case 0xeda99:goto L1000a93;case 0xedaeb:goto L2000a93;default:SPILL;S.trap(0xa93,S.over[5]);return;}
La94:;{int t1=lim(a);u32 t2=r0;int t3=y1;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;X[toy(r4)]=t3;}
{int t1=X[atx(r0)],t2=X[aty(r0)];b=(i64)(t1)<<32;a=(i64)(t2)<<32;}
{r1=(r1-1)&0xffffff;}
{r5=(r5-n5)&0xffffff;}
goto Laa7;
La99:;switch(S.over[6]){case 0xd0ced:goto L1000a99;case 0xd0cf0:goto L2000a99;case 0xd0cf4:goto L3000a99;case 0x891800:goto L4000a99;case 0x89182e:goto L5000a99;default:SPILL;S.trap(0xa99,S.over[6]);return;}
La9a:;{u32 t1=r1;int t2=X[atx(t1)];int t3=X[aty(r5)];r1=(r1+n1)&0xffffff;x0=t2;y0=t3;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(b);r5=(r5+1)&0xffffff;b=((i64)y0<<32);x1=t2;y0=t3;}
{u32 t1=r5;int t2=X[aty(t1)];r5=(r5+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;y0=t2;}
{u32 t1=r1;int t2=X[aty(t1)];r1=(r1-1)&0xffffff;{u64 q=((i64)x1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;a=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)],t3=X[aty(t1)];r5=(r5-1)&0xffffff;{u64 q=((i64)x1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x1=t2;x0=t3;}
switch(S.over[7]){case 0x0:goto L1000a9f;case 0xfdbd7:goto L2000a9f;default:SPILL;S.trap(0xa9f,S.over[7]);return;}
Laa0:;{int t1=sx(b>>32);b=((i64)x0<<32);y1=t1;}
{u32 t1=r5;int t2=X[atx(t1)];r5=(r5-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;b=rnd(b,0);fz=fe=b;y0=t2;}
if(fz==0){a=((i64)y0<<32);}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1-n1)&0xffffff;{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t2;}
{int t1=X[aty(r0)];fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;b=(i64)(t1)<<32;}
{int t1=y1;u32 t2=r5;r5=(r5-n5)&0xffffff;X[toy(t2)]=t1;}
Laa7:;switch(S.over[8]){case 0xc0b32:goto L1000aa7;case 0x4b5014:goto L2000aa7;default:SPILL;S.trap(0xaa7,S.over[8]);return;}
Laa8:;switch(S.over[9]){case 0xc0b46:goto L1000aa8;case 0xe09800:goto L2000aa8;default:SPILL;S.trap(0xaa8,S.over[9]);return;}
Laa9:;{int t1=lim(a);u32 t2=r0;int t3=X[aty(t2)];r0=(r0-n0)&0xffffff;{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x1=t1;y0=t3;}
Laaa:;switch(S.over[10]){case 0xc0b21:goto L1000aaa;case 0x4dd0aa:goto L2000aaa;default:SPILL;S.trap(0xaaa,S.over[10]);return;}
Laab:;{u32 t1=r0;int t2=X[atx(t1)],t3=X[aty(t1)];r0=(r0+1)&0xffffff;a=((i64)x1<<32);y1=t2;y0=t3;}
{int t1=lim(b);int t2=lim(b);u32 t3=r0;r0=(r0-1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)y1*x1<<9),&a);fz=fe=a;x0=t1;X[toy(t3)]=t2;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r4=(r4-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;b=(i64)(t2)<<32;y1=t4;}
{int t1=x1;u32 t2=r0;u32 t3=r4;int t4=X[aty(t3)];r0=(r0-1)&0xffffff;r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;X[tox(t2)]=t1;y0=t4;}
if((fe>>55)!=(fe>>63)){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
Lab0:;switch(S.over[11]){case 0x18a300:goto L1000ab0;case 0xbac300:goto L2000ab0;default:SPILL;S.trap(0xab0,S.over[11]);return;}
Lab1:;switch(S.over[12]){case 0x0:goto L1000ab1;case 0x4e5e00:goto L2000ab1;default:SPILL;S.trap(0xab1,S.over[12]);return;}
Lab2:;{r4=(r4+n4)&0xffffff;}
{int t1=X[aty(r4)];y0=t1;}
{int t1=y0;u32 t2=r0;{u32&r=t2;r=(r+0xc)&0xffffff;}X[toy(t2)]=t1;}
{int t1=Y[0x904];x0=t1;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0xe)&0xffffff;}X[tox(t2)]=t1;}
{int t1=Y[0x907];x0=t1;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0xe)&0xffffff;}X[toy(t2)]=t1;}
{int t1=X[0x2ce2d];a=(i64)(t1)<<32;}
{x0=2;}
{int t1=X[0x3];{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;r0=(t1)&0xffffff;}
if(fz==0)goto L29dc7;
SPILL;return;
Laeb:;switch(S.over[19]){case 0xd0ced:goto L1000aeb;case 0xd0cf0:goto L2000aeb;case 0xd0cf4:goto L3000aeb;case 0x891800:goto L4000aeb;case 0x89182e:goto L5000aeb;default:SPILL;S.trap(0xaeb,S.over[19]);return;}
Laec:;{u32 t1=r1;int t2=X[atx(t1)];int t3=X[aty(r5)];r1=(r1+n1)&0xffffff;x0=t2;y1=t3;}
{u32 t1=r1;int t2=X[atx(t1)];int t3=lim(b);r1=(r1-1)&0xffffff;b=((i64)y1<<32);a=(i64)(t2)<<32;y0=t3;}
{u32 t1=r1;int t2=X[atx(t1)],t3=X[aty(t1)];r1=(r1+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x1=t2;x0=t3;}
{int t1=X[atx(r5)];fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;y1=t1;}
{{i64 s=a;int n=5;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{u32 t1=r1;int t2=X[aty(t1)];r1=(r1-n1)&0xffffff;{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;y0=t2;}
{int t1=lim(a);{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r2=(t1)&0xffffff;}
switch(S.over[20]){case 0x0:goto L1000af3;case 0xfdbeb:goto L2000af3;default:SPILL;S.trap(0xaf3,S.over[20]);return;}
Laf4:;{int t1=sx(b>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;X[toy(r5)]=t1;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2+1)&0xffffff;{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;x0=t2;}

{int t1=sx(a>>8);a=((i64)x0<<32);y1=t1;}
{int t1=X[atx(r2)];fv=__builtin_sub_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;x0=t1;}
{r1=(r1-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;}
{u32 t1=r5;int t2=X[aty(t1)];r5=(r5-n5)&0xffffff;x0=t2;}
{int t1=lim(a);a=((i64)x1*x0<<9);fv=0;fz=fe=a;x0=t1;}
{int t1=X[aty(r0)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;b=(i64)(t1)<<32;}
goto Laa7;
Lb21:;{r0=(r0-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;}
{r0=(r0-1)&0xffffff;}
{int t1=lim(b);{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;y0=t1;}
{int t1=X[atx(r0)],t2=X[aty(r0)];{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;x1=t1;x0=t2;}
{int t1=y0;u32 t2=r0;r0=(r0-1)&0xffffff;{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;X[toy(t2)]=t1;}
{int t1=X[atx(r0)],t2=X[aty(r0)];{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;y1=t1;y0=t2;}
{int t1=x1;X[toy(r0)]=t1;}
{int t1=y0;u32 t2=r0;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r0;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;}
{fv=__builtin_add_overflow(b,((i64)y1*524288<<9),&b);fz=fe=b;}
{fv=__builtin_add_overflow(b,((i64)y0*2097152<<9),&b);fz=fe=b;}
{fv=__builtin_add_overflow(b,((i64)x1*524288<<9),&b);fz=fe=b;}
{fv=__builtin_add_overflow(b,((i64)x1*2097152<<9),&b);fz=fe=b;}
{fv=__builtin_add_overflow(b,((i64)x0*2097152<<9),&b);fz=fe=b;}
{r0=(r0+1)&0xffffff;}
{u32 t1=r0;int t2=X[aty(t1)];r0=(r0-1)&0xffffff;x1=t2;}
goto Laab;
Lb32:;{u32 t1=r0;int t2=lim(b),t3=lim(a);r0=(r0-1)&0xffffff;{u64 q=b;fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;X[tox(t1)]=t2;X[toy(t1)]=t3;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0-n0)&0xffffff;x0=t2;}
{r0=(r0+1)&0xffffff;}
{int t1=lim(a);u32 t2=r0;int t3=X[aty(t2)];r0=(r0+1)&0xffffff;a=b;x1=t1;y0=t3;}
{int t1=X[atx(r0)],t2=X[aty(r0)];fv=__builtin_add_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;y1=t1;y0=t2;}
{u32 t1=r4;int t2=X[aty(t1)];r4=(r4-1)&0xffffff;b=(i64)(t2)<<32;}
goto Lb3c;
Lb3c:;{u32 t1=r0;int t2=lim(b),t3=lim(a);r0=(r0-1)&0xffffff;{u64 q=((i64)y1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;X[tox(t1)]=t2;X[toy(t1)]=t3;}
{u32 t1=r0;int t2=y1,t3=y0;r0=(r0-1)&0xffffff;{u64 q=((i64)y0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;X[tox(t1)]=t2;X[toy(t1)]=t3;}
{int t1=lim(b);b=((i64)y1<<32);x1=t1;}
{int t1=X[atx(r0)];int t2=lim(a);a=((i64)y0<<32);x0=t1;y0=t2;}
{u32 t1=r4;int t2=X[aty(t1)];r4=(r4-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;y1=t2;}
{int t1=X[aty(r0)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;y0=t1;}
{int t1=lim(b);b=((i64)x0<<32);X[tox(r6)]=t1;}
{u32 t1=r4;int t2=X[aty(t1)];r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;y0=t2;}
if((fe>>55)!=(fe>>63)){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
goto Lab0;
Lb46:;{u32 t1=r0;int t2=X[atx(t1)];int t3=lim(a);r0=(r0+1)&0xffffff;x0=t2;y1=t3;}
{u32 t1=r4;int t2=X[aty(t1)];r4=(r4-n4)&0xffffff;fv=__builtin_add_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4-1)&0xffffff;x1=t2;}
{int t1=lim(b);u32 t2=r0;int t3=X[aty(t2)];r0=(r0-n0)&0xffffff;b=((i64)x1*y0<<9);fv=0;fz=fe=b;x0=t1;y1=t3;}
{int t1=X[aty(r4)];a=((i64)y0*x0<<9);fv=0;fz=fe=a;x1=t1;}
{{i64 s=a;int n=2;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+n4)&0xffffff;fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;y0=t2;}
{int t1=lim(a);{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;x0=t1;}
{fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x0=0;}
goto Laaa;
Lcff:;{r4=(r4-1)&0xffffff;}
{int t1=lim(a);u32 t2=r4;r4=(r4+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=X[atx(r0)],t2=X[aty(r0)];fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;x1=t1;x0=t2;}
goto La90;
Ld03:;{int t1=lim(a);u32 t2=r0;int t3=y1;r0=(r0+1)&0xffffff;fv=b==INT64_MIN;b=mag(b);fz=fe=b;X[tox(t2)]=t1;X[toy(r4)]=t3;}
{SPILL;f_ced_1(S);FILL;}
{SPILL;f_cf0_1(S);FILL;}
{int t1=lim(a);u32 t2=r0;int t3=y1;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;X[toy(r4)]=t3;}
{SPILL;f_cf4_2(S);FILL;}
{SPILL;f_cfb_1(S);FILL;}
{u32 t1=r1;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r4;r1=(r1+n1)&0xffffff;r4=(r4-1)&0xffffff;x0=t2;X[toy(t4)]=t3;}
goto Lcff;
L29dc7:;{int t1=X[0x2ce26];x0=t1;}
{int t1=X[0x2ce27];a=(i64)(t1)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;b=(i64)(8388607)<<32;}
if((fz<0)!=fv){a=((i64)x0<<32);}
{int t1=X[0x2f050];{u64 q=a;fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=t1;}
{a=((i64)x0<<32);}
{{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}

{int t1=lim(a);a=((i64)x0<<32);x1=t1;}
{{u64 q=b;fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=0;}
if((fz<0)!=fv){a=((i64)x0<<32);}

{int t1=lim(a);y1=t1;}
{u32 t1=r6;{u32&r=t1;r=agu(r,sx(0x1),m6);}r2=((int)t1)&0xffffff;}
{int t1=sx(n6);n2=(t1)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x29)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=X[aty(r6)];y0=t1;}
{a=((i64)y0<<32);}
{fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;}
{int t1=X[aty(r2)];fv=__builtin_add_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;x0=t1;}
{int t1=x0;b=(i64)(t1)<<32;}
{int t1=lim(a);u32 t2=r6;r6=agu(r6,sx(n6),m6);fv=__builtin_sub_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;X[toy(t2)]=t1;}
{int t1=X[aty(r6)];fv=__builtin_add_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;y0=t1;}
{a=((i64)y0<<32);}
lc29de3=63;if(!lc29de3)goto L29deb;
L29de5:;{int t1=lim(b);u32 t2=r2;r2=(r2+n2)&0xffffff;fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;X[toy(t2)]=t1;}
{int t1=X[aty(r2)];fv=__builtin_add_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;x0=t1;}
{int t1=x0;b=(i64)(t1)<<32;}
{int t1=lim(a);u32 t2=r6;r6=agu(r6,sx(n6),m6);fv=__builtin_sub_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;X[toy(t2)]=t1;}
{int t1=X[aty(r6)];fv=__builtin_add_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;y0=t1;}
{a=((i64)y0<<32);} E29de3:if(--lc29de3>0)goto L29de5;
L29deb:;{int t1=lim(b);u32 t2=r2;r2=(r2+n2)&0xffffff;X[toy(t2)]=t1;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x29)&0xffffff;}X[tox(t2)]=t1;}
SPILL;return;
L1000a93:;if((fe>>55)!=(fe>>63))goto La99; goto La94;
L1000a99:;{SPILL;f_ced_1(S);FILL;} goto La9a;
L1000a9f:; goto Laa0;
L1000aa7:;goto Lb32;
L1000aa8:;goto Lb46;
L1000aaa:;goto Lb21;
L1000ab0:;{int t1=X[atx(r3)];int t2=lim(a);a=(i64)(t1)<<32;y0=t2;} goto Lab1;
L1000ab1:; goto Lab2;
L1000aeb:;{SPILL;f_ced_1(S);FILL;} goto Laec;
L1000af3:; goto Laf4;
L2000a93:;if((fe>>55)!=(fe>>63))goto Laeb; goto La94;
L2000a99:;{SPILL;f_cf0_1(S);FILL;} goto La9a;
L2000a9f:;if((fe>>55)!=(fe>>63)){SPILL;f_bd7_1(S);FILL;} goto Laa0;
L2000aa7:;{u32 t1=r0;int t2=lim(b),t3=lim(a);r0=(r0-1)&0xffffff;{u64 q=b;fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;X[tox(t1)]=t2;X[toy(t1)]=t3;} goto Laa8;
L2000aa8:;{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r4=(r4-1)&0xffffff;x0=t2;y0=t4;} goto Laa9;
L2000aaa:;{u32 t1=r0;int t2=X[aty(t1)];r0=(r0-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;x1=t2;} goto Laab;
L2000ab0:;{int t1=X[atx(r3)];int t2=lim(a);u32 t3=r6;r6=agu(r6,sx(1),m6);a=(i64)(t1)<<32;X[toy(t3)]=t2;} goto Lab1;
L2000ab1:;{int t1=y0;u32 t2=r6;r6=agu(r6,sx(1),m6);X[toy(t2)]=t1;} goto Lab2;
L2000aeb:;{SPILL;f_cf0_1(S);FILL;} goto Laec;
L2000af3:;if((fe>>55)!=(fe>>63)){SPILL;f_beb_1(S);FILL;} goto Laf4;
L3000a99:;{SPILL;f_cf4_2(S);FILL;} goto La9a;
L3000aeb:;{SPILL;f_cf4_2(S);FILL;} goto Laec;
L4000a99:;{int t1=lim(a);u32 t2=r0;int t3=y1;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;X[toy(r4)]=t3;} goto La9a;
L4000aeb:;{int t1=lim(a);u32 t2=r0;int t3=y1;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;X[toy(r4)]=t3;} goto Laec;
L5000a99:;{int t1=lim(a);u32 t2=r0;int t3=y1;r0=(r0+1)&0xffffff;fv=b==INT64_MIN;b=mag(b);fz=fe=b;X[tox(t2)]=t1;X[toy(r4)]=t3;} goto La9a;
L5000aeb:;{int t1=lim(a);u32 t2=r0;int t3=y1;r0=(r0+1)&0xffffff;fv=b==INT64_MIN;b=mag(b);fz=fe=b;X[tox(t2)]=t1;X[toy(r4)]=t3;} goto Laec;
}
#undef SPILL
#undef FILL
#define SPILL S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.r0=r0;S.m0=m0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;r0=S.r0;m0=S.m0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_d0b_2(State& S){
i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;u32 r0=S.r0;u32 m0=S.m0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{int t1=X[atx(r0)],t2=X[aty(r0)];fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;x1=t1;x0=t2;}
{x0=789318;}
{int t1=x0;S.over[9]=t1&0xffffff;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.x0=x0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL x0=S.x0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_d0c_1(State& S){
int x0=S.x0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{x0=789318;}
{int t1=x0;S.over[9]=t1&0xffffff;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.x0=x0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL x0=S.x0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_d11_1(State& S){
int x0=S.x0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{x0=-2058240;}
{int t1=x0;S.over[9]=t1&0xffffff;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r2=r2;S.r3=r3;S.r4=r4;S.r6=r6;S.n0=n0;S.n2=n2;S.n4=n4;S.n6=n6;S.m0=m0;S.m2=m2;S.m3=m3;S.m4=m4;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r2=S.r2;r3=S.r3;r4=S.r4;r6=S.r6;n0=S.n0;n2=S.n2;n4=S.n4;n6=S.n6;m0=S.m0;m2=S.m2;m3=S.m3;m4=S.m4;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_d16_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r6=S.r6;u32 n0=S.n0;u32 n2=S.n2;u32 n4=S.n4;u32 n6=S.n6;u32 m0=S.m0;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc29de3=0;
goto Ld16;
Laaa:;switch(S.over[10]){case 0xc0b21:goto L1000aaa;case 0x4dd0aa:goto L2000aaa;default:SPILL;S.trap(0xaaa,S.over[10]);return;}
Laab:;{u32 t1=r0;int t2=X[atx(t1)],t3=X[aty(t1)];r0=(r0+1)&0xffffff;a=((i64)x1<<32);y1=t2;y0=t3;}
{int t1=lim(b);int t2=lim(b);u32 t3=r0;r0=(r0-1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)y1*x1<<9),&a);fz=fe=a;x0=t1;X[toy(t3)]=t2;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r4=(r4-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;b=(i64)(t2)<<32;y1=t4;}
{int t1=x1;u32 t2=r0;u32 t3=r4;int t4=X[aty(t3)];r0=(r0-1)&0xffffff;r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;X[tox(t2)]=t1;y0=t4;}
if((fe>>55)!=(fe>>63)){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
switch(S.over[11]){case 0x18a300:goto L1000ab0;case 0xbac300:goto L2000ab0;default:SPILL;S.trap(0xab0,S.over[11]);return;}
Lab1:;switch(S.over[12]){case 0x0:goto L1000ab1;case 0x4e5e00:goto L2000ab1;default:SPILL;S.trap(0xab1,S.over[12]);return;}
Lab2:;{r4=(r4+n4)&0xffffff;}
{int t1=X[aty(r4)];y0=t1;}
{int t1=y0;u32 t2=r0;{u32&r=t2;r=(r+0xc)&0xffffff;}X[toy(t2)]=t1;}
{int t1=Y[0x904];x0=t1;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0xe)&0xffffff;}X[tox(t2)]=t1;}
{int t1=Y[0x907];x0=t1;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0xe)&0xffffff;}X[toy(t2)]=t1;}
{int t1=X[0x2ce2d];a=(i64)(t1)<<32;}
{x0=2;}
{int t1=X[0x3];{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;r0=(t1)&0xffffff;}
if(fz==0)goto L29dc7;
SPILL;return;
Lb21:;{r0=(r0-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;}
{r0=(r0-1)&0xffffff;}
{int t1=lim(b);{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;y0=t1;}
{int t1=X[atx(r0)],t2=X[aty(r0)];{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;x1=t1;x0=t2;}
{int t1=y0;u32 t2=r0;r0=(r0-1)&0xffffff;{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;X[toy(t2)]=t1;}
{int t1=X[atx(r0)],t2=X[aty(r0)];{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;y1=t1;y0=t2;}
{int t1=x1;X[toy(r0)]=t1;}
{int t1=y0;u32 t2=r0;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r0;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;}
{fv=__builtin_add_overflow(b,((i64)y1*524288<<9),&b);fz=fe=b;}
{fv=__builtin_add_overflow(b,((i64)y0*2097152<<9),&b);fz=fe=b;}
{fv=__builtin_add_overflow(b,((i64)x1*524288<<9),&b);fz=fe=b;}
{fv=__builtin_add_overflow(b,((i64)x1*2097152<<9),&b);fz=fe=b;}
{fv=__builtin_add_overflow(b,((i64)x0*2097152<<9),&b);fz=fe=b;}
{r0=(r0+1)&0xffffff;}
{u32 t1=r0;int t2=X[aty(t1)];r0=(r0-1)&0xffffff;x1=t2;}
goto Laab;
Lb46:;{u32 t1=r0;int t2=X[atx(t1)];int t3=lim(a);r0=(r0+1)&0xffffff;x0=t2;y1=t3;}
{u32 t1=r4;int t2=X[aty(t1)];r4=(r4-n4)&0xffffff;fv=__builtin_add_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4-1)&0xffffff;x1=t2;}
{int t1=lim(b);u32 t2=r0;int t3=X[aty(t2)];r0=(r0-n0)&0xffffff;b=((i64)x1*y0<<9);fv=0;fz=fe=b;x0=t1;y1=t3;}
{int t1=X[aty(r4)];a=((i64)y0*x0<<9);fv=0;fz=fe=a;x1=t1;}
{{i64 s=a;int n=2;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+n4)&0xffffff;fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;y0=t2;}
{int t1=lim(a);{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;x0=t1;}
{fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x0=0;}
goto Laaa;
Ld16:;goto Lb46;
L29dc7:;{int t1=X[0x2ce26];x0=t1;}
{int t1=X[0x2ce27];a=(i64)(t1)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;b=(i64)(8388607)<<32;}
if((fz<0)!=fv){a=((i64)x0<<32);}
{int t1=X[0x2f050];{u64 q=a;fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=t1;}
{a=((i64)x0<<32);}
{{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}

{int t1=lim(a);a=((i64)x0<<32);x1=t1;}
{{u64 q=b;fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=0;}
if((fz<0)!=fv){a=((i64)x0<<32);}

{int t1=lim(a);y1=t1;}
{u32 t1=r6;{u32&r=t1;r=agu(r,sx(0x1),m6);}r2=((int)t1)&0xffffff;}
{int t1=sx(n6);n2=(t1)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x29)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=X[aty(r6)];y0=t1;}
{a=((i64)y0<<32);}
{fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;}
{int t1=X[aty(r2)];fv=__builtin_add_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;x0=t1;}
{int t1=x0;b=(i64)(t1)<<32;}
{int t1=lim(a);u32 t2=r6;r6=agu(r6,sx(n6),m6);fv=__builtin_sub_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;X[toy(t2)]=t1;}
{int t1=X[aty(r6)];fv=__builtin_add_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;y0=t1;}
{a=((i64)y0<<32);}
lc29de3=63;if(!lc29de3)goto L29deb;
L29de5:;{int t1=lim(b);u32 t2=r2;r2=(r2+n2)&0xffffff;fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;X[toy(t2)]=t1;}
{int t1=X[aty(r2)];fv=__builtin_add_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;x0=t1;}
{int t1=x0;b=(i64)(t1)<<32;}
{int t1=lim(a);u32 t2=r6;r6=agu(r6,sx(n6),m6);fv=__builtin_sub_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;X[toy(t2)]=t1;}
{int t1=X[aty(r6)];fv=__builtin_add_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;y0=t1;}
{a=((i64)y0<<32);} E29de3:if(--lc29de3>0)goto L29de5;
L29deb:;{int t1=lim(b);u32 t2=r2;r2=(r2+n2)&0xffffff;X[toy(t2)]=t1;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x29)&0xffffff;}X[tox(t2)]=t1;}
SPILL;return;
L1000aaa:;goto Lb21;
L1000ab0:;{int t1=X[atx(r3)];int t2=lim(a);a=(i64)(t1)<<32;y0=t2;} goto Lab1;
L1000ab1:; goto Lab2;
L2000aaa:;{u32 t1=r0;int t2=X[aty(t1)];r0=(r0-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;x1=t2;} goto Laab;
L2000ab0:;{int t1=X[atx(r3)];int t2=lim(a);u32 t3=r6;r6=agu(r6,sx(1),m6);a=(i64)(t1)<<32;X[toy(t3)]=t2;} goto Lab1;
L2000ab1:;{int t1=y0;u32 t2=r6;r6=agu(r6,sx(1),m6);X[toy(t2)]=t1;} goto Lab2;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.x1=x1;S.y0=y0;S.r0=r0;S.r1=r1;S.r4=r4;S.r5=r5;S.m0=m0;S.m1=m1;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;x1=S.x1;y0=S.y0;r0=S.r0;r1=S.r1;r4=S.r4;r5=S.r5;m0=S.m0;m1=S.m1;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_d17_2(State& S){
i64 a=S.a;int x0=S.x0;int x1=S.x1;int y0=S.y0;u32 r0=S.r0;u32 r1=S.r1;u32 r4=S.r4;u32 r5=S.r5;u32 m0=S.m0;u32 m1=S.m1;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r4=(r4-1)&0xffffff;x0=t2;y0=t4;}
{r1=(r1+1)&0xffffff;}
{r5=(r5-1)&0xffffff;}
{SPILL;f_2a03c_1(S);FILL;}
{int t1=X[0x2ce31];a=(i64)(t1)<<32;}
{x0=1048576;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x0=0;}
if((fz!=0&&(fz<0)==fv))goto Ld23;
{int t1=x0;S.over[28]=t1&0xffffff;X[0x29ff0]=t1;}
Ld23:;{r5=(r5+1)&0xffffff;}
{u32 t1=r5;int t2=X[aty(t1)];r5=(r5+1)&0xffffff;y0=t2;}
{u32 t1=r1;int t2=X[aty(t1)];r1=(r1-1)&0xffffff;a=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)],t3=X[aty(t1)];r5=(r5-1)&0xffffff;x1=t2;x0=t3;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.x1=x1;S.y0=y0;S.r1=r1;S.r5=r5;S.m1=m1;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;x1=S.x1;y0=S.y0;r1=S.r1;r5=S.r5;m1=S.m1;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_d18_1(State& S){
i64 a=S.a;int x0=S.x0;int x1=S.x1;int y0=S.y0;u32 r1=S.r1;u32 r5=S.r5;u32 m1=S.m1;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{r1=(r1+1)&0xffffff;}
{r5=(r5-1)&0xffffff;}
{SPILL;f_2a03c_1(S);FILL;}
{int t1=X[0x2ce31];a=(i64)(t1)<<32;}
{x0=1048576;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x0=0;}
if((fz!=0&&(fz<0)==fv))goto Ld23;
{int t1=x0;S.over[28]=t1&0xffffff;X[0x29ff0]=t1;}
Ld23:;{r5=(r5+1)&0xffffff;}
{u32 t1=r5;int t2=X[aty(t1)];r5=(r5+1)&0xffffff;y0=t2;}
{u32 t1=r1;int t2=X[aty(t1)];r1=(r1-1)&0xffffff;a=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)],t3=X[aty(t1)];r5=(r5-1)&0xffffff;x1=t2;x0=t3;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.y0=y0;S.y1=y1;S.r1=r1;S.r2=r2;S.r5=r5;S.m1=m1;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;y0=S.y0;y1=S.y1;r1=S.r1;r2=S.r2;r5=S.r5;m1=S.m1;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_d28_1(State& S){
i64 a=S.a;int x0=S.x0;int y0=S.y0;int y1=S.y1;u32 r1=S.r1;u32 r2=S.r2;u32 r5=S.r5;u32 m1=S.m1;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{SPILL;f_2a03c_1(S);FILL;}
{x0=0;}
{int t1=x0;S.over[29]=t1&0xffffff;X[0x2a013]=t1;}
{u32 t1=r1;int t2=X[atx(t1)];int t3=X[aty(r5)];r1=(r1-1)&0xffffff;a=(i64)(t2)<<32;y1=t3;}
{u32 t1=r1;int t2=X[aty(t1)];r1=(r1+1)&0xffffff;y0=t2;}
{fv=__builtin_add_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;}
{{i64 s=a;int n=5;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}

{int t1=lim(a);r2=(t1)&0xffffff;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y1=y1;S.r0=r0;S.r2=r2;S.m0=m0;S.m2=m2;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y1=S.y1;r0=S.r0;r2=S.r2;m0=S.m0;m2=S.m2;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_d34_1(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y1=S.y1;u32 r0=S.r0;u32 r2=S.r2;u32 m0=S.m0;u32 m2=S.m2;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lcd3c=0;
goto Ld34;
L128:;SPILL;return;
Ld34:;{u32 t1=r0;{u32&r=t1;r=(r+0x1a)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{fz=fe=a;fv=0;r2=(2816)&0xffffff;}
if(fz==0)goto L128;
if((fz<0)!=fv){SPILL;f_2a1bc_1(S);FILL;}
{u32 t1=r0;{u32&r=t1;r=(r+0x19)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=lim(a);b=((i64)x0<<32);y1=t1;}
lcd3c=128;if(!lcd3c)goto Ld42;
Ld3e:;{int t1=X[aty(r2)];fv=__builtin_sub_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;a=(i64)(t1)<<32;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{int t1=lim(b);x0=t1;}
{int t1=lim(a);u32 t2=r2;r2=(r2+1)&0xffffff;X[toy(t2)]=t1;} Ed3c:if(--lcd3c>0)goto Ld3e;
Ld42:;{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x19)&0xffffff;}X[tox(t2)]=t1;}
{a=((i64)x0<<32);x1=256;}
{{u64 q=mag(((i64)x1<<32)),p=mag(a);fc=q>p;fz=fe=(i64)(p-q);}fv=0;x0=0;}
if((fz!=0&&(fz<0)==fv))goto L128;
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x1a)&0xffffff;}X[toy(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y1=y1;S.r0=r0;S.r2=r2;S.m0=m0;S.m2=m2;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y1=S.y1;r0=S.r0;r2=S.r2;m0=S.m0;m2=S.m2;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_d3a_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y1=S.y1;u32 r0=S.r0;u32 r2=S.r2;u32 m0=S.m0;u32 m2=S.m2;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lcd3c=0;
goto Ld3a;
L128:;SPILL;return;
Ld3a:;{u32 t1=r0;{u32&r=t1;r=(r+0x19)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=lim(a);b=((i64)x0<<32);y1=t1;}
lcd3c=128;if(!lcd3c)goto Ld42;
Ld3e:;{int t1=X[aty(r2)];fv=__builtin_sub_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;a=(i64)(t1)<<32;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{int t1=lim(b);x0=t1;}
{int t1=lim(a);u32 t2=r2;r2=(r2+1)&0xffffff;X[toy(t2)]=t1;} Ed3c:if(--lcd3c>0)goto Ld3e;
Ld42:;{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x19)&0xffffff;}X[tox(t2)]=t1;}
{a=((i64)x0<<32);x1=256;}
{{u64 q=mag(((i64)x1<<32)),p=mag(a);fc=q>p;fz=fe=(i64)(p-q);}fv=0;x0=0;}
if((fz!=0&&(fz<0)==fv))goto L128;
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x1a)&0xffffff;}X[toy(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.x0=x0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL x0=S.x0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_d49_1(State& S){
int x0=S.x0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{x0=0;}
{int t1=x0;X[0x2daf0]=t1;}
{int t1=x0;X[0x2daf1]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r4=r4;S.r6=r6;S.n6=n6;S.m0=m0;S.m1=m1;S.m4=m4;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r4=S.r4;r6=S.r6;n6=S.n6;m0=S.m0;m1=S.m1;m4=S.m4;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_d4f_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r4=S.r4;u32 r6=S.r6;u32 n6=S.n6;u32 m0=S.m0;u32 m1=S.m1;u32 m4=S.m4;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc2a717=0;int lc2a6fd=0;
goto Ld4f;
L128:;SPILL;return;
Ld4f:;{u32 t1=r1;{u32&r=t1;r=(r+0x29)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{fz=fe=b;fv=0;x1=4194304;}
if(fz!=0)goto L2a6d3;
SPILL;return;
L2a6d3:;{int t1=Y[0xa];a=(i64)(t1)<<32;}
{u32 t1=r4;{u32&r=t1;r=(r-0x2a)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{bool c=(x0>>17&1)==0;if(c)goto L2a6dc;}
{int t1=X[0x815];b=(i64)(t1)<<32;}
{{u64 q=((i64)169351<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)x1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
L2a6dc:;{{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{u32 t1=r1;{u32&r=t1;r=(r+0x29)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{int t1=lim(a);y0=t1;}
{fz=fe=b;fv=0;a=(i64)(8388607)<<32;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)y0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
if((fz<0)==fv){i64 z=fz,e=fe;int v=fv,c=fc;a=((i64)y0<<32); fz=z;fe=e;fv=v;fc=c;}

{int t1=lim(a);y0=t1;}
{fv=b==INT64_MIN;b=mag(b);fz=fe=b;a=(i64)(8388607)<<32;}
{{u64 q=b;fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{int t1=lim(b);x0=t1;}
{int t1=lim(a);a=((i64)y0*x0<<9);fv=0;fz=fe=a;y1=t1;}
{SPILL;f_2d2_2(S);FILL;}
{{u64 q=((i64)y1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=4194304;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r0;{u32&r=t1;r=(r+0x29)&0xffffff;}int t2=X[atx(t1)];x1=t2;}
{int t1=lim(a);{u64 q=((i64)x1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;Y[0xd]=t1;}
{int t1=X[0x2cac5];y1=t1;}
{int t1=lim(a);x0=t1;}
{a=((i64)x0*y1<<9);fv=0;fz=fe=a;}

{int t1=lim(a);b=((i64)x1<<32);x1=t1;}
{{u64 q=((i64)x1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}

{int t1=lim(b);u32 t2=r6;int t3=X[aty(t2)];r6=agu(r6,sx(1),m6);x0=t1;y1=t3;}
{a=((i64)x0*y1<<9);fv=0;fz=fe=a;}
{int t1=X[0x2cac3];y0=t1;}
lc2a6fd=y0&0xffffff;if(!lc2a6fd)goto L2a701;
L2a6ff:;{int t1=lim(b);u32 t2=r6;int t3=X[aty(t2)];r6=agu(r6,-sx(1),m6);{u64 q=((i64)x1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x0=t1;y1=t3;}
{int t1=lim(a);u32 t2=r6;r6=agu(r6,sx(n6),m6);a=((i64)x0*y1<<9);fv=0;fz=fe=a;X[toy(t2)]=t1;} E2a6fd:if(--lc2a6fd>0)goto L2a6ff;
L2a701:;{int t1=lim(b);u32 t2=r0;{u32&r=t2;r=(r+0x29)&0xffffff;}X[tox(t2)]=t1;}
{r6=agu(r6,-sx(1),m6);}
{int t1=lim(a);u32 t2=r6;r6=agu(r6,sx(1),m6);X[toy(t2)]=t1;}
{u32 t1=r1;{u32&r=t1;r=(r+0x26)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{{u64 q=((i64)173706<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if(fz!=0)goto L128;
{int t1=Y[0xd];a=(i64)(t1)<<32;}
{u32 t1=r0;{u32&r=t1;r=(r+0x2a)&0xffffff;}int t2=X[atx(t1)];y1=t2;}
{int t1=X[0x2cac5];{u64 q=((i64)y1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x1=t1;}

{int t1=lim(a);y0=t1;}
{a=((i64)x1*y0<<9);fv=0;fz=fe=a;}

{int t1=lim(a);b=((i64)y1<<32);y1=t1;}
{{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}

{u32 t1=r6;int t2=X[atx(t1)];int t3=lim(b);r6=agu(r6,sx(1),m6);x1=t2;y0=t3;}
{a=((i64)x1*y0<<9);fv=0;fz=fe=a;}
{int t1=X[0x2cac3];y0=t1;}
lc2a717=y0&0xffffff;if(!lc2a717)goto L2a71b;
L2a719:;{u32 t1=r6;int t2=X[atx(t1)];int t3=lim(b);r6=agu(r6,-sx(1),m6);{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x1=t2;y0=t3;}
{int t1=lim(a);u32 t2=r6;r6=agu(r6,sx(n6),m6);a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;} E2a717:if(--lc2a717>0)goto L2a719;
L2a71b:;{int t1=lim(b);u32 t2=r0;{u32&r=t2;r=(r+0x2a)&0xffffff;}X[tox(t2)]=t1;}
{r6=agu(r6,-sx(1),m6);}
{int t1=lim(a);u32 t2=r6;r6=agu(r6,sx(1),m6);X[tox(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_d53_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.n0=n0;S.n1=n1;S.n2=n2;S.n5=n5;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;n0=S.n0;n1=S.n1;n2=S.n2;n5=S.n5;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_d54_1(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 n0=S.n0;u32 n1=S.n1;u32 n2=S.n2;u32 n5=S.n5;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc29018=0;int lc29108=0;int lc29172=0;int lc29181=0;
goto Ld54;
L128:;SPILL;return;
Ld54:;{u32 t1=r1;{u32&r=t1;r=(r+0x54)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{fz=fe=a;fv=0;n1=(94)&0xffffff;}
if(fz==0)goto L128;
goto L2b7d6;
L28eeb:;{int t1=X[0x2ce5f];a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;}
if(fz!=0){SPILL;f_2a117_1(S);FILL;}
{u32 t1=r1;{u32&r=t1;r=(r+0x70)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{{u64 q=((i64)196608<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if(fz==0){SPILL;f_2c480_1(S);FILL;}
{u32 t1=r4;{u32&r=t1;r=(r-0x3d)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)327680<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0){SPILL;f_29113_1(S);FILL;}
{u32 t1=r1;{u32&r=t1;r=(r+0x52)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)131072<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0){SPILL;f_29113_1(S);FILL;}
{u32 t1=r1;{u32&r=t1;r=(r-0x13)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{fz=fe=a;fv=0;}
if(fz!=0)goto L28fed;
{u32 t1=r4;{u32&r=t1;r=(r-0x6)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{int t1=x0;u32 t2=r1;{u32&r=t2;r=(r-0x6)&0xffffff;}X[tox(t2)]=t1;}
{int t1=y1,t2=y0;X[0x4]=t1;Y[0x4]=t2;}
{int t1=sx(r1);X[0x2]=t1;}
{int t1=sx(r4);Y[0x2]=t1;}
{u32 t1=r4;{u32&r=t1;r=(r-0x3e)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{x0=65536;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{{i64 s=a;int n=17;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{int t1=lim(a);X[0x2cc21]=t1;}
{int t1=lim(b);b=0;fz=fe=0;fv=0;x0=t1;}
{set0(b,8388607);}
fc=0;
for(int q=24;q>0;q--){{{int o=b<0;int c=o!=(x0<0);u64 q=((u64)b<<1)|((u64)fc<<8);u64 v=(u64)(i64)x0<<32;fv=((i64)q<0)!=o;b=(i64)(c?q+v:q-v);fc=b>=0;}}}
{{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;x0=0;}
{int t1=x0;X[0x2cc22]=t1;}
{int t1=sx(b>>8);X[0x2cc23]=t1;}
{int v=sx(a>>32);fc=v>>16&1;}
if(!fc)goto L28f28;
{x0=65536;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}

{int t1=lim(a);X[0x2cc21]=t1;}
{SPILL;f_28f3a_1(S);FILL;}
{int t1=X[0x4],t2=Y[0x4];y1=t1;y0=t2;}
{int t1=X[0x2];r1=(t1)&0xffffff;}
{int t1=Y[0x2];r4=(t1)&0xffffff;}
L28f28:;{int t1=X[0x2cc21];a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;x0=131072;}
if(fz==0)goto L128;
{int t1=X[0x2cc22];{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;b=(i64)(t1)<<32;}
{int t1=X[0x2cc23];x0=t1;}
{{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{int t1=lim(a);X[0x2cc21]=t1;}
{int t1=lim(b);X[0x2cc22]=t1;}
{SPILL;f_28f45_1(S);FILL;}
{int t1=X[0x4],t2=Y[0x4];y1=t1;y0=t2;}
{int t1=X[0x2];r1=(t1)&0xffffff;}
{int t1=Y[0x2];r4=(t1)&0xffffff;}
goto L28f28;
L28f3a:;{SPILL;f_28f68_1(S);FILL;}
{x0=0;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x5)&0xffffff;}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x5)&0xffffff;}X[toy(t2)]=t1;}
{SPILL;f_282ad(S);FILL;}
{int t1=lim(a);u32 t2=r0;{u32&r=t2;r=(r+0x6)&0xffffff;}X[toy(t2)]=t1;}
{SPILL;f_284af_1(S);FILL;}
goto L29161;
L28f45:;{SPILL;f_28f68_1(S);FILL;}
{int t1=sx(r0);X[0xd]=t1;}
{SPILL;f_28f68_1(S);FILL;}
{int t1=X[0xd];r5=(t1)&0xffffff;}
{int t1=X[0x2cc22];a=(i64)(t1)<<32;}
{int t1=sx(r5);u32 t2=r0;{u32&r=t2;r=(r+0x5)&0xffffff;}X[tox(t2)]=t1;}
{int t1=lim(a);fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a;b=(i64)(t1)<<32;}
{int t1=sx(r0);u32 t2=r5;{u32&r=t2;r=(r+0x5)&0xffffff;}X[tox(t2)]=t1;}
{int t1=lim(a);u32 t2=r0;{u32&r=t2;r=(r+0x5)&0xffffff;}X[toy(t2)]=t1;}
{int t1=lim(b);u32 t2=r5;{u32&r=t2;r=(r+0x5)&0xffffff;}X[toy(t2)]=t1;}
{SPILL;f_282ad(S);FILL;}
{int t1=lim(a);u32 t2=r0;{u32&r=t2;r=(r+0x6)&0xffffff;}X[toy(t2)]=t1;}
{int t1=lim(a);u32 t2=r5;{u32&r=t2;r=(r+0x6)&0xffffff;}X[toy(t2)]=t1;}
{SPILL;f_2849f_1(S);FILL;}
goto L29161;
L28fed:;{u32 t1=r4;{u32&r=t1;r=(r-0x12)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{fz=fe=a;fv=0;x0=-8388608;}
{int t1=x0;X[0x2cc22]=t1;}
if(fz!=0)goto L28f45;
goto L28f3a;
L29004:;{u32 t1=r1;{u32&r=t1;r=(r-0x3d)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{int t1=X[0x2cc19];fz=fe=a;fv=0;x0=t1;}
if(fz==0)goto L28eeb;
{int t1=lim(a);X[0x2cc21]=t1;}
{int t1=x0;X[0x2cc23]=t1;}
{u32 t1=r4;{u32&r=t1;r=(r-0x3e)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=65536;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
if(fz!=0)goto L29045;
L29011:;{r0=(22)&0xffffff;}
{n0=(45)&0xffffff;}
{int t1=sx(r1);x0=t1;}
{int t1=X[0x2cc23];x1=t1;}
{int t1=X[0x2cc1a];a=(i64)(t1)<<32;}
lc29018=lim(a)&0xffffff;if(!lc29018)goto L29023;
L2901a:;{u32 t1=r0;{u32&r=t1;r=(r+0x1)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0)goto L29022;
{u32 t1=r0;{u32&r=t1;r=(r+0x2)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz!=0&&(fz<0)==fv))goto L29022;
lc29018=1;
goto L29024;
L29022:;{r0=(r0+n0)&0xffffff;} E29018:if(--lc29018>0)goto L2901a;
L29023:;goto L29045;
L29024:;{u32 t1=r4;{u32&r=t1;r=(r-0x3d)&0xffffff;}int t2=X[aty(t1)];b=(i64)(t2)<<32;}
{{u64 q=((i64)196608<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
{a=(i64)(-65536)<<32;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r0;{u32&r=t1;r=(r+0x3)&0xffffff;}int t2=X[aty(t1)];b=(i64)(t2)<<32;}
{{u64 q=((i64)131072<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if(fz==0)goto L29045;
{{u64 q=((i64)-131072<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if(fz==0){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=lim(b);X[0x2cc1d]=t1;}
{int t1=lim(a);X[0x2cc1c]=t1;}
if((fz<0)!=fv)goto L29045;
{int t1=y0;fz=fe=a;fv=0;b=(i64)(t1)<<32;}
{u32 t1=r0;{u32&r=t1;r=(r+0x4)&0xffffff;}int t2=X[atx(t1)];y0=t2;}
if((fz<0)!=fv){b=((i64)y0<<32);}

{int t1=lim(b);y0=t1;}
if((fz<0)!=fv)goto L2904b;
{u32 t1=r0;{u32&r=t1;r=(r+0x7)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{{u64 q=((i64)4194304<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz<0)==fv)goto L2904b;
{u32 t1=r1;{u32&r=t1;r=(r-0x38)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{{u64 q=((i64)1048576<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz==0||(fz<0)!=fv))goto L2904b;
L29045:;{int t1=y1,t2=y0;X[0x4]=t1;Y[0x4]=t2;}
{SPILL;f_291d2_1(S);FILL;}
{int t1=X[0x4],t2=Y[0x4];y1=t1;y0=t2;}
goto L28eeb;
L2904b:;{u32 t1=r0;{u32&r=t1;r=(r+0x5)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{int t1=X[0x2cc21];b=(i64)(t1)<<32;}
{fz=fe=a;fv=0;x0=65536;}
if(fz!=0){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}

{int t1=lim(b);X[0x2cc21]=t1;}
{SPILL;f_2905f_1(S);FILL;}
{u32 t1=r0;{u32&r=t1;r=(r+0x5)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}

{int t1=lim(a);fz=fe=a;fv=0;r0=(t1)&0xffffff;}
if(fz==0)goto L2905a;
{SPILL;f_2905f_1(S);FILL;}
L2905a:;{int t1=X[0x2cc21];b=(i64)(t1)<<32;}
{fz=fe=b;fv=0;}
if(fz!=0)goto L29011;
SPILL;return;
L29101:;{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r-0x3e)&0xffffff;}X[tox(t2)]=t1;}
{int t1=sx(r1);fz=fe=a;fv=0;x0=t1;}
if(fz!=0)goto L128;
{r0=(22)&0xffffff;}
{n0=(45)&0xffffff;}
{int t1=X[0x2cc1a];a=(i64)(t1)<<32;}
lc29108=lim(a)&0xffffff;if(!lc29108)goto L29112;
L2910a:;{u32 t1=r0;{u32&r=t1;r=(r+0x1)&0xffffff;}int t2=X[aty(t1)];b=(i64)(t2)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if(fz!=0)goto L29111;
{u32 t1=r0;{u32&r=t1;r=(r+0x3)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{fz=fe=a;fv=0;a=(i64)(-65536)<<32;}
if(fz!=0)goto L29111;
{int t1=lim(a);u32 t2=r0;{u32&r=t2;r=(r+0x3)&0xffffff;}X[toy(t2)]=t1;}
L29111:;{r0=(r0+n0)&0xffffff;} E29108:if(--lc29108>0)goto L2910a;
L29112:;SPILL;return;
L29161:;{int t1=X[0x2f052];b=(i64)(t1)<<32;}
{int t1=X[0x2caf0];a=(i64)(t1)<<32;}
{{u64 q=b;fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz==0||(fz<0)!=fv))goto L2916d;
{int t1=X[0x2f054];a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;}
if(fz!=0)goto L2916d;
{SPILL;f_2920a_1(S);FILL;}
goto L29161;
L2916d:;{r0=(22)&0xffffff;}
{n0=(45)&0xffffff;}
{y1=-196608;}
{int t1=X[0x2cc1a];a=(i64)(t1)<<32;}
lc29172=lim(a)&0xffffff;if(!lc29172)goto L2917a;
L29174:;{u32 t1=r0;{u32&r=t1;r=(r+0x3)&0xffffff;}int t2=X[aty(t1)];b=(i64)(t2)<<32;}
{{u64 q=((i64)y1<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if(fz!=0)goto L29179;
lc29172=1;
goto L2917b;
L29179:;{r0=(r0+n0)&0xffffff;} E29172:if(--lc29172>0)goto L29174;
L2917a:;SPILL;return;
L2917b:;{r2=(22)&0xffffff;}
{n2=(45)&0xffffff;}
{y1=2289;}
{int t1=X[0x2cc1a];a=(i64)(t1)<<32;}
lc29181=lim(a)&0xffffff;if(!lc29181)goto L2918a;
L29183:;{u32 t1=r2;{u32&r=t1;r=(r+0x8)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{{u64 q=((i64)y1<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if(fz!=0)goto L29189;
lc29181=1;
goto L2918b;
L29189:;{r2=(r2+n2)&0xffffff;} E29181:if(--lc29181>0)goto L29183;
L2918a:;SPILL;return;
L2918b:;{x1=2288;}
{int t1=x1;u32 t2=r0;{u32&r=t2;r=(r+0x8)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r2;{u32&r=t1;r=(r+0x3)&0xffffff;}int t2=X[atx(t1)];y1=t2;}
{int t1=y1;u32 t2=r0;{u32&r=t2;r=(r+0x3)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r2;{u32&r=t1;r=(r+0x2)&0xffffff;}int t2=X[aty(t1)];y0=t2;}
{int t1=y0;u32 t2=r0;{u32&r=t2;r=(r+0x2)&0xffffff;}X[toy(t2)]=t1;}
{u32 t1=r2;{u32&r=t1;r=(r+0x1)&0xffffff;}int t2=X[aty(t1)];r5=(t2)&0xffffff;}
{int t1=sx(r5);u32 t2=r0;{u32&r=t2;r=(r+0x1)&0xffffff;}X[toy(t2)]=t1;}
{u32 t1=r2;{u32&r=t1;r=(r+0x2)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x2)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r2;{u32&r=t1;r=(r+0x6)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x6)&0xffffff;}X[toy(t2)]=t1;}
{x0=131072;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x3)&0xffffff;}X[toy(t2)]=t1;}
{u32 t1=r2;{u32&r=t1;r=(r+0x6)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x6)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r2;{u32&r=t1;r=(r+0x5)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{u32 t1=r2;{u32&r=t1;r=(r+0x5)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{int t1=lim(a);u32 t2=r0;{u32&r=t2;r=(r+0x5)&0xffffff;}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x5)&0xffffff;}X[toy(t2)]=t1;}
{int t1=lim(a);fz=fe=a;fv=0;r5=(t1)&0xffffff;}
if(fz==0)goto L291a7;
{int t1=sx(r0);u32 t2=r5;{u32&r=t2;r=(r+0x5)&0xffffff;}X[tox(t2)]=t1;}
L291a7:;{x0=-262144;}
{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r+0x3)&0xffffff;}X[toy(t2)]=t1;}
{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r+0x1)&0xffffff;}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r+0x1)&0xffffff;}X[toy(t2)]=t1;}
{x0=2295;}
{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r+0x8)&0xffffff;}X[tox(t2)]=t1;}
{x0=0;}
{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r+0x5)&0xffffff;}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r+0x5)&0xffffff;}X[toy(t2)]=t1;}
{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r+0x2)&0xffffff;}X[toy(t2)]=t1;}
{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r+0x6)&0xffffff;}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r+0x2)&0xffffff;}X[tox(t2)]=t1;}
{int t1=sx(r2);r0=(t1)&0xffffff;}
{SPILL;f_29317_1(S);FILL;}
goto L29161;
L2b7d6:;{u32 t1=r1;{u32&r=t1;r=(r+n1)&0xffffff;}r5=((int)t1)&0xffffff;}
{int t1=sx(r5);X[0x2df90]=t1;}
{u32 t1=r1;{u32&r=t1;r=(r+0x5c)&0xffffff;}int t2=X[atx(t1)];y1=t2;}
{int v=y1;fc=v>>0&1;y1=sx(v&~0x1);}
if(fc){SPILL;f_2baa7_1(S);FILL;}
{int t1=Y[0x1];r4=(t1)&0xffffff;}
{int t1=X[0x1];r1=(t1)&0xffffff;}
{int t1=X[0x2df90];a=0;fz=fe=0;fv=0;b=(i64)(t1)<<32;}
{u32 t1=r4;{u32&r=t1;r=(r+0x56)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if(fz==0)goto L29101;
{u32 t1=r1;{u32&r=t1;r=(r+0x58)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{fz=fe=b;fv=0;x0=1;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;fv=b==INT64_MIN;b=(i64)(0-(u64)b);fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
if((fz!=0&&(fz<0)==fv)){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=x0;u32 t2=r1;{u32&r=t2;r=(r-0x40)&0xffffff;}X[tox(t2)]=t1;}
{int t1=lim(b);u32 t2=r1;{u32&r=t2;r=(r+0x58)&0xffffff;}X[tox(t2)]=t1;}
{int t1=lim(b);X[0x2df91]=t1;}
{fz=fe=b;fv=0;}
if(fz!=0){SPILL;f_2b882_1(S);FILL;}
{int t1=X[0x8ec];b=(i64)(t1)<<32;}
{fz=fe=b;fv=0;}
if(fz!=0){SPILL;f_2b882_1(S);FILL;}
{int t1=X[0x8e9];b=(i64)(t1)<<32;}
{fz=fe=b;fv=0;}
if(fz==0)goto L128;
{u32 t1=r1;{u32&r=t1;r=(r+0x59)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{u32 t1=r4;{u32&r=t1;r=(r+0x5a)&0xffffff;}int t2=X[aty(t1)];b=(i64)(t2)<<32;}
{{u64 q=((i64)1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{u32 t1=r1;{u32&r=t1;r=(r+0x5a)&0xffffff;}int t2=X[atx(t1)];r5=(t2)&0xffffff;}
{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r+0x59)&0xffffff;}X[tox(t2)]=t1;}
{int t1=lim(b);u32 t2=r4;{u32&r=t2;r=(r+0x5a)&0xffffff;}X[toy(t2)]=t1;}
if((fz!=0&&(fz<0)==fv))goto L128;
L2b809:;{u32 t1=r5;int t2=X[atx(t1)];r5=(r5+1)&0xffffff;a=(i64)(t2)<<32;}
{x0=-65536;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
{u32 t1=r4;{u32&r=t1;r=(r+0x5b)&0xffffff;}int t2=X[aty(t1)];r2=(t2)&0xffffff;}
if(fz==0){r5=r2;}
if(fz==0){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
if(fz==0)goto L2b809;
{int t1=lim(a);X[0x2df92]=t1;}
{fz=fe=a;fv=0;x0=65535;}
if((fz!=0&&(fz<0)==fv)){i64 z=fz,e=fe;int v=fv,c=fc;set1(a,(int)(a>>32)&(x0));fz=sx(a>>32);fv=0; fz=z;fe=e;fv=v;fc=c;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;fv=a==INT64_MIN;a=mag(a);fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
{int t1=sx(r5);u32 t2=r1;{u32&r=t2;r=(r+0x5a)&0xffffff;}X[tox(t2)]=t1;}
{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r+0x59)&0xffffff;}X[tox(t2)]=t1;}
{int t1=lim(b);u32 t2=r4;{u32&r=t2;r=(r+0x5a)&0xffffff;}X[toy(t2)]=t1;}
if((fz!=0&&(fz<0)==fv))goto L2b825;
if((fz<0)!=fv)goto L2b83a;
if(fz==0){SPILL;f_2b83a_1(S);FILL;}
{u32 t1=r1;{u32&r=t1;r=(r+0x5a)&0xffffff;}int t2=X[atx(t1)];r5=(t2)&0xffffff;}
{u32 t1=r4;{u32&r=t1;r=(r+0x5a)&0xffffff;}int t2=X[aty(t1)];b=(i64)(t2)<<32;}
goto L2b809;
L2b825:;{SPILL;f_2ba22_1(S);FILL;}
{int t1=X[0x2df90];x0=t1;}
{u32 t1=r4;{u32&r=t1;r=(r+0x56)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0)goto L128;
{u32 t1=r1;{u32&r=t1;r=(r+0x54)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)178394<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0)goto L2b843;
{u32 t1=r1;{u32&r=t1;r=(r+0x54)&0xffffff;}int t2=X[atx(t1)];r2=(t2)&0xffffff;}



{S.ret=0x2b838;SPILL;S.call(r2,1);if(S.skip){S.skip=0;return;}FILL;}
{SPILL;f_2b86a_1(S);FILL;}
goto L2b890;
L2b83a:;{u32 t1=r1;{u32&r=t1;r=(r+0x54)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)178394<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0)goto L2b858;
{SPILL;f_2b86a_1(S);FILL;}
{SPILL;f_2b89e_1(S);FILL;}
goto L2ba22;
L2b843:;{SPILL;f_2913e_1(S);FILL;}
{int t1=X[0x2df90];x1=t1;}
{int t1=x1;u32 t2=r1;{u32&r=t2;r=(r+0x56)&0xffffff;}X[tox(t2)]=t1;}
L2b849:;{SPILL;f_2b86a_1(S);FILL;}
{u32 t1=r4;{u32&r=t1;r=(r+0x56)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{r2=(r2+1)&0xffffff;}
{int t1=sx(r2);a=(i64)(t1)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz!=0&&(fz<0)==fv))goto L128;
{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r+0x56)&0xffffff;}X[tox(t2)]=t1;}
{int t1=sx(r1);X[0x2]=t1;}
{int t1=sx(r4);Y[0x2]=t1;}
{SPILL;f_2b890_1(S);FILL;}
{int t1=X[0x2];r1=(t1)&0xffffff;}
{int t1=Y[0x2];r4=(t1)&0xffffff;}
goto L2b849;
L2b858:;{int t1=X[0x2df90];x1=t1;}
{int t1=x1;u32 t2=r1;{u32&r=t2;r=(r+0x56)&0xffffff;}X[tox(t2)]=t1;}
L2b85c:;{SPILL;f_2b86a_1(S);FILL;}
{u32 t1=r4;{u32&r=t1;r=(r+0x56)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{r2=(r2+1)&0xffffff;}
{int t1=sx(r2);a=(i64)(t1)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz!=0&&(fz<0)==fv))goto L2b867;
{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r+0x56)&0xffffff;}X[tox(t2)]=t1;}
{SPILL;f_2b89e_1(S);FILL;}
goto L2b85c;
L2b867:;{SPILL;f_2b914_1(S);FILL;}
goto L2ba22;
L2b890:;{int t1=X[0x2eff4];a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;}
if(fz!=0){SPILL;f_280d0_1(S);FILL;}
{u32 t1=r4;{u32&r=t1;r=(r-0x3d)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{fz=fe=a;fv=0;x0=327680;}
if(fz==0)goto L28eeb;
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0)goto L28eeb;
goto L29004;
L2ba22:;{int t1=X[0x2df90];b=(i64)(t1)<<32;}
{u32 t1=r4;{u32&r=t1;r=(r+0x56)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{int t1=lim(b);{u64 q=a;fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;r2=(t1)&0xffffff;}
if((fz!=0&&(fz<0)==fv))goto L128;
{int t1=lim(a);y0=t1;}
{SPILL;f_121_1(S);FILL;}
{int t1=sx(n2);n5=(t1)&0xffffff;}
L2ba2c:;{y1=-65536;}
{u32 t1=r2;{u32&r=t1;r=(r+n2)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{int t1=sx(r2);{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;b=(i64)(t1)<<32;}
if(fz==0)goto L2ba33;
{r2=(r2+1)&0xffffff;{u64 q=((i64)y0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz<0)!=fv)goto L2ba2c;
SPILL;return;
L2ba33:;{u32 t1=r2;{u32&r=t1;r=(r+0x1)&0xffffff;}r5=((int)t1)&0xffffff;}
{int t1=sx(r2);x0=t1;}
{u32 t1=r1;{u32&r=t1;r=(r+0x56)&0xffffff;}int t2=X[atx(t1)];r0=(t2)&0xffffff;}
{int t1=sx(r0);a=(i64)(t1)<<32;}
{int t1=X[0x2df90];{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x0=t1;}
if((fz<0)!=fv)goto L2ba40;
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0)goto L2ba40;
{r0=(r0-1)&0xffffff;}
{int t1=sx(r0);u32 t2=r1;{u32&r=t2;r=(r+0x56)&0xffffff;}X[tox(t2)]=t1;}
L2ba40:;{u32 t1=r5;{u32&r=t1;r=(r+n5)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{u32 t1=r5;int t2=X[atx(t1)];r5=(r5+1)&0xffffff;x1=t2;}
{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r+n2)&0xffffff;}X[toy(t2)]=t1;}
{int t1=x1;u32 t2=r2;r2=(r2+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=sx(r2);b=(i64)(t1)<<32;}
{{u64 q=((i64)y0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz==0||(fz<0)!=fv))goto L2ba40;
{r2=(r2-1)&0xffffff;}
{int t1=sx(r2);u32 t2=r4;{u32&r=t2;r=(r+0x56)&0xffffff;}X[toy(t2)]=t1;}
goto L2ba22;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.n0=n0;S.n1=n1;S.n2=n2;S.n5=n5;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;n0=S.n0;n1=S.n1;n2=S.n2;n5=S.n5;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_d54_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 n0=S.n0;u32 n1=S.n1;u32 n2=S.n2;u32 n5=S.n5;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc29018=0;int lc29108=0;int lc29172=0;int lc29181=0;
goto Ld54;
L128:;SPILL;return;
Ld54:;{u32 t1=r1;{u32&r=t1;r=(r+0x54)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{fz=fe=a;fv=0;n1=(94)&0xffffff;}
if(fz==0)goto L128;
goto L2b7d6;
L28eeb:;{int t1=X[0x2ce5f];a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;}
if(fz!=0){SPILL;f_2a117_1(S);FILL;}
{u32 t1=r1;{u32&r=t1;r=(r+0x70)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{{u64 q=((i64)196608<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if(fz==0){SPILL;f_2c480_2(S);FILL;}
{u32 t1=r4;{u32&r=t1;r=(r-0x3d)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)327680<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0){SPILL;f_29113_1(S);FILL;}
{u32 t1=r1;{u32&r=t1;r=(r+0x52)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)131072<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0){SPILL;f_29113_1(S);FILL;}
{u32 t1=r1;{u32&r=t1;r=(r-0x13)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{fz=fe=a;fv=0;}
if(fz!=0)goto L28fed;
{u32 t1=r4;{u32&r=t1;r=(r-0x6)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{int t1=x0;u32 t2=r1;{u32&r=t2;r=(r-0x6)&0xffffff;}X[tox(t2)]=t1;}
{int t1=y1,t2=y0;X[0x4]=t1;Y[0x4]=t2;}
{int t1=sx(r1);X[0x2]=t1;}
{int t1=sx(r4);Y[0x2]=t1;}
{u32 t1=r4;{u32&r=t1;r=(r-0x3e)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{x0=65536;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{{i64 s=a;int n=17;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{int t1=lim(a);X[0x2cc21]=t1;}
{int t1=lim(b);b=0;fz=fe=0;fv=0;x0=t1;}
{set0(b,8388607);}
fc=0;
for(int q=24;q>0;q--){{{int o=b<0;int c=o!=(x0<0);u64 q=((u64)b<<1)|((u64)fc<<8);u64 v=(u64)(i64)x0<<32;fv=((i64)q<0)!=o;b=(i64)(c?q+v:q-v);fc=b>=0;}}}
{{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;x0=0;}
{int t1=x0;X[0x2cc22]=t1;}
{int t1=sx(b>>8);X[0x2cc23]=t1;}
{int v=sx(a>>32);fc=v>>16&1;}
if(!fc)goto L28f28;
{x0=65536;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}

{int t1=lim(a);X[0x2cc21]=t1;}
{SPILL;f_28f3a_2(S);FILL;}
{int t1=X[0x4],t2=Y[0x4];y1=t1;y0=t2;}
{int t1=X[0x2];r1=(t1)&0xffffff;}
{int t1=Y[0x2];r4=(t1)&0xffffff;}
L28f28:;{int t1=X[0x2cc21];a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;x0=131072;}
if(fz==0)goto L128;
{int t1=X[0x2cc22];{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;b=(i64)(t1)<<32;}
{int t1=X[0x2cc23];x0=t1;}
{{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{int t1=lim(a);X[0x2cc21]=t1;}
{int t1=lim(b);X[0x2cc22]=t1;}
{SPILL;f_28f45_2(S);FILL;}
{int t1=X[0x4],t2=Y[0x4];y1=t1;y0=t2;}
{int t1=X[0x2];r1=(t1)&0xffffff;}
{int t1=Y[0x2];r4=(t1)&0xffffff;}
goto L28f28;
L28f3a:;{SPILL;f_28f68_1(S);FILL;}
{x0=0;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x5)&0xffffff;}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x5)&0xffffff;}X[toy(t2)]=t1;}
{SPILL;f_282ad(S);FILL;}
{int t1=lim(a);u32 t2=r0;{u32&r=t2;r=(r+0x6)&0xffffff;}X[toy(t2)]=t1;}
{SPILL;f_284af_2(S);FILL;}
goto L29161;
L28f45:;{SPILL;f_28f68_1(S);FILL;}
{int t1=sx(r0);X[0xd]=t1;}
{SPILL;f_28f68_1(S);FILL;}
{int t1=X[0xd];r5=(t1)&0xffffff;}
{int t1=X[0x2cc22];a=(i64)(t1)<<32;}
{int t1=sx(r5);u32 t2=r0;{u32&r=t2;r=(r+0x5)&0xffffff;}X[tox(t2)]=t1;}
{int t1=lim(a);fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a;b=(i64)(t1)<<32;}
{int t1=sx(r0);u32 t2=r5;{u32&r=t2;r=(r+0x5)&0xffffff;}X[tox(t2)]=t1;}
{int t1=lim(a);u32 t2=r0;{u32&r=t2;r=(r+0x5)&0xffffff;}X[toy(t2)]=t1;}
{int t1=lim(b);u32 t2=r5;{u32&r=t2;r=(r+0x5)&0xffffff;}X[toy(t2)]=t1;}
{SPILL;f_282ad(S);FILL;}
{int t1=lim(a);u32 t2=r0;{u32&r=t2;r=(r+0x6)&0xffffff;}X[toy(t2)]=t1;}
{int t1=lim(a);u32 t2=r5;{u32&r=t2;r=(r+0x6)&0xffffff;}X[toy(t2)]=t1;}
{SPILL;f_2849f_2(S);FILL;}
goto L29161;
L28fed:;{u32 t1=r4;{u32&r=t1;r=(r-0x12)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{fz=fe=a;fv=0;x0=-8388608;}
{int t1=x0;X[0x2cc22]=t1;}
if(fz!=0)goto L28f45;
goto L28f3a;
L29004:;{u32 t1=r1;{u32&r=t1;r=(r-0x3d)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{int t1=X[0x2cc19];fz=fe=a;fv=0;x0=t1;}
if(fz==0)goto L28eeb;
{int t1=lim(a);X[0x2cc21]=t1;}
{int t1=x0;X[0x2cc23]=t1;}
{u32 t1=r4;{u32&r=t1;r=(r-0x3e)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=65536;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
if(fz!=0)goto L29045;
L29011:;{r0=(22)&0xffffff;}
{n0=(45)&0xffffff;}
{int t1=sx(r1);x0=t1;}
{int t1=X[0x2cc23];x1=t1;}
{int t1=X[0x2cc1a];a=(i64)(t1)<<32;}
lc29018=lim(a)&0xffffff;if(!lc29018)goto L29023;
L2901a:;{u32 t1=r0;{u32&r=t1;r=(r+0x1)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0)goto L29022;
{u32 t1=r0;{u32&r=t1;r=(r+0x2)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz!=0&&(fz<0)==fv))goto L29022;
lc29018=1;
goto L29024;
L29022:;{r0=(r0+n0)&0xffffff;} E29018:if(--lc29018>0)goto L2901a;
L29023:;goto L29045;
L29024:;{u32 t1=r4;{u32&r=t1;r=(r-0x3d)&0xffffff;}int t2=X[aty(t1)];b=(i64)(t2)<<32;}
{{u64 q=((i64)196608<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
{a=(i64)(-65536)<<32;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r0;{u32&r=t1;r=(r+0x3)&0xffffff;}int t2=X[aty(t1)];b=(i64)(t2)<<32;}
{{u64 q=((i64)131072<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if(fz==0)goto L29045;
{{u64 q=((i64)-131072<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if(fz==0){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=lim(b);X[0x2cc1d]=t1;}
{int t1=lim(a);X[0x2cc1c]=t1;}
if((fz<0)!=fv)goto L29045;
{int t1=y0;fz=fe=a;fv=0;b=(i64)(t1)<<32;}
{u32 t1=r0;{u32&r=t1;r=(r+0x4)&0xffffff;}int t2=X[atx(t1)];y0=t2;}
if((fz<0)!=fv){b=((i64)y0<<32);}

{int t1=lim(b);y0=t1;}
if((fz<0)!=fv)goto L2904b;
{u32 t1=r0;{u32&r=t1;r=(r+0x7)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{{u64 q=((i64)4194304<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz<0)==fv)goto L2904b;
{u32 t1=r1;{u32&r=t1;r=(r-0x38)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{{u64 q=((i64)1048576<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz==0||(fz<0)!=fv))goto L2904b;
L29045:;{int t1=y1,t2=y0;X[0x4]=t1;Y[0x4]=t2;}
{SPILL;f_291d2_2(S);FILL;}
{int t1=X[0x4],t2=Y[0x4];y1=t1;y0=t2;}
goto L28eeb;
L2904b:;{u32 t1=r0;{u32&r=t1;r=(r+0x5)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{int t1=X[0x2cc21];b=(i64)(t1)<<32;}
{fz=fe=a;fv=0;x0=65536;}
if(fz!=0){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}

{int t1=lim(b);X[0x2cc21]=t1;}
{SPILL;f_2905f_2(S);FILL;}
{u32 t1=r0;{u32&r=t1;r=(r+0x5)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}

{int t1=lim(a);fz=fe=a;fv=0;r0=(t1)&0xffffff;}
if(fz==0)goto L2905a;
{SPILL;f_2905f_2(S);FILL;}
L2905a:;{int t1=X[0x2cc21];b=(i64)(t1)<<32;}
{fz=fe=b;fv=0;}
if(fz!=0)goto L29011;
SPILL;return;
L29101:;{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r-0x3e)&0xffffff;}X[tox(t2)]=t1;}
{int t1=sx(r1);fz=fe=a;fv=0;x0=t1;}
if(fz!=0)goto L128;
{r0=(22)&0xffffff;}
{n0=(45)&0xffffff;}
{int t1=X[0x2cc1a];a=(i64)(t1)<<32;}
lc29108=lim(a)&0xffffff;if(!lc29108)goto L29112;
L2910a:;{u32 t1=r0;{u32&r=t1;r=(r+0x1)&0xffffff;}int t2=X[aty(t1)];b=(i64)(t2)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if(fz!=0)goto L29111;
{u32 t1=r0;{u32&r=t1;r=(r+0x3)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{fz=fe=a;fv=0;a=(i64)(-65536)<<32;}
if(fz!=0)goto L29111;
{int t1=lim(a);u32 t2=r0;{u32&r=t2;r=(r+0x3)&0xffffff;}X[toy(t2)]=t1;}
L29111:;{r0=(r0+n0)&0xffffff;} E29108:if(--lc29108>0)goto L2910a;
L29112:;SPILL;return;
L29161:;{int t1=X[0x2f052];b=(i64)(t1)<<32;}
{int t1=X[0x2caf0];a=(i64)(t1)<<32;}
{{u64 q=b;fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz==0||(fz<0)!=fv))goto L2916d;
{int t1=X[0x2f054];a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;}
if(fz!=0)goto L2916d;
{SPILL;f_2920a_2(S);FILL;}
goto L29161;
L2916d:;{r0=(22)&0xffffff;}
{n0=(45)&0xffffff;}
{y1=-196608;}
{int t1=X[0x2cc1a];a=(i64)(t1)<<32;}
lc29172=lim(a)&0xffffff;if(!lc29172)goto L2917a;
L29174:;{u32 t1=r0;{u32&r=t1;r=(r+0x3)&0xffffff;}int t2=X[aty(t1)];b=(i64)(t2)<<32;}
{{u64 q=((i64)y1<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if(fz!=0)goto L29179;
lc29172=1;
goto L2917b;
L29179:;{r0=(r0+n0)&0xffffff;} E29172:if(--lc29172>0)goto L29174;
L2917a:;SPILL;return;
L2917b:;{r2=(22)&0xffffff;}
{n2=(45)&0xffffff;}
{y1=2289;}
{int t1=X[0x2cc1a];a=(i64)(t1)<<32;}
lc29181=lim(a)&0xffffff;if(!lc29181)goto L2918a;
L29183:;{u32 t1=r2;{u32&r=t1;r=(r+0x8)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{{u64 q=((i64)y1<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if(fz!=0)goto L29189;
lc29181=1;
goto L2918b;
L29189:;{r2=(r2+n2)&0xffffff;} E29181:if(--lc29181>0)goto L29183;
L2918a:;SPILL;return;
L2918b:;{x1=2288;}
{int t1=x1;u32 t2=r0;{u32&r=t2;r=(r+0x8)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r2;{u32&r=t1;r=(r+0x3)&0xffffff;}int t2=X[atx(t1)];y1=t2;}
{int t1=y1;u32 t2=r0;{u32&r=t2;r=(r+0x3)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r2;{u32&r=t1;r=(r+0x2)&0xffffff;}int t2=X[aty(t1)];y0=t2;}
{int t1=y0;u32 t2=r0;{u32&r=t2;r=(r+0x2)&0xffffff;}X[toy(t2)]=t1;}
{u32 t1=r2;{u32&r=t1;r=(r+0x1)&0xffffff;}int t2=X[aty(t1)];r5=(t2)&0xffffff;}
{int t1=sx(r5);u32 t2=r0;{u32&r=t2;r=(r+0x1)&0xffffff;}X[toy(t2)]=t1;}
{u32 t1=r2;{u32&r=t1;r=(r+0x2)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x2)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r2;{u32&r=t1;r=(r+0x6)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x6)&0xffffff;}X[toy(t2)]=t1;}
{x0=131072;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x3)&0xffffff;}X[toy(t2)]=t1;}
{u32 t1=r2;{u32&r=t1;r=(r+0x6)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x6)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r2;{u32&r=t1;r=(r+0x5)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{u32 t1=r2;{u32&r=t1;r=(r+0x5)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{int t1=lim(a);u32 t2=r0;{u32&r=t2;r=(r+0x5)&0xffffff;}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x5)&0xffffff;}X[toy(t2)]=t1;}
{int t1=lim(a);fz=fe=a;fv=0;r5=(t1)&0xffffff;}
if(fz==0)goto L291a7;
{int t1=sx(r0);u32 t2=r5;{u32&r=t2;r=(r+0x5)&0xffffff;}X[tox(t2)]=t1;}
L291a7:;{x0=-262144;}
{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r+0x3)&0xffffff;}X[toy(t2)]=t1;}
{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r+0x1)&0xffffff;}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r+0x1)&0xffffff;}X[toy(t2)]=t1;}
{x0=2295;}
{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r+0x8)&0xffffff;}X[tox(t2)]=t1;}
{x0=0;}
{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r+0x5)&0xffffff;}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r+0x5)&0xffffff;}X[toy(t2)]=t1;}
{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r+0x2)&0xffffff;}X[toy(t2)]=t1;}
{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r+0x6)&0xffffff;}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r+0x2)&0xffffff;}X[tox(t2)]=t1;}
{int t1=sx(r2);r0=(t1)&0xffffff;}
{SPILL;f_29317_1(S);FILL;}
goto L29161;
L2b7d6:;{u32 t1=r1;{u32&r=t1;r=(r+n1)&0xffffff;}r5=((int)t1)&0xffffff;}
{int t1=sx(r5);X[0x2df90]=t1;}
{u32 t1=r1;{u32&r=t1;r=(r+0x5c)&0xffffff;}int t2=X[atx(t1)];y1=t2;}
{int v=y1;fc=v>>0&1;y1=sx(v&~0x1);}
if(fc){SPILL;f_2baa7_1(S);FILL;}
{int t1=Y[0x1];r4=(t1)&0xffffff;}
{int t1=X[0x1];r1=(t1)&0xffffff;}
{int t1=X[0x2df90];a=0;fz=fe=0;fv=0;b=(i64)(t1)<<32;}
{u32 t1=r4;{u32&r=t1;r=(r+0x56)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if(fz==0)goto L29101;
{u32 t1=r1;{u32&r=t1;r=(r+0x58)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{fz=fe=b;fv=0;x0=1;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;fv=b==INT64_MIN;b=(i64)(0-(u64)b);fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
if((fz!=0&&(fz<0)==fv)){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=x0;u32 t2=r1;{u32&r=t2;r=(r-0x40)&0xffffff;}X[tox(t2)]=t1;}
{int t1=lim(b);u32 t2=r1;{u32&r=t2;r=(r+0x58)&0xffffff;}X[tox(t2)]=t1;}
{int t1=lim(b);X[0x2df91]=t1;}
{fz=fe=b;fv=0;}
if(fz!=0){SPILL;f_2b882_1(S);FILL;}
{int t1=X[0x8ec];b=(i64)(t1)<<32;}
{fz=fe=b;fv=0;}
if(fz!=0){SPILL;f_2b882_1(S);FILL;}
{int t1=X[0x8e9];b=(i64)(t1)<<32;}
{fz=fe=b;fv=0;}
if(fz==0)goto L128;
{u32 t1=r1;{u32&r=t1;r=(r+0x59)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{u32 t1=r4;{u32&r=t1;r=(r+0x5a)&0xffffff;}int t2=X[aty(t1)];b=(i64)(t2)<<32;}
{{u64 q=((i64)1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{u32 t1=r1;{u32&r=t1;r=(r+0x5a)&0xffffff;}int t2=X[atx(t1)];r5=(t2)&0xffffff;}
{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r+0x59)&0xffffff;}X[tox(t2)]=t1;}
{int t1=lim(b);u32 t2=r4;{u32&r=t2;r=(r+0x5a)&0xffffff;}X[toy(t2)]=t1;}
if((fz!=0&&(fz<0)==fv))goto L128;
L2b809:;{u32 t1=r5;int t2=X[atx(t1)];r5=(r5+1)&0xffffff;a=(i64)(t2)<<32;}
{x0=-65536;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
{u32 t1=r4;{u32&r=t1;r=(r+0x5b)&0xffffff;}int t2=X[aty(t1)];r2=(t2)&0xffffff;}
if(fz==0){r5=r2;}
if(fz==0){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
if(fz==0)goto L2b809;
{int t1=lim(a);X[0x2df92]=t1;}
{fz=fe=a;fv=0;x0=65535;}
if((fz!=0&&(fz<0)==fv)){i64 z=fz,e=fe;int v=fv,c=fc;set1(a,(int)(a>>32)&(x0));fz=sx(a>>32);fv=0; fz=z;fe=e;fv=v;fc=c;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;fv=a==INT64_MIN;a=mag(a);fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
{int t1=sx(r5);u32 t2=r1;{u32&r=t2;r=(r+0x5a)&0xffffff;}X[tox(t2)]=t1;}
{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r+0x59)&0xffffff;}X[tox(t2)]=t1;}
{int t1=lim(b);u32 t2=r4;{u32&r=t2;r=(r+0x5a)&0xffffff;}X[toy(t2)]=t1;}
if((fz!=0&&(fz<0)==fv))goto L2b825;
if((fz<0)!=fv)goto L2b83a;
if(fz==0){SPILL;f_2b83a_1(S);FILL;}
{u32 t1=r1;{u32&r=t1;r=(r+0x5a)&0xffffff;}int t2=X[atx(t1)];r5=(t2)&0xffffff;}
{u32 t1=r4;{u32&r=t1;r=(r+0x5a)&0xffffff;}int t2=X[aty(t1)];b=(i64)(t2)<<32;}
goto L2b809;
L2b825:;{SPILL;f_2ba22_1(S);FILL;}
{int t1=X[0x2df90];x0=t1;}
{u32 t1=r4;{u32&r=t1;r=(r+0x56)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0)goto L128;
{u32 t1=r1;{u32&r=t1;r=(r+0x54)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)178394<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0)goto L2b843;
{u32 t1=r1;{u32&r=t1;r=(r+0x54)&0xffffff;}int t2=X[atx(t1)];r2=(t2)&0xffffff;}



{S.ret=0x2b838;SPILL;S.call(r2,2);if(S.skip){S.skip=0;return;}FILL;}
{SPILL;f_2b86a_1(S);FILL;}
goto L2b890;
L2b83a:;{u32 t1=r1;{u32&r=t1;r=(r+0x54)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)178394<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0)goto L2b858;
{SPILL;f_2b86a_1(S);FILL;}
{SPILL;f_2b89e_1(S);FILL;}
goto L2ba22;
L2b843:;{SPILL;f_2913e_1(S);FILL;}
{int t1=X[0x2df90];x1=t1;}
{int t1=x1;u32 t2=r1;{u32&r=t2;r=(r+0x56)&0xffffff;}X[tox(t2)]=t1;}
L2b849:;{SPILL;f_2b86a_1(S);FILL;}
{u32 t1=r4;{u32&r=t1;r=(r+0x56)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{r2=(r2+1)&0xffffff;}
{int t1=sx(r2);a=(i64)(t1)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz!=0&&(fz<0)==fv))goto L128;
{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r+0x56)&0xffffff;}X[tox(t2)]=t1;}
{int t1=sx(r1);X[0x2]=t1;}
{int t1=sx(r4);Y[0x2]=t1;}
{SPILL;f_2b890_2(S);FILL;}
{int t1=X[0x2];r1=(t1)&0xffffff;}
{int t1=Y[0x2];r4=(t1)&0xffffff;}
goto L2b849;
L2b858:;{int t1=X[0x2df90];x1=t1;}
{int t1=x1;u32 t2=r1;{u32&r=t2;r=(r+0x56)&0xffffff;}X[tox(t2)]=t1;}
L2b85c:;{SPILL;f_2b86a_1(S);FILL;}
{u32 t1=r4;{u32&r=t1;r=(r+0x56)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{r2=(r2+1)&0xffffff;}
{int t1=sx(r2);a=(i64)(t1)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz!=0&&(fz<0)==fv))goto L2b867;
{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r+0x56)&0xffffff;}X[tox(t2)]=t1;}
{SPILL;f_2b89e_1(S);FILL;}
goto L2b85c;
L2b867:;{SPILL;f_2b914_1(S);FILL;}
goto L2ba22;
L2b890:;{int t1=X[0x2eff4];a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;}
if(fz!=0){SPILL;f_280d0_1(S);FILL;}
{u32 t1=r4;{u32&r=t1;r=(r-0x3d)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{fz=fe=a;fv=0;x0=327680;}
if(fz==0)goto L28eeb;
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0)goto L28eeb;
goto L29004;
L2ba22:;{int t1=X[0x2df90];b=(i64)(t1)<<32;}
{u32 t1=r4;{u32&r=t1;r=(r+0x56)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{int t1=lim(b);{u64 q=a;fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;r2=(t1)&0xffffff;}
if((fz!=0&&(fz<0)==fv))goto L128;
{int t1=lim(a);y0=t1;}
{SPILL;f_121_1(S);FILL;}
{int t1=sx(n2);n5=(t1)&0xffffff;}
L2ba2c:;{y1=-65536;}
{u32 t1=r2;{u32&r=t1;r=(r+n2)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{int t1=sx(r2);{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;b=(i64)(t1)<<32;}
if(fz==0)goto L2ba33;
{r2=(r2+1)&0xffffff;{u64 q=((i64)y0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz<0)!=fv)goto L2ba2c;
SPILL;return;
L2ba33:;{u32 t1=r2;{u32&r=t1;r=(r+0x1)&0xffffff;}r5=((int)t1)&0xffffff;}
{int t1=sx(r2);x0=t1;}
{u32 t1=r1;{u32&r=t1;r=(r+0x56)&0xffffff;}int t2=X[atx(t1)];r0=(t2)&0xffffff;}
{int t1=sx(r0);a=(i64)(t1)<<32;}
{int t1=X[0x2df90];{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x0=t1;}
if((fz<0)!=fv)goto L2ba40;
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0)goto L2ba40;
{r0=(r0-1)&0xffffff;}
{int t1=sx(r0);u32 t2=r1;{u32&r=t2;r=(r+0x56)&0xffffff;}X[tox(t2)]=t1;}
L2ba40:;{u32 t1=r5;{u32&r=t1;r=(r+n5)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{u32 t1=r5;int t2=X[atx(t1)];r5=(r5+1)&0xffffff;x1=t2;}
{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r+n2)&0xffffff;}X[toy(t2)]=t1;}
{int t1=x1;u32 t2=r2;r2=(r2+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=sx(r2);b=(i64)(t1)<<32;}
{{u64 q=((i64)y0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz==0||(fz<0)!=fv))goto L2ba40;
{r2=(r2-1)&0xffffff;}
{int t1=sx(r2);u32 t2=r4;{u32&r=t2;r=(r+0x56)&0xffffff;}X[toy(t2)]=t1;}
goto L2ba22;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_dab_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;

{;}

{SPILL;return;}
L2c02e:;SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.b=b;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL b=S.b;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_db0_2(State& S){
i64 b=S.b;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;const int ret=S.ret;
goto Ldb0;
L128:;SPILL;return;
L129:;

S.skip=1;b=(i64)ret<<32;


SPILL;return;
Ldb0:;{int t1=X[0x2f0c1];b=(i64)(t1)<<32;}
{fz=fe=b;fv=0;}
if(fz==0)goto L128;
goto L129;
}
#undef SPILL
#undef FILL
#define SPILL S.b=b;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL b=S.b;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_db5_2(State& S){
i64 b=S.b;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;const int ret=S.ret;
goto Ldb5;
L128:;SPILL;return;
L129:;

S.skip=1;b=(i64)ret<<32;


SPILL;return;
Ldb5:;{int t1=X[0x2c9be];b=(i64)(t1)<<32;}
{int t1=X[0x2f0c1];fz=fe=b;fv=0;b=(i64)(t1)<<32;}
if(fz!=0)goto L128;
{int t1=X[0x2f0c2];fz=fe=b;fv=0;b=(i64)(t1)<<32;}
if(fz==0)goto L128;
{fz=fe=b;fv=0;}
if(fz!=0)goto L128;
goto L129;
}
#undef SPILL
#undef FILL
#define SPILL S.b=b;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL b=S.b;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_dc0_2(State& S){
i64 b=S.b;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;const int ret=S.ret;
goto Ldc0;
L128:;SPILL;return;
L129:;

S.skip=1;b=(i64)ret<<32;


SPILL;return;
Ldc0:;{int t1=X[0x2c9be];b=(i64)(t1)<<32;}
{fz=fe=b;fv=0;}
if(fz==0)goto L128;
goto L129;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.y0=y0;S.y1=y1;S.r1=r1;S.r2=r2;S.r5=r5;S.n5=n5;S.m1=m1;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;y0=S.y0;y1=S.y1;r1=S.r1;r2=S.r2;r5=S.r5;n5=S.n5;m1=S.m1;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_dc5_1(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int y0=S.y0;int y1=S.y1;u32 r1=S.r1;u32 r2=S.r2;u32 r5=S.r5;u32 n5=S.n5;u32 m1=S.m1;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lcdeb=0;
{b=0;fz=fe=0;fv=0;r5=(247948)&0xffffff;}
{n5=(2)&0xffffff;}
{int t1=lim(b);X[0x2f0bf]=t1;}
{int t1=lim(b);X[0x2f0c3]=t1;}
goto Ldeb;
Ldeb:;lcdeb=16;if(!lcdeb)goto Le16;
Lded:;{u32 t1=r5;int t2=X[atx(t1)];r5=(r5+n5)&0xffffff;a=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];r5=(r5+1)&0xffffff;fz=fe=a;fv=0;r1=(t2)&0xffffff;}
if(fz==0)goto Le14;
{SPILL;f_119(S);FILL;}
{u32 t1=r1;{u32&r=t1;r=(r+0x70)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{{u64 q=((i64)262144<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz<0)==fv)goto Le14;
{u32 t1=r5;int t2=X[atx(t1)];r5=(r5+1)&0xffffff;r2=(t2)&0xffffff;}
{u32 t1=r5;int t2=X[atx(t1)];r5=(r5+1)&0xffffff;y0=t2;}
{u32 t1=r5;int t2=X[atx(t1)];r5=(r5+1)&0xffffff;x0=t2;}
{u32 t1=r5;int t2=X[atx(t1)];r5=(r5-n5)&0xffffff;a=(i64)(t2)<<32;}
{int t1=X[0x2cac1];y1=t1;}
{{i64 s=a;int n=(y1&63);fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
if((fz<0)!=fv)goto Le02;
{{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;y1=0;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;b=(i64)(65536)<<32;}
if((fz!=0&&(fz<0)==fv)){a=((i64)x0<<32);}
goto Le05;
Le02:;{{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;y1=0;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;b=(i64)(65536)<<32;}
if((fz<0)!=fv){a=((i64)x0<<32);}
Le05:;
{int t1=lim(a);u32 t2=r5;int t3=lim(a);r5=(r5-n5)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;X[tox(t2)]=t1;y0=t3;}
if(fz==0){b=((i64)y1<<32);}
{r5=(r5-n5)&0xffffff;}
{int t1=lim(b);u32 t2=r5;r5=(r5+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=sx(r5);X[0x2f0be]=t1;}
{S.ret=0xe0d;SPILL;f_e72_1(S);if(S.skip){S.skip=0;return;}FILL;}
{int t1=X[0x2f0be];r5=(t1)&0xffffff;}
{n5=(2)&0xffffff;}
{int t1=sx(r5);X[0x2f0bf]=t1;}

{r5=(r5+n5)&0xffffff;}
Le14:;{r5=(r5+n5)&0xffffff;}
{r5=(r5+n5)&0xffffff;} Edeb:if(--lcdeb>0)goto Lded;
Le16:;SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.y0=y0;S.y1=y1;S.r1=r1;S.r2=r2;S.r5=r5;S.n5=n5;S.m1=m1;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;y0=S.y0;y1=S.y1;r1=S.r1;r2=S.r2;r5=S.r5;n5=S.n5;m1=S.m1;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_dc5_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int y0=S.y0;int y1=S.y1;u32 r1=S.r1;u32 r2=S.r2;u32 r5=S.r5;u32 n5=S.n5;u32 m1=S.m1;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lcdeb=0;
{b=0;fz=fe=0;fv=0;r5=(247948)&0xffffff;}
{n5=(2)&0xffffff;}
{int t1=lim(b);X[0x2f0bf]=t1;}
{int t1=lim(b);X[0x2f0c3]=t1;}
goto Ldeb;
Ldeb:;lcdeb=16;if(!lcdeb)goto Le16;
Lded:;{u32 t1=r5;int t2=X[atx(t1)];r5=(r5+n5)&0xffffff;a=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];r5=(r5+1)&0xffffff;fz=fe=a;fv=0;r1=(t2)&0xffffff;}
if(fz==0)goto Le14;
{SPILL;f_119(S);FILL;}
{u32 t1=r1;{u32&r=t1;r=(r+0x70)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{{u64 q=((i64)262144<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz<0)==fv)goto Le14;
{u32 t1=r5;int t2=X[atx(t1)];r5=(r5+1)&0xffffff;r2=(t2)&0xffffff;}
{u32 t1=r5;int t2=X[atx(t1)];r5=(r5+1)&0xffffff;y0=t2;}
{u32 t1=r5;int t2=X[atx(t1)];r5=(r5+1)&0xffffff;x0=t2;}
{u32 t1=r5;int t2=X[atx(t1)];r5=(r5-n5)&0xffffff;a=(i64)(t2)<<32;}
{int t1=X[0x2cac1];y1=t1;}
{{i64 s=a;int n=(y1&63);fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
if((fz<0)!=fv)goto Le02;
{{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;y1=0;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;b=(i64)(65536)<<32;}
if((fz!=0&&(fz<0)==fv)){a=((i64)x0<<32);}
goto Le05;
Le02:;{{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;y1=0;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;b=(i64)(65536)<<32;}
if((fz<0)!=fv){a=((i64)x0<<32);}
Le05:;
{int t1=lim(a);u32 t2=r5;int t3=lim(a);r5=(r5-n5)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;X[tox(t2)]=t1;y0=t3;}
if(fz==0){b=((i64)y1<<32);}
{r5=(r5-n5)&0xffffff;}
{int t1=lim(b);u32 t2=r5;r5=(r5+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=sx(r5);X[0x2f0be]=t1;}
{S.ret=0xe0d;SPILL;f_e72_2(S);if(S.skip){S.skip=0;return;}FILL;}
{int t1=X[0x2f0be];r5=(t1)&0xffffff;}
{n5=(2)&0xffffff;}
{int t1=sx(r5);X[0x2f0bf]=t1;}

{r5=(r5+n5)&0xffffff;}
Le14:;{r5=(r5+n5)&0xffffff;}
{r5=(r5+n5)&0xffffff;} Edeb:if(--lcdeb>0)goto Lded;
Le16:;SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.b=b;S.x0=x0;S.y0=y0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.n1=n1;S.n2=n2;S.n4=n4;S.n5=n5;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL b=S.b;x0=S.x0;y0=S.y0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;n1=S.n1;n2=S.n2;n4=S.n4;n5=S.n5;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_dcd_2(State& S){
i64 b=S.b;int x0=S.x0;int y0=S.y0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 n1=S.n1;u32 n2=S.n2;u32 n4=S.n4;u32 n5=S.n5;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lcddb=0;
goto Ldcd;
L128:;SPILL;return;
Ldcd:;{int t1=X[0x2f0bf];b=(i64)(t1)<<32;}
{fz=fe=b;fv=0;}
if(fz==0)goto L128;
{r1=(247948)&0xffffff;}
{r2=(248060)&0xffffff;}
{u32 t1=r1;{u32&r=t1;r=(r+0x1)&0xffffff;}r4=((int)t1)&0xffffff;}
{u32 t1=r2;{u32&r=t1;r=(r+0x1)&0xffffff;}r5=((int)t1)&0xffffff;}
{n1=(2)&0xffffff;}
{int t1=sx(n1);n2=(t1)&0xffffff;}
{int t1=sx(n2);n4=(t1)&0xffffff;}
{int t1=sx(n4);n5=(t1)&0xffffff;}
lcddb=56;if(!lcddb)goto Lddf;
Lddd:;{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r1=(r1+n1)&0xffffff;r4=(r4+n4)&0xffffff;x0=t2;y0=t4;}
{int t1=x0;u32 t2=r2;int t3=y0;u32 t4=r5;r2=(r2+n2)&0xffffff;r5=(r5+n5)&0xffffff;X[tox(t2)]=t1;X[toy(t4)]=t3;} Eddb:if(--lcddb>0)goto Lddd;
Lddf:;SPILL;return;
}
#undef SPILL
#undef FILL
}
