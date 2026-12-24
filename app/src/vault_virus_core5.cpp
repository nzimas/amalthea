// SPDX-License-Identifier: GPL-3.0-or-later
// The Virus C's own synthesis program, translated from its DSP56362 code by ~/tools/virus_re/gen/gen.py. Never edited by hand.
#include "vault_virus_core.hpp"
namespace virus {
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r5=r5;S.m0=m0;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r5=S.r5;m0=S.m0;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_29563_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r5=S.r5;u32 m0=S.m0;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L29563;
L29549:;{int t1=lim(b);y0=t1;}
{int t1=lim(a);y1=t1;}
{a=(i64)(183447)<<32;}
{fv=__builtin_add_overflow(a,((i64)y0*16<<9),&a);fz=fe=a;}
{SPILL;f_12f_1(S);FILL;}
{int t1=lim(a);x0=t1;}
{a=((i64)x0*y1<<9);fv=0;fz=fe=a;}
{{i64 s=a;int n=16;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}

{int t1=lim(a);y1=t1;}
{a=((i64)y1<<32);}
{{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;b=(i64)(4194304)<<32;}
{{u64 q=a;b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
SPILL;return;
L29563:;{int t1=lim(b);y0=t1;}
{int t1=x1;X[toy(r5)]=t1;}
{b=a;x0=4194304;}
{int t1=lim(a);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;y1=t1;}
{a=(i64)(131266)<<32;}
{int t1=sx(b>>32);x0=t1;}
{fv=__builtin_add_overflow(a,((i64)x0*64<<9),&a);fz=fe=a;}
{SPILL;f_12f_1(S);FILL;}
{b=((i64)y0<<32);x0=4194304;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{r0=(r0+1)&0xffffff;{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
if((fz<0)!=fv)goto L29575;
if((fz!=0&&(fz<0)==fv))goto L29549;
{{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{b=a;x0=4194304;}
{{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
SPILL;return;
L29575:;{x0=-8388608;}
{int t1=lim(b);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x1=t1;}
{int t1=lim(a);x0=t1;}
{int t1=lim(b);y0=t1;}
{int t1=x1;a=((i64)y0*x0<<9);fv=0;fz=fe=a;b=(i64)(t1)<<32;}
{fv=b==INT64_MIN;b=(i64)(0-(u64)b);fz=fe=b;}
{{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{int t1=lim(b);b=((i64)y1<<32);y0=t1;}
{fv=b==INT64_MIN;b=mag(b);fz=fe=b;x0=4194304;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{fv=b==INT64_MIN;b=(i64)(0-(u64)b);fz=fe=b;}

{int t1=lim(b);x0=t1;}
{fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;}

{b=a;x0=4194304;}
{{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y1=y1;S.r0=r0;S.r5=r5;S.m0=m0;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y1=S.y1;r0=S.r0;r5=S.r5;m0=S.m0;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_29587_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y1=S.y1;u32 r0=S.r0;u32 r5=S.r5;u32 m0=S.m0;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{int t1=x1;u32 t2=r5;r5=(r5+1)&0xffffff;b=a;X[toy(t2)]=t1;}
{bool c=(y1>>5&1);if(c)goto L29590;}
{int t1=lim(a);X[tox(r0)]=t1;}
L2958b:;{int t1=X[aty(r5)];a=(i64)(t1)<<32;}
{{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{r0=(r0+1)&0xffffff;}
{b=a;}
SPILL;return;
L29590:;{int t1=X[atx(r0)];a=(i64)(t1)<<32;}
{x0=-7340032;}
{int t1=lim(b);{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;X[tox(r0)]=t1;}
if((fz<0)!=fv)goto L2958b;
{int t1=X[0x3b180];a=(i64)(t1)<<32;}
{int t1=lim(a);{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;X[toy(r5)]=t1;}
{r0=(r0+1)&0xffffff;}
{b=a;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r5=r5;S.m0=m0;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r5=S.r5;m0=S.m0;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2959a_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r5=S.r5;u32 m0=S.m0;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{r5=(r5+1)&0xffffff;}
{bool c=(y1>>5&1);if(c)goto L295a8;}
{{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;y0=4194304;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x1=t2;}
{u32 t1=r5;int t2=X[aty(t1)];r5=(r5+1)&0xffffff;x0=t2;}
{int t1=lim(a);a=((i64)x0<<32);y0=t1;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}

{int t1=lim(a);a=((i64)x1<<32);x1=t1;}
{fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;}

{b=a;}
SPILL;return;
L295a8:;{int t1=X[0x3b180];b=(i64)(t1)<<32;}
{int t1=X[aty(r5)];{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;a=(i64)(t1)<<32;}
{x0=4194304;}
{int t1=lim(b);u32 t2=r5;r5=(r5-1)&0xffffff;{u64 q=a;fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;X[toy(t2)]=t1;}
{int t1=lim(a);u32 t2=r0;r0=(r0+1)&0xffffff;fv=b==INT64_MIN;b=mag(b);fz=fe=b;X[tox(t2)]=t1;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{x0=262144;}
{int t1=lim(b);y0=t1;}
{b=-((i64)y0*x0<<9);fv=0;fz=fe=b;}

{int t1=lim(b);u32 t2=r5;r5=(r5+1)&0xffffff;X[toy(t2)]=t1;}
{b=a;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r2=r2;S.r4=r4;S.r5=r5;S.m0=m0;S.m2=m2;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r2=S.r2;r4=S.r4;r5=S.r5;m0=S.m0;m2=S.m2;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_295b7_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 m0=S.m0;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;x0=65536;}
if(fz==0){b=((i64)x0<<32);}
{{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;x0=4194304;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{int t1=lim(b);y0=t1;}
{int t1=lim(a);y1=t1;}
{a=((i64)y1*y0<<9);fv=0;fz=fe=a;}
{u32 t1=r4;{u32&r=t1;r=(r+0x1)&0xffffff;}int t2=X[aty(t1)];b=(i64)(t2)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{set1(b,(int)(b>>32)&(65535));fz=sx(b>>32);fv=0;}
{int t1=lim(a);y1=t1;}
{{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;a=(i64)(131074)<<32;}
{{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}

{int t1=lim(a);r2=(t1)&0xffffff;}
{int t1=x1;X[toy(r5)]=t1;}
{r0=(r0+1)&0xffffff;}
{x1=131072;}
{u32 t1=r2;int t2=X[aty(t1)];r2=(r2+1)&0xffffff;a=(i64)(t2)<<32;}
{int t1=X[aty(r2)];x0=t1;}
{fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;}
{{i64 s=a;int n=5;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}

{int t1=lim(a);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r2=(t1)&0xffffff;}
{{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}


{u32 t1=r2;int t2=X[atx(t1)];r2=(r2+1)&0xffffff;x0=t2;}
{int t1=sx(a>>8);a=((i64)x0<<32);x1=t1;}
{int t1=X[atx(r2)];fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;x0=t1;}
{fv=__builtin_add_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;}
{{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{b=a;x0=4194304;}
{{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.n0=n0;S.n1=n1;S.n4=n4;S.n5=n5;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;n0=S.n0;n1=S.n1;n4=S.n4;n5=S.n5;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_295de_2(State& S){
i64 a=S.a;i64 b=S.b;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 n0=S.n0;u32 n1=S.n1;u32 n4=S.n4;u32 n5=S.n5;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{int t1=sx(n1);n4=(t1)&0xffffff;}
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
#define SPILL S.a=a;S.b=b;S.x1=x1;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.n0=n0;S.n1=n1;S.n4=n4;S.n5=n5;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x1=S.x1;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;n0=S.n0;n1=S.n1;n4=S.n4;n5=S.n5;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_295e2_2(State& S){
i64 a=S.a;i64 b=S.b;int x1=S.x1;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 n0=S.n0;u32 n1=S.n1;u32 n4=S.n4;u32 n5=S.n5;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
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
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y1=y1;S.r0=r0;S.r1=r1;S.r4=r4;S.n0=n0;S.n1=n1;S.n4=n4;S.m0=m0;S.m1=m1;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y1=S.y1;r0=S.r0;r1=S.r1;r4=S.r4;n0=S.n0;n1=S.n1;n4=S.n4;m0=S.m0;m1=S.m1;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_295f9_1(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r4=S.r4;u32 n0=S.n0;u32 n1=S.n1;u32 n4=S.n4;u32 m0=S.m0;u32 m1=S.m1;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{u32 t1=r1;{u32&r=t1;r=(r-0x3)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{r1=(r1+n1)&0xffffff;}
{r4=(r4+n4)&0xffffff;}
{u32 t1=r4;{u32&r=t1;r=(r-0x2a)&0xffffff;}int t2=X[aty(t1)];x1=t2;}
{u32 t1=r4;{u32&r=t1;r=(r-0x28)&0xffffff;}int t2=X[aty(t1)];b=(i64)(t2)<<32;}
{fz=fe=b;fv=0;a=(i64)(524288)<<32;}
if(fz!=0)goto L29618;
{a=(i64)(8388607)<<32;}
{bool c=(x1>>17&1);if(c)goto L29618;}
{a=(i64)(524288)<<32;}
{bool c=(x1>>18&1);if(c)goto L29618;}
{u32 t1=r4;{u32&r=t1;r=(r-0x27)&0xffffff;}int t2=X[aty(t1)];x1=t2;}
{b=((i64)x1*x0<<9);fv=0;fz=fe=b;}
{fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;a=(i64)(183438)<<32;}
{fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x0=3932160;}
{fv=__builtin_sub_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;}
{fv=__builtin_sub_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;}
{{i64 s=b;int n=18;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{SPILL;f_12f_1(S);FILL;}
{u32 t1=r4;{u32&r=t1;r=(r-0x2a)&0xffffff;}int t2=X[aty(t1)];x1=t2;}
{bool c=(x1>>16&1);if(c)goto L29618;}
{int t1=X[0x2cc1e];x0=t1;}
{fv=__builtin_add_overflow(a,((i64)x0*16384<<9),&a);fz=fe=a;}
L29618:;{r1=(r1-n1)&0xffffff;}
{r4=(r4-n4)&0xffffff;}
{int t1=lim(a);u32 t2=r0;{u32&r=t2;r=(r+n0)&0xffffff;}X[tox(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.n0=n0;S.n1=n1;S.n4=n4;S.n5=n5;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;n0=S.n0;n1=S.n1;n4=S.n4;n5=S.n5;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_29635_1(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 n0=S.n0;u32 n1=S.n1;u32 n4=S.n4;u32 n5=S.n5;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L29635;
L128:;SPILL;return;
L29635:;{u32 t1=r0;{u32&r=t1;r=(r+0x5)&0xffffff;}int t2=X[atx(t1)];r5=(t2)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x5)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{b=(i64)(65536)<<32;}
{int t1=sx(r0);fz=fe=a;fv=0;r2=(t1)&0xffffff;}
if((fz<0)!=fv)goto L128;
if((fz!=0&&(fz<0)==fv)){i64 z=fz,e=fe;int v=fv,c=fc;{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r1;{u32&r=t1;r=(r-0x3d)&0xffffff;}int t2=X[atx(t1)];x1=t2;}
{u32 t1=r0;{u32&r=t1;r=(r+0x6)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{r0=(r0+n0)&0xffffff;}
{r1=(r1+n1)&0xffffff;}
{r4=(r4+n4)&0xffffff;}
{u32 t1=r1;{u32&r=t1;r=(r-0x25)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=lim(b);b=((i64)x1<<32);x1=t1;}
{r0=(r0+1)&0xffffff;{u64 q=((i64)x1<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz==0||(fz<0)!=fv)){a=((i64)x0<<32);}
{u32 t1=r4;{u32&r=t1;r=(r-0x2a)&0xffffff;}int t2=X[aty(t1)];x1=t2;}
{int v=x1;fc=v>>18&1;}
if(fc){a=((i64)x0<<32);}
{u32 t1=r4;{u32&r=t1;r=(r-0x28)&0xffffff;}int t2=X[aty(t1)];b=(i64)(t2)<<32;}
{fz=fe=b;fv=0;}
if(fz!=0){a=((i64)x0<<32);}
{u32 t1=r4;{u32&r=t1;r=(r-0x25)&0xffffff;}int t2=X[aty(t1)];b=(i64)(t2)<<32;}
{u32 t1=r0;int t2=lim(a),t3=lim(b);r0=(r0+1)&0xffffff;X[tox(t1)]=t2;X[toy(t1)]=t3;}
{u32 t1=r1;{u32&r=t1;r=(r-0x24)&0xffffff;}int t2=X[atx(t1)];x1=t2;}
{u32 t1=r4;{u32&r=t1;r=(r-0x24)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{u32 t1=r0;int t2=x1,t3=x0;r0=(r0-1)&0xffffff;X[tox(t1)]=t2;X[toy(t1)]=t3;}
{u32 t1=r4;{u32&r=t1;r=(r-0x2a)&0xffffff;}int t2=X[aty(t1)];x1=t2;}
{r1=(r1-n1)&0xffffff;}
{r4=(r4-n4)&0xffffff;}
{u32 t1=r2;{u32&r=t1;r=(r+0x5)&0xffffff;}int t2=X[atx(t1)];r5=(t2)&0xffffff;}
{u32 t1=r2;{u32&r=t1;r=(r+0x5)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{int t1=sx(n0);fz=fe=a;fv=0;n5=(t1)&0xffffff;}
if((fz!=0&&(fz<0)==fv)){SPILL;f_2965a_1(S);FILL;}
{int t1=sx(r2);r0=(t1)&0xffffff;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.r0=r0;S.r4=r4;S.r5=r5;S.n5=n5;S.m0=m0;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;r0=S.r0;r4=S.r4;r5=S.r5;n5=S.n5;m0=S.m0;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2965a_1(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;u32 r0=S.r0;u32 r4=S.r4;u32 r5=S.r5;u32 n5=S.n5;u32 m0=S.m0;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L2965a;
L128:;SPILL;return;
L2965a:;{bool c=(x1>>16&1);if(c)goto L128;}
{bool c=(x1>>17&1);if(c)goto L128;}
{r5=(r5+n5)&0xffffff;}
{r5=(r5+1)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)],t3=X[aty(t1)];r0=(r0+1)&0xffffff;a=(i64)(t2)<<32;b=(i64)(t3)<<32;}
{u32 t1=r4;{u32&r=t1;r=(r-0x2c)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{int t1=lim(b);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;X[toy(r5)]=t1;}
{int t1=X[atx(r0)],t2=X[aty(r0)];x1=t1;x0=t2;}
{int t1=sx(a>>32);u32 t2=r5;r5=(r5+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=x1,t2=x0;X[tox(r5)]=t1;X[toy(r5)]=t2;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.r1=r1;S.r4=r4;S.m1=m1;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;r1=S.r1;r4=S.r4;m1=S.m1;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_29667_1(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;u32 r1=S.r1;u32 r4=S.r4;u32 m1=S.m1;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L29667;
L128:;SPILL;return;
L29667:;{u32 t1=r1;{u32&r=t1;r=(r+0x3)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{u32 t1=r4;{u32&r=t1;r=(r+0x3)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{int t1=X[0x8e9];fz=fe=a;fv=0;b=(i64)(t1)<<32;}
if((fz==0||(fz<0)!=fv)){a=((i64)x0<<32);}
{int t1=X[0x2df91];x1=t1;}
{{u64 q=((i64)x1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r+0x3)&0xffffff;}X[tox(t2)]=t1;}
if(fz==0)goto L128;
{b=((i64)x1<<32);x0=1;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{int t1=X[0x8ec];fz=fe=b;fv=0;b=(i64)(t1)<<32;}
if(fz!=0){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{fz=fe=b;fv=0;}
if(fz!=0){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}

{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r+0x3)&0xffffff;}X[tox(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x1=x1;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.r6=r6;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x1=S.x1;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;r6=S.r6;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2967c_1(State& S){
i64 a=S.a;i64 b=S.b;int x1=S.x1;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 r6=S.r6;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L2967c;
L128:;SPILL;return;
L2967c:;{u32 t1=r1;{u32&r=t1;r=(r+0x3)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{int t1=sx(r6);fz=fe=a;fv=0;b=(i64)(t1)<<32;}
if(fz!=0)goto L128;
{{u64 q=((i64)2816<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if(fz!=0)goto L128;
{u32 t1=r4;{u32&r=t1;r=(r+0x1)&0xffffff;}int t2=X[aty(t1)];x1=t2;}
{bool c=(x1>>16&1);if(c)goto L128;}
{int t1=sx(r0);X[0xd]=t1;}
{int t1=sx(r5);Y[0xd]=t1;}
{u32 t1=r1;{u32&r=t1;r=(r+0x1)&0xffffff;}int t2=X[atx(t1)];r2=(t2)&0xffffff;}
{a=(i64)(-8388608)<<32;}
{int v=y1;fc=v>>5&1;y1=sx(v|0x20);}
{r0=(r0+1)&0xffffff;}
{r5=(r5+1)&0xffffff;}
{int t1=lim(a);u32 t2=r0;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;}
{S.ret=0x2968f;SPILL;S.call(r2,1);if(S.skip){S.skip=0;return;}FILL;}
{int t1=X[0xd];r0=(t1)&0xffffff;}
{int t1=Y[0xd];r5=(t1)&0xffffff;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x1=x1;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.r6=r6;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x1=S.x1;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;r6=S.r6;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2967c_2(State& S){
i64 a=S.a;i64 b=S.b;int x1=S.x1;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 r6=S.r6;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L2967c;
L128:;SPILL;return;
L2967c:;{u32 t1=r1;{u32&r=t1;r=(r+0x3)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{int t1=sx(r6);fz=fe=a;fv=0;b=(i64)(t1)<<32;}
if(fz!=0)goto L128;
{{u64 q=((i64)2816<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if(fz!=0)goto L128;
{u32 t1=r4;{u32&r=t1;r=(r+0x1)&0xffffff;}int t2=X[aty(t1)];x1=t2;}
{bool c=(x1>>16&1);if(c)goto L128;}
{int t1=sx(r0);X[0xd]=t1;}
{int t1=sx(r5);Y[0xd]=t1;}
{u32 t1=r1;{u32&r=t1;r=(r+0x1)&0xffffff;}int t2=X[atx(t1)];r2=(t2)&0xffffff;}
{a=(i64)(-8388608)<<32;}
{int v=y1;fc=v>>5&1;y1=sx(v|0x20);}
{r0=(r0+1)&0xffffff;}
{r5=(r5+1)&0xffffff;}
{int t1=lim(a);u32 t2=r0;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;}
{S.ret=0x2968f;SPILL;S.call(r2,2);if(S.skip){S.skip=0;return;}FILL;}
{int t1=X[0xd];r0=(t1)&0xffffff;}
{int t1=Y[0xd];r5=(t1)&0xffffff;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.x0=x0;S.r1=r1;S.m1=m1;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL x0=S.x0;r1=S.r1;m1=S.m1;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_29692_2(State& S){
int x0=S.x0;u32 r1=S.r1;u32 m1=S.m1;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{x0=1;}
{int t1=x0;u32 t2=r1;{u32&r=t2;r=(r-0x28)&0xffffff;}X[tox(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.r1=r1;S.r4=r4;S.n1=n1;S.n4=n4;S.m1=m1;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;r1=S.r1;r4=S.r4;n1=S.n1;n4=S.n4;m1=S.m1;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_29696_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;u32 r1=S.r1;u32 r4=S.r4;u32 n1=S.n1;u32 n4=S.n4;u32 m1=S.m1;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{r1=(r1+n1)&0xffffff;}
{r4=(r4+n4)&0xffffff;}
{a=(i64)(8323072)<<32;}
{{u64 q=((i64)y0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{u32 t1=r4;{u32&r=t1;r=(r-0x2a)&0xffffff;}int t2=X[aty(t1)];x1=t2;}
{int t1=y0;u32 t2=r1;{u32&r=t2;r=(r-0x29)&0xffffff;}X[tox(t2)]=t1;}
{bool c=(x1>>17&1);if(c)goto L296ad;}
{int t1=lim(a);x0=7864320;y0=t1;}
{a=((i64)y0*x0<<9);fv=0;fz=fe=a;x0=524288;}
{r4=(r4-n4)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}

{int t1=lim(a);y0=t1;}
{SPILL;f_21e_2(S);FILL;}
{{i64 s=a;int n=4;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{{i64 s=a;int n=2;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{int t1=y0;X[0x2f0c5]=t1;}
{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r-0x2b)&0xffffff;}X[tox(t2)]=t1;}
{r1=(r1-n1)&0xffffff;}
SPILL;return;
L296ad:;{int t1=lim(a);y0=t1;}
{SPILL;f_21e_2(S);FILL;}
{r4=(r4-n4)&0xffffff;{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}

{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r-0x2b)&0xffffff;}X[tox(t2)]=t1;}
{r1=(r1-n1)&0xffffff;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.y0=y0;S.r1=r1;S.r2=r2;S.r4=r4;S.n1=n1;S.n4=n4;S.m1=m1;S.m2=m2;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;y0=S.y0;r1=S.r1;r2=S.r2;r4=S.r4;n1=S.n1;n4=S.n4;m1=S.m1;m2=S.m2;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_296b4_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int y0=S.y0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 n1=S.n1;u32 n4=S.n4;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L296b4;
L128:;SPILL;return;
L296b4:;
{a=((i64)y0<<32);x0=393216;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x0=262144;}
if((fz<0)==fv)goto L296c3;
{b=(i64)(183408)<<32;}
{fv=__builtin_add_overflow(b,((i64)y0*128<<9),&b);fz=fe=b;}

{int t1=lim(b);r2=(t1)&0xffffff;}

{r1=(r1+n1)&0xffffff;}
{r4=(r4+n4)&0xffffff;}
{int t1=X[aty(r2)];x0=t1;}
{int t1=x0;u32 t2=r1;{u32&r=t2;r=(r-0x2a)&0xffffff;}X[tox(t2)]=t1;}
SPILL;return;
L296c3:;{r1=(r1+n1)&0xffffff;}
{r4=(r4+n4)&0xffffff;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=4194304;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x0=-65536;}
if((fz!=0&&(fz<0)==fv))goto L128;
{u32 t1=r4;{u32&r=t1;r=(r-0x2a)&0xffffff;}int t2=X[aty(t1)];b=(i64)(t2)<<32;}
{int t1=lim(a);set1(b,(int)(b>>32)&(x0));fz=sx(b>>32);fv=0;y0=t1;}
{fv=__builtin_add_overflow(b,((i64)y0*128<<9),&b);fz=fe=b;}
{x0=169399;}
{int t1=lim(b);u32 t2=r4;{u32&r=t2;r=(r-0x2a)&0xffffff;}X[toy(t2)]=t1;}
{int t1=x0;u32 t2=r1;{u32&r=t2;r=(r-0x2a)&0xffffff;}X[tox(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.y0=y0;S.r4=r4;S.n4=n4;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;y0=S.y0;r4=S.r4;n4=S.n4;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_296d0_2(State& S){
i64 a=S.a;int x0=S.x0;int y0=S.y0;u32 r4=S.r4;u32 n4=S.n4;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{x0=2796202;}
{a=((i64)y0*x0<<9);fv=0;fz=fe=a;}
{r4=(r4+n4)&0xffffff;}
{int t1=lim(a);u32 t2=r4;{u32&r=t2;r=(r-0x27)&0xffffff;}X[toy(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.r1=r1;S.r4=r4;S.n1=n1;S.n4=n4;S.m1=m1;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;r1=S.r1;r4=S.r4;n1=S.n1;n4=S.n4;m1=S.m1;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_296d6_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;u32 r1=S.r1;u32 r4=S.r4;u32 n1=S.n1;u32 n4=S.n4;u32 m1=S.m1;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L296d6;
L29698:;{a=(i64)(8323072)<<32;}
{{u64 q=((i64)y0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{u32 t1=r4;{u32&r=t1;r=(r-0x2a)&0xffffff;}int t2=X[aty(t1)];x1=t2;}
{int t1=y0;u32 t2=r1;{u32&r=t2;r=(r-0x29)&0xffffff;}X[tox(t2)]=t1;}
{bool c=(x1>>17&1);if(c)goto L296ad;}
{int t1=lim(a);x0=7864320;y0=t1;}
{a=((i64)y0*x0<<9);fv=0;fz=fe=a;x0=524288;}
{r4=(r4-n4)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}

{int t1=lim(a);y0=t1;}
{SPILL;f_21e_2(S);FILL;}
{{i64 s=a;int n=4;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{{i64 s=a;int n=2;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{int t1=y0;X[0x2f0c5]=t1;}
{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r-0x2b)&0xffffff;}X[tox(t2)]=t1;}
{r1=(r1-n1)&0xffffff;}
SPILL;return;
L296ad:;{int t1=lim(a);y0=t1;}
{SPILL;f_21e_2(S);FILL;}
{r4=(r4-n4)&0xffffff;{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}

{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r-0x2b)&0xffffff;}X[tox(t2)]=t1;}
{r1=(r1-n1)&0xffffff;}
SPILL;return;
L296d6:;{b=a;x0=65536;}
{r4=(r4+n4)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)==fv){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
if((fz<0)==fv)goto L296e0;
{u32 t1=r4;{u32&r=t1;r=(r-0x29)&0xffffff;}int t2=X[aty(t1)];b=(i64)(t2)<<32;}
{fv=b==INT64_MIN;b=mag(b);fz=fe=b;}
{int t1=lim(a);{u64 q=a;fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;b=(i64)(t1)<<32;}
if((fz!=0&&(fz<0)==fv)){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;a=((i64)x0<<32); fz=z;fe=e;fv=v;fc=c;}
{{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
L296e0:;{{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{r1=(r1+n1)&0xffffff;fz=fe=a;fv=0;}
{int t1=sx(b>>32);u32 t2=r4;{u32&r=t2;r=(r-0x29)&0xffffff;}X[toy(t2)]=t1;}
{u32 t1=r4;{u32&r=t1;r=(r-0x2a)&0xffffff;}int t2=X[aty(t1)];y0=t2;}
{int v=y0;fc=v>>16&1;y0=sx(v&~0x10000);}
if(fz==0)goto L296f7;
{int v=y0;fc=v>>16&1;y0=sx(v|0x10000);}
goto L296f7;
L296f7:;{int t1=y0;u32 t2=r4;{u32&r=t2;r=(r-0x2a)&0xffffff;}X[toy(t2)]=t1;}
{u32 t1=r1;{u32&r=t1;r=(r-0x29)&0xffffff;}int t2=X[atx(t1)];y0=t2;}
goto L29698;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.r1=r1;S.r4=r4;S.n1=n1;S.n4=n4;S.m1=m1;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;r1=S.r1;r4=S.r4;n1=S.n1;n4=S.n4;m1=S.m1;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_296e8_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;u32 r1=S.r1;u32 r4=S.r4;u32 n1=S.n1;u32 n4=S.n4;u32 m1=S.m1;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L296e8;
L29698:;{a=(i64)(8323072)<<32;}
{{u64 q=((i64)y0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{u32 t1=r4;{u32&r=t1;r=(r-0x2a)&0xffffff;}int t2=X[aty(t1)];x1=t2;}
{int t1=y0;u32 t2=r1;{u32&r=t2;r=(r-0x29)&0xffffff;}X[tox(t2)]=t1;}
{bool c=(x1>>17&1);if(c)goto L296ad;}
{int t1=lim(a);x0=7864320;y0=t1;}
{a=((i64)y0*x0<<9);fv=0;fz=fe=a;x0=524288;}
{r4=(r4-n4)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}

{int t1=lim(a);y0=t1;}
{SPILL;f_21e_2(S);FILL;}
{{i64 s=a;int n=4;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{{i64 s=a;int n=2;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{int t1=y0;X[0x2f0c5]=t1;}
{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r-0x2b)&0xffffff;}X[tox(t2)]=t1;}
{r1=(r1-n1)&0xffffff;}
SPILL;return;
L296ad:;{int t1=lim(a);y0=t1;}
{SPILL;f_21e_2(S);FILL;}
{r4=(r4-n4)&0xffffff;{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}

{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r-0x2b)&0xffffff;}X[tox(t2)]=t1;}
{r1=(r1-n1)&0xffffff;}
SPILL;return;
L296e8:;{r1=(r1+n1)&0xffffff;}
{r4=(r4+n4)&0xffffff;fz=fe=a;fv=0;}
{u32 t1=r4;{u32&r=t1;r=(r-0x2a)&0xffffff;}int t2=X[aty(t1)];y0=t2;}
{int v=y0;fc=v>>17&1;y0=sx(v&~0x20000);}
if(fz==0)goto L296f7;
{int v=y0;fc=v>>17&1;y0=sx(v|0x20000);}
goto L296f7;
L296f7:;{int t1=y0;u32 t2=r4;{u32&r=t2;r=(r-0x2a)&0xffffff;}X[toy(t2)]=t1;}
{u32 t1=r1;{u32&r=t1;r=(r-0x29)&0xffffff;}int t2=X[atx(t1)];y0=t2;}
goto L29698;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.r1=r1;S.r4=r4;S.n1=n1;S.n4=n4;S.m1=m1;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;r1=S.r1;r4=S.r4;n1=S.n1;n4=S.n4;m1=S.m1;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_296ef_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;u32 r1=S.r1;u32 r4=S.r4;u32 n1=S.n1;u32 n4=S.n4;u32 m1=S.m1;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L296ef;
L29698:;{a=(i64)(8323072)<<32;}
{{u64 q=((i64)y0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{u32 t1=r4;{u32&r=t1;r=(r-0x2a)&0xffffff;}int t2=X[aty(t1)];x1=t2;}
{int t1=y0;u32 t2=r1;{u32&r=t2;r=(r-0x29)&0xffffff;}X[tox(t2)]=t1;}
{bool c=(x1>>17&1);if(c)goto L296ad;}
{int t1=lim(a);x0=7864320;y0=t1;}
{a=((i64)y0*x0<<9);fv=0;fz=fe=a;x0=524288;}
{r4=(r4-n4)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}

{int t1=lim(a);y0=t1;}
{SPILL;f_21e_2(S);FILL;}
{{i64 s=a;int n=4;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{{i64 s=a;int n=2;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{int t1=y0;X[0x2f0c5]=t1;}
{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r-0x2b)&0xffffff;}X[tox(t2)]=t1;}
{r1=(r1-n1)&0xffffff;}
SPILL;return;
L296ad:;{int t1=lim(a);y0=t1;}
{SPILL;f_21e_2(S);FILL;}
{r4=(r4-n4)&0xffffff;{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}

{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r-0x2b)&0xffffff;}X[tox(t2)]=t1;}
{r1=(r1-n1)&0xffffff;}
SPILL;return;
L296ef:;{r1=(r1+n1)&0xffffff;}
{r4=(r4+n4)&0xffffff;fz=fe=a;fv=0;}
{SPILL;f_29692_2(S);FILL;}
{u32 t1=r4;{u32&r=t1;r=(r-0x2a)&0xffffff;}int t2=X[aty(t1)];y0=t2;}
{int v=y0;fc=v>>18&1;y0=sx(v&~0x40000);}
if(fz==0)goto L296f7;
{int v=y0;fc=v>>18&1;y0=sx(v|0x40000);}
goto L296f7;
L296f7:;{int t1=y0;u32 t2=r4;{u32&r=t2;r=(r-0x2a)&0xffffff;}X[toy(t2)]=t1;}
{u32 t1=r1;{u32&r=t1;r=(r-0x29)&0xffffff;}int t2=X[atx(t1)];y0=t2;}
goto L29698;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.r4=r4;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;r4=S.r4;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_29700_2(State& S){
i64 a=S.a;u32 r4=S.r4;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{SPILL;f_13c_1(S);FILL;}
{int t1=lim(a);u32 t2=r4;{u32&r=t2;r=(r-0x2c)&0xffffff;}X[toy(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.b=b;S.x0=x0;S.x1=x1;S.r0=r0;S.r1=r1;S.r2=r2;S.n0=n0;S.n2=n2;S.m0=m0;S.m2=m2;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL b=S.b;x0=S.x0;x1=S.x1;r0=S.r0;r1=S.r1;r2=S.r2;n0=S.n0;n2=S.n2;m0=S.m0;m2=S.m2;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_29703_2(State& S){
i64 b=S.b;int x0=S.x0;int x1=S.x1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 n0=S.n0;u32 n2=S.n2;u32 m0=S.m0;u32 m2=S.m2;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc2970a=0;
{x1=0;}
{r0=(22)&0xffffff;}
{n0=(45)&0xffffff;}
{int t1=sx(n0);n2=(t1)&0xffffff;}
{int t1=sx(r1);b=(i64)(t1)<<32;}
{int t1=X[0x2cc1a];x0=t1;}
lc2970a=x0&0xffffff;if(!lc2970a)goto L29712;
L2970c:;{u32 t1=r0;{u32&r=t1;r=(r+0x1)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if(fz!=0)goto L29710;
{int t1=x1;X[tox(r2)]=t1;}
L29710:;{r0=(r0+n0)&0xffffff;}
{r2=(r2+n2)&0xffffff;} E2970a:if(--lc2970a>0)goto L2970c;
L29712:;SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.x0=x0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL x0=S.x0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_29725(State& S){
int x0=S.x0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{x0=524288;}
{int t1=x0;X[0x829]=t1;}
{x0=608;}
{int t1=x0;X[0x815]=t1;}
{int t1=x0;X[0x81d]=t1;}
{int t1=x0;X[0x825]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.r1=r1;S.r4=r4;S.n1=n1;S.m1=m1;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;r1=S.r1;r4=S.r4;n1=S.n1;m1=S.m1;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_29731_1(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;u32 r1=S.r1;u32 r4=S.r4;u32 n1=S.n1;u32 m1=S.m1;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L29731;
L128:;SPILL;return;
L29731:;{u32 t1=r4;{u32&r=t1;r=(r-0x3f)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{fz=fe=a;fv=0;}
if(fz==0)goto L128;
{int t1=X[0x2c9bf];a=(i64)(t1)<<32;}
{int t1=sx(r1);x0=t1;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0)goto L29740;
{u32 t1=r1;{u32&r=t1;r=(r-0x40)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{fz=fe=a;fv=0;}
if(fz!=0)goto L29740;
{int t1=X[0x8ed];a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;}
if(fz==0)goto L128;
L29740:;{n1=(16777173)&0xffffff;}
{S.ret=0x29743;SPILL;f_229_1(S);if(S.skip){S.skip=0;return;}FILL;}
{int t1=lim(a);X[0xa]=t1;}
{SPILL;f_28656_1(S);FILL;}
{int t1=X[0x1];r1=(t1)&0xffffff;}
{n1=(16777181)&0xffffff;}
{S.ret=0x2974a;SPILL;f_229_1(S);if(S.skip){S.skip=0;return;}FILL;}
{int t1=lim(a);X[0xb]=t1;}
{int t1=X[0x2ef30];b=(i64)(t1)<<32;}
{{u64 q=((i64)131072<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if(fz!=0){SPILL;f_2865e_1(S);FILL;}
{int t1=X[0x1];r1=(t1)&0xffffff;}
{n1=(16777189)&0xffffff;}
{S.ret=0x29755;SPILL;f_229_1(S);if(S.skip){S.skip=0;return;}FILL;}
{int t1=lim(a);X[0xc]=t1;}
{int t1=X[0x2ef30];b=(i64)(t1)<<32;}
{{u64 q=((i64)131072<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if(fz==0){SPILL;f_2865e_1(S);FILL;}
{int t1=X[0x1];r1=(t1)&0xffffff;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.r1=r1;S.r4=r4;S.n1=n1;S.m1=m1;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;r1=S.r1;r4=S.r4;n1=S.n1;m1=S.m1;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_29731_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;u32 r1=S.r1;u32 r4=S.r4;u32 n1=S.n1;u32 m1=S.m1;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L29731;
L128:;SPILL;return;
L29731:;{u32 t1=r4;{u32&r=t1;r=(r-0x3f)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{fz=fe=a;fv=0;}
if(fz==0)goto L128;
{int t1=X[0x2c9bf];a=(i64)(t1)<<32;}
{int t1=sx(r1);x0=t1;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0)goto L29740;
{u32 t1=r1;{u32&r=t1;r=(r-0x40)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{fz=fe=a;fv=0;}
if(fz!=0)goto L29740;
{int t1=X[0x8ed];a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;}
if(fz==0)goto L128;
L29740:;{n1=(16777173)&0xffffff;}
{S.ret=0x29743;SPILL;f_229_2(S);if(S.skip){S.skip=0;return;}FILL;}
{int t1=lim(a);X[0xa]=t1;}
{SPILL;f_28656_1(S);FILL;}
{int t1=X[0x1];r1=(t1)&0xffffff;}
{n1=(16777181)&0xffffff;}
{S.ret=0x2974a;SPILL;f_229_2(S);if(S.skip){S.skip=0;return;}FILL;}
{int t1=lim(a);X[0xb]=t1;}
{int t1=X[0x2ef30];b=(i64)(t1)<<32;}
{{u64 q=((i64)131072<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if(fz!=0){SPILL;f_2865e_1(S);FILL;}
{int t1=X[0x1];r1=(t1)&0xffffff;}
{n1=(16777189)&0xffffff;}
{S.ret=0x29755;SPILL;f_229_2(S);if(S.skip){S.skip=0;return;}FILL;}
{int t1=lim(a);X[0xc]=t1;}
{int t1=X[0x2ef30];b=(i64)(t1)<<32;}
{{u64 q=((i64)131072<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if(fz==0){SPILL;f_2865e_1(S);FILL;}
{int t1=X[0x1];r1=(t1)&0xffffff;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.r1=r1;S.n1=n1;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;r1=S.r1;n1=S.n1;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_29751_2(State& S){
i64 a=S.a;i64 b=S.b;u32 r1=S.r1;u32 n1=S.n1;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{int t1=X[0x1];r1=(t1)&0xffffff;}
{n1=(16777189)&0xffffff;}
{S.ret=0x29755;SPILL;f_229_2(S);if(S.skip){S.skip=0;return;}FILL;}
{int t1=lim(a);X[0xc]=t1;}
{int t1=X[0x2ef30];b=(i64)(t1)<<32;}
{{u64 q=((i64)131072<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if(fz==0){SPILL;f_2865e_1(S);FILL;}
{int t1=X[0x1];r1=(t1)&0xffffff;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.r1=r1;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL r1=S.r1;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2975c_2(State& S){
u32 r1=S.r1;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{int t1=X[0x1];r1=(t1)&0xffffff;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x1=x1;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.n0=n0;S.n1=n1;S.n4=n4;S.n5=n5;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x1=S.x1;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;n0=S.n0;n1=S.n1;n4=S.n4;n5=S.n5;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2975e_1(State& S){
i64 a=S.a;i64 b=S.b;int x1=S.x1;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 n0=S.n0;u32 n1=S.n1;u32 n4=S.n4;u32 n5=S.n5;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L2975e;
L295e2:;{int t1=sx(n0);n5=(t1)&0xffffff;}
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
L2975e:;{u32 t1=r1;{u32&r=t1;r=(r-0x26)&0xffffff;}r0=((int)t1)&0xffffff;}
{u32 t1=r4;{u32&r=t1;r=(r-0x26)&0xffffff;}r5=((int)t1)&0xffffff;}
{n0=(0)&0xffffff;}
{n1=(0)&0xffffff;}
{int t1=sx(n1);n4=(t1)&0xffffff;}
{y1=3932160;}
goto L295e2;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x1=x1;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.n0=n0;S.n1=n1;S.n4=n4;S.n5=n5;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x1=S.x1;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;n0=S.n0;n1=S.n1;n4=S.n4;n5=S.n5;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2975e_2(State& S){
i64 a=S.a;i64 b=S.b;int x1=S.x1;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 n0=S.n0;u32 n1=S.n1;u32 n4=S.n4;u32 n5=S.n5;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L2975e;
L295e2:;{int t1=sx(n0);n5=(t1)&0xffffff;}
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
L2975e:;{u32 t1=r1;{u32&r=t1;r=(r-0x26)&0xffffff;}r0=((int)t1)&0xffffff;}
{u32 t1=r4;{u32&r=t1;r=(r-0x26)&0xffffff;}r5=((int)t1)&0xffffff;}
{n0=(0)&0xffffff;}
{n1=(0)&0xffffff;}
{int t1=sx(n1);n4=(t1)&0xffffff;}
{y1=3932160;}
goto L295e2;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x1=x1;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.n0=n0;S.n1=n1;S.n4=n4;S.n5=n5;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x1=S.x1;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;n0=S.n0;n1=S.n1;n4=S.n4;n5=S.n5;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_29766_1(State& S){
i64 a=S.a;i64 b=S.b;int x1=S.x1;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 n0=S.n0;u32 n1=S.n1;u32 n4=S.n4;u32 n5=S.n5;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L29766;
L295e2:;{int t1=sx(n0);n5=(t1)&0xffffff;}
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
L29766:;{u32 t1=r1;{u32&r=t1;r=(r-0x1e)&0xffffff;}r0=((int)t1)&0xffffff;}
{u32 t1=r4;{u32&r=t1;r=(r-0x1e)&0xffffff;}r5=((int)t1)&0xffffff;}
{n0=(0)&0xffffff;}
{n1=(8)&0xffffff;}
{int t1=sx(n1);n4=(t1)&0xffffff;}
{y1=3932160;}
goto L295e2;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x1=x1;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.n0=n0;S.n1=n1;S.n4=n4;S.n5=n5;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x1=S.x1;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;n0=S.n0;n1=S.n1;n4=S.n4;n5=S.n5;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_29766_2(State& S){
i64 a=S.a;i64 b=S.b;int x1=S.x1;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 n0=S.n0;u32 n1=S.n1;u32 n4=S.n4;u32 n5=S.n5;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L29766;
L295e2:;{int t1=sx(n0);n5=(t1)&0xffffff;}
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
L29766:;{u32 t1=r1;{u32&r=t1;r=(r-0x1e)&0xffffff;}r0=((int)t1)&0xffffff;}
{u32 t1=r4;{u32&r=t1;r=(r-0x1e)&0xffffff;}r5=((int)t1)&0xffffff;}
{n0=(0)&0xffffff;}
{n1=(8)&0xffffff;}
{int t1=sx(n1);n4=(t1)&0xffffff;}
{y1=3932160;}
goto L295e2;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.r1=r1;S.r4=r4;S.n1=n1;S.n4=n4;S.m1=m1;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;r1=S.r1;r4=S.r4;n1=S.n1;n4=S.n4;m1=S.m1;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2976e_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;u32 r1=S.r1;u32 r4=S.r4;u32 n1=S.n1;u32 n4=S.n4;u32 m1=S.m1;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L2976e;
L29696:;{r1=(r1+n1)&0xffffff;}
{r4=(r4+n4)&0xffffff;}
{a=(i64)(8323072)<<32;}
{{u64 q=((i64)y0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{u32 t1=r4;{u32&r=t1;r=(r-0x2a)&0xffffff;}int t2=X[aty(t1)];x1=t2;}
{int t1=y0;u32 t2=r1;{u32&r=t2;r=(r-0x29)&0xffffff;}X[tox(t2)]=t1;}
{bool c=(x1>>17&1);if(c)goto L296ad;}
{int t1=lim(a);x0=7864320;y0=t1;}
{a=((i64)y0*x0<<9);fv=0;fz=fe=a;x0=524288;}
{r4=(r4-n4)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}

{int t1=lim(a);y0=t1;}
{SPILL;f_21e_2(S);FILL;}
{{i64 s=a;int n=4;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{{i64 s=a;int n=2;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{int t1=y0;X[0x2f0c5]=t1;}
{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r-0x2b)&0xffffff;}X[tox(t2)]=t1;}
{r1=(r1-n1)&0xffffff;}
SPILL;return;
L296ad:;{int t1=lim(a);y0=t1;}
{SPILL;f_21e_2(S);FILL;}
{r4=(r4-n4)&0xffffff;{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}

{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r-0x2b)&0xffffff;}X[tox(t2)]=t1;}
{r1=(r1-n1)&0xffffff;}
SPILL;return;
L2976e:;{n1=(0)&0xffffff;}
{n4=(0)&0xffffff;}
goto L29696;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.y0=y0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.n1=n1;S.n4=n4;S.n5=n5;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;y0=S.y0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;n1=S.n1;n4=S.n4;n5=S.n5;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_29771_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int y0=S.y0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 n1=S.n1;u32 n4=S.n4;u32 n5=S.n5;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L29771;
L128:;SPILL;return;
L296b4:;
{a=((i64)y0<<32);x0=393216;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x0=262144;}
if((fz<0)==fv)goto L296c3;
{b=(i64)(183408)<<32;}
{fv=__builtin_add_overflow(b,((i64)y0*128<<9),&b);fz=fe=b;}

{int t1=lim(b);r2=(t1)&0xffffff;}

{r1=(r1+n1)&0xffffff;}
{r4=(r4+n4)&0xffffff;}
{int t1=X[aty(r2)];x0=t1;}
{int t1=x0;u32 t2=r1;{u32&r=t2;r=(r-0x2a)&0xffffff;}X[tox(t2)]=t1;}
SPILL;return;
L296c3:;{r1=(r1+n1)&0xffffff;}
{r4=(r4+n4)&0xffffff;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=4194304;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x0=-65536;}
if((fz!=0&&(fz<0)==fv))goto L128;
{u32 t1=r4;{u32&r=t1;r=(r-0x2a)&0xffffff;}int t2=X[aty(t1)];b=(i64)(t2)<<32;}
{int t1=lim(a);set1(b,(int)(b>>32)&(x0));fz=sx(b>>32);fv=0;y0=t1;}
{fv=__builtin_add_overflow(b,((i64)y0*128<<9),&b);fz=fe=b;}
{x0=169399;}
{int t1=lim(b);u32 t2=r4;{u32&r=t2;r=(r-0x2a)&0xffffff;}X[toy(t2)]=t1;}
{int t1=x0;u32 t2=r1;{u32&r=t2;r=(r-0x2a)&0xffffff;}X[tox(t2)]=t1;}
SPILL;return;
L29771:;
{b=0;fz=fe=0;fv=0;r5=(36)&0xffffff;}
{n5=(45)&0xffffff;}
{int t1=X[0x2cc1a];a=(i64)(t1)<<32;}
for(int q=lim(a)&0xffffff;q>0;q--){{int t1=lim(b);u32 t2=r5;r5=(r5+n5)&0xffffff;X[toy(t2)]=t1;}}
{n1=(0)&0xffffff;}
{n4=(0)&0xffffff;}
goto L296b4;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.r4=r4;S.n1=n1;S.n4=n4;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;r4=S.r4;n1=S.n1;n4=S.n4;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2977b_2(State& S){
i64 a=S.a;u32 r4=S.r4;u32 n1=S.n1;u32 n4=S.n4;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L2977b;
L296fa:;{r4=(r4+n4)&0xffffff;}
{SPILL;f_144_1(S);FILL;}
{int t1=lim(a);u32 t2=r4;{u32&r=t2;r=(r-0x2b)&0xffffff;}X[toy(t2)]=t1;}
{int t1=sx(r4);X[0x2f0c5]=t1;}
SPILL;return;
L2977b:;{n1=(0)&0xffffff;}
{n4=(0)&0xffffff;}
goto L296fa;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y1=y1;S.r0=r0;S.r1=r1;S.r4=r4;S.r5=r5;S.n0=n0;S.n1=n1;S.n4=n4;S.m0=m0;S.m1=m1;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y1=S.y1;r0=S.r0;r1=S.r1;r4=S.r4;r5=S.r5;n0=S.n0;n1=S.n1;n4=S.n4;m0=S.m0;m1=S.m1;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2977e_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r4=S.r4;u32 r5=S.r5;u32 n0=S.n0;u32 n1=S.n1;u32 n4=S.n4;u32 m0=S.m0;u32 m1=S.m1;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L2977e;
L295f9:;{u32 t1=r1;{u32&r=t1;r=(r-0x3)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{r1=(r1+n1)&0xffffff;}
{r4=(r4+n4)&0xffffff;}
{u32 t1=r4;{u32&r=t1;r=(r-0x2a)&0xffffff;}int t2=X[aty(t1)];x1=t2;}
{u32 t1=r4;{u32&r=t1;r=(r-0x28)&0xffffff;}int t2=X[aty(t1)];b=(i64)(t2)<<32;}
{fz=fe=b;fv=0;a=(i64)(524288)<<32;}
if(fz!=0)goto L29618;
{a=(i64)(8388607)<<32;}
{bool c=(x1>>17&1);if(c)goto L29618;}
{a=(i64)(524288)<<32;}
{bool c=(x1>>18&1);if(c)goto L29618;}
{u32 t1=r4;{u32&r=t1;r=(r-0x27)&0xffffff;}int t2=X[aty(t1)];x1=t2;}
{b=((i64)x1*x0<<9);fv=0;fz=fe=b;}
{fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;a=(i64)(183438)<<32;}
{fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x0=3932160;}
{fv=__builtin_sub_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;}
{fv=__builtin_sub_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;}
{{i64 s=b;int n=18;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{SPILL;f_12f_1(S);FILL;}
{u32 t1=r4;{u32&r=t1;r=(r-0x2a)&0xffffff;}int t2=X[aty(t1)];x1=t2;}
{bool c=(x1>>16&1);if(c)goto L29618;}
{int t1=X[0x2cc1e];x0=t1;}
{fv=__builtin_add_overflow(a,((i64)x0*16384<<9),&a);fz=fe=a;}
L29618:;{r1=(r1-n1)&0xffffff;}
{r4=(r4-n4)&0xffffff;}
{int t1=lim(a);u32 t2=r0;{u32&r=t2;r=(r+n0)&0xffffff;}X[tox(t2)]=t1;}
SPILL;return;
L2977e:;{n1=(0)&0xffffff;}
{n4=(0)&0xffffff;}
{SPILL;f_296d6_2(S);FILL;}
goto L2978b;
L2978b:;{u32 t1=r1;{u32&r=t1;r=(r-0x26)&0xffffff;}r0=((int)t1)&0xffffff;}
{u32 t1=r4;{u32&r=t1;r=(r-0x26)&0xffffff;}r5=((int)t1)&0xffffff;}
{n0=(0)&0xffffff;}
{n1=(0)&0xffffff;}
{int t1=sx(n1);n4=(t1)&0xffffff;}
{y1=3932160;}
goto L295f9;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.n0=n0;S.n1=n1;S.n4=n4;S.m0=m0;S.m1=m1;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;n0=S.n0;n1=S.n1;n4=S.n4;m0=S.m0;m1=S.m1;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_29782_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 n0=S.n0;u32 n1=S.n1;u32 n4=S.n4;u32 m0=S.m0;u32 m1=S.m1;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L29782;
L295f9:;{u32 t1=r1;{u32&r=t1;r=(r-0x3)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{r1=(r1+n1)&0xffffff;}
{r4=(r4+n4)&0xffffff;}
{u32 t1=r4;{u32&r=t1;r=(r-0x2a)&0xffffff;}int t2=X[aty(t1)];x1=t2;}
{u32 t1=r4;{u32&r=t1;r=(r-0x28)&0xffffff;}int t2=X[aty(t1)];b=(i64)(t2)<<32;}
{fz=fe=b;fv=0;a=(i64)(524288)<<32;}
if(fz!=0)goto L29618;
{a=(i64)(8388607)<<32;}
{bool c=(x1>>17&1);if(c)goto L29618;}
{a=(i64)(524288)<<32;}
{bool c=(x1>>18&1);if(c)goto L29618;}
{u32 t1=r4;{u32&r=t1;r=(r-0x27)&0xffffff;}int t2=X[aty(t1)];x1=t2;}
{b=((i64)x1*x0<<9);fv=0;fz=fe=b;}
{fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;a=(i64)(183438)<<32;}
{fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x0=3932160;}
{fv=__builtin_sub_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;}
{fv=__builtin_sub_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;}
{{i64 s=b;int n=18;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{SPILL;f_12f_1(S);FILL;}
{u32 t1=r4;{u32&r=t1;r=(r-0x2a)&0xffffff;}int t2=X[aty(t1)];x1=t2;}
{bool c=(x1>>16&1);if(c)goto L29618;}
{int t1=X[0x2cc1e];x0=t1;}
{fv=__builtin_add_overflow(a,((i64)x0*16384<<9),&a);fz=fe=a;}
L29618:;{r1=(r1-n1)&0xffffff;}
{r4=(r4-n4)&0xffffff;}
{int t1=lim(a);u32 t2=r0;{u32&r=t2;r=(r+n0)&0xffffff;}X[tox(t2)]=t1;}
SPILL;return;
L29782:;
{u32 t1=r4;{u32&r=t1;r=(r-0x2a)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{bool c=(x0>>17&1)==0;if(c)goto L29788;}
{fz=fe=a;fv=0;r2=(35)&0xffffff;}
if(fz==0){SPILL;f_29703_2(S);FILL;}
L29788:;{n1=(0)&0xffffff;}
{n4=(0)&0xffffff;}
{SPILL;f_296e8_2(S);FILL;}
{u32 t1=r1;{u32&r=t1;r=(r-0x26)&0xffffff;}r0=((int)t1)&0xffffff;}
{u32 t1=r4;{u32&r=t1;r=(r-0x26)&0xffffff;}r5=((int)t1)&0xffffff;}
{n0=(0)&0xffffff;}
{n1=(0)&0xffffff;}
{int t1=sx(n1);n4=(t1)&0xffffff;}
{y1=3932160;}
goto L295f9;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.r1=r1;S.r4=r4;S.n1=n1;S.n4=n4;S.m1=m1;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;r1=S.r1;r4=S.r4;n1=S.n1;n4=S.n4;m1=S.m1;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_29793_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;u32 r1=S.r1;u32 r4=S.r4;u32 n1=S.n1;u32 n4=S.n4;u32 m1=S.m1;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L29793;
L29698:;{a=(i64)(8323072)<<32;}
{{u64 q=((i64)y0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{u32 t1=r4;{u32&r=t1;r=(r-0x2a)&0xffffff;}int t2=X[aty(t1)];x1=t2;}
{int t1=y0;u32 t2=r1;{u32&r=t2;r=(r-0x29)&0xffffff;}X[tox(t2)]=t1;}
{bool c=(x1>>17&1);if(c)goto L296ad;}
{int t1=lim(a);x0=7864320;y0=t1;}
{a=((i64)y0*x0<<9);fv=0;fz=fe=a;x0=524288;}
{r4=(r4-n4)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}

{int t1=lim(a);y0=t1;}
{SPILL;f_21e_2(S);FILL;}
{{i64 s=a;int n=4;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{{i64 s=a;int n=2;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{int t1=y0;X[0x2f0c5]=t1;}
{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r-0x2b)&0xffffff;}X[tox(t2)]=t1;}
{r1=(r1-n1)&0xffffff;}
SPILL;return;
L296ad:;{int t1=lim(a);y0=t1;}
{SPILL;f_21e_2(S);FILL;}
{r4=(r4-n4)&0xffffff;{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}

{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r-0x2b)&0xffffff;}X[tox(t2)]=t1;}
{r1=(r1-n1)&0xffffff;}
SPILL;return;
L296ef:;{r1=(r1+n1)&0xffffff;}
{r4=(r4+n4)&0xffffff;fz=fe=a;fv=0;}
{SPILL;f_29692_2(S);FILL;}
{u32 t1=r4;{u32&r=t1;r=(r-0x2a)&0xffffff;}int t2=X[aty(t1)];y0=t2;}
{int v=y0;fc=v>>18&1;y0=sx(v&~0x40000);}
if(fz==0)goto L296f7;
{int v=y0;fc=v>>18&1;y0=sx(v|0x40000);}
goto L296f7;
L296f7:;{int t1=y0;u32 t2=r4;{u32&r=t2;r=(r-0x2a)&0xffffff;}X[toy(t2)]=t1;}
{u32 t1=r1;{u32&r=t1;r=(r-0x29)&0xffffff;}int t2=X[atx(t1)];y0=t2;}
goto L29698;
L29793:;
{n1=(0)&0xffffff;}
{n4=(0)&0xffffff;}
goto L296ef;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.y0=y0;S.r4=r4;S.n1=n1;S.n4=n4;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;y0=S.y0;r4=S.r4;n1=S.n1;n4=S.n4;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_29797_2(State& S){
i64 a=S.a;int x0=S.x0;int y0=S.y0;u32 r4=S.r4;u32 n1=S.n1;u32 n4=S.n4;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L29797;
L296d0:;{x0=2796202;}
{a=((i64)y0*x0<<9);fv=0;fz=fe=a;}
{r4=(r4+n4)&0xffffff;}
{int t1=lim(a);u32 t2=r4;{u32&r=t2;r=(r-0x27)&0xffffff;}X[toy(t2)]=t1;}
SPILL;return;
L29797:;{n1=(0)&0xffffff;}
{n4=(0)&0xffffff;}
goto L296d0;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.y1=y1;S.r1=r1;S.r4=r4;S.n1=n1;S.n4=n4;S.m1=m1;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;y1=S.y1;r1=S.r1;r4=S.r4;n1=S.n1;n4=S.n4;m1=S.m1;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2979a_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int y1=S.y1;u32 r1=S.r1;u32 r4=S.r4;u32 n1=S.n1;u32 n4=S.n4;u32 m1=S.m1;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L2979a;
L29692:;{x0=1;}
{int t1=x0;u32 t2=r1;{u32&r=t2;r=(r-0x28)&0xffffff;}X[tox(t2)]=t1;}
SPILL;return;
L29713:;{r1=(r1+n1)&0xffffff;}
{r4=(r4+n4)&0xffffff;}
{SPILL;f_28e52_2(S);FILL;}
{int t1=lim(a);y1=t1;}
{a=(i64)(1)<<32;}
fc=0;
for(int q=24;q>0;q--){{{int o=a<0;int c=o!=(y1<0);u64 q=((u64)a<<1)|((u64)fc<<8);u64 v=(u64)(i64)y1<<32;fv=((i64)q<0)!=o;a=(i64)(c?q+v:q-v);fc=a>=0;}}}
{int t1=y1;u32 t2=r4;{u32&r=t2;r=(r-0x28)&0xffffff;}X[toy(t2)]=t1;}
{int t1=sx(a>>8);u32 t2=r1;{u32&r=t2;r=(r-0x27)&0xffffff;}X[tox(t2)]=t1;}
{int t1=X[0x2f0c1];b=(i64)(t1)<<32;}
{fz=fe=b;fv=0;x0=1;}
if(fz!=0)goto L29692;
SPILL;return;
L2979a:;
{n1=(0)&0xffffff;}
{n4=(0)&0xffffff;}
goto L29713;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.r1=r1;S.r4=r4;S.n1=n1;S.n4=n4;S.m1=m1;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;r1=S.r1;r4=S.r4;n1=S.n1;n4=S.n4;m1=S.m1;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2979e_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;u32 r1=S.r1;u32 r4=S.r4;u32 n1=S.n1;u32 n4=S.n4;u32 m1=S.m1;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L2979e;
L29696:;{r1=(r1+n1)&0xffffff;}
{r4=(r4+n4)&0xffffff;}
{a=(i64)(8323072)<<32;}
{{u64 q=((i64)y0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{u32 t1=r4;{u32&r=t1;r=(r-0x2a)&0xffffff;}int t2=X[aty(t1)];x1=t2;}
{int t1=y0;u32 t2=r1;{u32&r=t2;r=(r-0x29)&0xffffff;}X[tox(t2)]=t1;}
{bool c=(x1>>17&1);if(c)goto L296ad;}
{int t1=lim(a);x0=7864320;y0=t1;}
{a=((i64)y0*x0<<9);fv=0;fz=fe=a;x0=524288;}
{r4=(r4-n4)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}

{int t1=lim(a);y0=t1;}
{SPILL;f_21e_2(S);FILL;}
{{i64 s=a;int n=4;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{{i64 s=a;int n=2;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{int t1=y0;X[0x2f0c5]=t1;}
{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r-0x2b)&0xffffff;}X[tox(t2)]=t1;}
{r1=(r1-n1)&0xffffff;}
SPILL;return;
L296ad:;{int t1=lim(a);y0=t1;}
{SPILL;f_21e_2(S);FILL;}
{r4=(r4-n4)&0xffffff;{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}

{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r-0x2b)&0xffffff;}X[tox(t2)]=t1;}
{r1=(r1-n1)&0xffffff;}
SPILL;return;
L2979e:;{n1=(8)&0xffffff;}
{n4=(8)&0xffffff;}
goto L29696;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.y0=y0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.n1=n1;S.n4=n4;S.n5=n5;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;y0=S.y0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;n1=S.n1;n4=S.n4;n5=S.n5;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_297a2_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int y0=S.y0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 n1=S.n1;u32 n4=S.n4;u32 n5=S.n5;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L297a2;
L128:;SPILL;return;
L296b4:;
{a=((i64)y0<<32);x0=393216;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x0=262144;}
if((fz<0)==fv)goto L296c3;
{b=(i64)(183408)<<32;}
{fv=__builtin_add_overflow(b,((i64)y0*128<<9),&b);fz=fe=b;}

{int t1=lim(b);r2=(t1)&0xffffff;}

{r1=(r1+n1)&0xffffff;}
{r4=(r4+n4)&0xffffff;}
{int t1=X[aty(r2)];x0=t1;}
{int t1=x0;u32 t2=r1;{u32&r=t2;r=(r-0x2a)&0xffffff;}X[tox(t2)]=t1;}
SPILL;return;
L296c3:;{r1=(r1+n1)&0xffffff;}
{r4=(r4+n4)&0xffffff;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=4194304;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x0=-65536;}
if((fz!=0&&(fz<0)==fv))goto L128;
{u32 t1=r4;{u32&r=t1;r=(r-0x2a)&0xffffff;}int t2=X[aty(t1)];b=(i64)(t2)<<32;}
{int t1=lim(a);set1(b,(int)(b>>32)&(x0));fz=sx(b>>32);fv=0;y0=t1;}
{fv=__builtin_add_overflow(b,((i64)y0*128<<9),&b);fz=fe=b;}
{x0=169399;}
{int t1=lim(b);u32 t2=r4;{u32&r=t2;r=(r-0x2a)&0xffffff;}X[toy(t2)]=t1;}
{int t1=x0;u32 t2=r1;{u32&r=t2;r=(r-0x2a)&0xffffff;}X[tox(t2)]=t1;}
SPILL;return;
L297a2:;
{b=0;fz=fe=0;fv=0;r5=(39)&0xffffff;}
{n5=(45)&0xffffff;}
{int t1=X[0x2cc1a];a=(i64)(t1)<<32;}
for(int q=lim(a)&0xffffff;q>0;q--){{int t1=lim(b);u32 t2=r5;r5=(r5+n5)&0xffffff;X[toy(t2)]=t1;}}
{n1=(8)&0xffffff;}
{n4=(8)&0xffffff;}
goto L296b4;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.r4=r4;S.n1=n1;S.n4=n4;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;r4=S.r4;n1=S.n1;n4=S.n4;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_297ac_2(State& S){
i64 a=S.a;u32 r4=S.r4;u32 n1=S.n1;u32 n4=S.n4;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L297ac;
L296fa:;{r4=(r4+n4)&0xffffff;}
{SPILL;f_144_1(S);FILL;}
{int t1=lim(a);u32 t2=r4;{u32&r=t2;r=(r-0x2b)&0xffffff;}X[toy(t2)]=t1;}
{int t1=sx(r4);X[0x2f0c5]=t1;}
SPILL;return;
L297ac:;{n1=(8)&0xffffff;}
{n4=(8)&0xffffff;}
goto L296fa;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y1=y1;S.r0=r0;S.r1=r1;S.r4=r4;S.r5=r5;S.n0=n0;S.n1=n1;S.n4=n4;S.m0=m0;S.m1=m1;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y1=S.y1;r0=S.r0;r1=S.r1;r4=S.r4;r5=S.r5;n0=S.n0;n1=S.n1;n4=S.n4;m0=S.m0;m1=S.m1;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_297af_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r4=S.r4;u32 r5=S.r5;u32 n0=S.n0;u32 n1=S.n1;u32 n4=S.n4;u32 m0=S.m0;u32 m1=S.m1;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L297af;
L295f9:;{u32 t1=r1;{u32&r=t1;r=(r-0x3)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{r1=(r1+n1)&0xffffff;}
{r4=(r4+n4)&0xffffff;}
{u32 t1=r4;{u32&r=t1;r=(r-0x2a)&0xffffff;}int t2=X[aty(t1)];x1=t2;}
{u32 t1=r4;{u32&r=t1;r=(r-0x28)&0xffffff;}int t2=X[aty(t1)];b=(i64)(t2)<<32;}
{fz=fe=b;fv=0;a=(i64)(524288)<<32;}
if(fz!=0)goto L29618;
{a=(i64)(8388607)<<32;}
{bool c=(x1>>17&1);if(c)goto L29618;}
{a=(i64)(524288)<<32;}
{bool c=(x1>>18&1);if(c)goto L29618;}
{u32 t1=r4;{u32&r=t1;r=(r-0x27)&0xffffff;}int t2=X[aty(t1)];x1=t2;}
{b=((i64)x1*x0<<9);fv=0;fz=fe=b;}
{fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;a=(i64)(183438)<<32;}
{fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x0=3932160;}
{fv=__builtin_sub_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;}
{fv=__builtin_sub_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;}
{{i64 s=b;int n=18;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{SPILL;f_12f_1(S);FILL;}
{u32 t1=r4;{u32&r=t1;r=(r-0x2a)&0xffffff;}int t2=X[aty(t1)];x1=t2;}
{bool c=(x1>>16&1);if(c)goto L29618;}
{int t1=X[0x2cc1e];x0=t1;}
{fv=__builtin_add_overflow(a,((i64)x0*16384<<9),&a);fz=fe=a;}
L29618:;{r1=(r1-n1)&0xffffff;}
{r4=(r4-n4)&0xffffff;}
{int t1=lim(a);u32 t2=r0;{u32&r=t2;r=(r+n0)&0xffffff;}X[tox(t2)]=t1;}
SPILL;return;
L297af:;{n1=(8)&0xffffff;}
{n4=(8)&0xffffff;}
{SPILL;f_296d6_2(S);FILL;}
goto L297bc;
L297bc:;{u32 t1=r1;{u32&r=t1;r=(r-0x1e)&0xffffff;}r0=((int)t1)&0xffffff;}
{u32 t1=r4;{u32&r=t1;r=(r-0x1e)&0xffffff;}r5=((int)t1)&0xffffff;}
{n0=(0)&0xffffff;}
{n1=(8)&0xffffff;}
{int t1=sx(n1);n4=(t1)&0xffffff;}
{y1=3932160;}
goto L295f9;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.n0=n0;S.n1=n1;S.n4=n4;S.m0=m0;S.m1=m1;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;n0=S.n0;n1=S.n1;n4=S.n4;m0=S.m0;m1=S.m1;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_297b3_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 n0=S.n0;u32 n1=S.n1;u32 n4=S.n4;u32 m0=S.m0;u32 m1=S.m1;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L297b3;
L295f9:;{u32 t1=r1;{u32&r=t1;r=(r-0x3)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{r1=(r1+n1)&0xffffff;}
{r4=(r4+n4)&0xffffff;}
{u32 t1=r4;{u32&r=t1;r=(r-0x2a)&0xffffff;}int t2=X[aty(t1)];x1=t2;}
{u32 t1=r4;{u32&r=t1;r=(r-0x28)&0xffffff;}int t2=X[aty(t1)];b=(i64)(t2)<<32;}
{fz=fe=b;fv=0;a=(i64)(524288)<<32;}
if(fz!=0)goto L29618;
{a=(i64)(8388607)<<32;}
{bool c=(x1>>17&1);if(c)goto L29618;}
{a=(i64)(524288)<<32;}
{bool c=(x1>>18&1);if(c)goto L29618;}
{u32 t1=r4;{u32&r=t1;r=(r-0x27)&0xffffff;}int t2=X[aty(t1)];x1=t2;}
{b=((i64)x1*x0<<9);fv=0;fz=fe=b;}
{fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;a=(i64)(183438)<<32;}
{fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x0=3932160;}
{fv=__builtin_sub_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;}
{fv=__builtin_sub_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;}
{{i64 s=b;int n=18;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{SPILL;f_12f_1(S);FILL;}
{u32 t1=r4;{u32&r=t1;r=(r-0x2a)&0xffffff;}int t2=X[aty(t1)];x1=t2;}
{bool c=(x1>>16&1);if(c)goto L29618;}
{int t1=X[0x2cc1e];x0=t1;}
{fv=__builtin_add_overflow(a,((i64)x0*16384<<9),&a);fz=fe=a;}
L29618:;{r1=(r1-n1)&0xffffff;}
{r4=(r4-n4)&0xffffff;}
{int t1=lim(a);u32 t2=r0;{u32&r=t2;r=(r+n0)&0xffffff;}X[tox(t2)]=t1;}
SPILL;return;
L297b3:;
{u32 t1=r4;{u32&r=t1;r=(r-0x22)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{bool c=(x0>>17&1)==0;if(c)goto L297b9;}
{fz=fe=a;fv=0;r2=(38)&0xffffff;}
if(fz==0){SPILL;f_29703_2(S);FILL;}
L297b9:;{n1=(8)&0xffffff;}
{n4=(8)&0xffffff;}
{SPILL;f_296e8_2(S);FILL;}
{u32 t1=r1;{u32&r=t1;r=(r-0x1e)&0xffffff;}r0=((int)t1)&0xffffff;}
{u32 t1=r4;{u32&r=t1;r=(r-0x1e)&0xffffff;}r5=((int)t1)&0xffffff;}
{n0=(0)&0xffffff;}
{n1=(8)&0xffffff;}
{int t1=sx(n1);n4=(t1)&0xffffff;}
{y1=3932160;}
goto L295f9;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.r1=r1;S.r4=r4;S.n1=n1;S.n4=n4;S.m1=m1;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;r1=S.r1;r4=S.r4;n1=S.n1;n4=S.n4;m1=S.m1;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_297c4_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;u32 r1=S.r1;u32 r4=S.r4;u32 n1=S.n1;u32 n4=S.n4;u32 m1=S.m1;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L297c4;
L29698:;{a=(i64)(8323072)<<32;}
{{u64 q=((i64)y0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{u32 t1=r4;{u32&r=t1;r=(r-0x2a)&0xffffff;}int t2=X[aty(t1)];x1=t2;}
{int t1=y0;u32 t2=r1;{u32&r=t2;r=(r-0x29)&0xffffff;}X[tox(t2)]=t1;}
{bool c=(x1>>17&1);if(c)goto L296ad;}
{int t1=lim(a);x0=7864320;y0=t1;}
{a=((i64)y0*x0<<9);fv=0;fz=fe=a;x0=524288;}
{r4=(r4-n4)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}

{int t1=lim(a);y0=t1;}
{SPILL;f_21e_2(S);FILL;}
{{i64 s=a;int n=4;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{{i64 s=a;int n=2;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{int t1=y0;X[0x2f0c5]=t1;}
{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r-0x2b)&0xffffff;}X[tox(t2)]=t1;}
{r1=(r1-n1)&0xffffff;}
SPILL;return;
L296ad:;{int t1=lim(a);y0=t1;}
{SPILL;f_21e_2(S);FILL;}
{r4=(r4-n4)&0xffffff;{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}

{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r-0x2b)&0xffffff;}X[tox(t2)]=t1;}
{r1=(r1-n1)&0xffffff;}
SPILL;return;
L296ef:;{r1=(r1+n1)&0xffffff;}
{r4=(r4+n4)&0xffffff;fz=fe=a;fv=0;}
{SPILL;f_29692_2(S);FILL;}
{u32 t1=r4;{u32&r=t1;r=(r-0x2a)&0xffffff;}int t2=X[aty(t1)];y0=t2;}
{int v=y0;fc=v>>18&1;y0=sx(v&~0x40000);}
if(fz==0)goto L296f7;
{int v=y0;fc=v>>18&1;y0=sx(v|0x40000);}
goto L296f7;
L296f7:;{int t1=y0;u32 t2=r4;{u32&r=t2;r=(r-0x2a)&0xffffff;}X[toy(t2)]=t1;}
{u32 t1=r1;{u32&r=t1;r=(r-0x29)&0xffffff;}int t2=X[atx(t1)];y0=t2;}
goto L29698;
L297c4:;
{n1=(8)&0xffffff;}
{n4=(8)&0xffffff;}
goto L296ef;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.y0=y0;S.r4=r4;S.n1=n1;S.n4=n4;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;y0=S.y0;r4=S.r4;n1=S.n1;n4=S.n4;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_297c8_2(State& S){
i64 a=S.a;int x0=S.x0;int y0=S.y0;u32 r4=S.r4;u32 n1=S.n1;u32 n4=S.n4;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L297c8;
L296d0:;{x0=2796202;}
{a=((i64)y0*x0<<9);fv=0;fz=fe=a;}
{r4=(r4+n4)&0xffffff;}
{int t1=lim(a);u32 t2=r4;{u32&r=t2;r=(r-0x27)&0xffffff;}X[toy(t2)]=t1;}
SPILL;return;
L297c8:;{n1=(8)&0xffffff;}
{n4=(8)&0xffffff;}
goto L296d0;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.y1=y1;S.r1=r1;S.r4=r4;S.n1=n1;S.n4=n4;S.m1=m1;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;y1=S.y1;r1=S.r1;r4=S.r4;n1=S.n1;n4=S.n4;m1=S.m1;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_297cb_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int y1=S.y1;u32 r1=S.r1;u32 r4=S.r4;u32 n1=S.n1;u32 n4=S.n4;u32 m1=S.m1;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L297cb;
L29692:;{x0=1;}
{int t1=x0;u32 t2=r1;{u32&r=t2;r=(r-0x28)&0xffffff;}X[tox(t2)]=t1;}
SPILL;return;
L29713:;{r1=(r1+n1)&0xffffff;}
{r4=(r4+n4)&0xffffff;}
{SPILL;f_28e52_2(S);FILL;}
{int t1=lim(a);y1=t1;}
{a=(i64)(1)<<32;}
fc=0;
for(int q=24;q>0;q--){{{int o=a<0;int c=o!=(y1<0);u64 q=((u64)a<<1)|((u64)fc<<8);u64 v=(u64)(i64)y1<<32;fv=((i64)q<0)!=o;a=(i64)(c?q+v:q-v);fc=a>=0;}}}
{int t1=y1;u32 t2=r4;{u32&r=t2;r=(r-0x28)&0xffffff;}X[toy(t2)]=t1;}
{int t1=sx(a>>8);u32 t2=r1;{u32&r=t2;r=(r-0x27)&0xffffff;}X[tox(t2)]=t1;}
{int t1=X[0x2f0c1];b=(i64)(t1)<<32;}
{fz=fe=b;fv=0;x0=1;}
if(fz!=0)goto L29692;
SPILL;return;
L297cb:;
{n1=(8)&0xffffff;}
{n4=(8)&0xffffff;}
goto L29713;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.r1=r1;S.r4=r4;S.n1=n1;S.n4=n4;S.m1=m1;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;r1=S.r1;r4=S.r4;n1=S.n1;n4=S.n4;m1=S.m1;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_297cf_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;u32 r1=S.r1;u32 r4=S.r4;u32 n1=S.n1;u32 n4=S.n4;u32 m1=S.m1;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L297cf;
L29696:;{r1=(r1+n1)&0xffffff;}
{r4=(r4+n4)&0xffffff;}
{a=(i64)(8323072)<<32;}
{{u64 q=((i64)y0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{u32 t1=r4;{u32&r=t1;r=(r-0x2a)&0xffffff;}int t2=X[aty(t1)];x1=t2;}
{int t1=y0;u32 t2=r1;{u32&r=t2;r=(r-0x29)&0xffffff;}X[tox(t2)]=t1;}
{bool c=(x1>>17&1);if(c)goto L296ad;}
{int t1=lim(a);x0=7864320;y0=t1;}
{a=((i64)y0*x0<<9);fv=0;fz=fe=a;x0=524288;}
{r4=(r4-n4)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}

{int t1=lim(a);y0=t1;}
{SPILL;f_21e_2(S);FILL;}
{{i64 s=a;int n=4;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{{i64 s=a;int n=2;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{int t1=y0;X[0x2f0c5]=t1;}
{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r-0x2b)&0xffffff;}X[tox(t2)]=t1;}
{r1=(r1-n1)&0xffffff;}
SPILL;return;
L296ad:;{int t1=lim(a);y0=t1;}
{SPILL;f_21e_2(S);FILL;}
{r4=(r4-n4)&0xffffff;{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}

{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r-0x2b)&0xffffff;}X[tox(t2)]=t1;}
{r1=(r1-n1)&0xffffff;}
SPILL;return;
L297cf:;{n1=(16)&0xffffff;}
{n4=(16)&0xffffff;}
goto L29696;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.y0=y0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.n1=n1;S.n4=n4;S.n5=n5;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;y0=S.y0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;n1=S.n1;n4=S.n4;n5=S.n5;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_297d3_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int y0=S.y0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 n1=S.n1;u32 n4=S.n4;u32 n5=S.n5;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L297d3;
L128:;SPILL;return;
L296b4:;
{a=((i64)y0<<32);x0=393216;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x0=262144;}
if((fz<0)==fv)goto L296c3;
{b=(i64)(183408)<<32;}
{fv=__builtin_add_overflow(b,((i64)y0*128<<9),&b);fz=fe=b;}

{int t1=lim(b);r2=(t1)&0xffffff;}

{r1=(r1+n1)&0xffffff;}
{r4=(r4+n4)&0xffffff;}
{int t1=X[aty(r2)];x0=t1;}
{int t1=x0;u32 t2=r1;{u32&r=t2;r=(r-0x2a)&0xffffff;}X[tox(t2)]=t1;}
SPILL;return;
L296c3:;{r1=(r1+n1)&0xffffff;}
{r4=(r4+n4)&0xffffff;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=4194304;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x0=-65536;}
if((fz!=0&&(fz<0)==fv))goto L128;
{u32 t1=r4;{u32&r=t1;r=(r-0x2a)&0xffffff;}int t2=X[aty(t1)];b=(i64)(t2)<<32;}
{int t1=lim(a);set1(b,(int)(b>>32)&(x0));fz=sx(b>>32);fv=0;y0=t1;}
{fv=__builtin_add_overflow(b,((i64)y0*128<<9),&b);fz=fe=b;}
{x0=169399;}
{int t1=lim(b);u32 t2=r4;{u32&r=t2;r=(r-0x2a)&0xffffff;}X[toy(t2)]=t1;}
{int t1=x0;u32 t2=r1;{u32&r=t2;r=(r-0x2a)&0xffffff;}X[tox(t2)]=t1;}
SPILL;return;
L297d3:;
{b=0;fz=fe=0;fv=0;r5=(42)&0xffffff;}
{n5=(45)&0xffffff;}
{int t1=X[0x2cc1a];a=(i64)(t1)<<32;}
for(int q=lim(a)&0xffffff;q>0;q--){{int t1=lim(b);u32 t2=r5;r5=(r5+n5)&0xffffff;X[toy(t2)]=t1;}}
{n1=(16)&0xffffff;}
{n4=(16)&0xffffff;}
goto L296b4;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.r1=r1;S.r4=r4;S.n1=n1;S.n4=n4;S.m1=m1;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;r1=S.r1;r4=S.r4;n1=S.n1;n4=S.n4;m1=S.m1;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_297de_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;u32 r1=S.r1;u32 r4=S.r4;u32 n1=S.n1;u32 n4=S.n4;u32 m1=S.m1;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L297de;
L29698:;{a=(i64)(8323072)<<32;}
{{u64 q=((i64)y0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{u32 t1=r4;{u32&r=t1;r=(r-0x2a)&0xffffff;}int t2=X[aty(t1)];x1=t2;}
{int t1=y0;u32 t2=r1;{u32&r=t2;r=(r-0x29)&0xffffff;}X[tox(t2)]=t1;}
{bool c=(x1>>17&1);if(c)goto L296ad;}
{int t1=lim(a);x0=7864320;y0=t1;}
{a=((i64)y0*x0<<9);fv=0;fz=fe=a;x0=524288;}
{r4=(r4-n4)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}

{int t1=lim(a);y0=t1;}
{SPILL;f_21e_2(S);FILL;}
{{i64 s=a;int n=4;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{{i64 s=a;int n=2;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{int t1=y0;X[0x2f0c5]=t1;}
{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r-0x2b)&0xffffff;}X[tox(t2)]=t1;}
{r1=(r1-n1)&0xffffff;}
SPILL;return;
L296ad:;{int t1=lim(a);y0=t1;}
{SPILL;f_21e_2(S);FILL;}
{r4=(r4-n4)&0xffffff;{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}

{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r-0x2b)&0xffffff;}X[tox(t2)]=t1;}
{r1=(r1-n1)&0xffffff;}
SPILL;return;
L296ef:;{r1=(r1+n1)&0xffffff;}
{r4=(r4+n4)&0xffffff;fz=fe=a;fv=0;}
{SPILL;f_29692_2(S);FILL;}
{u32 t1=r4;{u32&r=t1;r=(r-0x2a)&0xffffff;}int t2=X[aty(t1)];y0=t2;}
{int v=y0;fc=v>>18&1;y0=sx(v&~0x40000);}
if(fz==0)goto L296f7;
{int v=y0;fc=v>>18&1;y0=sx(v|0x40000);}
goto L296f7;
L296f7:;{int t1=y0;u32 t2=r4;{u32&r=t2;r=(r-0x2a)&0xffffff;}X[toy(t2)]=t1;}
{u32 t1=r1;{u32&r=t1;r=(r-0x29)&0xffffff;}int t2=X[atx(t1)];y0=t2;}
goto L29698;
L297de:;
{n1=(16)&0xffffff;}
{n4=(16)&0xffffff;}
goto L296ef;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.y0=y0;S.r4=r4;S.n1=n1;S.n4=n4;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;y0=S.y0;r4=S.r4;n1=S.n1;n4=S.n4;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_297e3_2(State& S){
i64 a=S.a;int x0=S.x0;int y0=S.y0;u32 r4=S.r4;u32 n1=S.n1;u32 n4=S.n4;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L297e3;
L296d0:;{x0=2796202;}
{a=((i64)y0*x0<<9);fv=0;fz=fe=a;}
{r4=(r4+n4)&0xffffff;}
{int t1=lim(a);u32 t2=r4;{u32&r=t2;r=(r-0x27)&0xffffff;}X[toy(t2)]=t1;}
SPILL;return;
L297e3:;{n1=(16)&0xffffff;}
{n4=(16)&0xffffff;}
goto L296d0;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.y1=y1;S.r1=r1;S.r4=r4;S.n1=n1;S.n4=n4;S.m1=m1;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;y1=S.y1;r1=S.r1;r4=S.r4;n1=S.n1;n4=S.n4;m1=S.m1;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_297e7_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int y1=S.y1;u32 r1=S.r1;u32 r4=S.r4;u32 n1=S.n1;u32 n4=S.n4;u32 m1=S.m1;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L297e7;
L29692:;{x0=1;}
{int t1=x0;u32 t2=r1;{u32&r=t2;r=(r-0x28)&0xffffff;}X[tox(t2)]=t1;}
SPILL;return;
L29713:;{r1=(r1+n1)&0xffffff;}
{r4=(r4+n4)&0xffffff;}
{SPILL;f_28e52_2(S);FILL;}
{int t1=lim(a);y1=t1;}
{a=(i64)(1)<<32;}
fc=0;
for(int q=24;q>0;q--){{{int o=a<0;int c=o!=(y1<0);u64 q=((u64)a<<1)|((u64)fc<<8);u64 v=(u64)(i64)y1<<32;fv=((i64)q<0)!=o;a=(i64)(c?q+v:q-v);fc=a>=0;}}}
{int t1=y1;u32 t2=r4;{u32&r=t2;r=(r-0x28)&0xffffff;}X[toy(t2)]=t1;}
{int t1=sx(a>>8);u32 t2=r1;{u32&r=t2;r=(r-0x27)&0xffffff;}X[tox(t2)]=t1;}
{int t1=X[0x2f0c1];b=(i64)(t1)<<32;}
{fz=fe=b;fv=0;x0=1;}
if(fz!=0)goto L29692;
SPILL;return;
L297e7:;
{n1=(16)&0xffffff;}
{n4=(16)&0xffffff;}
goto L29713;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.r1=r1;S.m1=m1;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;r1=S.r1;m1=S.m1;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_297eb_2(State& S){
i64 a=S.a;u32 r1=S.r1;u32 m1=S.m1;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;

{SPILL;f_214_2(S);FILL;}
{{i64 s=a;int n=2;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}

{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r-0x2c)&0xffffff;}X[tox(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.n6=n6;S.m0=m0;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;n6=S.n6;m0=S.m0;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_29804_1(State& S){
i64 a=S.a;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 n6=S.n6;u32 m0=S.m0;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L29804;
L128:;SPILL;return;
L29804:;{int t1=X[0x2ccaa];a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;}
if(fz==0)goto L128;
{int t1=sx(r1);X[0x8e2]=t1;}
{int t1=sx(m0);m6=(t1)&0xffffff;}
{r1=(180384)&0xffffff;}
{r0=(240640)&0xffffff;}
{r2=(183466)&0xffffff;}
{r3=(183469)&0xffffff;}
{SPILL;f_2a83c(S);FILL;}
{r1=(180390)&0xffffff;}
{r0=(240768)&0xffffff;}
{r2=(183466)&0xffffff;}
{r3=(183470)&0xffffff;}
{SPILL;f_2a83c(S);FILL;}
{m6=(127)&0xffffff;}
{n6=(2)&0xffffff;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.r0=r0;S.r1=r1;S.r2=r2;S.r5=r5;S.r6=r6;S.n2=n2;S.m0=m0;S.m1=m1;S.m2=m2;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;r0=S.r0;r1=S.r1;r2=S.r2;r5=S.r5;r6=S.r6;n2=S.n2;m0=S.m0;m1=S.m1;m2=S.m2;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_29822_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r5=S.r5;u32 r6=S.r6;u32 n2=S.n2;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc2983e=0;
{u32 t1=r1;{u32&r=t1;r=(r-0x12)&0xffffff;}int t2=X[atx(t1)];r2=(t2)&0xffffff;}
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
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.r6=r6;S.n0=n0;S.n2=n2;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;r6=S.r6;n0=S.n0;n2=S.n2;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_29845_1(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 r6=S.r6;u32 n0=S.n0;u32 n2=S.n2;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc29880=0;int lc29172=0;int lc29181=0;int lc29213=0;int lc2923b=0;int lc28594=0;int lc2aeb2=0;
goto L29845;
L128:;SPILL;return;
L28490:;{int t1=X[0x2caef];a=(i64)(t1)<<32;}
{int t1=X[0x2caf0];b=(i64)(t1)<<32;}
{u32 t1=r0;{u32&r=t1;r=(r+0x6)&0xffffff;}int t2=X[atx(t1)];x1=t2;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=65536;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x1=0;}
{int t1=x1;u32 t2=r0;{u32&r=t2;r=(r+0x6)&0xffffff;}X[tox(t2)]=t1;}
{int t1=lim(a);X[0x2caef]=t1;}
{int t1=lim(b);X[0x2caf0]=t1;}
goto L2853f;
L28530:;{int t1=X[0x2caee];a=(i64)(t1)<<32;}
{{u64 q=((i64)y1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}

{int t1=lim(a);X[0x2caee]=t1;}
goto L2853f;
L2853f:;{int t1=X[0x2f054];b=(i64)(t1)<<32;}
{{u64 q=((i64)6291456<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz<0)!=fv)goto L28549;
{int t1=X[0x2caf4];b=(i64)(t1)<<32;}
{{u64 q=((i64)183055<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if(fz==0)goto L128;
L28549:;{int t1=sx(r4);X[0xd]=t1;}
{int t1=sx(r5);Y[0xd]=t1;}
{int t1=X[0x2caef];a=(i64)(t1)<<32;}
{int t1=X[0x2ed2b];b=(i64)(t1)<<32;}
{x0=510;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;x0=170;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{{i64 s=b;int n=9;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
if((fz<0)==fv){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
{int t1=X[0x2caee];y1=t1;}
{int t1=X[0x2caf0];{u64 q=((i64)y1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t1)<<32;}
{x0=1867776;}
{int t1=lim(a);y0=t1;}
{x1=3342336;}
{a=((i64)x1*y0<<9);fv=0;fz=fe=a;}
{{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz!=0&&(fz<0)==fv))goto L285df;
{x0=1044480;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;r4=(183055)&0xffffff;}
if((fz!=0&&(fz<0)==fv))goto L28585;
{{u64 q=b;fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)!=fv){a=b;}
{x0=978944;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;r4=(183052)&0xffffff;}
if((fz!=0&&(fz<0)==fv))goto L28585;
{x0=782336;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;r4=(183049)&0xffffff;}
if((fz!=0&&(fz<0)==fv))goto L28585;
{x0=585728;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;r4=(183046)&0xffffff;}
if((fz!=0&&(fz<0)==fv))goto L28585;
{x0=376832;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;r4=(183043)&0xffffff;}
if((fz!=0&&(fz<0)==fv))goto L28585;
{x0=294912;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;r4=(183037)&0xffffff;}
if((fz!=0&&(fz<0)==fv))goto L28585;
{r4=(183034)&0xffffff;}
goto L28585;
L28585:;{int t1=X[0x2ed2b];b=(i64)(t1)<<32;}
{int t1=X[0x2caf4];fz=fe=b;fv=0;x0=t1;}
if((fz==0||(fz<0)!=fv))goto L2858d;
{int t1=sx(r4);a=(i64)(t1)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz==0||(fz<0)!=fv))goto L285a1;
L2858d:;{x0=0;}
{int t1=x0;X[0x2caf5]=t1;}
{r5=(183031)&0xffffff;}
{int t1=sx(r4);X[0x2caf4]=t1;}
lc28594=3;if(!lc28594)goto L285a1;
L28596:;{u32 t1=r5;int t2=X[atx(t1)];r5=(r5+1)&0xffffff;r2=(t2)&0xffffff;}


{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+1)&0xffffff;y0=t2;}
{int t1=y0;u32 t2=r2;r2=(r2+1)&0xffffff;a=((i64)y0<<32);X[toy(t2)]=t1;}
{int t1=X[atx(r2)];r2=(t1)&0xffffff;}



{S.ret=0x285a0;SPILL;S.call(r2,1);if(S.skip){S.skip=0;return;}FILL;}
 E28594:if(--lc28594>0)goto L28596;
L285a1:;{int t1=X[0xd];r4=(t1)&0xffffff;}
{int t1=Y[0xd];r5=(t1)&0xffffff;}
SPILL;return;
L285df:;{int t1=X[0x2f054];a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;}
if(fz!=0)goto L128;
{x0=0;}
{int t1=x0;X[0x2caf5]=t1;}
goto L2920a;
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
L2920a:;{int t1=sx(r1);X[0x2]=t1;}
{int t1=sx(r4);Y[0x2]=t1;}
{r2=(22)&0xffffff;}
{n2=(45)&0xffffff;}
{y1=131072;}
{x1=-196608;}
{b=(i64)(8323072)<<32;}
{int t1=X[0x2cc1a];a=(i64)(t1)<<32;}
lc29213=lim(a)&0xffffff;if(!lc29213)goto L2922f;
L29215:;{u32 t1=r2;{u32&r=t1;r=(r+0x3)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz==0||(fz<0)!=fv))goto L2922e;
{{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)==fv)goto L2922e;
{u32 t1=r2;{u32&r=t1;r=(r+0x7)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{{u64 q=b;fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x0=1048576;}
if((fz!=0&&(fz<0)==fv))goto L2922e;
{int t1=lim(a);{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;y0=t1;}
if((fz!=0&&(fz<0)==fv))goto L2922e;
{u32 t1=r2;{u32&r=t1;r=(r+0x1)&0xffffff;}int t2=X[atx(t1)];r1=(t2)&0xffffff;}
{int t1=sx(r1);a=(i64)(t1)<<32;}
{{u64 q=((i64)-56<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{u32 t1=r2;{u32&r=t1;r=(r+0x8)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0)goto L2922e;
{u32 t1=r1;{u32&r=t1;r=(r-0x36)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{fz=fe=a;fv=0;}
if((fz!=0&&(fz<0)==fv))goto L2922e;
{int t1=sx(r2);b=((i64)y0<<32);r0=(t1)&0xffffff;}
L2922e:;{r2=(r2+n2)&0xffffff;} E29213:if(--lc29213>0)goto L29215;
L2922f:;{x0=8323072;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if(fz!=0)goto L29250;
{r2=(22)&0xffffff;}
{x0=8323072;}
{x1=8323072;}
{y1=-196608;}
{y0=196608;}
{n2=(45)&0xffffff;}
{int t1=sx(r2);r0=(t1)&0xffffff;}
{int t1=X[0x2cc1a];a=(i64)(t1)<<32;}
lc2923b=lim(a)&0xffffff;if(!lc2923b)goto L2924d;
L2923d:;{u32 t1=r2;{u32&r=t1;r=(r+0x3)&0xffffff;}int t2=X[aty(t1)];b=(i64)(t2)<<32;}
{{u64 q=((i64)196608<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if(fz==0)goto L2924c;
{u32 t1=r2;{u32&r=t1;r=(r+0x2)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)y1<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz==0||(fz<0)!=fv))goto L2924c;
{int v=sx(a>>32);fc=v>>0&1;}
if(fc){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r2;{u32&r=t1;r=(r+0x2)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)x1<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if(fz==0){SPILL;f_28fe4(S);FILL;}
if((fz<0)!=fv){SPILL;f_28fe9(S);FILL;}
L2924c:;{r2=(r2+n2)&0xffffff;} E2923b:if(--lc2923b>0)goto L2923d;
L2924d:;{b=((i64)x1<<32);x0=8323072;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if(fz==0)goto L128;
L29250:;{SPILL;f_28704(S);FILL;}
{u32 t1=r0;{u32&r=t1;r=(r+0x1)&0xffffff;}int t2=X[aty(t1)];r1=(t2)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x3)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{x0=-65536;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)==fv){SPILL;f_2834e(S);FILL;}
{x0=-196608;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x3)&0xffffff;}X[toy(t2)]=t1;}
{y0=2290;}
{int t1=y0;u32 t2=r0;{u32&r=t2;r=(r+0x8)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r0;{u32&r=t1;r=(r+0x5)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{fz=fe=a;fv=0;x0=0;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x5)&0xffffff;}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x5)&0xffffff;}X[toy(t2)]=t1;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x2)&0xffffff;}X[toy(t2)]=t1;}
{int t1=lim(a);r5=(t1)&0xffffff;}
if(fz==0)goto L29268;
{int t1=x0;u32 t2=r5;{u32&r=t2;r=(r+0x5)&0xffffff;}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r5;{u32&r=t2;r=(r+0x5)&0xffffff;}X[toy(t2)]=t1;}
L29268:;goto L2930b;
L2930b:;{u32 t1=r1;{u32&r=t1;r=(r-0x3d)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{y1=65536;}
{{u64 q=((i64)y1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}

{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r-0x3d)&0xffffff;}X[tox(t2)]=t1;}
L29310:;if((fz<0)!=fv)goto L29310;
if(fz==0){SPILL;f_29d61(S);FILL;}
{int t1=X[0x2];r1=(t1)&0xffffff;}
{int t1=Y[0x2];r4=(t1)&0xffffff;}
goto L28490;
L29845:;{u32 t1=r1;{u32&r=t1;r=(r-0x13)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{fz=fe=a;fv=0;}
if(fz==0)goto L128;
{u32 t1=r4;{u32&r=t1;r=(r-0x3f)&0xffffff;}int t2=X[aty(t1)];b=(i64)(t2)<<32;}
{int t1=X[0x2c9be];fz=fe=b;fv=0;b=(i64)(t1)<<32;}
if(fz==0)goto L128;
{int t1=sx(r1);fz=fe=b;fv=0;b=(i64)(t1)<<32;}
if(fz==0)goto L29851;
{{u64 q=((i64)2111<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if(fz!=0)goto L128;
L29851:;{x0=196608;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x0=131072;}
if(fz==0)goto L2985a;
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0)goto L128;
{u32 t1=r1;{u32&r=t1;r=(r-0x3d)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{int t1=lim(a);fz=fe=b;fv=0;y0=t1;}
if(fz==0)goto L2988f;
SPILL;return;
L2985a:;{int t1=sx(r1);u32 t2=r1;{u32&r=t2;r=(r-0x40)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r1;{u32&r=t1;r=(r+0x4)&0xffffff;}int t2=X[atx(t1)];x1=t2;}
{u32 t1=r1;{u32&r=t1;r=(r-0xe)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{a=((i64)x1*x0<<9);fv=0;fz=fe=a;x0=4194304;}
{u32 t1=r4;{u32&r=t1;r=(r-0x9)&0xffffff;}int t2=X[aty(t1)];b=(i64)(t2)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz<0)!=fv){b=((i64)x0<<32);}
{int t1=lim(a);y0=t1;}
{int t1=lim(b);x0=t1;}
{a=((i64)y0*x0<<9);fv=0;fz=fe=a;}
{{i64 s=a;int n=2;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{{i64 s=a;int n=2;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{u32 t1=r1;{u32&r=t1;r=(r-0x12)&0xffffff;}int t2=X[atx(t1)];r2=(t2)&0xffffff;}
{int v=sx(r2);fc=v>>20&1;r2=(sx(v&~0x100000))&0xffffff;}
if(!fc)goto L29872;
{int t1=sx(r1);X[0x8e2]=t1;}
{int t1=sx(r1);Y[0x8e2]=t1;}
L29872:;{int v=sx(r2);fc=v>>21&1;r2=(sx(v&~0x200000))&0xffffff;}
if(!fc)goto L29878;
{int t1=sx(r1);X[0x8e3]=t1;}
{int t1=sx(r1);Y[0x8e3]=t1;}
L29878:;{n2=(128)&0xffffff;}
{int v=sx(r2);fc=v>>22&1;r2=(sx(v&~0x400000))&0xffffff;}
{int t1=lim(a);y1=t1;}
{r6=(2944)&0xffffff;}
{int t1=sx(r6);r0=(t1)&0xffffff;}
{u32 t1=r2;{u32&r=t1;r=(r+n2)&0xffffff;}r5=((int)t1)&0xffffff;}
if(!fc){r5=r2;}
lc29880=128;if(!lc29880)goto L29887;
L29882:;{u32 t1=r2;int t2=X[atx(t1)];r2=(r2+1)&0xffffff;x0=t2;}
{u32 t1=r5;int t2=X[atx(t1)];r5=(r5+1)&0xffffff;a=((i64)x0*y1<<9);fv=0;fz=fe=a;y0=t2;}
{b=((i64)y1*y0<<9);fv=0;fz=fe=b;}

{int t1=lim(a);u32 t2=r0;int t3=lim(b);u32 t4=r6;r0=(r0+1)&0xffffff;r6=modu(r6,sx(1),0x7f);X[tox(t2)]=t1;X[toy(t4)]=t3;} E29880:if(--lc29880>0)goto L29882;
L29887:;SPILL;return;
L2988f:;{x0=196608;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz!=0&&(fz<0)==fv)){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=sx(r1);u32 t2=r1;{u32&r=t2;r=(r-0x40)&0xffffff;}X[tox(t2)]=t1;}
{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r-0x13)&0xffffff;}X[tox(t2)]=t1;}
{SPILL;f_291b9_1(S);FILL;}
{u32 t1=r1;{u32&r=t1;r=(r-0x13)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{u32 t1=r1;{u32&r=t1;r=(r-0x12)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{x0=131072;}
{int v=sx(b>>32);fc=v>>22&1;}
if(!fc){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{int t1=lim(b);u32 t2=r4;{u32&r=t2;r=(r-0x12)&0xffffff;}X[toy(t2)]=t1;}
{b=(i64)(8388607)<<32;}
if(fz!=0){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r4;{u32&r=t1;r=(r-0x3f)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{int t1=lim(b);u32 t2=r4;{u32&r=t2;r=(r-0x13)&0xffffff;}X[toy(t2)]=t1;}
if(fz!=0)goto L128;
{fz=fe=a;fv=0;y0=8323072;}
{a=((i64)y0<<32);y1=2359296;}
{int t1=sx(r1);X[0x2]=t1;}
{int t1=sx(r4);Y[0x2]=t1;}
if(fz!=0)goto L28fed;
{int t1=X[0x2];r1=(t1)&0xffffff;}
{int t1=Y[0x2];r4=(t1)&0xffffff;}
{SPILL;f_2b02f_1(S);FILL;}
goto L2ae95;
L2ae95:;{u32 t1=r4;{u32&r=t1;r=(r+0x49)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{fz=fe=a;fv=0;}
if(fz==0)goto L128;
{u32 t1=r1;{u32&r=t1;r=(r+0x46)&0xffffff;}int t2=X[atx(t1)];r0=(t2)&0xffffff;}
{int t1=sx(r0);b=(i64)(t1)<<32;}
{fz=fe=b;fv=0;}
if(fz==0)goto L2aead;
{u32 t1=r1;{u32&r=t1;r=(r+0x4a)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r+0x4a)&0xffffff;}X[toy(t2)]=t1;}
{u32 t1=r0;{u32&r=t1;r=(r+0x1)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{fz=fe=a;fv=0;}
if(fz!=0)goto L128;
{int t1=sx(r1);u32 t2=r0;{u32&r=t2;r=(r+0x1)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r4;{u32&r=t1;r=(r+0x46)&0xffffff;}int t2=X[aty(t1)];y0=t2;}
{SPILL;f_2aef5_1(S);FILL;}
{int t1=y0;y1=t1;}
goto L28530;
L2aead:;{r2=(187694)&0xffffff;}
{n2=(15)&0xffffff;}
{b=(i64)(8323072)<<32;}
{int t1=sx(r2);r0=(t1)&0xffffff;}
lc2aeb2=16;if(!lc2aeb2)goto L2aebb;
L2aeb4:;{u32 t1=r2;{u32&r=t1;r=(r+0x1)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{fz=fe=a;fv=0;}
if(fz!=0)goto L2aeba;
{u32 t1=r2;{u32&r=t1;r=(r+0x2)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz!=0&&(fz<0)==fv)){b=((i64)x0<<32);r0=r2;}
L2aeba:;{r2=(r2+n2)&0xffffff;} E2aeb2:if(--lc2aeb2>0)goto L2aeb4;
L2aebb:;{x0=8323072;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if(fz==0)goto L128;
{u32 t1=r0;{u32&r=t1;r=(r+0x0)&0xffffff;}int t2=X[atx(t1)];r2=(t2)&0xffffff;}
{int t1=sx(r0);u32 t2=r1;{u32&r=t2;r=(r+0x46)&0xffffff;}X[tox(t2)]=t1;}
{int t1=sx(r1);u32 t2=r0;{u32&r=t2;r=(r+0x0)&0xffffff;}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x1)&0xffffff;}X[tox(t2)]=t1;}
{int t1=X[0x2cc19];x0=t1;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x2)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r1;{u32&r=t1;r=(r+0x4a)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r+0x4a)&0xffffff;}X[toy(t2)]=t1;}
{x0=0;}
{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r+0x46)&0xffffff;}X[tox(t2)]=t1;}
{a=0;fz=fe=0;fv=0;}
{u32 t1=r0;{u32&r=t1;r=(r+0x3)&0xffffff;}int t2=X[atx(t1)];r5=(t2)&0xffffff;}
for(int q=48;q>0;q--){{int t1=lim(a);u32 t2=r5;r5=(r5+1)&0xffffff;X[tox(t2)]=t1;}}
{u32 t1=r4;{u32&r=t1;r=(r+0x46)&0xffffff;}int t2=X[aty(t1)];y0=t2;}
{SPILL;f_2aef5_1(S);FILL;}
{int t1=y0;y1=t1;}
goto L28530;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.r6=r6;S.n0=n0;S.n2=n2;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;r6=S.r6;n0=S.n0;n2=S.n2;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_29845_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 r6=S.r6;u32 n0=S.n0;u32 n2=S.n2;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc29880=0;int lc29172=0;int lc29181=0;int lc29213=0;int lc2923b=0;int lc28594=0;int lc2aeb2=0;
goto L29845;
L128:;SPILL;return;
L28490:;{int t1=X[0x2caef];a=(i64)(t1)<<32;}
{int t1=X[0x2caf0];b=(i64)(t1)<<32;}
{u32 t1=r0;{u32&r=t1;r=(r+0x6)&0xffffff;}int t2=X[atx(t1)];x1=t2;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=65536;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x1=0;}
{int t1=x1;u32 t2=r0;{u32&r=t2;r=(r+0x6)&0xffffff;}X[tox(t2)]=t1;}
{int t1=lim(a);X[0x2caef]=t1;}
{int t1=lim(b);X[0x2caf0]=t1;}
goto L2853f;
L28530:;{int t1=X[0x2caee];a=(i64)(t1)<<32;}
{{u64 q=((i64)y1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}

{int t1=lim(a);X[0x2caee]=t1;}
goto L2853f;
L2853f:;{int t1=X[0x2f054];b=(i64)(t1)<<32;}
{{u64 q=((i64)6291456<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz<0)!=fv)goto L28549;
{int t1=X[0x2caf4];b=(i64)(t1)<<32;}
{{u64 q=((i64)183055<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if(fz==0)goto L128;
L28549:;{int t1=sx(r4);X[0xd]=t1;}
{int t1=sx(r5);Y[0xd]=t1;}
{int t1=X[0x2caef];a=(i64)(t1)<<32;}
{int t1=X[0x2ed2b];b=(i64)(t1)<<32;}
{x0=510;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;x0=170;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{{i64 s=b;int n=9;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
if((fz<0)==fv){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
{int t1=X[0x2caee];y1=t1;}
{int t1=X[0x2caf0];{u64 q=((i64)y1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t1)<<32;}
{x0=1867776;}
{int t1=lim(a);y0=t1;}
{x1=3342336;}
{a=((i64)x1*y0<<9);fv=0;fz=fe=a;}
{{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz!=0&&(fz<0)==fv))goto L285df;
{x0=1044480;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;r4=(183055)&0xffffff;}
if((fz!=0&&(fz<0)==fv))goto L28585;
{{u64 q=b;fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)!=fv){a=b;}
{x0=978944;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;r4=(183052)&0xffffff;}
if((fz!=0&&(fz<0)==fv))goto L28585;
{x0=782336;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;r4=(183049)&0xffffff;}
if((fz!=0&&(fz<0)==fv))goto L28585;
{x0=585728;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;r4=(183046)&0xffffff;}
if((fz!=0&&(fz<0)==fv))goto L28585;
{x0=376832;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;r4=(183043)&0xffffff;}
if((fz!=0&&(fz<0)==fv))goto L28585;
{x0=294912;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;r4=(183037)&0xffffff;}
if((fz!=0&&(fz<0)==fv))goto L28585;
{r4=(183034)&0xffffff;}
goto L28585;
L28585:;{int t1=X[0x2ed2b];b=(i64)(t1)<<32;}
{int t1=X[0x2caf4];fz=fe=b;fv=0;x0=t1;}
if((fz==0||(fz<0)!=fv))goto L2858d;
{int t1=sx(r4);a=(i64)(t1)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz==0||(fz<0)!=fv))goto L285a1;
L2858d:;{x0=0;}
{int t1=x0;X[0x2caf5]=t1;}
{r5=(183031)&0xffffff;}
{int t1=sx(r4);X[0x2caf4]=t1;}
lc28594=3;if(!lc28594)goto L285a1;
L28596:;{u32 t1=r5;int t2=X[atx(t1)];r5=(r5+1)&0xffffff;r2=(t2)&0xffffff;}


{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+1)&0xffffff;y0=t2;}
{int t1=y0;u32 t2=r2;r2=(r2+1)&0xffffff;a=((i64)y0<<32);X[toy(t2)]=t1;}
{int t1=X[atx(r2)];r2=(t1)&0xffffff;}



{S.ret=0x285a0;SPILL;S.call(r2,2);if(S.skip){S.skip=0;return;}FILL;}
 E28594:if(--lc28594>0)goto L28596;
L285a1:;{int t1=X[0xd];r4=(t1)&0xffffff;}
{int t1=Y[0xd];r5=(t1)&0xffffff;}
SPILL;return;
L285df:;{int t1=X[0x2f054];a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;}
if(fz!=0)goto L128;
{x0=0;}
{int t1=x0;X[0x2caf5]=t1;}
goto L2920a;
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
L2920a:;{int t1=sx(r1);X[0x2]=t1;}
{int t1=sx(r4);Y[0x2]=t1;}
{r2=(22)&0xffffff;}
{n2=(45)&0xffffff;}
{y1=131072;}
{x1=-196608;}
{b=(i64)(8323072)<<32;}
{int t1=X[0x2cc1a];a=(i64)(t1)<<32;}
lc29213=lim(a)&0xffffff;if(!lc29213)goto L2922f;
L29215:;{u32 t1=r2;{u32&r=t1;r=(r+0x3)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz==0||(fz<0)!=fv))goto L2922e;
{{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)==fv)goto L2922e;
{u32 t1=r2;{u32&r=t1;r=(r+0x7)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{{u64 q=b;fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x0=1048576;}
if((fz!=0&&(fz<0)==fv))goto L2922e;
{int t1=lim(a);{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;y0=t1;}
if((fz!=0&&(fz<0)==fv))goto L2922e;
{u32 t1=r2;{u32&r=t1;r=(r+0x1)&0xffffff;}int t2=X[atx(t1)];r1=(t2)&0xffffff;}
{int t1=sx(r1);a=(i64)(t1)<<32;}
{{u64 q=((i64)-56<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{u32 t1=r2;{u32&r=t1;r=(r+0x8)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0)goto L2922e;
{u32 t1=r1;{u32&r=t1;r=(r-0x36)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{fz=fe=a;fv=0;}
if((fz!=0&&(fz<0)==fv))goto L2922e;
{int t1=sx(r2);b=((i64)y0<<32);r0=(t1)&0xffffff;}
L2922e:;{r2=(r2+n2)&0xffffff;} E29213:if(--lc29213>0)goto L29215;
L2922f:;{x0=8323072;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if(fz!=0)goto L29250;
{r2=(22)&0xffffff;}
{x0=8323072;}
{x1=8323072;}
{y1=-196608;}
{y0=196608;}
{n2=(45)&0xffffff;}
{int t1=sx(r2);r0=(t1)&0xffffff;}
{int t1=X[0x2cc1a];a=(i64)(t1)<<32;}
lc2923b=lim(a)&0xffffff;if(!lc2923b)goto L2924d;
L2923d:;{u32 t1=r2;{u32&r=t1;r=(r+0x3)&0xffffff;}int t2=X[aty(t1)];b=(i64)(t2)<<32;}
{{u64 q=((i64)196608<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if(fz==0)goto L2924c;
{u32 t1=r2;{u32&r=t1;r=(r+0x2)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)y1<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz==0||(fz<0)!=fv))goto L2924c;
{int v=sx(a>>32);fc=v>>0&1;}
if(fc){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r2;{u32&r=t1;r=(r+0x2)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)x1<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if(fz==0){SPILL;f_28fe4(S);FILL;}
if((fz<0)!=fv){SPILL;f_28fe9(S);FILL;}
L2924c:;{r2=(r2+n2)&0xffffff;} E2923b:if(--lc2923b>0)goto L2923d;
L2924d:;{b=((i64)x1<<32);x0=8323072;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if(fz==0)goto L128;
L29250:;{SPILL;f_28704(S);FILL;}
{u32 t1=r0;{u32&r=t1;r=(r+0x1)&0xffffff;}int t2=X[aty(t1)];r1=(t2)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x3)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{x0=-65536;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)==fv){SPILL;f_2834e(S);FILL;}
{x0=-196608;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x3)&0xffffff;}X[toy(t2)]=t1;}
{y0=2290;}
{int t1=y0;u32 t2=r0;{u32&r=t2;r=(r+0x8)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r0;{u32&r=t1;r=(r+0x5)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{fz=fe=a;fv=0;x0=0;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x5)&0xffffff;}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x5)&0xffffff;}X[toy(t2)]=t1;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x2)&0xffffff;}X[toy(t2)]=t1;}
{int t1=lim(a);r5=(t1)&0xffffff;}
if(fz==0)goto L29268;
{int t1=x0;u32 t2=r5;{u32&r=t2;r=(r+0x5)&0xffffff;}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r5;{u32&r=t2;r=(r+0x5)&0xffffff;}X[toy(t2)]=t1;}
L29268:;goto L2930b;
L2930b:;{u32 t1=r1;{u32&r=t1;r=(r-0x3d)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{y1=65536;}
{{u64 q=((i64)y1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}

{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r-0x3d)&0xffffff;}X[tox(t2)]=t1;}
L29310:;if((fz<0)!=fv)goto L29310;
if(fz==0){SPILL;f_29d61(S);FILL;}
{int t1=X[0x2];r1=(t1)&0xffffff;}
{int t1=Y[0x2];r4=(t1)&0xffffff;}
goto L28490;
L29845:;{u32 t1=r1;{u32&r=t1;r=(r-0x13)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{fz=fe=a;fv=0;}
if(fz==0)goto L128;
{u32 t1=r4;{u32&r=t1;r=(r-0x3f)&0xffffff;}int t2=X[aty(t1)];b=(i64)(t2)<<32;}
{int t1=X[0x2c9be];fz=fe=b;fv=0;b=(i64)(t1)<<32;}
if(fz==0)goto L128;
{int t1=sx(r1);fz=fe=b;fv=0;b=(i64)(t1)<<32;}
if(fz==0)goto L29851;
{{u64 q=((i64)2111<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if(fz!=0)goto L128;
L29851:;{x0=196608;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x0=131072;}
if(fz==0)goto L2985a;
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0)goto L128;
{u32 t1=r1;{u32&r=t1;r=(r-0x3d)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{int t1=lim(a);fz=fe=b;fv=0;y0=t1;}
if(fz==0)goto L2988f;
SPILL;return;
L2985a:;{int t1=sx(r1);u32 t2=r1;{u32&r=t2;r=(r-0x40)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r1;{u32&r=t1;r=(r+0x4)&0xffffff;}int t2=X[atx(t1)];x1=t2;}
{u32 t1=r1;{u32&r=t1;r=(r-0xe)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{a=((i64)x1*x0<<9);fv=0;fz=fe=a;x0=4194304;}
{u32 t1=r4;{u32&r=t1;r=(r-0x9)&0xffffff;}int t2=X[aty(t1)];b=(i64)(t2)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz<0)!=fv){b=((i64)x0<<32);}
{int t1=lim(a);y0=t1;}
{int t1=lim(b);x0=t1;}
{a=((i64)y0*x0<<9);fv=0;fz=fe=a;}
{{i64 s=a;int n=2;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{{i64 s=a;int n=2;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{u32 t1=r1;{u32&r=t1;r=(r-0x12)&0xffffff;}int t2=X[atx(t1)];r2=(t2)&0xffffff;}
{int v=sx(r2);fc=v>>20&1;r2=(sx(v&~0x100000))&0xffffff;}
if(!fc)goto L29872;
{int t1=sx(r1);X[0x8e2]=t1;}
{int t1=sx(r1);Y[0x8e2]=t1;}
L29872:;{int v=sx(r2);fc=v>>21&1;r2=(sx(v&~0x200000))&0xffffff;}
if(!fc)goto L29878;
{int t1=sx(r1);X[0x8e3]=t1;}
{int t1=sx(r1);Y[0x8e3]=t1;}
L29878:;{n2=(128)&0xffffff;}
{int v=sx(r2);fc=v>>22&1;r2=(sx(v&~0x400000))&0xffffff;}
{int t1=lim(a);y1=t1;}
{r6=(2944)&0xffffff;}
{int t1=sx(r6);r0=(t1)&0xffffff;}
{u32 t1=r2;{u32&r=t1;r=(r+n2)&0xffffff;}r5=((int)t1)&0xffffff;}
if(!fc){r5=r2;}
lc29880=128;if(!lc29880)goto L29887;
L29882:;{u32 t1=r2;int t2=X[atx(t1)];r2=(r2+1)&0xffffff;x0=t2;}
{u32 t1=r5;int t2=X[atx(t1)];r5=(r5+1)&0xffffff;a=((i64)x0*y1<<9);fv=0;fz=fe=a;y0=t2;}
{b=((i64)y1*y0<<9);fv=0;fz=fe=b;}

{int t1=lim(a);u32 t2=r0;int t3=lim(b);u32 t4=r6;r0=(r0+1)&0xffffff;r6=agu(r6,sx(1),m6);X[tox(t2)]=t1;X[toy(t4)]=t3;} E29880:if(--lc29880>0)goto L29882;
L29887:;SPILL;return;
L2988f:;{x0=196608;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz!=0&&(fz<0)==fv)){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=sx(r1);u32 t2=r1;{u32&r=t2;r=(r-0x40)&0xffffff;}X[tox(t2)]=t1;}
{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r-0x13)&0xffffff;}X[tox(t2)]=t1;}
{SPILL;f_291b9_1(S);FILL;}
{u32 t1=r1;{u32&r=t1;r=(r-0x13)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{u32 t1=r1;{u32&r=t1;r=(r-0x12)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{x0=131072;}
{int v=sx(b>>32);fc=v>>22&1;}
if(!fc){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{int t1=lim(b);u32 t2=r4;{u32&r=t2;r=(r-0x12)&0xffffff;}X[toy(t2)]=t1;}
{b=(i64)(8388607)<<32;}
if(fz!=0){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r4;{u32&r=t1;r=(r-0x3f)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{int t1=lim(b);u32 t2=r4;{u32&r=t2;r=(r-0x13)&0xffffff;}X[toy(t2)]=t1;}
if(fz!=0)goto L128;
{fz=fe=a;fv=0;y0=8323072;}
{a=((i64)y0<<32);y1=2359296;}
{int t1=sx(r1);X[0x2]=t1;}
{int t1=sx(r4);Y[0x2]=t1;}
if(fz!=0)goto L28fed;
{int t1=X[0x2];r1=(t1)&0xffffff;}
{int t1=Y[0x2];r4=(t1)&0xffffff;}
{SPILL;f_2b02f_2(S);FILL;}
goto L2ae95;
L2ae95:;{u32 t1=r4;{u32&r=t1;r=(r+0x49)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{fz=fe=a;fv=0;}
if(fz==0)goto L128;
{u32 t1=r1;{u32&r=t1;r=(r+0x46)&0xffffff;}int t2=X[atx(t1)];r0=(t2)&0xffffff;}
{int t1=sx(r0);b=(i64)(t1)<<32;}
{fz=fe=b;fv=0;}
if(fz==0)goto L2aead;
{u32 t1=r1;{u32&r=t1;r=(r+0x4a)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r+0x4a)&0xffffff;}X[toy(t2)]=t1;}
{u32 t1=r0;{u32&r=t1;r=(r+0x1)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{fz=fe=a;fv=0;}
if(fz!=0)goto L128;
{int t1=sx(r1);u32 t2=r0;{u32&r=t2;r=(r+0x1)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r4;{u32&r=t1;r=(r+0x46)&0xffffff;}int t2=X[aty(t1)];y0=t2;}
{SPILL;f_2aef5_1(S);FILL;}
{int t1=y0;y1=t1;}
goto L28530;
L2aead:;{r2=(187694)&0xffffff;}
{n2=(15)&0xffffff;}
{b=(i64)(8323072)<<32;}
{int t1=sx(r2);r0=(t1)&0xffffff;}
lc2aeb2=16;if(!lc2aeb2)goto L2aebb;
L2aeb4:;{u32 t1=r2;{u32&r=t1;r=(r+0x1)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{fz=fe=a;fv=0;}
if(fz!=0)goto L2aeba;
{u32 t1=r2;{u32&r=t1;r=(r+0x2)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz!=0&&(fz<0)==fv)){b=((i64)x0<<32);r0=r2;}
L2aeba:;{r2=(r2+n2)&0xffffff;} E2aeb2:if(--lc2aeb2>0)goto L2aeb4;
L2aebb:;{x0=8323072;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if(fz==0)goto L128;
{u32 t1=r0;{u32&r=t1;r=(r+0x0)&0xffffff;}int t2=X[atx(t1)];r2=(t2)&0xffffff;}
{int t1=sx(r0);u32 t2=r1;{u32&r=t2;r=(r+0x46)&0xffffff;}X[tox(t2)]=t1;}
{int t1=sx(r1);u32 t2=r0;{u32&r=t2;r=(r+0x0)&0xffffff;}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x1)&0xffffff;}X[tox(t2)]=t1;}
{int t1=X[0x2cc19];x0=t1;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x2)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r1;{u32&r=t1;r=(r+0x4a)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r+0x4a)&0xffffff;}X[toy(t2)]=t1;}
{x0=0;}
{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r+0x46)&0xffffff;}X[tox(t2)]=t1;}
{a=0;fz=fe=0;fv=0;}
{u32 t1=r0;{u32&r=t1;r=(r+0x3)&0xffffff;}int t2=X[atx(t1)];r5=(t2)&0xffffff;}
for(int q=48;q>0;q--){{int t1=lim(a);u32 t2=r5;r5=(r5+1)&0xffffff;X[tox(t2)]=t1;}}
{u32 t1=r4;{u32&r=t1;r=(r+0x46)&0xffffff;}int t2=X[aty(t1)];y0=t2;}
{SPILL;f_2aef5_1(S);FILL;}
{int t1=y0;y1=t1;}
goto L28530;
}
#undef SPILL
#undef FILL
#define SPILL S.x0=x0;S.r0=r0;S.m0=m0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL x0=S.x0;r0=S.r0;m0=S.m0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_29888_2(State& S){
int x0=S.x0;u32 r0=S.r0;u32 m0=S.m0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{x0=196608;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x3)&0xffffff;}X[toy(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.n0=n0;S.n2=n2;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;n0=S.n0;n2=S.n2;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2988b_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 n0=S.n0;u32 n2=S.n2;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc29172=0;int lc29181=0;int lc29213=0;int lc2923b=0;int lc28594=0;int lc2aeb2=0;
goto L2988b;
L128:;SPILL;return;
L28490:;{int t1=X[0x2caef];a=(i64)(t1)<<32;}
{int t1=X[0x2caf0];b=(i64)(t1)<<32;}
{u32 t1=r0;{u32&r=t1;r=(r+0x6)&0xffffff;}int t2=X[atx(t1)];x1=t2;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=65536;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x1=0;}
{int t1=x1;u32 t2=r0;{u32&r=t2;r=(r+0x6)&0xffffff;}X[tox(t2)]=t1;}
{int t1=lim(a);X[0x2caef]=t1;}
{int t1=lim(b);X[0x2caf0]=t1;}
goto L2853f;
L28530:;{int t1=X[0x2caee];a=(i64)(t1)<<32;}
{{u64 q=((i64)y1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}

{int t1=lim(a);X[0x2caee]=t1;}
goto L2853f;
L2853f:;{int t1=X[0x2f054];b=(i64)(t1)<<32;}
{{u64 q=((i64)6291456<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz<0)!=fv)goto L28549;
{int t1=X[0x2caf4];b=(i64)(t1)<<32;}
{{u64 q=((i64)183055<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if(fz==0)goto L128;
L28549:;{int t1=sx(r4);X[0xd]=t1;}
{int t1=sx(r5);Y[0xd]=t1;}
{int t1=X[0x2caef];a=(i64)(t1)<<32;}
{int t1=X[0x2ed2b];b=(i64)(t1)<<32;}
{x0=510;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;x0=170;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{{i64 s=b;int n=9;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
if((fz<0)==fv){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
{int t1=X[0x2caee];y1=t1;}
{int t1=X[0x2caf0];{u64 q=((i64)y1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t1)<<32;}
{x0=1867776;}
{int t1=lim(a);y0=t1;}
{x1=3342336;}
{a=((i64)x1*y0<<9);fv=0;fz=fe=a;}
{{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz!=0&&(fz<0)==fv))goto L285df;
{x0=1044480;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;r4=(183055)&0xffffff;}
if((fz!=0&&(fz<0)==fv))goto L28585;
{{u64 q=b;fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)!=fv){a=b;}
{x0=978944;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;r4=(183052)&0xffffff;}
if((fz!=0&&(fz<0)==fv))goto L28585;
{x0=782336;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;r4=(183049)&0xffffff;}
if((fz!=0&&(fz<0)==fv))goto L28585;
{x0=585728;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;r4=(183046)&0xffffff;}
if((fz!=0&&(fz<0)==fv))goto L28585;
{x0=376832;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;r4=(183043)&0xffffff;}
if((fz!=0&&(fz<0)==fv))goto L28585;
{x0=294912;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;r4=(183037)&0xffffff;}
if((fz!=0&&(fz<0)==fv))goto L28585;
{r4=(183034)&0xffffff;}
goto L28585;
L28585:;{int t1=X[0x2ed2b];b=(i64)(t1)<<32;}
{int t1=X[0x2caf4];fz=fe=b;fv=0;x0=t1;}
if((fz==0||(fz<0)!=fv))goto L2858d;
{int t1=sx(r4);a=(i64)(t1)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz==0||(fz<0)!=fv))goto L285a1;
L2858d:;{x0=0;}
{int t1=x0;X[0x2caf5]=t1;}
{r5=(183031)&0xffffff;}
{int t1=sx(r4);X[0x2caf4]=t1;}
lc28594=3;if(!lc28594)goto L285a1;
L28596:;{u32 t1=r5;int t2=X[atx(t1)];r5=(r5+1)&0xffffff;r2=(t2)&0xffffff;}


{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+1)&0xffffff;y0=t2;}
{int t1=y0;u32 t2=r2;r2=(r2+1)&0xffffff;a=((i64)y0<<32);X[toy(t2)]=t1;}
{int t1=X[atx(r2)];r2=(t1)&0xffffff;}



{S.ret=0x285a0;SPILL;S.call(r2,2);if(S.skip){S.skip=0;return;}FILL;}
 E28594:if(--lc28594>0)goto L28596;
L285a1:;{int t1=X[0xd];r4=(t1)&0xffffff;}
{int t1=Y[0xd];r5=(t1)&0xffffff;}
SPILL;return;
L285df:;{int t1=X[0x2f054];a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;}
if(fz!=0)goto L128;
{x0=0;}
{int t1=x0;X[0x2caf5]=t1;}
goto L2920a;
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
L2920a:;{int t1=sx(r1);X[0x2]=t1;}
{int t1=sx(r4);Y[0x2]=t1;}
{r2=(22)&0xffffff;}
{n2=(45)&0xffffff;}
{y1=131072;}
{x1=-196608;}
{b=(i64)(8323072)<<32;}
{int t1=X[0x2cc1a];a=(i64)(t1)<<32;}
lc29213=lim(a)&0xffffff;if(!lc29213)goto L2922f;
L29215:;{u32 t1=r2;{u32&r=t1;r=(r+0x3)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz==0||(fz<0)!=fv))goto L2922e;
{{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)==fv)goto L2922e;
{u32 t1=r2;{u32&r=t1;r=(r+0x7)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{{u64 q=b;fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x0=1048576;}
if((fz!=0&&(fz<0)==fv))goto L2922e;
{int t1=lim(a);{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;y0=t1;}
if((fz!=0&&(fz<0)==fv))goto L2922e;
{u32 t1=r2;{u32&r=t1;r=(r+0x1)&0xffffff;}int t2=X[atx(t1)];r1=(t2)&0xffffff;}
{int t1=sx(r1);a=(i64)(t1)<<32;}
{{u64 q=((i64)-56<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{u32 t1=r2;{u32&r=t1;r=(r+0x8)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0)goto L2922e;
{u32 t1=r1;{u32&r=t1;r=(r-0x36)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{fz=fe=a;fv=0;}
if((fz!=0&&(fz<0)==fv))goto L2922e;
{int t1=sx(r2);b=((i64)y0<<32);r0=(t1)&0xffffff;}
L2922e:;{r2=(r2+n2)&0xffffff;} E29213:if(--lc29213>0)goto L29215;
L2922f:;{x0=8323072;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if(fz!=0)goto L29250;
{r2=(22)&0xffffff;}
{x0=8323072;}
{x1=8323072;}
{y1=-196608;}
{y0=196608;}
{n2=(45)&0xffffff;}
{int t1=sx(r2);r0=(t1)&0xffffff;}
{int t1=X[0x2cc1a];a=(i64)(t1)<<32;}
lc2923b=lim(a)&0xffffff;if(!lc2923b)goto L2924d;
L2923d:;{u32 t1=r2;{u32&r=t1;r=(r+0x3)&0xffffff;}int t2=X[aty(t1)];b=(i64)(t2)<<32;}
{{u64 q=((i64)196608<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if(fz==0)goto L2924c;
{u32 t1=r2;{u32&r=t1;r=(r+0x2)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)y1<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz==0||(fz<0)!=fv))goto L2924c;
{int v=sx(a>>32);fc=v>>0&1;}
if(fc){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r2;{u32&r=t1;r=(r+0x2)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)x1<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if(fz==0){SPILL;f_28fe4(S);FILL;}
if((fz<0)!=fv){SPILL;f_28fe9(S);FILL;}
L2924c:;{r2=(r2+n2)&0xffffff;} E2923b:if(--lc2923b>0)goto L2923d;
L2924d:;{b=((i64)x1<<32);x0=8323072;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if(fz==0)goto L128;
L29250:;{SPILL;f_28704(S);FILL;}
{u32 t1=r0;{u32&r=t1;r=(r+0x1)&0xffffff;}int t2=X[aty(t1)];r1=(t2)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x3)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{x0=-65536;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)==fv){SPILL;f_2834e(S);FILL;}
{x0=-196608;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x3)&0xffffff;}X[toy(t2)]=t1;}
{y0=2290;}
{int t1=y0;u32 t2=r0;{u32&r=t2;r=(r+0x8)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r0;{u32&r=t1;r=(r+0x5)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{fz=fe=a;fv=0;x0=0;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x5)&0xffffff;}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x5)&0xffffff;}X[toy(t2)]=t1;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x2)&0xffffff;}X[toy(t2)]=t1;}
{int t1=lim(a);r5=(t1)&0xffffff;}
if(fz==0)goto L29268;
{int t1=x0;u32 t2=r5;{u32&r=t2;r=(r+0x5)&0xffffff;}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r5;{u32&r=t2;r=(r+0x5)&0xffffff;}X[toy(t2)]=t1;}
L29268:;goto L2930b;
L2930b:;{u32 t1=r1;{u32&r=t1;r=(r-0x3d)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{y1=65536;}
{{u64 q=((i64)y1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}

{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r-0x3d)&0xffffff;}X[tox(t2)]=t1;}
L29310:;if((fz<0)!=fv)goto L29310;
if(fz==0){SPILL;f_29d61(S);FILL;}
{int t1=X[0x2];r1=(t1)&0xffffff;}
{int t1=Y[0x2];r4=(t1)&0xffffff;}
goto L28490;
L2988b:;
{u32 t1=r1;{u32&r=t1;r=(r-0x13)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0)goto L128;
{x0=196608;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz!=0&&(fz<0)==fv)){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=sx(r1);u32 t2=r1;{u32&r=t2;r=(r-0x40)&0xffffff;}X[tox(t2)]=t1;}
{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r-0x13)&0xffffff;}X[tox(t2)]=t1;}
{SPILL;f_291b9_1(S);FILL;}
{u32 t1=r1;{u32&r=t1;r=(r-0x13)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{u32 t1=r1;{u32&r=t1;r=(r-0x12)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{x0=131072;}
{int v=sx(b>>32);fc=v>>22&1;}
if(!fc){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{int t1=lim(b);u32 t2=r4;{u32&r=t2;r=(r-0x12)&0xffffff;}X[toy(t2)]=t1;}
{b=(i64)(8388607)<<32;}
if(fz!=0){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r4;{u32&r=t1;r=(r-0x3f)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{int t1=lim(b);u32 t2=r4;{u32&r=t2;r=(r-0x13)&0xffffff;}X[toy(t2)]=t1;}
if(fz!=0)goto L128;
{fz=fe=a;fv=0;y0=8323072;}
{a=((i64)y0<<32);y1=2359296;}
{int t1=sx(r1);X[0x2]=t1;}
{int t1=sx(r4);Y[0x2]=t1;}
if(fz!=0)goto L28fed;
{int t1=X[0x2];r1=(t1)&0xffffff;}
{int t1=Y[0x2];r4=(t1)&0xffffff;}
{SPILL;f_2b02f_2(S);FILL;}
goto L2ae95;
L2ae95:;{u32 t1=r4;{u32&r=t1;r=(r+0x49)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{fz=fe=a;fv=0;}
if(fz==0)goto L128;
{u32 t1=r1;{u32&r=t1;r=(r+0x46)&0xffffff;}int t2=X[atx(t1)];r0=(t2)&0xffffff;}
{int t1=sx(r0);b=(i64)(t1)<<32;}
{fz=fe=b;fv=0;}
if(fz==0)goto L2aead;
{u32 t1=r1;{u32&r=t1;r=(r+0x4a)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r+0x4a)&0xffffff;}X[toy(t2)]=t1;}
{u32 t1=r0;{u32&r=t1;r=(r+0x1)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{fz=fe=a;fv=0;}
if(fz!=0)goto L128;
{int t1=sx(r1);u32 t2=r0;{u32&r=t2;r=(r+0x1)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r4;{u32&r=t1;r=(r+0x46)&0xffffff;}int t2=X[aty(t1)];y0=t2;}
{SPILL;f_2aef5_1(S);FILL;}
{int t1=y0;y1=t1;}
goto L28530;
L2aead:;{r2=(187694)&0xffffff;}
{n2=(15)&0xffffff;}
{b=(i64)(8323072)<<32;}
{int t1=sx(r2);r0=(t1)&0xffffff;}
lc2aeb2=16;if(!lc2aeb2)goto L2aebb;
L2aeb4:;{u32 t1=r2;{u32&r=t1;r=(r+0x1)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{fz=fe=a;fv=0;}
if(fz!=0)goto L2aeba;
{u32 t1=r2;{u32&r=t1;r=(r+0x2)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz!=0&&(fz<0)==fv)){b=((i64)x0<<32);r0=r2;}
L2aeba:;{r2=(r2+n2)&0xffffff;} E2aeb2:if(--lc2aeb2>0)goto L2aeb4;
L2aebb:;{x0=8323072;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if(fz==0)goto L128;
{u32 t1=r0;{u32&r=t1;r=(r+0x0)&0xffffff;}int t2=X[atx(t1)];r2=(t2)&0xffffff;}
{int t1=sx(r0);u32 t2=r1;{u32&r=t2;r=(r+0x46)&0xffffff;}X[tox(t2)]=t1;}
{int t1=sx(r1);u32 t2=r0;{u32&r=t2;r=(r+0x0)&0xffffff;}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x1)&0xffffff;}X[tox(t2)]=t1;}
{int t1=X[0x2cc19];x0=t1;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x2)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r1;{u32&r=t1;r=(r+0x4a)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r+0x4a)&0xffffff;}X[toy(t2)]=t1;}
{x0=0;}
{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r+0x46)&0xffffff;}X[tox(t2)]=t1;}
{a=0;fz=fe=0;fv=0;}
{u32 t1=r0;{u32&r=t1;r=(r+0x3)&0xffffff;}int t2=X[atx(t1)];r5=(t2)&0xffffff;}
for(int q=48;q>0;q--){{int t1=lim(a);u32 t2=r5;r5=(r5+1)&0xffffff;X[tox(t2)]=t1;}}
{u32 t1=r4;{u32&r=t1;r=(r+0x46)&0xffffff;}int t2=X[aty(t1)];y0=t2;}
{SPILL;f_2aef5_1(S);FILL;}
{int t1=y0;y1=t1;}
goto L28530;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.n0=n0;S.n2=n2;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;n0=S.n0;n2=S.n2;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_298b0_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 n0=S.n0;u32 n2=S.n2;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc29172=0;int lc29181=0;int lc29213=0;int lc2923b=0;int lc28594=0;int lc2aeb2=0;
goto L298b0;
L128:;SPILL;return;
L28490:;{int t1=X[0x2caef];a=(i64)(t1)<<32;}
{int t1=X[0x2caf0];b=(i64)(t1)<<32;}
{u32 t1=r0;{u32&r=t1;r=(r+0x6)&0xffffff;}int t2=X[atx(t1)];x1=t2;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=65536;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x1=0;}
{int t1=x1;u32 t2=r0;{u32&r=t2;r=(r+0x6)&0xffffff;}X[tox(t2)]=t1;}
{int t1=lim(a);X[0x2caef]=t1;}
{int t1=lim(b);X[0x2caf0]=t1;}
goto L2853f;
L28530:;{int t1=X[0x2caee];a=(i64)(t1)<<32;}
{{u64 q=((i64)y1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}

{int t1=lim(a);X[0x2caee]=t1;}
goto L2853f;
L2853f:;{int t1=X[0x2f054];b=(i64)(t1)<<32;}
{{u64 q=((i64)6291456<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz<0)!=fv)goto L28549;
{int t1=X[0x2caf4];b=(i64)(t1)<<32;}
{{u64 q=((i64)183055<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if(fz==0)goto L128;
L28549:;{int t1=sx(r4);X[0xd]=t1;}
{int t1=sx(r5);Y[0xd]=t1;}
{int t1=X[0x2caef];a=(i64)(t1)<<32;}
{int t1=X[0x2ed2b];b=(i64)(t1)<<32;}
{x0=510;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;x0=170;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{{i64 s=b;int n=9;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
if((fz<0)==fv){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
{int t1=X[0x2caee];y1=t1;}
{int t1=X[0x2caf0];{u64 q=((i64)y1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t1)<<32;}
{x0=1867776;}
{int t1=lim(a);y0=t1;}
{x1=3342336;}
{a=((i64)x1*y0<<9);fv=0;fz=fe=a;}
{{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz!=0&&(fz<0)==fv))goto L285df;
{x0=1044480;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;r4=(183055)&0xffffff;}
if((fz!=0&&(fz<0)==fv))goto L28585;
{{u64 q=b;fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)!=fv){a=b;}
{x0=978944;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;r4=(183052)&0xffffff;}
if((fz!=0&&(fz<0)==fv))goto L28585;
{x0=782336;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;r4=(183049)&0xffffff;}
if((fz!=0&&(fz<0)==fv))goto L28585;
{x0=585728;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;r4=(183046)&0xffffff;}
if((fz!=0&&(fz<0)==fv))goto L28585;
{x0=376832;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;r4=(183043)&0xffffff;}
if((fz!=0&&(fz<0)==fv))goto L28585;
{x0=294912;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;r4=(183037)&0xffffff;}
if((fz!=0&&(fz<0)==fv))goto L28585;
{r4=(183034)&0xffffff;}
goto L28585;
L28585:;{int t1=X[0x2ed2b];b=(i64)(t1)<<32;}
{int t1=X[0x2caf4];fz=fe=b;fv=0;x0=t1;}
if((fz==0||(fz<0)!=fv))goto L2858d;
{int t1=sx(r4);a=(i64)(t1)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz==0||(fz<0)!=fv))goto L285a1;
L2858d:;{x0=0;}
{int t1=x0;X[0x2caf5]=t1;}
{r5=(183031)&0xffffff;}
{int t1=sx(r4);X[0x2caf4]=t1;}
lc28594=3;if(!lc28594)goto L285a1;
L28596:;{u32 t1=r5;int t2=X[atx(t1)];r5=(r5+1)&0xffffff;r2=(t2)&0xffffff;}


{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+1)&0xffffff;y0=t2;}
{int t1=y0;u32 t2=r2;r2=(r2+1)&0xffffff;a=((i64)y0<<32);X[toy(t2)]=t1;}
{int t1=X[atx(r2)];r2=(t1)&0xffffff;}



{S.ret=0x285a0;SPILL;S.call(r2,2);if(S.skip){S.skip=0;return;}FILL;}
 E28594:if(--lc28594>0)goto L28596;
L285a1:;{int t1=X[0xd];r4=(t1)&0xffffff;}
{int t1=Y[0xd];r5=(t1)&0xffffff;}
SPILL;return;
L285df:;{int t1=X[0x2f054];a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;}
if(fz!=0)goto L128;
{x0=0;}
{int t1=x0;X[0x2caf5]=t1;}
goto L2920a;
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
L2920a:;{int t1=sx(r1);X[0x2]=t1;}
{int t1=sx(r4);Y[0x2]=t1;}
{r2=(22)&0xffffff;}
{n2=(45)&0xffffff;}
{y1=131072;}
{x1=-196608;}
{b=(i64)(8323072)<<32;}
{int t1=X[0x2cc1a];a=(i64)(t1)<<32;}
lc29213=lim(a)&0xffffff;if(!lc29213)goto L2922f;
L29215:;{u32 t1=r2;{u32&r=t1;r=(r+0x3)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz==0||(fz<0)!=fv))goto L2922e;
{{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)==fv)goto L2922e;
{u32 t1=r2;{u32&r=t1;r=(r+0x7)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{{u64 q=b;fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x0=1048576;}
if((fz!=0&&(fz<0)==fv))goto L2922e;
{int t1=lim(a);{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;y0=t1;}
if((fz!=0&&(fz<0)==fv))goto L2922e;
{u32 t1=r2;{u32&r=t1;r=(r+0x1)&0xffffff;}int t2=X[atx(t1)];r1=(t2)&0xffffff;}
{int t1=sx(r1);a=(i64)(t1)<<32;}
{{u64 q=((i64)-56<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{u32 t1=r2;{u32&r=t1;r=(r+0x8)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0)goto L2922e;
{u32 t1=r1;{u32&r=t1;r=(r-0x36)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{fz=fe=a;fv=0;}
if((fz!=0&&(fz<0)==fv))goto L2922e;
{int t1=sx(r2);b=((i64)y0<<32);r0=(t1)&0xffffff;}
L2922e:;{r2=(r2+n2)&0xffffff;} E29213:if(--lc29213>0)goto L29215;
L2922f:;{x0=8323072;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if(fz!=0)goto L29250;
{r2=(22)&0xffffff;}
{x0=8323072;}
{x1=8323072;}
{y1=-196608;}
{y0=196608;}
{n2=(45)&0xffffff;}
{int t1=sx(r2);r0=(t1)&0xffffff;}
{int t1=X[0x2cc1a];a=(i64)(t1)<<32;}
lc2923b=lim(a)&0xffffff;if(!lc2923b)goto L2924d;
L2923d:;{u32 t1=r2;{u32&r=t1;r=(r+0x3)&0xffffff;}int t2=X[aty(t1)];b=(i64)(t2)<<32;}
{{u64 q=((i64)196608<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if(fz==0)goto L2924c;
{u32 t1=r2;{u32&r=t1;r=(r+0x2)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)y1<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz==0||(fz<0)!=fv))goto L2924c;
{int v=sx(a>>32);fc=v>>0&1;}
if(fc){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r2;{u32&r=t1;r=(r+0x2)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)x1<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if(fz==0){SPILL;f_28fe4(S);FILL;}
if((fz<0)!=fv){SPILL;f_28fe9(S);FILL;}
L2924c:;{r2=(r2+n2)&0xffffff;} E2923b:if(--lc2923b>0)goto L2923d;
L2924d:;{b=((i64)x1<<32);x0=8323072;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if(fz==0)goto L128;
L29250:;{SPILL;f_28704(S);FILL;}
{u32 t1=r0;{u32&r=t1;r=(r+0x1)&0xffffff;}int t2=X[aty(t1)];r1=(t2)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x3)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{x0=-65536;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)==fv){SPILL;f_2834e(S);FILL;}
{x0=-196608;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x3)&0xffffff;}X[toy(t2)]=t1;}
{y0=2290;}
{int t1=y0;u32 t2=r0;{u32&r=t2;r=(r+0x8)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r0;{u32&r=t1;r=(r+0x5)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{fz=fe=a;fv=0;x0=0;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x5)&0xffffff;}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x5)&0xffffff;}X[toy(t2)]=t1;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x2)&0xffffff;}X[toy(t2)]=t1;}
{int t1=lim(a);r5=(t1)&0xffffff;}
if(fz==0)goto L29268;
{int t1=x0;u32 t2=r5;{u32&r=t2;r=(r+0x5)&0xffffff;}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r5;{u32&r=t2;r=(r+0x5)&0xffffff;}X[toy(t2)]=t1;}
L29268:;goto L2930b;
L2930b:;{u32 t1=r1;{u32&r=t1;r=(r-0x3d)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{y1=65536;}
{{u64 q=((i64)y1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}

{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r-0x3d)&0xffffff;}X[tox(t2)]=t1;}
L29310:;if((fz<0)!=fv)goto L29310;
if(fz==0){SPILL;f_29d61(S);FILL;}
{int t1=X[0x2];r1=(t1)&0xffffff;}
{int t1=Y[0x2];r4=(t1)&0xffffff;}
goto L28490;
L2988f:;{x0=196608;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz!=0&&(fz<0)==fv)){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=sx(r1);u32 t2=r1;{u32&r=t2;r=(r-0x40)&0xffffff;}X[tox(t2)]=t1;}
{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r-0x13)&0xffffff;}X[tox(t2)]=t1;}
{SPILL;f_291b9_1(S);FILL;}
{u32 t1=r1;{u32&r=t1;r=(r-0x13)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{u32 t1=r1;{u32&r=t1;r=(r-0x12)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{x0=131072;}
{int v=sx(b>>32);fc=v>>22&1;}
if(!fc){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{int t1=lim(b);u32 t2=r4;{u32&r=t2;r=(r-0x12)&0xffffff;}X[toy(t2)]=t1;}
{b=(i64)(8388607)<<32;}
if(fz!=0){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r4;{u32&r=t1;r=(r-0x3f)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{int t1=lim(b);u32 t2=r4;{u32&r=t2;r=(r-0x13)&0xffffff;}X[toy(t2)]=t1;}
if(fz!=0)goto L128;
{fz=fe=a;fv=0;y0=8323072;}
{a=((i64)y0<<32);y1=2359296;}
{int t1=sx(r1);X[0x2]=t1;}
{int t1=sx(r4);Y[0x2]=t1;}
if(fz!=0)goto L28fed;
{int t1=X[0x2];r1=(t1)&0xffffff;}
{int t1=Y[0x2];r4=(t1)&0xffffff;}
{SPILL;f_2b02f_2(S);FILL;}
goto L2ae95;
L298b0:;
{a=(i64)(187610)<<32;}
{fv=__builtin_add_overflow(a,((i64)y0*128<<9),&a);fz=fe=a;}
{x0=187618;}
{int t1=lim(a);{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;r2=(t1)&0xffffff;}
if((fz!=0&&(fz<0)==fv))goto L128;
{int t1=X[aty(r2)];x0=t1;}
{u32 t1=r1;{u32&r=t1;r=(r-0x12)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0)goto L128;
{int t1=x0;u32 t2=r1;{u32&r=t2;r=(r-0x12)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r1;{u32&r=t1;r=(r-0x13)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{fz=fe=a;fv=0;}
if(fz==0)goto L128;
goto L2988f;
L2ae95:;{u32 t1=r4;{u32&r=t1;r=(r+0x49)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{fz=fe=a;fv=0;}
if(fz==0)goto L128;
{u32 t1=r1;{u32&r=t1;r=(r+0x46)&0xffffff;}int t2=X[atx(t1)];r0=(t2)&0xffffff;}
{int t1=sx(r0);b=(i64)(t1)<<32;}
{fz=fe=b;fv=0;}
if(fz==0)goto L2aead;
{u32 t1=r1;{u32&r=t1;r=(r+0x4a)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r+0x4a)&0xffffff;}X[toy(t2)]=t1;}
{u32 t1=r0;{u32&r=t1;r=(r+0x1)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{fz=fe=a;fv=0;}
if(fz!=0)goto L128;
{int t1=sx(r1);u32 t2=r0;{u32&r=t2;r=(r+0x1)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r4;{u32&r=t1;r=(r+0x46)&0xffffff;}int t2=X[aty(t1)];y0=t2;}
{SPILL;f_2aef5_1(S);FILL;}
{int t1=y0;y1=t1;}
goto L28530;
L2aead:;{r2=(187694)&0xffffff;}
{n2=(15)&0xffffff;}
{b=(i64)(8323072)<<32;}
{int t1=sx(r2);r0=(t1)&0xffffff;}
lc2aeb2=16;if(!lc2aeb2)goto L2aebb;
L2aeb4:;{u32 t1=r2;{u32&r=t1;r=(r+0x1)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{fz=fe=a;fv=0;}
if(fz!=0)goto L2aeba;
{u32 t1=r2;{u32&r=t1;r=(r+0x2)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz!=0&&(fz<0)==fv)){b=((i64)x0<<32);r0=r2;}
L2aeba:;{r2=(r2+n2)&0xffffff;} E2aeb2:if(--lc2aeb2>0)goto L2aeb4;
L2aebb:;{x0=8323072;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if(fz==0)goto L128;
{u32 t1=r0;{u32&r=t1;r=(r+0x0)&0xffffff;}int t2=X[atx(t1)];r2=(t2)&0xffffff;}
{int t1=sx(r0);u32 t2=r1;{u32&r=t2;r=(r+0x46)&0xffffff;}X[tox(t2)]=t1;}
{int t1=sx(r1);u32 t2=r0;{u32&r=t2;r=(r+0x0)&0xffffff;}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x1)&0xffffff;}X[tox(t2)]=t1;}
{int t1=X[0x2cc19];x0=t1;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x2)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r1;{u32&r=t1;r=(r+0x4a)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r+0x4a)&0xffffff;}X[toy(t2)]=t1;}
{x0=0;}
{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r+0x46)&0xffffff;}X[tox(t2)]=t1;}
{a=0;fz=fe=0;fv=0;}
{u32 t1=r0;{u32&r=t1;r=(r+0x3)&0xffffff;}int t2=X[atx(t1)];r5=(t2)&0xffffff;}
for(int q=48;q>0;q--){{int t1=lim(a);u32 t2=r5;r5=(r5+1)&0xffffff;X[tox(t2)]=t1;}}
{u32 t1=r4;{u32&r=t1;r=(r+0x46)&0xffffff;}int t2=X[aty(t1)];y0=t2;}
{SPILL;f_2aef5_1(S);FILL;}
{int t1=y0;y1=t1;}
goto L28530;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.n2=n2;S.m0=m0;S.m1=m1;S.m2=m2;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;n2=S.n2;m0=S.m0;m1=S.m1;m2=S.m2;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_298c1_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 n2=S.n2;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc2817f=0;
goto L298c1;
L128:;SPILL;return;
L280e4:;{int t1=X[0x2c985];a=(i64)(t1)<<32;}
{int t1=X[0x2c9be];fz=fe=a;fv=0;a=(i64)(t1)<<32;}
if((fz<0)!=fv)goto L128;
{int t1=X[0x2c9bd];fz=fe=a;fv=0;a=(i64)(t1)<<32;}
{u32 t1=r1;{u32&r=t1;r=(r-0x3f)&0xffffff;}int t2=X[atx(t1)];x1=t2;}
if(fz==0){a=((i64)x1<<32);}
{{u64 q=a;b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{int t1=y0;X[0x2c983]=t1;}
{int t1=lim(b);y0=t1;}
{SPILL;f_280f9_1(S);FILL;}
{a=((i64)y1<<32);}
{int t1=y1;fz=fe=a;fv=0;y0=t1;}
if((fz<0)==fv){SPILL;f_280f9_1(S);FILL;}
{int t1=X[0x2c983];y0=t1;}
goto L280f9;
L280f9:;{a=((i64)y0<<32);x0=-786432;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x0=-720896;}
if(fz==0)goto L28107;
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x0=-524288;}
if(fz==0)goto L28107;
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x0=0;}
if((fz<0)==fv)goto L28107;
{int t1=x0;X[0x2c9b8]=t1;}
{int t1=X[0x2c9ba];x1=t1;}
{int t1=lim(a);{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;X[0x2c9ba]=t1;}
if(fz==0)goto L128;
L28107:;{int t1=X[0x2c9b6];a=0;fz=fe=0;fv=0;r0=(t1)&0xffffff;}
{m0=(319)&0xffffff;}


{int t1=y0;u32 t2=r0;r0=modu(r0,sx(1),0x13f);X[tox(t2)]=t1;}
{int t1=sx(r0);X[0x2c9b6]=t1;}
{int t1=sx(m1);m0=(t1)&0xffffff;}
{int v=S.pread(0xffffc2);fc=v>>1&1;}
SPILL;return;
L28158:;{int t1=X[0x2f0c3];a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;}
if(fz==0)goto L128;
L2815c:;{int t1=X[0x2f026];a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;}
if(fz==0)goto L128;
{int t1=X[0x2cb2b];a=(i64)(t1)<<32;}
{x0=7405568;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz!=0&&(fz<0)==fv))goto L2817a;
if(fz==0)goto L2816e;
if((fz<0)!=fv)goto L28167;
L28167:;{int t1=X[0x2eff0];a=(i64)(t1)<<32;}
{int t1=X[0x2cb29];fz=fe=a;fv=0;r1=(t1)&0xffffff;}
if(fz==0)goto L2818d;
{b=(i64)(-5242880)<<32;}
goto L28175;
L2816e:;{int t1=X[0x2eff2];a=(i64)(t1)<<32;}
{int t1=X[0x2cb29];fz=fe=a;fv=0;r1=(t1)&0xffffff;}
if(fz==0)goto L2818d;
{b=(i64)(-6291456)<<32;}
goto L28175;
L28175:;{int t1=X[0x2cb2c];y1=t1;}
{int t1=X[0x2cb2d];y0=t1;}
goto L280e4;
L2817a:;{r2=(192662)&0xffffff;}
{int t1=X[0x2cb2c];y1=t1;}
{n2=(2)&0xffffff;}
lc2817f=11;if(!lc2817f)goto L2818d;
L28181:;{u32 t1=r2;int t2=X[atx(t1)];r2=(r2+1)&0xffffff;a=(i64)(t2)<<32;}
{{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0)goto L2818c;
lc2817f=1;
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2+1)&0xffffff;y0=t2;}
{int t1=y0;X[0x2cb2b]=t1;}
{int t1=X[atx(r2)];y0=t1;}
{int t1=y0;X[0x2cb2c]=t1;}
goto L2815c;
L2818c:;{r2=(r2+n2)&0xffffff;} E2817f:if(--lc2817f>0)goto L28181;
L2818d:;{int t1=X[0x2c985];a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;}
if((fz<0)!=fv)goto L128;
{int t1=X[0x2c9be];a=(i64)(t1)<<32;}
{int t1=X[0x2cb2a];b=(i64)(t1)<<32;}
{fz=fe=a;fv=0;x0=4194304;}
if(fz!=0){b=((i64)x0<<32);}

{int t1=lim(b);X[0x2cb2a]=t1;}
{y0=-1048576;}
{SPILL;f_280f9_1(S);FILL;}
{y0=0;}
{SPILL;f_280f9_1(S);FILL;}
{y0=2097152;}
{SPILL;f_280f9_1(S);FILL;}
{y0=3342336;}
{SPILL;f_280f9_1(S);FILL;}
{y0=65536;}
{SPILL;f_280f9_1(S);FILL;}
{int t1=X[0x2cb30];y0=t1;}
{SPILL;f_280f9_1(S);FILL;}
{int t1=X[0x2cb2b];y0=t1;}
{SPILL;f_280f9_1(S);FILL;}
{int t1=X[0x2cb2a];y0=t1;}
{SPILL;f_280f9_1(S);FILL;}
{int t1=X[0x2cb2c];y0=t1;}
{SPILL;f_280f9_1(S);FILL;}
{int t1=X[0x2cb2d];y0=t1;}
{SPILL;f_280f9_1(S);FILL;}
{y0=-589824;}
{SPILL;f_280f9_1(S);FILL;}
SPILL;return;
L298c1:;{int t1=lim(a);fz=fe=a;fv=0;X[0x2cca8]=t1;}
if(fz==0)goto L128;
{x0=4718592;}
{a=((i64)y0*x0<<9);fv=0;fz=fe=a;x0=3670016;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{SPILL;f_2c1_1(S);FILL;}
{int t1=lim(a);x0=t1;}
{int t1=lim(a);y0=t1;}
{a=((i64)y0*x0<<9);fv=0;fz=fe=a;}

{int t1=lim(a);X[0x2cca8]=t1;}
goto L28158;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.n2=n2;S.m0=m0;S.m1=m1;S.m2=m2;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;n2=S.n2;m0=S.m0;m1=S.m1;m2=S.m2;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_298d0_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 n2=S.n2;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc2817f=0;
goto L298d0;
L128:;SPILL;return;
L280e4:;{int t1=X[0x2c985];a=(i64)(t1)<<32;}
{int t1=X[0x2c9be];fz=fe=a;fv=0;a=(i64)(t1)<<32;}
if((fz<0)!=fv)goto L128;
{int t1=X[0x2c9bd];fz=fe=a;fv=0;a=(i64)(t1)<<32;}
{u32 t1=r1;{u32&r=t1;r=(r-0x3f)&0xffffff;}int t2=X[atx(t1)];x1=t2;}
if(fz==0){a=((i64)x1<<32);}
{{u64 q=a;b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{int t1=y0;X[0x2c983]=t1;}
{int t1=lim(b);y0=t1;}
{SPILL;f_280f9_1(S);FILL;}
{a=((i64)y1<<32);}
{int t1=y1;fz=fe=a;fv=0;y0=t1;}
if((fz<0)==fv){SPILL;f_280f9_1(S);FILL;}
{int t1=X[0x2c983];y0=t1;}
goto L280f9;
L280f9:;{a=((i64)y0<<32);x0=-786432;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x0=-720896;}
if(fz==0)goto L28107;
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x0=-524288;}
if(fz==0)goto L28107;
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x0=0;}
if((fz<0)==fv)goto L28107;
{int t1=x0;X[0x2c9b8]=t1;}
{int t1=X[0x2c9ba];x1=t1;}
{int t1=lim(a);{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;X[0x2c9ba]=t1;}
if(fz==0)goto L128;
L28107:;{int t1=X[0x2c9b6];a=0;fz=fe=0;fv=0;r0=(t1)&0xffffff;}
{m0=(319)&0xffffff;}


{int t1=y0;u32 t2=r0;r0=modu(r0,sx(1),0x13f);X[tox(t2)]=t1;}
{int t1=sx(r0);X[0x2c9b6]=t1;}
{int t1=sx(m1);m0=(t1)&0xffffff;}
{int v=S.pread(0xffffc2);fc=v>>1&1;}
SPILL;return;
L28158:;{int t1=X[0x2f0c3];a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;}
if(fz==0)goto L128;
L2815c:;{int t1=X[0x2f026];a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;}
if(fz==0)goto L128;
{int t1=X[0x2cb2b];a=(i64)(t1)<<32;}
{x0=7405568;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz!=0&&(fz<0)==fv))goto L2817a;
if(fz==0)goto L2816e;
if((fz<0)!=fv)goto L28167;
L28167:;{int t1=X[0x2eff0];a=(i64)(t1)<<32;}
{int t1=X[0x2cb29];fz=fe=a;fv=0;r1=(t1)&0xffffff;}
if(fz==0)goto L2818d;
{b=(i64)(-5242880)<<32;}
goto L28175;
L2816e:;{int t1=X[0x2eff2];a=(i64)(t1)<<32;}
{int t1=X[0x2cb29];fz=fe=a;fv=0;r1=(t1)&0xffffff;}
if(fz==0)goto L2818d;
{b=(i64)(-6291456)<<32;}
goto L28175;
L28175:;{int t1=X[0x2cb2c];y1=t1;}
{int t1=X[0x2cb2d];y0=t1;}
goto L280e4;
L2817a:;{r2=(192662)&0xffffff;}
{int t1=X[0x2cb2c];y1=t1;}
{n2=(2)&0xffffff;}
lc2817f=11;if(!lc2817f)goto L2818d;
L28181:;{u32 t1=r2;int t2=X[atx(t1)];r2=(r2+1)&0xffffff;a=(i64)(t2)<<32;}
{{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0)goto L2818c;
lc2817f=1;
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2+1)&0xffffff;y0=t2;}
{int t1=y0;X[0x2cb2b]=t1;}
{int t1=X[atx(r2)];y0=t1;}
{int t1=y0;X[0x2cb2c]=t1;}
goto L2815c;
L2818c:;{r2=(r2+n2)&0xffffff;} E2817f:if(--lc2817f>0)goto L28181;
L2818d:;{int t1=X[0x2c985];a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;}
if((fz<0)!=fv)goto L128;
{int t1=X[0x2c9be];a=(i64)(t1)<<32;}
{int t1=X[0x2cb2a];b=(i64)(t1)<<32;}
{fz=fe=a;fv=0;x0=4194304;}
if(fz!=0){b=((i64)x0<<32);}

{int t1=lim(b);X[0x2cb2a]=t1;}
{y0=-1048576;}
{SPILL;f_280f9_1(S);FILL;}
{y0=0;}
{SPILL;f_280f9_1(S);FILL;}
{y0=2097152;}
{SPILL;f_280f9_1(S);FILL;}
{y0=3342336;}
{SPILL;f_280f9_1(S);FILL;}
{y0=65536;}
{SPILL;f_280f9_1(S);FILL;}
{int t1=X[0x2cb30];y0=t1;}
{SPILL;f_280f9_1(S);FILL;}
{int t1=X[0x2cb2b];y0=t1;}
{SPILL;f_280f9_1(S);FILL;}
{int t1=X[0x2cb2a];y0=t1;}
{SPILL;f_280f9_1(S);FILL;}
{int t1=X[0x2cb2c];y0=t1;}
{SPILL;f_280f9_1(S);FILL;}
{int t1=X[0x2cb2d];y0=t1;}
{SPILL;f_280f9_1(S);FILL;}
{y0=-589824;}
{SPILL;f_280f9_1(S);FILL;}
SPILL;return;
L298d0:;{SPILL;f_2c1_1(S);FILL;}
{{i64 s=a;int n=2;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}

{int t1=lim(a);X[0x2ccaa]=t1;}
goto L28158;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_298d7_2(State& S){
i64 a=S.a;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;

{int t1=lim(a);X[0x2cca9]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_298db_2(State& S){
i64 a=S.a;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;

{fz=fe=a;fv=0;}
if(fz==0)goto L298e1;
{int v=S.pread(0xffffbd);fc=v>>5&1;}
SPILL;return;
L298e1:;{int v=S.pread(0xffffbd);fc=v>>5&1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.r0=r0;S.m0=m0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;r0=S.r0;m0=S.m0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_298e4(State& S){
i64 a=S.a;u32 r0=S.r0;u32 m0=S.m0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{a=0;fz=fe=0;fv=0;r0=(240640)&0xffffff;}
for(int q=256;q>0;q--){{int t1=lim(a);u32 t2=r0;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;}}
{int v=S.pread(0xffffbe);fc=v>>5&1;}
{int v=S.pread(0xffffbd);fc=v>>5&1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.x1=x1;S.y0=y0;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;x1=S.x1;y0=S.y0;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_298ed_1(State& S){
i64 a=S.a;int x0=S.x0;int x1=S.x1;int y0=S.y0;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc29916=0;int lc298fd=0;
goto L298ed;
L128:;SPILL;return;
L298ed:;{int t1=Y[0x8e2];a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;}
if(fz==0)goto L128;
{m0=(2)&0xffffff;}
{m1=(2)&0xffffff;}
{m4=(6)&0xffffff;}
{r2=(240640)&0xffffff;}
{r4=(183472)&0xffffff;}
{int t1=X[0x2ccbb];r0=(t1)&0xffffff;}
{int t1=X[0x2ccbf];r1=(t1)&0xffffff;}
{int t1=X[atx(r2)];u32 t2=r4;int t3=X[aty(t2)];r4=modu(r4,sx(1),0x6);x1=t1;y0=t3;}
lc298fd=128;if(!lc298fd)goto L29909;
L298ff:;{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r0=modu(r0,sx(1),0x2);r4=modu(r4,sx(1),0x6);a=((i64)x1*y0<<9);fv=0;fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r0=modu(r0,sx(1),0x2);r4=modu(r4,sx(1),0x6);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{int t1=X[atx(r0)];u32 t2=r4;int t3=X[aty(t2)];r4=modu(r4,sx(1),0x6);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t1;y0=t3;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r1=modu(r1,sx(1),0x2);r4=modu(r4,sx(1),0x6);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r1=modu(r1,sx(1),0x2);r4=modu(r4,sx(1),0x6);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{int t1=X[atx(r1)];u32 t2=r4;int t3=X[aty(t2)];r4=modu(r4,sx(1),0x6);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t1;y0=t3;}
{int t1=x1;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;X[tox(r0)]=t1;}
{int t1=X[atx(r2)];u32 t2=r4;int t3=X[aty(t2)];r4=modu(r4,sx(1),0x6);x1=t1;y0=t3;}
{int t1=lim(a);X[tox(r1)]=t1;}
{int t1=lim(a);u32 t2=r2;r2=(r2+1)&0xffffff;X[tox(t2)]=t1;} E298fd:if(--lc298fd>0)goto L298ff;
L29909:;{int t1=sx(r0);X[0x2ccbb]=t1;}
{int t1=sx(r1);X[0x2ccbf]=t1;}
{r2=(240768)&0xffffff;}
{r4=(183472)&0xffffff;}
{int t1=X[0x2ccc3];r0=(t1)&0xffffff;}
{int t1=X[0x2ccc7];r1=(t1)&0xffffff;}
{int t1=X[atx(r2)];u32 t2=r4;int t3=X[aty(t2)];r4=modu(r4,sx(1),0x6);x1=t1;y0=t3;}
lc29916=128;if(!lc29916)goto L29922;
L29918:;{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r0=modu(r0,sx(1),0x2);r4=modu(r4,sx(1),0x6);a=((i64)x1*y0<<9);fv=0;fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r0=modu(r0,sx(1),0x2);r4=modu(r4,sx(1),0x6);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{int t1=X[atx(r0)];u32 t2=r4;int t3=X[aty(t2)];r4=modu(r4,sx(1),0x6);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t1;y0=t3;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r1=modu(r1,sx(1),0x2);r4=modu(r4,sx(1),0x6);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r1=modu(r1,sx(1),0x2);r4=modu(r4,sx(1),0x6);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{int t1=X[atx(r1)];u32 t2=r4;int t3=X[aty(t2)];r4=modu(r4,sx(1),0x6);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t1;y0=t3;}
{int t1=x1;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;X[tox(r0)]=t1;}
{int t1=X[atx(r2)];u32 t2=r4;int t3=X[aty(t2)];r4=modu(r4,sx(1),0x6);x1=t1;y0=t3;}
{int t1=lim(a);X[tox(r1)]=t1;}
{int t1=lim(a);u32 t2=r2;r2=(r2+1)&0xffffff;X[tox(t2)]=t1;} E29916:if(--lc29916>0)goto L29918;
L29922:;{int t1=sx(r0);X[0x2ccc3]=t1;}
{int t1=sx(r1);X[0x2ccc7]=t1;}
{int t1=sx(m2);m0=(t1)&0xffffff;}
{int t1=sx(m2);m1=(t1)&0xffffff;}
{int t1=sx(m2);m4=(t1)&0xffffff;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r1=r1;S.r2=r2;S.r6=r6;S.m1=m1;S.m2=m2;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r1=S.r1;r2=S.r2;r6=S.r6;m1=S.m1;m2=S.m2;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2992a_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r1=S.r1;u32 r2=S.r2;u32 r6=S.r6;u32 m1=S.m1;u32 m2=S.m2;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc29935=0;
{u32 t1=r1;{u32&r=t1;r=(r-0x38)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{x0=4194304;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{SPILL;f_153_2(S);FILL;}
{x0=524288;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{int t1=X[aty(r6)];y1=t1;}
{int t1=lim(a);x1=t1;}
{int t1=X[0x2cac3];b=((i64)y1*x1<<9);fv=0;fz=fe=b;y0=t1;}
lc29935=y0&0xffffff;if(!lc29935)goto L2993b;
L29937:;{{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{int t1=X[aty(r6)];y1=t1;}
{int t1=lim(a);int t2=lim(b);u32 t3=r6;r6=agu(r6,sx(1),m6);x0=t1;X[toy(t3)]=t2;}
{b=((i64)x0*y1<<9);fv=0;fz=fe=b;} E29935:if(--lc29935>0)goto L29937;
L2993b:;{x0=0;}
{int t1=lim(b);u32 t2=r6;r6=agu(r6,sx(1),m6);X[toy(t2)]=t1;}
{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r+0xa)&0xffffff;}X[tox(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r1=r1;S.r2=r2;S.r6=r6;S.m1=m1;S.m2=m2;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r1=S.r1;r2=S.r2;r6=S.r6;m1=S.m1;m2=S.m2;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2992a_7(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r1=S.r1;u32 r2=S.r2;u32 r6=S.r6;u32 m1=S.m1;u32 m2=S.m2;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc29935=0;
{u32 t1=r1;{u32&r=t1;r=(r-0x38)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{x0=4194304;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{SPILL;f_153_2(S);FILL;}
{x0=524288;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{int t1=X[aty(r6)];y1=t1;}
{int t1=lim(a);x1=t1;}
{int t1=X[0x2cac3];b=((i64)y1*x1<<9);fv=0;fz=fe=b;y0=t1;}
lc29935=y0&0xffffff;if(!lc29935)goto L2993b;
L29937:;{{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{int t1=X[aty(r6)];y1=t1;}
{int t1=lim(a);int t2=lim(b);u32 t3=r6;r6=modu(r6,sx(1),0x2);x0=t1;X[toy(t3)]=t2;}
{b=((i64)x0*y1<<9);fv=0;fz=fe=b;} E29935:if(--lc29935>0)goto L29937;
L2993b:;{x0=0;}
{int t1=lim(b);u32 t2=r6;r6=modu(r6,sx(1),0x2);X[toy(t2)]=t1;}
{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r+0xa)&0xffffff;}X[tox(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r6=r6;S.m1=m1;S.m2=m2;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r6=S.r6;m1=S.m1;m2=S.m2;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2993f_1(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r6=S.r6;u32 m1=S.m1;u32 m2=S.m2;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L2993f;
L128:;SPILL;return;
L2993f:;{int t1=Y[0x3];r2=(t1)&0xffffff;}
{u32 t1=r1;{u32&r=t1;r=(r-0xd)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{fz=fe=b;fv=0;a=(i64)(8323072)<<32;}
{int t1=lim(b);x0=t1;}
if((fz<0)==fv){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=b;fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
{fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;}
{SPILL;f_2c6_1(S);FILL;}
{int t1=lim(a);u32 t2=r2;{u32&r=t2;r=(r+0x5)&0xffffff;}X[tox(t2)]=t1;}
{int t1=X[0x2cc1c];b=(i64)(t1)<<32;}
{int t1=X[0x4],t2=Y[0x4];fz=fe=b;fv=0;y1=t1;y0=t2;}
if((fz==0||(fz<0)!=fv))goto L128;
{u32 t1=r1;{u32&r=t1;r=(r-0x38)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{x0=4194304;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{{i64 s=b;int n=8;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
if(fz==0)goto L128;
{int t1=lim(b);Y[0x8]=t1;}
{r6=(183532)&0xffffff;}
{m6=(2)&0xffffff;}
{x0=1;}
{int t1=x0;X[0x2cac3]=t1;}
{int t1=x0;X[0x2cac4]=t1;}
{x0=4194304;}
{int t1=x0;X[0x2cac5]=t1;}
{SPILL;f_3b800_7(S);FILL;}
{m6=(127)&0xffffff;}
{SPILL;f_2847a_1(S);FILL;}
{int t1=X[0x3];r0=(t1)&0xffffff;}
{int t1=Y[0x3];r2=(t1)&0xffffff;}
{int t1=X[0x1];r1=(t1)&0xffffff;}
{int t1=Y[0x1];r4=(t1)&0xffffff;}
{int t1=X[0x4],t2=Y[0x4];y1=t1;y0=t2;}
{x0=8323072;}
{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r+0xa)&0xffffff;}X[tox(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.r4=r4;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;r4=S.r4;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2996b_2(State& S){
i64 a=S.a;u32 r4=S.r4;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{set1(a,(int)(a>>32)&(131072));fz=sx(a>>32);fv=0;}

{S.ret=0x2996f;SPILL;f_dc0_2(S);if(S.skip){S.skip=0;return;}FILL;}
{int t1=lim(a);u32 t2=r4;{u32&r=t2;r=(r-0xf)&0xffffff;}X[toy(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.r4=r4;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;r4=S.r4;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2996d_2(State& S){
i64 a=S.a;u32 r4=S.r4;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;

{S.ret=0x2996f;SPILL;f_dc0_2(S);if(S.skip){S.skip=0;return;}FILL;}
{int t1=lim(a);u32 t2=r4;{u32&r=t2;r=(r-0xf)&0xffffff;}X[toy(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.x1=x1;S.y1=y1;S.r1=r1;S.r4=r4;S.m1=m1;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;x1=S.x1;y1=S.y1;r1=S.r1;r4=S.r4;m1=S.m1;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_29971_2(State& S){
i64 a=S.a;int x0=S.x0;int x1=S.x1;int y1=S.y1;u32 r1=S.r1;u32 r4=S.r4;u32 m1=S.m1;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L29971;
L128:;SPILL;return;
L29971:;{S.ret=0x29972;SPILL;f_dc0_2(S);if(S.skip){S.skip=0;return;}FILL;}
{fz=fe=a;fv=0;}
if(fz==0){S.ret=0x29974;SPILL;f_db0_2(S);if(S.skip){S.skip=0;return;}FILL;}
{fz=fe=a;fv=0;x0=8323072;}
if(fz==0){a=((i64)x0<<32);}
{{u64 q=((i64)65536<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz==0||(fz<0)!=fv)){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{SPILL;f_2bef3_2(S);FILL;}
goto L29985;
L29985:;{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r-0x11)&0xffffff;}X[tox(t2)]=t1;}
goto L2999a;
L2999a:;{u32 t1=r1;{u32&r=t1;r=(r-0x11)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{SPILL;f_2c1_1(S);FILL;}
{int t1=lim(a);y1=t1;}
{u32 t1=r4;{u32&r=t1;r=(r-0x11)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{SPILL;f_2c1_1(S);FILL;}
{int t1=lim(a);x0=t1;}
{a=((i64)x0*y1<<9);fv=0;fz=fe=a;}

{int t1=lim(a);y1=t1;}
{u32 t1=r1;{u32&r=t1;r=(r-0xf)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{SPILL;f_2d2_2(S);FILL;}
{int t1=lim(a);x0=t1;}
{a=((i64)x0*y1<<9);fv=0;fz=fe=a;}

{int t1=lim(a);y1=t1;}
{u32 t1=r1;{u32&r=t1;r=(r-0x10)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{SPILL;f_2c1_1(S);FILL;}
{int t1=lim(a);x0=t1;}
{a=((i64)x0*y1<<9);fv=0;fz=fe=a;}
{x0=5930746;}
{int t1=lim(a);y1=t1;}
{u32 t1=r4;{u32&r=t1;r=(r+0x2a)&0xffffff;}int t2=X[aty(t1)];x1=t2;}
{int v=x1;fc=v>>22&1;}
if(!fc){i64 z=fz,e=fe;int v=fv,c=fc;a=((i64)x0*y1<<9);fv=0;fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
{x0=5930746;}
{int t1=lim(a);y1=t1;}
{a=((i64)x0*y1<<9);fv=0;fz=fe=a;}

{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r-0xe)&0xffffff;}X[tox(t2)]=t1;}
goto L2aa83;
L2aa83:;{u32 t1=r1;{u32&r=t1;r=(r+0x30)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{bool c=(x0>>20&1)==0;if(c)goto L128;}
{u32 t1=r1;{u32&r=t1;r=(r-0xe)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=x0;u32 t2=r1;{u32&r=t2;r=(r+0x31)&0xffffff;}X[tox(t2)]=t1;}
{x0=2097152;}
{int t1=x0;u32 t2=r1;{u32&r=t2;r=(r-0xe)&0xffffff;}X[tox(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y1=y1;S.r1=r1;S.r4=r4;S.m1=m1;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y1=S.y1;r1=S.r1;r4=S.r4;m1=S.m1;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2997c_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y1=S.y1;u32 r1=S.r1;u32 r4=S.r4;u32 m1=S.m1;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L2997c;
L128:;SPILL;return;
L2997c:;{S.ret=0x2997d;SPILL;f_db0_2(S);if(S.skip){S.skip=0;return;}FILL;}
{u32 t1=r4;{u32&r=t1;r=(r-0xf)&0xffffff;}int t2=X[aty(t1)];b=(i64)(t2)<<32;}
{int t1=sx(r1);fz=fe=b;fv=0;X[0x2c98d]=t1;}
if(fz==0)goto L128;
{int t1=X[0x2efe2];b=(i64)(t1)<<32;}
{fz=fe=b;fv=0;}
if(fz==0)goto L128;
{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r-0x11)&0xffffff;}X[tox(t2)]=t1;}
goto L2999a;
L2999a:;{u32 t1=r1;{u32&r=t1;r=(r-0x11)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{SPILL;f_2c1_1(S);FILL;}
{int t1=lim(a);y1=t1;}
{u32 t1=r4;{u32&r=t1;r=(r-0x11)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{SPILL;f_2c1_1(S);FILL;}
{int t1=lim(a);x0=t1;}
{a=((i64)x0*y1<<9);fv=0;fz=fe=a;}

{int t1=lim(a);y1=t1;}
{u32 t1=r1;{u32&r=t1;r=(r-0xf)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{SPILL;f_2d2_2(S);FILL;}
{int t1=lim(a);x0=t1;}
{a=((i64)x0*y1<<9);fv=0;fz=fe=a;}

{int t1=lim(a);y1=t1;}
{u32 t1=r1;{u32&r=t1;r=(r-0x10)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{SPILL;f_2c1_1(S);FILL;}
{int t1=lim(a);x0=t1;}
{a=((i64)x0*y1<<9);fv=0;fz=fe=a;}
{x0=5930746;}
{int t1=lim(a);y1=t1;}
{u32 t1=r4;{u32&r=t1;r=(r+0x2a)&0xffffff;}int t2=X[aty(t1)];x1=t2;}
{int v=x1;fc=v>>22&1;}
if(!fc){i64 z=fz,e=fe;int v=fv,c=fc;a=((i64)x0*y1<<9);fv=0;fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
{x0=5930746;}
{int t1=lim(a);y1=t1;}
{a=((i64)x0*y1<<9);fv=0;fz=fe=a;}

{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r-0xe)&0xffffff;}X[tox(t2)]=t1;}
goto L2aa83;
L2aa83:;{u32 t1=r1;{u32&r=t1;r=(r+0x30)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{bool c=(x0>>20&1)==0;if(c)goto L128;}
{u32 t1=r1;{u32&r=t1;r=(r-0xe)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=x0;u32 t2=r1;{u32&r=t2;r=(r+0x31)&0xffffff;}X[tox(t2)]=t1;}
{x0=2097152;}
{int t1=x0;u32 t2=r1;{u32&r=t2;r=(r-0xe)&0xffffff;}X[tox(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y1=y1;S.r1=r1;S.r4=r4;S.m1=m1;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y1=S.y1;r1=S.r1;r4=S.r4;m1=S.m1;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_29987_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y1=S.y1;u32 r1=S.r1;u32 r4=S.r4;u32 m1=S.m1;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L29987;
L128:;SPILL;return;
L29987:;{int t1=X[0x2f0c1];b=(i64)(t1)<<32;}
{fz=fe=b;fv=0;x0=8323072;}
if(fz!=0){a=((i64)x0<<32);}
{u32 t1=r4;{u32&r=t1;r=(r-0xf)&0xffffff;}int t2=X[aty(t1)];b=(i64)(t2)<<32;}
{int t1=sx(r1);fz=fe=b;fv=0;X[0x2c98d]=t1;}
if(fz==0)goto L128;
{int t1=X[0x2efe2];b=(i64)(t1)<<32;}
{fz=fe=b;fv=0;}
if(fz==0)goto L128;
{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r-0x10)&0xffffff;}X[tox(t2)]=t1;}
goto L2999a;
L2999a:;{u32 t1=r1;{u32&r=t1;r=(r-0x11)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{SPILL;f_2c1_1(S);FILL;}
{int t1=lim(a);y1=t1;}
{u32 t1=r4;{u32&r=t1;r=(r-0x11)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{SPILL;f_2c1_1(S);FILL;}
{int t1=lim(a);x0=t1;}
{a=((i64)x0*y1<<9);fv=0;fz=fe=a;}

{int t1=lim(a);y1=t1;}
{u32 t1=r1;{u32&r=t1;r=(r-0xf)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{SPILL;f_2d2_2(S);FILL;}
{int t1=lim(a);x0=t1;}
{a=((i64)x0*y1<<9);fv=0;fz=fe=a;}

{int t1=lim(a);y1=t1;}
{u32 t1=r1;{u32&r=t1;r=(r-0x10)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{SPILL;f_2c1_1(S);FILL;}
{int t1=lim(a);x0=t1;}
{a=((i64)x0*y1<<9);fv=0;fz=fe=a;}
{x0=5930746;}
{int t1=lim(a);y1=t1;}
{u32 t1=r4;{u32&r=t1;r=(r+0x2a)&0xffffff;}int t2=X[aty(t1)];x1=t2;}
{int v=x1;fc=v>>22&1;}
if(!fc){i64 z=fz,e=fe;int v=fv,c=fc;a=((i64)x0*y1<<9);fv=0;fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
{x0=5930746;}
{int t1=lim(a);y1=t1;}
{a=((i64)x0*y1<<9);fv=0;fz=fe=a;}

{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r-0xe)&0xffffff;}X[tox(t2)]=t1;}
goto L2aa83;
L2aa83:;{u32 t1=r1;{u32&r=t1;r=(r+0x30)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{bool c=(x0>>20&1)==0;if(c)goto L128;}
{u32 t1=r1;{u32&r=t1;r=(r-0xe)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=x0;u32 t2=r1;{u32&r=t2;r=(r+0x31)&0xffffff;}X[tox(t2)]=t1;}
{x0=2097152;}
{int t1=x0;u32 t2=r1;{u32&r=t2;r=(r-0xe)&0xffffff;}X[tox(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.x1=x1;S.y1=y1;S.r1=r1;S.r4=r4;S.m1=m1;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;x1=S.x1;y1=S.y1;r1=S.r1;r4=S.r4;m1=S.m1;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_29995_2(State& S){
i64 a=S.a;int x0=S.x0;int x1=S.x1;int y1=S.y1;u32 r1=S.r1;u32 r4=S.r4;u32 m1=S.m1;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L29995;
L128:;SPILL;return;
L29995:;{int t1=lim(a);u32 t2=r4;{u32&r=t2;r=(r-0x11)&0xffffff;}X[toy(t2)]=t1;}
goto L2999a;
L2999a:;{u32 t1=r1;{u32&r=t1;r=(r-0x11)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{SPILL;f_2c1_1(S);FILL;}
{int t1=lim(a);y1=t1;}
{u32 t1=r4;{u32&r=t1;r=(r-0x11)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{SPILL;f_2c1_1(S);FILL;}
{int t1=lim(a);x0=t1;}
{a=((i64)x0*y1<<9);fv=0;fz=fe=a;}

{int t1=lim(a);y1=t1;}
{u32 t1=r1;{u32&r=t1;r=(r-0xf)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{SPILL;f_2d2_2(S);FILL;}
{int t1=lim(a);x0=t1;}
{a=((i64)x0*y1<<9);fv=0;fz=fe=a;}

{int t1=lim(a);y1=t1;}
{u32 t1=r1;{u32&r=t1;r=(r-0x10)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{SPILL;f_2c1_1(S);FILL;}
{int t1=lim(a);x0=t1;}
{a=((i64)x0*y1<<9);fv=0;fz=fe=a;}
{x0=5930746;}
{int t1=lim(a);y1=t1;}
{u32 t1=r4;{u32&r=t1;r=(r+0x2a)&0xffffff;}int t2=X[aty(t1)];x1=t2;}
{int v=x1;fc=v>>22&1;}
if(!fc){i64 z=fz,e=fe;int v=fv,c=fc;a=((i64)x0*y1<<9);fv=0;fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
{x0=5930746;}
{int t1=lim(a);y1=t1;}
{a=((i64)x0*y1<<9);fv=0;fz=fe=a;}

{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r-0xe)&0xffffff;}X[tox(t2)]=t1;}
goto L2aa83;
L2aa83:;{u32 t1=r1;{u32&r=t1;r=(r+0x30)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{bool c=(x0>>20&1)==0;if(c)goto L128;}
{u32 t1=r1;{u32&r=t1;r=(r-0xe)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=x0;u32 t2=r1;{u32&r=t2;r=(r+0x31)&0xffffff;}X[tox(t2)]=t1;}
{x0=2097152;}
{int t1=x0;u32 t2=r1;{u32&r=t2;r=(r-0xe)&0xffffff;}X[tox(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.x1=x1;S.y1=y1;S.r1=r1;S.r4=r4;S.m1=m1;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;x1=S.x1;y1=S.y1;r1=S.r1;r4=S.r4;m1=S.m1;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_29997_2(State& S){
i64 a=S.a;int x0=S.x0;int x1=S.x1;int y1=S.y1;u32 r1=S.r1;u32 r4=S.r4;u32 m1=S.m1;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L29997;
L128:;SPILL;return;
L29997:;{S.ret=0x29998;SPILL;f_dc0_2(S);if(S.skip){S.skip=0;return;}FILL;}
{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r-0xf)&0xffffff;}X[tox(t2)]=t1;}
goto L2999a;
L2999a:;{u32 t1=r1;{u32&r=t1;r=(r-0x11)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{SPILL;f_2c1_1(S);FILL;}
{int t1=lim(a);y1=t1;}
{u32 t1=r4;{u32&r=t1;r=(r-0x11)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{SPILL;f_2c1_1(S);FILL;}
{int t1=lim(a);x0=t1;}
{a=((i64)x0*y1<<9);fv=0;fz=fe=a;}

{int t1=lim(a);y1=t1;}
{u32 t1=r1;{u32&r=t1;r=(r-0xf)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{SPILL;f_2d2_2(S);FILL;}
{int t1=lim(a);x0=t1;}
{a=((i64)x0*y1<<9);fv=0;fz=fe=a;}

{int t1=lim(a);y1=t1;}
{u32 t1=r1;{u32&r=t1;r=(r-0x10)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{SPILL;f_2c1_1(S);FILL;}
{int t1=lim(a);x0=t1;}
{a=((i64)x0*y1<<9);fv=0;fz=fe=a;}
{x0=5930746;}
{int t1=lim(a);y1=t1;}
{u32 t1=r4;{u32&r=t1;r=(r+0x2a)&0xffffff;}int t2=X[aty(t1)];x1=t2;}
{int v=x1;fc=v>>22&1;}
if(!fc){i64 z=fz,e=fe;int v=fv,c=fc;a=((i64)x0*y1<<9);fv=0;fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
{x0=5930746;}
{int t1=lim(a);y1=t1;}
{a=((i64)x0*y1<<9);fv=0;fz=fe=a;}

{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r-0xe)&0xffffff;}X[tox(t2)]=t1;}
goto L2aa83;
L2aa83:;{u32 t1=r1;{u32&r=t1;r=(r+0x30)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{bool c=(x0>>20&1)==0;if(c)goto L128;}
{u32 t1=r1;{u32&r=t1;r=(r-0xe)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=x0;u32 t2=r1;{u32&r=t2;r=(r+0x31)&0xffffff;}X[tox(t2)]=t1;}
{x0=2097152;}
{int t1=x0;u32 t2=r1;{u32&r=t2;r=(r-0xe)&0xffffff;}X[tox(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.x1=x1;S.y1=y1;S.r1=r1;S.r4=r4;S.m1=m1;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;x1=S.x1;y1=S.y1;r1=S.r1;r4=S.r4;m1=S.m1;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2999a_2(State& S){
i64 a=S.a;int x0=S.x0;int x1=S.x1;int y1=S.y1;u32 r1=S.r1;u32 r4=S.r4;u32 m1=S.m1;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L2999a;
L128:;SPILL;return;
L2999a:;{u32 t1=r1;{u32&r=t1;r=(r-0x11)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{SPILL;f_2c1_1(S);FILL;}
{int t1=lim(a);y1=t1;}
{u32 t1=r4;{u32&r=t1;r=(r-0x11)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{SPILL;f_2c1_1(S);FILL;}
{int t1=lim(a);x0=t1;}
{a=((i64)x0*y1<<9);fv=0;fz=fe=a;}

{int t1=lim(a);y1=t1;}
{u32 t1=r1;{u32&r=t1;r=(r-0xf)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{SPILL;f_2d2_2(S);FILL;}
{int t1=lim(a);x0=t1;}
{a=((i64)x0*y1<<9);fv=0;fz=fe=a;}

{int t1=lim(a);y1=t1;}
{u32 t1=r1;{u32&r=t1;r=(r-0x10)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{SPILL;f_2c1_1(S);FILL;}
{int t1=lim(a);x0=t1;}
{a=((i64)x0*y1<<9);fv=0;fz=fe=a;}
{x0=5930746;}
{int t1=lim(a);y1=t1;}
{u32 t1=r4;{u32&r=t1;r=(r+0x2a)&0xffffff;}int t2=X[aty(t1)];x1=t2;}
{int v=x1;fc=v>>22&1;}
if(!fc){i64 z=fz,e=fe;int v=fv,c=fc;a=((i64)x0*y1<<9);fv=0;fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
{x0=5930746;}
{int t1=lim(a);y1=t1;}
{a=((i64)x0*y1<<9);fv=0;fz=fe=a;}

{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r-0xe)&0xffffff;}X[tox(t2)]=t1;}
goto L2aa83;
L2aa83:;{u32 t1=r1;{u32&r=t1;r=(r+0x30)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{bool c=(x0>>20&1)==0;if(c)goto L128;}
{u32 t1=r1;{u32&r=t1;r=(r-0xe)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=x0;u32 t2=r1;{u32&r=t2;r=(r+0x31)&0xffffff;}X[tox(t2)]=t1;}
{x0=2097152;}
{int t1=x0;u32 t2=r1;{u32&r=t2;r=(r-0xe)&0xffffff;}X[tox(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.r4=r4;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;r4=S.r4;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_299bc_2(State& S){
i64 a=S.a;int x0=S.x0;u32 r4=S.r4;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{S.ret=0x299bd;SPILL;f_dc0_2(S);if(S.skip){S.skip=0;return;}FILL;}
{fz=fe=a;fv=0;}
if(fz==0)goto L299c9;
{fz=fe=a;fv=0;x0=4194304;}
if(fz==0){a=((i64)x0<<32);}
{{u64 q=((i64)65536<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz==0||(fz<0)!=fv)){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{SPILL;f_13b_2(S);FILL;}
{int v=sx(a>>32);fc=v>>0&1;set1(a,sx(v|0x1));}

{int t1=lim(a);u32 t2=r4;{u32&r=t2;r=(r-0xe)&0xffffff;}X[toy(t2)]=t1;}
SPILL;return;
L299c9:;{x0=0;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r-0xe)&0xffffff;}X[toy(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.y0=y0;S.r4=r4;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;y0=S.y0;r4=S.r4;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_299cc_2(State& S){
i64 a=S.a;int x0=S.x0;int y0=S.y0;u32 r4=S.r4;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{u32 t1=r4;{u32&r=t1;r=(r-0xe)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{bool c=(x0>>0&1)==0;if(c)goto L299d0;}
{S.ret=0x299d0;SPILL;f_db0_2(S);if(S.skip){S.skip=0;return;}FILL;}
L299d0:;{SPILL;f_13b_2(S);FILL;}
{int t1=lim(a);y0=t1;}
{int v=y0;fc=v>>0&1;y0=sx(v&~0x1);}

{int t1=y0;u32 t2=r4;{u32&r=t2;r=(r-0xe)&0xffffff;}X[toy(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.r1=r1;S.m1=m1;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;r1=S.r1;m1=S.m1;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_299d6_2(State& S){
i64 a=S.a;u32 r1=S.r1;u32 m1=S.m1;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{SPILL;f_13b_2(S);FILL;}
{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r-0xd)&0xffffff;}X[tox(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.r4=r4;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;r4=S.r4;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_299d9_2(State& S){
i64 a=S.a;u32 r4=S.r4;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{SPILL;f_13b_2(S);FILL;}
{int t1=lim(a);u32 t2=r4;{u32&r=t2;r=(r-0xd)&0xffffff;}X[toy(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.r1=r1;S.m1=m1;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;r1=S.r1;m1=S.m1;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_299dc_2(State& S){
i64 a=S.a;u32 r1=S.r1;u32 m1=S.m1;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{SPILL;f_149_1(S);FILL;}
{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r-0xc)&0xffffff;}X[tox(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.r4=r4;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;r4=S.r4;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_299df_2(State& S){
i64 a=S.a;u32 r4=S.r4;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{SPILL;f_140_1(S);FILL;}
{int t1=lim(a);u32 t2=r4;{u32&r=t2;r=(r-0xc)&0xffffff;}X[toy(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.r6=r6;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;r6=S.r6;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_299e2_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 r6=S.r6;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc299ff=0;
{u32 t1=r4;{u32&r=t1;r=(r-0xa)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{r4=(13)&0xffffff;}
{int t1=sx(r6);r5=(t1)&0xffffff;}
{int t1=sx(r6);r0=(t1)&0xffffff;}
{u32 t1=r1;{u32&r=t1;r=(r-0x8)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=lim(a);X[toy(r4)]=t1;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r+0x1)&0xffffff;}X[toy(t2)]=t1;}
{u32 t1=r1;{u32&r=t1;r=(r-0xa)&0xffffff;}int t2=X[atx(t1)];x1=t2;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;a=(i64)(t2)<<32;}
{{i64 s=a;int n=6;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}

{int t1=sx(a>>32);x0=t1;}
{int t1=X[aty(r4)];a=(i64)(t1)<<32;}
{fv=__builtin_add_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;}
{u32 t1=r5;{u32&r=t1;r=(r-1)&0xffffff;}int t2=X[atx(t1)];r5=t1;b=(i64)(t2)<<32;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r1=(t1)&0xffffff;}
{{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}

{int t1=sx(a>>8);y0=t1;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;a=(i64)(t2)<<32;}
{{i64 s=a;int n=6;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}

{int t1=sx(a>>32);x0=t1;}
{int t1=X[aty(r4)];a=(i64)(t1)<<32;}
{fv=__builtin_add_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;x0=t2;}
{int t1=X[0x2cac4];y1=t1;}
lc299ff=y1&0xffffff;if(!lc299ff)goto L29a15;
L29a01:;{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r2=(t1)&0xffffff;}
{int t1=lim(b);u32 t2=r5;int t3=x0;r5=(r5+1)&0xffffff;{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;X[tox(t2)]=t1;b=(i64)(t3)<<32;}
{int t1=X[atx(r1)];u32 t2=r4;int t3=X[aty(t2)];r4=(r4+1)&0xffffff;fv=__builtin_sub_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x0=t1;y1=t3;}
{int t1=sx(a>>8);fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;y0=t1;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;a=(i64)(t2)<<32;}
{{i64 s=a;int n=6;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}

{int t1=sx(a>>32);a=((i64)y1<<32);x0=t1;}
{int t1=lim(b);u32 t2=r4;int t3=X[aty(t2)];r4=(r4-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;x0=t1;y1=t3;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2+1)&0xffffff;b=((i64)x0*y1<<9);fv=0;fz=fe=b;x0=t2;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r1=(t1)&0xffffff;}
{int t1=lim(b);u32 t2=r5;int t3=x0;r5=(r5+1)&0xffffff;{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;X[tox(t2)]=t1;b=(i64)(t3)<<32;}
{int t1=X[atx(r2)];u32 t2=r4;int t3=X[aty(t2)];r4=(r4+1)&0xffffff;fv=__builtin_sub_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x0=t1;y1=t3;}
{int t1=sx(a>>8);fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;y0=t1;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;a=(i64)(t2)<<32;}
{{i64 s=a;int n=6;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}

{int t1=sx(a>>32);a=((i64)y1<<32);x0=t1;}
{int t1=lim(b);u32 t2=r4;int t3=X[aty(t2)];r4=(r4-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;x0=t1;y1=t3;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;b=((i64)x0*y1<<9);fv=0;fz=fe=b;x0=t2;} E299ff:if(--lc299ff>0)goto L29a01;
L29a15:;
{int t1=lim(b);X[tox(r5)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r1=r1;S.r6=r6;S.n1=n1;S.n6=n6;S.m1=m1;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r1=S.r1;r6=S.r6;n1=S.n1;n6=S.n6;m1=S.m1;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_29a18_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r1=S.r1;u32 r6=S.r6;u32 n1=S.n1;u32 n6=S.n6;u32 m1=S.m1;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc29a1e=0;
{u32 t1=r1;{u32&r=t1;r=(r-0x9)&0xffffff;}int t2=X[atx(t1)];y1=t2;}
{u32 t1=r1;{u32&r=t1;r=(r-0x8)&0xffffff;}int t2=X[atx(t1)];y0=t2;}
{u32 t1=r6;{u32&r=t1;r=agu(r,sx(0x1),m6);}r1=((int)t1)&0xffffff;}
{int t1=sx(n6);n1=(t1)&0xffffff;}
{int t1=X[0x2cac4];x0=t1;}
lc29a1e=x0&0xffffff;if(!lc29a1e)goto L29a30;
L29a20:;{int t1=X[atx(r6)];x1=t1;}
{int t1=X[atx(r1)];a=((i64)y1*x1<<9);fv=0;fz=fe=a;x0=t1;}
{{i64 s=a;int n=6;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{b=((i64)x0*y1<<9);fv=0;fz=fe=b;}
{{i64 s=b;int n=6;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{int t1=lim(a);a=(i64)(t1)<<32;}
{int t1=lim(b);b=(i64)(t1)<<32;}
{{i64 s=a;int n=4;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{{i64 s=b;int n=4;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{int t1=lim(a);x1=t1;}
{int t1=lim(b);a=((i64)x1*y0<<9);fv=0;fz=fe=a;x0=t1;}
{{i64 s=a;int n=2;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{b=((i64)y0*x0<<9);fv=0;fz=fe=b;}
{{i64 s=b;int n=2;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{int t1=lim(a);u32 t2=r6;r6=agu(r6,sx(n6),m6);X[tox(t2)]=t1;}
{int t1=lim(b);u32 t2=r1;r1=(r1+n1)&0xffffff;X[tox(t2)]=t1;} E29a1e:if(--lc29a1e>0)goto L29a20;
L29a30:;SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y1=y1;S.r0=r0;S.r4=r4;S.r6=r6;S.m0=m0;S.m4=m4;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y1=S.y1;r0=S.r0;r4=S.r4;r6=S.r6;m0=S.m0;m4=S.m4;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_29a31_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y1=S.y1;u32 r0=S.r0;u32 r4=S.r4;u32 r6=S.r6;u32 m0=S.m0;u32 m4=S.m4;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc29a3e=0;
{u32 t1=r4;{u32&r=t1;r=(r-0x9)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{SPILL;f_144_1(S);FILL;}
{x0=4194304;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;b=(i64)(4194304)<<32;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{{u64 q=a;b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}

{int t1=lim(b);{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;y1=t1;}
{SPILL;f_13c_1(S);FILL;}
{fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a;}
{int t1=X[0x2cac2];x0=t1;}
{int t1=lim(a);x1=t1;}
lc29a3e=x0&0xffffff;if(!lc29a3e)goto L29a48;
L29a40:;{int t1=X[atx(r6)];x0=t1;}
{a=((i64)x0*y1<<9);fv=0;fz=fe=a;}
{{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}

{int t1=lim(a);x0=t1;}
if((fz!=0&&(fz<0)==fv)){i64 z=fz,e=fe;int v=fv,c=fc;a=((i64)x1*x0<<9);fv=0;fz=fe=a; fz=z;fe=e;fv=v;fc=c;}

{int t1=lim(a);u32 t2=r6;r6=agu(r6,sx(1),m6);X[tox(t2)]=t1;} E29a3e:if(--lc29a3e>0)goto L29a40;
L29a48:;{a=0;fz=fe=0;fv=0;}
{SPILL;f_29afa_1(S);FILL;}
{u32 t1=r0;{u32&r=t1;r=(r+0xb)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{u32 t1=r0;{u32&r=t1;r=(r+0xc)&0xffffff;}int t2=X[atx(t1)];x1=t2;}
{SPILL;f_29b38_2(S);FILL;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0xb)&0xffffff;}X[tox(t2)]=t1;}
{int t1=x1;u32 t2=r0;{u32&r=t2;r=(r+0xc)&0xffffff;}X[tox(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r1=r1;S.r4=r4;S.r6=r6;S.m1=m1;S.m4=m4;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r1=S.r1;r4=S.r4;r6=S.r6;m1=S.m1;m4=S.m4;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_29a50_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r1=S.r1;u32 r4=S.r4;u32 r6=S.r6;u32 m1=S.m1;u32 m4=S.m4;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc29a66=0;
{u32 t1=r4;{u32&r=t1;r=(r-0x9)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;x0=-8388608;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}

{int t1=lim(a);y0=t1;}
{a=(i64)(183535)<<32;}
{fv=__builtin_add_overflow(a,((i64)y0*8<<9),&a);fz=fe=a;}
{SPILL;f_12f_1(S);FILL;}
{int t1=lim(a);b=(i64)(2048)<<32;y1=t1;}
fc=0;
for(int q=24;q>0;q--){{{int o=b<0;int c=o!=(y1<0);u64 q=((u64)b<<1)|((u64)fc<<8);u64 v=(u64)(i64)y1<<32;fv=((i64)q<0)!=o;b=(i64)(c?q+v:q-v);fc=b>=0;}}}
{int t1=X[0x2cac2];y0=t1;}
{int t1=sx(b>>8);x1=t1;}
{u32 t1=r1;{u32&r=t1;r=(r-0x8)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{a=((i64)x1*x0<<9);fv=0;fz=fe=a;}

{int t1=lim(a);x1=t1;}
lc29a66=y0&0xffffff;if(!lc29a66)goto L29a72;
L29a68:;{int t1=X[atx(r6)];x0=t1;}
{a=((i64)x0*y1<<9);fv=0;fz=fe=a;}
{{i64 s=a;int n=10;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{a=rnd(a,0);fv=0;fz=fe=a;}

{int t1=lim(a);x0=t1;}
{a=((i64)x1*x0<<9);fv=0;fz=fe=a;}
{{i64 s=a;int n=22;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}

{int t1=lim(a);u32 t2=r6;r6=agu(r6,sx(1),m6);X[tox(t2)]=t1;} E29a66:if(--lc29a66>0)goto L29a68;
L29a72:;SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r6=r6;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r6=S.r6;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_29a73_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r6=S.r6;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc29aa2=0;
{int t1=X[0x3];r2=(t1)&0xffffff;}



{u32 t1=r2;{u32&r=t1;r=(r+0x3)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{x0=3932160;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{u32 t1=r1;{u32&r=t1;r=(r-0x3)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{fv=__builtin_add_overflow(a,((i64)x0*4194304<<9),&a);fz=fe=a;}
{x0=4063232;}
{int t1=lim(a);y0=t1;}
{a=((i64)y0*x0<<9);fv=0;fz=fe=a;}
{{i64 s=a;int n=2;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}

{int t1=lim(a);y1=t1;}
goto L29a85;
L29a85:;{u32 t1=r4;{u32&r=t1;r=(r-0x9)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a;x0=-8388608;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{SPILL;f_140_1(S);FILL;}
{{u64 q=((i64)y1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}

{int t1=lim(a);y0=t1;}
{a=(i64)(183544)<<32;}
{x0=22;}
{fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;}
{SPILL;f_12f_1(S);FILL;}
{{u64 q=((i64)4194304<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)==fv){i64 z=fz,e=fe;int v=fv,c=fc;{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a; fz=z;fe=e;fv=v;fc=c;}

{int t1=lim(a);x1=t1;}
{int t1=X[0x2ca0a];x0=t1;}
{a=((i64)x1*x0<<9);fv=0;fz=fe=a;}

{int t1=lim(a);x1=t1;}
{u32 t1=r0;{u32&r=t1;r=(r+0xb)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{u32 t1=r0;{u32&r=t1;r=(r+0xc)&0xffffff;}int t2=X[atx(t1)];y1=t2;}
{int t1=X[0x2cac2];y0=t1;}
lc29aa2=y0&0xffffff;if(!lc29aa2)goto L29aaa;
L29aa4:;{int t1=y1;{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t1)<<32;}

{int v=sx(a>>32);fc=v>>23&1;set1(a,sx(v&~0x800000));}
if(!fc)goto L29aa9;
{int t1=X[atx(r6)];y1=t1;}
L29aa9:;{int t1=lim(b);u32 t2=r6;r6=agu(r6,sx(1),m6);b=((i64)y1<<32);X[tox(t2)]=t1;} E29aa2:if(--lc29aa2>0)goto L29aa4;
L29aaa:;{int t1=lim(a);u32 t2=r0;{u32&r=t2;r=(r+0xb)&0xffffff;}X[tox(t2)]=t1;}
{int t1=y1;u32 t2=r0;{u32&r=t2;r=(r+0xc)&0xffffff;}X[tox(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r4=r4;S.r6=r6;S.m0=m0;S.m4=m4;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r4=S.r4;r6=S.r6;m0=S.m0;m4=S.m4;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_29a84_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r4=S.r4;u32 r6=S.r6;u32 m0=S.m0;u32 m4=S.m4;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc29aa2=0;
{y1=0;}
{u32 t1=r4;{u32&r=t1;r=(r-0x9)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a;x0=-8388608;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{SPILL;f_140_1(S);FILL;}
{{u64 q=((i64)y1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}

{int t1=lim(a);y0=t1;}
{a=(i64)(183544)<<32;}
{x0=22;}
{fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;}
{SPILL;f_12f_1(S);FILL;}
{{u64 q=((i64)4194304<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)==fv){i64 z=fz,e=fe;int v=fv,c=fc;{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a; fz=z;fe=e;fv=v;fc=c;}

{int t1=lim(a);x1=t1;}
{int t1=X[0x2ca0a];x0=t1;}
{a=((i64)x1*x0<<9);fv=0;fz=fe=a;}

{int t1=lim(a);x1=t1;}
{u32 t1=r0;{u32&r=t1;r=(r+0xb)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{u32 t1=r0;{u32&r=t1;r=(r+0xc)&0xffffff;}int t2=X[atx(t1)];y1=t2;}
{int t1=X[0x2cac2];y0=t1;}
lc29aa2=y0&0xffffff;if(!lc29aa2)goto L29aaa;
L29aa4:;{int t1=y1;{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t1)<<32;}

{int v=sx(a>>32);fc=v>>23&1;set1(a,sx(v&~0x800000));}
if(!fc)goto L29aa9;
{int t1=X[atx(r6)];y1=t1;}
L29aa9:;{int t1=lim(b);u32 t2=r6;r6=agu(r6,sx(1),m6);b=((i64)y1<<32);X[tox(t2)]=t1;} E29aa2:if(--lc29aa2>0)goto L29aa4;
L29aaa:;{int t1=lim(a);u32 t2=r0;{u32&r=t2;r=(r+0xb)&0xffffff;}X[tox(t2)]=t1;}
{int t1=y1;u32 t2=r0;{u32&r=t2;r=(r+0xc)&0xffffff;}X[tox(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.b=b;S.x0=x0;S.r2=r2;S.n2=n2;S.m2=m2;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL b=S.b;x0=S.x0;r2=S.r2;n2=S.n2;m2=S.m2;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_29aad_1(State& S){
i64 b=S.b;int x0=S.x0;u32 r2=S.r2;u32 n2=S.n2;u32 m2=S.m2;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L29aad;
L128:;SPILL;return;
L29aad:;{int t1=Y[0x3];r2=(t1)&0xffffff;}
{n2=(11)&0xffffff;}
{int t1=X[0x2cc1c];b=(i64)(t1)<<32;}
{fz=fe=b;fv=0;x0=0;}
if((fz==0||(fz<0)!=fv))goto L128;
{r2=(r2+n2)&0xffffff;}
{int t1=x0;u32 t2=r2;r2=(r2+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r2;r2=(r2+1)&0xffffff;X[tox(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.b=b;S.x0=x0;S.x1=x1;S.y1=y1;S.r0=r0;S.m0=m0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL b=S.b;x0=S.x0;x1=S.x1;y1=S.y1;r0=S.r0;m0=S.m0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_29ab7_2(State& S){
i64 b=S.b;int x0=S.x0;int x1=S.x1;int y1=S.y1;u32 r0=S.r0;u32 m0=S.m0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{y1=0;}
{SPILL;f_29aed_2(S);FILL;}
{SPILL;f_29afa_1(S);FILL;}
{u32 t1=r0;{u32&r=t1;r=(r+0xb)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{u32 t1=r0;{u32&r=t1;r=(r+0xc)&0xffffff;}int t2=X[atx(t1)];x1=t2;}
{SPILL;f_29b17_2(S);FILL;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0xb)&0xffffff;}X[tox(t2)]=t1;}
{int t1=x1;u32 t2=r0;{u32&r=t2;r=(r+0xc)&0xffffff;}X[tox(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.b=b;S.x0=x0;S.x1=x1;S.r0=r0;S.m0=m0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL b=S.b;x0=S.x0;x1=S.x1;r0=S.r0;m0=S.m0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_29ac0_2(State& S){
i64 b=S.b;int x0=S.x0;int x1=S.x1;u32 r0=S.r0;u32 m0=S.m0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{SPILL;f_29adb_2(S);FILL;}
{SPILL;f_29aed_2(S);FILL;}
{SPILL;f_29afa_1(S);FILL;}
{u32 t1=r0;{u32&r=t1;r=(r+0xb)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{u32 t1=r0;{u32&r=t1;r=(r+0xc)&0xffffff;}int t2=X[atx(t1)];x1=t2;}
{SPILL;f_29b17_2(S);FILL;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0xb)&0xffffff;}X[tox(t2)]=t1;}
{int t1=x1;u32 t2=r0;{u32&r=t2;r=(r+0xc)&0xffffff;}X[tox(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.b=b;S.x0=x0;S.x1=x1;S.y1=y1;S.r0=r0;S.m0=m0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL b=S.b;x0=S.x0;x1=S.x1;y1=S.y1;r0=S.r0;m0=S.m0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_29ac9_2(State& S){
i64 b=S.b;int x0=S.x0;int x1=S.x1;int y1=S.y1;u32 r0=S.r0;u32 m0=S.m0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{y1=0;}
{SPILL;f_29af4_2(S);FILL;}
{SPILL;f_29afa_1(S);FILL;}
{u32 t1=r0;{u32&r=t1;r=(r+0xb)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{u32 t1=r0;{u32&r=t1;r=(r+0xc)&0xffffff;}int t2=X[atx(t1)];x1=t2;}
{SPILL;f_29b38_2(S);FILL;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0xb)&0xffffff;}X[tox(t2)]=t1;}
{int t1=x1;u32 t2=r0;{u32&r=t2;r=(r+0xc)&0xffffff;}X[tox(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.b=b;S.x0=x0;S.x1=x1;S.r0=r0;S.m0=m0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL b=S.b;x0=S.x0;x1=S.x1;r0=S.r0;m0=S.m0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_29ad2_2(State& S){
i64 b=S.b;int x0=S.x0;int x1=S.x1;u32 r0=S.r0;u32 m0=S.m0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{SPILL;f_29adb_2(S);FILL;}
{SPILL;f_29af4_2(S);FILL;}
{SPILL;f_29afa_1(S);FILL;}
{u32 t1=r0;{u32&r=t1;r=(r+0xb)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{u32 t1=r0;{u32&r=t1;r=(r+0xc)&0xffffff;}int t2=X[atx(t1)];x1=t2;}
{SPILL;f_29b38_2(S);FILL;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0xb)&0xffffff;}X[tox(t2)]=t1;}
{int t1=x1;u32 t2=r0;{u32&r=t2;r=(r+0xc)&0xffffff;}X[tox(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.x1=x1;S.y1=y1;S.r1=r1;S.r2=r2;S.m1=m1;S.m2=m2;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;x1=S.x1;y1=S.y1;r1=S.r1;r2=S.r2;m1=S.m1;m2=S.m2;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_29adb_2(State& S){
i64 a=S.a;int x0=S.x0;int x1=S.x1;int y1=S.y1;u32 r1=S.r1;u32 r2=S.r2;u32 m1=S.m1;u32 m2=S.m2;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{int t1=X[0x3];r2=(t1)&0xffffff;}



{u32 t1=r2;{u32&r=t1;r=(r+0x3)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{x0=3932160;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{u32 t1=r1;{u32&r=t1;r=(r-0x3)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{fv=__builtin_add_overflow(a,((i64)x0*4194304<<9),&a);fz=fe=a;}
{x1=2248704;}
{int t1=lim(a);x0=t1;}
{a=((i64)x1*x0<<9);fv=0;fz=fe=a;}
{{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}

{int t1=lim(a);y1=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.y1=y1;S.r4=r4;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;y1=S.y1;r4=S.r4;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_29aed_2(State& S){
i64 a=S.a;int x0=S.x0;int y1=S.y1;u32 r4=S.r4;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{u32 t1=r4;{u32&r=t1;r=(r-0x9)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a;x0=-8388608;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{{u64 q=((i64)y1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.y1=y1;S.r4=r4;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;y1=S.y1;r4=S.r4;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_29af4_2(State& S){
i64 a=S.a;int x0=S.x0;int y1=S.y1;u32 r4=S.r4;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{u32 t1=r4;{u32&r=t1;r=(r-0x9)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;x0=-8388608;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{{u64 q=((i64)y1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.y0=y0;S.y1=y1;S.r2=r2;S.m2=m2;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;y0=S.y0;y1=S.y1;r2=S.r2;m2=S.m2;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_29afa_1(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int y0=S.y0;int y1=S.y1;u32 r2=S.r2;u32 m2=S.m2;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{int t1=X[0x2ca0c];x0=t1;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{y1=7936;}
{int t1=lim(a);x0=t1;}
{a=((i64)x0*y1<<9);fv=0;fz=fe=a;}
{{i64 s=a;int n=8;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}

{int t1=lim(a);b=(i64)(183567)<<32;y1=t1;}
{int t1=sx(a>>8);{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;set1(a,t1);}
{{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}

{int t1=lim(b);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;r2=(t1)&0xffffff;}

{int t1=sx(a>>32);y1=t1;}

{u32 t1=r2;int t2=X[aty(t1)];r2=(r2+1)&0xffffff;x0=t2;}
{u32 t1=r2;int t2=X[aty(t1)];r2=(r2+1)&0xffffff;y0=t2;}
{u32 t1=r2;int t2=X[aty(t1)];r2=(r2+1)&0xffffff;a=(i64)(t2)<<32;}
{int t1=X[aty(r2)];{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;b=(i64)(t1)<<32;}
{{u64 q=((i64)y0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{int t1=lim(a);a=((i64)x0<<32);x0=t1;}
{int t1=lim(b);b=((i64)y0<<32);y0=t1;}
{fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;}
{fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r2=r2;S.r5=r5;S.r6=r6;S.m2=m2;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r2=S.r2;r5=S.r5;r6=S.r6;m2=S.m2;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_29b17_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r2=S.r2;u32 r5=S.r5;u32 r6=S.r6;u32 m2=S.m2;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc29b28=0;
{{u64 q=b;fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{int t1=lim(b);y0=t1;}
{int t1=lim(a);b=((i64)x1<<32);y1=t1;}
{int t1=X[0x2cac4];a=(i64)(t1)<<32;}
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{int t1=sx(r6);{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;r2=(t1)&0xffffff;}
{int t1=lim(a);r5=(t1)&0xffffff;}


;
{u32 t1=r6;int t2=X[atx(t1)];r6=agu(r6,sx(1),m6);a=((i64)y0*x0<<9);fv=0;fz=fe=a;x1=t2;}
{int t1=lim(up(b));fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;x0=t1;}
{u32 t1=r6;int t2=X[atx(t1)];r6=agu(r6,sx(1),m6);fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;x0=t2;}
{b=((i64)y0*x0<<9);fv=0;fz=fe=b;}
{int t1=lim(up(a));fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;x1=t1;}
{u32 t1=r6;int t2=X[atx(t1)];r6=agu(r6,sx(1),m6);fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x1=t2;}
lc29b28=sx(r5)&0xffffff;if(!lc29b28)goto L29b30;
L29b2a:;{int t1=lim(up(a));u32 t2=r2;r2=(r2+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;}
{int t1=lim(up(b));fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t1;}
{u32 t1=r6;int t2=X[atx(t1)];r6=agu(r6,sx(1),m6);fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;x0=t2;}
{int t1=lim(up(b));u32 t2=r2;r2=(r2+1)&0xffffff;b=((i64)y0*x0<<9);fv=0;fz=fe=b;X[tox(t2)]=t1;}
{int t1=lim(up(a));fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;x1=t1;}
{u32 t1=r6;int t2=X[atx(t1)];r6=agu(r6,sx(1),m6);fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x1=t2;} E29b28:if(--lc29b28>0)goto L29b2a;
L29b30:;{int t1=lim(up(a));u32 t2=r2;r2=(r2+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=lim(up(b));u32 t2=r2;r2=(r2+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=lim(up(b));x1=t1;}
{r6=agu(r6,-sx(1),m6);}

;

SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r2=r2;S.r5=r5;S.r6=r6;S.m2=m2;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r2=S.r2;r5=S.r5;r6=S.r6;m2=S.m2;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_29b1a_1(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r2=S.r2;u32 r5=S.r5;u32 r6=S.r6;u32 m2=S.m2;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc29b28=0;
{int t1=X[0x2cac4];a=(i64)(t1)<<32;}
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{int t1=sx(r6);{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;r2=(t1)&0xffffff;}
{int t1=lim(a);r5=(t1)&0xffffff;}


;
{u32 t1=r6;int t2=X[atx(t1)];r6=modu(r6,sx(1),0x7f);a=((i64)y0*x0<<9);fv=0;fz=fe=a;x1=t2;}
{int t1=lim(up(b));fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;x0=t1;}
{u32 t1=r6;int t2=X[atx(t1)];r6=modu(r6,sx(1),0x7f);fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;x0=t2;}
{b=((i64)y0*x0<<9);fv=0;fz=fe=b;}
{int t1=lim(up(a));fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;x1=t1;}
{u32 t1=r6;int t2=X[atx(t1)];r6=modu(r6,sx(1),0x7f);fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x1=t2;}
lc29b28=sx(r5)&0xffffff;if(!lc29b28)goto L29b30;
L29b2a:;{int t1=lim(up(a));u32 t2=r2;r2=(r2+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;}
{int t1=lim(up(b));fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t1;}
{u32 t1=r6;int t2=X[atx(t1)];r6=modu(r6,sx(1),0x7f);fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;x0=t2;}
{int t1=lim(up(b));u32 t2=r2;r2=(r2+1)&0xffffff;b=((i64)y0*x0<<9);fv=0;fz=fe=b;X[tox(t2)]=t1;}
{int t1=lim(up(a));fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;x1=t1;}
{u32 t1=r6;int t2=X[atx(t1)];r6=modu(r6,sx(1),0x7f);fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x1=t2;} E29b28:if(--lc29b28>0)goto L29b2a;
L29b30:;{int t1=lim(up(a));u32 t2=r2;r2=(r2+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=lim(up(b));u32 t2=r2;r2=(r2+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=lim(up(b));x1=t1;}
{r6=modu(r6,-sx(1),0x7f);}

;

SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r2=r2;S.r5=r5;S.r6=r6;S.m2=m2;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r2=S.r2;r5=S.r5;r6=S.r6;m2=S.m2;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_29b1a_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r2=S.r2;u32 r5=S.r5;u32 r6=S.r6;u32 m2=S.m2;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc29b28=0;
{int t1=X[0x2cac4];a=(i64)(t1)<<32;}
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{int t1=sx(r6);{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;r2=(t1)&0xffffff;}
{int t1=lim(a);r5=(t1)&0xffffff;}


;
{u32 t1=r6;int t2=X[atx(t1)];r6=agu(r6,sx(1),m6);a=((i64)y0*x0<<9);fv=0;fz=fe=a;x1=t2;}
{int t1=lim(up(b));fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;x0=t1;}
{u32 t1=r6;int t2=X[atx(t1)];r6=agu(r6,sx(1),m6);fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;x0=t2;}
{b=((i64)y0*x0<<9);fv=0;fz=fe=b;}
{int t1=lim(up(a));fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;x1=t1;}
{u32 t1=r6;int t2=X[atx(t1)];r6=agu(r6,sx(1),m6);fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x1=t2;}
lc29b28=sx(r5)&0xffffff;if(!lc29b28)goto L29b30;
L29b2a:;{int t1=lim(up(a));u32 t2=r2;r2=(r2+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;}
{int t1=lim(up(b));fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t1;}
{u32 t1=r6;int t2=X[atx(t1)];r6=agu(r6,sx(1),m6);fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;x0=t2;}
{int t1=lim(up(b));u32 t2=r2;r2=(r2+1)&0xffffff;b=((i64)y0*x0<<9);fv=0;fz=fe=b;X[tox(t2)]=t1;}
{int t1=lim(up(a));fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;x1=t1;}
{u32 t1=r6;int t2=X[atx(t1)];r6=agu(r6,sx(1),m6);fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x1=t2;} E29b28:if(--lc29b28>0)goto L29b2a;
L29b30:;{int t1=lim(up(a));u32 t2=r2;r2=(r2+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=lim(up(b));u32 t2=r2;r2=(r2+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=lim(up(b));x1=t1;}
{r6=agu(r6,-sx(1),m6);}

;

SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r2=r2;S.r5=r5;S.r6=r6;S.m2=m2;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r2=S.r2;r5=S.r5;r6=S.r6;m2=S.m2;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_29b38_1(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r2=S.r2;u32 r5=S.r5;u32 r6=S.r6;u32 m2=S.m2;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc29b49=0;
{int t1=lim(a);{u64 q=b;fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;y0=t1;}

{int t1=lim(a);b=((i64)x1<<32);y1=t1;}
{int t1=X[0x2cac4];a=(i64)(t1)<<32;}
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{int t1=sx(r6);{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;r2=(t1)&0xffffff;}
{int t1=lim(a);r5=(t1)&0xffffff;}


;
{u32 t1=r6;int t2=X[atx(t1)];r6=modu(r6,sx(1),0x7f);a=-((i64)y0*x0<<9);fv=0;fz=fe=a;x1=t2;}
{int t1=lim(up(b));fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;x0=t1;}
{u32 t1=r6;int t2=X[atx(t1)];r6=modu(r6,sx(1),0x7f);fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;x0=t2;}
{b=((i64)y0*x0<<9);fv=0;fz=fe=b;}
{int t1=lim(up(a));fv=__builtin_sub_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;x1=t1;}
{u32 t1=r6;int t2=X[atx(t1)];r6=modu(r6,sx(1),0x7f);fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x1=t2;}
lc29b49=sx(r5)&0xffffff;if(!lc29b49)goto L29b51;
L29b4b:;{int t1=lim(up(a));u32 t2=r2;r2=(r2+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;}
{int t1=lim(up(b));fv=__builtin_sub_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t1;}
{u32 t1=r6;int t2=X[atx(t1)];r6=modu(r6,sx(1),0x7f);fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;x0=t2;}
{int t1=lim(up(b));u32 t2=r2;r2=(r2+1)&0xffffff;b=((i64)y0*x0<<9);fv=0;fz=fe=b;X[tox(t2)]=t1;}
{int t1=lim(up(a));fv=__builtin_sub_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;x1=t1;}
{u32 t1=r6;int t2=X[atx(t1)];r6=modu(r6,sx(1),0x7f);fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x1=t2;} E29b49:if(--lc29b49>0)goto L29b4b;
L29b51:;{int t1=lim(up(a));u32 t2=r2;r2=(r2+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=lim(up(b));u32 t2=r2;r2=(r2+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=lim(up(b));x1=t1;}
{r6=modu(r6,-sx(1),0x7f);}

;

SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r2=r2;S.r5=r5;S.r6=r6;S.m2=m2;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r2=S.r2;r5=S.r5;r6=S.r6;m2=S.m2;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_29b38_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r2=S.r2;u32 r5=S.r5;u32 r6=S.r6;u32 m2=S.m2;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc29b49=0;
{int t1=lim(a);{u64 q=b;fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;y0=t1;}

{int t1=lim(a);b=((i64)x1<<32);y1=t1;}
{int t1=X[0x2cac4];a=(i64)(t1)<<32;}
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{int t1=sx(r6);{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;r2=(t1)&0xffffff;}
{int t1=lim(a);r5=(t1)&0xffffff;}


;
{u32 t1=r6;int t2=X[atx(t1)];r6=agu(r6,sx(1),m6);a=-((i64)y0*x0<<9);fv=0;fz=fe=a;x1=t2;}
{int t1=lim(up(b));fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;x0=t1;}
{u32 t1=r6;int t2=X[atx(t1)];r6=agu(r6,sx(1),m6);fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;x0=t2;}
{b=((i64)y0*x0<<9);fv=0;fz=fe=b;}
{int t1=lim(up(a));fv=__builtin_sub_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;x1=t1;}
{u32 t1=r6;int t2=X[atx(t1)];r6=agu(r6,sx(1),m6);fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x1=t2;}
lc29b49=sx(r5)&0xffffff;if(!lc29b49)goto L29b51;
L29b4b:;{int t1=lim(up(a));u32 t2=r2;r2=(r2+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;}
{int t1=lim(up(b));fv=__builtin_sub_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t1;}
{u32 t1=r6;int t2=X[atx(t1)];r6=agu(r6,sx(1),m6);fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;x0=t2;}
{int t1=lim(up(b));u32 t2=r2;r2=(r2+1)&0xffffff;b=((i64)y0*x0<<9);fv=0;fz=fe=b;X[tox(t2)]=t1;}
{int t1=lim(up(a));fv=__builtin_sub_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;x1=t1;}
{u32 t1=r6;int t2=X[atx(t1)];r6=agu(r6,sx(1),m6);fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x1=t2;} E29b49:if(--lc29b49>0)goto L29b4b;
L29b51:;{int t1=lim(up(a));u32 t2=r2;r2=(r2+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=lim(up(b));u32 t2=r2;r2=(r2+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=lim(up(b));x1=t1;}
{r6=agu(r6,-sx(1),m6);}

;

SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.y0=y0;S.y1=y1;S.r1=r1;S.r2=r2;S.r4=r4;S.m1=m1;S.m2=m2;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;y0=S.y0;y1=S.y1;r1=S.r1;r2=S.r2;r4=S.r4;m1=S.m1;m2=S.m2;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_29b59_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int y0=S.y0;int y1=S.y1;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L29b59;
L128:;SPILL;return;
L29b59:;
{a=(i64)(152512)<<32;}
{fv=__builtin_add_overflow(a,((i64)y0*512<<9),&a);fz=fe=a;}
{x0=152568;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x0=152512;}
if((fz!=0&&(fz<0)==fv)){a=((i64)x0<<32);}

{int t1=lim(a);r2=(t1)&0xffffff;}


{u32 t1=r4;{u32&r=t1;r=(r-0xb)&0xffffff;}int t2=X[aty(t1)];b=(i64)(t2)<<32;}
{u32 t1=r2;{u32&r=t1;r=(r+0x3)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if(fz==0)goto L128;
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r-0xb)&0xffffff;}X[toy(t2)]=t1;}
{int t1=X[aty(r2)];x0=t1;}
{int t1=x0;u32 t2=r1;{u32&r=t2;r=(r-0xa)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r2;{u32&r=t1;r=(r+0x1)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r-0xa)&0xffffff;}X[toy(t2)]=t1;}
{u32 t1=r2;{u32&r=t1;r=(r+0x2)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{int t1=x0;u32 t2=r1;{u32&r=t2;r=(r-0xb)&0xffffff;}X[tox(t2)]=t1;}
{SPILL;f_2a310_2(S);FILL;}
{u32 t1=r4;{u32&r=t1;r=(r-0x9)&0xffffff;}int t2=X[aty(t1)];y1=t2;}
{int t1=y1;u32 t2=r4;{u32&r=t2;r=(r-0x9)&0xffffff;}X[toy(t2)]=t1;}
{u32 t1=r1;{u32&r=t1;r=(r-0xa)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{fz=fe=a;fv=0;}
if(fz==0)goto L29b87;
{a=(i64)(-4194304)<<32;}
{{u64 q=((i64)y1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}

{int t1=lim(a);a=(i64)(152572)<<32;y0=t1;}
{fv=__builtin_add_overflow(a,((i64)y0*8<<9),&a);fz=fe=a;}
{SPILL;f_12f_1(S);FILL;}
{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r-0x9)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r4;{u32&r=t1;r=(r-0xb)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{fv=__builtin_add_overflow(a,((i64)y0*8<<9),&a);fz=fe=a;}
{SPILL;f_12f_1(S);FILL;}
{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r-0x8)&0xffffff;}X[tox(t2)]=t1;}
SPILL;return;
L29b87:;{x0=8388607;}
{int t1=x0;u32 t2=r1;{u32&r=t2;r=(r-0x9)&0xffffff;}X[tox(t2)]=t1;}
{x0=8388607;}
{int t1=x0;u32 t2=r1;{u32&r=t2;r=(r-0x8)&0xffffff;}X[tox(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.y0=y0;S.y1=y1;S.r1=r1;S.r4=r4;S.m1=m1;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;y0=S.y0;y1=S.y1;r1=S.r1;r4=S.r4;m1=S.m1;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_29b74_1(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int y0=S.y0;int y1=S.y1;u32 r1=S.r1;u32 r4=S.r4;u32 m1=S.m1;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{int t1=y1;u32 t2=r4;{u32&r=t2;r=(r-0x9)&0xffffff;}X[toy(t2)]=t1;}
{u32 t1=r1;{u32&r=t1;r=(r-0xa)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{fz=fe=a;fv=0;}
if(fz==0)goto L29b87;
{a=(i64)(-4194304)<<32;}
{{u64 q=((i64)y1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}

{int t1=lim(a);a=(i64)(152572)<<32;y0=t1;}
{fv=__builtin_add_overflow(a,((i64)y0*8<<9),&a);fz=fe=a;}
{SPILL;f_12f_1(S);FILL;}
{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r-0x9)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r4;{u32&r=t1;r=(r-0xb)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{fv=__builtin_add_overflow(a,((i64)y0*8<<9),&a);fz=fe=a;}
{SPILL;f_12f_1(S);FILL;}
{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r-0x8)&0xffffff;}X[tox(t2)]=t1;}
SPILL;return;
L29b87:;{x0=8388607;}
{int t1=x0;u32 t2=r1;{u32&r=t2;r=(r-0x9)&0xffffff;}X[tox(t2)]=t1;}
{x0=8388607;}
{int t1=x0;u32 t2=r1;{u32&r=t2;r=(r-0x8)&0xffffff;}X[tox(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.n0=n0;S.n5=n5;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;n0=S.n0;n5=S.n5;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_29b8e_1(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 n0=S.n0;u32 n5=S.n5;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc29be8=0;
goto L29b8e;
L128:;SPILL;return;
L29888:;{x0=196608;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x3)&0xffffff;}X[toy(t2)]=t1;}
SPILL;return;
L29b8e:;{u32 t1=r1;{u32&r=t1;r=(r-0x13)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{x0=131072;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;n0=(22)&0xffffff;}
if(fz==0)goto L29888;
{u32 t1=r0;{u32&r=t1;r=(r+0x5)&0xffffff;}int t2=X[atx(t1)];r5=(t2)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x5)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{fz=fe=a;fv=0;}
if((fz<0)!=fv)goto L128;
{u32 t1=r0;{u32&r=t1;r=(r+n0)&0xffffff;}r2=((int)t1)&0xffffff;}
{a=(i64)(221904)<<32;}
{fv=__builtin_add_overflow(a,((i64)y1*524288<<9),&a);fz=fe=a;}
{int t1=X[0x2ca0c];x0=t1;}
{fv=__builtin_add_overflow(a,((i64)x0*524288<<9),&a);fz=fe=a;}
{u32 t1=r4;{u32&r=t1;r=(r-0x3d)&0xffffff;}int t2=X[aty(t1)];b=(i64)(t2)<<32;}
{int t1=lim(a);fz=fe=b;fv=0;x1=t1;}
{u32 t1=r1;{u32&r=t1;r=(r-0x6)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
if(fz==0)goto L29bb4;
{int t1=X[atx(r2)];b=(i64)(t1)<<32;}
{int t1=X[0x2cc1d];a=(i64)(t1)<<32;}
{int v=sx(b>>32);fc=v>>22&1;set1(b,sx(v&~0x400000));}
{{u64 q=((i64)-131072<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0)goto L29baf;
{int t1=X[0x2cc1c];a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;}
if((fz==0||(fz<0)!=fv))goto L29bb4;
{u32 t1=r1;{u32&r=t1;r=(r-0x6)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
L29baf:;{u32 t1=r4;{u32&r=t1;r=(r-0x3d)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}

{int v=sx(a>>32);fc=v>>16&1;}
if(!fc){b=((i64)x1<<32);}

L29bb4:;{int t1=lim(b);{u64 q=((i64)x1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=t1;}
{int t1=x1;fv=b==INT64_MIN;b=(i64)(0-(u64)b);fz=fe=b;a=(i64)(t1)<<32;}
{{i64 s=b;int n=4;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{int v=x0;fc=v>>22&1;x0=sx(v|0x400000);}
{int t1=x0;u32 t2=r2;r2=(r2+1)&0xffffff;X[tox(t2)]=t1;}
{u32 t1=r2;int t2=lim(a),t3=lim(b);r2=(r2+1)&0xffffff;X[tox(t1)]=t2;X[toy(t1)]=t3;}
{int t1=lim(a);u32 t2=r4;{u32&r=t2;r=(r-0x6)&0xffffff;}X[toy(t2)]=t1;}
{u32 t1=r1;{u32&r=t1;r=(r-0x3)&0xffffff;}int t2=X[atx(t1)];x1=t2;}
{int t1=X[0x2f042];x0=t1;}
{a=((i64)x1*x0<<9);fv=0;fz=fe=a;}
{{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;x1=3932160;}
{fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;x0=183807;}
{{i64 s=a;int n=19;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{SPILL;f_12f_1(S);FILL;}
{int t1=lim(a);X[toy(r2)]=t1;}
{u32 t1=r0;{u32&r=t1;r=(r+0x6)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{{i64 s=a;int n=2;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}

{int t1=lim(a);X[tox(r2)]=t1;}
{r2=(r2+1)&0xffffff;}
{x0=2796202;}
{a=((i64)x0*y1<<9);fv=0;fz=fe=a;}
{fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;}
{u32 t1=r1;{u32&r=t1;r=(r-0x3)&0xffffff;}int t2=X[atx(t1)];x1=t2;}
{fv=__builtin_add_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;x0=183799;}
{{i64 s=a;int n=18;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{SPILL;f_12f_1(S);FILL;}
{{i64 s=a;int n=7;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{int t1=X[0x2f04a];b=(i64)(t1)<<32;}
{int t1=lim(a);fz=fe=b;fv=0;x1=t1;}
{int t1=X[0x2f046];x0=t1;}
if(fz!=0){i64 z=fz,e=fe;int v=fv,c=fc;a=((i64)x1*x0<<9);fv=0;fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
if(fz==0){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}

{int t1=lim(a);X[toy(r2)]=t1;}
{SPILL;f_29bf1_1(S);FILL;}
{u32 t1=r0;{u32&r=t1;r=(r+n0)&0xffffff;}r2=((int)t1)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x5)&0xffffff;}int t2=X[atx(t1)];r5=(t2)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x5)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{int t1=sx(n0);fz=fe=a;fv=0;n5=(t1)&0xffffff;}
if((fz==0||(fz<0)!=fv))goto L128;
{r5=(r5+n5)&0xffffff;}
lc29be8=4;if(!lc29be8)goto L29bec;
L29bea:;{u32 t1=r2;int t2=X[atx(t1)],t3=X[aty(t1)];r2=(r2+1)&0xffffff;x1=t2;x0=t3;}
{u32 t1=r5;int t2=x1,t3=x0;r5=(r5+1)&0xffffff;X[tox(t1)]=t2;X[toy(t1)]=t3;} E29be8:if(--lc29be8>0)goto L29bea;
L29bec:;{u32 t1=r0;{u32&r=t1;r=(r+0x5)&0xffffff;}int t2=X[atx(t1)];r0=(t2)&0xffffff;}
{SPILL;f_29bf1_1(S);FILL;}
{int t1=X[0x3];r0=(t1)&0xffffff;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.n0=n0;S.n5=n5;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;n0=S.n0;n5=S.n5;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_29b93_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 n0=S.n0;u32 n5=S.n5;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc29be8=0;
goto L29b93;
L128:;SPILL;return;
L29b93:;{u32 t1=r0;{u32&r=t1;r=(r+0x5)&0xffffff;}int t2=X[atx(t1)];r5=(t2)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x5)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{fz=fe=a;fv=0;}
if((fz<0)!=fv)goto L128;
{u32 t1=r0;{u32&r=t1;r=(r+n0)&0xffffff;}r2=((int)t1)&0xffffff;}
{a=(i64)(221904)<<32;}
{fv=__builtin_add_overflow(a,((i64)y1*524288<<9),&a);fz=fe=a;}
{int t1=X[0x2ca0c];x0=t1;}
{fv=__builtin_add_overflow(a,((i64)x0*524288<<9),&a);fz=fe=a;}
{u32 t1=r4;{u32&r=t1;r=(r-0x3d)&0xffffff;}int t2=X[aty(t1)];b=(i64)(t2)<<32;}
{int t1=lim(a);fz=fe=b;fv=0;x1=t1;}
{u32 t1=r1;{u32&r=t1;r=(r-0x6)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
if(fz==0)goto L29bb4;
{int t1=X[atx(r2)];b=(i64)(t1)<<32;}
{int t1=X[0x2cc1d];a=(i64)(t1)<<32;}
{int v=sx(b>>32);fc=v>>22&1;set1(b,sx(v&~0x400000));}
{{u64 q=((i64)-131072<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0)goto L29baf;
{int t1=X[0x2cc1c];a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;}
if((fz==0||(fz<0)!=fv))goto L29bb4;
{u32 t1=r1;{u32&r=t1;r=(r-0x6)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
L29baf:;{u32 t1=r4;{u32&r=t1;r=(r-0x3d)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}

{int v=sx(a>>32);fc=v>>16&1;}
if(!fc){b=((i64)x1<<32);}

L29bb4:;{int t1=lim(b);{u64 q=((i64)x1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=t1;}
{int t1=x1;fv=b==INT64_MIN;b=(i64)(0-(u64)b);fz=fe=b;a=(i64)(t1)<<32;}
{{i64 s=b;int n=4;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{int v=x0;fc=v>>22&1;x0=sx(v|0x400000);}
{int t1=x0;u32 t2=r2;r2=(r2+1)&0xffffff;X[tox(t2)]=t1;}
{u32 t1=r2;int t2=lim(a),t3=lim(b);r2=(r2+1)&0xffffff;X[tox(t1)]=t2;X[toy(t1)]=t3;}
{int t1=lim(a);u32 t2=r4;{u32&r=t2;r=(r-0x6)&0xffffff;}X[toy(t2)]=t1;}
{u32 t1=r1;{u32&r=t1;r=(r-0x3)&0xffffff;}int t2=X[atx(t1)];x1=t2;}
{int t1=X[0x2f042];x0=t1;}
{a=((i64)x1*x0<<9);fv=0;fz=fe=a;}
{{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;x1=3932160;}
{fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;x0=183807;}
{{i64 s=a;int n=19;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{SPILL;f_12f_1(S);FILL;}
{int t1=lim(a);X[toy(r2)]=t1;}
{u32 t1=r0;{u32&r=t1;r=(r+0x6)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{{i64 s=a;int n=2;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}

{int t1=lim(a);X[tox(r2)]=t1;}
{r2=(r2+1)&0xffffff;}
{x0=2796202;}
{a=((i64)x0*y1<<9);fv=0;fz=fe=a;}
{fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;}
{u32 t1=r1;{u32&r=t1;r=(r-0x3)&0xffffff;}int t2=X[atx(t1)];x1=t2;}
{fv=__builtin_add_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;x0=183799;}
{{i64 s=a;int n=18;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{SPILL;f_12f_1(S);FILL;}
{{i64 s=a;int n=7;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{int t1=X[0x2f04a];b=(i64)(t1)<<32;}
{int t1=lim(a);fz=fe=b;fv=0;x1=t1;}
{int t1=X[0x2f046];x0=t1;}
if(fz!=0){i64 z=fz,e=fe;int v=fv,c=fc;a=((i64)x1*x0<<9);fv=0;fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
if(fz==0){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}

{int t1=lim(a);X[toy(r2)]=t1;}
{SPILL;f_29bf1_1(S);FILL;}
{u32 t1=r0;{u32&r=t1;r=(r+n0)&0xffffff;}r2=((int)t1)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x5)&0xffffff;}int t2=X[atx(t1)];r5=(t2)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x5)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{int t1=sx(n0);fz=fe=a;fv=0;n5=(t1)&0xffffff;}
if((fz==0||(fz<0)!=fv))goto L128;
{r5=(r5+n5)&0xffffff;}
lc29be8=4;if(!lc29be8)goto L29bec;
L29bea:;{u32 t1=r2;int t2=X[atx(t1)],t3=X[aty(t1)];r2=(r2+1)&0xffffff;x1=t2;x0=t3;}
{u32 t1=r5;int t2=x1,t3=x0;r5=(r5+1)&0xffffff;X[tox(t1)]=t2;X[toy(t1)]=t3;} E29be8:if(--lc29be8>0)goto L29bea;
L29bec:;{u32 t1=r0;{u32&r=t1;r=(r+0x5)&0xffffff;}int t2=X[atx(t1)];r0=(t2)&0xffffff;}
{SPILL;f_29bf1_1(S);FILL;}
{int t1=X[0x3];r0=(t1)&0xffffff;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.r0=r0;S.r1=r1;S.r4=r4;S.m0=m0;S.m1=m1;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;r0=S.r0;r1=S.r1;r4=S.r4;m0=S.m0;m1=S.m1;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_29bf1_1(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;u32 r0=S.r0;u32 r1=S.r1;u32 r4=S.r4;u32 m0=S.m0;u32 m1=S.m1;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L29bf1;
L128:;SPILL;return;
L29bf1:;{int t1=X[0x2cc1c];b=(i64)(t1)<<32;}
{fz=fe=b;fv=0;}
if((fz==0||(fz<0)!=fv))goto L128;
{SPILL;f_2a058_1(S);FILL;}
{x0=0;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x29)&0xffffff;}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x1e)&0xffffff;}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x1e)&0xffffff;}X[toy(t2)]=t1;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x1f)&0xffffff;}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x1f)&0xffffff;}X[toy(t2)]=t1;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x24)&0xffffff;}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x24)&0xffffff;}X[toy(t2)]=t1;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x1b)&0xffffff;}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x1b)&0xffffff;}X[toy(t2)]=t1;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x1c)&0xffffff;}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x1c)&0xffffff;}X[toy(t2)]=t1;}
{u32 t1=r4;{u32&r=t1;r=(r+0x11)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x29)&0xffffff;}X[toy(t2)]=t1;}
{u32 t1=r1;{u32&r=t1;r=(r+0x14)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{fz=fe=a;fv=0;x0=8388607;}
if(fz==0)goto L29c20;
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x20)&0xffffff;}X[tox(t2)]=t1;}
{SPILL;f_13c_1(S);FILL;}
{int t1=lim(a);u32 t2=r0;{u32&r=t2;r=(r+0x26)&0xffffff;}X[toy(t2)]=t1;}
{x0=4194304;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x1d)&0xffffff;}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x23)&0xffffff;}X[tox(t2)]=t1;}
SPILL;return;
L29c20:;SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_29c2e_2(State& S){
i64 a=S.a;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{SPILL;f_13b_2(S);FILL;}
{int t1=lim(a);X[0x2cdca]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.y1=y1;S.r1=r1;S.r4=r4;S.m1=m1;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;y1=S.y1;r1=S.r1;r4=S.r4;m1=S.m1;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_29c32_2(State& S){
i64 a=S.a;int y1=S.y1;u32 r1=S.r1;u32 r4=S.r4;u32 m1=S.m1;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{int t1=lim(a);y1=t1;}
{SPILL;f_13c_1(S);FILL;}
{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r+0x15)&0xffffff;}X[tox(t2)]=t1;}
{a=(i64)(183764)<<32;}
{fv=__builtin_add_overflow(a,((i64)y1*8<<9),&a);fz=fe=a;}
{SPILL;f_12f_1(S);FILL;}
{int t1=lim(a);u32 t2=r4;{u32&r=t2;r=(r-0x5)&0xffffff;}X[toy(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.y0=y0;S.r4=r4;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;y0=S.y0;r4=S.r4;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_29c3b_2(State& S){
i64 a=S.a;int y0=S.y0;u32 r4=S.r4;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{a=(i64)(183764)<<32;}
{fv=__builtin_add_overflow(a,((i64)y0*8<<9),&a);fz=fe=a;}
{SPILL;f_12f_1(S);FILL;}
{{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}

{int t1=lim(a);u32 t2=r4;{u32&r=t2;r=(r-0x3)&0xffffff;}X[toy(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.r1=r1;S.m1=m1;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;r1=S.r1;m1=S.m1;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_29c43_2(State& S){
i64 a=S.a;u32 r1=S.r1;u32 m1=S.m1;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{S.ret=0x29c44;SPILL;f_dc0_2(S);if(S.skip){S.skip=0;return;}FILL;}
{SPILL;f_149_1(S);FILL;}
{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r+0x3)&0xffffff;}X[tox(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.y0=y0;S.r1=r1;S.m1=m1;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;y0=S.y0;r1=S.r1;m1=S.m1;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_29c47_2(State& S){
i64 a=S.a;int y0=S.y0;u32 r1=S.r1;u32 m1=S.m1;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{a=(i64)(183773)<<32;}
{fv=__builtin_add_overflow(a,((i64)y0*8<<9),&a);fz=fe=a;}
{SPILL;f_12f_1(S);FILL;}

{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r-0x7)&0xffffff;}X[tox(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.y0=y0;S.r1=r1;S.r4=r4;S.m1=m1;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;y0=S.y0;r1=S.r1;r4=S.r4;m1=S.m1;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_29c4e_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int y0=S.y0;u32 r1=S.r1;u32 r4=S.r4;u32 m1=S.m1;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{SPILL;f_144_1(S);FILL;}
{int t1=lim(a);a=(i64)(t1)<<32;}
{{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{u32 t1=r4;{u32&r=t1;r=(r+0x14)&0xffffff;}int t2=X[aty(t1)];b=(i64)(t2)<<32;}
{int t1=sx(r1);fz=fe=b;fv=0;X[0x2c98d]=t1;}
if(fz==0)goto L29c59;
{int t1=lim(a);x0=t1;a=(i64)(183759)<<32;}
{fv=__builtin_add_overflow(a,((i64)x0*8<<9),&a);fz=fe=a;}
{SPILL;f_12f_1(S);FILL;}
L29c59:;{u32 t1=r1;{u32&r=t1;r=(r-0x2)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=lim(a);fz=fe=a;fv=0;y0=t1;}
{u32 t1=r4;{u32&r=t1;r=(r-0x2)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
if((fz!=0&&(fz<0)==fv)){a=((i64)x0<<32);}

{int t1=lim(a);x0=t1;}
{a=((i64)y0*x0<<9);fv=0;fz=fe=a;}

{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r-0x5)&0xffffff;}X[tox(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.r4=r4;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;r4=S.r4;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_29c63_2(State& S){
i64 a=S.a;u32 r4=S.r4;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;

{int t1=lim(a);u32 t2=r4;{u32&r=t2;r=(r+0x14)&0xffffff;}X[toy(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.x1=x1;S.y0=y0;S.r1=r1;S.r4=r4;S.r5=r5;S.m1=m1;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;x1=S.x1;y0=S.y0;r1=S.r1;r4=S.r4;r5=S.r5;m1=S.m1;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_29c66_2(State& S){
i64 a=S.a;int x0=S.x0;int x1=S.x1;int y0=S.y0;u32 r1=S.r1;u32 r4=S.r4;u32 r5=S.r5;u32 m1=S.m1;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;

{SPILL;f_13c_1(S);FILL;}
{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r-0x4)&0xffffff;}X[tox(t2)]=t1;}
goto L29c70;
L29c70:;{u32 t1=r1;{u32&r=t1;r=(r-0x4)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{u32 t1=r4;{u32&r=t1;r=(r-0x4)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}

{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r-0x3)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r1;{u32&r=t1;r=(r+0x1d)&0xffffff;}int t2=X[atx(t1)];y0=t2;}
{a=((i64)y0<<32);}
{SPILL;f_2a270_2(S);FILL;}
{u32 t1=r4;{u32&r=t1;r=(r+0x1d)&0xffffff;}int t2=X[aty(t1)];y0=t2;}
{a=((i64)y0<<32);}
goto L2a276;
L2a276:;{int t1=y0;u32 t2=r4;{u32&r=t2;r=(r+0x1d)&0xffffff;}X[toy(t2)]=t1;}
{r5=(161504)&0xffffff;}
{SPILL;f_2a338_2(S);FILL;}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=(r+0x1b)&0xffffff;}X[toy(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.x1=x1;S.y0=y0;S.r1=r1;S.r4=r4;S.r5=r5;S.m1=m1;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;x1=S.x1;y0=S.y0;r1=S.r1;r4=S.r4;r5=S.r5;m1=S.m1;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_29c6a_2(State& S){
i64 a=S.a;int x0=S.x0;int x1=S.x1;int y0=S.y0;u32 r1=S.r1;u32 r4=S.r4;u32 r5=S.r5;u32 m1=S.m1;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;

{S.ret=0x29c6c;SPILL;f_dc0_2(S);if(S.skip){S.skip=0;return;}FILL;}
{SPILL;f_13c_1(S);FILL;}
{SPILL;f_2bf3c_2(S);FILL;}
{int t1=lim(a);u32 t2=r4;{u32&r=t2;r=(r-0x4)&0xffffff;}X[toy(t2)]=t1;}
{u32 t1=r1;{u32&r=t1;r=(r-0x4)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{u32 t1=r4;{u32&r=t1;r=(r-0x4)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}

{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r-0x3)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r1;{u32&r=t1;r=(r+0x1d)&0xffffff;}int t2=X[atx(t1)];y0=t2;}
{a=((i64)y0<<32);}
{SPILL;f_2a270_2(S);FILL;}
{u32 t1=r4;{u32&r=t1;r=(r+0x1d)&0xffffff;}int t2=X[aty(t1)];y0=t2;}
{a=((i64)y0<<32);}
goto L2a276;
L2a276:;{int t1=y0;u32 t2=r4;{u32&r=t2;r=(r+0x1d)&0xffffff;}X[toy(t2)]=t1;}
{r5=(161504)&0xffffff;}
{SPILL;f_2a338_2(S);FILL;}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=(r+0x1b)&0xffffff;}X[toy(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.x1=x1;S.r1=r1;S.m1=m1;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;x1=S.x1;r1=S.r1;m1=S.m1;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_29c7f_2(State& S){
i64 a=S.a;int x0=S.x0;int x1=S.x1;u32 r1=S.r1;u32 m1=S.m1;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{x0=7340032;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x1=1048576;}
if((fz!=0&&(fz<0)==fv)){a=((i64)x0<<32);}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)!=fv){a=((i64)x1<<32);}
{SPILL;f_13c_1(S);FILL;}
{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r+0x1)&0xffffff;}X[tox(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.x1=x1;S.r1=r1;S.m1=m1;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;x1=S.x1;r1=S.r1;m1=S.m1;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_29c87_2(State& S){
i64 a=S.a;int x0=S.x0;int x1=S.x1;u32 r1=S.r1;u32 m1=S.m1;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{x0=7340032;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x1=1048576;}
if((fz!=0&&(fz<0)==fv)){a=((i64)x0<<32);}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)!=fv){a=((i64)x1<<32);}
{SPILL;f_13c_1(S);FILL;}
{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r+0x2)&0xffffff;}X[tox(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.r4=r4;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;r4=S.r4;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_29c8f_2(State& S){
i64 a=S.a;int x0=S.x0;u32 r4=S.r4;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{SPILL;f_13b_2(S);FILL;}
{x0=4194304;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{{i64 s=a;int n=3;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}

{int t1=lim(a);u32 t2=r4;{u32&r=t2;r=(r+0x1)&0xffffff;}X[toy(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.r4=r4;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;r4=S.r4;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_29c96_2(State& S){
i64 a=S.a;int x0=S.x0;u32 r4=S.r4;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{SPILL;f_13b_2(S);FILL;}
{x0=4194304;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{{i64 s=a;int n=3;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}

{int t1=lim(a);u32 t2=r4;{u32&r=t2;r=(r+0x2)&0xffffff;}X[toy(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.r4=r4;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;r4=S.r4;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_29c9d_2(State& S){
i64 a=S.a;u32 r4=S.r4;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{SPILL;f_29ca6_2(S);FILL;}
{int t1=lim(a);u32 t2=r4;{u32&r=t2;r=(r+0x7)&0xffffff;}X[toy(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.r1=r1;S.m1=m1;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;r1=S.r1;m1=S.m1;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_29ca0_2(State& S){
i64 a=S.a;u32 r1=S.r1;u32 m1=S.m1;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{SPILL;f_29ca6_2(S);FILL;}
{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r-0x1)&0xffffff;}X[tox(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.r4=r4;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;r4=S.r4;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_29ca3_2(State& S){
i64 a=S.a;u32 r4=S.r4;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{SPILL;f_29ca6_2(S);FILL;}
{int t1=lim(a);u32 t2=r4;{u32&r=t2;r=(r-0x1)&0xffffff;}X[toy(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.x1=x1;S.y0=y0;S.r4=r4;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;x1=S.x1;y0=S.y0;r4=S.r4;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_29ca6_2(State& S){
i64 a=S.a;int x0=S.x0;int x1=S.x1;int y0=S.y0;u32 r4=S.r4;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L29ca6;
L12f:;{int t1=sx(r4);X[0x2c9d1]=t1;}
{int t1=lim(a);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r4=(t1)&0xffffff;}
{{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}


{u32 t1=r4;int t2=X[aty(t1)];r4=(r4+1)&0xffffff;x0=t2;}
{int t1=sx(a>>8);a=((i64)x0<<32);x1=t1;}
{int t1=X[aty(r4)];fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;x0=t1;}
{int t1=X[0x2c9d1];fv=__builtin_add_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;r4=(t1)&0xffffff;}
SPILL;return;
L29ca6:;{SPILL;f_144_1(S);FILL;}
{int t1=lim(a);a=(i64)(183782)<<32;y0=t1;}
{fv=__builtin_add_overflow(a,((i64)y0*16<<9),&a);fz=fe=a;}
goto L12f;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.r1=r1;S.m1=m1;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;r1=S.r1;m1=S.m1;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_29cab_2(State& S){
i64 a=S.a;u32 r1=S.r1;u32 m1=S.m1;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{SPILL;f_13c_1(S);FILL;}
{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r-0x2)&0xffffff;}X[tox(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.r4=r4;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;r4=S.r4;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_29cae_2(State& S){
i64 a=S.a;u32 r4=S.r4;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{SPILL;f_13c_1(S);FILL;}
{fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a;}

{int t1=lim(a);u32 t2=r4;{u32&r=t2;r=(r-0x2)&0xffffff;}X[toy(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.r1=r1;S.m1=m1;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;r1=S.r1;m1=S.m1;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_29cb3_2(State& S){
i64 a=S.a;u32 r1=S.r1;u32 m1=S.m1;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{SPILL;f_140_1(S);FILL;}
{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r+0x6)&0xffffff;}X[tox(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.r4=r4;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;r4=S.r4;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_29cb6_2(State& S){
i64 a=S.a;u32 r4=S.r4;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{SPILL;f_140_1(S);FILL;}
{int t1=lim(a);u32 t2=r4;{u32&r=t2;r=(r+0x6)&0xffffff;}X[toy(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.r1=r1;S.m1=m1;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;r1=S.r1;m1=S.m1;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_29cb9_2(State& S){
i64 a=S.a;u32 r1=S.r1;u32 m1=S.m1;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{SPILL;f_13b_2(S);FILL;}
{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r+0x7)&0xffffff;}X[tox(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.r1=r1;S.m1=m1;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;r1=S.r1;m1=S.m1;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_29cbc_2(State& S){
i64 a=S.a;u32 r1=S.r1;u32 m1=S.m1;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{SPILL;f_13b_2(S);FILL;}
{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r+0x8)&0xffffff;}X[tox(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.r4=r4;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;r4=S.r4;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_29cbf_2(State& S){
i64 a=S.a;u32 r4=S.r4;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{SPILL;f_13b_2(S);FILL;}
{int t1=lim(a);u32 t2=r4;{u32&r=t2;r=(r+0x8)&0xffffff;}X[toy(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.r1=r1;S.m1=m1;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;r1=S.r1;m1=S.m1;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_29cc2_2(State& S){
i64 a=S.a;i64 b=S.b;u32 r1=S.r1;u32 m1=S.m1;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{SPILL;f_140_1(S);FILL;}
{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r+0xb)&0xffffff;}X[tox(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.r4=r4;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;r4=S.r4;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_29cc5_2(State& S){
i64 a=S.a;i64 b=S.b;u32 r4=S.r4;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{SPILL;f_140_1(S);FILL;}
{int t1=lim(a);u32 t2=r4;{u32&r=t2;r=(r+0xb)&0xffffff;}X[toy(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.r1=r1;S.m1=m1;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;r1=S.r1;m1=S.m1;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_29cc8_2(State& S){
i64 a=S.a;u32 r1=S.r1;u32 m1=S.m1;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{SPILL;f_13b_2(S);FILL;}
{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r+0xc)&0xffffff;}X[tox(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.r4=r4;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;r4=S.r4;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_29ccb_2(State& S){
i64 a=S.a;u32 r4=S.r4;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{SPILL;f_13b_2(S);FILL;}
{int t1=lim(a);u32 t2=r4;{u32&r=t2;r=(r+0xc)&0xffffff;}X[toy(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.x1=x1;S.y0=y0;S.r1=r1;S.r2=r2;S.r4=r4;S.m1=m1;S.m2=m2;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;x1=S.x1;y0=S.y0;r1=S.r1;r2=S.r2;r4=S.r4;m1=S.m1;m2=S.m2;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_29cce_2(State& S){
i64 a=S.a;int x0=S.x0;int x1=S.x1;int y0=S.y0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
L29cce:;
{int t1=lim(a);a=(i64)(183825)<<32;y0=t1;}
{fv=__builtin_add_overflow(a,((i64)y0*128<<9),&a);fz=fe=a;}
{x1=183829;}
{int t1=lim(a);{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;r2=(t1)&0xffffff;}
if((fz<0)==fv)goto L29cda;
{int t1=X[atx(r2)];a=0;fz=fe=0;fv=0;x0=t1;}
{int t1=x0;u32 t2=r1;{u32&r=t2;r=(r+0xe)&0xffffff;}X[tox(t2)]=t1;}
{int t1=lim(a);u32 t2=r4;{u32&r=t2;r=(r+0xe)&0xffffff;}X[toy(t2)]=t1;}
SPILL;return;
L29cda:;{a=((i64)y0<<32);x1=262144;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=3269;}
{int t1=x0;u32 t2=r1;{u32&r=t2;r=(r+0xe)&0xffffff;}X[tox(t2)]=t1;}
{int t1=lim(a);a=(i64)(187610)<<32;y0=t1;}
{fv=__builtin_add_overflow(a,((i64)y0*128<<9),&a);fz=fe=a;}
{x0=187618;}
{int t1=lim(a);{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;r2=(t1)&0xffffff;}
if((fz!=0&&(fz<0)==fv)){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
if((fz!=0&&(fz<0)==fv))goto L29cce;
{int t1=X[aty(r2)];x0=t1;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r+0xe)&0xffffff;}X[toy(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.y0=y0;S.r1=r1;S.m1=m1;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;y0=S.y0;r1=S.r1;m1=S.m1;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_29ce9_2(State& S){
i64 a=S.a;int y0=S.y0;u32 r1=S.r1;u32 m1=S.m1;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{SPILL;f_144_1(S);FILL;}
{int t1=lim(a);a=(i64)(183820)<<32;y0=t1;}
{fv=__builtin_add_overflow(a,((i64)y0*4<<9),&a);fz=fe=a;}
{SPILL;f_12f_1(S);FILL;}
{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r+0xf)&0xffffff;}X[tox(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.r4=r4;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;r4=S.r4;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_29cf0_2(State& S){
i64 a=S.a;u32 r4=S.r4;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{SPILL;f_149_1(S);FILL;}
{int t1=lim(a);u32 t2=r4;{u32&r=t2;r=(r+0xf)&0xffffff;}X[toy(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.r1=r1;S.m1=m1;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;r1=S.r1;m1=S.m1;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_29cf3_2(State& S){
i64 a=S.a;u32 r1=S.r1;u32 m1=S.m1;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{SPILL;f_149_1(S);FILL;}
{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r+0x10)&0xffffff;}X[tox(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.r4=r4;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;r4=S.r4;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_29cf6_2(State& S){
i64 a=S.a;u32 r4=S.r4;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{SPILL;f_149_1(S);FILL;}
{int t1=lim(a);u32 t2=r4;{u32&r=t2;r=(r+0x10)&0xffffff;}X[toy(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.r4=r4;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;r4=S.r4;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_29cf9_2(State& S){
i64 a=S.a;u32 r4=S.r4;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;

{int t1=lim(a);u32 t2=r4;{u32&r=t2;r=(r+0x3)&0xffffff;}X[toy(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.n0=n0;S.n2=n2;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;n0=S.n0;n2=S.n2;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_29cfc_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 n0=S.n0;u32 n2=S.n2;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc29d3a=0;
{int t1=lim(a);{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;y1=t1;}
{SPILL;f_2d2_2(S);FILL;}
{{i64 s=a;int n=2;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}

{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r+0x4)&0xffffff;}X[tox(t2)]=t1;}
{SPILL;f_29b74_1(S);FILL;}
goto L29d06;
L29d06:;{r2=(2299)&0xffffff;}
{u32 t1=r4;{u32&r=t1;r=(r+0x4)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}

{int t1=lim(a);fz=fe=a;fv=0;y0=t1;}
{u32 t1=r2;int t2=X[atx(t1)],t3=X[aty(t1)];r2=(r2+1)&0xffffff;a=(i64)(t2)<<32;b=(i64)(t3)<<32;}
{u32 t1=r2;int t2=X[atx(t1)],t3=X[aty(t1)];r2=(r2+1)&0xffffff;x1=t2;x0=t3;}
if((fz<0)!=fv)goto L29d0f;
{int t1=X[atx(r2)],t2=X[aty(r2)];x1=t1;x0=t2;}
L29d0f:;{fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;}
{fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;}
{int t1=lim(a);y1=t1;}
{int t1=lim(b);y0=t1;}
{u32 t1=r1;{u32&r=t1;r=(r+0x4)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{a=((i64)x0*y1<<9);fv=0;fz=fe=a;}
{b=((i64)y0*x0<<9);fv=0;fz=fe=b;}
{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r+0x5)&0xffffff;}X[tox(t2)]=t1;}
{int t1=lim(b);u32 t2=r4;{u32&r=t2;r=(r+0x5)&0xffffff;}X[toy(t2)]=t1;}
{u32 t1=r1;{u32&r=t1;r=(r+0x11)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
goto L29d23;
L29d23:;{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r+0x11)&0xffffff;}X[tox(t2)]=t1;}
{SPILL;f_2c6_1(S);FILL;}
{int t1=lim(a);y0=t1;}
{u32 t1=r1;{u32&r=t1;r=(r+0x4)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{a=((i64)y0*x0<<9);fv=0;fz=fe=a;}
{u32 t1=r4;{u32&r=t1;r=(r+0x12)&0xffffff;}int t2=X[aty(t1)];b=(i64)(t2)<<32;}
{fz=fe=b;fv=0;}
if(fz!=0)goto L29d2c;
{{i64 s=a;int n=2;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
L29d2c:;{{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;x0=1;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{int t1=sx(r1);x0=t1;}
{int t1=lim(a);u32 t2=r4;{u32&r=t2;r=(r+0x11)&0xffffff;}X[toy(t2)]=t1;}
{int t1=lim(a);fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a;y1=t1;}
{r2=(23)&0xffffff;}
{r0=(63)&0xffffff;}
{int t1=lim(a);y0=t1;}
{n2=(45)&0xffffff;}
{int t1=sx(n2);n0=(t1)&0xffffff;}
{int t1=X[0x2cc1a];a=(i64)(t1)<<32;}
lc29d3a=lim(a)&0xffffff;if(!lc29d3a)goto L29d47;
L29d3c:;{int t1=X[atx(r2)];a=(i64)(t1)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0)goto L29d45;
{int t1=X[aty(r0)];a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;}
if((fz<0)==fv){a=((i64)y1<<32);}
if((fz<0)!=fv){a=((i64)y0<<32);}

{int t1=lim(a);X[toy(r0)]=t1;}
L29d45:;{r0=(r0+n0)&0xffffff;}
{r2=(r2+n2)&0xffffff;} E29d3a:if(--lc29d3a>0)goto L29d3c;
L29d47:;{int t1=X[0x2caf2];a=(i64)(t1)<<32;}
{{u64 q=((i64)513<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}

{int t1=lim(a);X[0x2caf2]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.n0=n0;S.n2=n2;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;n0=S.n0;n2=S.n2;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_29d04_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 n0=S.n0;u32 n2=S.n2;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc29d3a=0;
{SPILL;f_13b_2(S);FILL;}
{int t1=lim(a);u32 t2=r4;{u32&r=t2;r=(r+0x4)&0xffffff;}X[toy(t2)]=t1;}
{r2=(2299)&0xffffff;}
{u32 t1=r4;{u32&r=t1;r=(r+0x4)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}

{int t1=lim(a);fz=fe=a;fv=0;y0=t1;}
{u32 t1=r2;int t2=X[atx(t1)],t3=X[aty(t1)];r2=(r2+1)&0xffffff;a=(i64)(t2)<<32;b=(i64)(t3)<<32;}
{u32 t1=r2;int t2=X[atx(t1)],t3=X[aty(t1)];r2=(r2+1)&0xffffff;x1=t2;x0=t3;}
if((fz<0)!=fv)goto L29d0f;
{int t1=X[atx(r2)],t2=X[aty(r2)];x1=t1;x0=t2;}
L29d0f:;{fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;}
{fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;}
{int t1=lim(a);y1=t1;}
{int t1=lim(b);y0=t1;}
{u32 t1=r1;{u32&r=t1;r=(r+0x4)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{a=((i64)x0*y1<<9);fv=0;fz=fe=a;}
{b=((i64)y0*x0<<9);fv=0;fz=fe=b;}
{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r+0x5)&0xffffff;}X[tox(t2)]=t1;}
{int t1=lim(b);u32 t2=r4;{u32&r=t2;r=(r+0x5)&0xffffff;}X[toy(t2)]=t1;}
{u32 t1=r1;{u32&r=t1;r=(r+0x11)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
goto L29d23;
L29d23:;{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r+0x11)&0xffffff;}X[tox(t2)]=t1;}
{SPILL;f_2c6_1(S);FILL;}
{int t1=lim(a);y0=t1;}
{u32 t1=r1;{u32&r=t1;r=(r+0x4)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{a=((i64)y0*x0<<9);fv=0;fz=fe=a;}
{u32 t1=r4;{u32&r=t1;r=(r+0x12)&0xffffff;}int t2=X[aty(t1)];b=(i64)(t2)<<32;}
{fz=fe=b;fv=0;}
if(fz!=0)goto L29d2c;
{{i64 s=a;int n=2;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
L29d2c:;{{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;x0=1;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{int t1=sx(r1);x0=t1;}
{int t1=lim(a);u32 t2=r4;{u32&r=t2;r=(r+0x11)&0xffffff;}X[toy(t2)]=t1;}
{int t1=lim(a);fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a;y1=t1;}
{r2=(23)&0xffffff;}
{r0=(63)&0xffffff;}
{int t1=lim(a);y0=t1;}
{n2=(45)&0xffffff;}
{int t1=sx(n2);n0=(t1)&0xffffff;}
{int t1=X[0x2cc1a];a=(i64)(t1)<<32;}
lc29d3a=lim(a)&0xffffff;if(!lc29d3a)goto L29d47;
L29d3c:;{int t1=X[atx(r2)];a=(i64)(t1)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0)goto L29d45;
{int t1=X[aty(r0)];a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;}
if((fz<0)==fv){a=((i64)y1<<32);}
if((fz<0)!=fv){a=((i64)y0<<32);}

{int t1=lim(a);X[toy(r0)]=t1;}
L29d45:;{r0=(r0+n0)&0xffffff;}
{r2=(r2+n2)&0xffffff;} E29d3a:if(--lc29d3a>0)goto L29d3c;
L29d47:;{int t1=X[0x2caf2];a=(i64)(t1)<<32;}
{{u64 q=((i64)513<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}

{int t1=lim(a);X[0x2caf2]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.n0=n0;S.n2=n2;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;n0=S.n0;n2=S.n2;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_29d1a_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 n0=S.n0;u32 n2=S.n2;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc29d3a=0;

{x0=65536;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz!=0&&(fz<0)==fv)){a=((i64)x0<<32);}

{b=a;x0=65536;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{u32 t1=r1;{u32&r=t1;r=(r+0x11)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{int t1=lim(b);u32 t2=r4;{u32&r=t2;r=(r+0x12)&0xffffff;}X[toy(t2)]=t1;}
{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r+0x11)&0xffffff;}X[tox(t2)]=t1;}
{SPILL;f_2c6_1(S);FILL;}
{int t1=lim(a);y0=t1;}
{u32 t1=r1;{u32&r=t1;r=(r+0x4)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{a=((i64)y0*x0<<9);fv=0;fz=fe=a;}
{u32 t1=r4;{u32&r=t1;r=(r+0x12)&0xffffff;}int t2=X[aty(t1)];b=(i64)(t2)<<32;}
{fz=fe=b;fv=0;}
if(fz!=0)goto L29d2c;
{{i64 s=a;int n=2;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
L29d2c:;{{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;x0=1;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{int t1=sx(r1);x0=t1;}
{int t1=lim(a);u32 t2=r4;{u32&r=t2;r=(r+0x11)&0xffffff;}X[toy(t2)]=t1;}
{int t1=lim(a);fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a;y1=t1;}
{r2=(23)&0xffffff;}
{r0=(63)&0xffffff;}
{int t1=lim(a);y0=t1;}
{n2=(45)&0xffffff;}
{int t1=sx(n2);n0=(t1)&0xffffff;}
{int t1=X[0x2cc1a];a=(i64)(t1)<<32;}
lc29d3a=lim(a)&0xffffff;if(!lc29d3a)goto L29d47;
L29d3c:;{int t1=X[atx(r2)];a=(i64)(t1)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0)goto L29d45;
{int t1=X[aty(r0)];a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;}
if((fz<0)==fv){a=((i64)y1<<32);}
if((fz<0)!=fv){a=((i64)y0<<32);}

{int t1=lim(a);X[toy(r0)]=t1;}
L29d45:;{r0=(r0+n0)&0xffffff;}
{r2=(r2+n2)&0xffffff;} E29d3a:if(--lc29d3a>0)goto L29d3c;
L29d47:;{int t1=X[0x2caf2];a=(i64)(t1)<<32;}
{{u64 q=((i64)513<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}

{int t1=lim(a);X[0x2caf2]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.n0=n0;S.n2=n2;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;n0=S.n0;n2=S.n2;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_29d23_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 n0=S.n0;u32 n2=S.n2;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc29d3a=0;
{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r+0x11)&0xffffff;}X[tox(t2)]=t1;}
{SPILL;f_2c6_1(S);FILL;}
{int t1=lim(a);y0=t1;}
{u32 t1=r1;{u32&r=t1;r=(r+0x4)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{a=((i64)y0*x0<<9);fv=0;fz=fe=a;}
{u32 t1=r4;{u32&r=t1;r=(r+0x12)&0xffffff;}int t2=X[aty(t1)];b=(i64)(t2)<<32;}
{fz=fe=b;fv=0;}
if(fz!=0)goto L29d2c;
{{i64 s=a;int n=2;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
L29d2c:;{{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;x0=1;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{int t1=sx(r1);x0=t1;}
{int t1=lim(a);u32 t2=r4;{u32&r=t2;r=(r+0x11)&0xffffff;}X[toy(t2)]=t1;}
{int t1=lim(a);fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a;y1=t1;}
{r2=(23)&0xffffff;}
{r0=(63)&0xffffff;}
{int t1=lim(a);y0=t1;}
{n2=(45)&0xffffff;}
{int t1=sx(n2);n0=(t1)&0xffffff;}
{int t1=X[0x2cc1a];a=(i64)(t1)<<32;}
lc29d3a=lim(a)&0xffffff;if(!lc29d3a)goto L29d47;
L29d3c:;{int t1=X[atx(r2)];a=(i64)(t1)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0)goto L29d45;
{int t1=X[aty(r0)];a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;}
if((fz<0)==fv){a=((i64)y1<<32);}
if((fz<0)!=fv){a=((i64)y0<<32);}

{int t1=lim(a);X[toy(r0)]=t1;}
L29d45:;{r0=(r0+n0)&0xffffff;}
{r2=(r2+n2)&0xffffff;} E29d3a:if(--lc29d3a>0)goto L29d3c;
L29d47:;{int t1=X[0x2caf2];a=(i64)(t1)<<32;}
{{u64 q=((i64)513<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}

{int t1=lim(a);X[0x2caf2]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.r1=r1;S.m1=m1;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;r1=S.r1;m1=S.m1;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_29d4f_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;u32 r1=S.r1;u32 m1=S.m1;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{SPILL;f_2c6_1(S);FILL;}
{fz=fe=a;fv=0;}
if(fz!=0)goto L29d5b;
{int t1=X[0x2f0c1];b=(i64)(t1)<<32;}
{fz=fe=b;fv=0;}
if(fz!=0)goto L29d5b;
{x0=-1;}
{u32 t1=r1;{u32&r=t1;r=(r-0x3d)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{fz=fe=b;fv=0;}
if(fz!=0){a=((i64)x0<<32);}
L29d5b:;{u32 t1=r1;{u32&r=t1;r=(r+0x12)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{fz=fe=b;fv=0;}
{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r+0x12)&0xffffff;}X[tox(t2)]=t1;}
if(fz==0){SPILL;f_29eaf_2(S);FILL;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_29d60_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.r1=r1;S.m1=m1;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;r1=S.r1;m1=S.m1;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_29d61(State& S){
i64 a=S.a;u32 r1=S.r1;u32 m1=S.m1;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{u32 t1=r1;{u32&r=t1;r=(r+0x12)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{fz=fe=a;fv=0;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}

{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r+0x12)&0xffffff;}X[tox(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.y0=y0;S.r1=r1;S.r2=r2;S.m1=m1;S.m2=m2;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;y0=S.y0;r1=S.r1;r2=S.r2;m1=S.m1;m2=S.m2;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_29d67_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int y0=S.y0;u32 r1=S.r1;u32 r2=S.r2;u32 m1=S.m1;u32 m2=S.m2;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;

{a=(i64)(131074)<<32;}
{fv=__builtin_add_overflow(a,((i64)y0*256<<9),&a);fz=fe=a;}
{x0=131202;}
{int v=sx(a>>32);fc=v>>0&1;set1(a,sx(v&~0x1));}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x0=131074;}
if((fz!=0&&(fz<0)==fv)){a=((i64)x0<<32);}

{int t1=lim(a);r2=(t1)&0xffffff;}
{b=(i64)(131072)<<32;}
{{i64 s=b;int n=5;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{u32 t1=r2;int t2=X[aty(t1)];r2=(r2+1)&0xffffff;a=(i64)(t2)<<32;}
{int t1=X[aty(r2)];{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t1;}
{int t1=x0;u32 t2=r1;{u32&r=t2;r=(r+0xa)&0xffffff;}X[tox(t2)]=t1;}
{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r+0x9)&0xffffff;}X[tox(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.y0=y0;S.r2=r2;S.r4=r4;S.m2=m2;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;y0=S.y0;r2=S.r2;r4=S.r4;m2=S.m2;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_29d7b_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int y0=S.y0;u32 r2=S.r2;u32 r4=S.r4;u32 m2=S.m2;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;

{a=(i64)(131074)<<32;}
{fv=__builtin_add_overflow(a,((i64)y0*256<<9),&a);fz=fe=a;}
{x0=131202;}
{int v=sx(a>>32);fc=v>>0&1;set1(a,sx(v&~0x1));}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x0=131074;}
if((fz!=0&&(fz<0)==fv)){a=((i64)x0<<32);}

{int t1=lim(a);r2=(t1)&0xffffff;}
{b=(i64)(131072)<<32;}
{{i64 s=b;int n=5;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{u32 t1=r2;int t2=X[aty(t1)];r2=(r2+1)&0xffffff;a=(i64)(t2)<<32;}
{int t1=X[aty(r2)];{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t1;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r+0xa)&0xffffff;}X[toy(t2)]=t1;}
{int t1=lim(a);u32 t2=r4;{u32&r=t2;r=(r+0x9)&0xffffff;}X[toy(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y1=y1;S.r1=r1;S.r4=r4;S.m1=m1;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y1=S.y1;r1=S.r1;r4=S.r4;m1=S.m1;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_29d8f_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y1=S.y1;u32 r1=S.r1;u32 r4=S.r4;u32 m1=S.m1;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;

{{u64 q=((i64)131072<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}

{int t1=lim(a);u32 t2=r4;{u32&r=t2;r=(r+0x13)&0xffffff;}X[toy(t2)]=t1;}
goto L29d97;
L29d97:;{u32 t1=r4;{u32&r=t1;r=(r+0x13)&0xffffff;}int t2=X[aty(t1)];b=(i64)(t2)<<32;}
{{u64 q=((i64)262144<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if(fz==0)goto L29dbc;
{fz=fe=b;fv=0;}
if((fz!=0&&(fz<0)==fv))goto L29daf;
{u32 t1=r1;{u32&r=t1;r=(r+0x13)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;x0=4194304;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{SPILL;f_29ca6_2(S);FILL;}
{{i64 s=a;int n=2;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{x1=-65536;}
{u32 t1=r4;{u32&r=t1;r=(r+0x13)&0xffffff;}int t2=X[aty(t1)];b=(i64)(t2)<<32;}
{int t1=lim(a);a=0;fz=fe=0;fv=0;y1=t1;}
{{u64 q=((i64)x1<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;x0=0;}
if((fz==0||(fz<0)!=fv)){a=((i64)y1<<32);}
{int t1=x0;u32 t2=r1;{u32&r=t2;r=(r+0xd)&0xffffff;}X[tox(t2)]=t1;}
{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r+0x0)&0xffffff;}X[tox(t2)]=t1;}
{{u64 q=((i64)x1<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;a=(i64)(0)<<32;}
if((fz<0)==fv){a=((i64)y1<<32);}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r+0xd)&0xffffff;}X[toy(t2)]=t1;}
{int t1=lim(a);u32 t2=r4;{u32&r=t2;r=(r+0x0)&0xffffff;}X[toy(t2)]=t1;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r+0x15)&0xffffff;}X[toy(t2)]=t1;}
SPILL;return;
L29daf:;{u32 t1=r1;{u32&r=t1;r=(r+0x13)&0xffffff;}int t2=X[atx(t1)];y1=t2;}
{u32 t1=r4;{u32&r=t1;r=(r+0x13)&0xffffff;}int t2=X[aty(t1)];b=(i64)(t2)<<32;}
{a=0;fz=fe=0;fv=0;x1=131072;}
{{u64 q=((i64)x1<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;x0=0;}
if((fz==0||(fz<0)!=fv)){a=((i64)y1<<32);}
{int t1=x0;u32 t2=r1;{u32&r=t2;r=(r+0x0)&0xffffff;}X[tox(t2)]=t1;}
{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r+0xd)&0xffffff;}X[tox(t2)]=t1;}
{{u64 q=((i64)x1<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;a=(i64)(0)<<32;}
if((fz<0)==fv){a=((i64)y1<<32);}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r+0x0)&0xffffff;}X[toy(t2)]=t1;}
{int t1=lim(a);u32 t2=r4;{u32&r=t2;r=(r+0xd)&0xffffff;}X[toy(t2)]=t1;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r+0x15)&0xffffff;}X[toy(t2)]=t1;}
SPILL;return;
L29dbc:;{u32 t1=r1;{u32&r=t1;r=(r+0x13)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r+0x15)&0xffffff;}X[toy(t2)]=t1;}
{x0=0;}
{int t1=x0;u32 t2=r1;{u32&r=t2;r=(r+0x0)&0xffffff;}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r+0x0)&0xffffff;}X[toy(t2)]=t1;}
{int t1=x0;u32 t2=r1;{u32&r=t2;r=(r+0xd)&0xffffff;}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r+0xd)&0xffffff;}X[toy(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y1=y1;S.r1=r1;S.r4=r4;S.m1=m1;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y1=S.y1;r1=S.r1;r4=S.r4;m1=S.m1;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_29d95_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y1=S.y1;u32 r1=S.r1;u32 r4=S.r4;u32 m1=S.m1;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r+0x13)&0xffffff;}X[tox(t2)]=t1;}
goto L29d97;
L29d97:;{u32 t1=r4;{u32&r=t1;r=(r+0x13)&0xffffff;}int t2=X[aty(t1)];b=(i64)(t2)<<32;}
{{u64 q=((i64)262144<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if(fz==0)goto L29dbc;
{fz=fe=b;fv=0;}
if((fz!=0&&(fz<0)==fv))goto L29daf;
{u32 t1=r1;{u32&r=t1;r=(r+0x13)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;x0=4194304;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{SPILL;f_29ca6_2(S);FILL;}
{{i64 s=a;int n=2;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{x1=-65536;}
{u32 t1=r4;{u32&r=t1;r=(r+0x13)&0xffffff;}int t2=X[aty(t1)];b=(i64)(t2)<<32;}
{int t1=lim(a);a=0;fz=fe=0;fv=0;y1=t1;}
{{u64 q=((i64)x1<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;x0=0;}
if((fz==0||(fz<0)!=fv)){a=((i64)y1<<32);}
{int t1=x0;u32 t2=r1;{u32&r=t2;r=(r+0xd)&0xffffff;}X[tox(t2)]=t1;}
{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r+0x0)&0xffffff;}X[tox(t2)]=t1;}
{{u64 q=((i64)x1<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;a=(i64)(0)<<32;}
if((fz<0)==fv){a=((i64)y1<<32);}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r+0xd)&0xffffff;}X[toy(t2)]=t1;}
{int t1=lim(a);u32 t2=r4;{u32&r=t2;r=(r+0x0)&0xffffff;}X[toy(t2)]=t1;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r+0x15)&0xffffff;}X[toy(t2)]=t1;}
SPILL;return;
L29daf:;{u32 t1=r1;{u32&r=t1;r=(r+0x13)&0xffffff;}int t2=X[atx(t1)];y1=t2;}
{u32 t1=r4;{u32&r=t1;r=(r+0x13)&0xffffff;}int t2=X[aty(t1)];b=(i64)(t2)<<32;}
{a=0;fz=fe=0;fv=0;x1=131072;}
{{u64 q=((i64)x1<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;x0=0;}
if((fz==0||(fz<0)!=fv)){a=((i64)y1<<32);}
{int t1=x0;u32 t2=r1;{u32&r=t2;r=(r+0x0)&0xffffff;}X[tox(t2)]=t1;}
{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r+0xd)&0xffffff;}X[tox(t2)]=t1;}
{{u64 q=((i64)x1<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;a=(i64)(0)<<32;}
if((fz<0)==fv){a=((i64)y1<<32);}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r+0x0)&0xffffff;}X[toy(t2)]=t1;}
{int t1=lim(a);u32 t2=r4;{u32&r=t2;r=(r+0xd)&0xffffff;}X[toy(t2)]=t1;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r+0x15)&0xffffff;}X[toy(t2)]=t1;}
SPILL;return;
L29dbc:;{u32 t1=r1;{u32&r=t1;r=(r+0x13)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r+0x15)&0xffffff;}X[toy(t2)]=t1;}
{x0=0;}
{int t1=x0;u32 t2=r1;{u32&r=t2;r=(r+0x0)&0xffffff;}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r+0x0)&0xffffff;}X[toy(t2)]=t1;}
{int t1=x0;u32 t2=r1;{u32&r=t2;r=(r+0xd)&0xffffff;}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r+0xd)&0xffffff;}X[toy(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.r1=r1;S.m1=m1;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;r1=S.r1;m1=S.m1;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_29dc4_2(State& S){
i64 a=S.a;u32 r1=S.r1;u32 m1=S.m1;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;

{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r+0x14)&0xffffff;}X[tox(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r2=r2;S.r6=r6;S.n2=n2;S.n6=n6;S.m0=m0;S.m2=m2;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r2=S.r2;r6=S.r6;n2=S.n2;n6=S.n6;m0=S.m0;m2=S.m2;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_29dc7_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r2=S.r2;u32 r6=S.r6;u32 n2=S.n2;u32 n6=S.n6;u32 m0=S.m0;u32 m2=S.m2;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc29de3=0;
{int t1=X[0x2ce26];x0=t1;}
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
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r6=r6;S.n0=n0;S.n1=n1;S.n2=n2;S.n4=n4;S.n5=n5;S.n6=n6;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r6=S.r6;n0=S.n0;n1=S.n1;n2=S.n2;n4=S.n4;n5=S.n5;n6=S.n6;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_29dee_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r6=S.r6;u32 n0=S.n0;u32 n1=S.n1;u32 n2=S.n2;u32 n4=S.n4;u32 n5=S.n5;u32 n6=S.n6;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lca71=0;int lca75=0;int lc29de3=0;int lc29e06=0;int lc29e3d=0;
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
void f_29e6e_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r6=S.r6;u32 n0=S.n0;u32 n1=S.n1;u32 n2=S.n2;u32 n4=S.n4;u32 n5=S.n5;u32 n6=S.n6;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lca71=0;int lca75=0;int lc29de3=0;
goto L29e6e;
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
#define SPILL S.a=a;S.r0=r0;S.n0=n0;S.m0=m0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;r0=S.r0;n0=S.n0;m0=S.m0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_29e97(State& S){
i64 a=S.a;u32 r0=S.r0;u32 n0=S.n0;u32 m0=S.m0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc29e99=0;
{r0=(54)&0xffffff;}
{n0=(45)&0xffffff;}
lc29e99=45;if(!lc29e99)goto L29e9e;
L29e9b:;{SPILL;f_282ad(S);FILL;}
{int t1=lim(a);u32 t2=r0;r0=(r0+n0)&0xffffff;X[tox(t2)]=t1;} E29e99:if(--lc29e99>0)goto L29e9b;
L29e9e:;SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.y0=y0;S.y1=y1;S.r0=r0;S.r2=r2;S.n0=n0;S.m0=m0;S.m2=m2;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;y0=S.y0;y1=S.y1;r0=S.r0;r2=S.r2;n0=S.n0;m0=S.m0;m2=S.m2;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_29e9f_2(State& S){
i64 a=S.a;int x0=S.x0;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r2=S.r2;u32 n0=S.n0;u32 m0=S.m0;u32 m2=S.m2;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc29eb3=0;
goto L29e9f;
L128:;SPILL;return;
L29e9f:;
{int t1=lim(a);x0=t1;a=(i64)(183631)<<32;}
{fv=__builtin_add_overflow(a,((i64)x0*256<<9),&a);fz=fe=a;}

{int t1=lim(a);r2=(t1)&0xffffff;}

{int t1=X[0x2ce2b];a=(i64)(t1)<<32;}
{u32 t1=r2;int t2=X[aty(t1)];r2=(r2+1)&0xffffff;y1=t2;}
{int t1=X[aty(r2)];{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;y0=t1;}
if(fz==0)goto L128;
{int t1=y1;X[0x2ce2b]=t1;}
{int t1=y0;X[0x2ce2c]=t1;}
{r0=(22)&0xffffff;}
{n0=(45)&0xffffff;}
{int t1=X[0x2cc1a];a=(i64)(t1)<<32;}
lc29eb3=lim(a)&0xffffff;if(!lc29eb3)goto L29ebf;
L29eb5:;{u32 t1=r0;{u32&r=t1;r=(r+0x16)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int v=x0;fc=v>>22&1;x0=sx(v|0x400000);}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x16)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r0;{u32&r=t1;r=(r+0x1e)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x1b)&0xffffff;}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x1b)&0xffffff;}X[toy(t2)]=t1;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x1c)&0xffffff;}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x1c)&0xffffff;}X[toy(t2)]=t1;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x29)&0xffffff;}X[tox(t2)]=t1;}
{r0=(r0+n0)&0xffffff;} E29eb3:if(--lc29eb3>0)goto L29eb5;
L29ebf:;SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.r0=r0;S.n0=n0;S.m0=m0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;r0=S.r0;n0=S.n0;m0=S.m0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_29eaf_2(State& S){
i64 a=S.a;int x0=S.x0;u32 r0=S.r0;u32 n0=S.n0;u32 m0=S.m0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc29eb3=0;
{r0=(22)&0xffffff;}
{n0=(45)&0xffffff;}
{int t1=X[0x2cc1a];a=(i64)(t1)<<32;}
lc29eb3=lim(a)&0xffffff;if(!lc29eb3)goto L29ebf;
L29eb5:;{u32 t1=r0;{u32&r=t1;r=(r+0x16)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int v=x0;fc=v>>22&1;x0=sx(v|0x400000);}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x16)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r0;{u32&r=t1;r=(r+0x1e)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x1b)&0xffffff;}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x1b)&0xffffff;}X[toy(t2)]=t1;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x1c)&0xffffff;}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x1c)&0xffffff;}X[toy(t2)]=t1;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x29)&0xffffff;}X[tox(t2)]=t1;}
{r0=(r0+n0)&0xffffff;} E29eb3:if(--lc29eb3>0)goto L29eb5;
L29ebf:;SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.r0=r0;S.n0=n0;S.m0=m0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;r0=S.r0;n0=S.n0;m0=S.m0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_29ec0_2(State& S){
i64 a=S.a;int x0=S.x0;u32 r0=S.r0;u32 n0=S.n0;u32 m0=S.m0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc29eb3=0;
goto L29ec0;
L128:;SPILL;return;
L29eaf:;{r0=(22)&0xffffff;}
{n0=(45)&0xffffff;}
{int t1=X[0x2cc1a];a=(i64)(t1)<<32;}
lc29eb3=lim(a)&0xffffff;if(!lc29eb3)goto L29ebf;
L29eb5:;{u32 t1=r0;{u32&r=t1;r=(r+0x16)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int v=x0;fc=v>>22&1;x0=sx(v|0x400000);}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x16)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r0;{u32&r=t1;r=(r+0x1e)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x1b)&0xffffff;}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x1b)&0xffffff;}X[toy(t2)]=t1;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x1c)&0xffffff;}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x1c)&0xffffff;}X[toy(t2)]=t1;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x29)&0xffffff;}X[tox(t2)]=t1;}
{r0=(r0+n0)&0xffffff;} E29eb3:if(--lc29eb3>0)goto L29eb5;
L29ebf:;SPILL;return;
L29ec0:;
{fz=fe=a;fv=0;x0=128;}
if(fz==0)goto L29eca;
{int t1=X[0x2ce2e];a=(i64)(t1)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0)goto L128;
{SPILL;f_29ed2_2(S);FILL;}
goto L29eaf;
L29eca:;{x0=1;}
{int t1=X[0x2ce2e];a=(i64)(t1)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0)goto L128;
{SPILL;f_29eeb_2(S);FILL;}
goto L29eaf;
}
#undef SPILL
#undef FILL
#define SPILL S.x0=x0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL x0=S.x0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_29ed2_2(State& S){
int x0=S.x0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{x0=128;}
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
#define SPILL S.x0=x0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL x0=S.x0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_29eeb_2(State& S){
int x0=S.x0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{x0=1;}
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
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.n0=n0;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;n0=S.n0;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_29f1e_1(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 n0=S.n0;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc29f45=0;int lc29fc6=0;
goto L29f1e;
L128:;SPILL;return;
L29f09:;{u32 t1=r4;{u32&r=t1;r=(r+0x5)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{fz=fe=a;fv=0;}
if(fz==0)goto L128;
{int t1=lim(a);X[0x2ce43]=t1;}
{u32 t1=r4;{u32&r=t1;r=(r+0x6)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{int t1=x0;X[0x2ce42]=t1;}
{u32 t1=r1;{u32&r=t1;r=(r+0x2)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=x0;X[0x2ce44]=t1;}
{u32 t1=r4;{u32&r=t1;r=(r-0x5)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{int t1=x0;X[0x2ce45]=t1;}
{u32 t1=r4;{u32&r=t1;r=(r+0x9)&0xffffff;}int t2=X[aty(t1)];x1=t2;}
{int t1=x1;X[0x907]=t1;}
{u32 t1=r4;{u32&r=t1;r=(r+0xa)&0xffffff;}int t2=X[aty(t1)];x1=t2;}
{int t1=x1;Y[0x906]=t1;}
goto L29f3f;
L29f1e:;{u32 t1=r1;{u32&r=t1;r=(r-0x13)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{fz=fe=a;fv=0;}
if(fz!=0)goto L128;
{u32 t1=r1;{u32&r=t1;r=(r+0x16)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{x0=65536;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x0=196608;}
if((fz<0)!=fv)goto L128;
if(fz==0)goto L29f09;
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;b=(i64)(4194304)<<32;}
if(fz==0){i64 z=fz,e=fe;int v=fv,c=fc;{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
if((fz!=0&&(fz<0)==fv)){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}

{int t1=lim(b);X[0x2ce42]=t1;}
{u32 t1=r4;{u32&r=t1;r=(r+0x16)&0xffffff;}int t2=X[aty(t1)];y0=t2;}
{u32 t1=r1;{u32&r=t1;r=(r+0x4)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{a=((i64)y0*x0<<9);fv=0;fz=fe=a;}
{{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
if(fz==0)goto L128;
{int t1=lim(a);X[0x2ce43]=t1;}
{u32 t1=r1;{u32&r=t1;r=(r+0x17)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=x0;X[0x2ce44]=t1;}
{u32 t1=r4;{u32&r=t1;r=(r+0x17)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{int t1=x0;X[0x2ce45]=t1;}
{u32 t1=r1;{u32&r=t1;r=(r+0x18)&0xffffff;}int t2=X[atx(t1)];x1=t2;}
{int t1=x1;X[0x907]=t1;}
{u32 t1=r4;{u32&r=t1;r=(r+0x18)&0xffffff;}int t2=X[aty(t1)];x1=t2;}
{int t1=x1;Y[0x906]=t1;}
L29f3f:;{n0=(13)&0xffffff;}
{int t1=Y[0x3];r0=(t1)&0xffffff;}
{r2=(2312)&0xffffff;}

{r0=(r0+n0)&0xffffff;}
lc29f45=15;if(!lc29f45)goto L29f4a;
L29f47:;{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;x1=t2;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;x0=t2;}
{u32 t1=r2;int t2=x1,t3=x0;r2=(r2+1)&0xffffff;X[tox(t1)]=t2;X[toy(t1)]=t3;} E29f45:if(--lc29f45>0)goto L29f47;
L29f4a:;{int t1=X[0x3];r0=(t1)&0xffffff;}
{int t1=X[0x2ce3f];b=(i64)(t1)<<32;}
{int t1=X[0x2ce45];x1=t1;}
{u32 t1=r0;{u32&r=t1;r=(r+0x18)&0xffffff;}int t2=X[atx(t1)];y1=t2;}
{u32 t1=r0;{u32&r=t1;r=(r+0x18)&0xffffff;}int t2=X[aty(t1)];y0=t2;}
{a=-((i64)x1*y0<<9);fv=0;fz=fe=a;}
{u32 t1=r4;{u32&r=t1;r=(r-0x1)&0xffffff;}int t2=X[aty(t1)];x1=t2;}
{int t1=lim(a);int t2=Y[0xa];{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t1;y0=t2;}
{int t1=X[0x2ce1f];fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;y1=t1;}
{fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;n0=(6)&0xffffff;}
{int t1=Y[0xc];fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;y0=t1;}
{u32 t1=r4;{u32&r=t1;r=(r+0x0)&0xffffff;}int t2=X[aty(t1)];x1=t2;}
{int t1=Y[0x9];fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;y0=t1;}
{u32 t1=r4;{u32&r=t1;r=(r+0x7)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;}
{int t1=X[0x2ce44];x0=t1;}
{fv=__builtin_add_overflow(a,((i64)x0*262144<<9),&a);fz=fe=a;}
{u32 t1=r0;{u32&r=t1;r=(r+0x3)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{u32 t1=r4;{u32&r=t1;r=(r+0x2)&0xffffff;}int t2=X[aty(t1)];x1=t2;}
{fv=__builtin_add_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;x0=3932160;}
{fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;}
{SPILL;f_998_1(S);FILL;}
{int t1=lim(b);X[0x2ce27]=t1;}
{int t1=lim(a);X[0x2ce17]=t1;}
{x0=0;}
{int t1=X[0x2ce42];a=(i64)(t1)<<32;}
{int t1=Y[0xb];y1=t1;}
{u32 t1=r1;{u32&r=t1;r=(r+0x7)&0xffffff;}int t2=X[atx(t1)];x1=t2;}
{fv=__builtin_add_overflow(a,((i64)y1*x1<<9),&a);fz=fe=a;y1=4194304;}
if((fz<0)!=fv){a=((i64)x0<<32);}
{{u64 q=((i64)y1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
if((fz<0)==fv){SPILL;f_97a_1(S);FILL;}
if((fz<0)==fv){SPILL;f_2a077_1(S);FILL;}
if((fz<0)!=fv){SPILL;f_2a07c_1(S);FILL;}
{int t1=lim(a);X[0x2ce31]=t1;}
{int t1=X[0x2ce27];{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x0=t1;}
if((fz!=0&&(fz<0)==fv)){a=((i64)y1<<32);}
{int t1=X[0x2ce43];x1=t1;}
{fv=a==INT64_MIN;a=mag(a);fz=fe=a;}
{b=(i64)(-4194304)<<32;}
{int t1=lim(a);{u64 q=a;b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;y1=t1;}
{a=((i64)x1*x0<<9);fv=0;fz=fe=a;}

{int t1=lim(a);x1=t1;}
{int t1=lim(b);a=((i64)y1*x1<<9);fv=0;fz=fe=a;y1=t1;}
{b=-((i64)y1*x1<<9);fv=0;fz=fe=b;x0=0;}
{x1=172141;}
{int t1=lim(b);X[0x906]=t1;}
{int t1=X[0x2ce40];b=(i64)(t1)<<32;}
{{u64 q=((i64)x1<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if(fz==0){i64 z=fz,e=fe;int v=fv,c=fc;{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
{{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}

{int t1=lim(a);X[0x2ce25]=t1;}
{int t1=Y[0x90d];x1=t1;}
{int t1=x1;Y[0x907]=t1;}
{int t1=Y[0xa];y1=t1;}
{u32 t1=r1;{u32&r=t1;r=(r+0xc)&0xffffff;}int t2=X[atx(t1)];x1=t2;}
{a=((i64)y1*x1<<9);fv=0;fz=fe=a;}
{int t1=Y[0xc];fv=__builtin_add_overflow(a,((i64)y1*x1<<9),&a);fz=fe=a;y1=t1;}
{u32 t1=r1;{u32&r=t1;r=(r+0xb)&0xffffff;}int t2=X[atx(t1)];x1=t2;}
{int t1=lim(a);{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t1)<<32;}
{u32 t1=r4;{u32&r=t1;r=(r+0xb)&0xffffff;}int t2=X[aty(t1)];x1=t2;}
{{u64 q=((i64)x1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{int t1=X[0x2f048];a=((i64)y1<<32);x0=t1;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=4194304;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x0=-8388608;}
if((fz!=0&&(fz<0)==fv)){i64 z=fz,e=fe;int v=fv,c=fc;fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
if((fz!=0&&(fz<0)==fv)){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r4;{u32&r=t1;r=(r+0xd)&0xffffff;}int t2=X[aty(t1)];x1=t2;}
{int t1=lim(a);x0=t1;}
{fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;}
{fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;}
{int t1=X[0x90d];y1=t1;}
{int t1=lim(b);X[0x2ce19]=t1;}
{int t1=y1;X[0x2ce1b]=t1;}
{int t1=lim(b);X[0x90d]=t1;}
{int t1=Y[0xa];x1=t1;}
{int t1=x1;u32 t2=r0;{u32&r=t2;r=(r+0x19)&0xffffff;}X[tox(t2)]=t1;}
{int t1=X[0x2ce2c];y1=t1;}
{x0=6291456;}
{u32 t1=r0;{u32&r=t1;r=(r+0x3)&0xffffff;}int t2=X[aty(t1)];b=(i64)(t2)<<32;}
{a=((i64)x0*y1<<9);fv=0;fz=fe=a;x0=-196608;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;x1=65536;}
if(fz==0){a=((i64)x1<<32);}
{x0=131072;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if(fz==0){a=((i64)x1<<32);}

{int t1=lim(a);Y[0x900]=t1;}
{SPILL;f_29fcc_1(S);FILL;}
{n0=(13)&0xffffff;}
{int t1=Y[0x3];r0=(t1)&0xffffff;}
{r2=(2312)&0xffffff;}

{r0=(r0+n0)&0xffffff;}
lc29fc6=15;if(!lc29fc6)goto L29fcb;
L29fc8:;{u32 t1=r2;int t2=X[atx(t1)],t3=X[aty(t1)];r2=(r2+1)&0xffffff;x1=t2;x0=t3;}
{int t1=x1;u32 t2=r0;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r0;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;} E29fc6:if(--lc29fc6>0)goto L29fc8;
L29fcb:;SPILL;return;
}
#undef SPILL
#undef FILL
}
