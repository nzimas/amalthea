// SPDX-License-Identifier: GPL-3.0-or-later
// The Virus C's own synthesis program, translated from its DSP56362 code by ~/tools/virus_re/gen/gen.py. Never edited by hand.
#include "vault_virus_core.hpp"
namespace virus {
#define SPILL S.a=a;S.b=b;S.x0=x0;S.r0=r0;S.r1=r1;S.r4=r4;S.n0=n0;S.m0=m0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;r0=S.r0;r1=S.r1;r4=S.r4;n0=S.n0;m0=S.m0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_100_1(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;u32 r0=S.r0;u32 r1=S.r1;u32 r4=S.r4;u32 n0=S.n0;u32 m0=S.m0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc291fc=0;
{int t1=X[0x2c989];b=0;fz=fe=0;fv=0;r0=(t1)&0xffffff;}
{int t1=X[0x2c990];a=(i64)(t1)<<32;}
{int t1=X[0x2c98f];fz=fe=a;fv=0;a=(i64)(t1)<<32;}
if(fz==0){SPILL;S.call(r0,1);return;}
{{u64 q=((i64)1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{{u64 q=((i64)375<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
{int t1=lim(a);X[0x2c98f]=t1;}
if(fz!=0){SPILL;S.call(r0,1);return;}
{int t1=lim(b);X[0x2c990]=t1;}
{S.ret=0x110;SPILL;S.call(r0,1);if(S.skip){S.skip=0;return;}FILL;}
goto L291ee;
L291ee:;{int t1=sx(r1);X[0x2]=t1;}
{int t1=sx(r4);Y[0x2]=t1;}
{int t1=X[0x2ed2b];a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;x0=1;}
if(fz==0){a=((i64)x0<<32);}

{int t1=lim(a);X[0x2ed2b]=t1;}
{r0=(22)&0xffffff;}
{n0=(45)&0xffffff;}
{int t1=X[0x2cc1a];x0=t1;}
lc291fc=x0&0xffffff;if(!lc291fc)goto L29206;
L291fe:;{u32 t1=r0;{u32&r=t1;r=(r+0x3)&0xffffff;}int t2=X[aty(t1)];b=(i64)(t2)<<32;}
{x0=-196608;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz==0||(fz<0)!=fv))goto L29205;
lc291fc=1;
{SPILL;f_29250_1(S);FILL;}
goto L291ee;
L29205:;{r0=(r0+n0)&0xffffff;} E291fc:if(--lc291fc>0)goto L291fe;
L29206:;{SPILL;f_2bb51(S);FILL;}
goto L2a1b0;
L2a1b0:;{a=0;fz=fe=0;fv=0;r0=(244701)&0xffffff;}
for(int q=12;q>0;q--){{int t1=lim(a);u32 t2=r0;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;}}
{a=0;fz=fe=0;fv=0;r0=(244720)&0xffffff;}
for(int q=12;q>0;q--){{int t1=lim(a);u32 t2=r0;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;}}
{int t1=lim(a);X[0x2ce61]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.r0=r0;S.r1=r1;S.r4=r4;S.n0=n0;S.m0=m0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;r0=S.r0;r1=S.r1;r4=S.r4;n0=S.n0;m0=S.m0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_100_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;u32 r0=S.r0;u32 r1=S.r1;u32 r4=S.r4;u32 n0=S.n0;u32 m0=S.m0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc291fc=0;
{int t1=X[0x2c989];b=0;fz=fe=0;fv=0;r0=(t1)&0xffffff;}
{int t1=X[0x2c990];a=(i64)(t1)<<32;}
{int t1=X[0x2c98f];fz=fe=a;fv=0;a=(i64)(t1)<<32;}
if(fz==0){SPILL;S.call(r0,2);return;}
{{u64 q=((i64)1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{{u64 q=((i64)375<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
{int t1=lim(a);X[0x2c98f]=t1;}
if(fz!=0){SPILL;S.call(r0,2);return;}
{int t1=lim(b);X[0x2c990]=t1;}
{S.ret=0x110;SPILL;S.call(r0,2);if(S.skip){S.skip=0;return;}FILL;}
goto L291ee;
L291ee:;{int t1=sx(r1);X[0x2]=t1;}
{int t1=sx(r4);Y[0x2]=t1;}
{int t1=X[0x2ed2b];a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;x0=1;}
if(fz==0){a=((i64)x0<<32);}

{int t1=lim(a);X[0x2ed2b]=t1;}
{r0=(22)&0xffffff;}
{n0=(45)&0xffffff;}
{int t1=X[0x2cc1a];x0=t1;}
lc291fc=x0&0xffffff;if(!lc291fc)goto L29206;
L291fe:;{u32 t1=r0;{u32&r=t1;r=(r+0x3)&0xffffff;}int t2=X[aty(t1)];b=(i64)(t2)<<32;}
{x0=-196608;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz==0||(fz<0)!=fv))goto L29205;
lc291fc=1;
{SPILL;f_29250_2(S);FILL;}
goto L291ee;
L29205:;{r0=(r0+n0)&0xffffff;} E291fc:if(--lc291fc>0)goto L291fe;
L29206:;{SPILL;f_2bb51(S);FILL;}
goto L2a1b0;
L2a1b0:;{a=0;fz=fe=0;fv=0;r0=(244701)&0xffffff;}
for(int q=12;q>0;q--){{int t1=lim(a);u32 t2=r0;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;}}
{a=0;fz=fe=0;fv=0;r0=(244720)&0xffffff;}
for(int q=12;q>0;q--){{int t1=lim(a);u32 t2=r0;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;}}
{int t1=lim(a);X[0x2ce61]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.b=b;S.x0=x0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL b=S.b;x0=S.x0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_112_2(State& S){
i64 b=S.b;int x0=S.x0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{b=0;fz=fe=0;fv=0;x0=296;}
{int t1=x0;X[0x2c987]=t1;}
{int t1=lim(b);X[0x2c985]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.b=b;S.r1=r1;S.r4=r4;S.n4=n4;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL b=S.b;r1=S.r1;r4=S.r4;n4=S.n4;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_119(State& S){
i64 b=S.b;u32 r1=S.r1;u32 r4=S.r4;u32 n4=S.n4;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{n4=(226)&0xffffff;}
{int t1=sx(r1);r4=(t1)&0xffffff;}
{int t1=sx(r1);b=(i64)(t1)<<32;}
{{u64 q=((i64)4096<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
{r4=(r4+n4)&0xffffff;}
if((fz<0)!=fv){r4=r1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.r2=r2;S.n2=n2;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;r2=S.r2;n2=S.n2;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_121_1(State& S){
i64 a=S.a;u32 r2=S.r2;u32 n2=S.n2;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{n2=(0)&0xffffff;}
{int t1=sx(r2);a=(i64)(t1)<<32;}
{{u64 q=((i64)4096<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)!=fv)goto L128;
{n2=(226)&0xffffff;}
SPILL;return;
L128:;SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_128_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.b=b;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL b=S.b;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_129_2(State& S){
i64 b=S.b;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;const int ret=S.ret;


S.skip=1;b=(i64)ret<<32;


SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.x1=x1;S.r4=r4;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;x1=S.x1;r4=S.r4;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_12f_1(State& S){
i64 a=S.a;int x0=S.x0;int x1=S.x1;u32 r4=S.r4;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{int t1=sx(r4);X[0x2c9d1]=t1;}
{int t1=lim(a);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r4=(t1)&0xffffff;}
{{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}


{u32 t1=r4;int t2=X[aty(t1)];r4=(r4+1)&0xffffff;x0=t2;}
{int t1=sx(a>>8);a=((i64)x0<<32);x1=t1;}
{int t1=X[aty(r4)];fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;x0=t1;}
{int t1=X[0x2c9d1];fv=__builtin_add_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;r4=(t1)&0xffffff;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_13b_2(State& S){
i64 a=S.a;int x0=S.x0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{SPILL;f_144_1(S);FILL;}
{x0=4194304;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_13c_1(State& S){
i64 a=S.a;int x0=S.x0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{x0=4194304;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.y0=y0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;y0=S.y0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_140_1(State& S){
i64 a=S.a;int y0=S.y0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{int t1=lim(a);y0=t1;}
{fv=__builtin_add_overflow(a,((i64)y0*65536<<9),&a);fz=fe=a;}
{fv=__builtin_add_overflow(a,((i64)y0*512<<9),&a);fz=fe=a;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_144_1(State& S){
i64 a=S.a;int x0=S.x0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{x0=8257536;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
if((fz<0)==fv){i64 z=fz,e=fe;int v=fv,c=fc;{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.x1=x1;S.y0=y0;S.r4=r4;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;x1=S.x1;y0=S.y0;r4=S.r4;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_149_1(State& S){
i64 a=S.a;int x0=S.x0;int x1=S.x1;int y0=S.y0;u32 r4=S.r4;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L149;
L12f:;{int t1=sx(r4);X[0x2c9d1]=t1;}
{int t1=lim(a);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r4=(t1)&0xffffff;}
{{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}


{u32 t1=r4;int t2=X[aty(t1)];r4=(r4+1)&0xffffff;x0=t2;}
{int t1=sx(a>>8);a=((i64)x0<<32);x1=t1;}
{int t1=X[aty(r4)];fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;x0=t1;}
{int t1=X[0x2c9d1];fv=__builtin_add_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;r4=(t1)&0xffffff;}
SPILL;return;
L149:;{SPILL;f_144_1(S);FILL;}
{int t1=lim(a);a=(i64)(182738)<<32;y0=t1;}
{fv=__builtin_add_overflow(a,((i64)y0*8<<9),&a);fz=fe=a;}
goto L12f;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.x1=x1;S.y0=y0;S.r4=r4;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;x1=S.x1;y0=S.y0;r4=S.r4;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_14e_2(State& S){
i64 a=S.a;int x0=S.x0;int x1=S.x1;int y0=S.y0;u32 r4=S.r4;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L14e;
L12f:;{int t1=sx(r4);X[0x2c9d1]=t1;}
{int t1=lim(a);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r4=(t1)&0xffffff;}
{{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}


{u32 t1=r4;int t2=X[aty(t1)];r4=(r4+1)&0xffffff;x0=t2;}
{int t1=sx(a>>8);a=((i64)x0<<32);x1=t1;}
{int t1=X[aty(r4)];fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;x0=t1;}
{int t1=X[0x2c9d1];fv=__builtin_add_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;r4=(t1)&0xffffff;}
SPILL;return;
L14e:;{SPILL;f_144_1(S);FILL;}
{int t1=lim(a);a=(i64)(182747)<<32;y0=t1;}
{fv=__builtin_add_overflow(a,((i64)y0*8<<9),&a);fz=fe=a;}
goto L12f;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.x1=x1;S.y0=y0;S.r4=r4;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;x1=S.x1;y0=S.y0;r4=S.r4;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_153_2(State& S){
i64 a=S.a;int x0=S.x0;int x1=S.x1;int y0=S.y0;u32 r4=S.r4;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L153;
L12f:;{int t1=sx(r4);X[0x2c9d1]=t1;}
{int t1=lim(a);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r4=(t1)&0xffffff;}
{{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}


{u32 t1=r4;int t2=X[aty(t1)];r4=(r4+1)&0xffffff;x0=t2;}
{int t1=sx(a>>8);a=((i64)x0<<32);x1=t1;}
{int t1=X[aty(r4)];fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;x0=t1;}
{int t1=X[0x2c9d1];fv=__builtin_add_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;r4=(t1)&0xffffff;}
SPILL;return;
L153:;{SPILL;f_144_1(S);FILL;}
{int t1=lim(a);a=(i64)(182742)<<32;y0=t1;}
{fv=__builtin_add_overflow(a,((i64)y0*4<<9),&a);fz=fe=a;}
goto L12f;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.x1=x1;S.y0=y0;S.r4=r4;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;x1=S.x1;y0=S.y0;r4=S.r4;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_158_2(State& S){
i64 a=S.a;int x0=S.x0;int x1=S.x1;int y0=S.y0;u32 r4=S.r4;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L158;
L12f:;{int t1=sx(r4);X[0x2c9d1]=t1;}
{int t1=lim(a);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r4=(t1)&0xffffff;}
{{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}


{u32 t1=r4;int t2=X[aty(t1)];r4=(r4+1)&0xffffff;x0=t2;}
{int t1=sx(a>>8);a=((i64)x0<<32);x1=t1;}
{int t1=X[aty(r4)];fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;x0=t1;}
{int t1=X[0x2c9d1];fv=__builtin_add_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;r4=(t1)&0xffffff;}
SPILL;return;
L158:;{SPILL;f_144_1(S);FILL;}
{int t1=lim(a);a=(i64)(182751)<<32;y0=t1;}
{fv=__builtin_add_overflow(a,((i64)y0*4<<9),&a);fz=fe=a;}
goto L12f;
}
#undef SPILL
#undef FILL
#define SPILL S.r2=r2;S.m2=m2;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL r2=S.r2;m2=S.m2;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_15d_1(State& S){
u32 r2=S.r2;u32 m2=S.m2;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{int t1=Y[0x8e7];r2=(t1)&0xffffff;}



SPILL;S.call(r2,1);return;
}
#undef SPILL
#undef FILL
#define SPILL S.r2=r2;S.m2=m2;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL r2=S.r2;m2=S.m2;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_15d_2(State& S){
u32 r2=S.r2;u32 m2=S.m2;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{int t1=Y[0x8e7];r2=(t1)&0xffffff;}



SPILL;S.call(r2,2);return;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_163_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{int v=S.pread(0xffffd5);fc=v>>0&1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_166_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{int v=S.pread(0xffffd5);fc=v>>0&1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.x0=x0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL x0=S.x0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_169_2(State& S){
int x0=S.x0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{int v=S.pread(0xffff8b);fc=v>>0&1;}
{int t1=x0;X[0x8e8]=t1;}
{int t1=X[0x8e6];x0=t1;}
{int t1=x0;;}
{x0=852326;}
{}
{int v=S.pread(0xffff8b);fc=v>>0&1;}
{int t1=X[0x8e8];x0=t1;}
{int v=S.pread(0xffffd5);fc=v>>0&1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_17c_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{int v=S.pread(0xffffd5);fc=v>>1&1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_17f_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{int v=S.pread(0xffffd5);fc=v>>1&1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.x0=x0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL x0=S.x0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_182_2(State& S){
int x0=S.x0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{int v=S.pread(0xffff87);fc=v>>0&1;}
{int t1=x0;X[0x8e8]=t1;}
{int t1=Y[0x8e6];x0=t1;}
{int t1=x0;;}
{x0=852351;}
{}
{x0=852354;}
{}
{int v=S.pread(0xffff87);fc=v>>0&1;}
{int t1=X[0x8e8];x0=t1;}
{int v=S.pread(0xffffd5);fc=v>>1&1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.y0=y0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;y0=S.y0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_199_2(State& S){
i64 a=S.a;i64 b=S.b;int y0=S.y0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L199;
L128:;SPILL;return;
L199:;{int t1=lim(a);y0=t1;}
{b=-((i64)y0*8192<<9);fv=0;fz=fe=b;}
;
{{u64 q=((i64)1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}


{int t1=lim(b);}



;
{int t1=X[0x2ec99];a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;}
if(fz==0)goto L128;
{int v=S.pread(0xffff8f);fc=v>>1&1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.r2=r2;S.m1=m1;S.m2=m2;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;r2=S.r2;m1=S.m1;m2=S.m2;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_1ad(State& S){
i64 a=S.a;i64 b=S.b;u32 r2=S.r2;u32 m1=S.m1;u32 m2=S.m2;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc1b5=0;
{r2=(242048)&0xffffff;}
{m2=(3)&0xffffff;}



{u32 t1=r2;int t2=X[atx(t1)];r2=modu(r2,sx(1),0x3);a=(i64)(t2)<<32;}
{int t1=X[atx(r2)];b=(i64)(t1)<<32;}
lc1b5=4;if(!lc1b5)goto L1ba;
L1b7:;{u32 t1=r2;int t2=X[atx(t1)];r2=modu(r2,sx(1),0x3);{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t2)<<32;}

{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;set1(a,(s<<1)|fc);fc=s>>23;}fz=sx(a>>32);fv=0;X[tox(r2)]=t1;} E1b5:if(--lc1b5>0)goto L1b7;
L1ba:;{set1(a,~(int)(a>>32));fz=sx(a>>32);fv=0;}

{int v=sx(a>>32);fc=v>>9&1;set1(a,sx(v^0x200));}

{int t1=sx(a>>32);u32 t2=r2;r2=modu(r2,sx(1),0x3);X[tox(t2)]=t1;}
{int t1=sx(a>>32);X[0x2cc24]=t1;}
{int t1=sx(m1);m2=(t1)&0xffffff;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.n0=n0;S.n2=n2;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;n0=S.n0;n2=S.n2;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_1c3_1(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 n0=S.n0;u32 n2=S.n2;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{u32 t1=r4;{u32&r=t1;r=(r+0x2f)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{int t1=X[0x3];fz=fe=a;fv=0;r5=(t1)&0xffffff;}
if(fz!=0)goto L2940c;
{u32 t1=r0;{u32&r=t1;r=(r+1)&0xffffff;}r1=((int)t1)&0xffffff;}
{int t1=X[atx(r0)],t2=X[aty(r0)];b=((i64)t1<<32)|((i64)(t2&0xffffff)<<8);}
{n0=(3)&0xffffff;}

{int t1=X[atx(r1)];r2=(t1)&0xffffff;}
{SPILL;f_121_1(S);FILL;}
{u32 t1=r1;{u32&r=t1;r=(r+1)&0xffffff;}r4=((int)t1)&0xffffff;}
{u32 t1=r2;{u32&r=t1;r=(r+n2)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{int t1=X[atx(r2)];fz=fe=a;fv=0;x1=t1;}
if((fz<0)!=fv)goto L1f5;
{int t1=X[0x2cac1];a=((i64)x1<<32);y0=t1;}
{{i64 s=a;int n=(y0&63);fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
if((fz!=0&&(fz<0)==fv))goto L1ec;
if(fz==0)goto L212;
{int t1=lim(a);x0=t1;}
{int t1=lim(b);y0=t1;}
{int t1=sx(r2);a=(i64)(t1)<<32;}
{{u64 q=((i64)2288<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0){SPILL;f_1e9_1(S);FILL;}
{{u64 q=((i64)2290<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0){SPILL;f_1e9_1(S);FILL;}
{u32 t1=r2;{u32&r=t1;r=(r+n2)&0xffffff;}int t2=X[aty(t1)];fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x1=t2;}
{{u64 q=((i64)x1<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;x0=0;}
if((fz!=0&&(fz<0)==fv))goto L1e7;
{int t1=x1,t2=x0;X[tox(r0)]=t1;X[toy(r0)]=t2;}
{r2=(r2+1)&0xffffff;}
{int t1=sx(r2);X[tox(r1)]=t1;}
goto L212;
L1e7:;{i64 qt1=lim48(b,0);int t1=(int)(qt1>>24),t2=sx(qt1);X[tox(r0)]=t1;X[toy(r0)]=t2;}
goto L212;
L1ec:;{u32 t1=r2;{u32&r=t1;r=(r+n2)&0xffffff;}int t2=X[aty(t1)];{u64 q=a;b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x1=t2;}
{{u64 q=((i64)x1<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;x0=0;}
if((fz<0)!=fv)goto L1f3;
{int t1=x1,t2=x0;X[tox(r0)]=t1;X[toy(r0)]=t2;}
{r2=(r2+1)&0xffffff;}
{int t1=sx(r2);X[tox(r1)]=t1;}
goto L212;
L1f3:;{i64 qt1=lim48(b,0);int t1=(int)(qt1>>24),t2=sx(qt1);X[tox(r0)]=t1;X[toy(r0)]=t2;}
goto L212;
L1f5:;{int t1=X[aty(r1)];b=(i64)(t1)<<32;}
{fz=fe=b;fv=0;b=(i64)(-1048576)<<32;}
if(fz!=0)goto L205;
{r4=(r4+1)&0xffffff;{u64 q=b;fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0)goto L200;
{bool c=(x1>>23&1);if(c)goto L212;}
{int t1=lim(b);u32 t2=r1;r1=(r1+1)&0xffffff;a=((i64)x1<<32);X[toy(t2)]=t1;}

{i64 qt1=lim48(a,0);int t1=(int)(qt1>>24),t2=sx(qt1);X[tox(r1)]=t1;X[toy(r1)]=t2;}
goto L212;
L200:;{int t1=sx(r2);a=(i64)(t1)<<32;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}

{int t1=lim(a);X[tox(r1)]=t1;}
goto L212;
L205:;{int t1=X[atx(r4)],t2=X[aty(r4)];a=((i64)t1<<32)|((i64)(t2&0xffffff)<<8);}
{b=(i64)(1)<<32;}
{int t1=X[0x2cac1];y0=t1;}
{{i64 s=b;int n=(y0&63);fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{r2=(r2+1)&0xffffff;{u64 q=b;fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}

{i64 qt1=lim48(a,0);int t1=(int)(qt1>>24),t2=sx(qt1);X[tox(r4)]=t1;X[toy(r4)]=t2;}
if((fz<0)==fv)goto L212;
{x1=0;}
{int t1=x1;X[toy(r1)]=t1;}
{int t1=sx(r2);X[tox(r1)]=t1;}
L212:;{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+n0)&0xffffff;a=(i64)(t2)<<32;}
SPILL;return;
L2940c:;{int t1=X[0x2cac7];b=(i64)(t1)<<32;}
{int t1=lim(a);fz=fe=b;fv=0;r2=(t1)&0xffffff;}
if(fz==0){SPILL;f_29430_1(S);FILL;}
{int t1=X[0x2cac1];y0=t1;}
{u32 t1=r1;{u32&r=t1;r=(r-0x32)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{u32 t1=r1;{u32&r=t1;r=(r-0x31)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{{i64 s=a;int n=(y0&63);fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{{i64 s=a;int n=3;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{{i64 s=b;int n=(y0&63);fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{int t1=lim(a);y1=t1;}
{int t1=lim(b);x1=t1;}
{int t1=X[atx(r0)];y0=t1;}
{a=((i64)y0<<32);}
{fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;}
{int t1=X[aty(r0)];b=(i64)(t1)<<32;}
{int t1=lim(a);a=((i64)y0<<32);X[tox(r0)]=t1;}
{{u64 q=b;fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}

{int t1=lim(a);x0=t1;}
{fv=__builtin_add_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;}
{{u64 q=((i64)y0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz!=0&&(fz<0)==fv)){b=((i64)y0<<32);}

{int t1=lim(b);X[toy(r0)]=t1;}
{u32 t1=r4;{u32&r=t1;r=(r-0x31)&0xffffff;}int t2=X[aty(t1)];y1=t2;}
{y0=1048576;}
{int t1=lim(b);x0=t1;}
{a=((i64)x0*y1<<9);fv=0;fz=fe=a;}
{fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;}
{{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.n0=n0;S.n2=n2;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;n0=S.n0;n2=S.n2;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_1c8_1(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 n0=S.n0;u32 n2=S.n2;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{u32 t1=r0;{u32&r=t1;r=(r+1)&0xffffff;}r1=((int)t1)&0xffffff;}
{int t1=X[atx(r0)],t2=X[aty(r0)];b=((i64)t1<<32)|((i64)(t2&0xffffff)<<8);}
{n0=(3)&0xffffff;}

{int t1=X[atx(r1)];r2=(t1)&0xffffff;}
{SPILL;f_121_1(S);FILL;}
{u32 t1=r1;{u32&r=t1;r=(r+1)&0xffffff;}r4=((int)t1)&0xffffff;}
{u32 t1=r2;{u32&r=t1;r=(r+n2)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{int t1=X[atx(r2)];fz=fe=a;fv=0;x1=t1;}
if((fz<0)!=fv)goto L1f5;
{int t1=X[0x2cac1];a=((i64)x1<<32);y0=t1;}
{{i64 s=a;int n=(y0&63);fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
if((fz!=0&&(fz<0)==fv))goto L1ec;
if(fz==0)goto L212;
{int t1=lim(a);x0=t1;}
{int t1=lim(b);y0=t1;}
{int t1=sx(r2);a=(i64)(t1)<<32;}
{{u64 q=((i64)2288<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0){SPILL;f_1e9_1(S);FILL;}
{{u64 q=((i64)2290<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0){SPILL;f_1e9_1(S);FILL;}
{u32 t1=r2;{u32&r=t1;r=(r+n2)&0xffffff;}int t2=X[aty(t1)];fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x1=t2;}
{{u64 q=((i64)x1<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;x0=0;}
if((fz!=0&&(fz<0)==fv))goto L1e7;
{int t1=x1,t2=x0;X[tox(r0)]=t1;X[toy(r0)]=t2;}
{r2=(r2+1)&0xffffff;}
{int t1=sx(r2);X[tox(r1)]=t1;}
goto L212;
L1e7:;{i64 qt1=lim48(b,0);int t1=(int)(qt1>>24),t2=sx(qt1);X[tox(r0)]=t1;X[toy(r0)]=t2;}
goto L212;
L1ec:;{u32 t1=r2;{u32&r=t1;r=(r+n2)&0xffffff;}int t2=X[aty(t1)];{u64 q=a;b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x1=t2;}
{{u64 q=((i64)x1<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;x0=0;}
if((fz<0)!=fv)goto L1f3;
{int t1=x1,t2=x0;X[tox(r0)]=t1;X[toy(r0)]=t2;}
{r2=(r2+1)&0xffffff;}
{int t1=sx(r2);X[tox(r1)]=t1;}
goto L212;
L1f3:;{i64 qt1=lim48(b,0);int t1=(int)(qt1>>24),t2=sx(qt1);X[tox(r0)]=t1;X[toy(r0)]=t2;}
goto L212;
L1f5:;{int t1=X[aty(r1)];b=(i64)(t1)<<32;}
{fz=fe=b;fv=0;b=(i64)(-1048576)<<32;}
if(fz!=0)goto L205;
{r4=(r4+1)&0xffffff;{u64 q=b;fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0)goto L200;
{bool c=(x1>>23&1);if(c)goto L212;}
{int t1=lim(b);u32 t2=r1;r1=(r1+1)&0xffffff;a=((i64)x1<<32);X[toy(t2)]=t1;}

{i64 qt1=lim48(a,0);int t1=(int)(qt1>>24),t2=sx(qt1);X[tox(r1)]=t1;X[toy(r1)]=t2;}
goto L212;
L200:;{int t1=sx(r2);a=(i64)(t1)<<32;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}

{int t1=lim(a);X[tox(r1)]=t1;}
goto L212;
L205:;{int t1=X[atx(r4)],t2=X[aty(r4)];a=((i64)t1<<32)|((i64)(t2&0xffffff)<<8);}
{b=(i64)(1)<<32;}
{int t1=X[0x2cac1];y0=t1;}
{{i64 s=b;int n=(y0&63);fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{r2=(r2+1)&0xffffff;{u64 q=b;fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}

{i64 qt1=lim48(a,0);int t1=(int)(qt1>>24),t2=sx(qt1);X[tox(r4)]=t1;X[toy(r4)]=t2;}
if((fz<0)==fv)goto L212;
{x1=0;}
{int t1=x1;X[toy(r1)]=t1;}
{int t1=sx(r2);X[tox(r1)]=t1;}
L212:;{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+n0)&0xffffff;a=(i64)(t2)<<32;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.r0=r0;S.n0=n0;S.m0=m0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;r0=S.r0;n0=S.n0;m0=S.m0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_1e7_2(State& S){
i64 a=S.a;i64 b=S.b;u32 r0=S.r0;u32 n0=S.n0;u32 m0=S.m0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{i64 qt1=lim48(b,0);int t1=(int)(qt1>>24),t2=sx(qt1);X[tox(r0)]=t1;X[toy(r0)]=t2;}
goto L212;
L212:;{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+n0)&0xffffff;a=(i64)(t2)<<32;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.b=b;S.x0=x0;S.y0=y0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL b=S.b;x0=S.x0;y0=S.y0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_1e9_1(State& S){
i64 b=S.b;int x0=S.x0;int y0=S.y0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{fv=__builtin_sub_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;}
{{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.r0=r0;S.r1=r1;S.r2=r2;S.n0=n0;S.n2=n2;S.m0=m0;S.m1=m1;S.m2=m2;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;r0=S.r0;r1=S.r1;r2=S.r2;n0=S.n0;n2=S.n2;m0=S.m0;m1=S.m1;m2=S.m2;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_1ec_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 n0=S.n0;u32 n2=S.n2;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{u32 t1=r2;{u32&r=t1;r=(r+n2)&0xffffff;}int t2=X[aty(t1)];{u64 q=a;b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x1=t2;}
{{u64 q=((i64)x1<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;x0=0;}
if((fz<0)!=fv)goto L1f3;
{int t1=x1,t2=x0;X[tox(r0)]=t1;X[toy(r0)]=t2;}
{r2=(r2+1)&0xffffff;}
{int t1=sx(r2);X[tox(r1)]=t1;}
goto L212;
L1f3:;{i64 qt1=lim48(b,0);int t1=(int)(qt1>>24),t2=sx(qt1);X[tox(r0)]=t1;X[toy(r0)]=t2;}
goto L212;
L212:;{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+n0)&0xffffff;a=(i64)(t2)<<32;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.r0=r0;S.n0=n0;S.m0=m0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;r0=S.r0;n0=S.n0;m0=S.m0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_1f3_2(State& S){
i64 a=S.a;i64 b=S.b;u32 r0=S.r0;u32 n0=S.n0;u32 m0=S.m0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{i64 qt1=lim48(b,0);int t1=(int)(qt1>>24),t2=sx(qt1);X[tox(r0)]=t1;X[toy(r0)]=t2;}
goto L212;
L212:;{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+n0)&0xffffff;a=(i64)(t2)<<32;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x1=x1;S.y0=y0;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.n0=n0;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x1=S.x1;y0=S.y0;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;n0=S.n0;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_1f5_2(State& S){
i64 a=S.a;i64 b=S.b;int x1=S.x1;int y0=S.y0;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 n0=S.n0;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{int t1=X[aty(r1)];b=(i64)(t1)<<32;}
{fz=fe=b;fv=0;b=(i64)(-1048576)<<32;}
if(fz!=0)goto L205;
{r4=(r4+1)&0xffffff;{u64 q=b;fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0)goto L200;
{bool c=(x1>>23&1);if(c)goto L212;}
{int t1=lim(b);u32 t2=r1;r1=(r1+1)&0xffffff;a=((i64)x1<<32);X[toy(t2)]=t1;}

{i64 qt1=lim48(a,0);int t1=(int)(qt1>>24),t2=sx(qt1);X[tox(r1)]=t1;X[toy(r1)]=t2;}
goto L212;
L200:;{int t1=sx(r2);a=(i64)(t1)<<32;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}

{int t1=lim(a);X[tox(r1)]=t1;}
goto L212;
L205:;{int t1=X[atx(r4)],t2=X[aty(r4)];a=((i64)t1<<32)|((i64)(t2&0xffffff)<<8);}
{b=(i64)(1)<<32;}
{int t1=X[0x2cac1];y0=t1;}
{{i64 s=b;int n=(y0&63);fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{r2=(r2+1)&0xffffff;{u64 q=b;fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}

{i64 qt1=lim48(a,0);int t1=(int)(qt1>>24),t2=sx(qt1);X[tox(r4)]=t1;X[toy(r4)]=t2;}
if((fz<0)==fv)goto L212;
{x1=0;}
{int t1=x1;X[toy(r1)]=t1;}
{int t1=sx(r2);X[tox(r1)]=t1;}
L212:;{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+n0)&0xffffff;a=(i64)(t2)<<32;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x1=x1;S.r0=r0;S.r1=r1;S.r2=r2;S.n0=n0;S.m0=m0;S.m1=m1;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x1=S.x1;r0=S.r0;r1=S.r1;r2=S.r2;n0=S.n0;m0=S.m0;m1=S.m1;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_200_2(State& S){
i64 a=S.a;int x1=S.x1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 n0=S.n0;u32 m0=S.m0;u32 m1=S.m1;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{int t1=sx(r2);a=(i64)(t1)<<32;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}

{int t1=lim(a);X[tox(r1)]=t1;}
goto L212;
L212:;{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+n0)&0xffffff;a=(i64)(t2)<<32;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x1=x1;S.y0=y0;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.n0=n0;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x1=S.x1;y0=S.y0;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;n0=S.n0;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_205_2(State& S){
i64 a=S.a;i64 b=S.b;int x1=S.x1;int y0=S.y0;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 n0=S.n0;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{int t1=X[atx(r4)],t2=X[aty(r4)];a=((i64)t1<<32)|((i64)(t2&0xffffff)<<8);}
{b=(i64)(1)<<32;}
{int t1=X[0x2cac1];y0=t1;}
{{i64 s=b;int n=(y0&63);fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{r2=(r2+1)&0xffffff;{u64 q=b;fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}

{i64 qt1=lim48(a,0);int t1=(int)(qt1>>24),t2=sx(qt1);X[tox(r4)]=t1;X[toy(r4)]=t2;}
if((fz<0)==fv)goto L212;
{x1=0;}
{int t1=x1;X[toy(r1)]=t1;}
{int t1=sx(r2);X[tox(r1)]=t1;}
L212:;{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+n0)&0xffffff;a=(i64)(t2)<<32;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.y0=y0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;y0=S.y0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_214_2(State& S){
i64 a=S.a;int x0=S.x0;int y0=S.y0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{SPILL;f_140_1(S);FILL;}
{a=(i64)(183371)<<32;}
{fv=__builtin_add_overflow(a,((i64)y0*32<<9),&a);fz=fe=a;}
{SPILL;f_12f_1(S);FILL;}
{int t1=X[0x2ca0a];int t2=lim(a);x0=t1;y0=t2;}
{a=((i64)y0*x0<<9);fv=0;fz=fe=a;}
{{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.y0=y0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;y0=S.y0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_21e_2(State& S){
i64 a=S.a;int x0=S.x0;int y0=S.y0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{SPILL;f_140_1(S);FILL;}
{a=(i64)(183371)<<32;}
{fv=__builtin_add_overflow(a,((i64)y0*32<<9),&a);fz=fe=a;}
{fv=__builtin_add_overflow(a,((i64)y0*4<<9),&a);fz=fe=a;}
{SPILL;f_12f_1(S);FILL;}
{int t1=X[0x2ca0a];int t2=lim(a);x0=t1;y0=t2;}
{a=((i64)y0*x0<<9);fv=0;fz=fe=a;}
{{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.n1=n1;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;n1=S.n1;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_229_1(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 n1=S.n1;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{r1=(r1+n1)&0xffffff;}
{SPILL;f_119(S);FILL;}
{u32 t1=r4;{u32&r=t1;r=(r+0x3)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{fz=fe=a;fv=0;}
if(fz!=0){SPILL;f_29667_1(S);FILL;}
{u32 t1=r1;{u32&r=t1;r=(r+0x5)&0xffffff;}r0=((int)t1)&0xffffff;}
{u32 t1=r4;{u32&r=t1;r=(r+0x5)&0xffffff;}r5=((int)t1)&0xffffff;}
goto L232;
L232:;{u32 t1=r4;{u32&r=t1;r=(r+0x3)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{fz=fe=a;fv=0;}
if(fz==0)goto L23e;
{SPILL;f_2967c_1(S);FILL;}
{u32 t1=r1;{u32&r=t1;r=(r+0x4)&0xffffff;}int t2=X[atx(t1)];x1=t2;}
{int t1=Y[0x8e9];b=0;fz=fe=0;fv=0;y1=t1;}
{r1=(r1+1)&0xffffff;a=((i64)y1*x1<<9);fv=0;fz=fe=a;}
{int t1=lim(b);u32 t2=r5;{u32&r=t2;r=(r+0x1)&0xffffff;}X[toy(t2)]=t1;}
{int t1=lim(a);x1=t1;}
goto L23f;
L23e:;{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;x1=t2;}
L23f:;{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r5;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r5=(r5+1)&0xffffff;x0=t2;y0=t4;}
{int t1=X[aty(r5)];b=((i64)x1*x0<<9);fv=0;fz=fe=b;y0=t1;}
{fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;y1=131072;}
{u32 t1=r4;{u32&r=t1;r=(r+0x1)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{int t1=X[atx(r0)];{u64 q=((i64)y1<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;a=(i64)(t1)<<32;}
{bool c=(x0>>17&1);if(c)goto L247;}
if((fz!=0&&(fz<0)==fv)){b=((i64)y1<<32);}
L247:;{int t1=X[0x2cac1];y0=t1;}
{{i64 s=b;int n=(y0&63);fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1-1)&0xffffff;r2=(t2)&0xffffff;}
{bool c=(x0>>17&1);if(c)goto L256;}
y1=0x80000|(((fe>>55)!=(fe>>63))<<5)|fc|fv<<1|(fz==0)<<2|(fz<0)<<3;
{u32 t1=r4;{u32&r=t1;r=(r+0x2)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{int t1=sx(a>>32);X[tox(r0)]=t1;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;a=(i64)(t2)<<32;}
{int t1=X[aty(r4)];{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t1)<<32;}
{x1=0;}
{int t1=sx(a>>32);a=(i64)(t1)<<32;}
SPILL;S.call(r2,1);return;
L256:;{y1=0;}
{u32 t1=r4;{u32&r=t1;r=(r+0x2)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{int t1=lim(a);X[tox(r0)]=t1;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;a=(i64)(t2)<<32;}
{int t1=X[aty(r4)];{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t1)<<32;}
{x1=0;}
{int t1=sx(a>>32);a=(i64)(t1)<<32;}
{S.ret=0x25e;SPILL;S.call(r2,1);if(S.skip){S.skip=0;return;}FILL;}
{a=b;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.n1=n1;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;n1=S.n1;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_229_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 n1=S.n1;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{r1=(r1+n1)&0xffffff;}
{SPILL;f_119(S);FILL;}
{u32 t1=r4;{u32&r=t1;r=(r+0x3)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{fz=fe=a;fv=0;}
if(fz!=0){SPILL;f_29667_1(S);FILL;}
{u32 t1=r1;{u32&r=t1;r=(r+0x5)&0xffffff;}r0=((int)t1)&0xffffff;}
{u32 t1=r4;{u32&r=t1;r=(r+0x5)&0xffffff;}r5=((int)t1)&0xffffff;}
goto L232;
L232:;{u32 t1=r4;{u32&r=t1;r=(r+0x3)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{fz=fe=a;fv=0;}
if(fz==0)goto L23e;
{SPILL;f_2967c_2(S);FILL;}
{u32 t1=r1;{u32&r=t1;r=(r+0x4)&0xffffff;}int t2=X[atx(t1)];x1=t2;}
{int t1=Y[0x8e9];b=0;fz=fe=0;fv=0;y1=t1;}
{r1=(r1+1)&0xffffff;a=((i64)y1*x1<<9);fv=0;fz=fe=a;}
{int t1=lim(b);u32 t2=r5;{u32&r=t2;r=(r+0x1)&0xffffff;}X[toy(t2)]=t1;}
{int t1=lim(a);x1=t1;}
goto L23f;
L23e:;{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;x1=t2;}
L23f:;{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r5;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r5=(r5+1)&0xffffff;x0=t2;y0=t4;}
{int t1=X[aty(r5)];b=((i64)x1*x0<<9);fv=0;fz=fe=b;y0=t1;}
{fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;y1=131072;}
{u32 t1=r4;{u32&r=t1;r=(r+0x1)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{int t1=X[atx(r0)];{u64 q=((i64)y1<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;a=(i64)(t1)<<32;}
{bool c=(x0>>17&1);if(c)goto L247;}
if((fz!=0&&(fz<0)==fv)){b=((i64)y1<<32);}
L247:;{int t1=X[0x2cac1];y0=t1;}
{{i64 s=b;int n=(y0&63);fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1-1)&0xffffff;r2=(t2)&0xffffff;}
{bool c=(x0>>17&1);if(c)goto L256;}
y1=0x80000|(((fe>>55)!=(fe>>63))<<5)|fc|fv<<1|(fz==0)<<2|(fz<0)<<3;
{u32 t1=r4;{u32&r=t1;r=(r+0x2)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{int t1=sx(a>>32);X[tox(r0)]=t1;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;a=(i64)(t2)<<32;}
{int t1=X[aty(r4)];{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t1)<<32;}
{x1=0;}
{int t1=sx(a>>32);a=(i64)(t1)<<32;}
SPILL;S.call(r2,2);return;
L256:;{y1=0;}
{u32 t1=r4;{u32&r=t1;r=(r+0x2)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{int t1=lim(a);X[tox(r0)]=t1;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;a=(i64)(t2)<<32;}
{int t1=X[aty(r4)];{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t1)<<32;}
{x1=0;}
{int t1=sx(a>>32);a=(i64)(t1)<<32;}
{S.ret=0x25e;SPILL;S.call(r2,2);if(S.skip){S.skip=0;return;}FILL;}
{a=b;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_22f_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{u32 t1=r1;{u32&r=t1;r=(r+0x5)&0xffffff;}r0=((int)t1)&0xffffff;}
{u32 t1=r4;{u32&r=t1;r=(r+0x5)&0xffffff;}r5=((int)t1)&0xffffff;}
goto L232;
L232:;{u32 t1=r4;{u32&r=t1;r=(r+0x3)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{fz=fe=a;fv=0;}
if(fz==0)goto L23e;
{SPILL;f_2967c_2(S);FILL;}
{u32 t1=r1;{u32&r=t1;r=(r+0x4)&0xffffff;}int t2=X[atx(t1)];x1=t2;}
{int t1=Y[0x8e9];b=0;fz=fe=0;fv=0;y1=t1;}
{r1=(r1+1)&0xffffff;a=((i64)y1*x1<<9);fv=0;fz=fe=a;}
{int t1=lim(b);u32 t2=r5;{u32&r=t2;r=(r+0x1)&0xffffff;}X[toy(t2)]=t1;}
{int t1=lim(a);x1=t1;}
goto L23f;
L23e:;{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;x1=t2;}
L23f:;{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r5;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r5=(r5+1)&0xffffff;x0=t2;y0=t4;}
{int t1=X[aty(r5)];b=((i64)x1*x0<<9);fv=0;fz=fe=b;y0=t1;}
{fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;y1=131072;}
{u32 t1=r4;{u32&r=t1;r=(r+0x1)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{int t1=X[atx(r0)];{u64 q=((i64)y1<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;a=(i64)(t1)<<32;}
{bool c=(x0>>17&1);if(c)goto L247;}
if((fz!=0&&(fz<0)==fv)){b=((i64)y1<<32);}
L247:;{int t1=X[0x2cac1];y0=t1;}
{{i64 s=b;int n=(y0&63);fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1-1)&0xffffff;r2=(t2)&0xffffff;}
{bool c=(x0>>17&1);if(c)goto L256;}
y1=0x80000|(((fe>>55)!=(fe>>63))<<5)|fc|fv<<1|(fz==0)<<2|(fz<0)<<3;
{u32 t1=r4;{u32&r=t1;r=(r+0x2)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{int t1=sx(a>>32);X[tox(r0)]=t1;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;a=(i64)(t2)<<32;}
{int t1=X[aty(r4)];{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t1)<<32;}
{x1=0;}
{int t1=sx(a>>32);a=(i64)(t1)<<32;}
SPILL;S.call(r2,2);return;
L256:;{y1=0;}
{u32 t1=r4;{u32&r=t1;r=(r+0x2)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{int t1=lim(a);X[tox(r0)]=t1;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;a=(i64)(t2)<<32;}
{int t1=X[aty(r4)];{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t1)<<32;}
{x1=0;}
{int t1=sx(a>>32);a=(i64)(t1)<<32;}
{S.ret=0x25e;SPILL;S.call(r2,2);if(S.skip){S.skip=0;return;}FILL;}
{a=b;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_231_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L232;
L232:;{u32 t1=r4;{u32&r=t1;r=(r+0x3)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{fz=fe=a;fv=0;}
if(fz==0)goto L23e;
{SPILL;f_2967c_2(S);FILL;}
{u32 t1=r1;{u32&r=t1;r=(r+0x4)&0xffffff;}int t2=X[atx(t1)];x1=t2;}
{int t1=Y[0x8e9];b=0;fz=fe=0;fv=0;y1=t1;}
{r1=(r1+1)&0xffffff;a=((i64)y1*x1<<9);fv=0;fz=fe=a;}
{int t1=lim(b);u32 t2=r5;{u32&r=t2;r=(r+0x1)&0xffffff;}X[toy(t2)]=t1;}
{int t1=lim(a);x1=t1;}
goto L23f;
L23e:;{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;x1=t2;}
L23f:;{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r5;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r5=(r5+1)&0xffffff;x0=t2;y0=t4;}
{int t1=X[aty(r5)];b=((i64)x1*x0<<9);fv=0;fz=fe=b;y0=t1;}
{fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;y1=131072;}
{u32 t1=r4;{u32&r=t1;r=(r+0x1)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{int t1=X[atx(r0)];{u64 q=((i64)y1<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;a=(i64)(t1)<<32;}
{bool c=(x0>>17&1);if(c)goto L247;}
if((fz!=0&&(fz<0)==fv)){b=((i64)y1<<32);}
L247:;{int t1=X[0x2cac1];y0=t1;}
{{i64 s=b;int n=(y0&63);fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1-1)&0xffffff;r2=(t2)&0xffffff;}
{bool c=(x0>>17&1);if(c)goto L256;}
y1=0x80000|(((fe>>55)!=(fe>>63))<<5)|fc|fv<<1|(fz==0)<<2|(fz<0)<<3;
{u32 t1=r4;{u32&r=t1;r=(r+0x2)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{int t1=sx(a>>32);X[tox(r0)]=t1;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;a=(i64)(t2)<<32;}
{int t1=X[aty(r4)];{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t1)<<32;}
{x1=0;}
{int t1=sx(a>>32);a=(i64)(t1)<<32;}
SPILL;S.call(r2,2);return;
L256:;{y1=0;}
{u32 t1=r4;{u32&r=t1;r=(r+0x2)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{int t1=lim(a);X[tox(r0)]=t1;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;a=(i64)(t2)<<32;}
{int t1=X[aty(r4)];{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t1)<<32;}
{x1=0;}
{int t1=sx(a>>32);a=(i64)(t1)<<32;}
{S.ret=0x25e;SPILL;S.call(r2,2);if(S.skip){S.skip=0;return;}FILL;}
{a=b;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_232_1(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{u32 t1=r4;{u32&r=t1;r=(r+0x3)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{fz=fe=a;fv=0;}
if(fz==0)goto L23e;
{SPILL;f_2967c_1(S);FILL;}
{u32 t1=r1;{u32&r=t1;r=(r+0x4)&0xffffff;}int t2=X[atx(t1)];x1=t2;}
{int t1=Y[0x8e9];b=0;fz=fe=0;fv=0;y1=t1;}
{r1=(r1+1)&0xffffff;a=((i64)y1*x1<<9);fv=0;fz=fe=a;}
{int t1=lim(b);u32 t2=r5;{u32&r=t2;r=(r+0x1)&0xffffff;}X[toy(t2)]=t1;}
{int t1=lim(a);x1=t1;}
goto L23f;
L23e:;{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;x1=t2;}
L23f:;{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r5;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r5=(r5+1)&0xffffff;x0=t2;y0=t4;}
{int t1=X[aty(r5)];b=((i64)x1*x0<<9);fv=0;fz=fe=b;y0=t1;}
{fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;y1=131072;}
{u32 t1=r4;{u32&r=t1;r=(r+0x1)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{int t1=X[atx(r0)];{u64 q=((i64)y1<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;a=(i64)(t1)<<32;}
{bool c=(x0>>17&1);if(c)goto L247;}
if((fz!=0&&(fz<0)==fv)){b=((i64)y1<<32);}
L247:;{int t1=X[0x2cac1];y0=t1;}
{{i64 s=b;int n=(y0&63);fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1-1)&0xffffff;r2=(t2)&0xffffff;}
{bool c=(x0>>17&1);if(c)goto L256;}
y1=0x80000|(((fe>>55)!=(fe>>63))<<5)|fc|fv<<1|(fz==0)<<2|(fz<0)<<3;
{u32 t1=r4;{u32&r=t1;r=(r+0x2)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{int t1=sx(a>>32);X[tox(r0)]=t1;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;a=(i64)(t2)<<32;}
{int t1=X[aty(r4)];{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t1)<<32;}
{x1=0;}
{int t1=sx(a>>32);a=(i64)(t1)<<32;}
SPILL;S.call(r2,1);return;
L256:;{y1=0;}
{u32 t1=r4;{u32&r=t1;r=(r+0x2)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{int t1=lim(a);X[tox(r0)]=t1;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;a=(i64)(t2)<<32;}
{int t1=X[aty(r4)];{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t1)<<32;}
{x1=0;}
{int t1=sx(a>>32);a=(i64)(t1)<<32;}
{S.ret=0x25e;SPILL;S.call(r2,1);if(S.skip){S.skip=0;return;}FILL;}
{a=b;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_232_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{u32 t1=r4;{u32&r=t1;r=(r+0x3)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{fz=fe=a;fv=0;}
if(fz==0)goto L23e;
{SPILL;f_2967c_2(S);FILL;}
{u32 t1=r1;{u32&r=t1;r=(r+0x4)&0xffffff;}int t2=X[atx(t1)];x1=t2;}
{int t1=Y[0x8e9];b=0;fz=fe=0;fv=0;y1=t1;}
{r1=(r1+1)&0xffffff;a=((i64)y1*x1<<9);fv=0;fz=fe=a;}
{int t1=lim(b);u32 t2=r5;{u32&r=t2;r=(r+0x1)&0xffffff;}X[toy(t2)]=t1;}
{int t1=lim(a);x1=t1;}
goto L23f;
L23e:;{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;x1=t2;}
L23f:;{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r5;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r5=(r5+1)&0xffffff;x0=t2;y0=t4;}
{int t1=X[aty(r5)];b=((i64)x1*x0<<9);fv=0;fz=fe=b;y0=t1;}
{fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;y1=131072;}
{u32 t1=r4;{u32&r=t1;r=(r+0x1)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{int t1=X[atx(r0)];{u64 q=((i64)y1<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;a=(i64)(t1)<<32;}
{bool c=(x0>>17&1);if(c)goto L247;}
if((fz!=0&&(fz<0)==fv)){b=((i64)y1<<32);}
L247:;{int t1=X[0x2cac1];y0=t1;}
{{i64 s=b;int n=(y0&63);fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1-1)&0xffffff;r2=(t2)&0xffffff;}
{bool c=(x0>>17&1);if(c)goto L256;}
y1=0x80000|(((fe>>55)!=(fe>>63))<<5)|fc|fv<<1|(fz==0)<<2|(fz<0)<<3;
{u32 t1=r4;{u32&r=t1;r=(r+0x2)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{int t1=sx(a>>32);X[tox(r0)]=t1;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;a=(i64)(t2)<<32;}
{int t1=X[aty(r4)];{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t1)<<32;}
{x1=0;}
{int t1=sx(a>>32);a=(i64)(t1)<<32;}
SPILL;S.call(r2,2);return;
L256:;{y1=0;}
{u32 t1=r4;{u32&r=t1;r=(r+0x2)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{int t1=lim(a);X[tox(r0)]=t1;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;a=(i64)(t2)<<32;}
{int t1=X[aty(r4)];{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t1)<<32;}
{x1=0;}
{int t1=sx(a>>32);a=(i64)(t1)<<32;}
{S.ret=0x25e;SPILL;S.call(r2,2);if(S.skip){S.skip=0;return;}FILL;}
{a=b;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_23e_1(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;x1=t2;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r5;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r5=(r5+1)&0xffffff;x0=t2;y0=t4;}
{int t1=X[aty(r5)];b=((i64)x1*x0<<9);fv=0;fz=fe=b;y0=t1;}
{fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;y1=131072;}
{u32 t1=r4;{u32&r=t1;r=(r+0x1)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{int t1=X[atx(r0)];{u64 q=((i64)y1<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;a=(i64)(t1)<<32;}
{bool c=(x0>>17&1);if(c)goto L247;}
if((fz!=0&&(fz<0)==fv)){b=((i64)y1<<32);}
L247:;{int t1=X[0x2cac1];y0=t1;}
{{i64 s=b;int n=(y0&63);fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1-1)&0xffffff;r2=(t2)&0xffffff;}
{bool c=(x0>>17&1);if(c)goto L256;}
y1=0x80000|(((fe>>55)!=(fe>>63))<<5)|fc|fv<<1|(fz==0)<<2|(fz<0)<<3;
{u32 t1=r4;{u32&r=t1;r=(r+0x2)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{int t1=sx(a>>32);X[tox(r0)]=t1;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;a=(i64)(t2)<<32;}
{int t1=X[aty(r4)];{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t1)<<32;}
{x1=0;}
{int t1=sx(a>>32);a=(i64)(t1)<<32;}
SPILL;S.call(r2,1);return;
L256:;{y1=0;}
{u32 t1=r4;{u32&r=t1;r=(r+0x2)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{int t1=lim(a);X[tox(r0)]=t1;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;a=(i64)(t2)<<32;}
{int t1=X[aty(r4)];{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t1)<<32;}
{x1=0;}
{int t1=sx(a>>32);a=(i64)(t1)<<32;}
{S.ret=0x25e;SPILL;S.call(r2,1);if(S.skip){S.skip=0;return;}FILL;}
{a=b;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_23e_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;x1=t2;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r5;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r5=(r5+1)&0xffffff;x0=t2;y0=t4;}
{int t1=X[aty(r5)];b=((i64)x1*x0<<9);fv=0;fz=fe=b;y0=t1;}
{fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;y1=131072;}
{u32 t1=r4;{u32&r=t1;r=(r+0x1)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{int t1=X[atx(r0)];{u64 q=((i64)y1<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;a=(i64)(t1)<<32;}
{bool c=(x0>>17&1);if(c)goto L247;}
if((fz!=0&&(fz<0)==fv)){b=((i64)y1<<32);}
L247:;{int t1=X[0x2cac1];y0=t1;}
{{i64 s=b;int n=(y0&63);fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1-1)&0xffffff;r2=(t2)&0xffffff;}
{bool c=(x0>>17&1);if(c)goto L256;}
y1=0x80000|(((fe>>55)!=(fe>>63))<<5)|fc|fv<<1|(fz==0)<<2|(fz<0)<<3;
{u32 t1=r4;{u32&r=t1;r=(r+0x2)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{int t1=sx(a>>32);X[tox(r0)]=t1;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;a=(i64)(t2)<<32;}
{int t1=X[aty(r4)];{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t1)<<32;}
{x1=0;}
{int t1=sx(a>>32);a=(i64)(t1)<<32;}
SPILL;S.call(r2,2);return;
L256:;{y1=0;}
{u32 t1=r4;{u32&r=t1;r=(r+0x2)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{int t1=lim(a);X[tox(r0)]=t1;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;a=(i64)(t2)<<32;}
{int t1=X[aty(r4)];{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t1)<<32;}
{x1=0;}
{int t1=sx(a>>32);a=(i64)(t1)<<32;}
{S.ret=0x25e;SPILL;S.call(r2,2);if(S.skip){S.skip=0;return;}FILL;}
{a=b;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_247_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{int t1=X[0x2cac1];y0=t1;}
{{i64 s=b;int n=(y0&63);fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1-1)&0xffffff;r2=(t2)&0xffffff;}
{bool c=(x0>>17&1);if(c)goto L256;}
y1=0x80000|(((fe>>55)!=(fe>>63))<<5)|fc|fv<<1|(fz==0)<<2|(fz<0)<<3;
{u32 t1=r4;{u32&r=t1;r=(r+0x2)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{int t1=sx(a>>32);X[tox(r0)]=t1;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;a=(i64)(t2)<<32;}
{int t1=X[aty(r4)];{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t1)<<32;}
{x1=0;}
{int t1=sx(a>>32);a=(i64)(t1)<<32;}
SPILL;S.call(r2,2);return;
L256:;{y1=0;}
{u32 t1=r4;{u32&r=t1;r=(r+0x2)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{int t1=lim(a);X[tox(r0)]=t1;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;a=(i64)(t2)<<32;}
{int t1=X[aty(r4)];{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t1)<<32;}
{x1=0;}
{int t1=sx(a>>32);a=(i64)(t1)<<32;}
{S.ret=0x25e;SPILL;S.call(r2,2);if(S.skip){S.skip=0;return;}FILL;}
{a=b;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y1=y1;S.r0=r0;S.r2=r2;S.r4=r4;S.m0=m0;S.m2=m2;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y1=S.y1;r0=S.r0;r2=S.r2;r4=S.r4;m0=S.m0;m2=S.m2;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_256_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y1=S.y1;u32 r0=S.r0;u32 r2=S.r2;u32 r4=S.r4;u32 m0=S.m0;u32 m2=S.m2;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{y1=0;}
{u32 t1=r4;{u32&r=t1;r=(r+0x2)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{int t1=lim(a);X[tox(r0)]=t1;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;a=(i64)(t2)<<32;}
{int t1=X[aty(r4)];{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t1)<<32;}
{x1=0;}
{int t1=sx(a>>32);a=(i64)(t1)<<32;}
{S.ret=0x25e;SPILL;S.call(r2,2);if(S.skip){S.skip=0;return;}FILL;}
{a=b;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.r0=r0;S.r2=r2;S.r4=r4;S.m0=m0;S.m2=m2;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;r0=S.r0;r2=S.r2;r4=S.r4;m0=S.m0;m2=S.m2;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_258_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;u32 r0=S.r0;u32 r2=S.r2;u32 r4=S.r4;u32 m0=S.m0;u32 m2=S.m2;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{int t1=lim(a);X[tox(r0)]=t1;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;a=(i64)(t2)<<32;}
{int t1=X[aty(r4)];{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t1)<<32;}
{x1=0;}
{int t1=sx(a>>32);a=(i64)(t1)<<32;}
{S.ret=0x25e;SPILL;S.call(r2,2);if(S.skip){S.skip=0;return;}FILL;}
{a=b;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r5=r5;S.m0=m0;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r5=S.r5;m0=S.m0;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_260_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r5=S.r5;u32 m0=S.m0;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;x0=4194304;}
{int t1=lim(b);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;y0=t1;}
{r0=(r0+1)&0xffffff;}
{int t1=lim(a);{u64 q=((i64)y0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;y1=t1;}
if((fz<0)!=fv)goto L26b;
if((fz!=0&&(fz<0)==fv))goto L271;
{fv=a==INT64_MIN;a=mag(a);fz=fe=a;b=(i64)(4194304)<<32;}
{int t1=x1;{u64 q=b;fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;X[toy(r5)]=t1;}
{fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a;}
{{u64 q=a;b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
SPILL;return;
L26b:;{b=(i64)(8388607)<<32;}
{{u64 q=((i64)y0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{int t1=x1;X[toy(r5)]=t1;}
{int t1=lim(b);y0=t1;}
goto L275;
L271:;{fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a;x0=-8388608;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{int t1=x1;X[toy(r5)]=t1;}
{int t1=lim(a);y1=t1;}
L275:;{a=(i64)(183447)<<32;}
{fv=__builtin_add_overflow(a,((i64)y0*16<<9),&a);fz=fe=a;}
{SPILL;f_12f_1(S);FILL;}
{int t1=lim(a);x0=t1;}
{a=((i64)x0*y1<<9);fv=0;fz=fe=a;}
{{i64 s=a;int n=16;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}

{int t1=lim(a);y1=t1;}
{a=((i64)y1<<32);x0=4194304;}
{int t1=y1;{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;b=(i64)(t1)<<32;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r5=r5;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r5=S.r5;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_26b_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r5=S.r5;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{b=(i64)(8388607)<<32;}
{{u64 q=((i64)y0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{int t1=x1;X[toy(r5)]=t1;}
{int t1=lim(b);y0=t1;}
goto L275;
L275:;{a=(i64)(183447)<<32;}
{fv=__builtin_add_overflow(a,((i64)y0*16<<9),&a);fz=fe=a;}
{SPILL;f_12f_1(S);FILL;}
{int t1=lim(a);x0=t1;}
{a=((i64)x0*y1<<9);fv=0;fz=fe=a;}
{{i64 s=a;int n=16;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}

{int t1=lim(a);y1=t1;}
{a=((i64)y1<<32);x0=4194304;}
{int t1=y1;{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;b=(i64)(t1)<<32;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r5=r5;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r5=S.r5;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_271_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r5=S.r5;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a;x0=-8388608;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{int t1=x1;X[toy(r5)]=t1;}
{int t1=lim(a);y1=t1;}
{a=(i64)(183447)<<32;}
{fv=__builtin_add_overflow(a,((i64)y0*16<<9),&a);fz=fe=a;}
{SPILL;f_12f_1(S);FILL;}
{int t1=lim(a);x0=t1;}
{a=((i64)x0*y1<<9);fv=0;fz=fe=a;}
{{i64 s=a;int n=16;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}

{int t1=lim(a);y1=t1;}
{a=((i64)y1<<32);x0=4194304;}
{int t1=y1;{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;b=(i64)(t1)<<32;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_281_1(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L281;
L232:;{u32 t1=r4;{u32&r=t1;r=(r+0x3)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{fz=fe=a;fv=0;}
if(fz==0)goto L23e;
{SPILL;f_2967c_1(S);FILL;}
{u32 t1=r1;{u32&r=t1;r=(r+0x4)&0xffffff;}int t2=X[atx(t1)];x1=t2;}
{int t1=Y[0x8e9];b=0;fz=fe=0;fv=0;y1=t1;}
{r1=(r1+1)&0xffffff;a=((i64)y1*x1<<9);fv=0;fz=fe=a;}
{int t1=lim(b);u32 t2=r5;{u32&r=t2;r=(r+0x1)&0xffffff;}X[toy(t2)]=t1;}
{int t1=lim(a);x1=t1;}
goto L23f;
L23e:;{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;x1=t2;}
L23f:;{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r5;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r5=(r5+1)&0xffffff;x0=t2;y0=t4;}
{int t1=X[aty(r5)];b=((i64)x1*x0<<9);fv=0;fz=fe=b;y0=t1;}
{fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;y1=131072;}
{u32 t1=r4;{u32&r=t1;r=(r+0x1)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{int t1=X[atx(r0)];{u64 q=((i64)y1<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;a=(i64)(t1)<<32;}
{bool c=(x0>>17&1);if(c)goto L247;}
if((fz!=0&&(fz<0)==fv)){b=((i64)y1<<32);}
L247:;{int t1=X[0x2cac1];y0=t1;}
{{i64 s=b;int n=(y0&63);fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1-1)&0xffffff;r2=(t2)&0xffffff;}
{bool c=(x0>>17&1);if(c)goto L256;}
y1=0x80000|(((fe>>55)!=(fe>>63))<<5)|fc|fv<<1|(fz==0)<<2|(fz<0)<<3;
{u32 t1=r4;{u32&r=t1;r=(r+0x2)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{int t1=sx(a>>32);X[tox(r0)]=t1;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;a=(i64)(t2)<<32;}
{int t1=X[aty(r4)];{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t1)<<32;}
{x1=0;}
{int t1=sx(a>>32);a=(i64)(t1)<<32;}
SPILL;S.call(r2,1);return;
L256:;{y1=0;}
{u32 t1=r4;{u32&r=t1;r=(r+0x2)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{int t1=lim(a);X[tox(r0)]=t1;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;a=(i64)(t2)<<32;}
{int t1=X[aty(r4)];{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t1)<<32;}
{x1=0;}
{int t1=sx(a>>32);a=(i64)(t1)<<32;}
{S.ret=0x25e;SPILL;S.call(r2,1);if(S.skip){S.skip=0;return;}FILL;}
{a=b;}
SPILL;return;
L281:;{int t1=sx(r0);r5=(t1)&0xffffff;}
{u32 t1=r1;{u32&r=t1;r=(r-0x2b)&0xffffff;}r1=((int)t1)&0xffffff;}
{SPILL;f_119(S);FILL;}
goto L232;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_281_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L281;
L232:;{u32 t1=r4;{u32&r=t1;r=(r+0x3)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{fz=fe=a;fv=0;}
if(fz==0)goto L23e;
{SPILL;f_2967c_2(S);FILL;}
{u32 t1=r1;{u32&r=t1;r=(r+0x4)&0xffffff;}int t2=X[atx(t1)];x1=t2;}
{int t1=Y[0x8e9];b=0;fz=fe=0;fv=0;y1=t1;}
{r1=(r1+1)&0xffffff;a=((i64)y1*x1<<9);fv=0;fz=fe=a;}
{int t1=lim(b);u32 t2=r5;{u32&r=t2;r=(r+0x1)&0xffffff;}X[toy(t2)]=t1;}
{int t1=lim(a);x1=t1;}
goto L23f;
L23e:;{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;x1=t2;}
L23f:;{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r5;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r5=(r5+1)&0xffffff;x0=t2;y0=t4;}
{int t1=X[aty(r5)];b=((i64)x1*x0<<9);fv=0;fz=fe=b;y0=t1;}
{fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;y1=131072;}
{u32 t1=r4;{u32&r=t1;r=(r+0x1)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{int t1=X[atx(r0)];{u64 q=((i64)y1<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;a=(i64)(t1)<<32;}
{bool c=(x0>>17&1);if(c)goto L247;}
if((fz!=0&&(fz<0)==fv)){b=((i64)y1<<32);}
L247:;{int t1=X[0x2cac1];y0=t1;}
{{i64 s=b;int n=(y0&63);fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1-1)&0xffffff;r2=(t2)&0xffffff;}
{bool c=(x0>>17&1);if(c)goto L256;}
y1=0x80000|(((fe>>55)!=(fe>>63))<<5)|fc|fv<<1|(fz==0)<<2|(fz<0)<<3;
{u32 t1=r4;{u32&r=t1;r=(r+0x2)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{int t1=sx(a>>32);X[tox(r0)]=t1;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;a=(i64)(t2)<<32;}
{int t1=X[aty(r4)];{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t1)<<32;}
{x1=0;}
{int t1=sx(a>>32);a=(i64)(t1)<<32;}
SPILL;S.call(r2,2);return;
L256:;{y1=0;}
{u32 t1=r4;{u32&r=t1;r=(r+0x2)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{int t1=lim(a);X[tox(r0)]=t1;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;a=(i64)(t2)<<32;}
{int t1=X[aty(r4)];{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t1)<<32;}
{x1=0;}
{int t1=sx(a>>32);a=(i64)(t1)<<32;}
{S.ret=0x25e;SPILL;S.call(r2,2);if(S.skip){S.skip=0;return;}FILL;}
{a=b;}
SPILL;return;
L281:;{int t1=sx(r0);r5=(t1)&0xffffff;}
{u32 t1=r1;{u32&r=t1;r=(r-0x2b)&0xffffff;}r1=((int)t1)&0xffffff;}
{SPILL;f_119(S);FILL;}
goto L232;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.n0=n0;S.n1=n1;S.n4=n4;S.n5=n5;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;n0=S.n0;n1=S.n1;n4=S.n4;n5=S.n5;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_285_1(State& S){
i64 a=S.a;i64 b=S.b;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 n0=S.n0;u32 n1=S.n1;u32 n4=S.n4;u32 n5=S.n5;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{n1=(0)&0xffffff;}
goto L295de;
L295de:;{int t1=sx(n1);n4=(t1)&0xffffff;}
{SPILL;f_29635_1(S);FILL;}
{int t1=X[0x4],t2=Y[0x4];y1=t1;y0=t2;}
{int t1=sx(r0);r5=(t1)&0xffffff;}
{int t1=sx(n0);n5=(t1)&0xffffff;}
{SPILL;f_295f9_1(S);FILL;}
{r1=(r1+n1)&0xffffff;}
{r4=(r4+n4)&0xffffff;}
{u32 t1=r4;{u32&r=t1;r=(r-0x2a)&0xffffff;}int t2=X[aty(t1)];x1=t2;}
{bool c=(x1>>16&1);if(c)goto L2961f;}
{bool c=(x1>>17&1);if(c)goto L2961c;}
{int t1=sx(r0);Y[0xd]=t1;}
{r0=(r0+n0)&0xffffff;}
{r5=(r5+n5)&0xffffff;}
{u32 t1=r1;{u32&r=t1;r=(r-0x2a)&0xffffff;}int t2=X[atx(t1)];r2=(t2)&0xffffff;}
{u32 t1=r4;{u32&r=t1;r=(r-0x2b)&0xffffff;}int t2=X[aty(t1)];b=(i64)(t2)<<32;}
{r0=(r0+1)&0xffffff;}
{r5=(r5+1)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;a=(i64)(t2)<<32;}
{S.ret=0x295f5;SPILL;S.call(r2,1);if(S.skip){S.skip=0;return;}FILL;}
{int t1=Y[0xd];r0=(t1)&0xffffff;}
{r1=(r1-n1)&0xffffff;}
{r4=(r4-n4)&0xffffff;}
SPILL;return;
L2961c:;{u32 t1=r4;{u32&r=t1;r=(r-0x28)&0xffffff;}int t2=X[aty(t1)];b=(i64)(t2)<<32;}
{fz=fe=b;fv=0;}
if(fz!=0)goto L29632;
L2961f:;{int t1=X[0x2cc1c];b=(i64)(t1)<<32;}
{fz=fe=b;fv=0;}
if((fz<0)!=fv)goto L29632;
{int t1=sx(r0);X[0xd]=t1;}
{int t1=sx(r5);Y[0xd]=t1;}
{r0=(r0+n0)&0xffffff;}
{r5=(r5+n5)&0xffffff;}
{u32 t1=r1;{u32&r=t1;r=(r-0x2a)&0xffffff;}int t2=X[atx(t1)];r2=(t2)&0xffffff;}
{u32 t1=r4;{u32&r=t1;r=(r-0x2b)&0xffffff;}int t2=X[aty(t1)];b=(i64)(t2)<<32;}
{a=(i64)(-8388608)<<32;}
{int v=y1;fc=v>>5&1;y1=sx(v|0x20);}
{r0=(r0+1)&0xffffff;}
{r5=(r5+1)&0xffffff;}
{int t1=lim(a);u32 t2=r0;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;}
{S.ret=0x29630;SPILL;S.call(r2,1);if(S.skip){S.skip=0;return;}FILL;}
{int t1=X[0xd];r0=(t1)&0xffffff;}
{int t1=Y[0xd];r5=(t1)&0xffffff;}
L29632:;{r1=(r1-n1)&0xffffff;}
{r4=(r4-n4)&0xffffff;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.n0=n0;S.n1=n1;S.n4=n4;S.n5=n5;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;n0=S.n0;n1=S.n1;n4=S.n4;n5=S.n5;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_285_2(State& S){
i64 a=S.a;i64 b=S.b;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 n0=S.n0;u32 n1=S.n1;u32 n4=S.n4;u32 n5=S.n5;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{n1=(0)&0xffffff;}
goto L295de;
L295de:;{int t1=sx(n1);n4=(t1)&0xffffff;}
{SPILL;f_29635_1(S);FILL;}
{int t1=X[0x4],t2=Y[0x4];y1=t1;y0=t2;}
{int t1=sx(r0);r5=(t1)&0xffffff;}
{int t1=sx(n0);n5=(t1)&0xffffff;}
{SPILL;f_295f9_1(S);FILL;}
{r1=(r1+n1)&0xffffff;}
{r4=(r4+n4)&0xffffff;}
{u32 t1=r4;{u32&r=t1;r=(r-0x2a)&0xffffff;}int t2=X[aty(t1)];x1=t2;}
{bool c=(x1>>16&1);if(c)goto L2961f;}
{bool c=(x1>>17&1);if(c)goto L2961c;}
{int t1=sx(r0);Y[0xd]=t1;}
{r0=(r0+n0)&0xffffff;}
{r5=(r5+n5)&0xffffff;}
{u32 t1=r1;{u32&r=t1;r=(r-0x2a)&0xffffff;}int t2=X[atx(t1)];r2=(t2)&0xffffff;}
{u32 t1=r4;{u32&r=t1;r=(r-0x2b)&0xffffff;}int t2=X[aty(t1)];b=(i64)(t2)<<32;}
{r0=(r0+1)&0xffffff;}
{r5=(r5+1)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;a=(i64)(t2)<<32;}
{S.ret=0x295f5;SPILL;S.call(r2,2);if(S.skip){S.skip=0;return;}FILL;}
{int t1=Y[0xd];r0=(t1)&0xffffff;}
{r1=(r1-n1)&0xffffff;}
{r4=(r4-n4)&0xffffff;}
SPILL;return;
L2961c:;{u32 t1=r4;{u32&r=t1;r=(r-0x28)&0xffffff;}int t2=X[aty(t1)];b=(i64)(t2)<<32;}
{fz=fe=b;fv=0;}
if(fz!=0)goto L29632;
L2961f:;{int t1=X[0x2cc1c];b=(i64)(t1)<<32;}
{fz=fe=b;fv=0;}
if((fz<0)!=fv)goto L29632;
{int t1=sx(r0);X[0xd]=t1;}
{int t1=sx(r5);Y[0xd]=t1;}
{r0=(r0+n0)&0xffffff;}
{r5=(r5+n5)&0xffffff;}
{u32 t1=r1;{u32&r=t1;r=(r-0x2a)&0xffffff;}int t2=X[atx(t1)];r2=(t2)&0xffffff;}
{u32 t1=r4;{u32&r=t1;r=(r-0x2b)&0xffffff;}int t2=X[aty(t1)];b=(i64)(t2)<<32;}
{a=(i64)(-8388608)<<32;}
{int v=y1;fc=v>>5&1;y1=sx(v|0x20);}
{r0=(r0+1)&0xffffff;}
{r5=(r5+1)&0xffffff;}
{int t1=lim(a);u32 t2=r0;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;}
{S.ret=0x29630;SPILL;S.call(r2,2);if(S.skip){S.skip=0;return;}FILL;}
{int t1=X[0xd];r0=(t1)&0xffffff;}
{int t1=Y[0xd];r5=(t1)&0xffffff;}
L29632:;{r1=(r1-n1)&0xffffff;}
{r4=(r4-n4)&0xffffff;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_288_1(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L288;
L232:;{u32 t1=r4;{u32&r=t1;r=(r+0x3)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{fz=fe=a;fv=0;}
if(fz==0)goto L23e;
{SPILL;f_2967c_1(S);FILL;}
{u32 t1=r1;{u32&r=t1;r=(r+0x4)&0xffffff;}int t2=X[atx(t1)];x1=t2;}
{int t1=Y[0x8e9];b=0;fz=fe=0;fv=0;y1=t1;}
{r1=(r1+1)&0xffffff;a=((i64)y1*x1<<9);fv=0;fz=fe=a;}
{int t1=lim(b);u32 t2=r5;{u32&r=t2;r=(r+0x1)&0xffffff;}X[toy(t2)]=t1;}
{int t1=lim(a);x1=t1;}
goto L23f;
L23e:;{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;x1=t2;}
L23f:;{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r5;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r5=(r5+1)&0xffffff;x0=t2;y0=t4;}
{int t1=X[aty(r5)];b=((i64)x1*x0<<9);fv=0;fz=fe=b;y0=t1;}
{fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;y1=131072;}
{u32 t1=r4;{u32&r=t1;r=(r+0x1)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{int t1=X[atx(r0)];{u64 q=((i64)y1<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;a=(i64)(t1)<<32;}
{bool c=(x0>>17&1);if(c)goto L247;}
if((fz!=0&&(fz<0)==fv)){b=((i64)y1<<32);}
L247:;{int t1=X[0x2cac1];y0=t1;}
{{i64 s=b;int n=(y0&63);fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1-1)&0xffffff;r2=(t2)&0xffffff;}
{bool c=(x0>>17&1);if(c)goto L256;}
y1=0x80000|(((fe>>55)!=(fe>>63))<<5)|fc|fv<<1|(fz==0)<<2|(fz<0)<<3;
{u32 t1=r4;{u32&r=t1;r=(r+0x2)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{int t1=sx(a>>32);X[tox(r0)]=t1;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;a=(i64)(t2)<<32;}
{int t1=X[aty(r4)];{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t1)<<32;}
{x1=0;}
{int t1=sx(a>>32);a=(i64)(t1)<<32;}
SPILL;S.call(r2,1);return;
L256:;{y1=0;}
{u32 t1=r4;{u32&r=t1;r=(r+0x2)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{int t1=lim(a);X[tox(r0)]=t1;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;a=(i64)(t2)<<32;}
{int t1=X[aty(r4)];{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t1)<<32;}
{x1=0;}
{int t1=sx(a>>32);a=(i64)(t1)<<32;}
{S.ret=0x25e;SPILL;S.call(r2,1);if(S.skip){S.skip=0;return;}FILL;}
{a=b;}
SPILL;return;
L288:;{int t1=sx(r0);r5=(t1)&0xffffff;}
{u32 t1=r1;{u32&r=t1;r=(r-0x23)&0xffffff;}r1=((int)t1)&0xffffff;}
{SPILL;f_119(S);FILL;}
goto L232;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_288_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L288;
L232:;{u32 t1=r4;{u32&r=t1;r=(r+0x3)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{fz=fe=a;fv=0;}
if(fz==0)goto L23e;
{SPILL;f_2967c_2(S);FILL;}
{u32 t1=r1;{u32&r=t1;r=(r+0x4)&0xffffff;}int t2=X[atx(t1)];x1=t2;}
{int t1=Y[0x8e9];b=0;fz=fe=0;fv=0;y1=t1;}
{r1=(r1+1)&0xffffff;a=((i64)y1*x1<<9);fv=0;fz=fe=a;}
{int t1=lim(b);u32 t2=r5;{u32&r=t2;r=(r+0x1)&0xffffff;}X[toy(t2)]=t1;}
{int t1=lim(a);x1=t1;}
goto L23f;
L23e:;{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;x1=t2;}
L23f:;{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r5;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r5=(r5+1)&0xffffff;x0=t2;y0=t4;}
{int t1=X[aty(r5)];b=((i64)x1*x0<<9);fv=0;fz=fe=b;y0=t1;}
{fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;y1=131072;}
{u32 t1=r4;{u32&r=t1;r=(r+0x1)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{int t1=X[atx(r0)];{u64 q=((i64)y1<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;a=(i64)(t1)<<32;}
{bool c=(x0>>17&1);if(c)goto L247;}
if((fz!=0&&(fz<0)==fv)){b=((i64)y1<<32);}
L247:;{int t1=X[0x2cac1];y0=t1;}
{{i64 s=b;int n=(y0&63);fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1-1)&0xffffff;r2=(t2)&0xffffff;}
{bool c=(x0>>17&1);if(c)goto L256;}
y1=0x80000|(((fe>>55)!=(fe>>63))<<5)|fc|fv<<1|(fz==0)<<2|(fz<0)<<3;
{u32 t1=r4;{u32&r=t1;r=(r+0x2)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{int t1=sx(a>>32);X[tox(r0)]=t1;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;a=(i64)(t2)<<32;}
{int t1=X[aty(r4)];{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t1)<<32;}
{x1=0;}
{int t1=sx(a>>32);a=(i64)(t1)<<32;}
SPILL;S.call(r2,2);return;
L256:;{y1=0;}
{u32 t1=r4;{u32&r=t1;r=(r+0x2)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{int t1=lim(a);X[tox(r0)]=t1;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;a=(i64)(t2)<<32;}
{int t1=X[aty(r4)];{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t1)<<32;}
{x1=0;}
{int t1=sx(a>>32);a=(i64)(t1)<<32;}
{S.ret=0x25e;SPILL;S.call(r2,2);if(S.skip){S.skip=0;return;}FILL;}
{a=b;}
SPILL;return;
L288:;{int t1=sx(r0);r5=(t1)&0xffffff;}
{u32 t1=r1;{u32&r=t1;r=(r-0x23)&0xffffff;}r1=((int)t1)&0xffffff;}
{SPILL;f_119(S);FILL;}
goto L232;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.n0=n0;S.n1=n1;S.n4=n4;S.n5=n5;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;n0=S.n0;n1=S.n1;n4=S.n4;n5=S.n5;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_28c_1(State& S){
i64 a=S.a;i64 b=S.b;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 n0=S.n0;u32 n1=S.n1;u32 n4=S.n4;u32 n5=S.n5;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{n1=(8)&0xffffff;}
goto L295de;
L295de:;{int t1=sx(n1);n4=(t1)&0xffffff;}
{SPILL;f_29635_1(S);FILL;}
{int t1=X[0x4],t2=Y[0x4];y1=t1;y0=t2;}
{int t1=sx(r0);r5=(t1)&0xffffff;}
{int t1=sx(n0);n5=(t1)&0xffffff;}
{SPILL;f_295f9_1(S);FILL;}
{r1=(r1+n1)&0xffffff;}
{r4=(r4+n4)&0xffffff;}
{u32 t1=r4;{u32&r=t1;r=(r-0x2a)&0xffffff;}int t2=X[aty(t1)];x1=t2;}
{bool c=(x1>>16&1);if(c)goto L2961f;}
{bool c=(x1>>17&1);if(c)goto L2961c;}
{int t1=sx(r0);Y[0xd]=t1;}
{r0=(r0+n0)&0xffffff;}
{r5=(r5+n5)&0xffffff;}
{u32 t1=r1;{u32&r=t1;r=(r-0x2a)&0xffffff;}int t2=X[atx(t1)];r2=(t2)&0xffffff;}
{u32 t1=r4;{u32&r=t1;r=(r-0x2b)&0xffffff;}int t2=X[aty(t1)];b=(i64)(t2)<<32;}
{r0=(r0+1)&0xffffff;}
{r5=(r5+1)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;a=(i64)(t2)<<32;}
{S.ret=0x295f5;SPILL;S.call(r2,1);if(S.skip){S.skip=0;return;}FILL;}
{int t1=Y[0xd];r0=(t1)&0xffffff;}
{r1=(r1-n1)&0xffffff;}
{r4=(r4-n4)&0xffffff;}
SPILL;return;
L2961c:;{u32 t1=r4;{u32&r=t1;r=(r-0x28)&0xffffff;}int t2=X[aty(t1)];b=(i64)(t2)<<32;}
{fz=fe=b;fv=0;}
if(fz!=0)goto L29632;
L2961f:;{int t1=X[0x2cc1c];b=(i64)(t1)<<32;}
{fz=fe=b;fv=0;}
if((fz<0)!=fv)goto L29632;
{int t1=sx(r0);X[0xd]=t1;}
{int t1=sx(r5);Y[0xd]=t1;}
{r0=(r0+n0)&0xffffff;}
{r5=(r5+n5)&0xffffff;}
{u32 t1=r1;{u32&r=t1;r=(r-0x2a)&0xffffff;}int t2=X[atx(t1)];r2=(t2)&0xffffff;}
{u32 t1=r4;{u32&r=t1;r=(r-0x2b)&0xffffff;}int t2=X[aty(t1)];b=(i64)(t2)<<32;}
{a=(i64)(-8388608)<<32;}
{int v=y1;fc=v>>5&1;y1=sx(v|0x20);}
{r0=(r0+1)&0xffffff;}
{r5=(r5+1)&0xffffff;}
{int t1=lim(a);u32 t2=r0;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;}
{S.ret=0x29630;SPILL;S.call(r2,1);if(S.skip){S.skip=0;return;}FILL;}
{int t1=X[0xd];r0=(t1)&0xffffff;}
{int t1=Y[0xd];r5=(t1)&0xffffff;}
L29632:;{r1=(r1-n1)&0xffffff;}
{r4=(r4-n4)&0xffffff;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.n0=n0;S.n1=n1;S.n4=n4;S.n5=n5;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;n0=S.n0;n1=S.n1;n4=S.n4;n5=S.n5;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_28c_2(State& S){
i64 a=S.a;i64 b=S.b;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 n0=S.n0;u32 n1=S.n1;u32 n4=S.n4;u32 n5=S.n5;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{n1=(8)&0xffffff;}
goto L295de;
L295de:;{int t1=sx(n1);n4=(t1)&0xffffff;}
{SPILL;f_29635_1(S);FILL;}
{int t1=X[0x4],t2=Y[0x4];y1=t1;y0=t2;}
{int t1=sx(r0);r5=(t1)&0xffffff;}
{int t1=sx(n0);n5=(t1)&0xffffff;}
{SPILL;f_295f9_1(S);FILL;}
{r1=(r1+n1)&0xffffff;}
{r4=(r4+n4)&0xffffff;}
{u32 t1=r4;{u32&r=t1;r=(r-0x2a)&0xffffff;}int t2=X[aty(t1)];x1=t2;}
{bool c=(x1>>16&1);if(c)goto L2961f;}
{bool c=(x1>>17&1);if(c)goto L2961c;}
{int t1=sx(r0);Y[0xd]=t1;}
{r0=(r0+n0)&0xffffff;}
{r5=(r5+n5)&0xffffff;}
{u32 t1=r1;{u32&r=t1;r=(r-0x2a)&0xffffff;}int t2=X[atx(t1)];r2=(t2)&0xffffff;}
{u32 t1=r4;{u32&r=t1;r=(r-0x2b)&0xffffff;}int t2=X[aty(t1)];b=(i64)(t2)<<32;}
{r0=(r0+1)&0xffffff;}
{r5=(r5+1)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;a=(i64)(t2)<<32;}
{S.ret=0x295f5;SPILL;S.call(r2,2);if(S.skip){S.skip=0;return;}FILL;}
{int t1=Y[0xd];r0=(t1)&0xffffff;}
{r1=(r1-n1)&0xffffff;}
{r4=(r4-n4)&0xffffff;}
SPILL;return;
L2961c:;{u32 t1=r4;{u32&r=t1;r=(r-0x28)&0xffffff;}int t2=X[aty(t1)];b=(i64)(t2)<<32;}
{fz=fe=b;fv=0;}
if(fz!=0)goto L29632;
L2961f:;{int t1=X[0x2cc1c];b=(i64)(t1)<<32;}
{fz=fe=b;fv=0;}
if((fz<0)!=fv)goto L29632;
{int t1=sx(r0);X[0xd]=t1;}
{int t1=sx(r5);Y[0xd]=t1;}
{r0=(r0+n0)&0xffffff;}
{r5=(r5+n5)&0xffffff;}
{u32 t1=r1;{u32&r=t1;r=(r-0x2a)&0xffffff;}int t2=X[atx(t1)];r2=(t2)&0xffffff;}
{u32 t1=r4;{u32&r=t1;r=(r-0x2b)&0xffffff;}int t2=X[aty(t1)];b=(i64)(t2)<<32;}
{a=(i64)(-8388608)<<32;}
{int v=y1;fc=v>>5&1;y1=sx(v|0x20);}
{r0=(r0+1)&0xffffff;}
{r5=(r5+1)&0xffffff;}
{int t1=lim(a);u32 t2=r0;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;}
{S.ret=0x29630;SPILL;S.call(r2,2);if(S.skip){S.skip=0;return;}FILL;}
{int t1=X[0xd];r0=(t1)&0xffffff;}
{int t1=Y[0xd];r5=(t1)&0xffffff;}
L29632:;{r1=(r1-n1)&0xffffff;}
{r4=(r4-n4)&0xffffff;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.r0=r0;S.r1=r1;S.r5=r5;S.m0=m0;S.m1=m1;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;r0=S.r0;r1=S.r1;r5=S.r5;m0=S.m0;m1=S.m1;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_28f_1(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;u32 r0=S.r0;u32 r1=S.r1;u32 r5=S.r5;u32 m0=S.m0;u32 m1=S.m1;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{int t1=sx(r0);r5=(t1)&0xffffff;}
{u32 t1=r1;{u32&r=t1;r=(r-0x1b)&0xffffff;}r1=((int)t1)&0xffffff;}
{SPILL;f_119(S);FILL;}
{S.ret=0x293;SPILL;f_232_1(S);if(S.skip){S.skip=0;return;}FILL;}
{int t1=X[0x1];r1=(t1)&0xffffff;}
{int t1=X[0x3];r0=(t1)&0xffffff;}
{int t1=X[0x2cac1];y0=t1;}
{u32 t1=r1;{u32&r=t1;r=(r-0x2c)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{u32 t1=r0;{u32&r=t1;r=(r+0x13)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{{i64 s=b;int n=(y0&63);fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{int t1=lim(a);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x1=t1;}

{int t1=lim(b);u32 t2=r0;{u32&r=t2;r=(r+0x13)&0xffffff;}X[toy(t2)]=t1;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}

{int t1=lim(b);x0=t1;}
{a=((i64)x1*x0<<9);fv=0;fz=fe=a;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.r0=r0;S.r1=r1;S.r5=r5;S.m0=m0;S.m1=m1;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;r0=S.r0;r1=S.r1;r5=S.r5;m0=S.m0;m1=S.m1;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_28f_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;u32 r0=S.r0;u32 r1=S.r1;u32 r5=S.r5;u32 m0=S.m0;u32 m1=S.m1;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{int t1=sx(r0);r5=(t1)&0xffffff;}
{u32 t1=r1;{u32&r=t1;r=(r-0x1b)&0xffffff;}r1=((int)t1)&0xffffff;}
{SPILL;f_119(S);FILL;}
{S.ret=0x293;SPILL;f_232_2(S);if(S.skip){S.skip=0;return;}FILL;}
{int t1=X[0x1];r1=(t1)&0xffffff;}
{int t1=X[0x3];r0=(t1)&0xffffff;}
{int t1=X[0x2cac1];y0=t1;}
{u32 t1=r1;{u32&r=t1;r=(r-0x2c)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{u32 t1=r0;{u32&r=t1;r=(r+0x13)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{{i64 s=b;int n=(y0&63);fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{int t1=lim(a);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x1=t1;}

{int t1=lim(b);u32 t2=r0;{u32&r=t2;r=(r+0x13)&0xffffff;}X[toy(t2)]=t1;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}

{int t1=lim(b);x0=t1;}
{a=((i64)x1*x0<<9);fv=0;fz=fe=a;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.n0=n0;S.n1=n1;S.n4=n4;S.n5=n5;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;n0=S.n0;n1=S.n1;n4=S.n4;n5=S.n5;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a2_1(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 n0=S.n0;u32 n1=S.n1;u32 n4=S.n4;u32 n5=S.n5;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{x0=-1048576;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x13)&0xffffff;}X[toy(t2)]=t1;}
{n1=(16)&0xffffff;}
goto L295de;
L295de:;{int t1=sx(n1);n4=(t1)&0xffffff;}
{SPILL;f_29635_1(S);FILL;}
{int t1=X[0x4],t2=Y[0x4];y1=t1;y0=t2;}
{int t1=sx(r0);r5=(t1)&0xffffff;}
{int t1=sx(n0);n5=(t1)&0xffffff;}
{SPILL;f_295f9_1(S);FILL;}
{r1=(r1+n1)&0xffffff;}
{r4=(r4+n4)&0xffffff;}
{u32 t1=r4;{u32&r=t1;r=(r-0x2a)&0xffffff;}int t2=X[aty(t1)];x1=t2;}
{bool c=(x1>>16&1);if(c)goto L2961f;}
{bool c=(x1>>17&1);if(c)goto L2961c;}
{int t1=sx(r0);Y[0xd]=t1;}
{r0=(r0+n0)&0xffffff;}
{r5=(r5+n5)&0xffffff;}
{u32 t1=r1;{u32&r=t1;r=(r-0x2a)&0xffffff;}int t2=X[atx(t1)];r2=(t2)&0xffffff;}
{u32 t1=r4;{u32&r=t1;r=(r-0x2b)&0xffffff;}int t2=X[aty(t1)];b=(i64)(t2)<<32;}
{r0=(r0+1)&0xffffff;}
{r5=(r5+1)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;a=(i64)(t2)<<32;}
{S.ret=0x295f5;SPILL;S.call(r2,1);if(S.skip){S.skip=0;return;}FILL;}
{int t1=Y[0xd];r0=(t1)&0xffffff;}
{r1=(r1-n1)&0xffffff;}
{r4=(r4-n4)&0xffffff;}
SPILL;return;
L2961c:;{u32 t1=r4;{u32&r=t1;r=(r-0x28)&0xffffff;}int t2=X[aty(t1)];b=(i64)(t2)<<32;}
{fz=fe=b;fv=0;}
if(fz!=0)goto L29632;
L2961f:;{int t1=X[0x2cc1c];b=(i64)(t1)<<32;}
{fz=fe=b;fv=0;}
if((fz<0)!=fv)goto L29632;
{int t1=sx(r0);X[0xd]=t1;}
{int t1=sx(r5);Y[0xd]=t1;}
{r0=(r0+n0)&0xffffff;}
{r5=(r5+n5)&0xffffff;}
{u32 t1=r1;{u32&r=t1;r=(r-0x2a)&0xffffff;}int t2=X[atx(t1)];r2=(t2)&0xffffff;}
{u32 t1=r4;{u32&r=t1;r=(r-0x2b)&0xffffff;}int t2=X[aty(t1)];b=(i64)(t2)<<32;}
{a=(i64)(-8388608)<<32;}
{int v=y1;fc=v>>5&1;y1=sx(v|0x20);}
{r0=(r0+1)&0xffffff;}
{r5=(r5+1)&0xffffff;}
{int t1=lim(a);u32 t2=r0;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;}
{S.ret=0x29630;SPILL;S.call(r2,1);if(S.skip){S.skip=0;return;}FILL;}
{int t1=X[0xd];r0=(t1)&0xffffff;}
{int t1=Y[0xd];r5=(t1)&0xffffff;}
L29632:;{r1=(r1-n1)&0xffffff;}
{r4=(r4-n4)&0xffffff;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.n0=n0;S.n1=n1;S.n4=n4;S.n5=n5;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;n0=S.n0;n1=S.n1;n4=S.n4;n5=S.n5;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a2_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 n0=S.n0;u32 n1=S.n1;u32 n4=S.n4;u32 n5=S.n5;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{x0=-1048576;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x13)&0xffffff;}X[toy(t2)]=t1;}
{n1=(16)&0xffffff;}
goto L295de;
L295de:;{int t1=sx(n1);n4=(t1)&0xffffff;}
{SPILL;f_29635_1(S);FILL;}
{int t1=X[0x4],t2=Y[0x4];y1=t1;y0=t2;}
{int t1=sx(r0);r5=(t1)&0xffffff;}
{int t1=sx(n0);n5=(t1)&0xffffff;}
{SPILL;f_295f9_1(S);FILL;}
{r1=(r1+n1)&0xffffff;}
{r4=(r4+n4)&0xffffff;}
{u32 t1=r4;{u32&r=t1;r=(r-0x2a)&0xffffff;}int t2=X[aty(t1)];x1=t2;}
{bool c=(x1>>16&1);if(c)goto L2961f;}
{bool c=(x1>>17&1);if(c)goto L2961c;}
{int t1=sx(r0);Y[0xd]=t1;}
{r0=(r0+n0)&0xffffff;}
{r5=(r5+n5)&0xffffff;}
{u32 t1=r1;{u32&r=t1;r=(r-0x2a)&0xffffff;}int t2=X[atx(t1)];r2=(t2)&0xffffff;}
{u32 t1=r4;{u32&r=t1;r=(r-0x2b)&0xffffff;}int t2=X[aty(t1)];b=(i64)(t2)<<32;}
{r0=(r0+1)&0xffffff;}
{r5=(r5+1)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;a=(i64)(t2)<<32;}
{S.ret=0x295f5;SPILL;S.call(r2,2);if(S.skip){S.skip=0;return;}FILL;}
{int t1=Y[0xd];r0=(t1)&0xffffff;}
{r1=(r1-n1)&0xffffff;}
{r4=(r4-n4)&0xffffff;}
SPILL;return;
L2961c:;{u32 t1=r4;{u32&r=t1;r=(r-0x28)&0xffffff;}int t2=X[aty(t1)];b=(i64)(t2)<<32;}
{fz=fe=b;fv=0;}
if(fz!=0)goto L29632;
L2961f:;{int t1=X[0x2cc1c];b=(i64)(t1)<<32;}
{fz=fe=b;fv=0;}
if((fz<0)!=fv)goto L29632;
{int t1=sx(r0);X[0xd]=t1;}
{int t1=sx(r5);Y[0xd]=t1;}
{r0=(r0+n0)&0xffffff;}
{r5=(r5+n5)&0xffffff;}
{u32 t1=r1;{u32&r=t1;r=(r-0x2a)&0xffffff;}int t2=X[atx(t1)];r2=(t2)&0xffffff;}
{u32 t1=r4;{u32&r=t1;r=(r-0x2b)&0xffffff;}int t2=X[aty(t1)];b=(i64)(t2)<<32;}
{a=(i64)(-8388608)<<32;}
{int v=y1;fc=v>>5&1;y1=sx(v|0x20);}
{r0=(r0+1)&0xffffff;}
{r5=(r5+1)&0xffffff;}
{int t1=lim(a);u32 t2=r0;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;}
{S.ret=0x29630;SPILL;S.call(r2,2);if(S.skip){S.skip=0;return;}FILL;}
{int t1=X[0xd];r0=(t1)&0xffffff;}
{int t1=Y[0xd];r5=(t1)&0xffffff;}
L29632:;{r1=(r1-n1)&0xffffff;}
{r4=(r4-n4)&0xffffff;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.y0=y0;S.r1=r1;S.r5=r5;S.m1=m1;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;y0=S.y0;r1=S.r1;r5=S.r5;m1=S.m1;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a7_1(State& S){
i64 a=S.a;i64 b=S.b;int y0=S.y0;u32 r1=S.r1;u32 r5=S.r5;u32 m1=S.m1;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{int t1=Y[0xa];y0=t1;}
{r5=(181510)&0xffffff;}
{u32 t1=r1;{u32&r=t1;r=(r+0x86)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{fz=fe=b;fv=0;}
if(fz!=0){S.ret=0x2ae;SPILL;f_e67_1(S);if(S.skip){S.skip=0;return;}FILL;}
{int t1=Y[0xb];y0=t1;}
{r5=(181524)&0xffffff;}
{u32 t1=r1;{u32&r=t1;r=(r+0x87)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{fz=fe=b;fv=0;}
if(fz!=0){S.ret=0x2b5;SPILL;f_e67_1(S);if(S.skip){S.skip=0;return;}FILL;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.y0=y0;S.r1=r1;S.r5=r5;S.m1=m1;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;y0=S.y0;r1=S.r1;r5=S.r5;m1=S.m1;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a7_2(State& S){
i64 a=S.a;i64 b=S.b;int y0=S.y0;u32 r1=S.r1;u32 r5=S.r5;u32 m1=S.m1;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{int t1=Y[0xa];y0=t1;}
{r5=(181510)&0xffffff;}
{u32 t1=r1;{u32&r=t1;r=(r+0x86)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{fz=fe=b;fv=0;}
if(fz!=0){S.ret=0x2ae;SPILL;f_e67_2(S);if(S.skip){S.skip=0;return;}FILL;}
{int t1=Y[0xb];y0=t1;}
{r5=(181524)&0xffffff;}
{u32 t1=r1;{u32&r=t1;r=(r+0x87)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{fz=fe=b;fv=0;}
if(fz!=0){S.ret=0x2b5;SPILL;f_e67_2(S);if(S.skip){S.skip=0;return;}FILL;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.y0=y0;S.y1=y1;S.r1=r1;S.r4=r4;S.m1=m1;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;y0=S.y0;y1=S.y1;r1=S.r1;r4=S.r4;m1=S.m1;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2b6_1(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int y0=S.y0;int y1=S.y1;u32 r1=S.r1;u32 r4=S.r4;u32 m1=S.m1;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc297fb=0;
goto L2b6;
L128:;SPILL;return;
L2b6:;{int t1=X[0x2cca9];a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;}
if((fz!=0&&(fz<0)==fv)){SPILL;f_298ed_1(S);FILL;}
{int t1=X[0x2cca8];a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;}
if(fz!=0)goto L297f1;
SPILL;return;
L297f1:;{r1=(240640)&0xffffff;}
{r4=(240768)&0xffffff;}
{int t1=Y[0x8e2];a=(i64)(t1)<<32;}
{int t1=X[0x2cca8];fz=fe=a;fv=0;y1=t1;}
if(fz==0)goto L128;
{int t1=X[atx(r1)];x0=t1;}
lc297fb=128;if(!lc297fb)goto L29803;
L297fd:;{int t1=X[aty(r4)];a=((i64)x0*y1<<9);fv=0;fz=fe=a;y0=t1;}
{{i64 s=a;int n=6;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{b=((i64)y1*y0<<9);fv=0;fz=fe=b;}
{{i64 s=b;int n=6;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{int t1=lim(a);u32 t2=r1;r1=(r1+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=X[atx(r1)];int t2=lim(b);u32 t3=r4;r4=(r4+1)&0xffffff;x0=t1;X[toy(t3)]=t2;} E297fb:if(--lc297fb>0)goto L297fd;
L29803:;SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.y0=y0;S.y1=y1;S.r1=r1;S.r4=r4;S.m1=m1;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;y0=S.y0;y1=S.y1;r1=S.r1;r4=S.r4;m1=S.m1;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2bb_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int y0=S.y0;int y1=S.y1;u32 r1=S.r1;u32 r4=S.r4;u32 m1=S.m1;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc297fb=0;
goto L2bb;
L128:;SPILL;return;
L2bb:;{int t1=X[0x2cca8];a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;}
if(fz!=0)goto L297f1;
SPILL;return;
L297f1:;{r1=(240640)&0xffffff;}
{r4=(240768)&0xffffff;}
{int t1=Y[0x8e2];a=(i64)(t1)<<32;}
{int t1=X[0x2cca8];fz=fe=a;fv=0;y1=t1;}
if(fz==0)goto L128;
{int t1=X[atx(r1)];x0=t1;}
lc297fb=128;if(!lc297fb)goto L29803;
L297fd:;{int t1=X[aty(r4)];a=((i64)x0*y1<<9);fv=0;fz=fe=a;y0=t1;}
{{i64 s=a;int n=6;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{b=((i64)y1*y0<<9);fv=0;fz=fe=b;}
{{i64 s=b;int n=6;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{int t1=lim(a);u32 t2=r1;r1=(r1+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=X[atx(r1)];int t2=lim(b);u32 t3=r4;r4=(r4+1)&0xffffff;x0=t1;X[toy(t3)]=t2;} E297fb:if(--lc297fb>0)goto L297fd;
L29803:;SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2c0_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.x1=x1;S.y0=y0;S.r4=r4;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;x1=S.x1;y0=S.y0;r4=S.r4;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2c1_1(State& S){
i64 a=S.a;int x0=S.x0;int x1=S.x1;int y0=S.y0;u32 r4=S.r4;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L2c1;
L12f:;{int t1=sx(r4);X[0x2c9d1]=t1;}
{int t1=lim(a);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r4=(t1)&0xffffff;}
{{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}


{u32 t1=r4;int t2=X[aty(t1)];r4=(r4+1)&0xffffff;x0=t2;}
{int t1=sx(a>>8);a=((i64)x0<<32);x1=t1;}
{int t1=X[aty(r4)];fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;x0=t1;}
{int t1=X[0x2c9d1];fv=__builtin_add_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;r4=(t1)&0xffffff;}
SPILL;return;
L2c1:;{SPILL;f_140_1(S);FILL;}
{int t1=lim(a);a=(i64)(183497)<<32;y0=t1;}
{fv=__builtin_add_overflow(a,((i64)y0*32<<9),&a);fz=fe=a;}
goto L12f;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.y0=y0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;y0=S.y0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2c6_1(State& S){
i64 a=S.a;i64 b=S.b;int y0=S.y0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{SPILL;f_140_1(S);FILL;}
{int t1=lim(a);a=(i64)(183497)<<32;y0=t1;}
{fv=__builtin_add_overflow(a,((i64)y0*32<<9),&a);fz=fe=a;}
{SPILL;f_12f_1(S);FILL;}
{int t1=lim(a);a=((i64)y0<<32);b=(i64)(t1)<<32;}
{{i64 s=a;int n=2;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.y0=y0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;y0=S.y0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2d2_2(State& S){
i64 a=S.a;int y0=S.y0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{SPILL;f_140_1(S);FILL;}
{int t1=lim(a);a=(i64)(183497)<<32;y0=t1;}
{fv=__builtin_add_overflow(a,((i64)y0*32<<9),&a);fz=fe=a;}
{SPILL;f_12f_1(S);FILL;}
{{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{fv=__builtin_add_overflow(a,((i64)y0*4194304<<9),&a);fz=fe=a;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.x0=x0;S.r0=r0;S.m0=m0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL x0=S.x0;r0=S.r0;m0=S.m0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2da_2(State& S){
int x0=S.x0;u32 r0=S.r0;u32 m0=S.m0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{int t1=X[0x3];r0=(t1)&0xffffff;}
{int t1=Y[0xe];x0=t1;}


{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x5)&0xffffff;}X[toy(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.x1=x1;S.y0=y0;S.r4=r4;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;x1=S.x1;y0=S.y0;r4=S.r4;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2e0_2(State& S){
i64 a=S.a;int x0=S.x0;int x1=S.x1;int y0=S.y0;u32 r4=S.r4;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L2e0;
L12f:;{int t1=sx(r4);X[0x2c9d1]=t1;}
{int t1=lim(a);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r4=(t1)&0xffffff;}
{{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}


{u32 t1=r4;int t2=X[aty(t1)];r4=(r4+1)&0xffffff;x0=t2;}
{int t1=sx(a>>8);a=((i64)x0<<32);x1=t1;}
{int t1=X[aty(r4)];fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;x0=t1;}
{int t1=X[0x2c9d1];fv=__builtin_add_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;r4=(t1)&0xffffff;}
SPILL;return;
L2e0:;{SPILL;f_140_1(S);FILL;}
{int t1=lim(a);a=(i64)(183497)<<32;y0=t1;}
{fv=__builtin_add_overflow(a,((i64)y0*32<<9),&a);fz=fe=a;}
goto L12f;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.y0=y0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;y0=S.y0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2e5_2(State& S){
i64 a=S.a;i64 b=S.b;int y0=S.y0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{SPILL;f_140_1(S);FILL;}
{int t1=lim(a);a=(i64)(183497)<<32;y0=t1;}
{fv=__builtin_add_overflow(a,((i64)y0*32<<9),&a);fz=fe=a;}
{SPILL;f_12f_1(S);FILL;}
{int t1=lim(a);a=((i64)y0<<32);b=(i64)(t1)<<32;}
{{i64 s=a;int n=2;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.y0=y0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;y0=S.y0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2f1_2(State& S){
i64 a=S.a;int y0=S.y0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{SPILL;f_140_1(S);FILL;}
{int t1=lim(a);a=(i64)(183497)<<32;y0=t1;}
{fv=__builtin_add_overflow(a,((i64)y0*32<<9),&a);fz=fe=a;}
{SPILL;f_12f_1(S);FILL;}
{{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{fv=__builtin_add_overflow(a,((i64)y0*4194304<<9),&a);fz=fe=a;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.r0=r0;S.r1=r1;S.r2=r2;S.n0=n0;S.m0=m0;S.m1=m1;S.m2=m2;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;r0=S.r0;r1=S.r1;r2=S.r2;n0=S.n0;m0=S.m0;m1=S.m1;m2=S.m2;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2f9_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 n0=S.n0;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{{u64 q=((i64)x1<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;x0=0;}
if((fz!=0&&(fz<0)==fv))goto L2ff;
{int t1=x1,t2=x0;X[tox(r0)]=t1;X[toy(r0)]=t2;}
{r2=(r2+1)&0xffffff;}
{int t1=sx(r2);X[tox(r1)]=t1;}
goto L32a;
L2ff:;{i64 qt1=lim48(b,0);int t1=(int)(qt1>>24),t2=sx(qt1);X[tox(r0)]=t1;X[toy(r0)]=t2;}
goto L32a;
L32a:;{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+n0)&0xffffff;a=(i64)(t2)<<32;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.r0=r0;S.n0=n0;S.m0=m0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;r0=S.r0;n0=S.n0;m0=S.m0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2ff_2(State& S){
i64 a=S.a;i64 b=S.b;u32 r0=S.r0;u32 n0=S.n0;u32 m0=S.m0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{i64 qt1=lim48(b,0);int t1=(int)(qt1>>24),t2=sx(qt1);X[tox(r0)]=t1;X[toy(r0)]=t2;}
goto L32a;
L32a:;{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+n0)&0xffffff;a=(i64)(t2)<<32;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.b=b;S.x0=x0;S.y0=y0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL b=S.b;x0=S.x0;y0=S.y0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_301_2(State& S){
i64 b=S.b;int x0=S.x0;int y0=S.y0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{fv=__builtin_sub_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;}
{{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.r0=r0;S.r1=r1;S.r2=r2;S.n0=n0;S.n2=n2;S.m0=m0;S.m1=m1;S.m2=m2;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;r0=S.r0;r1=S.r1;r2=S.r2;n0=S.n0;n2=S.n2;m0=S.m0;m1=S.m1;m2=S.m2;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_304_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 n0=S.n0;u32 n2=S.n2;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{u32 t1=r2;{u32&r=t1;r=(r+n2)&0xffffff;}int t2=X[aty(t1)];{u64 q=a;b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x1=t2;}
{{u64 q=((i64)x1<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;x0=0;}
if((fz<0)!=fv)goto L30b;
{int t1=x1,t2=x0;X[tox(r0)]=t1;X[toy(r0)]=t2;}
{r2=(r2+1)&0xffffff;}
{int t1=sx(r2);X[tox(r1)]=t1;}
goto L32a;
L30b:;{i64 qt1=lim48(b,0);int t1=(int)(qt1>>24),t2=sx(qt1);X[tox(r0)]=t1;X[toy(r0)]=t2;}
goto L32a;
L32a:;{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+n0)&0xffffff;a=(i64)(t2)<<32;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.r0=r0;S.n0=n0;S.m0=m0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;r0=S.r0;n0=S.n0;m0=S.m0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_30b_2(State& S){
i64 a=S.a;i64 b=S.b;u32 r0=S.r0;u32 n0=S.n0;u32 m0=S.m0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{i64 qt1=lim48(b,0);int t1=(int)(qt1>>24),t2=sx(qt1);X[tox(r0)]=t1;X[toy(r0)]=t2;}
goto L32a;
L32a:;{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+n0)&0xffffff;a=(i64)(t2)<<32;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x1=x1;S.y0=y0;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.n0=n0;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x1=S.x1;y0=S.y0;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;n0=S.n0;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_30d_2(State& S){
i64 a=S.a;i64 b=S.b;int x1=S.x1;int y0=S.y0;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 n0=S.n0;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{int t1=X[aty(r1)];b=(i64)(t1)<<32;}
{fz=fe=b;fv=0;b=(i64)(-1048576)<<32;}
if(fz!=0)goto L31d;
{r4=(r4+1)&0xffffff;{u64 q=b;fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0)goto L318;
{bool c=(x1>>23&1);if(c)goto L32a;}
{int t1=lim(b);u32 t2=r1;r1=(r1+1)&0xffffff;a=((i64)x1<<32);X[toy(t2)]=t1;}

{i64 qt1=lim48(a,0);int t1=(int)(qt1>>24),t2=sx(qt1);X[tox(r1)]=t1;X[toy(r1)]=t2;}
goto L32a;
L318:;{int t1=sx(r2);a=(i64)(t1)<<32;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}

{int t1=lim(a);X[tox(r1)]=t1;}
goto L32a;
L31d:;{int t1=X[atx(r4)],t2=X[aty(r4)];a=((i64)t1<<32)|((i64)(t2&0xffffff)<<8);}
{b=(i64)(1)<<32;}
{int t1=X[0x2d841];y0=t1;}
{{i64 s=b;int n=(y0&63);fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{r2=(r2+1)&0xffffff;{u64 q=b;fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}

{i64 qt1=lim48(a,0);int t1=(int)(qt1>>24),t2=sx(qt1);X[tox(r4)]=t1;X[toy(r4)]=t2;}
if((fz<0)==fv)goto L32a;
{x1=0;}
{int t1=x1;X[toy(r1)]=t1;}
{int t1=sx(r2);X[tox(r1)]=t1;}
L32a:;{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+n0)&0xffffff;a=(i64)(t2)<<32;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x1=x1;S.r0=r0;S.r1=r1;S.r2=r2;S.n0=n0;S.m0=m0;S.m1=m1;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x1=S.x1;r0=S.r0;r1=S.r1;r2=S.r2;n0=S.n0;m0=S.m0;m1=S.m1;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_318_2(State& S){
i64 a=S.a;int x1=S.x1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 n0=S.n0;u32 m0=S.m0;u32 m1=S.m1;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{int t1=sx(r2);a=(i64)(t1)<<32;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}

{int t1=lim(a);X[tox(r1)]=t1;}
goto L32a;
L32a:;{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+n0)&0xffffff;a=(i64)(t2)<<32;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x1=x1;S.y0=y0;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.n0=n0;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x1=S.x1;y0=S.y0;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;n0=S.n0;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_31d_2(State& S){
i64 a=S.a;i64 b=S.b;int x1=S.x1;int y0=S.y0;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 n0=S.n0;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{int t1=X[atx(r4)],t2=X[aty(r4)];a=((i64)t1<<32)|((i64)(t2&0xffffff)<<8);}
{b=(i64)(1)<<32;}
{int t1=X[0x2d841];y0=t1;}
{{i64 s=b;int n=(y0&63);fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{r2=(r2+1)&0xffffff;{u64 q=b;fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}

{i64 qt1=lim48(a,0);int t1=(int)(qt1>>24),t2=sx(qt1);X[tox(r4)]=t1;X[toy(r4)]=t2;}
if((fz<0)==fv)goto L32a;
{x1=0;}
{int t1=x1;X[toy(r1)]=t1;}
{int t1=sx(r2);X[tox(r1)]=t1;}
L32a:;{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+n0)&0xffffff;a=(i64)(t2)<<32;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.y0=y0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;y0=S.y0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_32c_2(State& S){
i64 a=S.a;int x0=S.x0;int y0=S.y0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{SPILL;f_258_2(S);FILL;}
{a=(i64)(186827)<<32;}
{fv=__builtin_add_overflow(a,((i64)y0*32<<9),&a);fz=fe=a;}
{S.ret=0x331;SPILL;f_247_2(S);if(S.skip){S.skip=0;return;}FILL;}
{int t1=X[0x2d78a];int t2=lim(a);x0=t1;y0=t2;}
{a=((i64)y0*x0<<9);fv=0;fz=fe=a;}
{{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.y0=y0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;y0=S.y0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_336_2(State& S){
i64 a=S.a;int x0=S.x0;int y0=S.y0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{SPILL;f_258_2(S);FILL;}
{a=(i64)(186827)<<32;}
{fv=__builtin_add_overflow(a,((i64)y0*32<<9),&a);fz=fe=a;}
{fv=__builtin_add_overflow(a,((i64)y0*4<<9),&a);fz=fe=a;}
{S.ret=0x33c;SPILL;f_247_2(S);if(S.skip){S.skip=0;return;}FILL;}
{int t1=X[0x2d78a];int t2=lim(a);x0=t1;y0=t2;}
{a=((i64)y0*x0<<9);fv=0;fz=fe=a;}
{{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.n1=n1;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;n1=S.n1;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_341_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 n1=S.n1;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{r1=(r1+n1)&0xffffff;}
{S.ret=0x343;SPILL;f_231_2(S);if(S.skip){S.skip=0;return;}FILL;}
{u32 t1=r4;{u32&r=t1;r=(r+0x3)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{fz=fe=a;fv=0;}
if(fz!=0){SPILL;f_2aa62_2(S);FILL;}
{u32 t1=r1;{u32&r=t1;r=(r+0x5)&0xffffff;}r0=((int)t1)&0xffffff;}
{u32 t1=r4;{u32&r=t1;r=(r+0x5)&0xffffff;}r5=((int)t1)&0xffffff;}
goto L34a;
L34a:;{u32 t1=r4;{u32&r=t1;r=(r+0x3)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{fz=fe=a;fv=0;}
if(fz==0)goto L356;
{SPILL;f_2aa77_2(S);FILL;}
{u32 t1=r1;{u32&r=t1;r=(r+0x4)&0xffffff;}int t2=X[atx(t1)];x1=t2;}
{int t1=Y[0x8e0];b=0;fz=fe=0;fv=0;y1=t1;}
{r1=(r1+1)&0xffffff;a=((i64)y1*x1<<9);fv=0;fz=fe=a;}
{int t1=lim(b);u32 t2=r5;{u32&r=t2;r=(r+0x1)&0xffffff;}X[toy(t2)]=t1;}
{int t1=lim(a);x1=t1;}
goto L357;
L356:;{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;x1=t2;}
L357:;{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r5;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r5=(r5+1)&0xffffff;x0=t2;y0=t4;}
{int t1=X[aty(r5)];b=((i64)x1*x0<<9);fv=0;fz=fe=b;y0=t1;}
{fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;y1=131072;}
{u32 t1=r4;{u32&r=t1;r=(r+0x1)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{int t1=X[atx(r0)];{u64 q=((i64)y1<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;a=(i64)(t1)<<32;}
{bool c=(x0>>17&1);if(c)goto L35f;}
if((fz!=0&&(fz<0)==fv)){b=((i64)y1<<32);}
L35f:;{int t1=X[0x2d841];y0=t1;}
{{i64 s=b;int n=(y0&63);fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1-1)&0xffffff;r2=(t2)&0xffffff;}
{bool c=(x0>>17&1);if(c)goto L36e;}
y1=0x80000|(((fe>>55)!=(fe>>63))<<5)|fc|fv<<1|(fz==0)<<2|(fz<0)<<3;
{u32 t1=r4;{u32&r=t1;r=(r+0x2)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{int t1=sx(a>>32);X[tox(r0)]=t1;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;a=(i64)(t2)<<32;}
{int t1=X[aty(r4)];{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t1)<<32;}
{x1=0;}
{int t1=sx(a>>32);a=(i64)(t1)<<32;}
SPILL;S.call(r2,2);return;
L36e:;{y1=0;}
{u32 t1=r4;{u32&r=t1;r=(r+0x2)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{int t1=lim(a);X[tox(r0)]=t1;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;a=(i64)(t2)<<32;}
{int t1=X[aty(r4)];{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t1)<<32;}
{x1=0;}
{int t1=sx(a>>32);a=(i64)(t1)<<32;}
{S.ret=0x376;SPILL;S.call(r2,2);if(S.skip){S.skip=0;return;}FILL;}
{a=b;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_34a_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{u32 t1=r4;{u32&r=t1;r=(r+0x3)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{fz=fe=a;fv=0;}
if(fz==0)goto L356;
{SPILL;f_2aa77_2(S);FILL;}
{u32 t1=r1;{u32&r=t1;r=(r+0x4)&0xffffff;}int t2=X[atx(t1)];x1=t2;}
{int t1=Y[0x8e0];b=0;fz=fe=0;fv=0;y1=t1;}
{r1=(r1+1)&0xffffff;a=((i64)y1*x1<<9);fv=0;fz=fe=a;}
{int t1=lim(b);u32 t2=r5;{u32&r=t2;r=(r+0x1)&0xffffff;}X[toy(t2)]=t1;}
{int t1=lim(a);x1=t1;}
goto L357;
L356:;{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;x1=t2;}
L357:;{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r5;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r5=(r5+1)&0xffffff;x0=t2;y0=t4;}
{int t1=X[aty(r5)];b=((i64)x1*x0<<9);fv=0;fz=fe=b;y0=t1;}
{fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;y1=131072;}
{u32 t1=r4;{u32&r=t1;r=(r+0x1)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{int t1=X[atx(r0)];{u64 q=((i64)y1<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;a=(i64)(t1)<<32;}
{bool c=(x0>>17&1);if(c)goto L35f;}
if((fz!=0&&(fz<0)==fv)){b=((i64)y1<<32);}
L35f:;{int t1=X[0x2d841];y0=t1;}
{{i64 s=b;int n=(y0&63);fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1-1)&0xffffff;r2=(t2)&0xffffff;}
{bool c=(x0>>17&1);if(c)goto L36e;}
y1=0x80000|(((fe>>55)!=(fe>>63))<<5)|fc|fv<<1|(fz==0)<<2|(fz<0)<<3;
{u32 t1=r4;{u32&r=t1;r=(r+0x2)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{int t1=sx(a>>32);X[tox(r0)]=t1;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;a=(i64)(t2)<<32;}
{int t1=X[aty(r4)];{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t1)<<32;}
{x1=0;}
{int t1=sx(a>>32);a=(i64)(t1)<<32;}
SPILL;S.call(r2,2);return;
L36e:;{y1=0;}
{u32 t1=r4;{u32&r=t1;r=(r+0x2)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{int t1=lim(a);X[tox(r0)]=t1;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;a=(i64)(t2)<<32;}
{int t1=X[aty(r4)];{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t1)<<32;}
{x1=0;}
{int t1=sx(a>>32);a=(i64)(t1)<<32;}
{S.ret=0x376;SPILL;S.call(r2,2);if(S.skip){S.skip=0;return;}FILL;}
{a=b;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_356_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;x1=t2;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r5;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r5=(r5+1)&0xffffff;x0=t2;y0=t4;}
{int t1=X[aty(r5)];b=((i64)x1*x0<<9);fv=0;fz=fe=b;y0=t1;}
{fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;y1=131072;}
{u32 t1=r4;{u32&r=t1;r=(r+0x1)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{int t1=X[atx(r0)];{u64 q=((i64)y1<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;a=(i64)(t1)<<32;}
{bool c=(x0>>17&1);if(c)goto L35f;}
if((fz!=0&&(fz<0)==fv)){b=((i64)y1<<32);}
L35f:;{int t1=X[0x2d841];y0=t1;}
{{i64 s=b;int n=(y0&63);fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1-1)&0xffffff;r2=(t2)&0xffffff;}
{bool c=(x0>>17&1);if(c)goto L36e;}
y1=0x80000|(((fe>>55)!=(fe>>63))<<5)|fc|fv<<1|(fz==0)<<2|(fz<0)<<3;
{u32 t1=r4;{u32&r=t1;r=(r+0x2)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{int t1=sx(a>>32);X[tox(r0)]=t1;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;a=(i64)(t2)<<32;}
{int t1=X[aty(r4)];{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t1)<<32;}
{x1=0;}
{int t1=sx(a>>32);a=(i64)(t1)<<32;}
SPILL;S.call(r2,2);return;
L36e:;{y1=0;}
{u32 t1=r4;{u32&r=t1;r=(r+0x2)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{int t1=lim(a);X[tox(r0)]=t1;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;a=(i64)(t2)<<32;}
{int t1=X[aty(r4)];{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t1)<<32;}
{x1=0;}
{int t1=sx(a>>32);a=(i64)(t1)<<32;}
{S.ret=0x376;SPILL;S.call(r2,2);if(S.skip){S.skip=0;return;}FILL;}
{a=b;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y1=y1;S.r0=r0;S.r2=r2;S.r4=r4;S.m0=m0;S.m2=m2;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y1=S.y1;r0=S.r0;r2=S.r2;r4=S.r4;m0=S.m0;m2=S.m2;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_36e_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y1=S.y1;u32 r0=S.r0;u32 r2=S.r2;u32 r4=S.r4;u32 m0=S.m0;u32 m2=S.m2;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{y1=0;}
{u32 t1=r4;{u32&r=t1;r=(r+0x2)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{int t1=lim(a);X[tox(r0)]=t1;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;a=(i64)(t2)<<32;}
{int t1=X[aty(r4)];{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t1)<<32;}
{x1=0;}
{int t1=sx(a>>32);a=(i64)(t1)<<32;}
{S.ret=0x376;SPILL;S.call(r2,2);if(S.skip){S.skip=0;return;}FILL;}
{a=b;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r5=r5;S.m0=m0;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r5=S.r5;m0=S.m0;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_378_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r5=S.r5;u32 m0=S.m0;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;x0=4194304;}
{int t1=lim(b);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;y0=t1;}
{r0=(r0+1)&0xffffff;}
{int t1=lim(a);{u64 q=((i64)y0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;y1=t1;}
if((fz<0)!=fv)goto L383;
if((fz!=0&&(fz<0)==fv))goto L389;
{fv=a==INT64_MIN;a=mag(a);fz=fe=a;b=(i64)(4194304)<<32;}
{int t1=x1;{u64 q=b;fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;X[toy(r5)]=t1;}
{fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a;}
{{u64 q=a;b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
SPILL;return;
L383:;{b=(i64)(8388607)<<32;}
{{u64 q=((i64)y0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{int t1=x1;X[toy(r5)]=t1;}
{int t1=lim(b);y0=t1;}
goto L38d;
L389:;{fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a;x0=-8388608;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{int t1=x1;X[toy(r5)]=t1;}
{int t1=lim(a);y1=t1;}
L38d:;{a=(i64)(186903)<<32;}
{fv=__builtin_add_overflow(a,((i64)y0*16<<9),&a);fz=fe=a;}
{S.ret=0x391;SPILL;f_247_2(S);if(S.skip){S.skip=0;return;}FILL;}
{int t1=lim(a);x0=t1;}
{a=((i64)x0*y1<<9);fv=0;fz=fe=a;}
{{i64 s=a;int n=16;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}

{int t1=lim(a);y1=t1;}
{a=((i64)y1<<32);x0=4194304;}
{int t1=y1;{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;b=(i64)(t1)<<32;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r5=r5;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r5=S.r5;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_383_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r5=S.r5;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{b=(i64)(8388607)<<32;}
{{u64 q=((i64)y0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{int t1=x1;X[toy(r5)]=t1;}
{int t1=lim(b);y0=t1;}
goto L38d;
L38d:;{a=(i64)(186903)<<32;}
{fv=__builtin_add_overflow(a,((i64)y0*16<<9),&a);fz=fe=a;}
{S.ret=0x391;SPILL;f_247_2(S);if(S.skip){S.skip=0;return;}FILL;}
{int t1=lim(a);x0=t1;}
{a=((i64)x0*y1<<9);fv=0;fz=fe=a;}
{{i64 s=a;int n=16;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}

{int t1=lim(a);y1=t1;}
{a=((i64)y1<<32);x0=4194304;}
{int t1=y1;{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;b=(i64)(t1)<<32;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r5=r5;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r5=S.r5;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_389_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r5=S.r5;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a;x0=-8388608;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{int t1=x1;X[toy(r5)]=t1;}
{int t1=lim(a);y1=t1;}
{a=(i64)(186903)<<32;}
{fv=__builtin_add_overflow(a,((i64)y0*16<<9),&a);fz=fe=a;}
{S.ret=0x391;SPILL;f_247_2(S);if(S.skip){S.skip=0;return;}FILL;}
{int t1=lim(a);x0=t1;}
{a=((i64)x0*y1<<9);fv=0;fz=fe=a;}
{{i64 s=a;int n=16;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}

{int t1=lim(a);y1=t1;}
{a=((i64)y1<<32);x0=4194304;}
{int t1=y1;{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;b=(i64)(t1)<<32;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_399_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L399;
L34a:;{u32 t1=r4;{u32&r=t1;r=(r+0x3)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{fz=fe=a;fv=0;}
if(fz==0)goto L356;
{SPILL;f_2aa77_2(S);FILL;}
{u32 t1=r1;{u32&r=t1;r=(r+0x4)&0xffffff;}int t2=X[atx(t1)];x1=t2;}
{int t1=Y[0x8e0];b=0;fz=fe=0;fv=0;y1=t1;}
{r1=(r1+1)&0xffffff;a=((i64)y1*x1<<9);fv=0;fz=fe=a;}
{int t1=lim(b);u32 t2=r5;{u32&r=t2;r=(r+0x1)&0xffffff;}X[toy(t2)]=t1;}
{int t1=lim(a);x1=t1;}
goto L357;
L356:;{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;x1=t2;}
L357:;{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r5;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r5=(r5+1)&0xffffff;x0=t2;y0=t4;}
{int t1=X[aty(r5)];b=((i64)x1*x0<<9);fv=0;fz=fe=b;y0=t1;}
{fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;y1=131072;}
{u32 t1=r4;{u32&r=t1;r=(r+0x1)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{int t1=X[atx(r0)];{u64 q=((i64)y1<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;a=(i64)(t1)<<32;}
{bool c=(x0>>17&1);if(c)goto L35f;}
if((fz!=0&&(fz<0)==fv)){b=((i64)y1<<32);}
L35f:;{int t1=X[0x2d841];y0=t1;}
{{i64 s=b;int n=(y0&63);fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1-1)&0xffffff;r2=(t2)&0xffffff;}
{bool c=(x0>>17&1);if(c)goto L36e;}
y1=0x80000|(((fe>>55)!=(fe>>63))<<5)|fc|fv<<1|(fz==0)<<2|(fz<0)<<3;
{u32 t1=r4;{u32&r=t1;r=(r+0x2)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{int t1=sx(a>>32);X[tox(r0)]=t1;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;a=(i64)(t2)<<32;}
{int t1=X[aty(r4)];{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t1)<<32;}
{x1=0;}
{int t1=sx(a>>32);a=(i64)(t1)<<32;}
SPILL;S.call(r2,2);return;
L36e:;{y1=0;}
{u32 t1=r4;{u32&r=t1;r=(r+0x2)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{int t1=lim(a);X[tox(r0)]=t1;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;a=(i64)(t2)<<32;}
{int t1=X[aty(r4)];{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t1)<<32;}
{x1=0;}
{int t1=sx(a>>32);a=(i64)(t1)<<32;}
{S.ret=0x376;SPILL;S.call(r2,2);if(S.skip){S.skip=0;return;}FILL;}
{a=b;}
SPILL;return;
L399:;{int t1=sx(r0);r5=(t1)&0xffffff;}
{u32 t1=r1;{u32&r=t1;r=(r-0x2b)&0xffffff;}r1=((int)t1)&0xffffff;}
{S.ret=0x39c;SPILL;f_231_2(S);if(S.skip){S.skip=0;return;}FILL;}
goto L34a;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.r1=r1;S.n1=n1;S.m1=m1;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;r1=S.r1;n1=S.n1;m1=S.m1;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_39d_2(State& S){
i64 a=S.a;u32 r1=S.r1;u32 n1=S.n1;u32 m1=S.m1;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L39d;
L128:;SPILL;return;
L39d:;{n1=(0)&0xffffff;}
goto L2a9d9;
L2a9d9:;{int t1=lim(a);X[0x2caf2]=t1;}
{int t1=X[0xd];a=(i64)(t1)<<32;}
{int t1=X[0x1];fz=fe=a;fv=0;r1=(t1)&0xffffff;}
if((fz==0||(fz<0)!=fv))goto L128;
{int t1=sx(r1);u32 t2=r1;{u32&r=t2;r=(r-0x40)&0xffffff;}X[tox(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_3a0_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L3a0;
L34a:;{u32 t1=r4;{u32&r=t1;r=(r+0x3)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{fz=fe=a;fv=0;}
if(fz==0)goto L356;
{SPILL;f_2aa77_2(S);FILL;}
{u32 t1=r1;{u32&r=t1;r=(r+0x4)&0xffffff;}int t2=X[atx(t1)];x1=t2;}
{int t1=Y[0x8e0];b=0;fz=fe=0;fv=0;y1=t1;}
{r1=(r1+1)&0xffffff;a=((i64)y1*x1<<9);fv=0;fz=fe=a;}
{int t1=lim(b);u32 t2=r5;{u32&r=t2;r=(r+0x1)&0xffffff;}X[toy(t2)]=t1;}
{int t1=lim(a);x1=t1;}
goto L357;
L356:;{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;x1=t2;}
L357:;{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r5;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r5=(r5+1)&0xffffff;x0=t2;y0=t4;}
{int t1=X[aty(r5)];b=((i64)x1*x0<<9);fv=0;fz=fe=b;y0=t1;}
{fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;y1=131072;}
{u32 t1=r4;{u32&r=t1;r=(r+0x1)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{int t1=X[atx(r0)];{u64 q=((i64)y1<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;a=(i64)(t1)<<32;}
{bool c=(x0>>17&1);if(c)goto L35f;}
if((fz!=0&&(fz<0)==fv)){b=((i64)y1<<32);}
L35f:;{int t1=X[0x2d841];y0=t1;}
{{i64 s=b;int n=(y0&63);fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1-1)&0xffffff;r2=(t2)&0xffffff;}
{bool c=(x0>>17&1);if(c)goto L36e;}
y1=0x80000|(((fe>>55)!=(fe>>63))<<5)|fc|fv<<1|(fz==0)<<2|(fz<0)<<3;
{u32 t1=r4;{u32&r=t1;r=(r+0x2)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{int t1=sx(a>>32);X[tox(r0)]=t1;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;a=(i64)(t2)<<32;}
{int t1=X[aty(r4)];{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t1)<<32;}
{x1=0;}
{int t1=sx(a>>32);a=(i64)(t1)<<32;}
SPILL;S.call(r2,2);return;
L36e:;{y1=0;}
{u32 t1=r4;{u32&r=t1;r=(r+0x2)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{int t1=lim(a);X[tox(r0)]=t1;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;a=(i64)(t2)<<32;}
{int t1=X[aty(r4)];{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t1)<<32;}
{x1=0;}
{int t1=sx(a>>32);a=(i64)(t1)<<32;}
{S.ret=0x376;SPILL;S.call(r2,2);if(S.skip){S.skip=0;return;}FILL;}
{a=b;}
SPILL;return;
L3a0:;{int t1=sx(r0);r5=(t1)&0xffffff;}
{u32 t1=r1;{u32&r=t1;r=(r-0x23)&0xffffff;}r1=((int)t1)&0xffffff;}
{S.ret=0x3a3;SPILL;f_231_2(S);if(S.skip){S.skip=0;return;}FILL;}
goto L34a;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.r1=r1;S.n1=n1;S.m1=m1;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;r1=S.r1;n1=S.n1;m1=S.m1;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_3a4_2(State& S){
i64 a=S.a;u32 r1=S.r1;u32 n1=S.n1;u32 m1=S.m1;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L3a4;
L128:;SPILL;return;
L3a4:;{n1=(8)&0xffffff;}
goto L2a9d9;
L2a9d9:;{int t1=lim(a);X[0x2caf2]=t1;}
{int t1=X[0xd];a=(i64)(t1)<<32;}
{int t1=X[0x1];fz=fe=a;fv=0;r1=(t1)&0xffffff;}
if((fz==0||(fz<0)!=fv))goto L128;
{int t1=sx(r1);u32 t2=r1;{u32&r=t2;r=(r-0x40)&0xffffff;}X[tox(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.r0=r0;S.r1=r1;S.r5=r5;S.m0=m0;S.m1=m1;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;r0=S.r0;r1=S.r1;r5=S.r5;m0=S.m0;m1=S.m1;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_3a7_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;u32 r0=S.r0;u32 r1=S.r1;u32 r5=S.r5;u32 m0=S.m0;u32 m1=S.m1;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{int t1=sx(r0);r5=(t1)&0xffffff;}
{u32 t1=r1;{u32&r=t1;r=(r-0x1b)&0xffffff;}r1=((int)t1)&0xffffff;}
{S.ret=0x3aa;SPILL;f_231_2(S);if(S.skip){S.skip=0;return;}FILL;}
{S.ret=0x3ab;SPILL;f_34a_2(S);if(S.skip){S.skip=0;return;}FILL;}
{int t1=X[0x1];r1=(t1)&0xffffff;}
{int t1=X[0x3];r0=(t1)&0xffffff;}
{int t1=X[0x2d841];y0=t1;}
{u32 t1=r1;{u32&r=t1;r=(r-0x2c)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{u32 t1=r0;{u32&r=t1;r=(r+0x13)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{{i64 s=b;int n=(y0&63);fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{int t1=lim(a);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x1=t1;}

{int t1=lim(b);u32 t2=r0;{u32&r=t2;r=(r+0x13)&0xffffff;}X[toy(t2)]=t1;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}

{int t1=lim(b);x0=t1;}
{a=((i64)x1*x0<<9);fv=0;fz=fe=a;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.r0=r0;S.r1=r1;S.n1=n1;S.m0=m0;S.m1=m1;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;r0=S.r0;r1=S.r1;n1=S.n1;m0=S.m0;m1=S.m1;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_3ba_2(State& S){
i64 a=S.a;int x0=S.x0;u32 r0=S.r0;u32 r1=S.r1;u32 n1=S.n1;u32 m0=S.m0;u32 m1=S.m1;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L3ba;
L128:;SPILL;return;
L3ba:;{x0=-1048576;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x13)&0xffffff;}X[toy(t2)]=t1;}
{n1=(16)&0xffffff;}
goto L2a9d9;
L2a9d9:;{int t1=lim(a);X[0x2caf2]=t1;}
{int t1=X[0xd];a=(i64)(t1)<<32;}
{int t1=X[0x1];fz=fe=a;fv=0;r1=(t1)&0xffffff;}
if((fz==0||(fz<0)!=fv))goto L128;
{int t1=sx(r1);u32 t2=r1;{u32&r=t2;r=(r-0x40)&0xffffff;}X[tox(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r4=r4;S.r5=r5;S.r6=r6;S.n0=n0;S.m0=m0;S.m1=m1;S.m4=m4;S.m5=m5;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r4=S.r4;r5=S.r5;r6=S.r6;n0=S.n0;m0=S.m0;m1=S.m1;m4=S.m4;m5=S.m5;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_3ce_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r4=S.r4;u32 r5=S.r5;u32 r6=S.r6;u32 n0=S.n0;u32 m0=S.m0;u32 m1=S.m1;u32 m4=S.m4;u32 m5=S.m5;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{int t1=X[0x2da29];a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;}
if((fz!=0&&(fz<0)==fv)){SPILL;f_2ace1_2(S);FILL;}
{int t1=X[0x2da28];a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;}
if(fz!=0)goto L2abec;
SPILL;return;
L2abec:;{u32 t1=r0;int t2=X[atx(t1)];r0=(r0-n0)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t2;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r5;int t4=X[aty(t3)];r0=(r0-1)&0xffffff;r5=(r5-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y1*x1<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r5;int t4=X[aty(t3)];r0=(r0+n0)&0xffffff;r5=(r5+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x0=t2;y0=t4;}
{int t1=lim(a);fv=__builtin_add_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;y1=t1;}
{int t1=y1;u32 t2=r6;r6=agu(r6,sx(1),m6);fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;X[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[aty(t1)];r5=(r5+1)&0xffffff;x0=t2;}
{int t1=lim(b);u32 t2=r6;r6=agu(r6,sx(1),m6);X[toy(t2)]=t1;}
{int t1=lim(b);u32 t2=r4;r4=(r4-1)&0xffffff;X[toy(t2)]=t1;}
{int t1=y1;u32 t2=r4;r4=(r4-1)&0xffffff;X[toy(t2)]=t1;}
{int t1=x0;u32 t2=r4;r4=(r4-1)&0xffffff;X[toy(t2)]=t1;}
{int t1=y0;X[toy(r4)]=t1;}
{int t1=sx(m1);m0=(t1)&0xffffff;}
;

SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_3d9_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L3d9;
L247:;{int t1=X[0x2cac1];y0=t1;}
{{i64 s=b;int n=(y0&63);fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1-1)&0xffffff;r2=(t2)&0xffffff;}
{bool c=(x0>>17&1);if(c)goto L256;}
y1=0x80000|(((fe>>55)!=(fe>>63))<<5)|fc|fv<<1|(fz==0)<<2|(fz<0)<<3;
{u32 t1=r4;{u32&r=t1;r=(r+0x2)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{int t1=sx(a>>32);X[tox(r0)]=t1;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;a=(i64)(t2)<<32;}
{int t1=X[aty(r4)];{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t1)<<32;}
{x1=0;}
{int t1=sx(a>>32);a=(i64)(t1)<<32;}
SPILL;S.call(r2,2);return;
L256:;{y1=0;}
{u32 t1=r4;{u32&r=t1;r=(r+0x2)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{int t1=lim(a);X[tox(r0)]=t1;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;a=(i64)(t2)<<32;}
{int t1=X[aty(r4)];{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t1)<<32;}
{x1=0;}
{int t1=sx(a>>32);a=(i64)(t1)<<32;}
{S.ret=0x25e;SPILL;S.call(r2,2);if(S.skip){S.skip=0;return;}FILL;}
{a=b;}
SPILL;return;
L3d9:;{SPILL;f_258_2(S);FILL;}
{int t1=lim(a);a=(i64)(186952)<<32;y0=t1;}
{fv=__builtin_add_overflow(a,((i64)y0*32<<9),&a);fz=fe=a;}
goto L247;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.y0=y0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;y0=S.y0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_3de_2(State& S){
i64 a=S.a;i64 b=S.b;int y0=S.y0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{SPILL;f_258_2(S);FILL;}
{int t1=lim(a);a=(i64)(186952)<<32;y0=t1;}
{fv=__builtin_add_overflow(a,((i64)y0*32<<9),&a);fz=fe=a;}
{S.ret=0x3e3;SPILL;f_247_2(S);if(S.skip){S.skip=0;return;}FILL;}
{int t1=lim(a);a=((i64)y0<<32);b=(i64)(t1)<<32;}
{{i64 s=a;int n=2;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.y0=y0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;y0=S.y0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_3ea_2(State& S){
i64 a=S.a;int y0=S.y0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{SPILL;f_258_2(S);FILL;}
{int t1=lim(a);a=(i64)(186952)<<32;y0=t1;}
{fv=__builtin_add_overflow(a,((i64)y0*32<<9),&a);fz=fe=a;}
{S.ret=0x3ef;SPILL;f_247_2(S);if(S.skip){S.skip=0;return;}FILL;}
{{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{fv=__builtin_add_overflow(a,((i64)y0*4194304<<9),&a);fz=fe=a;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.y0=y0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;y0=S.y0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_3f2_2(State& S){
i64 a=S.a;int y0=S.y0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{fv=__builtin_add_overflow(a,((i64)y0*4194304<<9),&a);fz=fe=a;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_481_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_482_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_483_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_484_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_485_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_486_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_487_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_488_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y1=y1;S.r0=r0;S.r4=r4;S.r5=r5;S.m0=m0;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y1=S.y1;r0=S.r0;r4=S.r4;r5=S.r5;m0=S.m0;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_489_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y1=S.y1;u32 r0=S.r0;u32 r4=S.r4;u32 r5=S.r5;u32 m0=S.m0;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{int t1=Y[0xa];x1=t1;}
{int t1=lim(b);x1=t1;}
{int t1=lim(b);x1=t1;}
{int t1=lim(b);x1=t1;}
{int t1=lim(b);x1=t1;}
{b=((i64)x1*x0<<9);fv=0;fz=fe=b;}
{b=((i64)x1*x0<<9);fv=0;fz=fe=b;}
{b=((i64)x1*x0<<9);fv=0;fz=fe=b;}
{u32 t1=r4;{u32&r=t1;r=(r+0x17)&0xffffff;}int t2=X[aty(t1)];x1=t2;}
{u32 t1=r4;{u32&r=t1;r=(r+0x17)&0xffffff;}int t2=X[aty(t1)];x1=t2;}
{int t1=Y[0xc];y1=t1;}
{int t1=Y[0xc];y1=t1;}
{int t1=Y[0xc];y1=t1;}
{fv=__builtin_add_overflow(a,((i64)y1*x1<<9),&a);fz=fe=a;}
{fv=__builtin_add_overflow(a,((i64)y1*x1<<9),&a);fz=fe=a;}
{fv=__builtin_add_overflow(a,((i64)y1*x1<<9),&a);fz=fe=a;}
{int t1=S.program(r5);}
{int t1=S.program(r5);}
{int t1=S.program(r5);}
{int t1=S.program(r5);}
{u32 t1=r0;{u32&r=t1;r=(r+0x3)&0xffffff;}int t2=X[aty(t1)];b=(i64)(t2)<<32;}
{u32 t1=r0;{u32&r=t1;r=(r+0x3)&0xffffff;}int t2=X[aty(t1)];b=(i64)(t2)<<32;}
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_4a0_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_4a1_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_4a2_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_4a3_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_4a4_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_4a5_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_4a6_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_4a7_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_4a8_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_4a9_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.r5=r5;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;r5=S.r5;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_4aa_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;u32 r5=S.r5;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
if((fz<0)!=fv){a=((i64)x0<<32);}
{{u64 q=((i64)x1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x1=4584552;}
{{u64 q=((i64)x1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x1=4584552;}
{{i64 s=b;int n=6;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{{i64 s=b;int n=6;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{{i64 s=b;int n=6;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{int t1=S.program(r5);}
{int t1=S.program(r5);}
{int t1=lim(b);x1=t1;}
{int t1=lim(b);x1=t1;}
{int t1=lim(b);x1=t1;}
{b=((i64)x1*x0<<9);fv=0;fz=fe=b;}
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_4b9_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_4ba_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_4bb_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_4bc_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_4bd_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_4be_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_4bf_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_4c0_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_4c1_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_4c2_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_4c3_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_4c4_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_4c5_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_4c6_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_4c7_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_4c8_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_4c9_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_4ca_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_4cb_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_4cc_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_4cd_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_4ce_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_4d0_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_4d1_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_4d2_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_4d3_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_4d4_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_4d5_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_4d7_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_4d8_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_4d9_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_4da_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_4db_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_4dc_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_4dd_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_4de_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_4df_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_4e0_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_4e1_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_4e2_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_4e3_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_4e4_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_4e5_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_4e6_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_4e7_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_4e8_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_4e9_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_4ea_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_4eb_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_4ec_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_4ed_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_4ef_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_4f1_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_4f2_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_4f3_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_4f4_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_4f5_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_4f6_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_4f7_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_4f8_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_4f9_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_4fa_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_4fb_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_4fc_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_4fd_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_4fe_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_4ff_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_500_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_501_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_502_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_503_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_504_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_505_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_506_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_507_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_508_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_509_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_50a_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_50b_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_50c_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_50d_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_50e_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_50f_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_510_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_511_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_512_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_513_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_514_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_515_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_516_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_517_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_518_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_519_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_51a_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_51b_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_51c_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_51d_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_51e_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_51f_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_520_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_521_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_522_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_523_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_524_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_525_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_526_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_527_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_528_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_529_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_52a_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_52b_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_52c_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_52d_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_52e_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_52f_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_530_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_531_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_532_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_533_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_534_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_535_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_536_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_537_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_538_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_539_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_53a_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_53b_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_53c_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_53d_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_53e_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_53f_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_540_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_541_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_542_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_543_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_544_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_545_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_547_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_548_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_549_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_54a_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_54b_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_54c_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_54d_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_54e_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_54f_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_550_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_551_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_552_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_553_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_554_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_555_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_556_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_557_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_558_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_559_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_55a_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_55b_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_55c_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_55d_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_55e_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_55f_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_561_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_562_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_563_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_564_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_565_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_566_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_567_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_568_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_569_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_56a_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_56b_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_56c_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_56d_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_56e_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_56f_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_571_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_572_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_573_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_574_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_575_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_576_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_577_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_578_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_579_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_57a_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_57b_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_57c_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_57d_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_57e_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_57f_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_580_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_581_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_582_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_583_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_584_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_585_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_586_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_587_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_588_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_589_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_58a_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_58b_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_58c_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_58d_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_58e_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_58f_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_591_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_592_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_593_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_594_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_595_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_596_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_598_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_599_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_59a_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_59b_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_59c_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_59d_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_59e_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_59f_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_5a0_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_5a1_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_5a2_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_5a3_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_5a4_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_5a5_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_5a6_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_5a7_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_5a8_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_5a9_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_5aa_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_5ab_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_5ac_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_5ad_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_5ae_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_5af_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_5b0_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_5b1_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_5b2_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_5b3_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_5b4_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_5b5_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_5b6_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_5b7_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_5b8_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_5b9_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_5ba_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_5bb_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_5bc_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_5bd_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_5be_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_5bf_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_5c0_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_5c1_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_5c2_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_5c3_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_5c4_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_5c5_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_5c7_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_5c8_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_5c9_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_5ca_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_5cb_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_5cc_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_5cd_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_5ce_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_5cf_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_5d0_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_5d1_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_5d2_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_5d3_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_5d4_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_5d5_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_5d6_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_5d7_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_5d8_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_5d9_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_5da_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_5db_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_5dc_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_5dd_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_5de_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_5df_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_5e0_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_5e1_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_5e2_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_5e3_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_5e4_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_5e5_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_5e6_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_5e7_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_5e8_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_5e9_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_5ea_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_5eb_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_5ec_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_5ed_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_5ee_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_5ef_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_5f0_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_5f1_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_5f2_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_5f3_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_5f4_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_5f7_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_5f8_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_5f9_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_5fa_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_5fb_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_5fc_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_5fd_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_5fe_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_5ff_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_600_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_601_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_602_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_603_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_605_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_606_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_607_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_608_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_60a_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_60c_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_60d_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_60e_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_60f_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_610_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_611_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_612_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_614_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_615_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_616_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_617_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_618_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_619_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_61a_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_61b_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_61c_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_61d_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_61e_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_61f_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_620_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_621_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_622_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_623_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_624_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_625_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_626_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_627_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_628_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_629_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_62a_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_62b_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_62c_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_62d_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_62e_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_62f_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_630_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_631_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_632_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_634_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_635_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_636_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_637_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_638_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_63b_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_63c_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_63d_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_63e_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_63f_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_640_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_641_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_642_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_643_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_644_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_645_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_646_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_647_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_648_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_649_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_64a_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_64b_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_64c_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_64e_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_64f_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_651_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_652_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_653_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_654_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_655_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_657_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_658_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_659_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_65a_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_65b_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_65c_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_65d_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_65e_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_65f_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_660_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_661_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_662_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_663_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_664_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_665_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_666_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L667;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_667_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
L667:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_668_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L668;
L667:;goto L667;
L668:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_669_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L669;
L667:;goto L667;
L669:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_66a_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L66a;
L667:;goto L667;
L66a:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_66b_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L66b;
L667:;goto L667;
L66b:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_66d_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L66d;
L667:;goto L667;
L66d:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_66e_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L66e;
L667:;goto L667;
L66e:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_66f_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L66f;
L667:;goto L667;
L66f:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_670_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L670;
L667:;goto L667;
L670:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_671_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L671;
L667:;goto L667;
L671:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_672_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L672;
L667:;goto L667;
L672:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_673_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L673;
L667:;goto L667;
L673:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_674_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L674;
L667:;goto L667;
L674:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_675_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L675;
L667:;goto L667;
L675:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_677_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L677;
L667:;goto L667;
L677:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_678_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L678;
L667:;goto L667;
L678:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_679_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L679;
L667:;goto L667;
L679:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_67a_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L67a;
L667:;goto L667;
L67a:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_67b_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L67b;
L667:;goto L667;
L67b:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_67c_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L67c;
L667:;goto L667;
L67c:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_67e_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L67e;
L667:;goto L667;
L67e:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_67f_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L67f;
L667:;goto L667;
L67f:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_680_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L680;
L667:;goto L667;
L680:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_681_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L681;
L667:;goto L667;
L681:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_682_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L682;
L667:;goto L667;
L682:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_685_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L685;
L667:;goto L667;
L685:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_686_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L686;
L667:;goto L667;
L686:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_687_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L687;
L667:;goto L667;
L687:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_688_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L688;
L667:;goto L667;
L688:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_689_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L689;
L667:;goto L667;
L689:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_68a_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L68a;
L667:;goto L667;
L68a:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_68b_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L68b;
L667:;goto L667;
L68b:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_68d_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L68d;
L667:;goto L667;
L68d:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_68e_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L68e;
L667:;goto L667;
L68e:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_68f_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L68f;
L667:;goto L667;
L68f:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_690_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L690;
L667:;goto L667;
L690:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_691_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L691;
L667:;goto L667;
L691:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_692_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L692;
L667:;goto L667;
L692:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_693_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L693;
L667:;goto L667;
L693:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_694_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L694;
L667:;goto L667;
L694:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_695_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L695;
L667:;goto L667;
L695:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_696_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L696;
L667:;goto L667;
L696:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_697_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L697;
L667:;goto L667;
L697:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_698_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L698;
L667:;goto L667;
L698:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_699_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L699;
L667:;goto L667;
L699:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_69a_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L69a;
L667:;goto L667;
L69a:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_69b_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L69b;
L667:;goto L667;
L69b:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_69c_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L69c;
L667:;goto L667;
L69c:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_69d_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L69d;
L667:;goto L667;
L69d:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_69e_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L69e;
L667:;goto L667;
L69e:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_69f_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L69f;
L667:;goto L667;
L69f:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_6a0_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L6a0;
L667:;goto L667;
L6a0:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_6a1_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L6a1;
L667:;goto L667;
L6a1:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_6a2_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L6a2;
L667:;goto L667;
L6a2:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_6a3_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L6a3;
L667:;goto L667;
L6a3:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_6a4_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L6a4;
L667:;goto L667;
L6a4:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_6a5_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L6a5;
L667:;goto L667;
L6a5:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_6a6_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L6a6;
L667:;goto L667;
L6a6:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_6a7_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L6a7;
L667:;goto L667;
L6a7:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_6a8_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L6a8;
L667:;goto L667;
L6a8:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_6a9_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L6a9;
L667:;goto L667;
L6a9:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_6aa_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L6aa;
L667:;goto L667;
L6aa:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_6ab_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L6ab;
L667:;goto L667;
L6ab:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_6ac_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L6ac;
L667:;goto L667;
L6ac:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_6ad_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L6ad;
L667:;goto L667;
L6ad:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_6ae_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L6ae;
L667:;goto L667;
L6ae:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_6af_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L6af;
L667:;goto L667;
L6af:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_6b0_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L6b0;
L667:;goto L667;
L6b0:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_6b1_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L6b1;
L667:;goto L667;
L6b1:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_6b2_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L6b2;
L667:;goto L667;
L6b2:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_6b3_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L6b3;
L667:;goto L667;
L6b3:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_6b4_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L6b4;
L667:;goto L667;
L6b4:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_6b5_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L6b5;
L667:;goto L667;
L6b5:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_6b6_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L6b6;
L667:;goto L667;
L6b6:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_6b7_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L6b7;
L667:;goto L667;
L6b7:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_6b8_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L6b8;
L667:;goto L667;
L6b8:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_6b9_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L6b9;
L667:;goto L667;
L6b9:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_6ba_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L6ba;
L667:;goto L667;
L6ba:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_6bb_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L6bb;
L667:;goto L667;
L6bb:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_6bc_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L6bc;
L667:;goto L667;
L6bc:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_6bd_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L6bd;
L667:;goto L667;
L6bd:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_6be_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L6be;
L667:;goto L667;
L6be:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_6c0_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L6c0;
L667:;goto L667;
L6c0:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_6c1_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L6c1;
L667:;goto L667;
L6c1:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_6c3_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L6c3;
L667:;goto L667;
L6c3:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_6c4_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L6c4;
L667:;goto L667;
L6c4:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_6c6_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L6c6;
L667:;goto L667;
L6c6:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_6c7_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L6c7;
L667:;goto L667;
L6c7:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_6c8_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L6c8;
L667:;goto L667;
L6c8:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_6c9_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L6c9;
L667:;goto L667;
L6c9:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_6ca_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L6ca;
L667:;goto L667;
L6ca:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_6cb_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L6cb;
L667:;goto L667;
L6cb:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_6cc_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L6cc;
L667:;goto L667;
L6cc:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_6ce_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L6ce;
L667:;goto L667;
L6ce:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_6d0_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L6d0;
L667:;goto L667;
L6d0:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_6d2_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L6d2;
L667:;goto L667;
L6d2:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_6d3_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L6d3;
L667:;goto L667;
L6d3:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_6d4_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L6d4;
L667:;goto L667;
L6d4:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_6d5_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L6d5;
L667:;goto L667;
L6d5:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_6d6_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L6d6;
L667:;goto L667;
L6d6:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_6d8_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L6d8;
L667:;goto L667;
L6d8:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_6d9_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L6d9;
L667:;goto L667;
L6d9:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_6db_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L6db;
L667:;goto L667;
L6db:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_6dc_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L6dc;
L667:;goto L667;
L6dc:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_6dd_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L6dd;
L667:;goto L667;
L6dd:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_6de_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L6de;
L667:;goto L667;
L6de:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_6df_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L6df;
L667:;goto L667;
L6df:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_6e0_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L6e0;
L667:;goto L667;
L6e0:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_6e2_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L6e2;
L667:;goto L667;
L6e2:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_6e3_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L6e3;
L667:;goto L667;
L6e3:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_6e4_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L6e4;
L667:;goto L667;
L6e4:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_6e6_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L6e6;
L667:;goto L667;
L6e6:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_6e7_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L6e7;
L667:;goto L667;
L6e7:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_6e8_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L6e8;
L667:;goto L667;
L6e8:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_6e9_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L6e9;
L667:;goto L667;
L6e9:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_6eb_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L6eb;
L667:;goto L667;
L6eb:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_6ec_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L6ec;
L667:;goto L667;
L6ec:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_6ed_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L6ed;
L667:;goto L667;
L6ed:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_6ee_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L6ee;
L667:;goto L667;
L6ee:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_6f0_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L6f0;
L667:;goto L667;
L6f0:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_6f1_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L6f1;
L667:;goto L667;
L6f1:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_6f2_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L6f2;
L667:;goto L667;
L6f2:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_6f4_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L6f4;
L667:;goto L667;
L6f4:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_6f5_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L6f5;
L667:;goto L667;
L6f5:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_6f6_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L6f6;
L667:;goto L667;
L6f6:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_6f7_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L6f7;
L667:;goto L667;
L6f7:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_6f8_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L6f8;
L667:;goto L667;
L6f8:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_6f9_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L6f9;
L667:;goto L667;
L6f9:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_6fa_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L6fa;
L667:;goto L667;
L6fa:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_6fb_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L6fb;
L667:;goto L667;
L6fb:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_6fc_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L6fc;
L667:;goto L667;
L6fc:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_6fe_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L6fe;
L667:;goto L667;
L6fe:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_700_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L700;
L667:;goto L667;
L700:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_701_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L701;
L667:;goto L667;
L701:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_702_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L702;
L667:;goto L667;
L702:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_703_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L703;
L667:;goto L667;
L703:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_704_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L704;
L667:;goto L667;
L704:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_707_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L707;
L667:;goto L667;
L707:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_708_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L708;
L667:;goto L667;
L708:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_70a_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L70a;
L667:;goto L667;
L70a:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_70b_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L70b;
L667:;goto L667;
L70b:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_70c_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L70c;
L667:;goto L667;
L70c:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_70d_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L70d;
L667:;goto L667;
L70d:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_70e_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L70e;
L667:;goto L667;
L70e:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_70f_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L70f;
L667:;goto L667;
L70f:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_710_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L710;
L667:;goto L667;
L710:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_712_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L712;
L667:;goto L667;
L712:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_714_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L714;
L667:;goto L667;
L714:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_715_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L715;
L667:;goto L667;
L715:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_716_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L716;
L667:;goto L667;
L716:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_717_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L717;
L667:;goto L667;
L717:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_718_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L718;
L667:;goto L667;
L718:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_719_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L719;
L667:;goto L667;
L719:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_71c_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L71c;
L667:;goto L667;
L71c:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_71d_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L71d;
L667:;goto L667;
L71d:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_71e_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L71e;
L667:;goto L667;
L71e:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_71f_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L71f;
L667:;goto L667;
L71f:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_720_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L720;
L667:;goto L667;
L720:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_721_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L721;
L667:;goto L667;
L721:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_722_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L722;
L667:;goto L667;
L722:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_723_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L723;
L667:;goto L667;
L723:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_724_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L724;
L667:;goto L667;
L724:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_725_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L725;
L667:;goto L667;
L725:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_726_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L726;
L667:;goto L667;
L726:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_728_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L728;
L667:;goto L667;
L728:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_729_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L729;
L667:;goto L667;
L729:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_72a_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L72a;
L667:;goto L667;
L72a:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_72b_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L72b;
L667:;goto L667;
L72b:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_72c_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L72c;
L667:;goto L667;
L72c:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_72d_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L72d;
L667:;goto L667;
L72d:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_72e_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L72e;
L667:;goto L667;
L72e:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_72f_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L72f;
L667:;goto L667;
L72f:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_730_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L730;
L667:;goto L667;
L730:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_731_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L731;
L667:;goto L667;
L731:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_733_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L733;
L667:;goto L667;
L733:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_734_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L734;
L667:;goto L667;
L734:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_735_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L735;
L667:;goto L667;
L735:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_736_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L736;
L667:;goto L667;
L736:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_738_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L738;
L667:;goto L667;
L738:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_739_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L739;
L667:;goto L667;
L739:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_73b_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L73b;
L667:;goto L667;
L73b:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_73d_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L73d;
L667:;goto L667;
L73d:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_73e_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L73e;
L667:;goto L667;
L73e:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_73f_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L73f;
L667:;goto L667;
L73f:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_740_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L740;
L667:;goto L667;
L740:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_741_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L741;
L667:;goto L667;
L741:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_744_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L744;
L667:;goto L667;
L744:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_745_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L745;
L667:;goto L667;
L745:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_748_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L748;
L667:;goto L667;
L748:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_749_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L749;
L667:;goto L667;
L749:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_74a_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L74a;
L667:;goto L667;
L74a:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_74b_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L74b;
L667:;goto L667;
L74b:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_74c_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L74c;
L667:;goto L667;
L74c:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_74e_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L74e;
L667:;goto L667;
L74e:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_74f_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L74f;
L667:;goto L667;
L74f:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_750_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L750;
L667:;goto L667;
L750:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_751_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L751;
L667:;goto L667;
L751:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_753_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L753;
L667:;goto L667;
L753:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_755_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L755;
L667:;goto L667;
L755:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_756_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L756;
L667:;goto L667;
L756:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_758_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L758;
L667:;goto L667;
L758:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_759_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L759;
L667:;goto L667;
L759:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_75a_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L75a;
L667:;goto L667;
L75a:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_75b_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L75b;
L667:;goto L667;
L75b:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_75c_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L75c;
L667:;goto L667;
L75c:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_75d_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L75d;
L667:;goto L667;
L75d:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_75e_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L75e;
L667:;goto L667;
L75e:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_75f_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L75f;
L667:;goto L667;
L75f:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_761_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L761;
L667:;goto L667;
L761:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_762_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L762;
L667:;goto L667;
L762:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_763_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L763;
L667:;goto L667;
L763:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_764_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L764;
L667:;goto L667;
L764:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_765_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L765;
L667:;goto L667;
L765:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_766_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L766;
L667:;goto L667;
L766:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_767_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L767;
L667:;goto L667;
L767:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_768_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L768;
L667:;goto L667;
L768:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_76a_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L76a;
L667:;goto L667;
L76a:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_76c_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L76c;
L667:;goto L667;
L76c:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_76d_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L76d;
L667:;goto L667;
L76d:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_76e_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L76e;
L667:;goto L667;
L76e:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_76f_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L76f;
L667:;goto L667;
L76f:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_770_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L770;
L667:;goto L667;
L770:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_772_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L772;
L667:;goto L667;
L772:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_773_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L773;
L667:;goto L667;
L773:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_774_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L774;
L667:;goto L667;
L774:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_775_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L775;
L667:;goto L667;
L775:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_777_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L777;
L667:;goto L667;
L777:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_778_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L778;
L667:;goto L667;
L778:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_77d_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L77d;
L667:;goto L667;
L77d:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_77e_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L77e;
L667:;goto L667;
L77e:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_77f_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L77f;
L667:;goto L667;
L77f:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.x1=x1;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;x1=S.x1;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_780_2(State& S){
i64 a=S.a;int x0=S.x0;int x1=S.x1;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L780;
L667:;goto L667;
L780:;{fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;}
{fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;}
{fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;}
{fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;}
{int t1=lim(a);X[0x5e7000]=t1;}
{int t1=lim(a);X[0x5e7000]=t1;}
{int t1=lim(a);X[0x5e7000]=t1;}
{int t1=lim(a);X[0x5e7000]=t1;}
goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_78e_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L78e;
L667:;goto L667;
L78e:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_78f_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L78f;
L667:;goto L667;
L78f:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_791_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L791;
L667:;goto L667;
L791:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_793_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L793;
L667:;goto L667;
L793:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_794_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L794;
L667:;goto L667;
L794:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_796_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L796;
L667:;goto L667;
L796:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_797_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L797;
L667:;goto L667;
L797:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_799_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L799;
L667:;goto L667;
L799:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_79a_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L79a;
L667:;goto L667;
L79a:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_79b_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L79b;
L667:;goto L667;
L79b:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_79c_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L79c;
L667:;goto L667;
L79c:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_79d_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L79d;
L667:;goto L667;
L79d:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_79e_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L79e;
L667:;goto L667;
L79e:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.r1=r1;S.m1=m1;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;r1=S.r1;m1=S.m1;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_79f_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;u32 r1=S.r1;u32 m1=S.m1;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L79f;
L667:;goto L667;
L79f:;{fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;}
{u32 t1=r1;{u32&r=t1;r=(r+0xa71ce)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{u32 t1=r1;{u32&r=t1;r=(r+0xc0667)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{int t1=lim(b);X[0x5f7000]=t1;}
{int t1=lim(b);X[0x5f7000]=t1;}
{int t1=lim(b);X[0xc0667]=t1;}
goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_7ad_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L7ad;
L667:;goto L667;
L7ad:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_7ae_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L7ae;
L667:;goto L667;
L7ae:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_7b2_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L7b2;
L667:;goto L667;
L7b2:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_7b4_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L7b4;
L667:;goto L667;
L7b4:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_7b5_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L7b5;
L667:;goto L667;
L7b5:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_7b6_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L7b6;
L667:;goto L667;
L7b6:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_7b8_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L7b8;
L667:;goto L667;
L7b8:;goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.r1=r1;S.r4=r4;S.r5=r5;S.m1=m1;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;r1=S.r1;r4=S.r4;r5=S.r5;m1=S.m1;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_7ba_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;u32 r1=S.r1;u32 r4=S.r4;u32 r5=S.r5;u32 m1=S.m1;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L7ba;
L667:;goto L667;
L7ba:;{u32 t1=r4;{u32&r=t1;r=(r+0x4)&0xffffff;}int t2=X[aty(t1)];x1=t2;}
{fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;}
{fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;}
{fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;}
{fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;}
{u32 t1=r1;{u32&r=t1;r=(r+0x221d5)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{u32 t1=r1;{u32&r=t1;r=(r+0x9)&0xffffff;}int t2=X[atx(t1)];x1=t2;}
if((fz<0)!=fv){a=((i64)x0<<32);}
if((fz<0)!=fv){a=((i64)x0<<32);}
{int t1=S.program(r5);}
{int t1=S.program(r5);}
{int t1=S.program(r5);}
{int t1=S.program(r5);}
{int t1=S.program(r5);}
{int t1=S.program(r5);}
{int t1=S.program(r5);}
{u32 t1=r1;{u32&r=t1;r=(r+0x14)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{fz=fe=b;fv=0;b=(i64)(4194304)<<32;}
{fz=fe=b;fv=0;b=(i64)(4194304)<<32;}
if(fz==0){b=((i64)x1<<32);}
if(fz==0){b=((i64)x1<<32);}
if(fz==0){b=((i64)x1<<32);}
if(fz==0){b=((i64)x1<<32);}
if(fz==0){b=((i64)x1<<32);}
if(fz==0){b=((i64)x1<<32);}
goto L667;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r6=r6;S.n0=n0;S.n1=n1;S.n2=n2;S.n4=n4;S.n5=n5;S.n6=n6;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r6=S.r6;n0=S.n0;n1=S.n1;n2=S.n2;n4=S.n4;n5=S.n5;n6=S.n6;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_7f9_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r6=S.r6;u32 n0=S.n0;u32 n1=S.n1;u32 n2=S.n2;u32 n4=S.n4;u32 n5=S.n5;u32 n6=S.n6;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc2983e=0;int lca71=0;int lca75=0;int lc29de3=0;int lc29e06=0;int lc29e3d=0;
{int t1=Y[0xb];fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;y1=t1;}
{int t1=Y[0xb];fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;y1=t1;}
{u32 t1=r1;{u32&r=t1;r=(r+0x9)&0xffffff;}int t2=X[atx(t1)];x1=t2;}
{u32 t1=r1;{u32&r=t1;r=(r+0x9)&0xffffff;}int t2=X[atx(t1)];x1=t2;}
{u32 t1=r1;{u32&r=t1;r=(r+0x9)&0xffffff;}int t2=X[atx(t1)];x1=t2;}
{u32 t1=r1;{u32&r=t1;r=(r+0x9)&0xffffff;}int t2=X[atx(t1)];x1=t2;}
{u32 t1=r1;{u32&r=t1;r=(r+0x9)&0xffffff;}int t2=X[atx(t1)];x1=t2;}
{u32 t1=r1;{u32&r=t1;r=(r-0x13)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{u32 t1=r0;{u32&r=t1;r=(r+0x4)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=x0;fz=fe=a;fv=0;Y[0xd]=t1;}
if(fz!=0)goto L29822;
{u32 t1=r4;{u32&r=t1;r=(r-0x5)&0xffffff;}int t2=X[aty(t1)];b=(i64)(t2)<<32;}
{x0=3145728;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;a=(i64)(0)<<32;}
if((fz!=0&&(fz<0)==fv))goto L819;
{u32 t1=r0;{u32&r=t1;r=(r+0x1a)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{u32 t1=r0;{u32&r=t1;r=(r+0x1a)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{int t1=x0;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t1)<<32;}

{int t1=lim(a);u32 t2=r0;{u32&r=t2;r=(r+0x1a)&0xffffff;}X[tox(t2)]=t1;}
if(!((fe>>55)!=(fe>>63)))goto L819;
{int t1=X[0x3b180];x0=t1;}
{a=(i64)(4194304)<<32;}
{fv=__builtin_add_overflow(a,((i64)x0*2097152<<9),&a);fz=fe=a;}
{{i64 s=a;int n=7;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{fz=fe=b;fv=0;}
if((fz!=0&&(fz<0)==fv)){i64 z=fz,e=fe;int v=fv,c=fc;fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a; fz=z;fe=e;fv=v;fc=c;}

{int t1=lim(a);u32 t2=r0;{u32&r=t2;r=(r+0x1a)&0xffffff;}X[toy(t2)]=t1;}
{u32 t1=r0;{u32&r=t1;r=(r+0x1a)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
L819:;{n0=(22)&0xffffff;}
{{i64 s=a;int n=2;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}

{int t1=lim(a);X[0x2ce1f]=t1;}
{r0=(r0+n0)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)],t3=X[aty(t1)];r0=(r0+1)&0xffffff;a=((i64)t2<<32)|((i64)(t3&0xffffff)<<8);}

{if((sx(a>>32)>>22&1)){SPILL;f_990_1(S);FILL;}}
{int t1=X[atx(r0)];b=(i64)(t1)<<32;}

{int t1=lim(b);{u64 q=a;fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;y0=t1;}
{{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{u32 t1=r1;{u32&r=t1;r=(r-0x7)&0xffffff;}int t2=X[atx(t1)];y1=t2;}
{int t1=lim(b);x0=t1;}
{u32 t1=r0;int t2=X[aty(t1)];r0=(r0-1)&0xffffff;fz=fe=b;fv=0;x1=t2;}
if((fz<0)!=fv)goto L831;
if(fz==0)goto L836;
{fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;}
{fv=__builtin_add_overflow(a,((i64)y1*x1<<9),&a);fz=fe=a;}
{{u64 q=((i64)y0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz!=0&&(fz<0)==fv)){a=((i64)y0<<32);}
goto L836;
L831:;{fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;}
{fv=__builtin_add_overflow(a,((i64)y1*x1<<9),&a);fz=fe=a;}
{{u64 q=((i64)y0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)!=fv){a=((i64)y0<<32);}

L836:;{u32 t1=r0;i64 qt2=lim48(a,0);int t2=(int)(qt2>>24),t3=sx(qt2);r0=(r0+1)&0xffffff;X[tox(t1)]=t2;X[toy(t1)]=t3;}
{r0=(r0+1)&0xffffff;}
a+=(i64)S.lean[((r0&0xffffff)-0x2e)/0x2d&63]<<32;{u32 t1=r0;int t2=X[atx(t1)],t3=X[aty(t1)];r0=(r0+1)&0xffffff;y1=t2;y0=t3;}
{SPILL;f_2a0e5_1(S);FILL;}
{int t1=X[0x3];b=((i64)y1*y0<<9);fv=0;fz=fe=b;r0=(t1)&0xffffff;}
{u32 t1=r1;{u32&r=t1;r=(r-0x5)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{fv=__builtin_add_overflow(a,((i64)x0*524288<<9),&a);fz=fe=a;}
{int t1=lim(b);x1=t1;}
{u32 t1=r1;{u32&r=t1;r=(r-0x3)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{fv=__builtin_add_overflow(a,((i64)x0*262144<<9),&a);fz=fe=a;}
{int t1=X[0x2f044];x0=t1;}
{int t1=X[0x2cdca];fv=__builtin_add_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;x0=t1;}
{fv=__builtin_add_overflow(a,((i64)x0*2048<<9),&a);fz=fe=a;}
{u32 t1=r4;{u32&r=t1;r=(r-0x3)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{b=((i64)y0*x0<<9);fv=0;fz=fe=b;}
{u32 t1=r0;{u32&r=t1;r=(r+0x5)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{int t1=lim(b);x1=t1;}
{fv=__builtin_add_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;}
{u32 t1=r1;{u32&r=t1;r=(r+0x3)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;}
{u32 t1=r1;{u32&r=t1;r=(r-0x1)&0xffffff;}int t2=X[atx(t1)];x1=t2;}
{int t1=Y[0xa];b=a;x0=t1;}
{int t1=Y[0xc];fv=__builtin_add_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;x0=t1;}
{u32 t1=r1;{u32&r=t1;r=(r+0x0)&0xffffff;}int t2=X[atx(t1)];x1=t2;}
{int t1=lim(b);fv=__builtin_add_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;X[0x2ce16]=t1;}
{u32 t1=r1;{u32&r=t1;r=(r+0x1)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{fv=__builtin_add_overflow(a,((i64)x0*262144<<9),&a);fz=fe=a;}
{u32 t1=r0;{u32&r=t1;r=(r+0x3)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{u32 t1=r4;{u32&r=t1;r=(r+0x1)&0xffffff;}int t2=X[aty(t1)];x1=t2;}
{fv=__builtin_add_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;x0=3932160;}
{fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;}
{SPILL;f_998_1(S);FILL;}
{int t1=lim(b);X[0x2ce26]=t1;}
{int t1=X[0x2ce16];b=(i64)(t1)<<32;}
{u32 t1=r4;{u32&r=t1;r=(r-0x5)&0xffffff;}int t2=X[aty(t1)];x1=t2;}
{int t1=lim(a);a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[0x2ce16]=t1;}
{u32 t1=r4;{u32&r=t1;r=(r-0x1)&0xffffff;}int t2=X[aty(t1)];x1=t2;}
{int t1=lim(a);int t2=Y[0xa];{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t1;y0=t2;}
{int t1=X[0x2ce1f];fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;y1=t1;}
{fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;n0=(6)&0xffffff;}
{int t1=Y[0xc];fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;y0=t1;}
{u32 t1=r4;{u32&r=t1;r=(r+0x0)&0xffffff;}int t2=X[aty(t1)];x1=t2;}
{int t1=Y[0x9];fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;y0=t1;}
{u32 t1=r4;{u32&r=t1;r=(r+0x7)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;}
{u32 t1=r1;{u32&r=t1;r=(r+0x2)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{fv=__builtin_add_overflow(a,((i64)x0*262144<<9),&a);fz=fe=a;}
{u32 t1=r0;{u32&r=t1;r=(r+0x3)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{u32 t1=r4;{u32&r=t1;r=(r+0x2)&0xffffff;}int t2=X[aty(t1)];x1=t2;}
{fv=__builtin_add_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;x0=3932160;}
{fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;}
{int t1=lim(b);X[0x2ce3f]=t1;}
{SPILL;f_998_1(S);FILL;}
{int t1=lim(b);X[0x2ce27]=t1;}
{int t1=lim(a);X[0x2ce17]=t1;}
{x0=0;}
{int t1=Y[0xd];y0=t1;}
{u32 t1=r1;{u32&r=t1;r=(r+0x6)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{u32 t1=r1;{u32&r=t1;r=(r+0x8)&0xffffff;}int t2=X[atx(t1)];x1=t2;}
{int t1=Y[0xb];fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;y1=t1;}
{u32 t1=r1;{u32&r=t1;r=(r+0x7)&0xffffff;}int t2=X[atx(t1)];x1=t2;}
{fv=__builtin_add_overflow(a,((i64)y1*x1<<9),&a);fz=fe=a;y1=4194304;}
if((fz<0)!=fv){a=((i64)x0<<32);}
{{u64 q=((i64)y1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
if((fz<0)==fv){SPILL;f_964_1(S);FILL;}
if((fz<0)==fv){SPILL;f_bfc_1(S);FILL;}
if((fz<0)!=fv){SPILL;f_c01_1(S);FILL;}
{int t1=lim(a);X[0x2ce30]=t1;}
{int t1=X[0x2ce26];{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x0=t1;}
if((fz!=0&&(fz<0)==fv)){a=((i64)y1<<32);}
{fv=a==INT64_MIN;a=mag(a);fz=fe=a;}
{u32 t1=r1;{u32&r=t1;r=(r+0x5)&0xffffff;}int t2=X[atx(t1)];x1=t2;}
{int t1=lim(a);y1=t1;}
{u32 t1=r1;{u32&r=t1;r=(r+0x12)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{fz=fe=b;fv=0;b=(i64)(4194304)<<32;}
if(fz==0){b=((i64)x1<<32);}
{u32 t1=r1;{u32&r=t1;r=(r+0x26)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)173706<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0){b=((i64)x1<<32);}
{int t1=x1;X[0x8ff]=t1;}
{int t1=lim(b);x1=t1;}
{b=(i64)(-4194304)<<32;}
{{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{a=((i64)x1*x0<<9);fv=0;fz=fe=a;}

{int t1=lim(a);x1=t1;}
{int t1=lim(b);a=((i64)y1*x1<<9);fv=0;fz=fe=a;y1=t1;}
{b=-((i64)y1*x1<<9);fv=0;fz=fe=b;x0=0;}
{x1=2896;}
{int t1=lim(b);X[0x903]=t1;}
{int t1=X[0x2ce21];b=(i64)(t1)<<32;}
{{u64 q=((i64)x1<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if(fz==0){i64 z=fz,e=fe;int v=fv,c=fc;{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
{{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}

{int t1=lim(a);X[0x2ce24]=t1;}
{u32 t1=r4;{u32&r=t1;r=(r+0x6)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{u32 t1=r4;{u32&r=t1;r=(r+0x8)&0xffffff;}int t2=X[aty(t1)];x1=t2;}
{int t1=Y[0xb];fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;y1=t1;}
{u32 t1=r1;{u32&r=t1;r=(r+0x7)&0xffffff;}int t2=X[atx(t1)];x1=t2;}
{fv=__builtin_add_overflow(a,((i64)y1*x1<<9),&a);fz=fe=a;y1=4194304;}
if((fz<0)!=fv){a=((i64)x0<<32);}
{{u64 q=((i64)y1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
if((fz<0)==fv){SPILL;f_97a_1(S);FILL;}
if((fz<0)==fv){SPILL;f_c06_1(S);FILL;}
if((fz<0)!=fv){SPILL;f_c0b_1(S);FILL;}
{int t1=lim(a);X[0x2ce31]=t1;}
{int t1=X[0x2ce27];{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x0=t1;}
if((fz!=0&&(fz<0)==fv)){a=((i64)y1<<32);}
{fv=a==INT64_MIN;a=mag(a);fz=fe=a;}
{u32 t1=r4;{u32&r=t1;r=(r+0x5)&0xffffff;}int t2=X[aty(t1)];x1=t2;}
{int t1=lim(a);y1=t1;}
{u32 t1=r1;{u32&r=t1;r=(r+0x12)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{fz=fe=b;fv=0;b=(i64)(4194304)<<32;}
if(fz==0){b=((i64)x1<<32);}
{u32 t1=r1;{u32&r=t1;r=(r+0x26)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)173706<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0){b=((i64)x1<<32);}
{int t1=x1;Y[0x8fe]=t1;}
{int t1=lim(b);x1=t1;}
{b=(i64)(-4194304)<<32;}
{{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{a=((i64)x1*x0<<9);fv=0;fz=fe=a;}

{int t1=lim(a);x1=t1;}
{int t1=lim(b);a=((i64)y1*x1<<9);fv=0;fz=fe=a;y1=t1;}
{b=-((i64)y1*x1<<9);fv=0;fz=fe=b;x0=0;}
{x1=2922;}
{int t1=lim(b);X[0x906]=t1;}
{int t1=X[0x2ce22];b=(i64)(t1)<<32;}
{{u64 q=((i64)x1<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if(fz==0){i64 z=fz,e=fe;int v=fv,c=fc;{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
{{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}

{int t1=lim(a);X[0x2ce25]=t1;}
{u32 t1=r0;{u32&r=t1;r=(r+0x2b)&0xffffff;}int t2=X[atx(t1)];x1=t2;}
{int t1=x1;Y[0x904]=t1;}
{u32 t1=r0;{u32&r=t1;r=(r+0x2b)&0xffffff;}int t2=X[aty(t1)];x1=t2;}
{int t1=x1;Y[0x907]=t1;}
{u32 t1=r1;{u32&r=t1;r=(r+0x9)&0xffffff;}int t2=X[atx(t1)];x1=t2;}
{int t1=x1;X[0x904]=t1;}
{u32 t1=r1;{u32&r=t1;r=(r+0xa)&0xffffff;}int t2=X[atx(t1)];x1=t2;}
{int t1=x1;Y[0x903]=t1;}
{u32 t1=r4;{u32&r=t1;r=(r+0x9)&0xffffff;}int t2=X[aty(t1)];x1=t2;}
{int t1=x1;X[0x907]=t1;}
{u32 t1=r4;{u32&r=t1;r=(r+0xa)&0xffffff;}int t2=X[aty(t1)];x1=t2;}
{int t1=x1;Y[0x906]=t1;}
{int t1=Y[0xa];y1=t1;}
{u32 t1=r1;{u32&r=t1;r=(r+0xc)&0xffffff;}int t2=X[atx(t1)];x1=t2;}
{int t1=Y[0xd];a=((i64)y1*x1<<9);fv=0;fz=fe=a;y0=t1;}
{int t1=Y[0xc];fv=__builtin_add_overflow(a,((i64)y1*x1<<9),&a);fz=fe=a;y1=t1;}
{u32 t1=r4;{u32&r=t1;r=(r+0xc)&0xffffff;}int t2=X[aty(t1)];x1=t2;}
{fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;}
{u32 t1=r1;{u32&r=t1;r=(r+0xb)&0xffffff;}int t2=X[atx(t1)];x1=t2;}
{int t1=lim(a);{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t1)<<32;}
{u32 t1=r1;{u32&r=t1;r=(r+0xd)&0xffffff;}int t2=X[atx(t1)];x1=t2;}
{fv=__builtin_add_overflow(a,((i64)y1*x1<<9),&a);fz=fe=a;}
{fv=__builtin_add_overflow(a,((i64)y1*x1<<9),&a);fz=fe=a;}
{u32 t1=r4;{u32&r=t1;r=(r+0xb)&0xffffff;}int t2=X[aty(t1)];x1=t2;}
{int t1=lim(a);{u64 q=((i64)x1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;X[0x2ce18]=t1;}
{int t1=X[0x2f048];a=((i64)y1<<32);x0=t1;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=4194304;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x0=-8388608;}
if((fz!=0&&(fz<0)==fv)){i64 z=fz,e=fe;int v=fv,c=fc;fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
if((fz!=0&&(fz<0)==fv)){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r4;{u32&r=t1;r=(r+0xd)&0xffffff;}int t2=X[aty(t1)];x1=t2;}
{int t1=lim(a);x0=t1;}
{fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;}
{int t1=X[0x2ce18];fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;a=(i64)(t1)<<32;}
{u32 t1=r0;{u32&r=t1;r=(r+0x2a)&0xffffff;}int t2=X[atx(t1)];x1=t2;}
{u32 t1=r0;{u32&r=t1;r=(r+0x2a)&0xffffff;}int t2=X[aty(t1)];y1=t2;}
{int t1=lim(b);X[0x2ce19]=t1;}
{int t1=x1;X[0x2ce1a]=t1;}
{int t1=y1;X[0x2ce1b]=t1;}
{int t1=lim(a);u32 t2=r0;{u32&r=t2;r=(r+0x2a)&0xffffff;}X[tox(t2)]=t1;}
{int t1=lim(b);u32 t2=r0;{u32&r=t2;r=(r+0x2a)&0xffffff;}X[toy(t2)]=t1;}
{u32 t1=r4;{u32&r=t1;r=(r+0x10)&0xffffff;}int t2=X[aty(t1)];x1=t2;}
{int t1=Y[0xb];a=((i64)x1*y0<<9);fv=0;fz=fe=a;y1=t1;}
{u32 t1=r1;{u32&r=t1;r=(r+0x10)&0xffffff;}int t2=X[atx(t1)];x1=t2;}
{int t1=Y[0x9];fv=__builtin_add_overflow(a,((i64)y1*x1<<9),&a);fz=fe=a;y1=t1;}
{u32 t1=r4;{u32&r=t1;r=(r+0xf)&0xffffff;}int t2=X[aty(t1)];x1=t2;}
{fv=__builtin_add_overflow(a,((i64)y1*x1<<9),&a);fz=fe=a;}
{u32 t1=r1;{u32&r=t1;r=(r+0xf)&0xffffff;}int t2=X[atx(t1)];x1=t2;}
{{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=0;}
if((fz<0)!=fv){a=((i64)x0<<32);}
{u32 t1=r4;{u32&r=t1;r=(r+0x3)&0xffffff;}int t2=X[aty(t1)];b=(i64)(t2)<<32;}
{u32 t1=r1;{u32&r=t1;r=(r+0xe)&0xffffff;}int t2=X[atx(t1)];r2=(t2)&0xffffff;}
{int t1=lim(a);X[0x2ce1c]=t1;}
{int t1=lim(b);X[0x2ce1e]=t1;}
{S.ret=0x92a;SPILL;S.call(r2,2);if(S.skip){S.skip=0;return;}FILL;}
{u32 t1=r1;{u32&r=t1;r=(r+0x12)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{fz=fe=a;fv=0;}
{int t1=lim(a);X[0x8fe]=t1;}
if(fz!=0){SPILL;f_d0c_1(S);FILL;}
if(fz==0){SPILL;f_d11_1(S);FILL;}
{u32 t1=r4;{u32&r=t1;r=(r+0x4)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{x1=-8388608;}
{int t1=X[0x8fe];{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x1=t1;}
{{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}

{int t1=sx(a>>32);X[0x2ce23]=t1;}
{x0=173706;}
{u32 t1=r1;{u32&r=t1;r=(r+0x26)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if(fz==0){SPILL;f_c23_1(S);FILL;}
if(fz!=0){SPILL;f_c10_1(S);FILL;}
{u32 t1=r4;{u32&r=t1;r=(r+0x12)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{fz=fe=a;fv=0;}
if((fz<0)!=fv){SPILL;f_c34_1(S);FILL;}
if(fz==0){SPILL;f_c45_1(S);FILL;}
if((fz!=0&&(fz<0)==fv)){SPILL;f_c56_1(S);FILL;}
{int t1=Y[0xa];x1=t1;}
{int t1=x1;u32 t2=r0;{u32&r=t2;r=(r+0x19)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r1;{u32&r=t1;r=(r+0x15)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{u32 t1=r4;{u32&r=t1;r=(r+0x15)&0xffffff;}int t2=X[aty(t1)];x1=t2;}
{int t1=Y[0xc];y1=t1;}
{fv=__builtin_add_overflow(a,((i64)y1*x1<<9),&a);fz=fe=a;}

{int t1=lim(a);X[0x2ce28]=t1;}
{int t1=X[0x2ce2c];a=(i64)(t1)<<32;}
{u32 t1=r0;{u32&r=t1;r=(r+0x3)&0xffffff;}int t2=X[aty(t1)];b=(i64)(t2)<<32;}
{x0=-196608;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;x1=65536;}
if(fz==0){a=((i64)x1<<32);}
{x0=131072;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if(fz==0){a=((i64)x1<<32);}

{int t1=lim(a);Y[0x900]=t1;}
{u32 t1=r1;{u32&r=t1;r=(r+0xe)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)3266<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0){SPILL;f_293ad_2(S);FILL;}
{n0=(29)&0xffffff;}
{int t1=X[0x3];r0=(t1)&0xffffff;}
goto La4c;
La4c:;{r1=(2308)&0xffffff;}
{r0=(r0+n0)&0xffffff;}
{n0=(6)&0xffffff;}
{int t1=sx(n0);n5=(t1)&0xffffff;}
{int t1=X[0x2ce21];r2=(t1)&0xffffff;}
{n1=(2)&0xffffff;}
{n4=(2)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x3)&0xffffff;}r5=((int)t1)&0xffffff;}
{r4=(2304)&0xffffff;}
{int t1=sx(r5);r3=(t1)&0xffffff;}
{int t1=X[0x2ce20];a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;}
if(fz!=0)goto L29e6e;
{S.ret=0xa5f;SPILL;S.call(r2,2);if(S.skip){S.skip=0;return;}FILL;}
{int t1=X[0x2ce22];r2=(t1)&0xffffff;}
goto L29dee;
La63:;{S.ret=0xa64;SPILL;S.call(r2,2);if(S.skip){S.skip=0;return;}FILL;}
La64:;{u32 t1=r0;{u32&r=t1;r=(r+0x8)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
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
L29822:;{u32 t1=r1;{u32&r=t1;r=(r-0x12)&0xffffff;}int t2=X[atx(t1)];r2=(t2)&0xffffff;}
{u32 t1=r1;{u32&r=t1;r=(r+0x4)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{u32 t1=r1;{u32&r=t1;r=(r-0x13)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;x0=131072;}
{int t1=lim(b);{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x1=5930746;y0=t1;}
if(fz==0){i64 z=fz,e=fe;int v=fv,c=fc;fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
{int v=sx(r2);fc=v>>22&1;r2=(sx(v&~0x400000))&0xffffff;}
{int v=sx(r2);fc=v>>20&1;r2=(sx(v&~0x100000))&0xffffff;}
if(!fc)goto L29832;
{int t1=sx(r1);X[0x8e2]=t1;}
{int t1=sx(r1);Y[0x8e2]=t1;}
L29832:;{int v=sx(r2);fc=v>>21&1;r2=(sx(v&~0x200000))&0xffffff;}
if(!fc)goto L29838;
{int t1=sx(r1);X[0x8e3]=t1;}
{int t1=sx(r1);Y[0x8e3]=t1;}
L29838:;{n2=(128)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x5)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{int t1=lim(b);fz=fe=a;fv=0;y0=t1;}
{int t1=sx(r6);r0=(t1)&0xffffff;}
{u32 t1=r2;{u32&r=t1;r=(r+n2)&0xffffff;}r5=((int)t1)&0xffffff;}
if((fz!=0&&(fz<0)==fv)){r2=r5;}
lc2983e=128;if(!lc2983e)goto L29844;
L29840:;{u32 t1=r2;int t2=X[atx(t1)];r2=(r2+1)&0xffffff;x0=t2;}
{a=((i64)y0*x0<<9);fv=0;fz=fe=a;}

{int t1=lim(a);u32 t2=r0;int t3=lim(a);u32 t4=r6;r0=(r0+1)&0xffffff;r6=agu(r6,sx(1),m6);X[tox(t2)]=t1;X[toy(t4)]=t3;} E2983e:if(--lc2983e>0)goto L29840;
L29844:;SPILL;return;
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
L29e6e:;{x0=0;}
{int t1=x0;X[0x2ce20]=t1;}
{int t1=X[0x2ce18];x0=t1;}
{int t1=x0;X[0x2ce1a]=t1;}
{int t1=X[0x2ce19];x0=t1;}
{int t1=x0;X[0x2ce1b]=t1;}
{SPILL;f_9a8_1(S);FILL;}
{int t1=X[0x2ce21];r2=(t1)&0xffffff;}
{r0=(r0+1)&0xffffff;}


{S.ret=0x29e80;SPILL;S.call(r2,2);if(S.skip){S.skip=0;return;}FILL;}
{int t1=X[0x2ce22];r2=(t1)&0xffffff;}
{r5=(r5+n5)&0xffffff;}
{r0=(r0+n0)&0xffffff;}
{r1=(r1+n1)&0xffffff;}
{r1=(r1+1)&0xffffff;}
{S.ret=0x29e87;SPILL;S.call(r2,2);if(S.skip){S.skip=0;return;}FILL;}
{SPILL;f_9d1_1(S);FILL;}
{r5=(r5-n5)&0xffffff;}
{r1=(r1-n1)&0xffffff;}
{r1=(r1-1)&0xffffff;}
{r0=(r0-n0)&0xffffff;}
{r0=(r0-1)&0xffffff;}
{x0=0;}
{int t1=x0;S.over[21]=t1&0xffffff;}
{int t1=x0;S.over[7]=t1&0xffffff;}
{int t1=x0;S.over[23]=t1&0xffffff;}
{int t1=x0;S.over[20]=t1&0xffffff;}
goto La64;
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
}
