// SPDX-License-Identifier: GPL-3.0-or-later
// The Biofield's synthesis program, partly translated from an instrument's DSP code. Written by a tool, never edited by hand.
#include "vault_biofield_core.hpp"
namespace biofield {
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n3=n3;S.n4=n4;S.n7=n7;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n3=S.n3;n4=S.n4;n7=S.n7;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_12ab_5(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n3=S.n3;u32 n4=S.n4;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{int t1=X[atx(r5)];u32 t2=r0;int t3=Y[aty(t2)];r0=(r0+1)&0xffffff;x0=t1;a=(i64)(t3)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=Y[aty(r0)];r4=(r4+n4)&0xffffff;x1=t2;b=(i64)(t3)<<32;}
{int t1=X[atx(r4)];{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;y0=t1;}
{{i64 s=b;int n=16;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r2=(t2)&0xffffff;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;r5=(t2)&0xffffff;}
{int t1=sx(b>>32);{u32 s=(b>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;r1=(t1)&0xffffff;}
{int t1=sx(a>>32);u32 t2=r0;r0=(r0+n0)&0xffffff;{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r0=(r0+1)&0xffffff;r4=(r4-1)&0xffffff;x1=t2;y0=t4;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+1)&0xffffff;x1=t2;}
{int t1=sx(b>>8);b=((i64)x1<<32);x0=t1;}
{int t1=Y[aty(r1)];fv=__builtin_sub_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;x1=t1;}
{int t1=y0;u32 t2=r4;r4=(r4-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;b=rnd(b,0);fz=fe=b;X[tox(t2)]=t1;}
{u32 t1=r3;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r3=modu(r3,sx(n3),0x17);r4=(r4+n4)&0xffffff;x0=t2;y0=t4;}
{int t1=lim(b);u32 t2=r7;int t3=lim(b);u32 t4=r0;r7=(r7+n7)&0xffffff;r0=(r0+n0)&0xffffff;fz=fe=a;fv=0;X[tox(t2)]=t1;Y[toy(t4)]=t3;}
if(!((fe>>55)!=(fe>>63))){SPILL;S.call(r2,5);return;}
if(fz<0){SPILL;S.call(r2,5);return;}
{r4=(r4-n4)&0xffffff;{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4-1)&0xffffff;{u32 s=(a>>32)&0xffffff;int n=1;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;y0=t2;}
{int t1=sx(a>>32);x0=t1;}
{int t1=X[0xd];b=-((i64)y0*x0<<9);fv=0;fz=fe=b;x0=t1;}
{int t1=X[atx(r4)];set1(b,(int)(b>>32)&(x0));fz=sx(b>>32);fv=0;r1=(t1)&0xffffff;}
{int t1=sx(r0);{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r4=(t1)&0xffffff;}
{int t1=sx(b>>32);X[0xf]=t1;}
SPILL;S.call(r1,5);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n3=n3;S.n4=n4;S.n7=n7;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n3=S.n3;n4=S.n4;n7=S.n7;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_12ab_6(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n3=S.n3;u32 n4=S.n4;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{int t1=X[atx(r5)];u32 t2=r0;int t3=Y[aty(t2)];r0=wrap(r0,1,0xf);x0=t1;a=(i64)(t3)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=Y[aty(r0)];r4=wrap(r4,(int)n4,0xf);x1=t2;b=(i64)(t3)<<32;}
{int t1=X[atx(r4)];{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;y0=t1;}
{{i64 s=b;int n=16;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{u32 t1=r0;int t2=X[atx(t1)];r0=wrap(r0,1,0xf);{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r2=(t2)&0xffffff;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=wrap(r0,-1,0xf);fv=__builtin_add_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;r5=(t2)&0xffffff;}
{int t1=sx(b>>32);{u32 s=(b>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;r1=(t1)&0xffffff;}
{int t1=sx(a>>32);u32 t2=r0;r0=wrap(r0,(int)n0,0xf);{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r0=wrap(r0,1,0xf);r4=wrap(r4,-1,0xf);x1=t2;y0=t4;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+1)&0xffffff;x1=t2;}
{int t1=sx(b>>8);b=((i64)x1<<32);x0=t1;}
{int t1=Y[aty(r1)];fv=__builtin_sub_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;x1=t1;}
{int t1=y0;u32 t2=r4;r4=wrap(r4,-1,0xf);fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;b=rnd(b,0);fz=fe=b;X[tox(t2)]=t1;}
{u32 t1=r3;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r3=wrap(r3,(int)n3,0x7);r4=wrap(r4,(int)n4,0xf);x0=t2;y0=t4;}
{int t1=lim(b);u32 t2=r7;int t3=lim(b);u32 t4=r0;r7=(r7+n7)&0xffffff;r0=wrap(r0,(int)n0,0xf);fz=fe=a;fv=0;X[tox(t2)]=t1;Y[toy(t4)]=t3;}
if(!((fe>>55)!=(fe>>63))){SPILL;S.call(r2,6);return;}
if(fz<0){SPILL;S.call(r2,6);return;}
{r4=wrap(r4,-(int)n4,0xf);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=wrap(r4,-1,0xf);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;y0=t2;}
{int t1=sx(a>>32);x0=t1;}
{int t1=X[0xd];b=-((i64)y0*x0<<9);fv=0;fz=fe=b;x0=t1;}
{int t1=X[atx(r4)];set1(b,(int)(b>>32)&(x0));fz=sx(b>>32);fv=0;r1=(t1)&0xffffff;}
{int t1=sx(r0);{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r4=(t1)&0xffffff;}
{int t1=sx(b>>32);X[0xf]=t1;}
SPILL;S.call(r1,6);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n3=n3;S.n4=n4;S.n7=n7;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n3=S.n3;n4=S.n4;n7=S.n7;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_12ab_9(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n3=S.n3;u32 n4=S.n4;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{int t1=X[atx(r5)];u32 t2=r0;int t3=Y[aty(t2)];r0=(r0+1)&0xffffff;x0=t1;a=(i64)(t3)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=Y[aty(r0)];r4=(r4+n4)&0xffffff;x1=t2;b=(i64)(t3)<<32;}
{int t1=X[atx(r4)];{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;y0=t1;}
{{i64 s=b;int n=16;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r2=(t2)&0xffffff;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;r5=(t2)&0xffffff;}
{int t1=sx(b>>32);{u32 s=(b>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;r1=(t1)&0xffffff;}
{int t1=sx(a>>32);u32 t2=r0;r0=(r0+n0)&0xffffff;{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r0=(r0+1)&0xffffff;r4=(r4-1)&0xffffff;x1=t2;y0=t4;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+1)&0xffffff;x1=t2;}
{int t1=sx(b>>8);b=((i64)x1<<32);x0=t1;}
{int t1=Y[aty(r1)];fv=__builtin_sub_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;x1=t1;}
{int t1=y0;u32 t2=r4;r4=(r4-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;b=rnd(b,0);fz=fe=b;X[tox(t2)]=t1;}
{u32 t1=r3;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r3=modu(r3,sx(n3),0x17);r4=(r4+n4)&0xffffff;x0=t2;y0=t4;}
{int t1=lim(b);u32 t2=r7;int t3=lim(b);u32 t4=r0;r7=(r7+n7)&0xffffff;r0=(r0+n0)&0xffffff;fz=fe=a;fv=0;X[tox(t2)]=t1;Y[toy(t4)]=t3;}
if(!((fe>>55)!=(fe>>63))){SPILL;S.call(r2,9);return;}
if(fz<0){SPILL;S.call(r2,9);return;}
{r4=(r4-n4)&0xffffff;{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4-1)&0xffffff;{u32 s=(a>>32)&0xffffff;int n=1;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;y0=t2;}
{int t1=sx(a>>32);x0=t1;}
{int t1=X[0xd];b=-((i64)y0*x0<<9);fv=0;fz=fe=b;x0=t1;}
{int t1=X[atx(r4)];set1(b,(int)(b>>32)&(x0));fz=sx(b>>32);fv=0;r1=(t1)&0xffffff;}
{int t1=sx(r0);{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r4=(t1)&0xffffff;}
{int t1=sx(b>>32);X[0xf]=t1;}
SPILL;S.call(r1,9);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n3=n3;S.n4=n4;S.n7=n7;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n3=S.n3;n4=S.n4;n7=S.n7;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_12ab_10(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n3=S.n3;u32 n4=S.n4;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{int t1=X[atx(r5)];u32 t2=r0;int t3=Y[aty(t2)];r0=(r0+1)&0xffffff;x0=t1;a=(i64)(t3)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=Y[aty(r0)];r4=(r4+n4)&0xffffff;x1=t2;b=(i64)(t3)<<32;}
{int t1=X[atx(r4)];{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;y0=t1;}
{{i64 s=b;int n=16;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r2=(t2)&0xffffff;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;r5=(t2)&0xffffff;}
{int t1=sx(b>>32);{u32 s=(b>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;r1=(t1)&0xffffff;}
{int t1=sx(a>>32);u32 t2=r0;r0=(r0+n0)&0xffffff;{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r0=(r0+1)&0xffffff;r4=(r4-1)&0xffffff;x1=t2;y0=t4;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+1)&0xffffff;x1=t2;}
{int t1=sx(b>>8);b=((i64)x1<<32);x0=t1;}
{int t1=Y[aty(r1)];fv=__builtin_sub_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;x1=t1;}
{int t1=y0;u32 t2=r4;r4=(r4-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;b=rnd(b,0);fz=fe=b;X[tox(t2)]=t1;}
{u32 t1=r3;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r3=wrap(r3,(int)n3,0xf);r4=(r4+n4)&0xffffff;x0=t2;y0=t4;}
{int t1=lim(b);u32 t2=r7;int t3=lim(b);u32 t4=r0;r7=(r7+n7)&0xffffff;r0=(r0+n0)&0xffffff;fz=fe=a;fv=0;X[tox(t2)]=t1;Y[toy(t4)]=t3;}
if(!((fe>>55)!=(fe>>63))){SPILL;S.call(r2,10);return;}
if(fz<0){SPILL;S.call(r2,10);return;}
{r4=(r4-n4)&0xffffff;{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4-1)&0xffffff;{u32 s=(a>>32)&0xffffff;int n=1;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;y0=t2;}
{int t1=sx(a>>32);x0=t1;}
{int t1=X[0xd];b=-((i64)y0*x0<<9);fv=0;fz=fe=b;x0=t1;}
{int t1=X[atx(r4)];set1(b,(int)(b>>32)&(x0));fz=sx(b>>32);fv=0;r1=(t1)&0xffffff;}
{int t1=sx(r0);{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r4=(t1)&0xffffff;}
{int t1=sx(b>>32);X[0xf]=t1;}
SPILL;S.call(r1,10);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n3=n3;S.n4=n4;S.n7=n7;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n3=S.n3;n4=S.n4;n7=S.n7;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_12ab_11(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n3=S.n3;u32 n4=S.n4;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{int t1=X[atx(r5)];u32 t2=r0;int t3=Y[aty(t2)];r0=modu(r0,sx(1),0x17);x0=t1;a=(i64)(t3)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=Y[aty(r0)];r4=modu(r4,sx(n4),0x17);x1=t2;b=(i64)(t3)<<32;}
{int t1=X[atx(r4)];{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;y0=t1;}
{{i64 s=b;int n=16;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{u32 t1=r0;int t2=X[atx(t1)];r0=modu(r0,sx(1),0x17);{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r2=(t2)&0xffffff;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=modu(r0,-sx(1),0x17);fv=__builtin_add_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;r5=(t2)&0xffffff;}
{int t1=sx(b>>32);{u32 s=(b>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;r1=(t1)&0xffffff;}
{int t1=sx(a>>32);u32 t2=r0;r0=modu(r0,sx(n0),0x17);{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r0=modu(r0,sx(1),0x17);r4=modu(r4,-sx(1),0x17);x1=t2;y0=t4;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+1)&0xffffff;x1=t2;}
{int t1=sx(b>>8);b=((i64)x1<<32);x0=t1;}
{int t1=Y[aty(r1)];fv=__builtin_sub_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;x1=t1;}
{int t1=y0;u32 t2=r4;r4=modu(r4,-sx(1),0x17);fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;b=rnd(b,0);fz=fe=b;X[tox(t2)]=t1;}
{u32 t1=r3;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r3=wrap(r3,(int)n3,0xf);r4=modu(r4,sx(n4),0x17);x0=t2;y0=t4;}
{int t1=lim(b);u32 t2=r7;int t3=lim(b);u32 t4=r0;r7=wrap(r7,(int)n7,0x1f);r0=modu(r0,sx(n0),0x17);fz=fe=a;fv=0;X[tox(t2)]=t1;Y[toy(t4)]=t3;}
if(!((fe>>55)!=(fe>>63))){SPILL;S.call(r2,11);return;}
if(fz<0){SPILL;S.call(r2,11);return;}
{r4=modu(r4,-sx(n4),0x17);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=modu(r4,-sx(1),0x17);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;y0=t2;}
{int t1=sx(a>>32);x0=t1;}
{int t1=X[0xd];b=-((i64)y0*x0<<9);fv=0;fz=fe=b;x0=t1;}
{int t1=X[atx(r4)];set1(b,(int)(b>>32)&(x0));fz=sx(b>>32);fv=0;r1=(t1)&0xffffff;}
{int t1=sx(r0);{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r4=(t1)&0xffffff;}
{int t1=sx(b>>32);X[0xf]=t1;}
SPILL;S.call(r1,11);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n3=n3;S.n4=n4;S.n7=n7;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n3=S.n3;n4=S.n4;n7=S.n7;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_12ab_12(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n3=S.n3;u32 n4=S.n4;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{int t1=X[atx(r5)];u32 t2=r0;int t3=Y[aty(t2)];r0=wrap(r0,1,0xf);x0=t1;a=(i64)(t3)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=Y[aty(r0)];r4=wrap(r4,(int)n4,0xf);x1=t2;b=(i64)(t3)<<32;}
{int t1=X[atx(r4)];{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;y0=t1;}
{{i64 s=b;int n=16;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{u32 t1=r0;int t2=X[atx(t1)];r0=wrap(r0,1,0xf);{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r2=(t2)&0xffffff;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=wrap(r0,-1,0xf);fv=__builtin_add_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;r5=(t2)&0xffffff;}
{int t1=sx(b>>32);{u32 s=(b>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;r1=(t1)&0xffffff;}
{int t1=sx(a>>32);u32 t2=r0;r0=wrap(r0,(int)n0,0xf);{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r0=wrap(r0,1,0xf);r4=wrap(r4,-1,0xf);x1=t2;y0=t4;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+1)&0xffffff;x1=t2;}
{int t1=sx(b>>8);b=((i64)x1<<32);x0=t1;}
{int t1=Y[aty(r1)];fv=__builtin_sub_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;x1=t1;}
{int t1=y0;u32 t2=r4;r4=wrap(r4,-1,0xf);fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;b=rnd(b,0);fz=fe=b;X[tox(t2)]=t1;}
{u32 t1=r3;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r3=wrap(r3,(int)n3,0x7);r4=wrap(r4,(int)n4,0xf);x0=t2;y0=t4;}
{int t1=lim(b);u32 t2=r7;int t3=lim(b);u32 t4=r0;r7=(r7+n7)&0xffffff;r0=wrap(r0,(int)n0,0xf);fz=fe=a;fv=0;X[tox(t2)]=t1;Y[toy(t4)]=t3;}
if(!((fe>>55)!=(fe>>63))){SPILL;S.call(r2,12);return;}
if(fz<0){SPILL;S.call(r2,12);return;}
{r4=wrap(r4,-(int)n4,0xf);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=wrap(r4,-1,0xf);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;y0=t2;}
{int t1=sx(a>>32);x0=t1;}
{int t1=X[0xd];b=-((i64)y0*x0<<9);fv=0;fz=fe=b;x0=t1;}
{int t1=X[atx(r4)];set1(b,(int)(b>>32)&(x0));fz=sx(b>>32);fv=0;r1=(t1)&0xffffff;}
{int t1=sx(r0);{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r4=(t1)&0xffffff;}
{int t1=sx(b>>32);X[0xf]=t1;}
SPILL;S.call(r1,12);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n3=n3;S.n4=n4;S.n7=n7;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n3=S.n3;n4=S.n4;n7=S.n7;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_12ab_13(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n3=S.n3;u32 n4=S.n4;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{int t1=X[atx(r5)];u32 t2=r0;int t3=Y[aty(t2)];r0=wrap(r0,1,0x1f);x0=t1;a=(i64)(t3)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=Y[aty(r0)];r4=wrap(r4,(int)n4,0x1f);x1=t2;b=(i64)(t3)<<32;}
{int t1=X[atx(r4)];{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;y0=t1;}
{{i64 s=b;int n=16;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{u32 t1=r0;int t2=X[atx(t1)];r0=wrap(r0,1,0x1f);{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r2=(t2)&0xffffff;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=wrap(r0,-1,0x1f);fv=__builtin_add_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;r5=(t2)&0xffffff;}
{int t1=sx(b>>32);{u32 s=(b>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;r1=(t1)&0xffffff;}
{int t1=sx(a>>32);u32 t2=r0;r0=wrap(r0,(int)n0,0x1f);{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r0=wrap(r0,1,0x1f);r4=wrap(r4,-1,0x1f);x1=t2;y0=t4;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+1)&0xffffff;x1=t2;}
{int t1=sx(b>>8);b=((i64)x1<<32);x0=t1;}
{int t1=Y[aty(r1)];fv=__builtin_sub_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;x1=t1;}
{int t1=y0;u32 t2=r4;r4=wrap(r4,-1,0x1f);fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;b=rnd(b,0);fz=fe=b;X[tox(t2)]=t1;}
{u32 t1=r3;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r3=modu(r3,sx(n3),0x17);r4=wrap(r4,(int)n4,0x1f);x0=t2;y0=t4;}
{int t1=lim(b);u32 t2=r7;int t3=lim(b);u32 t4=r0;r7=modu(r7,sx(n7),0x2f);r0=wrap(r0,(int)n0,0x1f);fz=fe=a;fv=0;X[tox(t2)]=t1;Y[toy(t4)]=t3;}
if(!((fe>>55)!=(fe>>63))){SPILL;S.call(r2,13);return;}
if(fz<0){SPILL;S.call(r2,13);return;}
{r4=wrap(r4,-(int)n4,0x1f);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=wrap(r4,-1,0x1f);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;y0=t2;}
{int t1=sx(a>>32);x0=t1;}
{int t1=X[0xd];b=-((i64)y0*x0<<9);fv=0;fz=fe=b;x0=t1;}
{int t1=X[atx(r4)];set1(b,(int)(b>>32)&(x0));fz=sx(b>>32);fv=0;r1=(t1)&0xffffff;}
{int t1=sx(r0);{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r4=(t1)&0xffffff;}
{int t1=sx(b>>32);X[0xf]=t1;}
SPILL;S.call(r1,13);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y1=y1;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r7=r7;S.n1=n1;S.n4=n4;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y1=S.y1;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r7=S.r7;n1=S.n1;n4=S.n4;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_12c4(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y1=S.y1;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r7=S.r7;u32 n1=S.n1;u32 n4=S.n4;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{x1=4773;}
goto L12c9;
L12c9:;{x0=4779;}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=(r-0x6)&0xffffff;}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r-0x7)&0xffffff;}X[tox(t2)]=t1;}
{a=0;fz=fe=0;fv=0;x1=3431;}
{x0=4820;}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=(r+0x5)&0xffffff;}X[tox(t2)]=t1;}
{int t1=lim(a);u32 t2=r4;{u32&r=t2;r=(r+0x1)&0xffffff;}Y[toy(t2)]=t1;}
{int t1=x0;u32 t2=r3;{u32&r=t2;r=(r-0x2)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;a=(i64)(t2)<<32;}
{n1=(256)&0xffffff;}
{{i64 s=a;int n=16;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)2807<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{x1=5236;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r1=(t1)&0xffffff;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;b=(i64)(t2)<<32;}
{{i64 s=b;int n=16;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{u64 q=((i64)x1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;n4=(3)&0xffffff;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+1)&0xffffff;x1=t2;}
{int t1=sx(b>>32);r2=(t1)&0xffffff;}
{int t1=sx(a>>8);a=((i64)x1<<32);x0=t1;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+n1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;y1=t2;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;y1=t2;}
{int t1=Y[aty(r2)];b=((i64)y1<<32);x1=t1;}
{int t1=Y[aty(r1)];fv=__builtin_sub_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;y1=t1;}
{int t1=lim(a);fv=__builtin_add_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;Y[toy(r4)]=t1;}
{int t1=x1;u32 t2=r4;r4=(r4+n4)&0xffffff;X[tox(t2)]=t1;}
{int t1=lim(b);Y[toy(r4)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y1=y1;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r7=r7;S.n1=n1;S.n4=n4;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y1=S.y1;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r7=S.r7;n1=S.n1;n4=S.n4;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_12c4_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y1=S.y1;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r7=S.r7;u32 n1=S.n1;u32 n4=S.n4;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{x1=4773;}
goto L12c9;
L12c9:;{x0=4779;}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=modu(r,-sx(0x6),0x17);}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=modu(r,-sx(0x7),0x17);}X[tox(t2)]=t1;}
{a=0;fz=fe=0;fv=0;x1=3431;}
{x0=4820;}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=modu(r,sx(0x5),0x17);}X[tox(t2)]=t1;}
{int t1=lim(a);u32 t2=r4;{u32&r=t2;r=modu(r,sx(0x1),0x17);}Y[toy(t2)]=t1;}
{int t1=x0;u32 t2=r3;{u32&r=t2;r=wrap(r,-0x2,0xf);}X[tox(t2)]=t1;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=wrap(r7,1,0x1f);a=(i64)(t2)<<32;}
{n1=(256)&0xffffff;}
{{i64 s=a;int n=16;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)2807<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{x1=5236;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r1=(t1)&0xffffff;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=wrap(r7,1,0x1f);{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;b=(i64)(t2)<<32;}
{{i64 s=b;int n=16;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{u64 q=((i64)x1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;n4=(3)&0xffffff;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+1)&0xffffff;x1=t2;}
{int t1=sx(b>>32);r2=(t1)&0xffffff;}
{int t1=sx(a>>8);a=((i64)x1<<32);x0=t1;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+n1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;y1=t2;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;y1=t2;}
{int t1=Y[aty(r2)];b=((i64)y1<<32);x1=t1;}
{int t1=Y[aty(r1)];fv=__builtin_sub_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;y1=t1;}
{int t1=lim(a);fv=__builtin_add_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;Y[toy(r4)]=t1;}
{int t1=x1;u32 t2=r4;r4=modu(r4,sx(n4),0x17);X[tox(t2)]=t1;}
{int t1=lim(b);Y[toy(r4)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y1=y1;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r7=r7;S.n1=n1;S.n4=n4;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y1=S.y1;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r7=S.r7;n1=S.n1;n4=S.n4;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_12c4_3(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y1=S.y1;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r7=S.r7;u32 n1=S.n1;u32 n4=S.n4;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{x1=4773;}
goto L12c9;
L12c9:;{x0=4779;}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=(r-0x6)&0xffffff;}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r-0x7)&0xffffff;}X[tox(t2)]=t1;}
{a=0;fz=fe=0;fv=0;x1=3431;}
{x0=4820;}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=(r+0x5)&0xffffff;}X[tox(t2)]=t1;}
{int t1=lim(a);u32 t2=r4;{u32&r=t2;r=(r+0x1)&0xffffff;}Y[toy(t2)]=t1;}
{int t1=x0;u32 t2=r3;{u32&r=t2;r=wrap(r,-0x2,0xf);}X[tox(t2)]=t1;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;a=(i64)(t2)<<32;}
{n1=(256)&0xffffff;}
{{i64 s=a;int n=16;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)2807<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{x1=5236;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r1=(t1)&0xffffff;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;b=(i64)(t2)<<32;}
{{i64 s=b;int n=16;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{u64 q=((i64)x1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;n4=(3)&0xffffff;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+1)&0xffffff;x1=t2;}
{int t1=sx(b>>32);r2=(t1)&0xffffff;}
{int t1=sx(a>>8);a=((i64)x1<<32);x0=t1;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+n1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;y1=t2;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;y1=t2;}
{int t1=Y[aty(r2)];b=((i64)y1<<32);x1=t1;}
{int t1=Y[aty(r1)];fv=__builtin_sub_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;y1=t1;}
{int t1=lim(a);fv=__builtin_add_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;Y[toy(r4)]=t1;}
{int t1=x1;u32 t2=r4;r4=(r4+n4)&0xffffff;X[tox(t2)]=t1;}
{int t1=lim(b);Y[toy(r4)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y1=y1;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r7=r7;S.n1=n1;S.n4=n4;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y1=S.y1;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r7=S.r7;n1=S.n1;n4=S.n4;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_12c4_4(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y1=S.y1;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r7=S.r7;u32 n1=S.n1;u32 n4=S.n4;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{x1=4773;}
goto L12c9;
L12c9:;{x0=4779;}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=wrap(r,-0x6,0x1f);}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=wrap(r,-0x7,0x1f);}X[tox(t2)]=t1;}
{a=0;fz=fe=0;fv=0;x1=3431;}
{x0=4820;}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=wrap(r,0x5,0x1f);}X[tox(t2)]=t1;}
{int t1=lim(a);u32 t2=r4;{u32&r=t2;r=wrap(r,0x1,0x1f);}Y[toy(t2)]=t1;}
{int t1=x0;u32 t2=r3;{u32&r=t2;r=modu(r,-sx(0x2),0x17);}X[tox(t2)]=t1;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=modu(r7,sx(1),0x2f);a=(i64)(t2)<<32;}
{n1=(256)&0xffffff;}
{{i64 s=a;int n=16;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)2807<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{x1=5236;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r1=(t1)&0xffffff;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=modu(r7,sx(1),0x2f);{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;b=(i64)(t2)<<32;}
{{i64 s=b;int n=16;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{u64 q=((i64)x1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;n4=(3)&0xffffff;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+1)&0xffffff;x1=t2;}
{int t1=sx(b>>32);r2=(t1)&0xffffff;}
{int t1=sx(a>>8);a=((i64)x1<<32);x0=t1;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+n1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;y1=t2;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;y1=t2;}
{int t1=Y[aty(r2)];b=((i64)y1<<32);x1=t1;}
{int t1=Y[aty(r1)];fv=__builtin_sub_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;y1=t1;}
{int t1=lim(a);fv=__builtin_add_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;Y[toy(r4)]=t1;}
{int t1=x1;u32 t2=r4;r4=wrap(r4,(int)n4,0x1f);X[tox(t2)]=t1;}
{int t1=lim(b);Y[toy(r4)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y1=y1;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r7=r7;S.n1=n1;S.n4=n4;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y1=S.y1;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r7=S.r7;n1=S.n1;n4=S.n4;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_12c4_5(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y1=S.y1;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r7=S.r7;u32 n1=S.n1;u32 n4=S.n4;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{x1=4773;}
goto L12c9;
L12c9:;{x0=4779;}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=(r-0x6)&0xffffff;}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r-0x7)&0xffffff;}X[tox(t2)]=t1;}
{a=0;fz=fe=0;fv=0;x1=3431;}
{x0=4820;}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=(r+0x5)&0xffffff;}X[tox(t2)]=t1;}
{int t1=lim(a);u32 t2=r4;{u32&r=t2;r=(r+0x1)&0xffffff;}Y[toy(t2)]=t1;}
{int t1=x0;u32 t2=r3;{u32&r=t2;r=modu(r,-sx(0x2),0x17);}X[tox(t2)]=t1;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;a=(i64)(t2)<<32;}
{n1=(256)&0xffffff;}
{{i64 s=a;int n=16;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)2807<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{x1=5236;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r1=(t1)&0xffffff;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;b=(i64)(t2)<<32;}
{{i64 s=b;int n=16;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{u64 q=((i64)x1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;n4=(3)&0xffffff;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+1)&0xffffff;x1=t2;}
{int t1=sx(b>>32);r2=(t1)&0xffffff;}
{int t1=sx(a>>8);a=((i64)x1<<32);x0=t1;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+n1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;y1=t2;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;y1=t2;}
{int t1=Y[aty(r2)];b=((i64)y1<<32);x1=t1;}
{int t1=Y[aty(r1)];fv=__builtin_sub_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;y1=t1;}
{int t1=lim(a);fv=__builtin_add_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;Y[toy(r4)]=t1;}
{int t1=x1;u32 t2=r4;r4=(r4+n4)&0xffffff;X[tox(t2)]=t1;}
{int t1=lim(b);Y[toy(r4)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y1=y1;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r7=r7;S.n1=n1;S.n4=n4;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y1=S.y1;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r7=S.r7;n1=S.n1;n4=S.n4;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_12c4_6(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y1=S.y1;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r7=S.r7;u32 n1=S.n1;u32 n4=S.n4;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{x1=4773;}
goto L12c9;
L12c9:;{x0=4779;}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=wrap(r,-0x6,0xf);}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=wrap(r,-0x7,0xf);}X[tox(t2)]=t1;}
{a=0;fz=fe=0;fv=0;x1=3431;}
{x0=4820;}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=wrap(r,0x5,0xf);}X[tox(t2)]=t1;}
{int t1=lim(a);u32 t2=r4;{u32&r=t2;r=wrap(r,0x1,0xf);}Y[toy(t2)]=t1;}
{int t1=x0;u32 t2=r3;{u32&r=t2;r=wrap(r,-0x2,0x7);}X[tox(t2)]=t1;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;a=(i64)(t2)<<32;}
{n1=(256)&0xffffff;}
{{i64 s=a;int n=16;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)2807<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{x1=5236;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r1=(t1)&0xffffff;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;b=(i64)(t2)<<32;}
{{i64 s=b;int n=16;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{u64 q=((i64)x1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;n4=(3)&0xffffff;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+1)&0xffffff;x1=t2;}
{int t1=sx(b>>32);r2=(t1)&0xffffff;}
{int t1=sx(a>>8);a=((i64)x1<<32);x0=t1;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+n1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;y1=t2;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;y1=t2;}
{int t1=Y[aty(r2)];b=((i64)y1<<32);x1=t1;}
{int t1=Y[aty(r1)];fv=__builtin_sub_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;y1=t1;}
{int t1=lim(a);fv=__builtin_add_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;Y[toy(r4)]=t1;}
{int t1=x1;u32 t2=r4;r4=wrap(r4,(int)n4,0xf);X[tox(t2)]=t1;}
{int t1=lim(b);Y[toy(r4)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y1=y1;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r7=r7;S.n1=n1;S.n4=n4;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y1=S.y1;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r7=S.r7;n1=S.n1;n4=S.n4;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_12c7(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y1=S.y1;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r7=S.r7;u32 n1=S.n1;u32 n4=S.n4;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{x1=4779;}
{x0=4779;}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=(r-0x6)&0xffffff;}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r-0x7)&0xffffff;}X[tox(t2)]=t1;}
{a=0;fz=fe=0;fv=0;x1=3431;}
{x0=4820;}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=(r+0x5)&0xffffff;}X[tox(t2)]=t1;}
{int t1=lim(a);u32 t2=r4;{u32&r=t2;r=(r+0x1)&0xffffff;}Y[toy(t2)]=t1;}
{int t1=x0;u32 t2=r3;{u32&r=t2;r=(r-0x2)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;a=(i64)(t2)<<32;}
{n1=(256)&0xffffff;}
{{i64 s=a;int n=16;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)2807<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{x1=5236;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r1=(t1)&0xffffff;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;b=(i64)(t2)<<32;}
{{i64 s=b;int n=16;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{u64 q=((i64)x1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;n4=(3)&0xffffff;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+1)&0xffffff;x1=t2;}
{int t1=sx(b>>32);r2=(t1)&0xffffff;}
{int t1=sx(a>>8);a=((i64)x1<<32);x0=t1;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+n1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;y1=t2;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;y1=t2;}
{int t1=Y[aty(r2)];b=((i64)y1<<32);x1=t1;}
{int t1=Y[aty(r1)];fv=__builtin_sub_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;y1=t1;}
{int t1=lim(a);fv=__builtin_add_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;Y[toy(r4)]=t1;}
{int t1=x1;u32 t2=r4;r4=(r4+n4)&0xffffff;X[tox(t2)]=t1;}
{int t1=lim(b);Y[toy(r4)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y1=y1;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r7=r7;S.n1=n1;S.n4=n4;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y1=S.y1;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r7=S.r7;n1=S.n1;n4=S.n4;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_12c7_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y1=S.y1;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r7=S.r7;u32 n1=S.n1;u32 n4=S.n4;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{x1=4779;}
{x0=4779;}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=modu(r,-sx(0x6),0x17);}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=modu(r,-sx(0x7),0x17);}X[tox(t2)]=t1;}
{a=0;fz=fe=0;fv=0;x1=3431;}
{x0=4820;}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=modu(r,sx(0x5),0x17);}X[tox(t2)]=t1;}
{int t1=lim(a);u32 t2=r4;{u32&r=t2;r=modu(r,sx(0x1),0x17);}Y[toy(t2)]=t1;}
{int t1=x0;u32 t2=r3;{u32&r=t2;r=wrap(r,-0x2,0xf);}X[tox(t2)]=t1;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=wrap(r7,1,0x1f);a=(i64)(t2)<<32;}
{n1=(256)&0xffffff;}
{{i64 s=a;int n=16;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)2807<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{x1=5236;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r1=(t1)&0xffffff;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=wrap(r7,1,0x1f);{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;b=(i64)(t2)<<32;}
{{i64 s=b;int n=16;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{u64 q=((i64)x1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;n4=(3)&0xffffff;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+1)&0xffffff;x1=t2;}
{int t1=sx(b>>32);r2=(t1)&0xffffff;}
{int t1=sx(a>>8);a=((i64)x1<<32);x0=t1;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+n1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;y1=t2;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;y1=t2;}
{int t1=Y[aty(r2)];b=((i64)y1<<32);x1=t1;}
{int t1=Y[aty(r1)];fv=__builtin_sub_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;y1=t1;}
{int t1=lim(a);fv=__builtin_add_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;Y[toy(r4)]=t1;}
{int t1=x1;u32 t2=r4;r4=modu(r4,sx(n4),0x17);X[tox(t2)]=t1;}
{int t1=lim(b);Y[toy(r4)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y1=y1;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r7=r7;S.n1=n1;S.n4=n4;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y1=S.y1;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r7=S.r7;n1=S.n1;n4=S.n4;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_12c7_3(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y1=S.y1;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r7=S.r7;u32 n1=S.n1;u32 n4=S.n4;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{x1=4779;}
{x0=4779;}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=(r-0x6)&0xffffff;}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r-0x7)&0xffffff;}X[tox(t2)]=t1;}
{a=0;fz=fe=0;fv=0;x1=3431;}
{x0=4820;}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=(r+0x5)&0xffffff;}X[tox(t2)]=t1;}
{int t1=lim(a);u32 t2=r4;{u32&r=t2;r=(r+0x1)&0xffffff;}Y[toy(t2)]=t1;}
{int t1=x0;u32 t2=r3;{u32&r=t2;r=wrap(r,-0x2,0xf);}X[tox(t2)]=t1;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;a=(i64)(t2)<<32;}
{n1=(256)&0xffffff;}
{{i64 s=a;int n=16;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)2807<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{x1=5236;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r1=(t1)&0xffffff;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;b=(i64)(t2)<<32;}
{{i64 s=b;int n=16;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{u64 q=((i64)x1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;n4=(3)&0xffffff;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+1)&0xffffff;x1=t2;}
{int t1=sx(b>>32);r2=(t1)&0xffffff;}
{int t1=sx(a>>8);a=((i64)x1<<32);x0=t1;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+n1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;y1=t2;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;y1=t2;}
{int t1=Y[aty(r2)];b=((i64)y1<<32);x1=t1;}
{int t1=Y[aty(r1)];fv=__builtin_sub_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;y1=t1;}
{int t1=lim(a);fv=__builtin_add_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;Y[toy(r4)]=t1;}
{int t1=x1;u32 t2=r4;r4=(r4+n4)&0xffffff;X[tox(t2)]=t1;}
{int t1=lim(b);Y[toy(r4)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y1=y1;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r7=r7;S.n1=n1;S.n4=n4;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y1=S.y1;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r7=S.r7;n1=S.n1;n4=S.n4;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_12c7_4(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y1=S.y1;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r7=S.r7;u32 n1=S.n1;u32 n4=S.n4;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{x1=4779;}
{x0=4779;}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=wrap(r,-0x6,0x1f);}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=wrap(r,-0x7,0x1f);}X[tox(t2)]=t1;}
{a=0;fz=fe=0;fv=0;x1=3431;}
{x0=4820;}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=wrap(r,0x5,0x1f);}X[tox(t2)]=t1;}
{int t1=lim(a);u32 t2=r4;{u32&r=t2;r=wrap(r,0x1,0x1f);}Y[toy(t2)]=t1;}
{int t1=x0;u32 t2=r3;{u32&r=t2;r=modu(r,-sx(0x2),0x17);}X[tox(t2)]=t1;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=modu(r7,sx(1),0x2f);a=(i64)(t2)<<32;}
{n1=(256)&0xffffff;}
{{i64 s=a;int n=16;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)2807<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{x1=5236;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r1=(t1)&0xffffff;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=modu(r7,sx(1),0x2f);{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;b=(i64)(t2)<<32;}
{{i64 s=b;int n=16;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{u64 q=((i64)x1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;n4=(3)&0xffffff;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+1)&0xffffff;x1=t2;}
{int t1=sx(b>>32);r2=(t1)&0xffffff;}
{int t1=sx(a>>8);a=((i64)x1<<32);x0=t1;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+n1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;y1=t2;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;y1=t2;}
{int t1=Y[aty(r2)];b=((i64)y1<<32);x1=t1;}
{int t1=Y[aty(r1)];fv=__builtin_sub_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;y1=t1;}
{int t1=lim(a);fv=__builtin_add_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;Y[toy(r4)]=t1;}
{int t1=x1;u32 t2=r4;r4=wrap(r4,(int)n4,0x1f);X[tox(t2)]=t1;}
{int t1=lim(b);Y[toy(r4)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y1=y1;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r7=r7;S.n1=n1;S.n4=n4;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y1=S.y1;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r7=S.r7;n1=S.n1;n4=S.n4;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_12c7_5(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y1=S.y1;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r7=S.r7;u32 n1=S.n1;u32 n4=S.n4;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{x1=4779;}
{x0=4779;}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=(r-0x6)&0xffffff;}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r-0x7)&0xffffff;}X[tox(t2)]=t1;}
{a=0;fz=fe=0;fv=0;x1=3431;}
{x0=4820;}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=(r+0x5)&0xffffff;}X[tox(t2)]=t1;}
{int t1=lim(a);u32 t2=r4;{u32&r=t2;r=(r+0x1)&0xffffff;}Y[toy(t2)]=t1;}
{int t1=x0;u32 t2=r3;{u32&r=t2;r=modu(r,-sx(0x2),0x17);}X[tox(t2)]=t1;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;a=(i64)(t2)<<32;}
{n1=(256)&0xffffff;}
{{i64 s=a;int n=16;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)2807<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{x1=5236;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r1=(t1)&0xffffff;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;b=(i64)(t2)<<32;}
{{i64 s=b;int n=16;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{u64 q=((i64)x1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;n4=(3)&0xffffff;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+1)&0xffffff;x1=t2;}
{int t1=sx(b>>32);r2=(t1)&0xffffff;}
{int t1=sx(a>>8);a=((i64)x1<<32);x0=t1;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+n1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;y1=t2;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;y1=t2;}
{int t1=Y[aty(r2)];b=((i64)y1<<32);x1=t1;}
{int t1=Y[aty(r1)];fv=__builtin_sub_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;y1=t1;}
{int t1=lim(a);fv=__builtin_add_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;Y[toy(r4)]=t1;}
{int t1=x1;u32 t2=r4;r4=(r4+n4)&0xffffff;X[tox(t2)]=t1;}
{int t1=lim(b);Y[toy(r4)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y1=y1;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r7=r7;S.n1=n1;S.n4=n4;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y1=S.y1;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r7=S.r7;n1=S.n1;n4=S.n4;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_12c7_6(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y1=S.y1;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r7=S.r7;u32 n1=S.n1;u32 n4=S.n4;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{x1=4779;}
{x0=4779;}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=wrap(r,-0x6,0xf);}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=wrap(r,-0x7,0xf);}X[tox(t2)]=t1;}
{a=0;fz=fe=0;fv=0;x1=3431;}
{x0=4820;}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=wrap(r,0x5,0xf);}X[tox(t2)]=t1;}
{int t1=lim(a);u32 t2=r4;{u32&r=t2;r=wrap(r,0x1,0xf);}Y[toy(t2)]=t1;}
{int t1=x0;u32 t2=r3;{u32&r=t2;r=wrap(r,-0x2,0x7);}X[tox(t2)]=t1;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;a=(i64)(t2)<<32;}
{n1=(256)&0xffffff;}
{{i64 s=a;int n=16;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)2807<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{x1=5236;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r1=(t1)&0xffffff;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;b=(i64)(t2)<<32;}
{{i64 s=b;int n=16;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{u64 q=((i64)x1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;n4=(3)&0xffffff;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+1)&0xffffff;x1=t2;}
{int t1=sx(b>>32);r2=(t1)&0xffffff;}
{int t1=sx(a>>8);a=((i64)x1<<32);x0=t1;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+n1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;y1=t2;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;y1=t2;}
{int t1=Y[aty(r2)];b=((i64)y1<<32);x1=t1;}
{int t1=Y[aty(r1)];fv=__builtin_sub_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;y1=t1;}
{int t1=lim(a);fv=__builtin_add_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;Y[toy(r4)]=t1;}
{int t1=x1;u32 t2=r4;r4=wrap(r4,(int)n4,0xf);X[tox(t2)]=t1;}
{int t1=lim(b);Y[toy(r4)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y1=y1;S.r1=r1;S.r2=r2;S.r4=r4;S.r7=r7;S.n1=n1;S.n4=n4;S.m1=m1;S.m2=m2;S.m4=m4;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y1=S.y1;r1=S.r1;r2=S.r2;r4=S.r4;r7=S.r7;n1=S.n1;n4=S.n4;m1=S.m1;m2=S.m2;m4=S.m4;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_12d4(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y1=S.y1;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r7=S.r7;u32 n1=S.n1;u32 n4=S.n4;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;a=(i64)(t2)<<32;}
{n1=(256)&0xffffff;}
{{i64 s=a;int n=16;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)2807<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{x1=5236;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r1=(t1)&0xffffff;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;b=(i64)(t2)<<32;}
{{i64 s=b;int n=16;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{u64 q=((i64)x1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;n4=(3)&0xffffff;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+1)&0xffffff;x1=t2;}
{int t1=sx(b>>32);r2=(t1)&0xffffff;}
{int t1=sx(a>>8);a=((i64)x1<<32);x0=t1;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+n1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;y1=t2;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;y1=t2;}
{int t1=Y[aty(r2)];b=((i64)y1<<32);x1=t1;}
{int t1=Y[aty(r1)];fv=__builtin_sub_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;y1=t1;}
{int t1=lim(a);fv=__builtin_add_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;Y[toy(r4)]=t1;}
{int t1=x1;u32 t2=r4;r4=(r4+n4)&0xffffff;X[tox(t2)]=t1;}
{int t1=lim(b);Y[toy(r4)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y1=y1;S.r1=r1;S.r2=r2;S.r4=r4;S.r7=r7;S.n1=n1;S.n4=n4;S.m1=m1;S.m2=m2;S.m4=m4;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y1=S.y1;r1=S.r1;r2=S.r2;r4=S.r4;r7=S.r7;n1=S.n1;n4=S.n4;m1=S.m1;m2=S.m2;m4=S.m4;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_12d4_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y1=S.y1;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r7=S.r7;u32 n1=S.n1;u32 n4=S.n4;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{u32 t1=r7;int t2=Y[aty(t1)];r7=wrap(r7,1,0x1f);a=(i64)(t2)<<32;}
{n1=(256)&0xffffff;}
{{i64 s=a;int n=16;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)2807<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{x1=5236;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r1=(t1)&0xffffff;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=wrap(r7,1,0x1f);{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;b=(i64)(t2)<<32;}
{{i64 s=b;int n=16;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{u64 q=((i64)x1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;n4=(3)&0xffffff;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+1)&0xffffff;x1=t2;}
{int t1=sx(b>>32);r2=(t1)&0xffffff;}
{int t1=sx(a>>8);a=((i64)x1<<32);x0=t1;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+n1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;y1=t2;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;y1=t2;}
{int t1=Y[aty(r2)];b=((i64)y1<<32);x1=t1;}
{int t1=Y[aty(r1)];fv=__builtin_sub_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;y1=t1;}
{int t1=lim(a);fv=__builtin_add_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;Y[toy(r4)]=t1;}
{int t1=x1;u32 t2=r4;r4=modu(r4,sx(n4),0x17);X[tox(t2)]=t1;}
{int t1=lim(b);Y[toy(r4)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y1=y1;S.r1=r1;S.r2=r2;S.r4=r4;S.r7=r7;S.n1=n1;S.n4=n4;S.m1=m1;S.m2=m2;S.m4=m4;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y1=S.y1;r1=S.r1;r2=S.r2;r4=S.r4;r7=S.r7;n1=S.n1;n4=S.n4;m1=S.m1;m2=S.m2;m4=S.m4;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_12d4_4(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y1=S.y1;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r7=S.r7;u32 n1=S.n1;u32 n4=S.n4;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{u32 t1=r7;int t2=Y[aty(t1)];r7=modu(r7,sx(1),0x2f);a=(i64)(t2)<<32;}
{n1=(256)&0xffffff;}
{{i64 s=a;int n=16;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)2807<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{x1=5236;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r1=(t1)&0xffffff;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=modu(r7,sx(1),0x2f);{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;b=(i64)(t2)<<32;}
{{i64 s=b;int n=16;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{u64 q=((i64)x1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;n4=(3)&0xffffff;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+1)&0xffffff;x1=t2;}
{int t1=sx(b>>32);r2=(t1)&0xffffff;}
{int t1=sx(a>>8);a=((i64)x1<<32);x0=t1;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+n1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;y1=t2;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;y1=t2;}
{int t1=Y[aty(r2)];b=((i64)y1<<32);x1=t1;}
{int t1=Y[aty(r1)];fv=__builtin_sub_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;y1=t1;}
{int t1=lim(a);fv=__builtin_add_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;Y[toy(r4)]=t1;}
{int t1=x1;u32 t2=r4;r4=wrap(r4,(int)n4,0x1f);X[tox(t2)]=t1;}
{int t1=lim(b);Y[toy(r4)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y1=y1;S.r1=r1;S.r2=r2;S.r4=r4;S.r7=r7;S.n1=n1;S.n4=n4;S.m1=m1;S.m2=m2;S.m4=m4;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y1=S.y1;r1=S.r1;r2=S.r2;r4=S.r4;r7=S.r7;n1=S.n1;n4=S.n4;m1=S.m1;m2=S.m2;m4=S.m4;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_12d4_6(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y1=S.y1;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r7=S.r7;u32 n1=S.n1;u32 n4=S.n4;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;a=(i64)(t2)<<32;}
{n1=(256)&0xffffff;}
{{i64 s=a;int n=16;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)2807<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{x1=5236;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r1=(t1)&0xffffff;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;b=(i64)(t2)<<32;}
{{i64 s=b;int n=16;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{u64 q=((i64)x1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;n4=(3)&0xffffff;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+1)&0xffffff;x1=t2;}
{int t1=sx(b>>32);r2=(t1)&0xffffff;}
{int t1=sx(a>>8);a=((i64)x1<<32);x0=t1;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+n1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;y1=t2;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;y1=t2;}
{int t1=Y[aty(r2)];b=((i64)y1<<32);x1=t1;}
{int t1=Y[aty(r1)];fv=__builtin_sub_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;y1=t1;}
{int t1=lim(a);fv=__builtin_add_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;Y[toy(r4)]=t1;}
{int t1=x1;u32 t2=r4;r4=wrap(r4,(int)n4,0xf);X[tox(t2)]=t1;}
{int t1=lim(b);Y[toy(r4)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r7=r7;S.n1=n1;S.n4=n4;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r7=S.r7;n1=S.n1;n4=S.n4;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_12eb(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r7=S.r7;u32 n1=S.n1;u32 n4=S.n4;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{x1=4773;}
goto L12f0;
L12f0:;{x0=4779;}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=(r-0x6)&0xffffff;}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r-0x7)&0xffffff;}X[tox(t2)]=t1;}
{a=0;fz=fe=0;fv=0;x0=4856;}
{int t1=x0;u32 t2=r3;{u32&r=t2;r=(r-0x2)&0xffffff;}X[tox(t2)]=t1;}
{int t1=lim(a);u32 t2=r4;{u32&r=t2;r=(r+0x1)&0xffffff;}Y[toy(t2)]=t1;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;a=(i64)(t2)<<32;}
{n1=(256)&0xffffff;}
{{i64 s=a;int n=16;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{i64 s=a;int n=2;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{u64 q=((i64)2807<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{{u64 q=((i64)3225<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r1=(t1)&0xffffff;}
{{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;x0=5236;}
{int t1=sx(b>>32);r0=(t1)&0xffffff;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;b=(i64)(t2)<<32;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+1)&0xffffff;x1=t2;}
{{i64 s=b;int n=16;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;n4=(2)&0xffffff;}
{int t1=sx(a>>8);x0=t1;}
{int t1=sx(b>>32);a=((i64)x1<<32);r2=(t1)&0xffffff;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+n1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;x1=t2;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;x1=t2;}
{int t1=Y[aty(r2)];b=(i64)(t1)<<32;}
{int t1=Y[aty(r0)];y1=t1;}
{u32 t1=r4;int t2=lim(b),t3=lim(a);r4=(r4+n4)&0xffffff;a=((i64)x1<<32);X[tox(t1)]=t2;Y[tox(t1)]=t3;}
{int t1=Y[aty(r1)];fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;x1=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+n4)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;b=(i64)(t2)<<32;}
{r4=(r4+1)&0xffffff;}
{int t1=y1;u32 t2=r4;r4=(r4-n4)&0xffffff;X[tox(t2)]=t1;}
{int t1=lim(a);Y[toy(r4)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r7=r7;S.n1=n1;S.n4=n4;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r7=S.r7;n1=S.n1;n4=S.n4;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_12eb_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r7=S.r7;u32 n1=S.n1;u32 n4=S.n4;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{x1=4773;}
goto L12f0;
L12f0:;{x0=4779;}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=modu(r,-sx(0x6),0x17);}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=modu(r,-sx(0x7),0x17);}X[tox(t2)]=t1;}
{a=0;fz=fe=0;fv=0;x0=4856;}
{int t1=x0;u32 t2=r3;{u32&r=t2;r=wrap(r,-0x2,0xf);}X[tox(t2)]=t1;}
{int t1=lim(a);u32 t2=r4;{u32&r=t2;r=modu(r,sx(0x1),0x17);}Y[toy(t2)]=t1;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=wrap(r7,1,0x1f);a=(i64)(t2)<<32;}
{n1=(256)&0xffffff;}
{{i64 s=a;int n=16;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{i64 s=a;int n=2;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{u64 q=((i64)2807<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{{u64 q=((i64)3225<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r1=(t1)&0xffffff;}
{{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;x0=5236;}
{int t1=sx(b>>32);r0=(t1)&0xffffff;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=wrap(r7,1,0x1f);b=(i64)(t2)<<32;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+1)&0xffffff;x1=t2;}
{{i64 s=b;int n=16;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;n4=(2)&0xffffff;}
{int t1=sx(a>>8);x0=t1;}
{int t1=sx(b>>32);a=((i64)x1<<32);r2=(t1)&0xffffff;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+n1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;x1=t2;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;x1=t2;}
{int t1=Y[aty(r2)];b=(i64)(t1)<<32;}
{int t1=Y[aty(r0)];y1=t1;}
{u32 t1=r4;int t2=lim(b),t3=lim(a);r4=modu(r4,sx(n4),0x17);a=((i64)x1<<32);X[tox(t1)]=t2;Y[tox(t1)]=t3;}
{int t1=Y[aty(r1)];fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;x1=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=modu(r4,sx(n4),0x17);fv=__builtin_add_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;b=(i64)(t2)<<32;}
{r4=modu(r4,sx(1),0x17);}
{int t1=y1;u32 t2=r4;r4=modu(r4,-sx(n4),0x17);X[tox(t2)]=t1;}
{int t1=lim(a);Y[toy(r4)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r7=r7;S.n1=n1;S.n4=n4;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r7=S.r7;n1=S.n1;n4=S.n4;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_12eb_3(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r7=S.r7;u32 n1=S.n1;u32 n4=S.n4;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{x1=4773;}
goto L12f0;
L12f0:;{x0=4779;}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=(r-0x6)&0xffffff;}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r-0x7)&0xffffff;}X[tox(t2)]=t1;}
{a=0;fz=fe=0;fv=0;x0=4856;}
{int t1=x0;u32 t2=r3;{u32&r=t2;r=wrap(r,-0x2,0xf);}X[tox(t2)]=t1;}
{int t1=lim(a);u32 t2=r4;{u32&r=t2;r=(r+0x1)&0xffffff;}Y[toy(t2)]=t1;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;a=(i64)(t2)<<32;}
{n1=(256)&0xffffff;}
{{i64 s=a;int n=16;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{i64 s=a;int n=2;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{u64 q=((i64)2807<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{{u64 q=((i64)3225<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r1=(t1)&0xffffff;}
{{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;x0=5236;}
{int t1=sx(b>>32);r0=(t1)&0xffffff;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;b=(i64)(t2)<<32;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+1)&0xffffff;x1=t2;}
{{i64 s=b;int n=16;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;n4=(2)&0xffffff;}
{int t1=sx(a>>8);x0=t1;}
{int t1=sx(b>>32);a=((i64)x1<<32);r2=(t1)&0xffffff;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+n1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;x1=t2;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;x1=t2;}
{int t1=Y[aty(r2)];b=(i64)(t1)<<32;}
{int t1=Y[aty(r0)];y1=t1;}
{u32 t1=r4;int t2=lim(b),t3=lim(a);r4=(r4+n4)&0xffffff;a=((i64)x1<<32);X[tox(t1)]=t2;Y[tox(t1)]=t3;}
{int t1=Y[aty(r1)];fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;x1=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+n4)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;b=(i64)(t2)<<32;}
{r4=(r4+1)&0xffffff;}
{int t1=y1;u32 t2=r4;r4=(r4-n4)&0xffffff;X[tox(t2)]=t1;}
{int t1=lim(a);Y[toy(r4)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r7=r7;S.n1=n1;S.n4=n4;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r7=S.r7;n1=S.n1;n4=S.n4;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_12eb_4(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r7=S.r7;u32 n1=S.n1;u32 n4=S.n4;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{x1=4773;}
goto L12f0;
L12f0:;{x0=4779;}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=wrap(r,-0x6,0x1f);}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=wrap(r,-0x7,0x1f);}X[tox(t2)]=t1;}
{a=0;fz=fe=0;fv=0;x0=4856;}
{int t1=x0;u32 t2=r3;{u32&r=t2;r=modu(r,-sx(0x2),0x17);}X[tox(t2)]=t1;}
{int t1=lim(a);u32 t2=r4;{u32&r=t2;r=wrap(r,0x1,0x1f);}Y[toy(t2)]=t1;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=modu(r7,sx(1),0x2f);a=(i64)(t2)<<32;}
{n1=(256)&0xffffff;}
{{i64 s=a;int n=16;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{i64 s=a;int n=2;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{u64 q=((i64)2807<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{{u64 q=((i64)3225<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r1=(t1)&0xffffff;}
{{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;x0=5236;}
{int t1=sx(b>>32);r0=(t1)&0xffffff;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=modu(r7,sx(1),0x2f);b=(i64)(t2)<<32;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+1)&0xffffff;x1=t2;}
{{i64 s=b;int n=16;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;n4=(2)&0xffffff;}
{int t1=sx(a>>8);x0=t1;}
{int t1=sx(b>>32);a=((i64)x1<<32);r2=(t1)&0xffffff;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+n1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;x1=t2;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;x1=t2;}
{int t1=Y[aty(r2)];b=(i64)(t1)<<32;}
{int t1=Y[aty(r0)];y1=t1;}
{u32 t1=r4;int t2=lim(b),t3=lim(a);r4=wrap(r4,(int)n4,0x1f);a=((i64)x1<<32);X[tox(t1)]=t2;Y[tox(t1)]=t3;}
{int t1=Y[aty(r1)];fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;x1=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=wrap(r4,(int)n4,0x1f);fv=__builtin_add_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;b=(i64)(t2)<<32;}
{r4=wrap(r4,1,0x1f);}
{int t1=y1;u32 t2=r4;r4=wrap(r4,-(int)n4,0x1f);X[tox(t2)]=t1;}
{int t1=lim(a);Y[toy(r4)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r7=r7;S.n1=n1;S.n4=n4;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r7=S.r7;n1=S.n1;n4=S.n4;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_12eb_5(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r7=S.r7;u32 n1=S.n1;u32 n4=S.n4;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{x1=4773;}
goto L12f0;
L12f0:;{x0=4779;}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=(r-0x6)&0xffffff;}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r-0x7)&0xffffff;}X[tox(t2)]=t1;}
{a=0;fz=fe=0;fv=0;x0=4856;}
{int t1=x0;u32 t2=r3;{u32&r=t2;r=modu(r,-sx(0x2),0x17);}X[tox(t2)]=t1;}
{int t1=lim(a);u32 t2=r4;{u32&r=t2;r=(r+0x1)&0xffffff;}Y[toy(t2)]=t1;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;a=(i64)(t2)<<32;}
{n1=(256)&0xffffff;}
{{i64 s=a;int n=16;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{i64 s=a;int n=2;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{u64 q=((i64)2807<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{{u64 q=((i64)3225<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r1=(t1)&0xffffff;}
{{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;x0=5236;}
{int t1=sx(b>>32);r0=(t1)&0xffffff;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;b=(i64)(t2)<<32;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+1)&0xffffff;x1=t2;}
{{i64 s=b;int n=16;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;n4=(2)&0xffffff;}
{int t1=sx(a>>8);x0=t1;}
{int t1=sx(b>>32);a=((i64)x1<<32);r2=(t1)&0xffffff;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+n1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;x1=t2;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;x1=t2;}
{int t1=Y[aty(r2)];b=(i64)(t1)<<32;}
{int t1=Y[aty(r0)];y1=t1;}
{u32 t1=r4;int t2=lim(b),t3=lim(a);r4=(r4+n4)&0xffffff;a=((i64)x1<<32);X[tox(t1)]=t2;Y[tox(t1)]=t3;}
{int t1=Y[aty(r1)];fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;x1=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+n4)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;b=(i64)(t2)<<32;}
{r4=(r4+1)&0xffffff;}
{int t1=y1;u32 t2=r4;r4=(r4-n4)&0xffffff;X[tox(t2)]=t1;}
{int t1=lim(a);Y[toy(r4)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r7=r7;S.n1=n1;S.n4=n4;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r7=S.r7;n1=S.n1;n4=S.n4;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_12eb_6(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r7=S.r7;u32 n1=S.n1;u32 n4=S.n4;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{x1=4773;}
goto L12f0;
L12f0:;{x0=4779;}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=wrap(r,-0x6,0xf);}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=wrap(r,-0x7,0xf);}X[tox(t2)]=t1;}
{a=0;fz=fe=0;fv=0;x0=4856;}
{int t1=x0;u32 t2=r3;{u32&r=t2;r=wrap(r,-0x2,0x7);}X[tox(t2)]=t1;}
{int t1=lim(a);u32 t2=r4;{u32&r=t2;r=wrap(r,0x1,0xf);}Y[toy(t2)]=t1;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;a=(i64)(t2)<<32;}
{n1=(256)&0xffffff;}
{{i64 s=a;int n=16;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{i64 s=a;int n=2;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{u64 q=((i64)2807<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{{u64 q=((i64)3225<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r1=(t1)&0xffffff;}
{{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;x0=5236;}
{int t1=sx(b>>32);r0=(t1)&0xffffff;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;b=(i64)(t2)<<32;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+1)&0xffffff;x1=t2;}
{{i64 s=b;int n=16;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;n4=(2)&0xffffff;}
{int t1=sx(a>>8);x0=t1;}
{int t1=sx(b>>32);a=((i64)x1<<32);r2=(t1)&0xffffff;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+n1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;x1=t2;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;x1=t2;}
{int t1=Y[aty(r2)];b=(i64)(t1)<<32;}
{int t1=Y[aty(r0)];y1=t1;}
{u32 t1=r4;int t2=lim(b),t3=lim(a);r4=wrap(r4,(int)n4,0xf);a=((i64)x1<<32);X[tox(t1)]=t2;Y[tox(t1)]=t3;}
{int t1=Y[aty(r1)];fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;x1=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=wrap(r4,(int)n4,0xf);fv=__builtin_add_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;b=(i64)(t2)<<32;}
{r4=wrap(r4,1,0xf);}
{int t1=y1;u32 t2=r4;r4=wrap(r4,-(int)n4,0xf);X[tox(t2)]=t1;}
{int t1=lim(a);Y[toy(r4)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r7=r7;S.n1=n1;S.n4=n4;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r7=S.r7;n1=S.n1;n4=S.n4;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_12ee(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r7=S.r7;u32 n1=S.n1;u32 n4=S.n4;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{x1=4779;}
{x0=4779;}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=(r-0x6)&0xffffff;}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r-0x7)&0xffffff;}X[tox(t2)]=t1;}
{a=0;fz=fe=0;fv=0;x0=4856;}
{int t1=x0;u32 t2=r3;{u32&r=t2;r=(r-0x2)&0xffffff;}X[tox(t2)]=t1;}
{int t1=lim(a);u32 t2=r4;{u32&r=t2;r=(r+0x1)&0xffffff;}Y[toy(t2)]=t1;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;a=(i64)(t2)<<32;}
{n1=(256)&0xffffff;}
{{i64 s=a;int n=16;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{i64 s=a;int n=2;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{u64 q=((i64)2807<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{{u64 q=((i64)3225<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r1=(t1)&0xffffff;}
{{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;x0=5236;}
{int t1=sx(b>>32);r0=(t1)&0xffffff;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;b=(i64)(t2)<<32;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+1)&0xffffff;x1=t2;}
{{i64 s=b;int n=16;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;n4=(2)&0xffffff;}
{int t1=sx(a>>8);x0=t1;}
{int t1=sx(b>>32);a=((i64)x1<<32);r2=(t1)&0xffffff;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+n1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;x1=t2;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;x1=t2;}
{int t1=Y[aty(r2)];b=(i64)(t1)<<32;}
{int t1=Y[aty(r0)];y1=t1;}
{u32 t1=r4;int t2=lim(b),t3=lim(a);r4=(r4+n4)&0xffffff;a=((i64)x1<<32);X[tox(t1)]=t2;Y[tox(t1)]=t3;}
{int t1=Y[aty(r1)];fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;x1=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+n4)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;b=(i64)(t2)<<32;}
{r4=(r4+1)&0xffffff;}
{int t1=y1;u32 t2=r4;r4=(r4-n4)&0xffffff;X[tox(t2)]=t1;}
{int t1=lim(a);Y[toy(r4)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r7=r7;S.n1=n1;S.n4=n4;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r7=S.r7;n1=S.n1;n4=S.n4;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_12ee_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r7=S.r7;u32 n1=S.n1;u32 n4=S.n4;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{x1=4779;}
{x0=4779;}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=modu(r,-sx(0x6),0x17);}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=modu(r,-sx(0x7),0x17);}X[tox(t2)]=t1;}
{a=0;fz=fe=0;fv=0;x0=4856;}
{int t1=x0;u32 t2=r3;{u32&r=t2;r=wrap(r,-0x2,0xf);}X[tox(t2)]=t1;}
{int t1=lim(a);u32 t2=r4;{u32&r=t2;r=modu(r,sx(0x1),0x17);}Y[toy(t2)]=t1;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=wrap(r7,1,0x1f);a=(i64)(t2)<<32;}
{n1=(256)&0xffffff;}
{{i64 s=a;int n=16;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{i64 s=a;int n=2;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{u64 q=((i64)2807<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{{u64 q=((i64)3225<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r1=(t1)&0xffffff;}
{{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;x0=5236;}
{int t1=sx(b>>32);r0=(t1)&0xffffff;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=wrap(r7,1,0x1f);b=(i64)(t2)<<32;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+1)&0xffffff;x1=t2;}
{{i64 s=b;int n=16;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;n4=(2)&0xffffff;}
{int t1=sx(a>>8);x0=t1;}
{int t1=sx(b>>32);a=((i64)x1<<32);r2=(t1)&0xffffff;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+n1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;x1=t2;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;x1=t2;}
{int t1=Y[aty(r2)];b=(i64)(t1)<<32;}
{int t1=Y[aty(r0)];y1=t1;}
{u32 t1=r4;int t2=lim(b),t3=lim(a);r4=modu(r4,sx(n4),0x17);a=((i64)x1<<32);X[tox(t1)]=t2;Y[tox(t1)]=t3;}
{int t1=Y[aty(r1)];fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;x1=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=modu(r4,sx(n4),0x17);fv=__builtin_add_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;b=(i64)(t2)<<32;}
{r4=modu(r4,sx(1),0x17);}
{int t1=y1;u32 t2=r4;r4=modu(r4,-sx(n4),0x17);X[tox(t2)]=t1;}
{int t1=lim(a);Y[toy(r4)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r7=r7;S.n1=n1;S.n4=n4;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r7=S.r7;n1=S.n1;n4=S.n4;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_12ee_3(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r7=S.r7;u32 n1=S.n1;u32 n4=S.n4;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{x1=4779;}
{x0=4779;}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=(r-0x6)&0xffffff;}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r-0x7)&0xffffff;}X[tox(t2)]=t1;}
{a=0;fz=fe=0;fv=0;x0=4856;}
{int t1=x0;u32 t2=r3;{u32&r=t2;r=wrap(r,-0x2,0xf);}X[tox(t2)]=t1;}
{int t1=lim(a);u32 t2=r4;{u32&r=t2;r=(r+0x1)&0xffffff;}Y[toy(t2)]=t1;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;a=(i64)(t2)<<32;}
{n1=(256)&0xffffff;}
{{i64 s=a;int n=16;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{i64 s=a;int n=2;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{u64 q=((i64)2807<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{{u64 q=((i64)3225<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r1=(t1)&0xffffff;}
{{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;x0=5236;}
{int t1=sx(b>>32);r0=(t1)&0xffffff;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;b=(i64)(t2)<<32;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+1)&0xffffff;x1=t2;}
{{i64 s=b;int n=16;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;n4=(2)&0xffffff;}
{int t1=sx(a>>8);x0=t1;}
{int t1=sx(b>>32);a=((i64)x1<<32);r2=(t1)&0xffffff;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+n1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;x1=t2;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;x1=t2;}
{int t1=Y[aty(r2)];b=(i64)(t1)<<32;}
{int t1=Y[aty(r0)];y1=t1;}
{u32 t1=r4;int t2=lim(b),t3=lim(a);r4=(r4+n4)&0xffffff;a=((i64)x1<<32);X[tox(t1)]=t2;Y[tox(t1)]=t3;}
{int t1=Y[aty(r1)];fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;x1=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+n4)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;b=(i64)(t2)<<32;}
{r4=(r4+1)&0xffffff;}
{int t1=y1;u32 t2=r4;r4=(r4-n4)&0xffffff;X[tox(t2)]=t1;}
{int t1=lim(a);Y[toy(r4)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r7=r7;S.n1=n1;S.n4=n4;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r7=S.r7;n1=S.n1;n4=S.n4;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_12ee_4(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r7=S.r7;u32 n1=S.n1;u32 n4=S.n4;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{x1=4779;}
{x0=4779;}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=wrap(r,-0x6,0x1f);}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=wrap(r,-0x7,0x1f);}X[tox(t2)]=t1;}
{a=0;fz=fe=0;fv=0;x0=4856;}
{int t1=x0;u32 t2=r3;{u32&r=t2;r=modu(r,-sx(0x2),0x17);}X[tox(t2)]=t1;}
{int t1=lim(a);u32 t2=r4;{u32&r=t2;r=wrap(r,0x1,0x1f);}Y[toy(t2)]=t1;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=modu(r7,sx(1),0x2f);a=(i64)(t2)<<32;}
{n1=(256)&0xffffff;}
{{i64 s=a;int n=16;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{i64 s=a;int n=2;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{u64 q=((i64)2807<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{{u64 q=((i64)3225<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r1=(t1)&0xffffff;}
{{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;x0=5236;}
{int t1=sx(b>>32);r0=(t1)&0xffffff;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=modu(r7,sx(1),0x2f);b=(i64)(t2)<<32;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+1)&0xffffff;x1=t2;}
{{i64 s=b;int n=16;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;n4=(2)&0xffffff;}
{int t1=sx(a>>8);x0=t1;}
{int t1=sx(b>>32);a=((i64)x1<<32);r2=(t1)&0xffffff;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+n1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;x1=t2;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;x1=t2;}
{int t1=Y[aty(r2)];b=(i64)(t1)<<32;}
{int t1=Y[aty(r0)];y1=t1;}
{u32 t1=r4;int t2=lim(b),t3=lim(a);r4=wrap(r4,(int)n4,0x1f);a=((i64)x1<<32);X[tox(t1)]=t2;Y[tox(t1)]=t3;}
{int t1=Y[aty(r1)];fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;x1=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=wrap(r4,(int)n4,0x1f);fv=__builtin_add_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;b=(i64)(t2)<<32;}
{r4=wrap(r4,1,0x1f);}
{int t1=y1;u32 t2=r4;r4=wrap(r4,-(int)n4,0x1f);X[tox(t2)]=t1;}
{int t1=lim(a);Y[toy(r4)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r7=r7;S.n1=n1;S.n4=n4;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r7=S.r7;n1=S.n1;n4=S.n4;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_12ee_5(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r7=S.r7;u32 n1=S.n1;u32 n4=S.n4;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{x1=4779;}
{x0=4779;}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=(r-0x6)&0xffffff;}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r-0x7)&0xffffff;}X[tox(t2)]=t1;}
{a=0;fz=fe=0;fv=0;x0=4856;}
{int t1=x0;u32 t2=r3;{u32&r=t2;r=modu(r,-sx(0x2),0x17);}X[tox(t2)]=t1;}
{int t1=lim(a);u32 t2=r4;{u32&r=t2;r=(r+0x1)&0xffffff;}Y[toy(t2)]=t1;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;a=(i64)(t2)<<32;}
{n1=(256)&0xffffff;}
{{i64 s=a;int n=16;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{i64 s=a;int n=2;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{u64 q=((i64)2807<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{{u64 q=((i64)3225<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r1=(t1)&0xffffff;}
{{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;x0=5236;}
{int t1=sx(b>>32);r0=(t1)&0xffffff;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;b=(i64)(t2)<<32;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+1)&0xffffff;x1=t2;}
{{i64 s=b;int n=16;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;n4=(2)&0xffffff;}
{int t1=sx(a>>8);x0=t1;}
{int t1=sx(b>>32);a=((i64)x1<<32);r2=(t1)&0xffffff;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+n1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;x1=t2;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;x1=t2;}
{int t1=Y[aty(r2)];b=(i64)(t1)<<32;}
{int t1=Y[aty(r0)];y1=t1;}
{u32 t1=r4;int t2=lim(b),t3=lim(a);r4=(r4+n4)&0xffffff;a=((i64)x1<<32);X[tox(t1)]=t2;Y[tox(t1)]=t3;}
{int t1=Y[aty(r1)];fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;x1=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+n4)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;b=(i64)(t2)<<32;}
{r4=(r4+1)&0xffffff;}
{int t1=y1;u32 t2=r4;r4=(r4-n4)&0xffffff;X[tox(t2)]=t1;}
{int t1=lim(a);Y[toy(r4)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r7=r7;S.n1=n1;S.n4=n4;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r7=S.r7;n1=S.n1;n4=S.n4;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_12ee_6(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r7=S.r7;u32 n1=S.n1;u32 n4=S.n4;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{x1=4779;}
{x0=4779;}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=wrap(r,-0x6,0xf);}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=wrap(r,-0x7,0xf);}X[tox(t2)]=t1;}
{a=0;fz=fe=0;fv=0;x0=4856;}
{int t1=x0;u32 t2=r3;{u32&r=t2;r=wrap(r,-0x2,0x7);}X[tox(t2)]=t1;}
{int t1=lim(a);u32 t2=r4;{u32&r=t2;r=wrap(r,0x1,0xf);}Y[toy(t2)]=t1;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;a=(i64)(t2)<<32;}
{n1=(256)&0xffffff;}
{{i64 s=a;int n=16;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{i64 s=a;int n=2;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{u64 q=((i64)2807<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{{u64 q=((i64)3225<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r1=(t1)&0xffffff;}
{{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;x0=5236;}
{int t1=sx(b>>32);r0=(t1)&0xffffff;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;b=(i64)(t2)<<32;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+1)&0xffffff;x1=t2;}
{{i64 s=b;int n=16;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;n4=(2)&0xffffff;}
{int t1=sx(a>>8);x0=t1;}
{int t1=sx(b>>32);a=((i64)x1<<32);r2=(t1)&0xffffff;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+n1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;x1=t2;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;x1=t2;}
{int t1=Y[aty(r2)];b=(i64)(t1)<<32;}
{int t1=Y[aty(r0)];y1=t1;}
{u32 t1=r4;int t2=lim(b),t3=lim(a);r4=wrap(r4,(int)n4,0xf);a=((i64)x1<<32);X[tox(t1)]=t2;Y[tox(t1)]=t3;}
{int t1=Y[aty(r1)];fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;x1=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=wrap(r4,(int)n4,0xf);fv=__builtin_add_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;b=(i64)(t2)<<32;}
{r4=wrap(r4,1,0xf);}
{int t1=y1;u32 t2=r4;r4=wrap(r4,-(int)n4,0xf);X[tox(t2)]=t1;}
{int t1=lim(a);Y[toy(r4)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r7=r7;S.n1=n1;S.n4=n4;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r7=S.r7;n1=S.n1;n4=S.n4;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_12f8(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r7=S.r7;u32 n1=S.n1;u32 n4=S.n4;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;a=(i64)(t2)<<32;}
{n1=(256)&0xffffff;}
{{i64 s=a;int n=16;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{i64 s=a;int n=2;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{u64 q=((i64)2807<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{{u64 q=((i64)3225<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r1=(t1)&0xffffff;}
{{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;x0=5236;}
{int t1=sx(b>>32);r0=(t1)&0xffffff;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;b=(i64)(t2)<<32;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+1)&0xffffff;x1=t2;}
{{i64 s=b;int n=16;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;n4=(2)&0xffffff;}
{int t1=sx(a>>8);x0=t1;}
{int t1=sx(b>>32);a=((i64)x1<<32);r2=(t1)&0xffffff;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+n1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;x1=t2;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;x1=t2;}
{int t1=Y[aty(r2)];b=(i64)(t1)<<32;}
{int t1=Y[aty(r0)];y1=t1;}
{u32 t1=r4;int t2=lim(b),t3=lim(a);r4=(r4+n4)&0xffffff;a=((i64)x1<<32);X[tox(t1)]=t2;Y[tox(t1)]=t3;}
{int t1=Y[aty(r1)];fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;x1=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+n4)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;b=(i64)(t2)<<32;}
{r4=(r4+1)&0xffffff;}
{int t1=y1;u32 t2=r4;r4=(r4-n4)&0xffffff;X[tox(t2)]=t1;}
{int t1=lim(a);Y[toy(r4)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r7=r7;S.n1=n1;S.n4=n4;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r7=S.r7;n1=S.n1;n4=S.n4;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_12f8_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r7=S.r7;u32 n1=S.n1;u32 n4=S.n4;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{u32 t1=r7;int t2=Y[aty(t1)];r7=wrap(r7,1,0x1f);a=(i64)(t2)<<32;}
{n1=(256)&0xffffff;}
{{i64 s=a;int n=16;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{i64 s=a;int n=2;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{u64 q=((i64)2807<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{{u64 q=((i64)3225<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r1=(t1)&0xffffff;}
{{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;x0=5236;}
{int t1=sx(b>>32);r0=(t1)&0xffffff;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=wrap(r7,1,0x1f);b=(i64)(t2)<<32;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+1)&0xffffff;x1=t2;}
{{i64 s=b;int n=16;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;n4=(2)&0xffffff;}
{int t1=sx(a>>8);x0=t1;}
{int t1=sx(b>>32);a=((i64)x1<<32);r2=(t1)&0xffffff;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+n1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;x1=t2;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;x1=t2;}
{int t1=Y[aty(r2)];b=(i64)(t1)<<32;}
{int t1=Y[aty(r0)];y1=t1;}
{u32 t1=r4;int t2=lim(b),t3=lim(a);r4=modu(r4,sx(n4),0x17);a=((i64)x1<<32);X[tox(t1)]=t2;Y[tox(t1)]=t3;}
{int t1=Y[aty(r1)];fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;x1=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=modu(r4,sx(n4),0x17);fv=__builtin_add_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;b=(i64)(t2)<<32;}
{r4=modu(r4,sx(1),0x17);}
{int t1=y1;u32 t2=r4;r4=modu(r4,-sx(n4),0x17);X[tox(t2)]=t1;}
{int t1=lim(a);Y[toy(r4)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r7=r7;S.n1=n1;S.n4=n4;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r7=S.r7;n1=S.n1;n4=S.n4;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_12f8_4(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r7=S.r7;u32 n1=S.n1;u32 n4=S.n4;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{u32 t1=r7;int t2=Y[aty(t1)];r7=modu(r7,sx(1),0x2f);a=(i64)(t2)<<32;}
{n1=(256)&0xffffff;}
{{i64 s=a;int n=16;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{i64 s=a;int n=2;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{u64 q=((i64)2807<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{{u64 q=((i64)3225<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r1=(t1)&0xffffff;}
{{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;x0=5236;}
{int t1=sx(b>>32);r0=(t1)&0xffffff;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=modu(r7,sx(1),0x2f);b=(i64)(t2)<<32;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+1)&0xffffff;x1=t2;}
{{i64 s=b;int n=16;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;n4=(2)&0xffffff;}
{int t1=sx(a>>8);x0=t1;}
{int t1=sx(b>>32);a=((i64)x1<<32);r2=(t1)&0xffffff;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+n1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;x1=t2;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;x1=t2;}
{int t1=Y[aty(r2)];b=(i64)(t1)<<32;}
{int t1=Y[aty(r0)];y1=t1;}
{u32 t1=r4;int t2=lim(b),t3=lim(a);r4=wrap(r4,(int)n4,0x1f);a=((i64)x1<<32);X[tox(t1)]=t2;Y[tox(t1)]=t3;}
{int t1=Y[aty(r1)];fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;x1=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=wrap(r4,(int)n4,0x1f);fv=__builtin_add_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;b=(i64)(t2)<<32;}
{r4=wrap(r4,1,0x1f);}
{int t1=y1;u32 t2=r4;r4=wrap(r4,-(int)n4,0x1f);X[tox(t2)]=t1;}
{int t1=lim(a);Y[toy(r4)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r7=r7;S.n1=n1;S.n4=n4;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r7=S.r7;n1=S.n1;n4=S.n4;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_12f8_6(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r7=S.r7;u32 n1=S.n1;u32 n4=S.n4;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;a=(i64)(t2)<<32;}
{n1=(256)&0xffffff;}
{{i64 s=a;int n=16;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{i64 s=a;int n=2;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{u64 q=((i64)2807<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{{u64 q=((i64)3225<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r1=(t1)&0xffffff;}
{{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;x0=5236;}
{int t1=sx(b>>32);r0=(t1)&0xffffff;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;b=(i64)(t2)<<32;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+1)&0xffffff;x1=t2;}
{{i64 s=b;int n=16;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;n4=(2)&0xffffff;}
{int t1=sx(a>>8);x0=t1;}
{int t1=sx(b>>32);a=((i64)x1<<32);r2=(t1)&0xffffff;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+n1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;x1=t2;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;x1=t2;}
{int t1=Y[aty(r2)];b=(i64)(t1)<<32;}
{int t1=Y[aty(r0)];y1=t1;}
{u32 t1=r4;int t2=lim(b),t3=lim(a);r4=wrap(r4,(int)n4,0xf);a=((i64)x1<<32);X[tox(t1)]=t2;Y[tox(t1)]=t3;}
{int t1=Y[aty(r1)];fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;x1=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=wrap(r4,(int)n4,0xf);fv=__builtin_add_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;b=(i64)(t2)<<32;}
{r4=wrap(r4,1,0xf);}
{int t1=y1;u32 t2=r4;r4=wrap(r4,-(int)n4,0xf);X[tox(t2)]=t1;}
{int t1=lim(a);Y[toy(r4)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_1316(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc133b=0;int lc1357=0;
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;a=(i64)(t2)<<32;}
{{i64 s=a;int n=17;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)2612<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r0=(t1)&0xffffff;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7-1)&0xffffff;{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;y0=t2;}
{y1=4325376;}
{b=-((i64)y1*y0<<9);fv=0;fz=fe=b;y1=4063232;}
{int t1=sx(a>>8);{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x0=t1;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+1)&0xffffff;y1=t2;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+n0)&0xffffff;a=((i64)y1<<32);y0=t2;}
{int t1=lim(b);int t2=Y[aty(r7)];fv=__builtin_sub_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;x1=t1;y1=t2;}
{fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;b=(i64)(-196608)<<32;}
{x0=393216;}
{int t1=lim(a);a=((i64)x1<<32);y0=t1;}
{fv=__builtin_add_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;x0=4194304;}
{if(a>=b){b=a;fc=0;}else fc=1;a=(i64)(4194304)<<32;}
{fv=__builtin_sub_overflow(a,((i64)y0*y0<<9),&a);fz=fe=a;}
{int t1=lim(b);y1=t1;}
{fv=__builtin_sub_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;x1=-2097152;}
{int t1=lim(b);b=((i64)x1<<32);y1=t1;}
{int t1=sx(r1);fv=__builtin_sub_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;r5=(t1)&0xffffff;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;r4=(1)&0xffffff;}
if((fz!=0&&(fz<0)==fv))goto L134c;
{int t1=y0;{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;X[0x1]=t1;}
{fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;}
{int t1=lim(a);{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;X[0x3]=t1;}
{a=((i64)y0*y0<<9);fv=0;fz=fe=a;}
{int t1=lim(b);b=((i64)x0<<32);X[0x2]=t1;}
{int t1=lim(a);{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;Y[0x3]=t1;}
{int t1=lim(a);Y[0x1]=t1;}
{int t1=lim(a);Y[0x2]=t1;}
;
{int t1=X[atx(r2)];x0=t1;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=(r1+1)&0xffffff;r4=(r4+1)&0xffffff;x1=t2;y0=t4;}
{int t1=x1;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
lc133b=8;if(!lc133b)goto L1349;
L133d:;{int t1=X[atx(r2)];int t2=Y[aty(r4)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t1;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=(r1+1)&0xffffff;r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{int t1=x0;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2-1)&0xffffff;r4=(r4+1)&0xffffff;b=((i64)y0*x0<<9);fv=0;fz=fe=b;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(up(a));u32 t2=r5;int t3=lim(up(a));r5=(r5+1)&0xffffff;X[tox(t2)]=t1;Y[toy(r2)]=t3;}
{int t1=X[atx(r2)];int t2=Y[aty(r4)];fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;x0=t1;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=(r1+1)&0xffffff;r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x1=t2;y0=t4;}
{int t1=x1;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(up(b));u32 t2=r5;int t3=lim(up(b));r5=(r5+1)&0xffffff;X[tox(t2)]=t1;Y[toy(r2)]=t3;} E133b:if(--lc133b>0)goto L133d;
L1349:;{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r-1)&0xffffff;}r2=t2;X[tox(t2)]=t1;}
;
SPILL;return;
L134c:;{int t1=y0;fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;X[0x1]=t1;}
{int t1=lim(a);{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;X[0x3]=t1;}
{a=((i64)y0*y0<<9);fv=0;fz=fe=a;}
{int t1=lim(b);X[0x2]=t1;}
{int t1=lim(a);{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;Y[0x3]=t1;}
{int t1=lim(a);Y[0x1]=t1;}
{int t1=lim(a);Y[0x2]=t1;}
;
{int t1=X[atx(r2)];x0=t1;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=(r1+1)&0xffffff;r4=(r4+1)&0xffffff;x1=t2;y0=t4;}
{int t1=x1;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
lc1357=8;if(!lc1357)goto L1367;
L1359:;{int t1=X[atx(r2)];int t2=Y[aty(r4)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t1;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=(r1+1)&0xffffff;r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,1);fz=fe=a;x0=t2;y0=t4;}
{int t1=x0;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2-1)&0xffffff;r4=(r4+1)&0xffffff;b=((i64)y0*x0<<9);fv=0;fz=fe=b;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(up(a));u32 t2=r5;int t3=lim(up(a));r5=(r5+1)&0xffffff;X[tox(t2)]=t1;Y[toy(r2)]=t3;}
{int t1=X[atx(r2)];int t2=Y[aty(r4)];fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;x0=t1;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=(r1+1)&0xffffff;r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;b=rnd(b,1);fz=fe=b;x1=t2;y0=t4;}
{int t1=x1;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(up(b));u32 t2=r5;int t3=lim(up(b));r5=(r5+1)&0xffffff;X[tox(t2)]=t1;Y[toy(r2)]=t3;} E1357:if(--lc1357>0)goto L1359;
L1367:;{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r-1)&0xffffff;}r2=t2;X[tox(t2)]=t1;}
;
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_1316_7(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc133b=0;int lc1357=0;
{u32 t1=r7;int t2=Y[aty(t1)];r7=wrap(r7,1,0x3ff);a=(i64)(t2)<<32;}
{{i64 s=a;int n=17;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)2612<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r0=(t1)&0xffffff;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=wrap(r7,-1,0x3ff);{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;y0=t2;}
{y1=4325376;}
{b=-((i64)y1*y0<<9);fv=0;fz=fe=b;y1=4063232;}
{int t1=sx(a>>8);{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x0=t1;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+1)&0xffffff;y1=t2;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+n0)&0xffffff;a=((i64)y1<<32);y0=t2;}
{int t1=lim(b);int t2=Y[aty(r7)];fv=__builtin_sub_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;x1=t1;y1=t2;}
{fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;b=(i64)(-196608)<<32;}
{x0=393216;}
{int t1=lim(a);a=((i64)x1<<32);y0=t1;}
{fv=__builtin_add_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;x0=4194304;}
{if(a>=b){b=a;fc=0;}else fc=1;a=(i64)(4194304)<<32;}
{fv=__builtin_sub_overflow(a,((i64)y0*y0<<9),&a);fz=fe=a;}
{int t1=lim(b);y1=t1;}
{fv=__builtin_sub_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;x1=-2097152;}
{int t1=lim(b);b=((i64)x1<<32);y1=t1;}
{int t1=sx(r1);fv=__builtin_sub_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;r5=(t1)&0xffffff;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;r4=(1)&0xffffff;}
if((fz!=0&&(fz<0)==fv))goto L134c;
{int t1=y0;{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;X[0x1]=t1;}
{fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;}
{int t1=lim(a);{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;X[0x3]=t1;}
{a=((i64)y0*y0<<9);fv=0;fz=fe=a;}
{int t1=lim(b);b=((i64)x0<<32);X[0x2]=t1;}
{int t1=lim(a);{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;Y[0x3]=t1;}
{int t1=lim(a);Y[0x1]=t1;}
{int t1=lim(a);Y[0x2]=t1;}
;
{int t1=X[atx(r2)];x0=t1;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=(r1+1)&0xffffff;r4=(r4+1)&0xffffff;x1=t2;y0=t4;}
{int t1=x1;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
lc133b=8;if(!lc133b)goto L1349;
L133d:;{int t1=X[atx(r2)];int t2=Y[aty(r4)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t1;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=(r1+1)&0xffffff;r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{int t1=x0;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2-1)&0xffffff;r4=(r4+1)&0xffffff;b=((i64)y0*x0<<9);fv=0;fz=fe=b;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(up(a));u32 t2=r5;int t3=lim(up(a));r5=wrap(r5,1,0x3ff);X[tox(t2)]=t1;Y[toy(r2)]=t3;}
{int t1=X[atx(r2)];int t2=Y[aty(r4)];fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;x0=t1;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=(r1+1)&0xffffff;r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x1=t2;y0=t4;}
{int t1=x1;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(up(b));u32 t2=r5;int t3=lim(up(b));r5=wrap(r5,1,0x3ff);X[tox(t2)]=t1;Y[toy(r2)]=t3;} E133b:if(--lc133b>0)goto L133d;
L1349:;{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r-1)&0xffffff;}r2=t2;X[tox(t2)]=t1;}
;
SPILL;return;
L134c:;{int t1=y0;fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;X[0x1]=t1;}
{int t1=lim(a);{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;X[0x3]=t1;}
{a=((i64)y0*y0<<9);fv=0;fz=fe=a;}
{int t1=lim(b);X[0x2]=t1;}
{int t1=lim(a);{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;Y[0x3]=t1;}
{int t1=lim(a);Y[0x1]=t1;}
{int t1=lim(a);Y[0x2]=t1;}
;
{int t1=X[atx(r2)];x0=t1;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=(r1+1)&0xffffff;r4=(r4+1)&0xffffff;x1=t2;y0=t4;}
{int t1=x1;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
lc1357=8;if(!lc1357)goto L1367;
L1359:;{int t1=X[atx(r2)];int t2=Y[aty(r4)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t1;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=(r1+1)&0xffffff;r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,1);fz=fe=a;x0=t2;y0=t4;}
{int t1=x0;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2-1)&0xffffff;r4=(r4+1)&0xffffff;b=((i64)y0*x0<<9);fv=0;fz=fe=b;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(up(a));u32 t2=r5;int t3=lim(up(a));r5=wrap(r5,1,0x3ff);X[tox(t2)]=t1;Y[toy(r2)]=t3;}
{int t1=X[atx(r2)];int t2=Y[aty(r4)];fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;x0=t1;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=(r1+1)&0xffffff;r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;b=rnd(b,1);fz=fe=b;x1=t2;y0=t4;}
{int t1=x1;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(up(b));u32 t2=r5;int t3=lim(up(b));r5=wrap(r5,1,0x3ff);X[tox(t2)]=t1;Y[toy(r2)]=t3;} E1357:if(--lc1357>0)goto L1359;
L1367:;{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r-1)&0xffffff;}r2=t2;X[tox(t2)]=t1;}
;
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_1316_8(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc133b=0;int lc1357=0;
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;a=(i64)(t2)<<32;}
{{i64 s=a;int n=17;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)2612<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r0=(t1)&0xffffff;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7-1)&0xffffff;{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;y0=t2;}
{y1=4325376;}
{b=-((i64)y1*y0<<9);fv=0;fz=fe=b;y1=4063232;}
{int t1=sx(a>>8);{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x0=t1;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+1)&0xffffff;y1=t2;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+n0)&0xffffff;a=((i64)y1<<32);y0=t2;}
{int t1=lim(b);int t2=Y[aty(r7)];fv=__builtin_sub_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;x1=t1;y1=t2;}
{fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;b=(i64)(-196608)<<32;}
{x0=393216;}
{int t1=lim(a);a=((i64)x1<<32);y0=t1;}
{fv=__builtin_add_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;x0=4194304;}
{if(a>=b){b=a;fc=0;}else fc=1;a=(i64)(4194304)<<32;}
{fv=__builtin_sub_overflow(a,((i64)y0*y0<<9),&a);fz=fe=a;}
{int t1=lim(b);y1=t1;}
{fv=__builtin_sub_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;x1=-2097152;}
{int t1=lim(b);b=((i64)x1<<32);y1=t1;}
{int t1=sx(r1);fv=__builtin_sub_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;r5=(t1)&0xffffff;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;r4=(1)&0xffffff;}
if((fz!=0&&(fz<0)==fv))goto L134c;
{int t1=y0;{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;X[0x1]=t1;}
{fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;}
{int t1=lim(a);{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;X[0x3]=t1;}
{a=((i64)y0*y0<<9);fv=0;fz=fe=a;}
{int t1=lim(b);b=((i64)x0<<32);X[0x2]=t1;}
{int t1=lim(a);{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;Y[0x3]=t1;}
{int t1=lim(a);Y[0x1]=t1;}
{int t1=lim(a);Y[0x2]=t1;}
;
{int t1=X[atx(r2)];x0=t1;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=wrap(r1,1,0xf);r4=(r4+1)&0xffffff;x1=t2;y0=t4;}
{int t1=x1;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
lc133b=8;if(!lc133b)goto L1349;
L133d:;{int t1=X[atx(r2)];int t2=Y[aty(r4)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t1;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=wrap(r1,1,0xf);r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{int t1=x0;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2-1)&0xffffff;r4=(r4+1)&0xffffff;b=((i64)y0*x0<<9);fv=0;fz=fe=b;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(up(a));u32 t2=r5;int t3=lim(up(a));r5=(r5+1)&0xffffff;X[tox(t2)]=t1;Y[toy(r2)]=t3;}
{int t1=X[atx(r2)];int t2=Y[aty(r4)];fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;x0=t1;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=wrap(r1,1,0xf);r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x1=t2;y0=t4;}
{int t1=x1;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(up(b));u32 t2=r5;int t3=lim(up(b));r5=(r5+1)&0xffffff;X[tox(t2)]=t1;Y[toy(r2)]=t3;} E133b:if(--lc133b>0)goto L133d;
L1349:;{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r-1)&0xffffff;}r2=t2;X[tox(t2)]=t1;}
;
SPILL;return;
L134c:;{int t1=y0;fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;X[0x1]=t1;}
{int t1=lim(a);{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;X[0x3]=t1;}
{a=((i64)y0*y0<<9);fv=0;fz=fe=a;}
{int t1=lim(b);X[0x2]=t1;}
{int t1=lim(a);{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;Y[0x3]=t1;}
{int t1=lim(a);Y[0x1]=t1;}
{int t1=lim(a);Y[0x2]=t1;}
;
{int t1=X[atx(r2)];x0=t1;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=wrap(r1,1,0xf);r4=(r4+1)&0xffffff;x1=t2;y0=t4;}
{int t1=x1;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
lc1357=8;if(!lc1357)goto L1367;
L1359:;{int t1=X[atx(r2)];int t2=Y[aty(r4)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t1;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=wrap(r1,1,0xf);r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,1);fz=fe=a;x0=t2;y0=t4;}
{int t1=x0;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2-1)&0xffffff;r4=(r4+1)&0xffffff;b=((i64)y0*x0<<9);fv=0;fz=fe=b;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(up(a));u32 t2=r5;int t3=lim(up(a));r5=(r5+1)&0xffffff;X[tox(t2)]=t1;Y[toy(r2)]=t3;}
{int t1=X[atx(r2)];int t2=Y[aty(r4)];fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;x0=t1;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=wrap(r1,1,0xf);r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;b=rnd(b,1);fz=fe=b;x1=t2;y0=t4;}
{int t1=x1;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(up(b));u32 t2=r5;int t3=lim(up(b));r5=(r5+1)&0xffffff;X[tox(t2)]=t1;Y[toy(r2)]=t3;} E1357:if(--lc1357>0)goto L1359;
L1367:;{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r-1)&0xffffff;}r2=t2;X[tox(t2)]=t1;}
;
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_1316_14(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc133b=0;int lc1357=0;
{u32 t1=r7;int t2=Y[aty(t1)];r7=wrap(r7,1,0x3ff);a=(i64)(t2)<<32;}
{{i64 s=a;int n=17;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)2612<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r0=(t1)&0xffffff;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=wrap(r7,-1,0x3ff);{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;y0=t2;}
{y1=4325376;}
{b=-((i64)y1*y0<<9);fv=0;fz=fe=b;y1=4063232;}
{int t1=sx(a>>8);{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x0=t1;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+1)&0xffffff;y1=t2;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+n0)&0xffffff;a=((i64)y1<<32);y0=t2;}
{int t1=lim(b);int t2=Y[aty(r7)];fv=__builtin_sub_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;x1=t1;y1=t2;}
{fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;b=(i64)(-196608)<<32;}
{x0=393216;}
{int t1=lim(a);a=((i64)x1<<32);y0=t1;}
{fv=__builtin_add_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;x0=4194304;}
{if(a>=b){b=a;fc=0;}else fc=1;a=(i64)(4194304)<<32;}
{fv=__builtin_sub_overflow(a,((i64)y0*y0<<9),&a);fz=fe=a;}
{int t1=lim(b);y1=t1;}
{fv=__builtin_sub_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;x1=-2097152;}
{int t1=lim(b);b=((i64)x1<<32);y1=t1;}
{int t1=sx(r1);fv=__builtin_sub_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;r5=(t1)&0xffffff;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;r4=(1)&0xffffff;}
if((fz!=0&&(fz<0)==fv))goto L134c;
{int t1=y0;{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;X[0x1]=t1;}
{fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;}
{int t1=lim(a);{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;X[0x3]=t1;}
{a=((i64)y0*y0<<9);fv=0;fz=fe=a;}
{int t1=lim(b);b=((i64)x0<<32);X[0x2]=t1;}
{int t1=lim(a);{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;Y[0x3]=t1;}
{int t1=lim(a);Y[0x1]=t1;}
{int t1=lim(a);Y[0x2]=t1;}
;
{int t1=X[atx(r2)];x0=t1;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=wrap(r1,1,0xf);r4=(r4+1)&0xffffff;x1=t2;y0=t4;}
{int t1=x1;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
lc133b=8;if(!lc133b)goto L1349;
L133d:;{int t1=X[atx(r2)];int t2=Y[aty(r4)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t1;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=wrap(r1,1,0xf);r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{int t1=x0;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2-1)&0xffffff;r4=(r4+1)&0xffffff;b=((i64)y0*x0<<9);fv=0;fz=fe=b;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(up(a));u32 t2=r5;int t3=lim(up(a));r5=wrap(r5,1,0x3ff);X[tox(t2)]=t1;Y[toy(r2)]=t3;}
{int t1=X[atx(r2)];int t2=Y[aty(r4)];fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;x0=t1;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=wrap(r1,1,0xf);r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x1=t2;y0=t4;}
{int t1=x1;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(up(b));u32 t2=r5;int t3=lim(up(b));r5=wrap(r5,1,0x3ff);X[tox(t2)]=t1;Y[toy(r2)]=t3;} E133b:if(--lc133b>0)goto L133d;
L1349:;{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r-1)&0xffffff;}r2=t2;X[tox(t2)]=t1;}
;
SPILL;return;
L134c:;{int t1=y0;fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;X[0x1]=t1;}
{int t1=lim(a);{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;X[0x3]=t1;}
{a=((i64)y0*y0<<9);fv=0;fz=fe=a;}
{int t1=lim(b);X[0x2]=t1;}
{int t1=lim(a);{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;Y[0x3]=t1;}
{int t1=lim(a);Y[0x1]=t1;}
{int t1=lim(a);Y[0x2]=t1;}
;
{int t1=X[atx(r2)];x0=t1;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=wrap(r1,1,0xf);r4=(r4+1)&0xffffff;x1=t2;y0=t4;}
{int t1=x1;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
lc1357=8;if(!lc1357)goto L1367;
L1359:;{int t1=X[atx(r2)];int t2=Y[aty(r4)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t1;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=wrap(r1,1,0xf);r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,1);fz=fe=a;x0=t2;y0=t4;}
{int t1=x0;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2-1)&0xffffff;r4=(r4+1)&0xffffff;b=((i64)y0*x0<<9);fv=0;fz=fe=b;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(up(a));u32 t2=r5;int t3=lim(up(a));r5=wrap(r5,1,0x3ff);X[tox(t2)]=t1;Y[toy(r2)]=t3;}
{int t1=X[atx(r2)];int t2=Y[aty(r4)];fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;x0=t1;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=wrap(r1,1,0xf);r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;b=rnd(b,1);fz=fe=b;x1=t2;y0=t4;}
{int t1=x1;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(up(b));u32 t2=r5;int t3=lim(up(b));r5=wrap(r5,1,0x3ff);X[tox(t2)]=t1;Y[toy(r2)]=t3;} E1357:if(--lc1357>0)goto L1359;
L1367:;{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r-1)&0xffffff;}r2=t2;X[tox(t2)]=t1;}
;
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_1334(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc133b=0;
{int t1=lim(a);{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;Y[0x3]=t1;}
{int t1=lim(a);Y[0x1]=t1;}
{int t1=lim(a);Y[0x2]=t1;}
;
{int t1=X[atx(r2)];x0=t1;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=(r1+1)&0xffffff;r4=(r4+1)&0xffffff;x1=t2;y0=t4;}
{int t1=x1;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
lc133b=8;if(!lc133b)goto L1349;
L133d:;{int t1=X[atx(r2)];int t2=Y[aty(r4)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t1;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=(r1+1)&0xffffff;r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{int t1=x0;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2-1)&0xffffff;r4=(r4+1)&0xffffff;b=((i64)y0*x0<<9);fv=0;fz=fe=b;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(up(a));u32 t2=r5;int t3=lim(up(a));r5=(r5+1)&0xffffff;X[tox(t2)]=t1;Y[toy(r2)]=t3;}
{int t1=X[atx(r2)];int t2=Y[aty(r4)];fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;x0=t1;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=(r1+1)&0xffffff;r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x1=t2;y0=t4;}
{int t1=x1;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(up(b));u32 t2=r5;int t3=lim(up(b));r5=(r5+1)&0xffffff;X[tox(t2)]=t1;Y[toy(r2)]=t3;} E133b:if(--lc133b>0)goto L133d;
L1349:;{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r-1)&0xffffff;}r2=t2;X[tox(t2)]=t1;}
;
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_1334_7(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc133b=0;
{int t1=lim(a);{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;Y[0x3]=t1;}
{int t1=lim(a);Y[0x1]=t1;}
{int t1=lim(a);Y[0x2]=t1;}
;
{int t1=X[atx(r2)];x0=t1;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=(r1+1)&0xffffff;r4=(r4+1)&0xffffff;x1=t2;y0=t4;}
{int t1=x1;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
lc133b=8;if(!lc133b)goto L1349;
L133d:;{int t1=X[atx(r2)];int t2=Y[aty(r4)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t1;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=(r1+1)&0xffffff;r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{int t1=x0;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2-1)&0xffffff;r4=(r4+1)&0xffffff;b=((i64)y0*x0<<9);fv=0;fz=fe=b;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(up(a));u32 t2=r5;int t3=lim(up(a));r5=wrap(r5,1,0x3ff);X[tox(t2)]=t1;Y[toy(r2)]=t3;}
{int t1=X[atx(r2)];int t2=Y[aty(r4)];fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;x0=t1;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=(r1+1)&0xffffff;r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x1=t2;y0=t4;}
{int t1=x1;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(up(b));u32 t2=r5;int t3=lim(up(b));r5=wrap(r5,1,0x3ff);X[tox(t2)]=t1;Y[toy(r2)]=t3;} E133b:if(--lc133b>0)goto L133d;
L1349:;{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r-1)&0xffffff;}r2=t2;X[tox(t2)]=t1;}
;
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_1334_8(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc133b=0;
{int t1=lim(a);{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;Y[0x3]=t1;}
{int t1=lim(a);Y[0x1]=t1;}
{int t1=lim(a);Y[0x2]=t1;}
;
{int t1=X[atx(r2)];x0=t1;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=wrap(r1,1,0xf);r4=(r4+1)&0xffffff;x1=t2;y0=t4;}
{int t1=x1;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
lc133b=8;if(!lc133b)goto L1349;
L133d:;{int t1=X[atx(r2)];int t2=Y[aty(r4)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t1;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=wrap(r1,1,0xf);r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{int t1=x0;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2-1)&0xffffff;r4=(r4+1)&0xffffff;b=((i64)y0*x0<<9);fv=0;fz=fe=b;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(up(a));u32 t2=r5;int t3=lim(up(a));r5=(r5+1)&0xffffff;X[tox(t2)]=t1;Y[toy(r2)]=t3;}
{int t1=X[atx(r2)];int t2=Y[aty(r4)];fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;x0=t1;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=wrap(r1,1,0xf);r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x1=t2;y0=t4;}
{int t1=x1;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(up(b));u32 t2=r5;int t3=lim(up(b));r5=(r5+1)&0xffffff;X[tox(t2)]=t1;Y[toy(r2)]=t3;} E133b:if(--lc133b>0)goto L133d;
L1349:;{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r-1)&0xffffff;}r2=t2;X[tox(t2)]=t1;}
;
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_1334_14(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc133b=0;
{int t1=lim(a);{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;Y[0x3]=t1;}
{int t1=lim(a);Y[0x1]=t1;}
{int t1=lim(a);Y[0x2]=t1;}
;
{int t1=X[atx(r2)];x0=t1;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=wrap(r1,1,0xf);r4=(r4+1)&0xffffff;x1=t2;y0=t4;}
{int t1=x1;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
lc133b=8;if(!lc133b)goto L1349;
L133d:;{int t1=X[atx(r2)];int t2=Y[aty(r4)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t1;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=wrap(r1,1,0xf);r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{int t1=x0;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2-1)&0xffffff;r4=(r4+1)&0xffffff;b=((i64)y0*x0<<9);fv=0;fz=fe=b;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(up(a));u32 t2=r5;int t3=lim(up(a));r5=wrap(r5,1,0x3ff);X[tox(t2)]=t1;Y[toy(r2)]=t3;}
{int t1=X[atx(r2)];int t2=Y[aty(r4)];fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;x0=t1;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=wrap(r1,1,0xf);r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x1=t2;y0=t4;}
{int t1=x1;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(up(b));u32 t2=r5;int t3=lim(up(b));r5=wrap(r5,1,0x3ff);X[tox(t2)]=t1;Y[toy(r2)]=t3;} E133b:if(--lc133b>0)goto L133d;
L1349:;{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r-1)&0xffffff;}r2=t2;X[tox(t2)]=t1;}
;
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_1337(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc133b=0;
;
{int t1=X[atx(r2)];x0=t1;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=(r1+1)&0xffffff;r4=(r4+1)&0xffffff;x1=t2;y0=t4;}
{int t1=x1;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
lc133b=8;if(!lc133b)goto L1349;
L133d:;{int t1=X[atx(r2)];int t2=Y[aty(r4)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t1;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=(r1+1)&0xffffff;r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{int t1=x0;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2-1)&0xffffff;r4=(r4+1)&0xffffff;b=((i64)y0*x0<<9);fv=0;fz=fe=b;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(up(a));u32 t2=r5;int t3=lim(up(a));r5=(r5+1)&0xffffff;X[tox(t2)]=t1;Y[toy(r2)]=t3;}
{int t1=X[atx(r2)];int t2=Y[aty(r4)];fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;x0=t1;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=(r1+1)&0xffffff;r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x1=t2;y0=t4;}
{int t1=x1;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(up(b));u32 t2=r5;int t3=lim(up(b));r5=(r5+1)&0xffffff;X[tox(t2)]=t1;Y[toy(r2)]=t3;} E133b:if(--lc133b>0)goto L133d;
L1349:;{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r-1)&0xffffff;}r2=t2;X[tox(t2)]=t1;}
;
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_1337_7(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc133b=0;
;
{int t1=X[atx(r2)];x0=t1;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=(r1+1)&0xffffff;r4=(r4+1)&0xffffff;x1=t2;y0=t4;}
{int t1=x1;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
lc133b=8;if(!lc133b)goto L1349;
L133d:;{int t1=X[atx(r2)];int t2=Y[aty(r4)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t1;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=(r1+1)&0xffffff;r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{int t1=x0;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2-1)&0xffffff;r4=(r4+1)&0xffffff;b=((i64)y0*x0<<9);fv=0;fz=fe=b;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(up(a));u32 t2=r5;int t3=lim(up(a));r5=wrap(r5,1,0x3ff);X[tox(t2)]=t1;Y[toy(r2)]=t3;}
{int t1=X[atx(r2)];int t2=Y[aty(r4)];fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;x0=t1;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=(r1+1)&0xffffff;r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x1=t2;y0=t4;}
{int t1=x1;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(up(b));u32 t2=r5;int t3=lim(up(b));r5=wrap(r5,1,0x3ff);X[tox(t2)]=t1;Y[toy(r2)]=t3;} E133b:if(--lc133b>0)goto L133d;
L1349:;{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r-1)&0xffffff;}r2=t2;X[tox(t2)]=t1;}
;
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_1337_8(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc133b=0;
;
{int t1=X[atx(r2)];x0=t1;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=wrap(r1,1,0xf);r4=(r4+1)&0xffffff;x1=t2;y0=t4;}
{int t1=x1;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
lc133b=8;if(!lc133b)goto L1349;
L133d:;{int t1=X[atx(r2)];int t2=Y[aty(r4)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t1;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=wrap(r1,1,0xf);r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{int t1=x0;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2-1)&0xffffff;r4=(r4+1)&0xffffff;b=((i64)y0*x0<<9);fv=0;fz=fe=b;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(up(a));u32 t2=r5;int t3=lim(up(a));r5=(r5+1)&0xffffff;X[tox(t2)]=t1;Y[toy(r2)]=t3;}
{int t1=X[atx(r2)];int t2=Y[aty(r4)];fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;x0=t1;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=wrap(r1,1,0xf);r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x1=t2;y0=t4;}
{int t1=x1;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(up(b));u32 t2=r5;int t3=lim(up(b));r5=(r5+1)&0xffffff;X[tox(t2)]=t1;Y[toy(r2)]=t3;} E133b:if(--lc133b>0)goto L133d;
L1349:;{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r-1)&0xffffff;}r2=t2;X[tox(t2)]=t1;}
;
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_1337_14(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc133b=0;
;
{int t1=X[atx(r2)];x0=t1;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=wrap(r1,1,0xf);r4=(r4+1)&0xffffff;x1=t2;y0=t4;}
{int t1=x1;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
lc133b=8;if(!lc133b)goto L1349;
L133d:;{int t1=X[atx(r2)];int t2=Y[aty(r4)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t1;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=wrap(r1,1,0xf);r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{int t1=x0;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2-1)&0xffffff;r4=(r4+1)&0xffffff;b=((i64)y0*x0<<9);fv=0;fz=fe=b;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(up(a));u32 t2=r5;int t3=lim(up(a));r5=wrap(r5,1,0x3ff);X[tox(t2)]=t1;Y[toy(r2)]=t3;}
{int t1=X[atx(r2)];int t2=Y[aty(r4)];fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;x0=t1;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=wrap(r1,1,0xf);r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x1=t2;y0=t4;}
{int t1=x1;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(up(b));u32 t2=r5;int t3=lim(up(b));r5=wrap(r5,1,0x3ff);X[tox(t2)]=t1;Y[toy(r2)]=t3;} E133b:if(--lc133b>0)goto L133d;
L1349:;{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r-1)&0xffffff;}r2=t2;X[tox(t2)]=t1;}
;
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_134b(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.r7=r7;S.n1=n1;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;r7=S.r7;n1=S.n1;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_136a(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n1=S.n1;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc133b=0;int lc1357=0;
goto L136a;
L1337:;;
{int t1=X[atx(r2)];x0=t1;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=(r1+1)&0xffffff;r4=(r4+1)&0xffffff;x1=t2;y0=t4;}
{int t1=x1;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
lc133b=8;if(!lc133b)goto L1349;
L133d:;{int t1=X[atx(r2)];int t2=Y[aty(r4)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t1;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=(r1+1)&0xffffff;r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{int t1=x0;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2-1)&0xffffff;r4=(r4+1)&0xffffff;b=((i64)y0*x0<<9);fv=0;fz=fe=b;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(up(a));u32 t2=r5;int t3=lim(up(a));r5=(r5+1)&0xffffff;X[tox(t2)]=t1;Y[toy(r2)]=t3;}
{int t1=X[atx(r2)];int t2=Y[aty(r4)];fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;x0=t1;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=(r1+1)&0xffffff;r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x1=t2;y0=t4;}
{int t1=x1;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(up(b));u32 t2=r5;int t3=lim(up(b));r5=(r5+1)&0xffffff;X[tox(t2)]=t1;Y[toy(r2)]=t3;} E133b:if(--lc133b>0)goto L133d;
L1349:;{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r-1)&0xffffff;}r2=t2;X[tox(t2)]=t1;}
;
SPILL;return;
L1353:;;
{int t1=X[atx(r2)];x0=t1;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=(r1+1)&0xffffff;r4=(r4+1)&0xffffff;x1=t2;y0=t4;}
{int t1=x1;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
lc1357=8;if(!lc1357)goto L1367;
L1359:;{int t1=X[atx(r2)];int t2=Y[aty(r4)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t1;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=(r1+1)&0xffffff;r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,1);fz=fe=a;x0=t2;y0=t4;}
{int t1=x0;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2-1)&0xffffff;r4=(r4+1)&0xffffff;b=((i64)y0*x0<<9);fv=0;fz=fe=b;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(up(a));u32 t2=r5;int t3=lim(up(a));r5=(r5+1)&0xffffff;X[tox(t2)]=t1;Y[toy(r2)]=t3;}
{int t1=X[atx(r2)];int t2=Y[aty(r4)];fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;x0=t1;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=(r1+1)&0xffffff;r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;b=rnd(b,1);fz=fe=b;x1=t2;y0=t4;}
{int t1=x1;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(up(b));u32 t2=r5;int t3=lim(up(b));r5=(r5+1)&0xffffff;X[tox(t2)]=t1;Y[toy(r2)]=t3;} E1357:if(--lc1357>0)goto L1359;
L1367:;{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r-1)&0xffffff;}r2=t2;X[tox(t2)]=t1;}
;
SPILL;return;
L136a:;{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;b=0;fz=fe=0;fv=0;a=(i64)(t2)<<32;}
{{i64 s=a;int n=17;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)2612<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{int t1=sx(r1);n1=(t1)&0xffffff;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r0=(t1)&0xffffff;}
{{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;b=(i64)(4194304)<<32;}
{int t1=sx(a>>8);x0=t1;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+1)&0xffffff;y1=t2;}
{int t1=Y[aty(r0)];a=((i64)y1<<32);y0=t1;}
{fv=__builtin_sub_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;r4=(1)&0xffffff;}
{int t1=sx(r1);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;r5=(t1)&0xffffff;}
{{u64 q=a;fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=2097152;}
{int t1=lim(a);{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;y0=t1;}
{int t1=lim(a);fv=__builtin_sub_overflow(a,((i64)y0*y0<<9),&a);fz=fe=a;X[0x1]=t1;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{int t1=lim(b);b=((i64)y0*y0<<9);fv=0;fz=fe=b;X[0x3]=t1;}
{{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{int t1=lim(b);{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;Y[0x3]=t1;}
{int t1=lim(a);X[0x2]=t1;}
{int t1=lim(b);Y[0x1]=t1;}
{int t1=lim(b);Y[0x2]=t1;}
{SPILL;f_1337(S);FILL;}
{u32 t1=r2;int t2=X[atx(t1)];u32 t3=r7;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r7=(r7-1)&0xffffff;a=(i64)(t2)<<32;y0=t4;}
{y1=4325376;}
{b=-((i64)y1*y0<<9);fv=0;fz=fe=b;y1=4063232;}
{int t1=X[0x1];{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;y0=t1;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r2;int t2=X[atx(t1)];int t3=Y[aty(r7)];r2=(r2+1)&0xffffff;a=(i64)(t2)<<32;y1=t3;}
{a=(i64)(-196608)<<32;}
{x0=393216;}
{fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;x0=4194304;}
{if(a>=b){b=a;fc=0;}else fc=1;a=(i64)(4194304)<<32;}
{int t1=sx(n1);fv=__builtin_sub_overflow(a,((i64)y0*y0<<9),&a);fz=fe=a;r1=(t1)&0xffffff;}
{int t1=lim(b);y1=t1;}
{fv=__builtin_sub_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;x1=-2097152;}
{int t1=lim(b);b=((i64)x1<<32);y1=t1;}
{int t1=sx(n1);fv=__builtin_sub_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;r5=(t1)&0xffffff;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;r4=(1)&0xffffff;}
if((fz!=0&&(fz<0)==fv))goto L1399;
{int t1=y0;{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;X[0x1]=t1;}
{fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;}
{int t1=lim(a);{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;X[0x3]=t1;}
{int t1=lim(b);X[0x2]=t1;}
goto L1337;
L1399:;{int t1=lim(a);fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;X[0x3]=t1;}
{{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{int t1=lim(b);X[0x2]=t1;}
goto L1353;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.r7=r7;S.n1=n1;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;r7=S.r7;n1=S.n1;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_136a_7(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n1=S.n1;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc133b=0;int lc1357=0;
goto L136a;
L1337:;;
{int t1=X[atx(r2)];x0=t1;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=(r1+1)&0xffffff;r4=(r4+1)&0xffffff;x1=t2;y0=t4;}
{int t1=x1;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
lc133b=8;if(!lc133b)goto L1349;
L133d:;{int t1=X[atx(r2)];int t2=Y[aty(r4)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t1;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=(r1+1)&0xffffff;r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{int t1=x0;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2-1)&0xffffff;r4=(r4+1)&0xffffff;b=((i64)y0*x0<<9);fv=0;fz=fe=b;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(up(a));u32 t2=r5;int t3=lim(up(a));r5=wrap(r5,1,0x3ff);X[tox(t2)]=t1;Y[toy(r2)]=t3;}
{int t1=X[atx(r2)];int t2=Y[aty(r4)];fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;x0=t1;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=(r1+1)&0xffffff;r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x1=t2;y0=t4;}
{int t1=x1;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(up(b));u32 t2=r5;int t3=lim(up(b));r5=wrap(r5,1,0x3ff);X[tox(t2)]=t1;Y[toy(r2)]=t3;} E133b:if(--lc133b>0)goto L133d;
L1349:;{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r-1)&0xffffff;}r2=t2;X[tox(t2)]=t1;}
;
SPILL;return;
L1353:;;
{int t1=X[atx(r2)];x0=t1;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=(r1+1)&0xffffff;r4=(r4+1)&0xffffff;x1=t2;y0=t4;}
{int t1=x1;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
lc1357=8;if(!lc1357)goto L1367;
L1359:;{int t1=X[atx(r2)];int t2=Y[aty(r4)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t1;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=(r1+1)&0xffffff;r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,1);fz=fe=a;x0=t2;y0=t4;}
{int t1=x0;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2-1)&0xffffff;r4=(r4+1)&0xffffff;b=((i64)y0*x0<<9);fv=0;fz=fe=b;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(up(a));u32 t2=r5;int t3=lim(up(a));r5=wrap(r5,1,0x3ff);X[tox(t2)]=t1;Y[toy(r2)]=t3;}
{int t1=X[atx(r2)];int t2=Y[aty(r4)];fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;x0=t1;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=(r1+1)&0xffffff;r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;b=rnd(b,1);fz=fe=b;x1=t2;y0=t4;}
{int t1=x1;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(up(b));u32 t2=r5;int t3=lim(up(b));r5=wrap(r5,1,0x3ff);X[tox(t2)]=t1;Y[toy(r2)]=t3;} E1357:if(--lc1357>0)goto L1359;
L1367:;{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r-1)&0xffffff;}r2=t2;X[tox(t2)]=t1;}
;
SPILL;return;
L136a:;{u32 t1=r7;int t2=Y[aty(t1)];r7=wrap(r7,1,0x3ff);b=0;fz=fe=0;fv=0;a=(i64)(t2)<<32;}
{{i64 s=a;int n=17;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)2612<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{int t1=sx(r1);n1=(t1)&0xffffff;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r0=(t1)&0xffffff;}
{{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;b=(i64)(4194304)<<32;}
{int t1=sx(a>>8);x0=t1;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+1)&0xffffff;y1=t2;}
{int t1=Y[aty(r0)];a=((i64)y1<<32);y0=t1;}
{fv=__builtin_sub_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;r4=(1)&0xffffff;}
{int t1=sx(r1);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;r5=(t1)&0xffffff;}
{{u64 q=a;fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=2097152;}
{int t1=lim(a);{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;y0=t1;}
{int t1=lim(a);fv=__builtin_sub_overflow(a,((i64)y0*y0<<9),&a);fz=fe=a;X[0x1]=t1;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{int t1=lim(b);b=((i64)y0*y0<<9);fv=0;fz=fe=b;X[0x3]=t1;}
{{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{int t1=lim(b);{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;Y[0x3]=t1;}
{int t1=lim(a);X[0x2]=t1;}
{int t1=lim(b);Y[0x1]=t1;}
{int t1=lim(b);Y[0x2]=t1;}
{SPILL;f_1337_7(S);FILL;}
{u32 t1=r2;int t2=X[atx(t1)];u32 t3=r7;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r7=wrap(r7,-1,0x3ff);a=(i64)(t2)<<32;y0=t4;}
{y1=4325376;}
{b=-((i64)y1*y0<<9);fv=0;fz=fe=b;y1=4063232;}
{int t1=X[0x1];{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;y0=t1;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r2;int t2=X[atx(t1)];int t3=Y[aty(r7)];r2=(r2+1)&0xffffff;a=(i64)(t2)<<32;y1=t3;}
{a=(i64)(-196608)<<32;}
{x0=393216;}
{fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;x0=4194304;}
{if(a>=b){b=a;fc=0;}else fc=1;a=(i64)(4194304)<<32;}
{int t1=sx(n1);fv=__builtin_sub_overflow(a,((i64)y0*y0<<9),&a);fz=fe=a;r1=(t1)&0xffffff;}
{int t1=lim(b);y1=t1;}
{fv=__builtin_sub_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;x1=-2097152;}
{int t1=lim(b);b=((i64)x1<<32);y1=t1;}
{int t1=sx(n1);fv=__builtin_sub_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;r5=(t1)&0xffffff;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;r4=(1)&0xffffff;}
if((fz!=0&&(fz<0)==fv))goto L1399;
{int t1=y0;{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;X[0x1]=t1;}
{fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;}
{int t1=lim(a);{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;X[0x3]=t1;}
{int t1=lim(b);X[0x2]=t1;}
goto L1337;
L1399:;{int t1=lim(a);fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;X[0x3]=t1;}
{{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{int t1=lim(b);X[0x2]=t1;}
goto L1353;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.r7=r7;S.n1=n1;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;r7=S.r7;n1=S.n1;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_136a_8(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n1=S.n1;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc133b=0;int lc1357=0;
goto L136a;
L1337:;;
{int t1=X[atx(r2)];x0=t1;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=wrap(r1,1,0xf);r4=(r4+1)&0xffffff;x1=t2;y0=t4;}
{int t1=x1;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
lc133b=8;if(!lc133b)goto L1349;
L133d:;{int t1=X[atx(r2)];int t2=Y[aty(r4)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t1;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=wrap(r1,1,0xf);r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{int t1=x0;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2-1)&0xffffff;r4=(r4+1)&0xffffff;b=((i64)y0*x0<<9);fv=0;fz=fe=b;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(up(a));u32 t2=r5;int t3=lim(up(a));r5=(r5+1)&0xffffff;X[tox(t2)]=t1;Y[toy(r2)]=t3;}
{int t1=X[atx(r2)];int t2=Y[aty(r4)];fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;x0=t1;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=wrap(r1,1,0xf);r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x1=t2;y0=t4;}
{int t1=x1;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(up(b));u32 t2=r5;int t3=lim(up(b));r5=(r5+1)&0xffffff;X[tox(t2)]=t1;Y[toy(r2)]=t3;} E133b:if(--lc133b>0)goto L133d;
L1349:;{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r-1)&0xffffff;}r2=t2;X[tox(t2)]=t1;}
;
SPILL;return;
L1353:;;
{int t1=X[atx(r2)];x0=t1;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=wrap(r1,1,0xf);r4=(r4+1)&0xffffff;x1=t2;y0=t4;}
{int t1=x1;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
lc1357=8;if(!lc1357)goto L1367;
L1359:;{int t1=X[atx(r2)];int t2=Y[aty(r4)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t1;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=wrap(r1,1,0xf);r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,1);fz=fe=a;x0=t2;y0=t4;}
{int t1=x0;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2-1)&0xffffff;r4=(r4+1)&0xffffff;b=((i64)y0*x0<<9);fv=0;fz=fe=b;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(up(a));u32 t2=r5;int t3=lim(up(a));r5=(r5+1)&0xffffff;X[tox(t2)]=t1;Y[toy(r2)]=t3;}
{int t1=X[atx(r2)];int t2=Y[aty(r4)];fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;x0=t1;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=wrap(r1,1,0xf);r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;b=rnd(b,1);fz=fe=b;x1=t2;y0=t4;}
{int t1=x1;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(up(b));u32 t2=r5;int t3=lim(up(b));r5=(r5+1)&0xffffff;X[tox(t2)]=t1;Y[toy(r2)]=t3;} E1357:if(--lc1357>0)goto L1359;
L1367:;{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r-1)&0xffffff;}r2=t2;X[tox(t2)]=t1;}
;
SPILL;return;
L136a:;{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;b=0;fz=fe=0;fv=0;a=(i64)(t2)<<32;}
{{i64 s=a;int n=17;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)2612<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{int t1=sx(r1);n1=(t1)&0xffffff;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r0=(t1)&0xffffff;}
{{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;b=(i64)(4194304)<<32;}
{int t1=sx(a>>8);x0=t1;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+1)&0xffffff;y1=t2;}
{int t1=Y[aty(r0)];a=((i64)y1<<32);y0=t1;}
{fv=__builtin_sub_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;r4=(1)&0xffffff;}
{int t1=sx(r1);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;r5=(t1)&0xffffff;}
{{u64 q=a;fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=2097152;}
{int t1=lim(a);{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;y0=t1;}
{int t1=lim(a);fv=__builtin_sub_overflow(a,((i64)y0*y0<<9),&a);fz=fe=a;X[0x1]=t1;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{int t1=lim(b);b=((i64)y0*y0<<9);fv=0;fz=fe=b;X[0x3]=t1;}
{{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{int t1=lim(b);{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;Y[0x3]=t1;}
{int t1=lim(a);X[0x2]=t1;}
{int t1=lim(b);Y[0x1]=t1;}
{int t1=lim(b);Y[0x2]=t1;}
{SPILL;f_1337_8(S);FILL;}
{u32 t1=r2;int t2=X[atx(t1)];u32 t3=r7;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r7=(r7-1)&0xffffff;a=(i64)(t2)<<32;y0=t4;}
{y1=4325376;}
{b=-((i64)y1*y0<<9);fv=0;fz=fe=b;y1=4063232;}
{int t1=X[0x1];{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;y0=t1;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r2;int t2=X[atx(t1)];int t3=Y[aty(r7)];r2=(r2+1)&0xffffff;a=(i64)(t2)<<32;y1=t3;}
{a=(i64)(-196608)<<32;}
{x0=393216;}
{fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;x0=4194304;}
{if(a>=b){b=a;fc=0;}else fc=1;a=(i64)(4194304)<<32;}
{int t1=sx(n1);fv=__builtin_sub_overflow(a,((i64)y0*y0<<9),&a);fz=fe=a;r1=(t1)&0xffffff;}
{int t1=lim(b);y1=t1;}
{fv=__builtin_sub_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;x1=-2097152;}
{int t1=lim(b);b=((i64)x1<<32);y1=t1;}
{int t1=sx(n1);fv=__builtin_sub_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;r5=(t1)&0xffffff;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;r4=(1)&0xffffff;}
if((fz!=0&&(fz<0)==fv))goto L1399;
{int t1=y0;{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;X[0x1]=t1;}
{fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;}
{int t1=lim(a);{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;X[0x3]=t1;}
{int t1=lim(b);X[0x2]=t1;}
goto L1337;
L1399:;{int t1=lim(a);fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;X[0x3]=t1;}
{{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{int t1=lim(b);X[0x2]=t1;}
goto L1353;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.r7=r7;S.n1=n1;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;r7=S.r7;n1=S.n1;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_136a_14(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n1=S.n1;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc133b=0;int lc1357=0;
goto L136a;
L1337:;;
{int t1=X[atx(r2)];x0=t1;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=wrap(r1,1,0xf);r4=(r4+1)&0xffffff;x1=t2;y0=t4;}
{int t1=x1;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
lc133b=8;if(!lc133b)goto L1349;
L133d:;{int t1=X[atx(r2)];int t2=Y[aty(r4)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t1;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=wrap(r1,1,0xf);r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{int t1=x0;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2-1)&0xffffff;r4=(r4+1)&0xffffff;b=((i64)y0*x0<<9);fv=0;fz=fe=b;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(up(a));u32 t2=r5;int t3=lim(up(a));r5=wrap(r5,1,0x3ff);X[tox(t2)]=t1;Y[toy(r2)]=t3;}
{int t1=X[atx(r2)];int t2=Y[aty(r4)];fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;x0=t1;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=wrap(r1,1,0xf);r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x1=t2;y0=t4;}
{int t1=x1;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(up(b));u32 t2=r5;int t3=lim(up(b));r5=wrap(r5,1,0x3ff);X[tox(t2)]=t1;Y[toy(r2)]=t3;} E133b:if(--lc133b>0)goto L133d;
L1349:;{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r-1)&0xffffff;}r2=t2;X[tox(t2)]=t1;}
;
SPILL;return;
L1353:;;
{int t1=X[atx(r2)];x0=t1;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=wrap(r1,1,0xf);r4=(r4+1)&0xffffff;x1=t2;y0=t4;}
{int t1=x1;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
lc1357=8;if(!lc1357)goto L1367;
L1359:;{int t1=X[atx(r2)];int t2=Y[aty(r4)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t1;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=wrap(r1,1,0xf);r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,1);fz=fe=a;x0=t2;y0=t4;}
{int t1=x0;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2-1)&0xffffff;r4=(r4+1)&0xffffff;b=((i64)y0*x0<<9);fv=0;fz=fe=b;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(up(a));u32 t2=r5;int t3=lim(up(a));r5=wrap(r5,1,0x3ff);X[tox(t2)]=t1;Y[toy(r2)]=t3;}
{int t1=X[atx(r2)];int t2=Y[aty(r4)];fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;x0=t1;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=wrap(r1,1,0xf);r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;b=rnd(b,1);fz=fe=b;x1=t2;y0=t4;}
{int t1=x1;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(up(b));u32 t2=r5;int t3=lim(up(b));r5=wrap(r5,1,0x3ff);X[tox(t2)]=t1;Y[toy(r2)]=t3;} E1357:if(--lc1357>0)goto L1359;
L1367:;{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r-1)&0xffffff;}r2=t2;X[tox(t2)]=t1;}
;
SPILL;return;
L136a:;{u32 t1=r7;int t2=Y[aty(t1)];r7=wrap(r7,1,0x3ff);b=0;fz=fe=0;fv=0;a=(i64)(t2)<<32;}
{{i64 s=a;int n=17;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)2612<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{int t1=sx(r1);n1=(t1)&0xffffff;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r0=(t1)&0xffffff;}
{{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;b=(i64)(4194304)<<32;}
{int t1=sx(a>>8);x0=t1;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+1)&0xffffff;y1=t2;}
{int t1=Y[aty(r0)];a=((i64)y1<<32);y0=t1;}
{fv=__builtin_sub_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;r4=(1)&0xffffff;}
{int t1=sx(r1);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;r5=(t1)&0xffffff;}
{{u64 q=a;fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=2097152;}
{int t1=lim(a);{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;y0=t1;}
{int t1=lim(a);fv=__builtin_sub_overflow(a,((i64)y0*y0<<9),&a);fz=fe=a;X[0x1]=t1;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{int t1=lim(b);b=((i64)y0*y0<<9);fv=0;fz=fe=b;X[0x3]=t1;}
{{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{int t1=lim(b);{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;Y[0x3]=t1;}
{int t1=lim(a);X[0x2]=t1;}
{int t1=lim(b);Y[0x1]=t1;}
{int t1=lim(b);Y[0x2]=t1;}
{SPILL;f_1337_14(S);FILL;}
{u32 t1=r2;int t2=X[atx(t1)];u32 t3=r7;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r7=wrap(r7,-1,0x3ff);a=(i64)(t2)<<32;y0=t4;}
{y1=4325376;}
{b=-((i64)y1*y0<<9);fv=0;fz=fe=b;y1=4063232;}
{int t1=X[0x1];{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;y0=t1;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r2;int t2=X[atx(t1)];int t3=Y[aty(r7)];r2=(r2+1)&0xffffff;a=(i64)(t2)<<32;y1=t3;}
{a=(i64)(-196608)<<32;}
{x0=393216;}
{fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;x0=4194304;}
{if(a>=b){b=a;fc=0;}else fc=1;a=(i64)(4194304)<<32;}
{int t1=sx(n1);fv=__builtin_sub_overflow(a,((i64)y0*y0<<9),&a);fz=fe=a;r1=(t1)&0xffffff;}
{int t1=lim(b);y1=t1;}
{fv=__builtin_sub_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;x1=-2097152;}
{int t1=lim(b);b=((i64)x1<<32);y1=t1;}
{int t1=sx(n1);fv=__builtin_sub_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;r5=(t1)&0xffffff;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;r4=(1)&0xffffff;}
if((fz!=0&&(fz<0)==fv))goto L1399;
{int t1=y0;{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;X[0x1]=t1;}
{fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;}
{int t1=lim(a);{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;X[0x3]=t1;}
{int t1=lim(b);X[0x2]=t1;}
goto L1337;
L1399:;{int t1=lim(a);fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;X[0x3]=t1;}
{{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{int t1=lim(b);X[0x2]=t1;}
goto L1353;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.n1=n1;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;n1=S.n1;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_1388(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 n1=S.n1;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc133b=0;int lc1357=0;
goto L1388;
L1337:;;
{int t1=X[atx(r2)];x0=t1;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=(r1+1)&0xffffff;r4=(r4+1)&0xffffff;x1=t2;y0=t4;}
{int t1=x1;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
lc133b=8;if(!lc133b)goto L1349;
L133d:;{int t1=X[atx(r2)];int t2=Y[aty(r4)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t1;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=(r1+1)&0xffffff;r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{int t1=x0;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2-1)&0xffffff;r4=(r4+1)&0xffffff;b=((i64)y0*x0<<9);fv=0;fz=fe=b;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(up(a));u32 t2=r5;int t3=lim(up(a));r5=(r5+1)&0xffffff;X[tox(t2)]=t1;Y[toy(r2)]=t3;}
{int t1=X[atx(r2)];int t2=Y[aty(r4)];fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;x0=t1;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=(r1+1)&0xffffff;r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x1=t2;y0=t4;}
{int t1=x1;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(up(b));u32 t2=r5;int t3=lim(up(b));r5=(r5+1)&0xffffff;X[tox(t2)]=t1;Y[toy(r2)]=t3;} E133b:if(--lc133b>0)goto L133d;
L1349:;{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r-1)&0xffffff;}r2=t2;X[tox(t2)]=t1;}
;
SPILL;return;
L1353:;;
{int t1=X[atx(r2)];x0=t1;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=(r1+1)&0xffffff;r4=(r4+1)&0xffffff;x1=t2;y0=t4;}
{int t1=x1;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
lc1357=8;if(!lc1357)goto L1367;
L1359:;{int t1=X[atx(r2)];int t2=Y[aty(r4)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t1;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=(r1+1)&0xffffff;r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,1);fz=fe=a;x0=t2;y0=t4;}
{int t1=x0;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2-1)&0xffffff;r4=(r4+1)&0xffffff;b=((i64)y0*x0<<9);fv=0;fz=fe=b;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(up(a));u32 t2=r5;int t3=lim(up(a));r5=(r5+1)&0xffffff;X[tox(t2)]=t1;Y[toy(r2)]=t3;}
{int t1=X[atx(r2)];int t2=Y[aty(r4)];fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;x0=t1;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=(r1+1)&0xffffff;r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;b=rnd(b,1);fz=fe=b;x1=t2;y0=t4;}
{int t1=x1;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(up(b));u32 t2=r5;int t3=lim(up(b));r5=(r5+1)&0xffffff;X[tox(t2)]=t1;Y[toy(r2)]=t3;} E1357:if(--lc1357>0)goto L1359;
L1367:;{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r-1)&0xffffff;}r2=t2;X[tox(t2)]=t1;}
;
SPILL;return;
L1388:;{a=(i64)(-196608)<<32;}
{x0=393216;}
{fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;x0=4194304;}
{if(a>=b){b=a;fc=0;}else fc=1;a=(i64)(4194304)<<32;}
{int t1=sx(n1);fv=__builtin_sub_overflow(a,((i64)y0*y0<<9),&a);fz=fe=a;r1=(t1)&0xffffff;}
{int t1=lim(b);y1=t1;}
{fv=__builtin_sub_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;x1=-2097152;}
{int t1=lim(b);b=((i64)x1<<32);y1=t1;}
{int t1=sx(n1);fv=__builtin_sub_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;r5=(t1)&0xffffff;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;r4=(1)&0xffffff;}
if((fz!=0&&(fz<0)==fv))goto L1399;
{int t1=y0;{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;X[0x1]=t1;}
{fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;}
{int t1=lim(a);{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;X[0x3]=t1;}
{int t1=lim(b);X[0x2]=t1;}
goto L1337;
L1399:;{int t1=lim(a);fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;X[0x3]=t1;}
{{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{int t1=lim(b);X[0x2]=t1;}
goto L1353;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.n1=n1;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;n1=S.n1;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_1388_7(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 n1=S.n1;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc133b=0;int lc1357=0;
goto L1388;
L1337:;;
{int t1=X[atx(r2)];x0=t1;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=(r1+1)&0xffffff;r4=(r4+1)&0xffffff;x1=t2;y0=t4;}
{int t1=x1;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
lc133b=8;if(!lc133b)goto L1349;
L133d:;{int t1=X[atx(r2)];int t2=Y[aty(r4)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t1;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=(r1+1)&0xffffff;r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{int t1=x0;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2-1)&0xffffff;r4=(r4+1)&0xffffff;b=((i64)y0*x0<<9);fv=0;fz=fe=b;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(up(a));u32 t2=r5;int t3=lim(up(a));r5=wrap(r5,1,0x3ff);X[tox(t2)]=t1;Y[toy(r2)]=t3;}
{int t1=X[atx(r2)];int t2=Y[aty(r4)];fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;x0=t1;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=(r1+1)&0xffffff;r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x1=t2;y0=t4;}
{int t1=x1;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(up(b));u32 t2=r5;int t3=lim(up(b));r5=wrap(r5,1,0x3ff);X[tox(t2)]=t1;Y[toy(r2)]=t3;} E133b:if(--lc133b>0)goto L133d;
L1349:;{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r-1)&0xffffff;}r2=t2;X[tox(t2)]=t1;}
;
SPILL;return;
L1353:;;
{int t1=X[atx(r2)];x0=t1;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=(r1+1)&0xffffff;r4=(r4+1)&0xffffff;x1=t2;y0=t4;}
{int t1=x1;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
lc1357=8;if(!lc1357)goto L1367;
L1359:;{int t1=X[atx(r2)];int t2=Y[aty(r4)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t1;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=(r1+1)&0xffffff;r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,1);fz=fe=a;x0=t2;y0=t4;}
{int t1=x0;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2-1)&0xffffff;r4=(r4+1)&0xffffff;b=((i64)y0*x0<<9);fv=0;fz=fe=b;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(up(a));u32 t2=r5;int t3=lim(up(a));r5=wrap(r5,1,0x3ff);X[tox(t2)]=t1;Y[toy(r2)]=t3;}
{int t1=X[atx(r2)];int t2=Y[aty(r4)];fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;x0=t1;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=(r1+1)&0xffffff;r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;b=rnd(b,1);fz=fe=b;x1=t2;y0=t4;}
{int t1=x1;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(up(b));u32 t2=r5;int t3=lim(up(b));r5=wrap(r5,1,0x3ff);X[tox(t2)]=t1;Y[toy(r2)]=t3;} E1357:if(--lc1357>0)goto L1359;
L1367:;{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r-1)&0xffffff;}r2=t2;X[tox(t2)]=t1;}
;
SPILL;return;
L1388:;{a=(i64)(-196608)<<32;}
{x0=393216;}
{fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;x0=4194304;}
{if(a>=b){b=a;fc=0;}else fc=1;a=(i64)(4194304)<<32;}
{int t1=sx(n1);fv=__builtin_sub_overflow(a,((i64)y0*y0<<9),&a);fz=fe=a;r1=(t1)&0xffffff;}
{int t1=lim(b);y1=t1;}
{fv=__builtin_sub_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;x1=-2097152;}
{int t1=lim(b);b=((i64)x1<<32);y1=t1;}
{int t1=sx(n1);fv=__builtin_sub_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;r5=(t1)&0xffffff;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;r4=(1)&0xffffff;}
if((fz!=0&&(fz<0)==fv))goto L1399;
{int t1=y0;{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;X[0x1]=t1;}
{fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;}
{int t1=lim(a);{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;X[0x3]=t1;}
{int t1=lim(b);X[0x2]=t1;}
goto L1337;
L1399:;{int t1=lim(a);fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;X[0x3]=t1;}
{{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{int t1=lim(b);X[0x2]=t1;}
goto L1353;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.n1=n1;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;n1=S.n1;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_1388_8(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 n1=S.n1;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc133b=0;int lc1357=0;
goto L1388;
L1337:;;
{int t1=X[atx(r2)];x0=t1;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=wrap(r1,1,0xf);r4=(r4+1)&0xffffff;x1=t2;y0=t4;}
{int t1=x1;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
lc133b=8;if(!lc133b)goto L1349;
L133d:;{int t1=X[atx(r2)];int t2=Y[aty(r4)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t1;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=wrap(r1,1,0xf);r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{int t1=x0;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2-1)&0xffffff;r4=(r4+1)&0xffffff;b=((i64)y0*x0<<9);fv=0;fz=fe=b;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(up(a));u32 t2=r5;int t3=lim(up(a));r5=(r5+1)&0xffffff;X[tox(t2)]=t1;Y[toy(r2)]=t3;}
{int t1=X[atx(r2)];int t2=Y[aty(r4)];fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;x0=t1;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=wrap(r1,1,0xf);r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x1=t2;y0=t4;}
{int t1=x1;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(up(b));u32 t2=r5;int t3=lim(up(b));r5=(r5+1)&0xffffff;X[tox(t2)]=t1;Y[toy(r2)]=t3;} E133b:if(--lc133b>0)goto L133d;
L1349:;{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r-1)&0xffffff;}r2=t2;X[tox(t2)]=t1;}
;
SPILL;return;
L1353:;;
{int t1=X[atx(r2)];x0=t1;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=wrap(r1,1,0xf);r4=(r4+1)&0xffffff;x1=t2;y0=t4;}
{int t1=x1;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
lc1357=8;if(!lc1357)goto L1367;
L1359:;{int t1=X[atx(r2)];int t2=Y[aty(r4)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t1;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=wrap(r1,1,0xf);r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,1);fz=fe=a;x0=t2;y0=t4;}
{int t1=x0;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2-1)&0xffffff;r4=(r4+1)&0xffffff;b=((i64)y0*x0<<9);fv=0;fz=fe=b;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(up(a));u32 t2=r5;int t3=lim(up(a));r5=(r5+1)&0xffffff;X[tox(t2)]=t1;Y[toy(r2)]=t3;}
{int t1=X[atx(r2)];int t2=Y[aty(r4)];fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;x0=t1;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=wrap(r1,1,0xf);r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;b=rnd(b,1);fz=fe=b;x1=t2;y0=t4;}
{int t1=x1;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(up(b));u32 t2=r5;int t3=lim(up(b));r5=(r5+1)&0xffffff;X[tox(t2)]=t1;Y[toy(r2)]=t3;} E1357:if(--lc1357>0)goto L1359;
L1367:;{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r-1)&0xffffff;}r2=t2;X[tox(t2)]=t1;}
;
SPILL;return;
L1388:;{a=(i64)(-196608)<<32;}
{x0=393216;}
{fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;x0=4194304;}
{if(a>=b){b=a;fc=0;}else fc=1;a=(i64)(4194304)<<32;}
{int t1=sx(n1);fv=__builtin_sub_overflow(a,((i64)y0*y0<<9),&a);fz=fe=a;r1=(t1)&0xffffff;}
{int t1=lim(b);y1=t1;}
{fv=__builtin_sub_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;x1=-2097152;}
{int t1=lim(b);b=((i64)x1<<32);y1=t1;}
{int t1=sx(n1);fv=__builtin_sub_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;r5=(t1)&0xffffff;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;r4=(1)&0xffffff;}
if((fz!=0&&(fz<0)==fv))goto L1399;
{int t1=y0;{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;X[0x1]=t1;}
{fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;}
{int t1=lim(a);{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;X[0x3]=t1;}
{int t1=lim(b);X[0x2]=t1;}
goto L1337;
L1399:;{int t1=lim(a);fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;X[0x3]=t1;}
{{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{int t1=lim(b);X[0x2]=t1;}
goto L1353;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.n1=n1;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;n1=S.n1;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_1388_14(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 n1=S.n1;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc133b=0;int lc1357=0;
goto L1388;
L1337:;;
{int t1=X[atx(r2)];x0=t1;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=wrap(r1,1,0xf);r4=(r4+1)&0xffffff;x1=t2;y0=t4;}
{int t1=x1;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
lc133b=8;if(!lc133b)goto L1349;
L133d:;{int t1=X[atx(r2)];int t2=Y[aty(r4)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t1;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=wrap(r1,1,0xf);r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{int t1=x0;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2-1)&0xffffff;r4=(r4+1)&0xffffff;b=((i64)y0*x0<<9);fv=0;fz=fe=b;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(up(a));u32 t2=r5;int t3=lim(up(a));r5=wrap(r5,1,0x3ff);X[tox(t2)]=t1;Y[toy(r2)]=t3;}
{int t1=X[atx(r2)];int t2=Y[aty(r4)];fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;x0=t1;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=wrap(r1,1,0xf);r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x1=t2;y0=t4;}
{int t1=x1;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(up(b));u32 t2=r5;int t3=lim(up(b));r5=wrap(r5,1,0x3ff);X[tox(t2)]=t1;Y[toy(r2)]=t3;} E133b:if(--lc133b>0)goto L133d;
L1349:;{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r-1)&0xffffff;}r2=t2;X[tox(t2)]=t1;}
;
SPILL;return;
L1353:;;
{int t1=X[atx(r2)];x0=t1;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=wrap(r1,1,0xf);r4=(r4+1)&0xffffff;x1=t2;y0=t4;}
{int t1=x1;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
lc1357=8;if(!lc1357)goto L1367;
L1359:;{int t1=X[atx(r2)];int t2=Y[aty(r4)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t1;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=wrap(r1,1,0xf);r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,1);fz=fe=a;x0=t2;y0=t4;}
{int t1=x0;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2-1)&0xffffff;r4=(r4+1)&0xffffff;b=((i64)y0*x0<<9);fv=0;fz=fe=b;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(up(a));u32 t2=r5;int t3=lim(up(a));r5=wrap(r5,1,0x3ff);X[tox(t2)]=t1;Y[toy(r2)]=t3;}
{int t1=X[atx(r2)];int t2=Y[aty(r4)];fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;x0=t1;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=wrap(r1,1,0xf);r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;b=rnd(b,1);fz=fe=b;x1=t2;y0=t4;}
{int t1=x1;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(up(b));u32 t2=r5;int t3=lim(up(b));r5=wrap(r5,1,0x3ff);X[tox(t2)]=t1;Y[toy(r2)]=t3;} E1357:if(--lc1357>0)goto L1359;
L1367:;{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r-1)&0xffffff;}r2=t2;X[tox(t2)]=t1;}
;
SPILL;return;
L1388:;{a=(i64)(-196608)<<32;}
{x0=393216;}
{fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;x0=4194304;}
{if(a>=b){b=a;fc=0;}else fc=1;a=(i64)(4194304)<<32;}
{int t1=sx(n1);fv=__builtin_sub_overflow(a,((i64)y0*y0<<9),&a);fz=fe=a;r1=(t1)&0xffffff;}
{int t1=lim(b);y1=t1;}
{fv=__builtin_sub_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;x1=-2097152;}
{int t1=lim(b);b=((i64)x1<<32);y1=t1;}
{int t1=sx(n1);fv=__builtin_sub_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;r5=(t1)&0xffffff;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;r4=(1)&0xffffff;}
if((fz!=0&&(fz<0)==fv))goto L1399;
{int t1=y0;{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;X[0x1]=t1;}
{fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;}
{int t1=lim(a);{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;X[0x3]=t1;}
{int t1=lim(b);X[0x2]=t1;}
goto L1337;
L1399:;{int t1=lim(a);fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;X[0x3]=t1;}
{{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{int t1=lim(b);X[0x2]=t1;}
goto L1353;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.r7=r7;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;r7=S.r7;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_139e(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc133b=0;int lc1357=0;
goto L139e;
L1337:;;
{int t1=X[atx(r2)];x0=t1;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=(r1+1)&0xffffff;r4=(r4+1)&0xffffff;x1=t2;y0=t4;}
{int t1=x1;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
lc133b=8;if(!lc133b)goto L1349;
L133d:;{int t1=X[atx(r2)];int t2=Y[aty(r4)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t1;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=(r1+1)&0xffffff;r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{int t1=x0;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2-1)&0xffffff;r4=(r4+1)&0xffffff;b=((i64)y0*x0<<9);fv=0;fz=fe=b;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(up(a));u32 t2=r5;int t3=lim(up(a));r5=(r5+1)&0xffffff;X[tox(t2)]=t1;Y[toy(r2)]=t3;}
{int t1=X[atx(r2)];int t2=Y[aty(r4)];fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;x0=t1;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=(r1+1)&0xffffff;r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x1=t2;y0=t4;}
{int t1=x1;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(up(b));u32 t2=r5;int t3=lim(up(b));r5=(r5+1)&0xffffff;X[tox(t2)]=t1;Y[toy(r2)]=t3;} E133b:if(--lc133b>0)goto L133d;
L1349:;{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r-1)&0xffffff;}r2=t2;X[tox(t2)]=t1;}
;
SPILL;return;
L1353:;;
{int t1=X[atx(r2)];x0=t1;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=(r1+1)&0xffffff;r4=(r4+1)&0xffffff;x1=t2;y0=t4;}
{int t1=x1;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
lc1357=8;if(!lc1357)goto L1367;
L1359:;{int t1=X[atx(r2)];int t2=Y[aty(r4)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t1;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=(r1+1)&0xffffff;r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,1);fz=fe=a;x0=t2;y0=t4;}
{int t1=x0;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2-1)&0xffffff;r4=(r4+1)&0xffffff;b=((i64)y0*x0<<9);fv=0;fz=fe=b;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(up(a));u32 t2=r5;int t3=lim(up(a));r5=(r5+1)&0xffffff;X[tox(t2)]=t1;Y[toy(r2)]=t3;}
{int t1=X[atx(r2)];int t2=Y[aty(r4)];fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;x0=t1;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=(r1+1)&0xffffff;r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;b=rnd(b,1);fz=fe=b;x1=t2;y0=t4;}
{int t1=x1;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(up(b));u32 t2=r5;int t3=lim(up(b));r5=(r5+1)&0xffffff;X[tox(t2)]=t1;Y[toy(r2)]=t3;} E1357:if(--lc1357>0)goto L1359;
L1367:;{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r-1)&0xffffff;}r2=t2;X[tox(t2)]=t1;}
;
SPILL;return;
L139e:;{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;b=0;fz=fe=0;fv=0;a=(i64)(t2)<<32;}
{{i64 s=a;int n=17;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)2612<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{int t1=lim(b);Y[0x3]=t1;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r0=(t1)&0xffffff;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7-1)&0xffffff;{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;y0=t2;}
{y1=4325376;}
{b=-((i64)y1*y0<<9);fv=0;fz=fe=b;y1=4063232;}
{int t1=sx(a>>8);{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x0=t1;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+1)&0xffffff;y1=t2;}
{int t1=Y[aty(r0)];a=((i64)y1<<32);y0=t1;}
{int t1=lim(b);int t2=Y[aty(r7)];fv=__builtin_sub_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;x1=t1;y1=t2;}
{fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;b=(i64)(-196608)<<32;}
{x0=393216;}
{int t1=lim(a);a=((i64)x1<<32);y0=t1;}
{fv=__builtin_add_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;x0=4194304;}
{if(a>=b){b=a;fc=0;}else fc=1;a=(i64)(4194304)<<32;}
{int t1=y0;fv=__builtin_sub_overflow(a,((i64)y0*y0<<9),&a);fz=fe=a;Y[0x1]=t1;}
{int t1=lim(b);y1=t1;}
{fv=__builtin_sub_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;x1=-8388608;}
{int t1=lim(b);b=((i64)x1*y0<<9);fv=0;fz=fe=b;y1=t1;}
{int t1=sx(r1);fv=__builtin_sub_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;r5=(t1)&0xffffff;}
{int t1=lim(b);{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;Y[0x2]=t1;}
if((fz!=0&&(fz<0)==fv))goto L13be;
{{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;b=(i64)(-2097152)<<32;}
{fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;r4=(1)&0xffffff;}
{int t1=lim(a);{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;X[0x3]=t1;}
{int t1=lim(b);X[0x2]=t1;}
goto L1337;
L13be:;{b=(i64)(-2097152)<<32;}
{fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;r4=(1)&0xffffff;}
{int t1=lim(a);{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;X[0x3]=t1;}
{int t1=lim(b);X[0x2]=t1;}
goto L1353;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.r7=r7;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;r7=S.r7;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_139e_7(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc133b=0;int lc1357=0;
goto L139e;
L1337:;;
{int t1=X[atx(r2)];x0=t1;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=(r1+1)&0xffffff;r4=(r4+1)&0xffffff;x1=t2;y0=t4;}
{int t1=x1;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
lc133b=8;if(!lc133b)goto L1349;
L133d:;{int t1=X[atx(r2)];int t2=Y[aty(r4)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t1;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=(r1+1)&0xffffff;r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{int t1=x0;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2-1)&0xffffff;r4=(r4+1)&0xffffff;b=((i64)y0*x0<<9);fv=0;fz=fe=b;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(up(a));u32 t2=r5;int t3=lim(up(a));r5=wrap(r5,1,0x3ff);X[tox(t2)]=t1;Y[toy(r2)]=t3;}
{int t1=X[atx(r2)];int t2=Y[aty(r4)];fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;x0=t1;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=(r1+1)&0xffffff;r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x1=t2;y0=t4;}
{int t1=x1;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(up(b));u32 t2=r5;int t3=lim(up(b));r5=wrap(r5,1,0x3ff);X[tox(t2)]=t1;Y[toy(r2)]=t3;} E133b:if(--lc133b>0)goto L133d;
L1349:;{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r-1)&0xffffff;}r2=t2;X[tox(t2)]=t1;}
;
SPILL;return;
L1353:;;
{int t1=X[atx(r2)];x0=t1;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=(r1+1)&0xffffff;r4=(r4+1)&0xffffff;x1=t2;y0=t4;}
{int t1=x1;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
lc1357=8;if(!lc1357)goto L1367;
L1359:;{int t1=X[atx(r2)];int t2=Y[aty(r4)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t1;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=(r1+1)&0xffffff;r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,1);fz=fe=a;x0=t2;y0=t4;}
{int t1=x0;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2-1)&0xffffff;r4=(r4+1)&0xffffff;b=((i64)y0*x0<<9);fv=0;fz=fe=b;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(up(a));u32 t2=r5;int t3=lim(up(a));r5=wrap(r5,1,0x3ff);X[tox(t2)]=t1;Y[toy(r2)]=t3;}
{int t1=X[atx(r2)];int t2=Y[aty(r4)];fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;x0=t1;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=(r1+1)&0xffffff;r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;b=rnd(b,1);fz=fe=b;x1=t2;y0=t4;}
{int t1=x1;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(up(b));u32 t2=r5;int t3=lim(up(b));r5=wrap(r5,1,0x3ff);X[tox(t2)]=t1;Y[toy(r2)]=t3;} E1357:if(--lc1357>0)goto L1359;
L1367:;{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r-1)&0xffffff;}r2=t2;X[tox(t2)]=t1;}
;
SPILL;return;
L139e:;{u32 t1=r7;int t2=Y[aty(t1)];r7=wrap(r7,1,0x3ff);b=0;fz=fe=0;fv=0;a=(i64)(t2)<<32;}
{{i64 s=a;int n=17;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)2612<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{int t1=lim(b);Y[0x3]=t1;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r0=(t1)&0xffffff;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=wrap(r7,-1,0x3ff);{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;y0=t2;}
{y1=4325376;}
{b=-((i64)y1*y0<<9);fv=0;fz=fe=b;y1=4063232;}
{int t1=sx(a>>8);{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x0=t1;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+1)&0xffffff;y1=t2;}
{int t1=Y[aty(r0)];a=((i64)y1<<32);y0=t1;}
{int t1=lim(b);int t2=Y[aty(r7)];fv=__builtin_sub_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;x1=t1;y1=t2;}
{fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;b=(i64)(-196608)<<32;}
{x0=393216;}
{int t1=lim(a);a=((i64)x1<<32);y0=t1;}
{fv=__builtin_add_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;x0=4194304;}
{if(a>=b){b=a;fc=0;}else fc=1;a=(i64)(4194304)<<32;}
{int t1=y0;fv=__builtin_sub_overflow(a,((i64)y0*y0<<9),&a);fz=fe=a;Y[0x1]=t1;}
{int t1=lim(b);y1=t1;}
{fv=__builtin_sub_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;x1=-8388608;}
{int t1=lim(b);b=((i64)x1*y0<<9);fv=0;fz=fe=b;y1=t1;}
{int t1=sx(r1);fv=__builtin_sub_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;r5=(t1)&0xffffff;}
{int t1=lim(b);{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;Y[0x2]=t1;}
if((fz!=0&&(fz<0)==fv))goto L13be;
{{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;b=(i64)(-2097152)<<32;}
{fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;r4=(1)&0xffffff;}
{int t1=lim(a);{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;X[0x3]=t1;}
{int t1=lim(b);X[0x2]=t1;}
goto L1337;
L13be:;{b=(i64)(-2097152)<<32;}
{fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;r4=(1)&0xffffff;}
{int t1=lim(a);{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;X[0x3]=t1;}
{int t1=lim(b);X[0x2]=t1;}
goto L1353;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.r7=r7;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;r7=S.r7;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_139e_8(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc133b=0;int lc1357=0;
goto L139e;
L1337:;;
{int t1=X[atx(r2)];x0=t1;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=wrap(r1,1,0xf);r4=(r4+1)&0xffffff;x1=t2;y0=t4;}
{int t1=x1;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
lc133b=8;if(!lc133b)goto L1349;
L133d:;{int t1=X[atx(r2)];int t2=Y[aty(r4)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t1;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=wrap(r1,1,0xf);r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{int t1=x0;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2-1)&0xffffff;r4=(r4+1)&0xffffff;b=((i64)y0*x0<<9);fv=0;fz=fe=b;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(up(a));u32 t2=r5;int t3=lim(up(a));r5=(r5+1)&0xffffff;X[tox(t2)]=t1;Y[toy(r2)]=t3;}
{int t1=X[atx(r2)];int t2=Y[aty(r4)];fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;x0=t1;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=wrap(r1,1,0xf);r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x1=t2;y0=t4;}
{int t1=x1;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(up(b));u32 t2=r5;int t3=lim(up(b));r5=(r5+1)&0xffffff;X[tox(t2)]=t1;Y[toy(r2)]=t3;} E133b:if(--lc133b>0)goto L133d;
L1349:;{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r-1)&0xffffff;}r2=t2;X[tox(t2)]=t1;}
;
SPILL;return;
L1353:;;
{int t1=X[atx(r2)];x0=t1;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=wrap(r1,1,0xf);r4=(r4+1)&0xffffff;x1=t2;y0=t4;}
{int t1=x1;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
lc1357=8;if(!lc1357)goto L1367;
L1359:;{int t1=X[atx(r2)];int t2=Y[aty(r4)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t1;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=wrap(r1,1,0xf);r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,1);fz=fe=a;x0=t2;y0=t4;}
{int t1=x0;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2-1)&0xffffff;r4=(r4+1)&0xffffff;b=((i64)y0*x0<<9);fv=0;fz=fe=b;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(up(a));u32 t2=r5;int t3=lim(up(a));r5=(r5+1)&0xffffff;X[tox(t2)]=t1;Y[toy(r2)]=t3;}
{int t1=X[atx(r2)];int t2=Y[aty(r4)];fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;x0=t1;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=wrap(r1,1,0xf);r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;b=rnd(b,1);fz=fe=b;x1=t2;y0=t4;}
{int t1=x1;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(up(b));u32 t2=r5;int t3=lim(up(b));r5=(r5+1)&0xffffff;X[tox(t2)]=t1;Y[toy(r2)]=t3;} E1357:if(--lc1357>0)goto L1359;
L1367:;{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r-1)&0xffffff;}r2=t2;X[tox(t2)]=t1;}
;
SPILL;return;
L139e:;{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;b=0;fz=fe=0;fv=0;a=(i64)(t2)<<32;}
{{i64 s=a;int n=17;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)2612<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{int t1=lim(b);Y[0x3]=t1;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r0=(t1)&0xffffff;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7-1)&0xffffff;{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;y0=t2;}
{y1=4325376;}
{b=-((i64)y1*y0<<9);fv=0;fz=fe=b;y1=4063232;}
{int t1=sx(a>>8);{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x0=t1;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+1)&0xffffff;y1=t2;}
{int t1=Y[aty(r0)];a=((i64)y1<<32);y0=t1;}
{int t1=lim(b);int t2=Y[aty(r7)];fv=__builtin_sub_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;x1=t1;y1=t2;}
{fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;b=(i64)(-196608)<<32;}
{x0=393216;}
{int t1=lim(a);a=((i64)x1<<32);y0=t1;}
{fv=__builtin_add_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;x0=4194304;}
{if(a>=b){b=a;fc=0;}else fc=1;a=(i64)(4194304)<<32;}
{int t1=y0;fv=__builtin_sub_overflow(a,((i64)y0*y0<<9),&a);fz=fe=a;Y[0x1]=t1;}
{int t1=lim(b);y1=t1;}
{fv=__builtin_sub_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;x1=-8388608;}
{int t1=lim(b);b=((i64)x1*y0<<9);fv=0;fz=fe=b;y1=t1;}
{int t1=sx(r1);fv=__builtin_sub_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;r5=(t1)&0xffffff;}
{int t1=lim(b);{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;Y[0x2]=t1;}
if((fz!=0&&(fz<0)==fv))goto L13be;
{{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;b=(i64)(-2097152)<<32;}
{fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;r4=(1)&0xffffff;}
{int t1=lim(a);{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;X[0x3]=t1;}
{int t1=lim(b);X[0x2]=t1;}
goto L1337;
L13be:;{b=(i64)(-2097152)<<32;}
{fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;r4=(1)&0xffffff;}
{int t1=lim(a);{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;X[0x3]=t1;}
{int t1=lim(b);X[0x2]=t1;}
goto L1353;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.r7=r7;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;r7=S.r7;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_139e_14(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc133b=0;int lc1357=0;
goto L139e;
L1337:;;
{int t1=X[atx(r2)];x0=t1;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=wrap(r1,1,0xf);r4=(r4+1)&0xffffff;x1=t2;y0=t4;}
{int t1=x1;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
lc133b=8;if(!lc133b)goto L1349;
L133d:;{int t1=X[atx(r2)];int t2=Y[aty(r4)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t1;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=wrap(r1,1,0xf);r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{int t1=x0;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2-1)&0xffffff;r4=(r4+1)&0xffffff;b=((i64)y0*x0<<9);fv=0;fz=fe=b;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(up(a));u32 t2=r5;int t3=lim(up(a));r5=wrap(r5,1,0x3ff);X[tox(t2)]=t1;Y[toy(r2)]=t3;}
{int t1=X[atx(r2)];int t2=Y[aty(r4)];fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;x0=t1;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=wrap(r1,1,0xf);r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x1=t2;y0=t4;}
{int t1=x1;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(up(b));u32 t2=r5;int t3=lim(up(b));r5=wrap(r5,1,0x3ff);X[tox(t2)]=t1;Y[toy(r2)]=t3;} E133b:if(--lc133b>0)goto L133d;
L1349:;{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r-1)&0xffffff;}r2=t2;X[tox(t2)]=t1;}
;
SPILL;return;
L1353:;;
{int t1=X[atx(r2)];x0=t1;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=wrap(r1,1,0xf);r4=(r4+1)&0xffffff;x1=t2;y0=t4;}
{int t1=x1;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
lc1357=8;if(!lc1357)goto L1367;
L1359:;{int t1=X[atx(r2)];int t2=Y[aty(r4)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t1;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=wrap(r1,1,0xf);r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,1);fz=fe=a;x0=t2;y0=t4;}
{int t1=x0;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2-1)&0xffffff;r4=(r4+1)&0xffffff;b=((i64)y0*x0<<9);fv=0;fz=fe=b;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(up(a));u32 t2=r5;int t3=lim(up(a));r5=wrap(r5,1,0x3ff);X[tox(t2)]=t1;Y[toy(r2)]=t3;}
{int t1=X[atx(r2)];int t2=Y[aty(r4)];fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;x0=t1;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=wrap(r1,1,0xf);r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;b=rnd(b,1);fz=fe=b;x1=t2;y0=t4;}
{int t1=x1;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(up(b));u32 t2=r5;int t3=lim(up(b));r5=wrap(r5,1,0x3ff);X[tox(t2)]=t1;Y[toy(r2)]=t3;} E1357:if(--lc1357>0)goto L1359;
L1367:;{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r-1)&0xffffff;}r2=t2;X[tox(t2)]=t1;}
;
SPILL;return;
L139e:;{u32 t1=r7;int t2=Y[aty(t1)];r7=wrap(r7,1,0x3ff);b=0;fz=fe=0;fv=0;a=(i64)(t2)<<32;}
{{i64 s=a;int n=17;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)2612<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{int t1=lim(b);Y[0x3]=t1;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r0=(t1)&0xffffff;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=wrap(r7,-1,0x3ff);{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;y0=t2;}
{y1=4325376;}
{b=-((i64)y1*y0<<9);fv=0;fz=fe=b;y1=4063232;}
{int t1=sx(a>>8);{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x0=t1;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+1)&0xffffff;y1=t2;}
{int t1=Y[aty(r0)];a=((i64)y1<<32);y0=t1;}
{int t1=lim(b);int t2=Y[aty(r7)];fv=__builtin_sub_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;x1=t1;y1=t2;}
{fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;b=(i64)(-196608)<<32;}
{x0=393216;}
{int t1=lim(a);a=((i64)x1<<32);y0=t1;}
{fv=__builtin_add_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;x0=4194304;}
{if(a>=b){b=a;fc=0;}else fc=1;a=(i64)(4194304)<<32;}
{int t1=y0;fv=__builtin_sub_overflow(a,((i64)y0*y0<<9),&a);fz=fe=a;Y[0x1]=t1;}
{int t1=lim(b);y1=t1;}
{fv=__builtin_sub_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;x1=-8388608;}
{int t1=lim(b);b=((i64)x1*y0<<9);fv=0;fz=fe=b;y1=t1;}
{int t1=sx(r1);fv=__builtin_sub_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;r5=(t1)&0xffffff;}
{int t1=lim(b);{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;Y[0x2]=t1;}
if((fz!=0&&(fz<0)==fv))goto L13be;
{{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;b=(i64)(-2097152)<<32;}
{fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;r4=(1)&0xffffff;}
{int t1=lim(a);{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;X[0x3]=t1;}
{int t1=lim(b);X[0x2]=t1;}
goto L1337;
L13be:;{b=(i64)(-2097152)<<32;}
{fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;r4=(1)&0xffffff;}
{int t1=lim(a);{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;X[0x3]=t1;}
{int t1=lim(b);X[0x2]=t1;}
goto L1353;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n1=n1;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n1=S.n1;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_13c4(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n1=S.n1;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc133b=0;int lc1357=0;
goto L13c4;
L1337:;;
{int t1=X[atx(r2)];x0=t1;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=(r1+1)&0xffffff;r4=(r4+1)&0xffffff;x1=t2;y0=t4;}
{int t1=x1;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
lc133b=8;if(!lc133b)goto L1349;
L133d:;{int t1=X[atx(r2)];int t2=Y[aty(r4)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t1;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=(r1+1)&0xffffff;r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{int t1=x0;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2-1)&0xffffff;r4=(r4+1)&0xffffff;b=((i64)y0*x0<<9);fv=0;fz=fe=b;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(up(a));u32 t2=r5;int t3=lim(up(a));r5=(r5+1)&0xffffff;X[tox(t2)]=t1;Y[toy(r2)]=t3;}
{int t1=X[atx(r2)];int t2=Y[aty(r4)];fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;x0=t1;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=(r1+1)&0xffffff;r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x1=t2;y0=t4;}
{int t1=x1;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(up(b));u32 t2=r5;int t3=lim(up(b));r5=(r5+1)&0xffffff;X[tox(t2)]=t1;Y[toy(r2)]=t3;} E133b:if(--lc133b>0)goto L133d;
L1349:;{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r-1)&0xffffff;}r2=t2;X[tox(t2)]=t1;}
;
SPILL;return;
L1353:;;
{int t1=X[atx(r2)];x0=t1;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=(r1+1)&0xffffff;r4=(r4+1)&0xffffff;x1=t2;y0=t4;}
{int t1=x1;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
lc1357=8;if(!lc1357)goto L1367;
L1359:;{int t1=X[atx(r2)];int t2=Y[aty(r4)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t1;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=(r1+1)&0xffffff;r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,1);fz=fe=a;x0=t2;y0=t4;}
{int t1=x0;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2-1)&0xffffff;r4=(r4+1)&0xffffff;b=((i64)y0*x0<<9);fv=0;fz=fe=b;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(up(a));u32 t2=r5;int t3=lim(up(a));r5=(r5+1)&0xffffff;X[tox(t2)]=t1;Y[toy(r2)]=t3;}
{int t1=X[atx(r2)];int t2=Y[aty(r4)];fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;x0=t1;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=(r1+1)&0xffffff;r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;b=rnd(b,1);fz=fe=b;x1=t2;y0=t4;}
{int t1=x1;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(up(b));u32 t2=r5;int t3=lim(up(b));r5=(r5+1)&0xffffff;X[tox(t2)]=t1;Y[toy(r2)]=t3;} E1357:if(--lc1357>0)goto L1359;
L1367:;{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r-1)&0xffffff;}r2=t2;X[tox(t2)]=t1;}
;
SPILL;return;
L13c4:;{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;b=0;fz=fe=0;fv=0;a=(i64)(t2)<<32;}
{{i64 s=a;int n=17;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)2612<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r0=(t1)&0xffffff;}
{int t1=sx(r1);{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;n1=(t1)&0xffffff;}
{int t1=sx(a>>8);x0=t1;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+1)&0xffffff;a=0;fz=fe=0;fv=0;y1=t2;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+n0)&0xffffff;{u64 q=((i64)y1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;y0=t2;}
{fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;r4=(1)&0xffffff;}
{fv=__builtin_sub_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;b=(i64)(-7340032)<<32;}
{if(a>=b){b=a;fc=0;}else fc=1;a=(i64)(4194304)<<32;}
{fv=b==INT64_MIN;b=(i64)(0-(u64)b);fz=fe=b;y1=-8388608;}
{{u64 q=b;fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=2097152;}
{int t1=lim(b);{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;y0=t1;}
{int t1=lim(b);fv=__builtin_sub_overflow(b,((i64)y0*y0<<9),&b);fz=fe=b;X[0x1]=t1;}
{int t1=lim(a);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;X[0x3]=t1;}
{int t1=sx(r1);{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;r5=(t1)&0xffffff;}
{int t1=y0;a=((i64)y0<<32);Y[0x1]=t1;}
{int t1=lim(b);fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a;X[0x2]=t1;}
{int t1=lim(a);b=0;fz=fe=0;fv=0;Y[0x2]=t1;}
{int t1=lim(b);Y[0x3]=t1;}
{SPILL;f_1337(S);FILL;}
{u32 t1=r2;int t2=X[atx(t1)];u32 t3=r7;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r7=(r7-1)&0xffffff;a=(i64)(t2)<<32;y0=t4;}
{y1=4325376;}
{b=-((i64)y1*y0<<9);fv=0;fz=fe=b;y1=4063232;}
{int t1=X[0x1];{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;y0=t1;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r2;int t2=X[atx(t1)];int t3=Y[aty(r7)];r2=(r2+1)&0xffffff;a=(i64)(t2)<<32;y1=t3;}
{a=(i64)(-8388608)<<32;}
{{u64 q=((i64)y1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=8323072;}
{fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;x0=4194304;}
{if(a>=b){b=a;fc=0;}else fc=1;a=(i64)(4194304)<<32;}
{int t1=sx(n1);fv=__builtin_sub_overflow(a,((i64)y0*y0<<9),&a);fz=fe=a;r1=(t1)&0xffffff;}
{int t1=lim(b);y1=t1;}
{fv=__builtin_sub_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;x1=-2097152;}
{int t1=lim(b);b=((i64)x1<<32);y1=t1;}
{int t1=sx(n1);fv=__builtin_sub_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;r5=(t1)&0xffffff;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;r4=(1)&0xffffff;}
if((fz!=0&&(fz<0)==fv))goto L1454;
{{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;}
{int t1=lim(a);{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;X[0x3]=t1;}
{int t1=lim(b);X[0x2]=t1;}
goto L1337;
L1454:;{int t1=lim(a);fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;X[0x3]=t1;}
{{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{int t1=lim(b);X[0x2]=t1;}
goto L1353;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n1=n1;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n1=S.n1;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_13c4_7(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n1=S.n1;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc133b=0;int lc1357=0;
goto L13c4;
L1337:;;
{int t1=X[atx(r2)];x0=t1;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=(r1+1)&0xffffff;r4=(r4+1)&0xffffff;x1=t2;y0=t4;}
{int t1=x1;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
lc133b=8;if(!lc133b)goto L1349;
L133d:;{int t1=X[atx(r2)];int t2=Y[aty(r4)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t1;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=(r1+1)&0xffffff;r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{int t1=x0;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2-1)&0xffffff;r4=(r4+1)&0xffffff;b=((i64)y0*x0<<9);fv=0;fz=fe=b;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(up(a));u32 t2=r5;int t3=lim(up(a));r5=wrap(r5,1,0x3ff);X[tox(t2)]=t1;Y[toy(r2)]=t3;}
{int t1=X[atx(r2)];int t2=Y[aty(r4)];fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;x0=t1;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=(r1+1)&0xffffff;r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x1=t2;y0=t4;}
{int t1=x1;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(up(b));u32 t2=r5;int t3=lim(up(b));r5=wrap(r5,1,0x3ff);X[tox(t2)]=t1;Y[toy(r2)]=t3;} E133b:if(--lc133b>0)goto L133d;
L1349:;{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r-1)&0xffffff;}r2=t2;X[tox(t2)]=t1;}
;
SPILL;return;
L1353:;;
{int t1=X[atx(r2)];x0=t1;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=(r1+1)&0xffffff;r4=(r4+1)&0xffffff;x1=t2;y0=t4;}
{int t1=x1;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
lc1357=8;if(!lc1357)goto L1367;
L1359:;{int t1=X[atx(r2)];int t2=Y[aty(r4)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t1;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=(r1+1)&0xffffff;r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,1);fz=fe=a;x0=t2;y0=t4;}
{int t1=x0;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2-1)&0xffffff;r4=(r4+1)&0xffffff;b=((i64)y0*x0<<9);fv=0;fz=fe=b;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(up(a));u32 t2=r5;int t3=lim(up(a));r5=wrap(r5,1,0x3ff);X[tox(t2)]=t1;Y[toy(r2)]=t3;}
{int t1=X[atx(r2)];int t2=Y[aty(r4)];fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;x0=t1;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=(r1+1)&0xffffff;r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;b=rnd(b,1);fz=fe=b;x1=t2;y0=t4;}
{int t1=x1;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(up(b));u32 t2=r5;int t3=lim(up(b));r5=wrap(r5,1,0x3ff);X[tox(t2)]=t1;Y[toy(r2)]=t3;} E1357:if(--lc1357>0)goto L1359;
L1367:;{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r-1)&0xffffff;}r2=t2;X[tox(t2)]=t1;}
;
SPILL;return;
L13c4:;{u32 t1=r7;int t2=Y[aty(t1)];r7=wrap(r7,1,0x3ff);b=0;fz=fe=0;fv=0;a=(i64)(t2)<<32;}
{{i64 s=a;int n=17;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)2612<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r0=(t1)&0xffffff;}
{int t1=sx(r1);{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;n1=(t1)&0xffffff;}
{int t1=sx(a>>8);x0=t1;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+1)&0xffffff;a=0;fz=fe=0;fv=0;y1=t2;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+n0)&0xffffff;{u64 q=((i64)y1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;y0=t2;}
{fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;r4=(1)&0xffffff;}
{fv=__builtin_sub_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;b=(i64)(-7340032)<<32;}
{if(a>=b){b=a;fc=0;}else fc=1;a=(i64)(4194304)<<32;}
{fv=b==INT64_MIN;b=(i64)(0-(u64)b);fz=fe=b;y1=-8388608;}
{{u64 q=b;fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=2097152;}
{int t1=lim(b);{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;y0=t1;}
{int t1=lim(b);fv=__builtin_sub_overflow(b,((i64)y0*y0<<9),&b);fz=fe=b;X[0x1]=t1;}
{int t1=lim(a);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;X[0x3]=t1;}
{int t1=sx(r1);{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;r5=(t1)&0xffffff;}
{int t1=y0;a=((i64)y0<<32);Y[0x1]=t1;}
{int t1=lim(b);fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a;X[0x2]=t1;}
{int t1=lim(a);b=0;fz=fe=0;fv=0;Y[0x2]=t1;}
{int t1=lim(b);Y[0x3]=t1;}
{SPILL;f_1337_7(S);FILL;}
{u32 t1=r2;int t2=X[atx(t1)];u32 t3=r7;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r7=wrap(r7,-1,0x3ff);a=(i64)(t2)<<32;y0=t4;}
{y1=4325376;}
{b=-((i64)y1*y0<<9);fv=0;fz=fe=b;y1=4063232;}
{int t1=X[0x1];{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;y0=t1;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r2;int t2=X[atx(t1)];int t3=Y[aty(r7)];r2=(r2+1)&0xffffff;a=(i64)(t2)<<32;y1=t3;}
{a=(i64)(-8388608)<<32;}
{{u64 q=((i64)y1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=8323072;}
{fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;x0=4194304;}
{if(a>=b){b=a;fc=0;}else fc=1;a=(i64)(4194304)<<32;}
{int t1=sx(n1);fv=__builtin_sub_overflow(a,((i64)y0*y0<<9),&a);fz=fe=a;r1=(t1)&0xffffff;}
{int t1=lim(b);y1=t1;}
{fv=__builtin_sub_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;x1=-2097152;}
{int t1=lim(b);b=((i64)x1<<32);y1=t1;}
{int t1=sx(n1);fv=__builtin_sub_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;r5=(t1)&0xffffff;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;r4=(1)&0xffffff;}
if((fz!=0&&(fz<0)==fv))goto L1454;
{{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;}
{int t1=lim(a);{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;X[0x3]=t1;}
{int t1=lim(b);X[0x2]=t1;}
goto L1337;
L1454:;{int t1=lim(a);fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;X[0x3]=t1;}
{{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{int t1=lim(b);X[0x2]=t1;}
goto L1353;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n1=n1;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n1=S.n1;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_13c4_8(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n1=S.n1;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc133b=0;int lc1357=0;
goto L13c4;
L1337:;;
{int t1=X[atx(r2)];x0=t1;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=wrap(r1,1,0xf);r4=(r4+1)&0xffffff;x1=t2;y0=t4;}
{int t1=x1;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
lc133b=8;if(!lc133b)goto L1349;
L133d:;{int t1=X[atx(r2)];int t2=Y[aty(r4)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t1;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=wrap(r1,1,0xf);r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{int t1=x0;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2-1)&0xffffff;r4=(r4+1)&0xffffff;b=((i64)y0*x0<<9);fv=0;fz=fe=b;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(up(a));u32 t2=r5;int t3=lim(up(a));r5=(r5+1)&0xffffff;X[tox(t2)]=t1;Y[toy(r2)]=t3;}
{int t1=X[atx(r2)];int t2=Y[aty(r4)];fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;x0=t1;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=wrap(r1,1,0xf);r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x1=t2;y0=t4;}
{int t1=x1;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(up(b));u32 t2=r5;int t3=lim(up(b));r5=(r5+1)&0xffffff;X[tox(t2)]=t1;Y[toy(r2)]=t3;} E133b:if(--lc133b>0)goto L133d;
L1349:;{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r-1)&0xffffff;}r2=t2;X[tox(t2)]=t1;}
;
SPILL;return;
L1353:;;
{int t1=X[atx(r2)];x0=t1;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=wrap(r1,1,0xf);r4=(r4+1)&0xffffff;x1=t2;y0=t4;}
{int t1=x1;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
lc1357=8;if(!lc1357)goto L1367;
L1359:;{int t1=X[atx(r2)];int t2=Y[aty(r4)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t1;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=wrap(r1,1,0xf);r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,1);fz=fe=a;x0=t2;y0=t4;}
{int t1=x0;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2-1)&0xffffff;r4=(r4+1)&0xffffff;b=((i64)y0*x0<<9);fv=0;fz=fe=b;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(up(a));u32 t2=r5;int t3=lim(up(a));r5=(r5+1)&0xffffff;X[tox(t2)]=t1;Y[toy(r2)]=t3;}
{int t1=X[atx(r2)];int t2=Y[aty(r4)];fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;x0=t1;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=wrap(r1,1,0xf);r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;b=rnd(b,1);fz=fe=b;x1=t2;y0=t4;}
{int t1=x1;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(up(b));u32 t2=r5;int t3=lim(up(b));r5=(r5+1)&0xffffff;X[tox(t2)]=t1;Y[toy(r2)]=t3;} E1357:if(--lc1357>0)goto L1359;
L1367:;{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r-1)&0xffffff;}r2=t2;X[tox(t2)]=t1;}
;
SPILL;return;
L13c4:;{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;b=0;fz=fe=0;fv=0;a=(i64)(t2)<<32;}
{{i64 s=a;int n=17;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)2612<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r0=(t1)&0xffffff;}
{int t1=sx(r1);{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;n1=(t1)&0xffffff;}
{int t1=sx(a>>8);x0=t1;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+1)&0xffffff;a=0;fz=fe=0;fv=0;y1=t2;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+n0)&0xffffff;{u64 q=((i64)y1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;y0=t2;}
{fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;r4=(1)&0xffffff;}
{fv=__builtin_sub_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;b=(i64)(-7340032)<<32;}
{if(a>=b){b=a;fc=0;}else fc=1;a=(i64)(4194304)<<32;}
{fv=b==INT64_MIN;b=(i64)(0-(u64)b);fz=fe=b;y1=-8388608;}
{{u64 q=b;fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=2097152;}
{int t1=lim(b);{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;y0=t1;}
{int t1=lim(b);fv=__builtin_sub_overflow(b,((i64)y0*y0<<9),&b);fz=fe=b;X[0x1]=t1;}
{int t1=lim(a);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;X[0x3]=t1;}
{int t1=sx(r1);{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;r5=(t1)&0xffffff;}
{int t1=y0;a=((i64)y0<<32);Y[0x1]=t1;}
{int t1=lim(b);fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a;X[0x2]=t1;}
{int t1=lim(a);b=0;fz=fe=0;fv=0;Y[0x2]=t1;}
{int t1=lim(b);Y[0x3]=t1;}
{SPILL;f_1337_8(S);FILL;}
{u32 t1=r2;int t2=X[atx(t1)];u32 t3=r7;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r7=(r7-1)&0xffffff;a=(i64)(t2)<<32;y0=t4;}
{y1=4325376;}
{b=-((i64)y1*y0<<9);fv=0;fz=fe=b;y1=4063232;}
{int t1=X[0x1];{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;y0=t1;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r2;int t2=X[atx(t1)];int t3=Y[aty(r7)];r2=(r2+1)&0xffffff;a=(i64)(t2)<<32;y1=t3;}
{a=(i64)(-8388608)<<32;}
{{u64 q=((i64)y1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=8323072;}
{fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;x0=4194304;}
{if(a>=b){b=a;fc=0;}else fc=1;a=(i64)(4194304)<<32;}
{int t1=sx(n1);fv=__builtin_sub_overflow(a,((i64)y0*y0<<9),&a);fz=fe=a;r1=(t1)&0xffffff;}
{int t1=lim(b);y1=t1;}
{fv=__builtin_sub_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;x1=-2097152;}
{int t1=lim(b);b=((i64)x1<<32);y1=t1;}
{int t1=sx(n1);fv=__builtin_sub_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;r5=(t1)&0xffffff;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;r4=(1)&0xffffff;}
if((fz!=0&&(fz<0)==fv))goto L1454;
{{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;}
{int t1=lim(a);{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;X[0x3]=t1;}
{int t1=lim(b);X[0x2]=t1;}
goto L1337;
L1454:;{int t1=lim(a);fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;X[0x3]=t1;}
{{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{int t1=lim(b);X[0x2]=t1;}
goto L1353;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n1=n1;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n1=S.n1;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_13c4_14(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n1=S.n1;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc133b=0;int lc1357=0;
goto L13c4;
L1337:;;
{int t1=X[atx(r2)];x0=t1;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=wrap(r1,1,0xf);r4=(r4+1)&0xffffff;x1=t2;y0=t4;}
{int t1=x1;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
lc133b=8;if(!lc133b)goto L1349;
L133d:;{int t1=X[atx(r2)];int t2=Y[aty(r4)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t1;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=wrap(r1,1,0xf);r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{int t1=x0;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2-1)&0xffffff;r4=(r4+1)&0xffffff;b=((i64)y0*x0<<9);fv=0;fz=fe=b;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(up(a));u32 t2=r5;int t3=lim(up(a));r5=wrap(r5,1,0x3ff);X[tox(t2)]=t1;Y[toy(r2)]=t3;}
{int t1=X[atx(r2)];int t2=Y[aty(r4)];fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;x0=t1;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=wrap(r1,1,0xf);r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x1=t2;y0=t4;}
{int t1=x1;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(up(b));u32 t2=r5;int t3=lim(up(b));r5=wrap(r5,1,0x3ff);X[tox(t2)]=t1;Y[toy(r2)]=t3;} E133b:if(--lc133b>0)goto L133d;
L1349:;{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r-1)&0xffffff;}r2=t2;X[tox(t2)]=t1;}
;
SPILL;return;
L1353:;;
{int t1=X[atx(r2)];x0=t1;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=wrap(r1,1,0xf);r4=(r4+1)&0xffffff;x1=t2;y0=t4;}
{int t1=x1;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
lc1357=8;if(!lc1357)goto L1367;
L1359:;{int t1=X[atx(r2)];int t2=Y[aty(r4)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t1;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=wrap(r1,1,0xf);r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,1);fz=fe=a;x0=t2;y0=t4;}
{int t1=x0;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2-1)&0xffffff;r4=(r4+1)&0xffffff;b=((i64)y0*x0<<9);fv=0;fz=fe=b;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(up(a));u32 t2=r5;int t3=lim(up(a));r5=wrap(r5,1,0x3ff);X[tox(t2)]=t1;Y[toy(r2)]=t3;}
{int t1=X[atx(r2)];int t2=Y[aty(r4)];fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;x0=t1;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=wrap(r1,1,0xf);r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;b=rnd(b,1);fz=fe=b;x1=t2;y0=t4;}
{int t1=x1;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(up(b));u32 t2=r5;int t3=lim(up(b));r5=wrap(r5,1,0x3ff);X[tox(t2)]=t1;Y[toy(r2)]=t3;} E1357:if(--lc1357>0)goto L1359;
L1367:;{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r-1)&0xffffff;}r2=t2;X[tox(t2)]=t1;}
;
SPILL;return;
L13c4:;{u32 t1=r7;int t2=Y[aty(t1)];r7=wrap(r7,1,0x3ff);b=0;fz=fe=0;fv=0;a=(i64)(t2)<<32;}
{{i64 s=a;int n=17;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)2612<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r0=(t1)&0xffffff;}
{int t1=sx(r1);{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;n1=(t1)&0xffffff;}
{int t1=sx(a>>8);x0=t1;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+1)&0xffffff;a=0;fz=fe=0;fv=0;y1=t2;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+n0)&0xffffff;{u64 q=((i64)y1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;y0=t2;}
{fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;r4=(1)&0xffffff;}
{fv=__builtin_sub_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;b=(i64)(-7340032)<<32;}
{if(a>=b){b=a;fc=0;}else fc=1;a=(i64)(4194304)<<32;}
{fv=b==INT64_MIN;b=(i64)(0-(u64)b);fz=fe=b;y1=-8388608;}
{{u64 q=b;fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=2097152;}
{int t1=lim(b);{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;y0=t1;}
{int t1=lim(b);fv=__builtin_sub_overflow(b,((i64)y0*y0<<9),&b);fz=fe=b;X[0x1]=t1;}
{int t1=lim(a);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;X[0x3]=t1;}
{int t1=sx(r1);{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;r5=(t1)&0xffffff;}
{int t1=y0;a=((i64)y0<<32);Y[0x1]=t1;}
{int t1=lim(b);fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a;X[0x2]=t1;}
{int t1=lim(a);b=0;fz=fe=0;fv=0;Y[0x2]=t1;}
{int t1=lim(b);Y[0x3]=t1;}
{SPILL;f_1337_14(S);FILL;}
{u32 t1=r2;int t2=X[atx(t1)];u32 t3=r7;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r7=wrap(r7,-1,0x3ff);a=(i64)(t2)<<32;y0=t4;}
{y1=4325376;}
{b=-((i64)y1*y0<<9);fv=0;fz=fe=b;y1=4063232;}
{int t1=X[0x1];{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;y0=t1;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r2;int t2=X[atx(t1)];int t3=Y[aty(r7)];r2=(r2+1)&0xffffff;a=(i64)(t2)<<32;y1=t3;}
{a=(i64)(-8388608)<<32;}
{{u64 q=((i64)y1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=8323072;}
{fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;x0=4194304;}
{if(a>=b){b=a;fc=0;}else fc=1;a=(i64)(4194304)<<32;}
{int t1=sx(n1);fv=__builtin_sub_overflow(a,((i64)y0*y0<<9),&a);fz=fe=a;r1=(t1)&0xffffff;}
{int t1=lim(b);y1=t1;}
{fv=__builtin_sub_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;x1=-2097152;}
{int t1=lim(b);b=((i64)x1<<32);y1=t1;}
{int t1=sx(n1);fv=__builtin_sub_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;r5=(t1)&0xffffff;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;r4=(1)&0xffffff;}
if((fz!=0&&(fz<0)==fv))goto L1454;
{{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;}
{int t1=lim(a);{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;X[0x3]=t1;}
{int t1=lim(b);X[0x2]=t1;}
goto L1337;
L1454:;{int t1=lim(a);fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;X[0x3]=t1;}
{{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{int t1=lim(b);X[0x2]=t1;}
goto L1353;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_13f3(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc133b=0;int lc1357=0;
goto L13f3;
L1337:;;
{int t1=X[atx(r2)];x0=t1;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=(r1+1)&0xffffff;r4=(r4+1)&0xffffff;x1=t2;y0=t4;}
{int t1=x1;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
lc133b=8;if(!lc133b)goto L1349;
L133d:;{int t1=X[atx(r2)];int t2=Y[aty(r4)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t1;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=(r1+1)&0xffffff;r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{int t1=x0;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2-1)&0xffffff;r4=(r4+1)&0xffffff;b=((i64)y0*x0<<9);fv=0;fz=fe=b;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(up(a));u32 t2=r5;int t3=lim(up(a));r5=(r5+1)&0xffffff;X[tox(t2)]=t1;Y[toy(r2)]=t3;}
{int t1=X[atx(r2)];int t2=Y[aty(r4)];fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;x0=t1;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=(r1+1)&0xffffff;r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x1=t2;y0=t4;}
{int t1=x1;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(up(b));u32 t2=r5;int t3=lim(up(b));r5=(r5+1)&0xffffff;X[tox(t2)]=t1;Y[toy(r2)]=t3;} E133b:if(--lc133b>0)goto L133d;
L1349:;{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r-1)&0xffffff;}r2=t2;X[tox(t2)]=t1;}
;
SPILL;return;
L1353:;;
{int t1=X[atx(r2)];x0=t1;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=(r1+1)&0xffffff;r4=(r4+1)&0xffffff;x1=t2;y0=t4;}
{int t1=x1;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
lc1357=8;if(!lc1357)goto L1367;
L1359:;{int t1=X[atx(r2)];int t2=Y[aty(r4)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t1;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=(r1+1)&0xffffff;r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,1);fz=fe=a;x0=t2;y0=t4;}
{int t1=x0;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2-1)&0xffffff;r4=(r4+1)&0xffffff;b=((i64)y0*x0<<9);fv=0;fz=fe=b;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(up(a));u32 t2=r5;int t3=lim(up(a));r5=(r5+1)&0xffffff;X[tox(t2)]=t1;Y[toy(r2)]=t3;}
{int t1=X[atx(r2)];int t2=Y[aty(r4)];fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;x0=t1;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=(r1+1)&0xffffff;r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;b=rnd(b,1);fz=fe=b;x1=t2;y0=t4;}
{int t1=x1;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(up(b));u32 t2=r5;int t3=lim(up(b));r5=(r5+1)&0xffffff;X[tox(t2)]=t1;Y[toy(r2)]=t3;} E1357:if(--lc1357>0)goto L1359;
L1367:;{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r-1)&0xffffff;}r2=t2;X[tox(t2)]=t1;}
;
SPILL;return;
L13f3:;{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;a=(i64)(t2)<<32;}
{{i64 s=a;int n=17;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)2612<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r0=(t1)&0xffffff;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7-1)&0xffffff;{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;y0=t2;}
{y1=4325376;}
{b=-((i64)y1*y0<<9);fv=0;fz=fe=b;y1=4063232;}
{int t1=sx(a>>8);{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x0=t1;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+1)&0xffffff;a=0;fz=fe=0;fv=0;y1=t2;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+n0)&0xffffff;{u64 q=((i64)y1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;y0=t2;}
{int t1=lim(b);int t2=Y[aty(r7)];fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;x1=t1;y1=t2;}
{fv=__builtin_sub_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;b=(i64)(-7340032)<<32;}
{if(a>=b){b=a;fc=0;}else fc=1;x0=393216;}
{fv=b==INT64_MIN;b=(i64)(0-(u64)b);fz=fe=b;a=(i64)(-196608)<<32;}
{fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;x0=4194304;}
{int t1=lim(b);b=((i64)x1<<32);y0=t1;}
{if(a>=b){b=a;fc=0;}else fc=1;a=(i64)(4194304)<<32;}
{int t1=x0;fv=__builtin_sub_overflow(a,((i64)y0*y0<<9),&a);fz=fe=a;Y[0x1]=t1;}
{int t1=lim(b);y1=t1;}
{fv=__builtin_sub_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;x1=-2097152;}
{int t1=lim(b);b=((i64)x1<<32);y1=t1;}
{int t1=sx(r1);fv=__builtin_sub_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;r5=(t1)&0xffffff;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;r4=(1)&0xffffff;}
if((fz!=0&&(fz<0)==fv))goto L1418;
{int t1=x0;{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;Y[0x2]=t1;}
{fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;y1=-8388608;}
{int t1=lim(a);{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;X[0x3]=t1;}
{int t1=y1;a=((i64)y1<<32);Y[0x3]=t1;}
{int t1=lim(b);fv=__builtin_add_overflow(a,((i64)y0*y0<<9),&a);fz=fe=a;X[0x2]=t1;}
{int t1=lim(a);{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;Y[0x3]=t1;}
{fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a;}
{int t1=lim(a);Y[0x2]=t1;}
{int t1=lim(a);Y[0x1]=t1;}
goto L1337;
L1418:;{fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;y1=-8388608;}
{int t1=lim(a);{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;X[0x3]=t1;}
{int t1=y1;a=((i64)y1<<32);Y[0x3]=t1;}
{int t1=lim(b);fv=__builtin_add_overflow(a,((i64)y0*y0<<9),&a);fz=fe=a;X[0x2]=t1;}
{int t1=lim(a);{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;Y[0x3]=t1;}
{fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a;}
{int t1=lim(a);Y[0x2]=t1;}
{int t1=lim(a);Y[0x1]=t1;}
goto L1353;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_13f3_7(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc133b=0;int lc1357=0;
goto L13f3;
L1337:;;
{int t1=X[atx(r2)];x0=t1;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=(r1+1)&0xffffff;r4=(r4+1)&0xffffff;x1=t2;y0=t4;}
{int t1=x1;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
lc133b=8;if(!lc133b)goto L1349;
L133d:;{int t1=X[atx(r2)];int t2=Y[aty(r4)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t1;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=(r1+1)&0xffffff;r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{int t1=x0;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2-1)&0xffffff;r4=(r4+1)&0xffffff;b=((i64)y0*x0<<9);fv=0;fz=fe=b;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(up(a));u32 t2=r5;int t3=lim(up(a));r5=wrap(r5,1,0x3ff);X[tox(t2)]=t1;Y[toy(r2)]=t3;}
{int t1=X[atx(r2)];int t2=Y[aty(r4)];fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;x0=t1;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=(r1+1)&0xffffff;r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x1=t2;y0=t4;}
{int t1=x1;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(up(b));u32 t2=r5;int t3=lim(up(b));r5=wrap(r5,1,0x3ff);X[tox(t2)]=t1;Y[toy(r2)]=t3;} E133b:if(--lc133b>0)goto L133d;
L1349:;{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r-1)&0xffffff;}r2=t2;X[tox(t2)]=t1;}
;
SPILL;return;
L1353:;;
{int t1=X[atx(r2)];x0=t1;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=(r1+1)&0xffffff;r4=(r4+1)&0xffffff;x1=t2;y0=t4;}
{int t1=x1;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
lc1357=8;if(!lc1357)goto L1367;
L1359:;{int t1=X[atx(r2)];int t2=Y[aty(r4)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t1;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=(r1+1)&0xffffff;r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,1);fz=fe=a;x0=t2;y0=t4;}
{int t1=x0;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2-1)&0xffffff;r4=(r4+1)&0xffffff;b=((i64)y0*x0<<9);fv=0;fz=fe=b;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(up(a));u32 t2=r5;int t3=lim(up(a));r5=wrap(r5,1,0x3ff);X[tox(t2)]=t1;Y[toy(r2)]=t3;}
{int t1=X[atx(r2)];int t2=Y[aty(r4)];fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;x0=t1;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=(r1+1)&0xffffff;r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;b=rnd(b,1);fz=fe=b;x1=t2;y0=t4;}
{int t1=x1;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(up(b));u32 t2=r5;int t3=lim(up(b));r5=wrap(r5,1,0x3ff);X[tox(t2)]=t1;Y[toy(r2)]=t3;} E1357:if(--lc1357>0)goto L1359;
L1367:;{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r-1)&0xffffff;}r2=t2;X[tox(t2)]=t1;}
;
SPILL;return;
L13f3:;{u32 t1=r7;int t2=Y[aty(t1)];r7=wrap(r7,1,0x3ff);a=(i64)(t2)<<32;}
{{i64 s=a;int n=17;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)2612<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r0=(t1)&0xffffff;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=wrap(r7,-1,0x3ff);{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;y0=t2;}
{y1=4325376;}
{b=-((i64)y1*y0<<9);fv=0;fz=fe=b;y1=4063232;}
{int t1=sx(a>>8);{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x0=t1;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+1)&0xffffff;a=0;fz=fe=0;fv=0;y1=t2;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+n0)&0xffffff;{u64 q=((i64)y1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;y0=t2;}
{int t1=lim(b);int t2=Y[aty(r7)];fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;x1=t1;y1=t2;}
{fv=__builtin_sub_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;b=(i64)(-7340032)<<32;}
{if(a>=b){b=a;fc=0;}else fc=1;x0=393216;}
{fv=b==INT64_MIN;b=(i64)(0-(u64)b);fz=fe=b;a=(i64)(-196608)<<32;}
{fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;x0=4194304;}
{int t1=lim(b);b=((i64)x1<<32);y0=t1;}
{if(a>=b){b=a;fc=0;}else fc=1;a=(i64)(4194304)<<32;}
{int t1=x0;fv=__builtin_sub_overflow(a,((i64)y0*y0<<9),&a);fz=fe=a;Y[0x1]=t1;}
{int t1=lim(b);y1=t1;}
{fv=__builtin_sub_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;x1=-2097152;}
{int t1=lim(b);b=((i64)x1<<32);y1=t1;}
{int t1=sx(r1);fv=__builtin_sub_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;r5=(t1)&0xffffff;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;r4=(1)&0xffffff;}
if((fz!=0&&(fz<0)==fv))goto L1418;
{int t1=x0;{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;Y[0x2]=t1;}
{fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;y1=-8388608;}
{int t1=lim(a);{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;X[0x3]=t1;}
{int t1=y1;a=((i64)y1<<32);Y[0x3]=t1;}
{int t1=lim(b);fv=__builtin_add_overflow(a,((i64)y0*y0<<9),&a);fz=fe=a;X[0x2]=t1;}
{int t1=lim(a);{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;Y[0x3]=t1;}
{fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a;}
{int t1=lim(a);Y[0x2]=t1;}
{int t1=lim(a);Y[0x1]=t1;}
goto L1337;
L1418:;{fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;y1=-8388608;}
{int t1=lim(a);{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;X[0x3]=t1;}
{int t1=y1;a=((i64)y1<<32);Y[0x3]=t1;}
{int t1=lim(b);fv=__builtin_add_overflow(a,((i64)y0*y0<<9),&a);fz=fe=a;X[0x2]=t1;}
{int t1=lim(a);{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;Y[0x3]=t1;}
{fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a;}
{int t1=lim(a);Y[0x2]=t1;}
{int t1=lim(a);Y[0x1]=t1;}
goto L1353;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_13f3_8(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc133b=0;int lc1357=0;
goto L13f3;
L1337:;;
{int t1=X[atx(r2)];x0=t1;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=wrap(r1,1,0xf);r4=(r4+1)&0xffffff;x1=t2;y0=t4;}
{int t1=x1;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
lc133b=8;if(!lc133b)goto L1349;
L133d:;{int t1=X[atx(r2)];int t2=Y[aty(r4)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t1;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=wrap(r1,1,0xf);r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{int t1=x0;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2-1)&0xffffff;r4=(r4+1)&0xffffff;b=((i64)y0*x0<<9);fv=0;fz=fe=b;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(up(a));u32 t2=r5;int t3=lim(up(a));r5=(r5+1)&0xffffff;X[tox(t2)]=t1;Y[toy(r2)]=t3;}
{int t1=X[atx(r2)];int t2=Y[aty(r4)];fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;x0=t1;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=wrap(r1,1,0xf);r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x1=t2;y0=t4;}
{int t1=x1;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(up(b));u32 t2=r5;int t3=lim(up(b));r5=(r5+1)&0xffffff;X[tox(t2)]=t1;Y[toy(r2)]=t3;} E133b:if(--lc133b>0)goto L133d;
L1349:;{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r-1)&0xffffff;}r2=t2;X[tox(t2)]=t1;}
;
SPILL;return;
L1353:;;
{int t1=X[atx(r2)];x0=t1;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=wrap(r1,1,0xf);r4=(r4+1)&0xffffff;x1=t2;y0=t4;}
{int t1=x1;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
lc1357=8;if(!lc1357)goto L1367;
L1359:;{int t1=X[atx(r2)];int t2=Y[aty(r4)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t1;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=wrap(r1,1,0xf);r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,1);fz=fe=a;x0=t2;y0=t4;}
{int t1=x0;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2-1)&0xffffff;r4=(r4+1)&0xffffff;b=((i64)y0*x0<<9);fv=0;fz=fe=b;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(up(a));u32 t2=r5;int t3=lim(up(a));r5=(r5+1)&0xffffff;X[tox(t2)]=t1;Y[toy(r2)]=t3;}
{int t1=X[atx(r2)];int t2=Y[aty(r4)];fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;x0=t1;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=wrap(r1,1,0xf);r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;b=rnd(b,1);fz=fe=b;x1=t2;y0=t4;}
{int t1=x1;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(up(b));u32 t2=r5;int t3=lim(up(b));r5=(r5+1)&0xffffff;X[tox(t2)]=t1;Y[toy(r2)]=t3;} E1357:if(--lc1357>0)goto L1359;
L1367:;{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r-1)&0xffffff;}r2=t2;X[tox(t2)]=t1;}
;
SPILL;return;
L13f3:;{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;a=(i64)(t2)<<32;}
{{i64 s=a;int n=17;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)2612<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r0=(t1)&0xffffff;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7-1)&0xffffff;{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;y0=t2;}
{y1=4325376;}
{b=-((i64)y1*y0<<9);fv=0;fz=fe=b;y1=4063232;}
{int t1=sx(a>>8);{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x0=t1;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+1)&0xffffff;a=0;fz=fe=0;fv=0;y1=t2;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+n0)&0xffffff;{u64 q=((i64)y1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;y0=t2;}
{int t1=lim(b);int t2=Y[aty(r7)];fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;x1=t1;y1=t2;}
{fv=__builtin_sub_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;b=(i64)(-7340032)<<32;}
{if(a>=b){b=a;fc=0;}else fc=1;x0=393216;}
{fv=b==INT64_MIN;b=(i64)(0-(u64)b);fz=fe=b;a=(i64)(-196608)<<32;}
{fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;x0=4194304;}
{int t1=lim(b);b=((i64)x1<<32);y0=t1;}
{if(a>=b){b=a;fc=0;}else fc=1;a=(i64)(4194304)<<32;}
{int t1=x0;fv=__builtin_sub_overflow(a,((i64)y0*y0<<9),&a);fz=fe=a;Y[0x1]=t1;}
{int t1=lim(b);y1=t1;}
{fv=__builtin_sub_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;x1=-2097152;}
{int t1=lim(b);b=((i64)x1<<32);y1=t1;}
{int t1=sx(r1);fv=__builtin_sub_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;r5=(t1)&0xffffff;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;r4=(1)&0xffffff;}
if((fz!=0&&(fz<0)==fv))goto L1418;
{int t1=x0;{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;Y[0x2]=t1;}
{fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;y1=-8388608;}
{int t1=lim(a);{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;X[0x3]=t1;}
{int t1=y1;a=((i64)y1<<32);Y[0x3]=t1;}
{int t1=lim(b);fv=__builtin_add_overflow(a,((i64)y0*y0<<9),&a);fz=fe=a;X[0x2]=t1;}
{int t1=lim(a);{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;Y[0x3]=t1;}
{fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a;}
{int t1=lim(a);Y[0x2]=t1;}
{int t1=lim(a);Y[0x1]=t1;}
goto L1337;
L1418:;{fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;y1=-8388608;}
{int t1=lim(a);{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;X[0x3]=t1;}
{int t1=y1;a=((i64)y1<<32);Y[0x3]=t1;}
{int t1=lim(b);fv=__builtin_add_overflow(a,((i64)y0*y0<<9),&a);fz=fe=a;X[0x2]=t1;}
{int t1=lim(a);{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;Y[0x3]=t1;}
{fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a;}
{int t1=lim(a);Y[0x2]=t1;}
{int t1=lim(a);Y[0x1]=t1;}
goto L1353;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_13f3_14(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc133b=0;int lc1357=0;
goto L13f3;
L1337:;;
{int t1=X[atx(r2)];x0=t1;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=wrap(r1,1,0xf);r4=(r4+1)&0xffffff;x1=t2;y0=t4;}
{int t1=x1;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
lc133b=8;if(!lc133b)goto L1349;
L133d:;{int t1=X[atx(r2)];int t2=Y[aty(r4)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t1;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=wrap(r1,1,0xf);r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{int t1=x0;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2-1)&0xffffff;r4=(r4+1)&0xffffff;b=((i64)y0*x0<<9);fv=0;fz=fe=b;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(up(a));u32 t2=r5;int t3=lim(up(a));r5=wrap(r5,1,0x3ff);X[tox(t2)]=t1;Y[toy(r2)]=t3;}
{int t1=X[atx(r2)];int t2=Y[aty(r4)];fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;x0=t1;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=wrap(r1,1,0xf);r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x1=t2;y0=t4;}
{int t1=x1;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(up(b));u32 t2=r5;int t3=lim(up(b));r5=wrap(r5,1,0x3ff);X[tox(t2)]=t1;Y[toy(r2)]=t3;} E133b:if(--lc133b>0)goto L133d;
L1349:;{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r-1)&0xffffff;}r2=t2;X[tox(t2)]=t1;}
;
SPILL;return;
L1353:;;
{int t1=X[atx(r2)];x0=t1;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=wrap(r1,1,0xf);r4=(r4+1)&0xffffff;x1=t2;y0=t4;}
{int t1=x1;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
lc1357=8;if(!lc1357)goto L1367;
L1359:;{int t1=X[atx(r2)];int t2=Y[aty(r4)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t1;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=wrap(r1,1,0xf);r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,1);fz=fe=a;x0=t2;y0=t4;}
{int t1=x0;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2-1)&0xffffff;r4=(r4+1)&0xffffff;b=((i64)y0*x0<<9);fv=0;fz=fe=b;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(up(a));u32 t2=r5;int t3=lim(up(a));r5=wrap(r5,1,0x3ff);X[tox(t2)]=t1;Y[toy(r2)]=t3;}
{int t1=X[atx(r2)];int t2=Y[aty(r4)];fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;x0=t1;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=wrap(r1,1,0xf);r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;b=rnd(b,1);fz=fe=b;x1=t2;y0=t4;}
{int t1=x1;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(up(b));u32 t2=r5;int t3=lim(up(b));r5=wrap(r5,1,0x3ff);X[tox(t2)]=t1;Y[toy(r2)]=t3;} E1357:if(--lc1357>0)goto L1359;
L1367:;{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r-1)&0xffffff;}r2=t2;X[tox(t2)]=t1;}
;
SPILL;return;
L13f3:;{u32 t1=r7;int t2=Y[aty(t1)];r7=wrap(r7,1,0x3ff);a=(i64)(t2)<<32;}
{{i64 s=a;int n=17;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)2612<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r0=(t1)&0xffffff;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=wrap(r7,-1,0x3ff);{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;y0=t2;}
{y1=4325376;}
{b=-((i64)y1*y0<<9);fv=0;fz=fe=b;y1=4063232;}
{int t1=sx(a>>8);{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x0=t1;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+1)&0xffffff;a=0;fz=fe=0;fv=0;y1=t2;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+n0)&0xffffff;{u64 q=((i64)y1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;y0=t2;}
{int t1=lim(b);int t2=Y[aty(r7)];fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;x1=t1;y1=t2;}
{fv=__builtin_sub_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;b=(i64)(-7340032)<<32;}
{if(a>=b){b=a;fc=0;}else fc=1;x0=393216;}
{fv=b==INT64_MIN;b=(i64)(0-(u64)b);fz=fe=b;a=(i64)(-196608)<<32;}
{fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;x0=4194304;}
{int t1=lim(b);b=((i64)x1<<32);y0=t1;}
{if(a>=b){b=a;fc=0;}else fc=1;a=(i64)(4194304)<<32;}
{int t1=x0;fv=__builtin_sub_overflow(a,((i64)y0*y0<<9),&a);fz=fe=a;Y[0x1]=t1;}
{int t1=lim(b);y1=t1;}
{fv=__builtin_sub_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;x1=-2097152;}
{int t1=lim(b);b=((i64)x1<<32);y1=t1;}
{int t1=sx(r1);fv=__builtin_sub_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;r5=(t1)&0xffffff;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;r4=(1)&0xffffff;}
if((fz!=0&&(fz<0)==fv))goto L1418;
{int t1=x0;{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;Y[0x2]=t1;}
{fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;y1=-8388608;}
{int t1=lim(a);{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;X[0x3]=t1;}
{int t1=y1;a=((i64)y1<<32);Y[0x3]=t1;}
{int t1=lim(b);fv=__builtin_add_overflow(a,((i64)y0*y0<<9),&a);fz=fe=a;X[0x2]=t1;}
{int t1=lim(a);{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;Y[0x3]=t1;}
{fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a;}
{int t1=lim(a);Y[0x2]=t1;}
{int t1=lim(a);Y[0x1]=t1;}
goto L1337;
L1418:;{fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;y1=-8388608;}
{int t1=lim(a);{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;X[0x3]=t1;}
{int t1=y1;a=((i64)y1<<32);Y[0x3]=t1;}
{int t1=lim(b);fv=__builtin_add_overflow(a,((i64)y0*y0<<9),&a);fz=fe=a;X[0x2]=t1;}
{int t1=lim(a);{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;Y[0x3]=t1;}
{fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a;}
{int t1=lim(a);Y[0x2]=t1;}
{int t1=lim(a);Y[0x1]=t1;}
goto L1353;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n1=n1;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n1=S.n1;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_1422(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n1=S.n1;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc133b=0;int lc1357=0;
goto L1422;
L1337:;;
{int t1=X[atx(r2)];x0=t1;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=(r1+1)&0xffffff;r4=(r4+1)&0xffffff;x1=t2;y0=t4;}
{int t1=x1;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
lc133b=8;if(!lc133b)goto L1349;
L133d:;{int t1=X[atx(r2)];int t2=Y[aty(r4)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t1;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=(r1+1)&0xffffff;r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{int t1=x0;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2-1)&0xffffff;r4=(r4+1)&0xffffff;b=((i64)y0*x0<<9);fv=0;fz=fe=b;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(up(a));u32 t2=r5;int t3=lim(up(a));r5=(r5+1)&0xffffff;X[tox(t2)]=t1;Y[toy(r2)]=t3;}
{int t1=X[atx(r2)];int t2=Y[aty(r4)];fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;x0=t1;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=(r1+1)&0xffffff;r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x1=t2;y0=t4;}
{int t1=x1;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(up(b));u32 t2=r5;int t3=lim(up(b));r5=(r5+1)&0xffffff;X[tox(t2)]=t1;Y[toy(r2)]=t3;} E133b:if(--lc133b>0)goto L133d;
L1349:;{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r-1)&0xffffff;}r2=t2;X[tox(t2)]=t1;}
;
SPILL;return;
L1353:;;
{int t1=X[atx(r2)];x0=t1;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=(r1+1)&0xffffff;r4=(r4+1)&0xffffff;x1=t2;y0=t4;}
{int t1=x1;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
lc1357=8;if(!lc1357)goto L1367;
L1359:;{int t1=X[atx(r2)];int t2=Y[aty(r4)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t1;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=(r1+1)&0xffffff;r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,1);fz=fe=a;x0=t2;y0=t4;}
{int t1=x0;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2-1)&0xffffff;r4=(r4+1)&0xffffff;b=((i64)y0*x0<<9);fv=0;fz=fe=b;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(up(a));u32 t2=r5;int t3=lim(up(a));r5=(r5+1)&0xffffff;X[tox(t2)]=t1;Y[toy(r2)]=t3;}
{int t1=X[atx(r2)];int t2=Y[aty(r4)];fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;x0=t1;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=(r1+1)&0xffffff;r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;b=rnd(b,1);fz=fe=b;x1=t2;y0=t4;}
{int t1=x1;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(up(b));u32 t2=r5;int t3=lim(up(b));r5=(r5+1)&0xffffff;X[tox(t2)]=t1;Y[toy(r2)]=t3;} E1357:if(--lc1357>0)goto L1359;
L1367:;{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r-1)&0xffffff;}r2=t2;X[tox(t2)]=t1;}
;
SPILL;return;
L1422:;{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;b=0;fz=fe=0;fv=0;a=(i64)(t2)<<32;}
{{i64 s=a;int n=17;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)2612<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r0=(t1)&0xffffff;}
{{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;b=(i64)(4194304)<<32;}
{int t1=sx(a>>8);x0=t1;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+1)&0xffffff;a=0;fz=fe=0;fv=0;y1=t2;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+n0)&0xffffff;{u64 q=((i64)y1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;y0=t2;}
{fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;r4=(1)&0xffffff;}
{fv=__builtin_sub_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;b=(i64)(-7340032)<<32;}
{if(a>=b){b=a;fc=0;}else fc=1;a=(i64)(4194304)<<32;}
{fv=b==INT64_MIN;b=(i64)(0-(u64)b);fz=fe=b;y1=-8388608;}
{{u64 q=b;fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=2097152;}
{int t1=lim(b);{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;y0=t1;}
{int t1=lim(b);fv=__builtin_sub_overflow(b,((i64)y0*y0<<9),&b);fz=fe=b;X[0x1]=t1;}
{int t1=sx(r1);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;n1=(t1)&0xffffff;}
{int t1=lim(a);{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;X[0x3]=t1;}
{int t1=sx(r1);a=((i64)y1<<32);r5=(t1)&0xffffff;}
{int t1=lim(b);fv=__builtin_add_overflow(a,((i64)y0*y0<<9),&a);fz=fe=a;X[0x2]=t1;}
{int t1=lim(a);{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;Y[0x3]=t1;}
{fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a;}
{int t1=lim(a);Y[0x2]=t1;}
{int t1=lim(a);Y[0x1]=t1;}
{SPILL;f_1337(S);FILL;}
{u32 t1=r2;int t2=X[atx(t1)];u32 t3=r7;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r7=(r7-1)&0xffffff;a=(i64)(t2)<<32;y0=t4;}
{y1=4325376;}
{b=-((i64)y1*y0<<9);fv=0;fz=fe=b;y1=4063232;}
{int t1=X[0x1];{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;y0=t1;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r2;int t2=X[atx(t1)];int t3=Y[aty(r7)];r2=(r2+1)&0xffffff;a=(i64)(t2)<<32;y1=t3;}
{a=(i64)(-196608)<<32;}
{x0=251658;}
{fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;x0=4194304;}
{if(a>=b){b=a;fc=0;}else fc=1;a=(i64)(4194304)<<32;}
{int t1=sx(n1);fv=__builtin_sub_overflow(a,((i64)y0*y0<<9),&a);fz=fe=a;r1=(t1)&0xffffff;}
{int t1=lim(b);y1=t1;}
{fv=__builtin_sub_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;x1=-2097152;}
{int t1=lim(b);b=((i64)x1<<32);y1=t1;}
{int t1=sx(n1);fv=__builtin_sub_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;r5=(t1)&0xffffff;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;r4=(1)&0xffffff;}
if((fz!=0&&(fz<0)==fv))goto L1454;
{{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;}
{int t1=lim(a);{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;X[0x3]=t1;}
{int t1=lim(b);X[0x2]=t1;}
goto L1337;
L1454:;{int t1=lim(a);fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;X[0x3]=t1;}
{{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{int t1=lim(b);X[0x2]=t1;}
goto L1353;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n1=n1;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n1=S.n1;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_1422_7(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n1=S.n1;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc133b=0;int lc1357=0;
goto L1422;
L1337:;;
{int t1=X[atx(r2)];x0=t1;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=(r1+1)&0xffffff;r4=(r4+1)&0xffffff;x1=t2;y0=t4;}
{int t1=x1;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
lc133b=8;if(!lc133b)goto L1349;
L133d:;{int t1=X[atx(r2)];int t2=Y[aty(r4)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t1;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=(r1+1)&0xffffff;r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{int t1=x0;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2-1)&0xffffff;r4=(r4+1)&0xffffff;b=((i64)y0*x0<<9);fv=0;fz=fe=b;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(up(a));u32 t2=r5;int t3=lim(up(a));r5=wrap(r5,1,0x3ff);X[tox(t2)]=t1;Y[toy(r2)]=t3;}
{int t1=X[atx(r2)];int t2=Y[aty(r4)];fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;x0=t1;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=(r1+1)&0xffffff;r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x1=t2;y0=t4;}
{int t1=x1;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(up(b));u32 t2=r5;int t3=lim(up(b));r5=wrap(r5,1,0x3ff);X[tox(t2)]=t1;Y[toy(r2)]=t3;} E133b:if(--lc133b>0)goto L133d;
L1349:;{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r-1)&0xffffff;}r2=t2;X[tox(t2)]=t1;}
;
SPILL;return;
L1353:;;
{int t1=X[atx(r2)];x0=t1;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=(r1+1)&0xffffff;r4=(r4+1)&0xffffff;x1=t2;y0=t4;}
{int t1=x1;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
lc1357=8;if(!lc1357)goto L1367;
L1359:;{int t1=X[atx(r2)];int t2=Y[aty(r4)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t1;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=(r1+1)&0xffffff;r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,1);fz=fe=a;x0=t2;y0=t4;}
{int t1=x0;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2-1)&0xffffff;r4=(r4+1)&0xffffff;b=((i64)y0*x0<<9);fv=0;fz=fe=b;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(up(a));u32 t2=r5;int t3=lim(up(a));r5=wrap(r5,1,0x3ff);X[tox(t2)]=t1;Y[toy(r2)]=t3;}
{int t1=X[atx(r2)];int t2=Y[aty(r4)];fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;x0=t1;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=(r1+1)&0xffffff;r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;b=rnd(b,1);fz=fe=b;x1=t2;y0=t4;}
{int t1=x1;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(up(b));u32 t2=r5;int t3=lim(up(b));r5=wrap(r5,1,0x3ff);X[tox(t2)]=t1;Y[toy(r2)]=t3;} E1357:if(--lc1357>0)goto L1359;
L1367:;{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r-1)&0xffffff;}r2=t2;X[tox(t2)]=t1;}
;
SPILL;return;
L1422:;{u32 t1=r7;int t2=Y[aty(t1)];r7=wrap(r7,1,0x3ff);b=0;fz=fe=0;fv=0;a=(i64)(t2)<<32;}
{{i64 s=a;int n=17;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)2612<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r0=(t1)&0xffffff;}
{{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;b=(i64)(4194304)<<32;}
{int t1=sx(a>>8);x0=t1;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+1)&0xffffff;a=0;fz=fe=0;fv=0;y1=t2;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+n0)&0xffffff;{u64 q=((i64)y1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;y0=t2;}
{fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;r4=(1)&0xffffff;}
{fv=__builtin_sub_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;b=(i64)(-7340032)<<32;}
{if(a>=b){b=a;fc=0;}else fc=1;a=(i64)(4194304)<<32;}
{fv=b==INT64_MIN;b=(i64)(0-(u64)b);fz=fe=b;y1=-8388608;}
{{u64 q=b;fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=2097152;}
{int t1=lim(b);{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;y0=t1;}
{int t1=lim(b);fv=__builtin_sub_overflow(b,((i64)y0*y0<<9),&b);fz=fe=b;X[0x1]=t1;}
{int t1=sx(r1);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;n1=(t1)&0xffffff;}
{int t1=lim(a);{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;X[0x3]=t1;}
{int t1=sx(r1);a=((i64)y1<<32);r5=(t1)&0xffffff;}
{int t1=lim(b);fv=__builtin_add_overflow(a,((i64)y0*y0<<9),&a);fz=fe=a;X[0x2]=t1;}
{int t1=lim(a);{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;Y[0x3]=t1;}
{fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a;}
{int t1=lim(a);Y[0x2]=t1;}
{int t1=lim(a);Y[0x1]=t1;}
{SPILL;f_1337_7(S);FILL;}
{u32 t1=r2;int t2=X[atx(t1)];u32 t3=r7;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r7=wrap(r7,-1,0x3ff);a=(i64)(t2)<<32;y0=t4;}
{y1=4325376;}
{b=-((i64)y1*y0<<9);fv=0;fz=fe=b;y1=4063232;}
{int t1=X[0x1];{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;y0=t1;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r2;int t2=X[atx(t1)];int t3=Y[aty(r7)];r2=(r2+1)&0xffffff;a=(i64)(t2)<<32;y1=t3;}
{a=(i64)(-196608)<<32;}
{x0=251658;}
{fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;x0=4194304;}
{if(a>=b){b=a;fc=0;}else fc=1;a=(i64)(4194304)<<32;}
{int t1=sx(n1);fv=__builtin_sub_overflow(a,((i64)y0*y0<<9),&a);fz=fe=a;r1=(t1)&0xffffff;}
{int t1=lim(b);y1=t1;}
{fv=__builtin_sub_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;x1=-2097152;}
{int t1=lim(b);b=((i64)x1<<32);y1=t1;}
{int t1=sx(n1);fv=__builtin_sub_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;r5=(t1)&0xffffff;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;r4=(1)&0xffffff;}
if((fz!=0&&(fz<0)==fv))goto L1454;
{{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;}
{int t1=lim(a);{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;X[0x3]=t1;}
{int t1=lim(b);X[0x2]=t1;}
goto L1337;
L1454:;{int t1=lim(a);fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;X[0x3]=t1;}
{{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{int t1=lim(b);X[0x2]=t1;}
goto L1353;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n1=n1;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n1=S.n1;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_1422_8(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n1=S.n1;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc133b=0;int lc1357=0;
goto L1422;
L1337:;;
{int t1=X[atx(r2)];x0=t1;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=wrap(r1,1,0xf);r4=(r4+1)&0xffffff;x1=t2;y0=t4;}
{int t1=x1;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
lc133b=8;if(!lc133b)goto L1349;
L133d:;{int t1=X[atx(r2)];int t2=Y[aty(r4)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t1;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=wrap(r1,1,0xf);r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{int t1=x0;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2-1)&0xffffff;r4=(r4+1)&0xffffff;b=((i64)y0*x0<<9);fv=0;fz=fe=b;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(up(a));u32 t2=r5;int t3=lim(up(a));r5=(r5+1)&0xffffff;X[tox(t2)]=t1;Y[toy(r2)]=t3;}
{int t1=X[atx(r2)];int t2=Y[aty(r4)];fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;x0=t1;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=wrap(r1,1,0xf);r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x1=t2;y0=t4;}
{int t1=x1;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(up(b));u32 t2=r5;int t3=lim(up(b));r5=(r5+1)&0xffffff;X[tox(t2)]=t1;Y[toy(r2)]=t3;} E133b:if(--lc133b>0)goto L133d;
L1349:;{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r-1)&0xffffff;}r2=t2;X[tox(t2)]=t1;}
;
SPILL;return;
L1353:;;
{int t1=X[atx(r2)];x0=t1;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=wrap(r1,1,0xf);r4=(r4+1)&0xffffff;x1=t2;y0=t4;}
{int t1=x1;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
lc1357=8;if(!lc1357)goto L1367;
L1359:;{int t1=X[atx(r2)];int t2=Y[aty(r4)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t1;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=wrap(r1,1,0xf);r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,1);fz=fe=a;x0=t2;y0=t4;}
{int t1=x0;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2-1)&0xffffff;r4=(r4+1)&0xffffff;b=((i64)y0*x0<<9);fv=0;fz=fe=b;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(up(a));u32 t2=r5;int t3=lim(up(a));r5=(r5+1)&0xffffff;X[tox(t2)]=t1;Y[toy(r2)]=t3;}
{int t1=X[atx(r2)];int t2=Y[aty(r4)];fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;x0=t1;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=wrap(r1,1,0xf);r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;b=rnd(b,1);fz=fe=b;x1=t2;y0=t4;}
{int t1=x1;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(up(b));u32 t2=r5;int t3=lim(up(b));r5=(r5+1)&0xffffff;X[tox(t2)]=t1;Y[toy(r2)]=t3;} E1357:if(--lc1357>0)goto L1359;
L1367:;{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r-1)&0xffffff;}r2=t2;X[tox(t2)]=t1;}
;
SPILL;return;
L1422:;{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;b=0;fz=fe=0;fv=0;a=(i64)(t2)<<32;}
{{i64 s=a;int n=17;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)2612<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r0=(t1)&0xffffff;}
{{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;b=(i64)(4194304)<<32;}
{int t1=sx(a>>8);x0=t1;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+1)&0xffffff;a=0;fz=fe=0;fv=0;y1=t2;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+n0)&0xffffff;{u64 q=((i64)y1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;y0=t2;}
{fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;r4=(1)&0xffffff;}
{fv=__builtin_sub_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;b=(i64)(-7340032)<<32;}
{if(a>=b){b=a;fc=0;}else fc=1;a=(i64)(4194304)<<32;}
{fv=b==INT64_MIN;b=(i64)(0-(u64)b);fz=fe=b;y1=-8388608;}
{{u64 q=b;fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=2097152;}
{int t1=lim(b);{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;y0=t1;}
{int t1=lim(b);fv=__builtin_sub_overflow(b,((i64)y0*y0<<9),&b);fz=fe=b;X[0x1]=t1;}
{int t1=sx(r1);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;n1=(t1)&0xffffff;}
{int t1=lim(a);{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;X[0x3]=t1;}
{int t1=sx(r1);a=((i64)y1<<32);r5=(t1)&0xffffff;}
{int t1=lim(b);fv=__builtin_add_overflow(a,((i64)y0*y0<<9),&a);fz=fe=a;X[0x2]=t1;}
{int t1=lim(a);{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;Y[0x3]=t1;}
{fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a;}
{int t1=lim(a);Y[0x2]=t1;}
{int t1=lim(a);Y[0x1]=t1;}
{SPILL;f_1337_8(S);FILL;}
{u32 t1=r2;int t2=X[atx(t1)];u32 t3=r7;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r7=(r7-1)&0xffffff;a=(i64)(t2)<<32;y0=t4;}
{y1=4325376;}
{b=-((i64)y1*y0<<9);fv=0;fz=fe=b;y1=4063232;}
{int t1=X[0x1];{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;y0=t1;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r2;int t2=X[atx(t1)];int t3=Y[aty(r7)];r2=(r2+1)&0xffffff;a=(i64)(t2)<<32;y1=t3;}
{a=(i64)(-196608)<<32;}
{x0=251658;}
{fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;x0=4194304;}
{if(a>=b){b=a;fc=0;}else fc=1;a=(i64)(4194304)<<32;}
{int t1=sx(n1);fv=__builtin_sub_overflow(a,((i64)y0*y0<<9),&a);fz=fe=a;r1=(t1)&0xffffff;}
{int t1=lim(b);y1=t1;}
{fv=__builtin_sub_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;x1=-2097152;}
{int t1=lim(b);b=((i64)x1<<32);y1=t1;}
{int t1=sx(n1);fv=__builtin_sub_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;r5=(t1)&0xffffff;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;r4=(1)&0xffffff;}
if((fz!=0&&(fz<0)==fv))goto L1454;
{{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;}
{int t1=lim(a);{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;X[0x3]=t1;}
{int t1=lim(b);X[0x2]=t1;}
goto L1337;
L1454:;{int t1=lim(a);fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;X[0x3]=t1;}
{{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{int t1=lim(b);X[0x2]=t1;}
goto L1353;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n1=n1;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n1=S.n1;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_1422_14(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n1=S.n1;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc133b=0;int lc1357=0;
goto L1422;
L1337:;;
{int t1=X[atx(r2)];x0=t1;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=wrap(r1,1,0xf);r4=(r4+1)&0xffffff;x1=t2;y0=t4;}
{int t1=x1;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
lc133b=8;if(!lc133b)goto L1349;
L133d:;{int t1=X[atx(r2)];int t2=Y[aty(r4)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t1;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=wrap(r1,1,0xf);r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{int t1=x0;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2-1)&0xffffff;r4=(r4+1)&0xffffff;b=((i64)y0*x0<<9);fv=0;fz=fe=b;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(up(a));u32 t2=r5;int t3=lim(up(a));r5=wrap(r5,1,0x3ff);X[tox(t2)]=t1;Y[toy(r2)]=t3;}
{int t1=X[atx(r2)];int t2=Y[aty(r4)];fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;x0=t1;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=wrap(r1,1,0xf);r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x1=t2;y0=t4;}
{int t1=x1;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(up(b));u32 t2=r5;int t3=lim(up(b));r5=wrap(r5,1,0x3ff);X[tox(t2)]=t1;Y[toy(r2)]=t3;} E133b:if(--lc133b>0)goto L133d;
L1349:;{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r-1)&0xffffff;}r2=t2;X[tox(t2)]=t1;}
;
SPILL;return;
L1353:;;
{int t1=X[atx(r2)];x0=t1;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=wrap(r1,1,0xf);r4=(r4+1)&0xffffff;x1=t2;y0=t4;}
{int t1=x1;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
lc1357=8;if(!lc1357)goto L1367;
L1359:;{int t1=X[atx(r2)];int t2=Y[aty(r4)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t1;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=wrap(r1,1,0xf);r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,1);fz=fe=a;x0=t2;y0=t4;}
{int t1=x0;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2-1)&0xffffff;r4=(r4+1)&0xffffff;b=((i64)y0*x0<<9);fv=0;fz=fe=b;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(up(a));u32 t2=r5;int t3=lim(up(a));r5=wrap(r5,1,0x3ff);X[tox(t2)]=t1;Y[toy(r2)]=t3;}
{int t1=X[atx(r2)];int t2=Y[aty(r4)];fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;x0=t1;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=wrap(r1,1,0xf);r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;b=rnd(b,1);fz=fe=b;x1=t2;y0=t4;}
{int t1=x1;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(up(b));u32 t2=r5;int t3=lim(up(b));r5=wrap(r5,1,0x3ff);X[tox(t2)]=t1;Y[toy(r2)]=t3;} E1357:if(--lc1357>0)goto L1359;
L1367:;{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r-1)&0xffffff;}r2=t2;X[tox(t2)]=t1;}
;
SPILL;return;
L1422:;{u32 t1=r7;int t2=Y[aty(t1)];r7=wrap(r7,1,0x3ff);b=0;fz=fe=0;fv=0;a=(i64)(t2)<<32;}
{{i64 s=a;int n=17;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)2612<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r0=(t1)&0xffffff;}
{{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;b=(i64)(4194304)<<32;}
{int t1=sx(a>>8);x0=t1;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+1)&0xffffff;a=0;fz=fe=0;fv=0;y1=t2;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+n0)&0xffffff;{u64 q=((i64)y1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;y0=t2;}
{fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;r4=(1)&0xffffff;}
{fv=__builtin_sub_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;b=(i64)(-7340032)<<32;}
{if(a>=b){b=a;fc=0;}else fc=1;a=(i64)(4194304)<<32;}
{fv=b==INT64_MIN;b=(i64)(0-(u64)b);fz=fe=b;y1=-8388608;}
{{u64 q=b;fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=2097152;}
{int t1=lim(b);{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;y0=t1;}
{int t1=lim(b);fv=__builtin_sub_overflow(b,((i64)y0*y0<<9),&b);fz=fe=b;X[0x1]=t1;}
{int t1=sx(r1);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;n1=(t1)&0xffffff;}
{int t1=lim(a);{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;X[0x3]=t1;}
{int t1=sx(r1);a=((i64)y1<<32);r5=(t1)&0xffffff;}
{int t1=lim(b);fv=__builtin_add_overflow(a,((i64)y0*y0<<9),&a);fz=fe=a;X[0x2]=t1;}
{int t1=lim(a);{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;Y[0x3]=t1;}
{fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a;}
{int t1=lim(a);Y[0x2]=t1;}
{int t1=lim(a);Y[0x1]=t1;}
{SPILL;f_1337_14(S);FILL;}
{u32 t1=r2;int t2=X[atx(t1)];u32 t3=r7;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r7=wrap(r7,-1,0x3ff);a=(i64)(t2)<<32;y0=t4;}
{y1=4325376;}
{b=-((i64)y1*y0<<9);fv=0;fz=fe=b;y1=4063232;}
{int t1=X[0x1];{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;y0=t1;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r2;int t2=X[atx(t1)];int t3=Y[aty(r7)];r2=(r2+1)&0xffffff;a=(i64)(t2)<<32;y1=t3;}
{a=(i64)(-196608)<<32;}
{x0=251658;}
{fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;x0=4194304;}
{if(a>=b){b=a;fc=0;}else fc=1;a=(i64)(4194304)<<32;}
{int t1=sx(n1);fv=__builtin_sub_overflow(a,((i64)y0*y0<<9),&a);fz=fe=a;r1=(t1)&0xffffff;}
{int t1=lim(b);y1=t1;}
{fv=__builtin_sub_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;x1=-2097152;}
{int t1=lim(b);b=((i64)x1<<32);y1=t1;}
{int t1=sx(n1);fv=__builtin_sub_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;r5=(t1)&0xffffff;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;r4=(1)&0xffffff;}
if((fz!=0&&(fz<0)==fv))goto L1454;
{{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;}
{int t1=lim(a);{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;X[0x3]=t1;}
{int t1=lim(b);X[0x2]=t1;}
goto L1337;
L1454:;{int t1=lim(a);fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;X[0x3]=t1;}
{{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{int t1=lim(b);X[0x2]=t1;}
goto L1353;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_1459(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc133b=0;int lc1357=0;
goto L1459;
L1337:;;
{int t1=X[atx(r2)];x0=t1;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=(r1+1)&0xffffff;r4=(r4+1)&0xffffff;x1=t2;y0=t4;}
{int t1=x1;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
lc133b=8;if(!lc133b)goto L1349;
L133d:;{int t1=X[atx(r2)];int t2=Y[aty(r4)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t1;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=(r1+1)&0xffffff;r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{int t1=x0;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2-1)&0xffffff;r4=(r4+1)&0xffffff;b=((i64)y0*x0<<9);fv=0;fz=fe=b;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(up(a));u32 t2=r5;int t3=lim(up(a));r5=(r5+1)&0xffffff;X[tox(t2)]=t1;Y[toy(r2)]=t3;}
{int t1=X[atx(r2)];int t2=Y[aty(r4)];fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;x0=t1;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=(r1+1)&0xffffff;r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x1=t2;y0=t4;}
{int t1=x1;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(up(b));u32 t2=r5;int t3=lim(up(b));r5=(r5+1)&0xffffff;X[tox(t2)]=t1;Y[toy(r2)]=t3;} E133b:if(--lc133b>0)goto L133d;
L1349:;{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r-1)&0xffffff;}r2=t2;X[tox(t2)]=t1;}
;
SPILL;return;
L1353:;;
{int t1=X[atx(r2)];x0=t1;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=(r1+1)&0xffffff;r4=(r4+1)&0xffffff;x1=t2;y0=t4;}
{int t1=x1;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
lc1357=8;if(!lc1357)goto L1367;
L1359:;{int t1=X[atx(r2)];int t2=Y[aty(r4)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t1;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=(r1+1)&0xffffff;r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,1);fz=fe=a;x0=t2;y0=t4;}
{int t1=x0;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2-1)&0xffffff;r4=(r4+1)&0xffffff;b=((i64)y0*x0<<9);fv=0;fz=fe=b;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(up(a));u32 t2=r5;int t3=lim(up(a));r5=(r5+1)&0xffffff;X[tox(t2)]=t1;Y[toy(r2)]=t3;}
{int t1=X[atx(r2)];int t2=Y[aty(r4)];fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;x0=t1;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=(r1+1)&0xffffff;r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;b=rnd(b,1);fz=fe=b;x1=t2;y0=t4;}
{int t1=x1;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(up(b));u32 t2=r5;int t3=lim(up(b));r5=(r5+1)&0xffffff;X[tox(t2)]=t1;Y[toy(r2)]=t3;} E1357:if(--lc1357>0)goto L1359;
L1367:;{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r-1)&0xffffff;}r2=t2;X[tox(t2)]=t1;}
;
SPILL;return;
L1459:;{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;a=(i64)(t2)<<32;}
{{i64 s=a;int n=17;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)2612<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r0=(t1)&0xffffff;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7-1)&0xffffff;{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;y0=t2;}
{y1=4325376;}
{b=-((i64)y1*y0<<9);fv=0;fz=fe=b;y1=4063232;}
{int t1=sx(a>>8);{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x0=t1;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+1)&0xffffff;y1=t2;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+n0)&0xffffff;a=((i64)y1<<32);y0=t2;}
{int t1=lim(b);int t2=Y[aty(r7)];fv=__builtin_sub_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;x1=t1;y1=t2;}
{fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;b=(i64)(-196608)<<32;}
{x0=393216;}
{int t1=lim(a);a=((i64)x1<<32);y0=t1;}
{fv=__builtin_add_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;x0=4194304;}
{if(a>=b){b=a;fc=0;}else fc=1;a=(i64)(4194304)<<32;}
{fv=__builtin_sub_overflow(a,((i64)y0*y0<<9),&a);fz=fe=a;}
{int t1=lim(b);y1=t1;}
{fv=__builtin_sub_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;x1=-2097152;}
{int t1=lim(b);b=((i64)x1<<32);y1=t1;}
{int t1=sx(r1);fv=__builtin_sub_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;r5=(t1)&0xffffff;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;r4=(1)&0xffffff;}
if((fz!=0&&(fz<0)==fv))goto L147b;
{int t1=y0;{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;X[0x1]=t1;}
{fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;y1=-4194304;}
{int t1=lim(a);{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;X[0x3]=t1;}
{int t1=y1;a=-((i64)y0*y0<<9);fv=0;fz=fe=a;Y[0x1]=t1;}
{int t1=lim(b);{u64 q=((i64)y1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;X[0x2]=t1;}
{int t1=y1;{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;Y[0x2]=t1;}
{int t1=lim(a);Y[0x3]=t1;}
goto L1337;
L147b:;{int t1=y0;X[0x1]=t1;}
{fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;y1=-4194304;}
{int t1=lim(a);{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;X[0x3]=t1;}
{int t1=y1;a=-((i64)y0*y0<<9);fv=0;fz=fe=a;Y[0x1]=t1;}
{int t1=lim(b);{u64 q=((i64)y1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;X[0x2]=t1;}
{int t1=y1;{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;Y[0x2]=t1;}
{int t1=lim(a);Y[0x3]=t1;}
goto L1353;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_1459_7(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc133b=0;int lc1357=0;
goto L1459;
L1337:;;
{int t1=X[atx(r2)];x0=t1;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=(r1+1)&0xffffff;r4=(r4+1)&0xffffff;x1=t2;y0=t4;}
{int t1=x1;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
lc133b=8;if(!lc133b)goto L1349;
L133d:;{int t1=X[atx(r2)];int t2=Y[aty(r4)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t1;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=(r1+1)&0xffffff;r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{int t1=x0;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2-1)&0xffffff;r4=(r4+1)&0xffffff;b=((i64)y0*x0<<9);fv=0;fz=fe=b;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(up(a));u32 t2=r5;int t3=lim(up(a));r5=wrap(r5,1,0x3ff);X[tox(t2)]=t1;Y[toy(r2)]=t3;}
{int t1=X[atx(r2)];int t2=Y[aty(r4)];fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;x0=t1;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=(r1+1)&0xffffff;r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x1=t2;y0=t4;}
{int t1=x1;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(up(b));u32 t2=r5;int t3=lim(up(b));r5=wrap(r5,1,0x3ff);X[tox(t2)]=t1;Y[toy(r2)]=t3;} E133b:if(--lc133b>0)goto L133d;
L1349:;{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r-1)&0xffffff;}r2=t2;X[tox(t2)]=t1;}
;
SPILL;return;
L1353:;;
{int t1=X[atx(r2)];x0=t1;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=(r1+1)&0xffffff;r4=(r4+1)&0xffffff;x1=t2;y0=t4;}
{int t1=x1;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
lc1357=8;if(!lc1357)goto L1367;
L1359:;{int t1=X[atx(r2)];int t2=Y[aty(r4)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t1;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=(r1+1)&0xffffff;r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,1);fz=fe=a;x0=t2;y0=t4;}
{int t1=x0;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2-1)&0xffffff;r4=(r4+1)&0xffffff;b=((i64)y0*x0<<9);fv=0;fz=fe=b;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(up(a));u32 t2=r5;int t3=lim(up(a));r5=wrap(r5,1,0x3ff);X[tox(t2)]=t1;Y[toy(r2)]=t3;}
{int t1=X[atx(r2)];int t2=Y[aty(r4)];fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;x0=t1;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=(r1+1)&0xffffff;r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;b=rnd(b,1);fz=fe=b;x1=t2;y0=t4;}
{int t1=x1;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(up(b));u32 t2=r5;int t3=lim(up(b));r5=wrap(r5,1,0x3ff);X[tox(t2)]=t1;Y[toy(r2)]=t3;} E1357:if(--lc1357>0)goto L1359;
L1367:;{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r-1)&0xffffff;}r2=t2;X[tox(t2)]=t1;}
;
SPILL;return;
L1459:;{u32 t1=r7;int t2=Y[aty(t1)];r7=wrap(r7,1,0x3ff);a=(i64)(t2)<<32;}
{{i64 s=a;int n=17;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)2612<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r0=(t1)&0xffffff;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=wrap(r7,-1,0x3ff);{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;y0=t2;}
{y1=4325376;}
{b=-((i64)y1*y0<<9);fv=0;fz=fe=b;y1=4063232;}
{int t1=sx(a>>8);{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x0=t1;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+1)&0xffffff;y1=t2;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+n0)&0xffffff;a=((i64)y1<<32);y0=t2;}
{int t1=lim(b);int t2=Y[aty(r7)];fv=__builtin_sub_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;x1=t1;y1=t2;}
{fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;b=(i64)(-196608)<<32;}
{x0=393216;}
{int t1=lim(a);a=((i64)x1<<32);y0=t1;}
{fv=__builtin_add_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;x0=4194304;}
{if(a>=b){b=a;fc=0;}else fc=1;a=(i64)(4194304)<<32;}
{fv=__builtin_sub_overflow(a,((i64)y0*y0<<9),&a);fz=fe=a;}
{int t1=lim(b);y1=t1;}
{fv=__builtin_sub_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;x1=-2097152;}
{int t1=lim(b);b=((i64)x1<<32);y1=t1;}
{int t1=sx(r1);fv=__builtin_sub_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;r5=(t1)&0xffffff;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;r4=(1)&0xffffff;}
if((fz!=0&&(fz<0)==fv))goto L147b;
{int t1=y0;{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;X[0x1]=t1;}
{fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;y1=-4194304;}
{int t1=lim(a);{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;X[0x3]=t1;}
{int t1=y1;a=-((i64)y0*y0<<9);fv=0;fz=fe=a;Y[0x1]=t1;}
{int t1=lim(b);{u64 q=((i64)y1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;X[0x2]=t1;}
{int t1=y1;{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;Y[0x2]=t1;}
{int t1=lim(a);Y[0x3]=t1;}
goto L1337;
L147b:;{int t1=y0;X[0x1]=t1;}
{fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;y1=-4194304;}
{int t1=lim(a);{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;X[0x3]=t1;}
{int t1=y1;a=-((i64)y0*y0<<9);fv=0;fz=fe=a;Y[0x1]=t1;}
{int t1=lim(b);{u64 q=((i64)y1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;X[0x2]=t1;}
{int t1=y1;{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;Y[0x2]=t1;}
{int t1=lim(a);Y[0x3]=t1;}
goto L1353;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_1459_8(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc133b=0;int lc1357=0;
goto L1459;
L1337:;;
{int t1=X[atx(r2)];x0=t1;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=wrap(r1,1,0xf);r4=(r4+1)&0xffffff;x1=t2;y0=t4;}
{int t1=x1;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
lc133b=8;if(!lc133b)goto L1349;
L133d:;{int t1=X[atx(r2)];int t2=Y[aty(r4)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t1;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=wrap(r1,1,0xf);r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{int t1=x0;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2-1)&0xffffff;r4=(r4+1)&0xffffff;b=((i64)y0*x0<<9);fv=0;fz=fe=b;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(up(a));u32 t2=r5;int t3=lim(up(a));r5=(r5+1)&0xffffff;X[tox(t2)]=t1;Y[toy(r2)]=t3;}
{int t1=X[atx(r2)];int t2=Y[aty(r4)];fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;x0=t1;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=wrap(r1,1,0xf);r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x1=t2;y0=t4;}
{int t1=x1;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(up(b));u32 t2=r5;int t3=lim(up(b));r5=(r5+1)&0xffffff;X[tox(t2)]=t1;Y[toy(r2)]=t3;} E133b:if(--lc133b>0)goto L133d;
L1349:;{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r-1)&0xffffff;}r2=t2;X[tox(t2)]=t1;}
;
SPILL;return;
L1353:;;
{int t1=X[atx(r2)];x0=t1;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=wrap(r1,1,0xf);r4=(r4+1)&0xffffff;x1=t2;y0=t4;}
{int t1=x1;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
lc1357=8;if(!lc1357)goto L1367;
L1359:;{int t1=X[atx(r2)];int t2=Y[aty(r4)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t1;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=wrap(r1,1,0xf);r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,1);fz=fe=a;x0=t2;y0=t4;}
{int t1=x0;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2-1)&0xffffff;r4=(r4+1)&0xffffff;b=((i64)y0*x0<<9);fv=0;fz=fe=b;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(up(a));u32 t2=r5;int t3=lim(up(a));r5=(r5+1)&0xffffff;X[tox(t2)]=t1;Y[toy(r2)]=t3;}
{int t1=X[atx(r2)];int t2=Y[aty(r4)];fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;x0=t1;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=wrap(r1,1,0xf);r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;b=rnd(b,1);fz=fe=b;x1=t2;y0=t4;}
{int t1=x1;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(up(b));u32 t2=r5;int t3=lim(up(b));r5=(r5+1)&0xffffff;X[tox(t2)]=t1;Y[toy(r2)]=t3;} E1357:if(--lc1357>0)goto L1359;
L1367:;{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r-1)&0xffffff;}r2=t2;X[tox(t2)]=t1;}
;
SPILL;return;
L1459:;{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;a=(i64)(t2)<<32;}
{{i64 s=a;int n=17;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)2612<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r0=(t1)&0xffffff;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7-1)&0xffffff;{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;y0=t2;}
{y1=4325376;}
{b=-((i64)y1*y0<<9);fv=0;fz=fe=b;y1=4063232;}
{int t1=sx(a>>8);{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x0=t1;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+1)&0xffffff;y1=t2;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+n0)&0xffffff;a=((i64)y1<<32);y0=t2;}
{int t1=lim(b);int t2=Y[aty(r7)];fv=__builtin_sub_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;x1=t1;y1=t2;}
{fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;b=(i64)(-196608)<<32;}
{x0=393216;}
{int t1=lim(a);a=((i64)x1<<32);y0=t1;}
{fv=__builtin_add_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;x0=4194304;}
{if(a>=b){b=a;fc=0;}else fc=1;a=(i64)(4194304)<<32;}
{fv=__builtin_sub_overflow(a,((i64)y0*y0<<9),&a);fz=fe=a;}
{int t1=lim(b);y1=t1;}
{fv=__builtin_sub_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;x1=-2097152;}
{int t1=lim(b);b=((i64)x1<<32);y1=t1;}
{int t1=sx(r1);fv=__builtin_sub_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;r5=(t1)&0xffffff;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;r4=(1)&0xffffff;}
if((fz!=0&&(fz<0)==fv))goto L147b;
{int t1=y0;{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;X[0x1]=t1;}
{fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;y1=-4194304;}
{int t1=lim(a);{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;X[0x3]=t1;}
{int t1=y1;a=-((i64)y0*y0<<9);fv=0;fz=fe=a;Y[0x1]=t1;}
{int t1=lim(b);{u64 q=((i64)y1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;X[0x2]=t1;}
{int t1=y1;{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;Y[0x2]=t1;}
{int t1=lim(a);Y[0x3]=t1;}
goto L1337;
L147b:;{int t1=y0;X[0x1]=t1;}
{fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;y1=-4194304;}
{int t1=lim(a);{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;X[0x3]=t1;}
{int t1=y1;a=-((i64)y0*y0<<9);fv=0;fz=fe=a;Y[0x1]=t1;}
{int t1=lim(b);{u64 q=((i64)y1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;X[0x2]=t1;}
{int t1=y1;{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;Y[0x2]=t1;}
{int t1=lim(a);Y[0x3]=t1;}
goto L1353;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_1459_14(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc133b=0;int lc1357=0;
goto L1459;
L1337:;;
{int t1=X[atx(r2)];x0=t1;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=wrap(r1,1,0xf);r4=(r4+1)&0xffffff;x1=t2;y0=t4;}
{int t1=x1;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
lc133b=8;if(!lc133b)goto L1349;
L133d:;{int t1=X[atx(r2)];int t2=Y[aty(r4)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t1;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=wrap(r1,1,0xf);r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{int t1=x0;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2-1)&0xffffff;r4=(r4+1)&0xffffff;b=((i64)y0*x0<<9);fv=0;fz=fe=b;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(up(a));u32 t2=r5;int t3=lim(up(a));r5=wrap(r5,1,0x3ff);X[tox(t2)]=t1;Y[toy(r2)]=t3;}
{int t1=X[atx(r2)];int t2=Y[aty(r4)];fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;x0=t1;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=wrap(r1,1,0xf);r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x1=t2;y0=t4;}
{int t1=x1;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(up(b));u32 t2=r5;int t3=lim(up(b));r5=wrap(r5,1,0x3ff);X[tox(t2)]=t1;Y[toy(r2)]=t3;} E133b:if(--lc133b>0)goto L133d;
L1349:;{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r-1)&0xffffff;}r2=t2;X[tox(t2)]=t1;}
;
SPILL;return;
L1353:;;
{int t1=X[atx(r2)];x0=t1;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=wrap(r1,1,0xf);r4=(r4+1)&0xffffff;x1=t2;y0=t4;}
{int t1=x1;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
lc1357=8;if(!lc1357)goto L1367;
L1359:;{int t1=X[atx(r2)];int t2=Y[aty(r4)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t1;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=wrap(r1,1,0xf);r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,1);fz=fe=a;x0=t2;y0=t4;}
{int t1=x0;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2-1)&0xffffff;r4=(r4+1)&0xffffff;b=((i64)y0*x0<<9);fv=0;fz=fe=b;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(up(a));u32 t2=r5;int t3=lim(up(a));r5=wrap(r5,1,0x3ff);X[tox(t2)]=t1;Y[toy(r2)]=t3;}
{int t1=X[atx(r2)];int t2=Y[aty(r4)];fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;x0=t1;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=wrap(r1,1,0xf);r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;b=rnd(b,1);fz=fe=b;x1=t2;y0=t4;}
{int t1=x1;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(up(b));u32 t2=r5;int t3=lim(up(b));r5=wrap(r5,1,0x3ff);X[tox(t2)]=t1;Y[toy(r2)]=t3;} E1357:if(--lc1357>0)goto L1359;
L1367:;{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r-1)&0xffffff;}r2=t2;X[tox(t2)]=t1;}
;
SPILL;return;
L1459:;{u32 t1=r7;int t2=Y[aty(t1)];r7=wrap(r7,1,0x3ff);a=(i64)(t2)<<32;}
{{i64 s=a;int n=17;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)2612<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r0=(t1)&0xffffff;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=wrap(r7,-1,0x3ff);{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;y0=t2;}
{y1=4325376;}
{b=-((i64)y1*y0<<9);fv=0;fz=fe=b;y1=4063232;}
{int t1=sx(a>>8);{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x0=t1;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+1)&0xffffff;y1=t2;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+n0)&0xffffff;a=((i64)y1<<32);y0=t2;}
{int t1=lim(b);int t2=Y[aty(r7)];fv=__builtin_sub_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;x1=t1;y1=t2;}
{fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;b=(i64)(-196608)<<32;}
{x0=393216;}
{int t1=lim(a);a=((i64)x1<<32);y0=t1;}
{fv=__builtin_add_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;x0=4194304;}
{if(a>=b){b=a;fc=0;}else fc=1;a=(i64)(4194304)<<32;}
{fv=__builtin_sub_overflow(a,((i64)y0*y0<<9),&a);fz=fe=a;}
{int t1=lim(b);y1=t1;}
{fv=__builtin_sub_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;x1=-2097152;}
{int t1=lim(b);b=((i64)x1<<32);y1=t1;}
{int t1=sx(r1);fv=__builtin_sub_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;r5=(t1)&0xffffff;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;r4=(1)&0xffffff;}
if((fz!=0&&(fz<0)==fv))goto L147b;
{int t1=y0;{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;X[0x1]=t1;}
{fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;y1=-4194304;}
{int t1=lim(a);{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;X[0x3]=t1;}
{int t1=y1;a=-((i64)y0*y0<<9);fv=0;fz=fe=a;Y[0x1]=t1;}
{int t1=lim(b);{u64 q=((i64)y1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;X[0x2]=t1;}
{int t1=y1;{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;Y[0x2]=t1;}
{int t1=lim(a);Y[0x3]=t1;}
goto L1337;
L147b:;{int t1=y0;X[0x1]=t1;}
{fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;y1=-4194304;}
{int t1=lim(a);{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;X[0x3]=t1;}
{int t1=y1;a=-((i64)y0*y0<<9);fv=0;fz=fe=a;Y[0x1]=t1;}
{int t1=lim(b);{u64 q=((i64)y1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;X[0x2]=t1;}
{int t1=y1;{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;Y[0x2]=t1;}
{int t1=lim(a);Y[0x3]=t1;}
goto L1353;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_1474(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc133b=0;
goto L1474;
L1337:;;
{int t1=X[atx(r2)];x0=t1;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=(r1+1)&0xffffff;r4=(r4+1)&0xffffff;x1=t2;y0=t4;}
{int t1=x1;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
lc133b=8;if(!lc133b)goto L1349;
L133d:;{int t1=X[atx(r2)];int t2=Y[aty(r4)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t1;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=(r1+1)&0xffffff;r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{int t1=x0;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2-1)&0xffffff;r4=(r4+1)&0xffffff;b=((i64)y0*x0<<9);fv=0;fz=fe=b;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(up(a));u32 t2=r5;int t3=lim(up(a));r5=(r5+1)&0xffffff;X[tox(t2)]=t1;Y[toy(r2)]=t3;}
{int t1=X[atx(r2)];int t2=Y[aty(r4)];fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;x0=t1;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=(r1+1)&0xffffff;r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x1=t2;y0=t4;}
{int t1=x1;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(up(b));u32 t2=r5;int t3=lim(up(b));r5=(r5+1)&0xffffff;X[tox(t2)]=t1;Y[toy(r2)]=t3;} E133b:if(--lc133b>0)goto L133d;
L1349:;{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r-1)&0xffffff;}r2=t2;X[tox(t2)]=t1;}
;
SPILL;return;
L1474:;{int t1=lim(a);{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;X[0x3]=t1;}
{int t1=y1;a=-((i64)y0*y0<<9);fv=0;fz=fe=a;Y[0x1]=t1;}
{int t1=lim(b);{u64 q=((i64)y1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;X[0x2]=t1;}
{int t1=y1;{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;Y[0x2]=t1;}
{int t1=lim(a);Y[0x3]=t1;}
goto L1337;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_1474_7(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc133b=0;
goto L1474;
L1337:;;
{int t1=X[atx(r2)];x0=t1;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=(r1+1)&0xffffff;r4=(r4+1)&0xffffff;x1=t2;y0=t4;}
{int t1=x1;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
lc133b=8;if(!lc133b)goto L1349;
L133d:;{int t1=X[atx(r2)];int t2=Y[aty(r4)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t1;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=(r1+1)&0xffffff;r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{int t1=x0;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2-1)&0xffffff;r4=(r4+1)&0xffffff;b=((i64)y0*x0<<9);fv=0;fz=fe=b;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(up(a));u32 t2=r5;int t3=lim(up(a));r5=wrap(r5,1,0x3ff);X[tox(t2)]=t1;Y[toy(r2)]=t3;}
{int t1=X[atx(r2)];int t2=Y[aty(r4)];fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;x0=t1;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=(r1+1)&0xffffff;r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x1=t2;y0=t4;}
{int t1=x1;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(up(b));u32 t2=r5;int t3=lim(up(b));r5=wrap(r5,1,0x3ff);X[tox(t2)]=t1;Y[toy(r2)]=t3;} E133b:if(--lc133b>0)goto L133d;
L1349:;{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r-1)&0xffffff;}r2=t2;X[tox(t2)]=t1;}
;
SPILL;return;
L1474:;{int t1=lim(a);{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;X[0x3]=t1;}
{int t1=y1;a=-((i64)y0*y0<<9);fv=0;fz=fe=a;Y[0x1]=t1;}
{int t1=lim(b);{u64 q=((i64)y1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;X[0x2]=t1;}
{int t1=y1;{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;Y[0x2]=t1;}
{int t1=lim(a);Y[0x3]=t1;}
goto L1337;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_1474_8(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc133b=0;
goto L1474;
L1337:;;
{int t1=X[atx(r2)];x0=t1;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=wrap(r1,1,0xf);r4=(r4+1)&0xffffff;x1=t2;y0=t4;}
{int t1=x1;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
lc133b=8;if(!lc133b)goto L1349;
L133d:;{int t1=X[atx(r2)];int t2=Y[aty(r4)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t1;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=wrap(r1,1,0xf);r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{int t1=x0;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2-1)&0xffffff;r4=(r4+1)&0xffffff;b=((i64)y0*x0<<9);fv=0;fz=fe=b;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(up(a));u32 t2=r5;int t3=lim(up(a));r5=(r5+1)&0xffffff;X[tox(t2)]=t1;Y[toy(r2)]=t3;}
{int t1=X[atx(r2)];int t2=Y[aty(r4)];fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;x0=t1;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=wrap(r1,1,0xf);r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x1=t2;y0=t4;}
{int t1=x1;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(up(b));u32 t2=r5;int t3=lim(up(b));r5=(r5+1)&0xffffff;X[tox(t2)]=t1;Y[toy(r2)]=t3;} E133b:if(--lc133b>0)goto L133d;
L1349:;{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r-1)&0xffffff;}r2=t2;X[tox(t2)]=t1;}
;
SPILL;return;
L1474:;{int t1=lim(a);{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;X[0x3]=t1;}
{int t1=y1;a=-((i64)y0*y0<<9);fv=0;fz=fe=a;Y[0x1]=t1;}
{int t1=lim(b);{u64 q=((i64)y1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;X[0x2]=t1;}
{int t1=y1;{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;Y[0x2]=t1;}
{int t1=lim(a);Y[0x3]=t1;}
goto L1337;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_1474_14(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc133b=0;
goto L1474;
L1337:;;
{int t1=X[atx(r2)];x0=t1;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=wrap(r1,1,0xf);r4=(r4+1)&0xffffff;x1=t2;y0=t4;}
{int t1=x1;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
lc133b=8;if(!lc133b)goto L1349;
L133d:;{int t1=X[atx(r2)];int t2=Y[aty(r4)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t1;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=wrap(r1,1,0xf);r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{int t1=x0;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2-1)&0xffffff;r4=(r4+1)&0xffffff;b=((i64)y0*x0<<9);fv=0;fz=fe=b;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(up(a));u32 t2=r5;int t3=lim(up(a));r5=wrap(r5,1,0x3ff);X[tox(t2)]=t1;Y[toy(r2)]=t3;}
{int t1=X[atx(r2)];int t2=Y[aty(r4)];fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;x0=t1;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=wrap(r1,1,0xf);r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x1=t2;y0=t4;}
{int t1=x1;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(up(b));u32 t2=r5;int t3=lim(up(b));r5=wrap(r5,1,0x3ff);X[tox(t2)]=t1;Y[toy(r2)]=t3;} E133b:if(--lc133b>0)goto L133d;
L1349:;{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r-1)&0xffffff;}r2=t2;X[tox(t2)]=t1;}
;
SPILL;return;
L1474:;{int t1=lim(a);{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;X[0x3]=t1;}
{int t1=y1;a=-((i64)y0*y0<<9);fv=0;fz=fe=a;Y[0x1]=t1;}
{int t1=lim(b);{u64 q=((i64)y1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;X[0x2]=t1;}
{int t1=y1;{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;Y[0x2]=t1;}
{int t1=lim(a);Y[0x3]=t1;}
goto L1337;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.r7=r7;S.n1=n1;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;r7=S.r7;n1=S.n1;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_1484(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n1=S.n1;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc133b=0;int lc1357=0;
goto L1484;
L1337:;;
{int t1=X[atx(r2)];x0=t1;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=(r1+1)&0xffffff;r4=(r4+1)&0xffffff;x1=t2;y0=t4;}
{int t1=x1;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
lc133b=8;if(!lc133b)goto L1349;
L133d:;{int t1=X[atx(r2)];int t2=Y[aty(r4)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t1;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=(r1+1)&0xffffff;r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{int t1=x0;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2-1)&0xffffff;r4=(r4+1)&0xffffff;b=((i64)y0*x0<<9);fv=0;fz=fe=b;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(up(a));u32 t2=r5;int t3=lim(up(a));r5=(r5+1)&0xffffff;X[tox(t2)]=t1;Y[toy(r2)]=t3;}
{int t1=X[atx(r2)];int t2=Y[aty(r4)];fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;x0=t1;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=(r1+1)&0xffffff;r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x1=t2;y0=t4;}
{int t1=x1;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(up(b));u32 t2=r5;int t3=lim(up(b));r5=(r5+1)&0xffffff;X[tox(t2)]=t1;Y[toy(r2)]=t3;} E133b:if(--lc133b>0)goto L133d;
L1349:;{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r-1)&0xffffff;}r2=t2;X[tox(t2)]=t1;}
;
SPILL;return;
L1353:;;
{int t1=X[atx(r2)];x0=t1;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=(r1+1)&0xffffff;r4=(r4+1)&0xffffff;x1=t2;y0=t4;}
{int t1=x1;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
lc1357=8;if(!lc1357)goto L1367;
L1359:;{int t1=X[atx(r2)];int t2=Y[aty(r4)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t1;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=(r1+1)&0xffffff;r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,1);fz=fe=a;x0=t2;y0=t4;}
{int t1=x0;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2-1)&0xffffff;r4=(r4+1)&0xffffff;b=((i64)y0*x0<<9);fv=0;fz=fe=b;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(up(a));u32 t2=r5;int t3=lim(up(a));r5=(r5+1)&0xffffff;X[tox(t2)]=t1;Y[toy(r2)]=t3;}
{int t1=X[atx(r2)];int t2=Y[aty(r4)];fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;x0=t1;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=(r1+1)&0xffffff;r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;b=rnd(b,1);fz=fe=b;x1=t2;y0=t4;}
{int t1=x1;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(up(b));u32 t2=r5;int t3=lim(up(b));r5=(r5+1)&0xffffff;X[tox(t2)]=t1;Y[toy(r2)]=t3;} E1357:if(--lc1357>0)goto L1359;
L1367:;{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r-1)&0xffffff;}r2=t2;X[tox(t2)]=t1;}
;
SPILL;return;
L1399:;{int t1=lim(a);fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;X[0x3]=t1;}
{{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{int t1=lim(b);X[0x2]=t1;}
goto L1353;
L1484:;{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;b=0;fz=fe=0;fv=0;a=(i64)(t2)<<32;}
{{i64 s=a;int n=17;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)2612<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{int t1=sx(r1);n1=(t1)&0xffffff;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r0=(t1)&0xffffff;}
{{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;r4=(1)&0xffffff;}
{int t1=sx(a>>8);x0=t1;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+1)&0xffffff;a=0;fz=fe=0;fv=0;y1=t2;}
{int t1=Y[aty(r0)];{u64 q=((i64)y1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;y0=t1;}
{fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;}
{fv=__builtin_sub_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;b=(i64)(-7340032)<<32;}
{if(a>=b){b=a;fc=0;}else fc=1;a=(i64)(4194304)<<32;}
{int t1=sx(r1);fv=b==INT64_MIN;b=(i64)(0-(u64)b);fz=fe=b;r5=(t1)&0xffffff;}
{{u64 q=b;fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=2097152;}
{int t1=lim(b);{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;y0=t1;}
{int t1=lim(b);fv=__builtin_sub_overflow(b,((i64)y0*y0<<9),&b);fz=fe=b;X[0x1]=t1;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;y1=-4194304;}
{int t1=lim(a);a=-((i64)y0*y0<<9);fv=0;fz=fe=a;X[0x3]=t1;}
{int t1=y1;{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;Y[0x1]=t1;}
{int t1=y1;{u64 q=((i64)y1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;Y[0x2]=t1;}
{int t1=lim(b);{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;X[0x2]=t1;}
{int t1=lim(a);Y[0x3]=t1;}
{SPILL;f_1337(S);FILL;}
{u32 t1=r2;int t2=X[atx(t1)];u32 t3=r7;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r7=(r7-1)&0xffffff;a=(i64)(t2)<<32;y0=t4;}
{y1=4325376;}
{b=-((i64)y1*y0<<9);fv=0;fz=fe=b;y1=4063232;}
{int t1=X[0x1];{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;y0=t1;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r2;int t2=X[atx(t1)];int t3=Y[aty(r7)];r2=(r2+1)&0xffffff;a=(i64)(t2)<<32;y1=t3;}
{a=(i64)(-196608)<<32;}
{x0=393216;}
{fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;x0=4194304;}
{if(a>=b){b=a;fc=0;}else fc=1;a=(i64)(4194304)<<32;}
{int t1=sx(n1);fv=__builtin_sub_overflow(a,((i64)y0*y0<<9),&a);fz=fe=a;r1=(t1)&0xffffff;}
{int t1=lim(b);y1=t1;}
{fv=__builtin_sub_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;x1=-2097152;}
{int t1=lim(b);b=((i64)x1<<32);y1=t1;}
{int t1=sx(n1);fv=__builtin_sub_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;r5=(t1)&0xffffff;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;r4=(1)&0xffffff;}
if((fz!=0&&(fz<0)==fv))goto L1399;
{int t1=y0;{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;X[0x1]=t1;}
{fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;}
{int t1=lim(a);{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;X[0x3]=t1;}
{int t1=lim(b);X[0x2]=t1;}
goto L1337;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.r7=r7;S.n1=n1;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;r7=S.r7;n1=S.n1;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_1484_7(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n1=S.n1;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc133b=0;int lc1357=0;
goto L1484;
L1337:;;
{int t1=X[atx(r2)];x0=t1;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=(r1+1)&0xffffff;r4=(r4+1)&0xffffff;x1=t2;y0=t4;}
{int t1=x1;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
lc133b=8;if(!lc133b)goto L1349;
L133d:;{int t1=X[atx(r2)];int t2=Y[aty(r4)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t1;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=(r1+1)&0xffffff;r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{int t1=x0;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2-1)&0xffffff;r4=(r4+1)&0xffffff;b=((i64)y0*x0<<9);fv=0;fz=fe=b;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(up(a));u32 t2=r5;int t3=lim(up(a));r5=wrap(r5,1,0x3ff);X[tox(t2)]=t1;Y[toy(r2)]=t3;}
{int t1=X[atx(r2)];int t2=Y[aty(r4)];fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;x0=t1;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=(r1+1)&0xffffff;r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x1=t2;y0=t4;}
{int t1=x1;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(up(b));u32 t2=r5;int t3=lim(up(b));r5=wrap(r5,1,0x3ff);X[tox(t2)]=t1;Y[toy(r2)]=t3;} E133b:if(--lc133b>0)goto L133d;
L1349:;{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r-1)&0xffffff;}r2=t2;X[tox(t2)]=t1;}
;
SPILL;return;
L1353:;;
{int t1=X[atx(r2)];x0=t1;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=(r1+1)&0xffffff;r4=(r4+1)&0xffffff;x1=t2;y0=t4;}
{int t1=x1;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
lc1357=8;if(!lc1357)goto L1367;
L1359:;{int t1=X[atx(r2)];int t2=Y[aty(r4)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t1;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=(r1+1)&0xffffff;r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,1);fz=fe=a;x0=t2;y0=t4;}
{int t1=x0;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2-1)&0xffffff;r4=(r4+1)&0xffffff;b=((i64)y0*x0<<9);fv=0;fz=fe=b;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(up(a));u32 t2=r5;int t3=lim(up(a));r5=wrap(r5,1,0x3ff);X[tox(t2)]=t1;Y[toy(r2)]=t3;}
{int t1=X[atx(r2)];int t2=Y[aty(r4)];fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;x0=t1;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=(r1+1)&0xffffff;r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;b=rnd(b,1);fz=fe=b;x1=t2;y0=t4;}
{int t1=x1;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(up(b));u32 t2=r5;int t3=lim(up(b));r5=wrap(r5,1,0x3ff);X[tox(t2)]=t1;Y[toy(r2)]=t3;} E1357:if(--lc1357>0)goto L1359;
L1367:;{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r-1)&0xffffff;}r2=t2;X[tox(t2)]=t1;}
;
SPILL;return;
L1399:;{int t1=lim(a);fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;X[0x3]=t1;}
{{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{int t1=lim(b);X[0x2]=t1;}
goto L1353;
L1484:;{u32 t1=r7;int t2=Y[aty(t1)];r7=wrap(r7,1,0x3ff);b=0;fz=fe=0;fv=0;a=(i64)(t2)<<32;}
{{i64 s=a;int n=17;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)2612<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{int t1=sx(r1);n1=(t1)&0xffffff;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r0=(t1)&0xffffff;}
{{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;r4=(1)&0xffffff;}
{int t1=sx(a>>8);x0=t1;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+1)&0xffffff;a=0;fz=fe=0;fv=0;y1=t2;}
{int t1=Y[aty(r0)];{u64 q=((i64)y1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;y0=t1;}
{fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;}
{fv=__builtin_sub_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;b=(i64)(-7340032)<<32;}
{if(a>=b){b=a;fc=0;}else fc=1;a=(i64)(4194304)<<32;}
{int t1=sx(r1);fv=b==INT64_MIN;b=(i64)(0-(u64)b);fz=fe=b;r5=(t1)&0xffffff;}
{{u64 q=b;fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=2097152;}
{int t1=lim(b);{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;y0=t1;}
{int t1=lim(b);fv=__builtin_sub_overflow(b,((i64)y0*y0<<9),&b);fz=fe=b;X[0x1]=t1;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;y1=-4194304;}
{int t1=lim(a);a=-((i64)y0*y0<<9);fv=0;fz=fe=a;X[0x3]=t1;}
{int t1=y1;{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;Y[0x1]=t1;}
{int t1=y1;{u64 q=((i64)y1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;Y[0x2]=t1;}
{int t1=lim(b);{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;X[0x2]=t1;}
{int t1=lim(a);Y[0x3]=t1;}
{SPILL;f_1337_7(S);FILL;}
{u32 t1=r2;int t2=X[atx(t1)];u32 t3=r7;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r7=wrap(r7,-1,0x3ff);a=(i64)(t2)<<32;y0=t4;}
{y1=4325376;}
{b=-((i64)y1*y0<<9);fv=0;fz=fe=b;y1=4063232;}
{int t1=X[0x1];{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;y0=t1;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r2;int t2=X[atx(t1)];int t3=Y[aty(r7)];r2=(r2+1)&0xffffff;a=(i64)(t2)<<32;y1=t3;}
{a=(i64)(-196608)<<32;}
{x0=393216;}
{fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;x0=4194304;}
{if(a>=b){b=a;fc=0;}else fc=1;a=(i64)(4194304)<<32;}
{int t1=sx(n1);fv=__builtin_sub_overflow(a,((i64)y0*y0<<9),&a);fz=fe=a;r1=(t1)&0xffffff;}
{int t1=lim(b);y1=t1;}
{fv=__builtin_sub_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;x1=-2097152;}
{int t1=lim(b);b=((i64)x1<<32);y1=t1;}
{int t1=sx(n1);fv=__builtin_sub_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;r5=(t1)&0xffffff;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;r4=(1)&0xffffff;}
if((fz!=0&&(fz<0)==fv))goto L1399;
{int t1=y0;{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;X[0x1]=t1;}
{fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;}
{int t1=lim(a);{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;X[0x3]=t1;}
{int t1=lim(b);X[0x2]=t1;}
goto L1337;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.r7=r7;S.n1=n1;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;r7=S.r7;n1=S.n1;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_1484_8(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n1=S.n1;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc133b=0;int lc1357=0;
goto L1484;
L1337:;;
{int t1=X[atx(r2)];x0=t1;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=wrap(r1,1,0xf);r4=(r4+1)&0xffffff;x1=t2;y0=t4;}
{int t1=x1;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
lc133b=8;if(!lc133b)goto L1349;
L133d:;{int t1=X[atx(r2)];int t2=Y[aty(r4)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t1;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=wrap(r1,1,0xf);r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{int t1=x0;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2-1)&0xffffff;r4=(r4+1)&0xffffff;b=((i64)y0*x0<<9);fv=0;fz=fe=b;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(up(a));u32 t2=r5;int t3=lim(up(a));r5=(r5+1)&0xffffff;X[tox(t2)]=t1;Y[toy(r2)]=t3;}
{int t1=X[atx(r2)];int t2=Y[aty(r4)];fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;x0=t1;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=wrap(r1,1,0xf);r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x1=t2;y0=t4;}
{int t1=x1;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(up(b));u32 t2=r5;int t3=lim(up(b));r5=(r5+1)&0xffffff;X[tox(t2)]=t1;Y[toy(r2)]=t3;} E133b:if(--lc133b>0)goto L133d;
L1349:;{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r-1)&0xffffff;}r2=t2;X[tox(t2)]=t1;}
;
SPILL;return;
L1353:;;
{int t1=X[atx(r2)];x0=t1;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=wrap(r1,1,0xf);r4=(r4+1)&0xffffff;x1=t2;y0=t4;}
{int t1=x1;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
lc1357=8;if(!lc1357)goto L1367;
L1359:;{int t1=X[atx(r2)];int t2=Y[aty(r4)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t1;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=wrap(r1,1,0xf);r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,1);fz=fe=a;x0=t2;y0=t4;}
{int t1=x0;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2-1)&0xffffff;r4=(r4+1)&0xffffff;b=((i64)y0*x0<<9);fv=0;fz=fe=b;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(up(a));u32 t2=r5;int t3=lim(up(a));r5=(r5+1)&0xffffff;X[tox(t2)]=t1;Y[toy(r2)]=t3;}
{int t1=X[atx(r2)];int t2=Y[aty(r4)];fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;x0=t1;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=wrap(r1,1,0xf);r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;b=rnd(b,1);fz=fe=b;x1=t2;y0=t4;}
{int t1=x1;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(up(b));u32 t2=r5;int t3=lim(up(b));r5=(r5+1)&0xffffff;X[tox(t2)]=t1;Y[toy(r2)]=t3;} E1357:if(--lc1357>0)goto L1359;
L1367:;{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r-1)&0xffffff;}r2=t2;X[tox(t2)]=t1;}
;
SPILL;return;
L1399:;{int t1=lim(a);fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;X[0x3]=t1;}
{{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{int t1=lim(b);X[0x2]=t1;}
goto L1353;
L1484:;{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;b=0;fz=fe=0;fv=0;a=(i64)(t2)<<32;}
{{i64 s=a;int n=17;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)2612<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{int t1=sx(r1);n1=(t1)&0xffffff;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r0=(t1)&0xffffff;}
{{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;r4=(1)&0xffffff;}
{int t1=sx(a>>8);x0=t1;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+1)&0xffffff;a=0;fz=fe=0;fv=0;y1=t2;}
{int t1=Y[aty(r0)];{u64 q=((i64)y1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;y0=t1;}
{fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;}
{fv=__builtin_sub_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;b=(i64)(-7340032)<<32;}
{if(a>=b){b=a;fc=0;}else fc=1;a=(i64)(4194304)<<32;}
{int t1=sx(r1);fv=b==INT64_MIN;b=(i64)(0-(u64)b);fz=fe=b;r5=(t1)&0xffffff;}
{{u64 q=b;fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=2097152;}
{int t1=lim(b);{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;y0=t1;}
{int t1=lim(b);fv=__builtin_sub_overflow(b,((i64)y0*y0<<9),&b);fz=fe=b;X[0x1]=t1;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;y1=-4194304;}
{int t1=lim(a);a=-((i64)y0*y0<<9);fv=0;fz=fe=a;X[0x3]=t1;}
{int t1=y1;{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;Y[0x1]=t1;}
{int t1=y1;{u64 q=((i64)y1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;Y[0x2]=t1;}
{int t1=lim(b);{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;X[0x2]=t1;}
{int t1=lim(a);Y[0x3]=t1;}
{SPILL;f_1337_8(S);FILL;}
{u32 t1=r2;int t2=X[atx(t1)];u32 t3=r7;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r7=(r7-1)&0xffffff;a=(i64)(t2)<<32;y0=t4;}
{y1=4325376;}
{b=-((i64)y1*y0<<9);fv=0;fz=fe=b;y1=4063232;}
{int t1=X[0x1];{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;y0=t1;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r2;int t2=X[atx(t1)];int t3=Y[aty(r7)];r2=(r2+1)&0xffffff;a=(i64)(t2)<<32;y1=t3;}
{a=(i64)(-196608)<<32;}
{x0=393216;}
{fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;x0=4194304;}
{if(a>=b){b=a;fc=0;}else fc=1;a=(i64)(4194304)<<32;}
{int t1=sx(n1);fv=__builtin_sub_overflow(a,((i64)y0*y0<<9),&a);fz=fe=a;r1=(t1)&0xffffff;}
{int t1=lim(b);y1=t1;}
{fv=__builtin_sub_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;x1=-2097152;}
{int t1=lim(b);b=((i64)x1<<32);y1=t1;}
{int t1=sx(n1);fv=__builtin_sub_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;r5=(t1)&0xffffff;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;r4=(1)&0xffffff;}
if((fz!=0&&(fz<0)==fv))goto L1399;
{int t1=y0;{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;X[0x1]=t1;}
{fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;}
{int t1=lim(a);{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;X[0x3]=t1;}
{int t1=lim(b);X[0x2]=t1;}
goto L1337;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.r7=r7;S.n1=n1;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;r7=S.r7;n1=S.n1;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_1484_14(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n1=S.n1;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc133b=0;int lc1357=0;
goto L1484;
L1337:;;
{int t1=X[atx(r2)];x0=t1;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=wrap(r1,1,0xf);r4=(r4+1)&0xffffff;x1=t2;y0=t4;}
{int t1=x1;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
lc133b=8;if(!lc133b)goto L1349;
L133d:;{int t1=X[atx(r2)];int t2=Y[aty(r4)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t1;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=wrap(r1,1,0xf);r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{int t1=x0;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2-1)&0xffffff;r4=(r4+1)&0xffffff;b=((i64)y0*x0<<9);fv=0;fz=fe=b;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(up(a));u32 t2=r5;int t3=lim(up(a));r5=wrap(r5,1,0x3ff);X[tox(t2)]=t1;Y[toy(r2)]=t3;}
{int t1=X[atx(r2)];int t2=Y[aty(r4)];fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;x0=t1;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=wrap(r1,1,0xf);r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x1=t2;y0=t4;}
{int t1=x1;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(up(b));u32 t2=r5;int t3=lim(up(b));r5=wrap(r5,1,0x3ff);X[tox(t2)]=t1;Y[toy(r2)]=t3;} E133b:if(--lc133b>0)goto L133d;
L1349:;{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r-1)&0xffffff;}r2=t2;X[tox(t2)]=t1;}
;
SPILL;return;
L1353:;;
{int t1=X[atx(r2)];x0=t1;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=wrap(r1,1,0xf);r4=(r4+1)&0xffffff;x1=t2;y0=t4;}
{int t1=x1;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
lc1357=8;if(!lc1357)goto L1367;
L1359:;{int t1=X[atx(r2)];int t2=Y[aty(r4)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t1;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=wrap(r1,1,0xf);r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,1);fz=fe=a;x0=t2;y0=t4;}
{int t1=x0;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2-1)&0xffffff;r4=(r4+1)&0xffffff;b=((i64)y0*x0<<9);fv=0;fz=fe=b;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(up(a));u32 t2=r5;int t3=lim(up(a));r5=wrap(r5,1,0x3ff);X[tox(t2)]=t1;Y[toy(r2)]=t3;}
{int t1=X[atx(r2)];int t2=Y[aty(r4)];fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;x0=t1;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r2=(r2-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r1=wrap(r1,1,0xf);r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;b=rnd(b,1);fz=fe=b;x1=t2;y0=t4;}
{int t1=x1;u32 t2=r2;u32 t3=r4;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r4=(r4+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(up(b));u32 t2=r5;int t3=lim(up(b));r5=wrap(r5,1,0x3ff);X[tox(t2)]=t1;Y[toy(r2)]=t3;} E1357:if(--lc1357>0)goto L1359;
L1367:;{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r-1)&0xffffff;}r2=t2;X[tox(t2)]=t1;}
;
SPILL;return;
L1399:;{int t1=lim(a);fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;X[0x3]=t1;}
{{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{int t1=lim(b);X[0x2]=t1;}
goto L1353;
L1484:;{u32 t1=r7;int t2=Y[aty(t1)];r7=wrap(r7,1,0x3ff);b=0;fz=fe=0;fv=0;a=(i64)(t2)<<32;}
{{i64 s=a;int n=17;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)2612<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{int t1=sx(r1);n1=(t1)&0xffffff;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r0=(t1)&0xffffff;}
{{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;r4=(1)&0xffffff;}
{int t1=sx(a>>8);x0=t1;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+1)&0xffffff;a=0;fz=fe=0;fv=0;y1=t2;}
{int t1=Y[aty(r0)];{u64 q=((i64)y1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;y0=t1;}
{fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;}
{fv=__builtin_sub_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;b=(i64)(-7340032)<<32;}
{if(a>=b){b=a;fc=0;}else fc=1;a=(i64)(4194304)<<32;}
{int t1=sx(r1);fv=b==INT64_MIN;b=(i64)(0-(u64)b);fz=fe=b;r5=(t1)&0xffffff;}
{{u64 q=b;fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=2097152;}
{int t1=lim(b);{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;y0=t1;}
{int t1=lim(b);fv=__builtin_sub_overflow(b,((i64)y0*y0<<9),&b);fz=fe=b;X[0x1]=t1;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;y1=-4194304;}
{int t1=lim(a);a=-((i64)y0*y0<<9);fv=0;fz=fe=a;X[0x3]=t1;}
{int t1=y1;{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;Y[0x1]=t1;}
{int t1=y1;{u64 q=((i64)y1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;Y[0x2]=t1;}
{int t1=lim(b);{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;X[0x2]=t1;}
{int t1=lim(a);Y[0x3]=t1;}
{SPILL;f_1337_14(S);FILL;}
{u32 t1=r2;int t2=X[atx(t1)];u32 t3=r7;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r7=wrap(r7,-1,0x3ff);a=(i64)(t2)<<32;y0=t4;}
{y1=4325376;}
{b=-((i64)y1*y0<<9);fv=0;fz=fe=b;y1=4063232;}
{int t1=X[0x1];{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;y0=t1;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r2;int t2=X[atx(t1)];int t3=Y[aty(r7)];r2=(r2+1)&0xffffff;a=(i64)(t2)<<32;y1=t3;}
{a=(i64)(-196608)<<32;}
{x0=393216;}
{fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;x0=4194304;}
{if(a>=b){b=a;fc=0;}else fc=1;a=(i64)(4194304)<<32;}
{int t1=sx(n1);fv=__builtin_sub_overflow(a,((i64)y0*y0<<9),&a);fz=fe=a;r1=(t1)&0xffffff;}
{int t1=lim(b);y1=t1;}
{fv=__builtin_sub_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;x1=-2097152;}
{int t1=lim(b);b=((i64)x1<<32);y1=t1;}
{int t1=sx(n1);fv=__builtin_sub_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;r5=(t1)&0xffffff;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;r4=(1)&0xffffff;}
if((fz!=0&&(fz<0)==fv))goto L1399;
{int t1=y0;{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;X[0x1]=t1;}
{fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;}
{int t1=lim(a);{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;X[0x3]=t1;}
{int t1=lim(b);X[0x2]=t1;}
goto L1337;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r5=r5;S.r7=r7;S.m1=m1;S.m2=m2;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r5=S.r5;r7=S.r7;m1=S.m1;m2=S.m2;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_14b5(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r5=S.r5;u32 r7=S.r7;u32 m1=S.m1;u32 m2=S.m2;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc14bd=0;
{y0=5392;}
goto L14ba;
L14ba:;{y1=-5636096;}
{int t1=sx(r0);b=(i64)(t1)<<32;}
{x0=0;}
lc14bd=16;if(!lc14bd)goto L14c4;
L14bf:;{int t1=X[atx(r1)];u32 t2=r7;int t3=Y[aty(t2)];r7=(r7+1)&0xffffff;x1=t1;a=(i64)(t3)<<32;}
{int t1=x0;u32 t2=r1;int t3=Y[aty(r5)];r1=(r1+1)&0xffffff;{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;X[tox(t2)]=t1;a=(i64)(t3)<<32;}
if(fz!=0){{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0){b=((i64)y0<<32);}
{int t1=x1;u32 t2=r5;r5=(r5+1)&0xffffff;Y[toy(t2)]=t1;} E14bd:if(--lc14bd>0)goto L14bf;
L14c4:;{int t1=sx(b>>32);u32 t2=r2;{u32&r=t2;r=(r+0x1)&0xffffff;}Y[toy(t2)]=t1;}
{int t1=sx(m1);m7=(t1)&0xffffff;}
{int t1=sx(r5);u32 t2=r2;{u32&r=t2;r=(r+0x1)&0xffffff;}X[tox(t2)]=t1;}
{int t1=sx(m1);m5=(t1)&0xffffff;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r5=r5;S.r7=r7;S.m1=m1;S.m2=m2;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r5=S.r5;r7=S.r7;m1=S.m1;m2=S.m2;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_14b5_7(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r5=S.r5;u32 r7=S.r7;u32 m1=S.m1;u32 m2=S.m2;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc14bd=0;
{y0=5392;}
goto L14ba;
L14ba:;{y1=-5636096;}
{int t1=sx(r0);b=(i64)(t1)<<32;}
{x0=0;}
lc14bd=16;if(!lc14bd)goto L14c4;
L14bf:;{int t1=X[atx(r1)];u32 t2=r7;int t3=Y[aty(t2)];r7=wrap(r7,1,0x3ff);x1=t1;a=(i64)(t3)<<32;}
{int t1=x0;u32 t2=r1;int t3=Y[aty(r5)];r1=(r1+1)&0xffffff;{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;X[tox(t2)]=t1;a=(i64)(t3)<<32;}
if(fz!=0){{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0){b=((i64)y0<<32);}
{int t1=x1;u32 t2=r5;r5=wrap(r5,1,0x3ff);Y[toy(t2)]=t1;} E14bd:if(--lc14bd>0)goto L14bf;
L14c4:;{int t1=sx(b>>32);u32 t2=r2;{u32&r=t2;r=(r+0x1)&0xffffff;}Y[toy(t2)]=t1;}
{int t1=sx(m1);m7=(t1)&0xffffff;}
{int t1=sx(r5);u32 t2=r2;{u32&r=t2;r=(r+0x1)&0xffffff;}X[tox(t2)]=t1;}
{int t1=sx(m1);m5=(t1)&0xffffff;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r5=r5;S.r7=r7;S.m1=m1;S.m2=m2;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r5=S.r5;r7=S.r7;m1=S.m1;m2=S.m2;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_14b5_8(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r5=S.r5;u32 r7=S.r7;u32 m1=S.m1;u32 m2=S.m2;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc14bd=0;
{y0=5392;}
goto L14ba;
L14ba:;{y1=-5636096;}
{int t1=sx(r0);b=(i64)(t1)<<32;}
{x0=0;}
lc14bd=16;if(!lc14bd)goto L14c4;
L14bf:;{int t1=X[atx(r1)];u32 t2=r7;int t3=Y[aty(t2)];r7=(r7+1)&0xffffff;x1=t1;a=(i64)(t3)<<32;}
{int t1=x0;u32 t2=r1;int t3=Y[aty(r5)];r1=wrap(r1,1,0xf);{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;X[tox(t2)]=t1;a=(i64)(t3)<<32;}
if(fz!=0){{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0){b=((i64)y0<<32);}
{int t1=x1;u32 t2=r5;r5=(r5+1)&0xffffff;Y[toy(t2)]=t1;} E14bd:if(--lc14bd>0)goto L14bf;
L14c4:;{int t1=sx(b>>32);u32 t2=r2;{u32&r=t2;r=(r+0x1)&0xffffff;}Y[toy(t2)]=t1;}
{int t1=sx(m1);m7=(t1)&0xffffff;}
{int t1=sx(r5);u32 t2=r2;{u32&r=t2;r=(r+0x1)&0xffffff;}X[tox(t2)]=t1;}
{int t1=sx(m1);m5=(t1)&0xffffff;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r5=r5;S.r7=r7;S.m1=m1;S.m2=m2;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r5=S.r5;r7=S.r7;m1=S.m1;m2=S.m2;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_14b5_14(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r5=S.r5;u32 r7=S.r7;u32 m1=S.m1;u32 m2=S.m2;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc14bd=0;
{y0=5392;}
goto L14ba;
L14ba:;{y1=-5636096;}
{int t1=sx(r0);b=(i64)(t1)<<32;}
{x0=0;}
lc14bd=16;if(!lc14bd)goto L14c4;
L14bf:;{int t1=X[atx(r1)];u32 t2=r7;int t3=Y[aty(t2)];r7=wrap(r7,1,0x3ff);x1=t1;a=(i64)(t3)<<32;}
{int t1=x0;u32 t2=r1;int t3=Y[aty(r5)];r1=wrap(r1,1,0xf);{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;X[tox(t2)]=t1;a=(i64)(t3)<<32;}
if(fz!=0){{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0){b=((i64)y0<<32);}
{int t1=x1;u32 t2=r5;r5=wrap(r5,1,0x3ff);Y[toy(t2)]=t1;} E14bd:if(--lc14bd>0)goto L14bf;
L14c4:;{int t1=sx(b>>32);u32 t2=r2;{u32&r=t2;r=(r+0x1)&0xffffff;}Y[toy(t2)]=t1;}
{int t1=sx(m1);m7=(t1)&0xffffff;}
{int t1=sx(r5);u32 t2=r2;{u32&r=t2;r=(r+0x1)&0xffffff;}X[tox(t2)]=t1;}
{int t1=sx(m1);m5=(t1)&0xffffff;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r5=r5;S.r7=r7;S.m1=m1;S.m2=m2;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r5=S.r5;r7=S.r7;m1=S.m1;m2=S.m2;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_14b8(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r5=S.r5;u32 r7=S.r7;u32 m1=S.m1;u32 m2=S.m2;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc14bd=0;
{y0=5372;}
{y1=-5636096;}
{int t1=sx(r0);b=(i64)(t1)<<32;}
{x0=0;}
lc14bd=16;if(!lc14bd)goto L14c4;
L14bf:;{int t1=X[atx(r1)];u32 t2=r7;int t3=Y[aty(t2)];r7=(r7+1)&0xffffff;x1=t1;a=(i64)(t3)<<32;}
{int t1=x0;u32 t2=r1;int t3=Y[aty(r5)];r1=(r1+1)&0xffffff;{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;X[tox(t2)]=t1;a=(i64)(t3)<<32;}
if(fz!=0){{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0){b=((i64)y0<<32);}
{int t1=x1;u32 t2=r5;r5=(r5+1)&0xffffff;Y[toy(t2)]=t1;} E14bd:if(--lc14bd>0)goto L14bf;
L14c4:;{int t1=sx(b>>32);u32 t2=r2;{u32&r=t2;r=(r+0x1)&0xffffff;}Y[toy(t2)]=t1;}
{int t1=sx(m1);m7=(t1)&0xffffff;}
{int t1=sx(r5);u32 t2=r2;{u32&r=t2;r=(r+0x1)&0xffffff;}X[tox(t2)]=t1;}
{int t1=sx(m1);m5=(t1)&0xffffff;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r5=r5;S.r7=r7;S.m1=m1;S.m2=m2;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r5=S.r5;r7=S.r7;m1=S.m1;m2=S.m2;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_14b8_7(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r5=S.r5;u32 r7=S.r7;u32 m1=S.m1;u32 m2=S.m2;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc14bd=0;
{y0=5372;}
{y1=-5636096;}
{int t1=sx(r0);b=(i64)(t1)<<32;}
{x0=0;}
lc14bd=16;if(!lc14bd)goto L14c4;
L14bf:;{int t1=X[atx(r1)];u32 t2=r7;int t3=Y[aty(t2)];r7=wrap(r7,1,0x3ff);x1=t1;a=(i64)(t3)<<32;}
{int t1=x0;u32 t2=r1;int t3=Y[aty(r5)];r1=(r1+1)&0xffffff;{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;X[tox(t2)]=t1;a=(i64)(t3)<<32;}
if(fz!=0){{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0){b=((i64)y0<<32);}
{int t1=x1;u32 t2=r5;r5=wrap(r5,1,0x3ff);Y[toy(t2)]=t1;} E14bd:if(--lc14bd>0)goto L14bf;
L14c4:;{int t1=sx(b>>32);u32 t2=r2;{u32&r=t2;r=(r+0x1)&0xffffff;}Y[toy(t2)]=t1;}
{int t1=sx(m1);m7=(t1)&0xffffff;}
{int t1=sx(r5);u32 t2=r2;{u32&r=t2;r=(r+0x1)&0xffffff;}X[tox(t2)]=t1;}
{int t1=sx(m1);m5=(t1)&0xffffff;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r5=r5;S.r7=r7;S.m1=m1;S.m2=m2;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r5=S.r5;r7=S.r7;m1=S.m1;m2=S.m2;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_14b8_8(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r5=S.r5;u32 r7=S.r7;u32 m1=S.m1;u32 m2=S.m2;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc14bd=0;
{y0=5372;}
{y1=-5636096;}
{int t1=sx(r0);b=(i64)(t1)<<32;}
{x0=0;}
lc14bd=16;if(!lc14bd)goto L14c4;
L14bf:;{int t1=X[atx(r1)];u32 t2=r7;int t3=Y[aty(t2)];r7=(r7+1)&0xffffff;x1=t1;a=(i64)(t3)<<32;}
{int t1=x0;u32 t2=r1;int t3=Y[aty(r5)];r1=wrap(r1,1,0xf);{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;X[tox(t2)]=t1;a=(i64)(t3)<<32;}
if(fz!=0){{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0){b=((i64)y0<<32);}
{int t1=x1;u32 t2=r5;r5=(r5+1)&0xffffff;Y[toy(t2)]=t1;} E14bd:if(--lc14bd>0)goto L14bf;
L14c4:;{int t1=sx(b>>32);u32 t2=r2;{u32&r=t2;r=(r+0x1)&0xffffff;}Y[toy(t2)]=t1;}
{int t1=sx(m1);m7=(t1)&0xffffff;}
{int t1=sx(r5);u32 t2=r2;{u32&r=t2;r=(r+0x1)&0xffffff;}X[tox(t2)]=t1;}
{int t1=sx(m1);m5=(t1)&0xffffff;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r5=r5;S.r7=r7;S.m1=m1;S.m2=m2;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r5=S.r5;r7=S.r7;m1=S.m1;m2=S.m2;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_14b8_14(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r5=S.r5;u32 r7=S.r7;u32 m1=S.m1;u32 m2=S.m2;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc14bd=0;
{y0=5372;}
{y1=-5636096;}
{int t1=sx(r0);b=(i64)(t1)<<32;}
{x0=0;}
lc14bd=16;if(!lc14bd)goto L14c4;
L14bf:;{int t1=X[atx(r1)];u32 t2=r7;int t3=Y[aty(t2)];r7=wrap(r7,1,0x3ff);x1=t1;a=(i64)(t3)<<32;}
{int t1=x0;u32 t2=r1;int t3=Y[aty(r5)];r1=wrap(r1,1,0xf);{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;X[tox(t2)]=t1;a=(i64)(t3)<<32;}
if(fz!=0){{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0){b=((i64)y0<<32);}
{int t1=x1;u32 t2=r5;r5=wrap(r5,1,0x3ff);Y[toy(t2)]=t1;} E14bd:if(--lc14bd>0)goto L14bf;
L14c4:;{int t1=sx(b>>32);u32 t2=r2;{u32&r=t2;r=(r+0x1)&0xffffff;}Y[toy(t2)]=t1;}
{int t1=sx(m1);m7=(t1)&0xffffff;}
{int t1=sx(r5);u32 t2=r2;{u32&r=t2;r=(r+0x1)&0xffffff;}X[tox(t2)]=t1;}
{int t1=sx(m1);m5=(t1)&0xffffff;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n7=n7;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n7=S.n7;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_14ca(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{r0=(5301)&0xffffff;}
goto L14cf;
L14cf:;{int t1=X[0x14];r5=(t1)&0xffffff;}
{x1=5342;}
{u32 t1=r5;{u32&r=t1;r=(r+0x11)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{u32 t1=r5;{u32&r=t1;r=(r+0x10)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{int t1=x1;u32 t2=r3;{u32&r=t2;r=(r-0x2)&0xffffff;}X[tox(t2)]=t1;}
{int t1=sx(r0);u32 t2=r2;{u32&r=t2;r=(r+0x1)&0xffffff;}Y[toy(t2)]=t1;}
{int t1=sx(a>>32);u32 t2=r2;{u32&r=t2;r=(r+0x1)&0xffffff;}X[tox(t2)]=t1;}
{{u64 q=((i64)1024<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{x0=-5636096;}
{int t1=sx(a>>32);u32 t2=r5;{u32&r=t2;r=(r+0x11)&0xffffff;}X[tox(t2)]=t1;}
{int t1=sx(b>>32);u32 t2=r5;{u32&r=t2;r=(r+0x10)&0xffffff;}X[tox(t2)]=t1;}
{int t1=x0;X[tox(r1)]=t1;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;b=0;fz=fe=0;fv=0;a=(i64)(t2)<<32;}
{{i64 s=a;int n=17;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{u64 q=((i64)2409<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{r4=(2)&0xffffff;}
{int t1=sx(b>>32);{u32 s=(b>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;r0=(t1)&0xffffff;}
{{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;x0=4194304;}
{u32 t1=r2;int t2=X[atx(t1)];u32 t3=r7;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r7=(r7+1)&0xffffff;a=((i64)x0<<32);x1=t2;y0=t4;}
{fv=__builtin_sub_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;y0=8363442;}
{int t1=y0;u32 t2=r4;r4=(r4-1)&0xffffff;Y[toy(t2)]=t1;}
{int t1=lim(a);u32 t2=r0;int t3=Y[aty(t2)];r0=(r0+1)&0xffffff;x0=t1;y0=t3;}
{int t1=sx(b>>8);b=-((i64)x0*x0<<9);fv=0;fz=fe=b;x0=t1;}
{int t1=Y[aty(r0)];a=((i64)y0<<32);y1=t1;}
{int t1=y0;int t2=lim(b);fv=__builtin_sub_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;b=(i64)(t1)<<32;Y[toy(r4)]=t2;}
{int t1=X[atx(r2)];fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;r7=(t1)&0xffffff;}
{b=0;fz=fe=0;fv=0;y0=4128768;}
{{u64 q=((i64)y0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;set1(b,2);}
if((fz<0)==fv){a=((i64)y0<<32);}
{{i64 s=a;int n=12;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{int t1=Y[aty(r2)];if(a>=b){b=a;fc=0;}else fc=1;r0=(t1)&0xffffff;}
{m7=(33791)&0xffffff;}
{int t1=sx(b>>32);{u32 s=(b>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;n7=(t1)&0xffffff;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2-1)&0xffffff;{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;r5=(t2)&0xffffff;}
{int t1=sx(m7);m5=(t1)&0xffffff;}
{int t1=sx(b>>8);y0=t1;}
{r7=wrap(r7,-(int)n7,0x3ff);}
{r7=wrap(r7,-1,0x3ff);}
SPILL;S.call(r0,7);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n7=n7;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n7=S.n7;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_14ca_7(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{r0=(5301)&0xffffff;}
goto L14cf;
L14cf:;{int t1=X[0x14];r5=(t1)&0xffffff;}
{x1=5342;}
{u32 t1=r5;{u32&r=t1;r=wrap(r,0x11,0x3ff);}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{u32 t1=r5;{u32&r=t1;r=wrap(r,0x10,0x3ff);}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{int t1=x1;u32 t2=r3;{u32&r=t2;r=(r-0x2)&0xffffff;}X[tox(t2)]=t1;}
{int t1=sx(r0);u32 t2=r2;{u32&r=t2;r=(r+0x1)&0xffffff;}Y[toy(t2)]=t1;}
{int t1=sx(a>>32);u32 t2=r2;{u32&r=t2;r=(r+0x1)&0xffffff;}X[tox(t2)]=t1;}
{{u64 q=((i64)1024<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{x0=-5636096;}
{int t1=sx(a>>32);u32 t2=r5;{u32&r=t2;r=wrap(r,0x11,0x3ff);}X[tox(t2)]=t1;}
{int t1=sx(b>>32);u32 t2=r5;{u32&r=t2;r=wrap(r,0x10,0x3ff);}X[tox(t2)]=t1;}
{int t1=x0;X[tox(r1)]=t1;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=wrap(r7,1,0x3ff);b=0;fz=fe=0;fv=0;a=(i64)(t2)<<32;}
{{i64 s=a;int n=17;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{u64 q=((i64)2409<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{r4=(2)&0xffffff;}
{int t1=sx(b>>32);{u32 s=(b>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;r0=(t1)&0xffffff;}
{{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;x0=4194304;}
{u32 t1=r2;int t2=X[atx(t1)];u32 t3=r7;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r7=wrap(r7,1,0x3ff);a=((i64)x0<<32);x1=t2;y0=t4;}
{fv=__builtin_sub_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;y0=8363442;}
{int t1=y0;u32 t2=r4;r4=(r4-1)&0xffffff;Y[toy(t2)]=t1;}
{int t1=lim(a);u32 t2=r0;int t3=Y[aty(t2)];r0=(r0+1)&0xffffff;x0=t1;y0=t3;}
{int t1=sx(b>>8);b=-((i64)x0*x0<<9);fv=0;fz=fe=b;x0=t1;}
{int t1=Y[aty(r0)];a=((i64)y0<<32);y1=t1;}
{int t1=y0;int t2=lim(b);fv=__builtin_sub_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;b=(i64)(t1)<<32;Y[toy(r4)]=t2;}
{int t1=X[atx(r2)];fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;r7=(t1)&0xffffff;}
{b=0;fz=fe=0;fv=0;y0=4128768;}
{{u64 q=((i64)y0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;set1(b,2);}
if((fz<0)==fv){a=((i64)y0<<32);}
{{i64 s=a;int n=12;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{int t1=Y[aty(r2)];if(a>=b){b=a;fc=0;}else fc=1;r0=(t1)&0xffffff;}
{m7=(33791)&0xffffff;}
{int t1=sx(b>>32);{u32 s=(b>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;n7=(t1)&0xffffff;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2-1)&0xffffff;{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;r5=(t2)&0xffffff;}
{int t1=sx(m7);m5=(t1)&0xffffff;}
{int t1=sx(b>>8);y0=t1;}
{r7=wrap(r7,-(int)n7,0x3ff);}
{r7=wrap(r7,-1,0x3ff);}
SPILL;S.call(r0,7);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n7=n7;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n7=S.n7;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_14ca_8(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{r0=(5301)&0xffffff;}
goto L14cf;
L14cf:;{int t1=X[0x14];r5=(t1)&0xffffff;}
{x1=5342;}
{u32 t1=r5;{u32&r=t1;r=(r+0x11)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{u32 t1=r5;{u32&r=t1;r=(r+0x10)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{int t1=x1;u32 t2=r3;{u32&r=t2;r=(r-0x2)&0xffffff;}X[tox(t2)]=t1;}
{int t1=sx(r0);u32 t2=r2;{u32&r=t2;r=(r+0x1)&0xffffff;}Y[toy(t2)]=t1;}
{int t1=sx(a>>32);u32 t2=r2;{u32&r=t2;r=(r+0x1)&0xffffff;}X[tox(t2)]=t1;}
{{u64 q=((i64)1024<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{x0=-5636096;}
{int t1=sx(a>>32);u32 t2=r5;{u32&r=t2;r=(r+0x11)&0xffffff;}X[tox(t2)]=t1;}
{int t1=sx(b>>32);u32 t2=r5;{u32&r=t2;r=(r+0x10)&0xffffff;}X[tox(t2)]=t1;}
{int t1=x0;X[tox(r1)]=t1;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;b=0;fz=fe=0;fv=0;a=(i64)(t2)<<32;}
{{i64 s=a;int n=17;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{u64 q=((i64)2409<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{r4=(2)&0xffffff;}
{int t1=sx(b>>32);{u32 s=(b>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;r0=(t1)&0xffffff;}
{{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;x0=4194304;}
{u32 t1=r2;int t2=X[atx(t1)];u32 t3=r7;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r7=(r7+1)&0xffffff;a=((i64)x0<<32);x1=t2;y0=t4;}
{fv=__builtin_sub_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;y0=8363442;}
{int t1=y0;u32 t2=r4;r4=(r4-1)&0xffffff;Y[toy(t2)]=t1;}
{int t1=lim(a);u32 t2=r0;int t3=Y[aty(t2)];r0=(r0+1)&0xffffff;x0=t1;y0=t3;}
{int t1=sx(b>>8);b=-((i64)x0*x0<<9);fv=0;fz=fe=b;x0=t1;}
{int t1=Y[aty(r0)];a=((i64)y0<<32);y1=t1;}
{int t1=y0;int t2=lim(b);fv=__builtin_sub_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;b=(i64)(t1)<<32;Y[toy(r4)]=t2;}
{int t1=X[atx(r2)];fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;r7=(t1)&0xffffff;}
{b=0;fz=fe=0;fv=0;y0=4128768;}
{{u64 q=((i64)y0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;set1(b,2);}
if((fz<0)==fv){a=((i64)y0<<32);}
{{i64 s=a;int n=12;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{int t1=Y[aty(r2)];if(a>=b){b=a;fc=0;}else fc=1;r0=(t1)&0xffffff;}
{m7=(33791)&0xffffff;}
{int t1=sx(b>>32);{u32 s=(b>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;n7=(t1)&0xffffff;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2-1)&0xffffff;{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;r5=(t2)&0xffffff;}
{int t1=sx(m7);m5=(t1)&0xffffff;}
{int t1=sx(b>>8);y0=t1;}
{r7=wrap(r7,-(int)n7,0x3ff);}
{r7=wrap(r7,-1,0x3ff);}
SPILL;S.call(r0,14);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n7=n7;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n7=S.n7;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_14ca_14(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{r0=(5301)&0xffffff;}
goto L14cf;
L14cf:;{int t1=X[0x14];r5=(t1)&0xffffff;}
{x1=5342;}
{u32 t1=r5;{u32&r=t1;r=wrap(r,0x11,0x3ff);}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{u32 t1=r5;{u32&r=t1;r=wrap(r,0x10,0x3ff);}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{int t1=x1;u32 t2=r3;{u32&r=t2;r=(r-0x2)&0xffffff;}X[tox(t2)]=t1;}
{int t1=sx(r0);u32 t2=r2;{u32&r=t2;r=(r+0x1)&0xffffff;}Y[toy(t2)]=t1;}
{int t1=sx(a>>32);u32 t2=r2;{u32&r=t2;r=(r+0x1)&0xffffff;}X[tox(t2)]=t1;}
{{u64 q=((i64)1024<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{x0=-5636096;}
{int t1=sx(a>>32);u32 t2=r5;{u32&r=t2;r=wrap(r,0x11,0x3ff);}X[tox(t2)]=t1;}
{int t1=sx(b>>32);u32 t2=r5;{u32&r=t2;r=wrap(r,0x10,0x3ff);}X[tox(t2)]=t1;}
{int t1=x0;X[tox(r1)]=t1;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=wrap(r7,1,0x3ff);b=0;fz=fe=0;fv=0;a=(i64)(t2)<<32;}
{{i64 s=a;int n=17;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{u64 q=((i64)2409<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{r4=(2)&0xffffff;}
{int t1=sx(b>>32);{u32 s=(b>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;r0=(t1)&0xffffff;}
{{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;x0=4194304;}
{u32 t1=r2;int t2=X[atx(t1)];u32 t3=r7;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r7=wrap(r7,1,0x3ff);a=((i64)x0<<32);x1=t2;y0=t4;}
{fv=__builtin_sub_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;y0=8363442;}
{int t1=y0;u32 t2=r4;r4=(r4-1)&0xffffff;Y[toy(t2)]=t1;}
{int t1=lim(a);u32 t2=r0;int t3=Y[aty(t2)];r0=(r0+1)&0xffffff;x0=t1;y0=t3;}
{int t1=sx(b>>8);b=-((i64)x0*x0<<9);fv=0;fz=fe=b;x0=t1;}
{int t1=Y[aty(r0)];a=((i64)y0<<32);y1=t1;}
{int t1=y0;int t2=lim(b);fv=__builtin_sub_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;b=(i64)(t1)<<32;Y[toy(r4)]=t2;}
{int t1=X[atx(r2)];fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;r7=(t1)&0xffffff;}
{b=0;fz=fe=0;fv=0;y0=4128768;}
{{u64 q=((i64)y0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;set1(b,2);}
if((fz<0)==fv){a=((i64)y0<<32);}
{{i64 s=a;int n=12;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{int t1=Y[aty(r2)];if(a>=b){b=a;fc=0;}else fc=1;r0=(t1)&0xffffff;}
{m7=(33791)&0xffffff;}
{int t1=sx(b>>32);{u32 s=(b>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;n7=(t1)&0xffffff;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2-1)&0xffffff;{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;r5=(t2)&0xffffff;}
{int t1=sx(m7);m5=(t1)&0xffffff;}
{int t1=sx(b>>8);y0=t1;}
{r7=wrap(r7,-(int)n7,0x3ff);}
{r7=wrap(r7,-1,0x3ff);}
SPILL;S.call(r0,14);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n7=n7;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n7=S.n7;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_14cd(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{r0=(5304)&0xffffff;}
{int t1=X[0x14];r5=(t1)&0xffffff;}
{x1=5342;}
{u32 t1=r5;{u32&r=t1;r=(r+0x11)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{u32 t1=r5;{u32&r=t1;r=(r+0x10)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{int t1=x1;u32 t2=r3;{u32&r=t2;r=(r-0x2)&0xffffff;}X[tox(t2)]=t1;}
{int t1=sx(r0);u32 t2=r2;{u32&r=t2;r=(r+0x1)&0xffffff;}Y[toy(t2)]=t1;}
{int t1=sx(a>>32);u32 t2=r2;{u32&r=t2;r=(r+0x1)&0xffffff;}X[tox(t2)]=t1;}
{{u64 q=((i64)1024<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{x0=-5636096;}
{int t1=sx(a>>32);u32 t2=r5;{u32&r=t2;r=(r+0x11)&0xffffff;}X[tox(t2)]=t1;}
{int t1=sx(b>>32);u32 t2=r5;{u32&r=t2;r=(r+0x10)&0xffffff;}X[tox(t2)]=t1;}
{int t1=x0;X[tox(r1)]=t1;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;b=0;fz=fe=0;fv=0;a=(i64)(t2)<<32;}
{{i64 s=a;int n=17;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{u64 q=((i64)2409<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{r4=(2)&0xffffff;}
{int t1=sx(b>>32);{u32 s=(b>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;r0=(t1)&0xffffff;}
{{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;x0=4194304;}
{u32 t1=r2;int t2=X[atx(t1)];u32 t3=r7;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r7=(r7+1)&0xffffff;a=((i64)x0<<32);x1=t2;y0=t4;}
{fv=__builtin_sub_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;y0=8363442;}
{int t1=y0;u32 t2=r4;r4=(r4-1)&0xffffff;Y[toy(t2)]=t1;}
{int t1=lim(a);u32 t2=r0;int t3=Y[aty(t2)];r0=(r0+1)&0xffffff;x0=t1;y0=t3;}
{int t1=sx(b>>8);b=-((i64)x0*x0<<9);fv=0;fz=fe=b;x0=t1;}
{int t1=Y[aty(r0)];a=((i64)y0<<32);y1=t1;}
{int t1=y0;int t2=lim(b);fv=__builtin_sub_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;b=(i64)(t1)<<32;Y[toy(r4)]=t2;}
{int t1=X[atx(r2)];fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;r7=(t1)&0xffffff;}
{b=0;fz=fe=0;fv=0;y0=4128768;}
{{u64 q=((i64)y0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;set1(b,2);}
if((fz<0)==fv){a=((i64)y0<<32);}
{{i64 s=a;int n=12;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{int t1=Y[aty(r2)];if(a>=b){b=a;fc=0;}else fc=1;r0=(t1)&0xffffff;}
{m7=(33791)&0xffffff;}
{int t1=sx(b>>32);{u32 s=(b>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;n7=(t1)&0xffffff;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2-1)&0xffffff;{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;r5=(t2)&0xffffff;}
{int t1=sx(m7);m5=(t1)&0xffffff;}
{int t1=sx(b>>8);y0=t1;}
{r7=wrap(r7,-(int)n7,0x3ff);}
{r7=wrap(r7,-1,0x3ff);}
SPILL;S.call(r0,7);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n7=n7;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n7=S.n7;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_14cd_7(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{r0=(5304)&0xffffff;}
{int t1=X[0x14];r5=(t1)&0xffffff;}
{x1=5342;}
{u32 t1=r5;{u32&r=t1;r=wrap(r,0x11,0x3ff);}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{u32 t1=r5;{u32&r=t1;r=wrap(r,0x10,0x3ff);}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{int t1=x1;u32 t2=r3;{u32&r=t2;r=(r-0x2)&0xffffff;}X[tox(t2)]=t1;}
{int t1=sx(r0);u32 t2=r2;{u32&r=t2;r=(r+0x1)&0xffffff;}Y[toy(t2)]=t1;}
{int t1=sx(a>>32);u32 t2=r2;{u32&r=t2;r=(r+0x1)&0xffffff;}X[tox(t2)]=t1;}
{{u64 q=((i64)1024<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{x0=-5636096;}
{int t1=sx(a>>32);u32 t2=r5;{u32&r=t2;r=wrap(r,0x11,0x3ff);}X[tox(t2)]=t1;}
{int t1=sx(b>>32);u32 t2=r5;{u32&r=t2;r=wrap(r,0x10,0x3ff);}X[tox(t2)]=t1;}
{int t1=x0;X[tox(r1)]=t1;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=wrap(r7,1,0x3ff);b=0;fz=fe=0;fv=0;a=(i64)(t2)<<32;}
{{i64 s=a;int n=17;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{u64 q=((i64)2409<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{r4=(2)&0xffffff;}
{int t1=sx(b>>32);{u32 s=(b>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;r0=(t1)&0xffffff;}
{{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;x0=4194304;}
{u32 t1=r2;int t2=X[atx(t1)];u32 t3=r7;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r7=wrap(r7,1,0x3ff);a=((i64)x0<<32);x1=t2;y0=t4;}
{fv=__builtin_sub_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;y0=8363442;}
{int t1=y0;u32 t2=r4;r4=(r4-1)&0xffffff;Y[toy(t2)]=t1;}
{int t1=lim(a);u32 t2=r0;int t3=Y[aty(t2)];r0=(r0+1)&0xffffff;x0=t1;y0=t3;}
{int t1=sx(b>>8);b=-((i64)x0*x0<<9);fv=0;fz=fe=b;x0=t1;}
{int t1=Y[aty(r0)];a=((i64)y0<<32);y1=t1;}
{int t1=y0;int t2=lim(b);fv=__builtin_sub_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;b=(i64)(t1)<<32;Y[toy(r4)]=t2;}
{int t1=X[atx(r2)];fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;r7=(t1)&0xffffff;}
{b=0;fz=fe=0;fv=0;y0=4128768;}
{{u64 q=((i64)y0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;set1(b,2);}
if((fz<0)==fv){a=((i64)y0<<32);}
{{i64 s=a;int n=12;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{int t1=Y[aty(r2)];if(a>=b){b=a;fc=0;}else fc=1;r0=(t1)&0xffffff;}
{m7=(33791)&0xffffff;}
{int t1=sx(b>>32);{u32 s=(b>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;n7=(t1)&0xffffff;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2-1)&0xffffff;{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;r5=(t2)&0xffffff;}
{int t1=sx(m7);m5=(t1)&0xffffff;}
{int t1=sx(b>>8);y0=t1;}
{r7=wrap(r7,-(int)n7,0x3ff);}
{r7=wrap(r7,-1,0x3ff);}
SPILL;S.call(r0,7);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n7=n7;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n7=S.n7;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_14cd_8(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{r0=(5304)&0xffffff;}
{int t1=X[0x14];r5=(t1)&0xffffff;}
{x1=5342;}
{u32 t1=r5;{u32&r=t1;r=(r+0x11)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{u32 t1=r5;{u32&r=t1;r=(r+0x10)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{int t1=x1;u32 t2=r3;{u32&r=t2;r=(r-0x2)&0xffffff;}X[tox(t2)]=t1;}
{int t1=sx(r0);u32 t2=r2;{u32&r=t2;r=(r+0x1)&0xffffff;}Y[toy(t2)]=t1;}
{int t1=sx(a>>32);u32 t2=r2;{u32&r=t2;r=(r+0x1)&0xffffff;}X[tox(t2)]=t1;}
{{u64 q=((i64)1024<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{x0=-5636096;}
{int t1=sx(a>>32);u32 t2=r5;{u32&r=t2;r=(r+0x11)&0xffffff;}X[tox(t2)]=t1;}
{int t1=sx(b>>32);u32 t2=r5;{u32&r=t2;r=(r+0x10)&0xffffff;}X[tox(t2)]=t1;}
{int t1=x0;X[tox(r1)]=t1;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;b=0;fz=fe=0;fv=0;a=(i64)(t2)<<32;}
{{i64 s=a;int n=17;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{u64 q=((i64)2409<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{r4=(2)&0xffffff;}
{int t1=sx(b>>32);{u32 s=(b>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;r0=(t1)&0xffffff;}
{{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;x0=4194304;}
{u32 t1=r2;int t2=X[atx(t1)];u32 t3=r7;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r7=(r7+1)&0xffffff;a=((i64)x0<<32);x1=t2;y0=t4;}
{fv=__builtin_sub_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;y0=8363442;}
{int t1=y0;u32 t2=r4;r4=(r4-1)&0xffffff;Y[toy(t2)]=t1;}
{int t1=lim(a);u32 t2=r0;int t3=Y[aty(t2)];r0=(r0+1)&0xffffff;x0=t1;y0=t3;}
{int t1=sx(b>>8);b=-((i64)x0*x0<<9);fv=0;fz=fe=b;x0=t1;}
{int t1=Y[aty(r0)];a=((i64)y0<<32);y1=t1;}
{int t1=y0;int t2=lim(b);fv=__builtin_sub_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;b=(i64)(t1)<<32;Y[toy(r4)]=t2;}
{int t1=X[atx(r2)];fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;r7=(t1)&0xffffff;}
{b=0;fz=fe=0;fv=0;y0=4128768;}
{{u64 q=((i64)y0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;set1(b,2);}
if((fz<0)==fv){a=((i64)y0<<32);}
{{i64 s=a;int n=12;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{int t1=Y[aty(r2)];if(a>=b){b=a;fc=0;}else fc=1;r0=(t1)&0xffffff;}
{m7=(33791)&0xffffff;}
{int t1=sx(b>>32);{u32 s=(b>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;n7=(t1)&0xffffff;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2-1)&0xffffff;{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;r5=(t2)&0xffffff;}
{int t1=sx(m7);m5=(t1)&0xffffff;}
{int t1=sx(b>>8);y0=t1;}
{r7=wrap(r7,-(int)n7,0x3ff);}
{r7=wrap(r7,-1,0x3ff);}
SPILL;S.call(r0,14);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n7=n7;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n7=S.n7;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_14cd_14(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{r0=(5304)&0xffffff;}
{int t1=X[0x14];r5=(t1)&0xffffff;}
{x1=5342;}
{u32 t1=r5;{u32&r=t1;r=wrap(r,0x11,0x3ff);}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{u32 t1=r5;{u32&r=t1;r=wrap(r,0x10,0x3ff);}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{int t1=x1;u32 t2=r3;{u32&r=t2;r=(r-0x2)&0xffffff;}X[tox(t2)]=t1;}
{int t1=sx(r0);u32 t2=r2;{u32&r=t2;r=(r+0x1)&0xffffff;}Y[toy(t2)]=t1;}
{int t1=sx(a>>32);u32 t2=r2;{u32&r=t2;r=(r+0x1)&0xffffff;}X[tox(t2)]=t1;}
{{u64 q=((i64)1024<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{x0=-5636096;}
{int t1=sx(a>>32);u32 t2=r5;{u32&r=t2;r=wrap(r,0x11,0x3ff);}X[tox(t2)]=t1;}
{int t1=sx(b>>32);u32 t2=r5;{u32&r=t2;r=wrap(r,0x10,0x3ff);}X[tox(t2)]=t1;}
{int t1=x0;X[tox(r1)]=t1;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=wrap(r7,1,0x3ff);b=0;fz=fe=0;fv=0;a=(i64)(t2)<<32;}
{{i64 s=a;int n=17;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{u64 q=((i64)2409<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{r4=(2)&0xffffff;}
{int t1=sx(b>>32);{u32 s=(b>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;r0=(t1)&0xffffff;}
{{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;x0=4194304;}
{u32 t1=r2;int t2=X[atx(t1)];u32 t3=r7;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r7=wrap(r7,1,0x3ff);a=((i64)x0<<32);x1=t2;y0=t4;}
{fv=__builtin_sub_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;y0=8363442;}
{int t1=y0;u32 t2=r4;r4=(r4-1)&0xffffff;Y[toy(t2)]=t1;}
{int t1=lim(a);u32 t2=r0;int t3=Y[aty(t2)];r0=(r0+1)&0xffffff;x0=t1;y0=t3;}
{int t1=sx(b>>8);b=-((i64)x0*x0<<9);fv=0;fz=fe=b;x0=t1;}
{int t1=Y[aty(r0)];a=((i64)y0<<32);y1=t1;}
{int t1=y0;int t2=lim(b);fv=__builtin_sub_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;b=(i64)(t1)<<32;Y[toy(r4)]=t2;}
{int t1=X[atx(r2)];fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;r7=(t1)&0xffffff;}
{b=0;fz=fe=0;fv=0;y0=4128768;}
{{u64 q=((i64)y0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;set1(b,2);}
if((fz<0)==fv){a=((i64)y0<<32);}
{{i64 s=a;int n=12;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{int t1=Y[aty(r2)];if(a>=b){b=a;fc=0;}else fc=1;r0=(t1)&0xffffff;}
{m7=(33791)&0xffffff;}
{int t1=sx(b>>32);{u32 s=(b>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;n7=(t1)&0xffffff;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2-1)&0xffffff;{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;r5=(t2)&0xffffff;}
{int t1=sx(m7);m5=(t1)&0xffffff;}
{int t1=sx(b>>8);y0=t1;}
{r7=wrap(r7,-(int)n7,0x3ff);}
{r7=wrap(r7,-1,0x3ff);}
SPILL;S.call(r0,14);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r2=r2;S.r4=r4;S.r5=r5;S.r7=r7;S.n7=n7;S.m0=m0;S.m2=m2;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r2=S.r2;r4=S.r4;r5=S.r5;r7=S.r7;n7=S.n7;m0=S.m0;m2=S.m2;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_14de(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n7=S.n7;u32 m0=S.m0;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;b=0;fz=fe=0;fv=0;a=(i64)(t2)<<32;}
{{i64 s=a;int n=17;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{u64 q=((i64)2409<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{r4=(2)&0xffffff;}
{int t1=sx(b>>32);{u32 s=(b>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;r0=(t1)&0xffffff;}
{{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;x0=4194304;}
{u32 t1=r2;int t2=X[atx(t1)];u32 t3=r7;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r7=(r7+1)&0xffffff;a=((i64)x0<<32);x1=t2;y0=t4;}
{fv=__builtin_sub_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;y0=8363442;}
{int t1=y0;u32 t2=r4;r4=(r4-1)&0xffffff;Y[toy(t2)]=t1;}
{int t1=lim(a);u32 t2=r0;int t3=Y[aty(t2)];r0=(r0+1)&0xffffff;x0=t1;y0=t3;}
{int t1=sx(b>>8);b=-((i64)x0*x0<<9);fv=0;fz=fe=b;x0=t1;}
{int t1=Y[aty(r0)];a=((i64)y0<<32);y1=t1;}
{int t1=y0;int t2=lim(b);fv=__builtin_sub_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;b=(i64)(t1)<<32;Y[toy(r4)]=t2;}
{int t1=X[atx(r2)];fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;r7=(t1)&0xffffff;}
{b=0;fz=fe=0;fv=0;y0=4128768;}
{{u64 q=((i64)y0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;set1(b,2);}
if((fz<0)==fv){a=((i64)y0<<32);}
{{i64 s=a;int n=12;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{int t1=Y[aty(r2)];if(a>=b){b=a;fc=0;}else fc=1;r0=(t1)&0xffffff;}
{m7=(33791)&0xffffff;}
{int t1=sx(b>>32);{u32 s=(b>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;n7=(t1)&0xffffff;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2-1)&0xffffff;{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;r5=(t2)&0xffffff;}
{int t1=sx(m7);m5=(t1)&0xffffff;}
{int t1=sx(b>>8);y0=t1;}
{r7=wrap(r7,-(int)n7,0x3ff);}
{r7=wrap(r7,-1,0x3ff);}
SPILL;S.call(r0,7);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r2=r2;S.r4=r4;S.r5=r5;S.r7=r7;S.n7=n7;S.m0=m0;S.m2=m2;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r2=S.r2;r4=S.r4;r5=S.r5;r7=S.r7;n7=S.n7;m0=S.m0;m2=S.m2;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_14de_7(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n7=S.n7;u32 m0=S.m0;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{u32 t1=r7;int t2=Y[aty(t1)];r7=wrap(r7,1,0x3ff);b=0;fz=fe=0;fv=0;a=(i64)(t2)<<32;}
{{i64 s=a;int n=17;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{u64 q=((i64)2409<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{r4=(2)&0xffffff;}
{int t1=sx(b>>32);{u32 s=(b>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;r0=(t1)&0xffffff;}
{{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;x0=4194304;}
{u32 t1=r2;int t2=X[atx(t1)];u32 t3=r7;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r7=wrap(r7,1,0x3ff);a=((i64)x0<<32);x1=t2;y0=t4;}
{fv=__builtin_sub_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;y0=8363442;}
{int t1=y0;u32 t2=r4;r4=(r4-1)&0xffffff;Y[toy(t2)]=t1;}
{int t1=lim(a);u32 t2=r0;int t3=Y[aty(t2)];r0=(r0+1)&0xffffff;x0=t1;y0=t3;}
{int t1=sx(b>>8);b=-((i64)x0*x0<<9);fv=0;fz=fe=b;x0=t1;}
{int t1=Y[aty(r0)];a=((i64)y0<<32);y1=t1;}
{int t1=y0;int t2=lim(b);fv=__builtin_sub_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;b=(i64)(t1)<<32;Y[toy(r4)]=t2;}
{int t1=X[atx(r2)];fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;r7=(t1)&0xffffff;}
{b=0;fz=fe=0;fv=0;y0=4128768;}
{{u64 q=((i64)y0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;set1(b,2);}
if((fz<0)==fv){a=((i64)y0<<32);}
{{i64 s=a;int n=12;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{int t1=Y[aty(r2)];if(a>=b){b=a;fc=0;}else fc=1;r0=(t1)&0xffffff;}
{m7=(33791)&0xffffff;}
{int t1=sx(b>>32);{u32 s=(b>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;n7=(t1)&0xffffff;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2-1)&0xffffff;{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;r5=(t2)&0xffffff;}
{int t1=sx(m7);m5=(t1)&0xffffff;}
{int t1=sx(b>>8);y0=t1;}
{r7=wrap(r7,-(int)n7,0x3ff);}
{r7=wrap(r7,-1,0x3ff);}
SPILL;S.call(r0,7);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r2=r2;S.r4=r4;S.r5=r5;S.r7=r7;S.n7=n7;S.m0=m0;S.m2=m2;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r2=S.r2;r4=S.r4;r5=S.r5;r7=S.r7;n7=S.n7;m0=S.m0;m2=S.m2;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_14de_8(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n7=S.n7;u32 m0=S.m0;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;b=0;fz=fe=0;fv=0;a=(i64)(t2)<<32;}
{{i64 s=a;int n=17;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{u64 q=((i64)2409<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{r4=(2)&0xffffff;}
{int t1=sx(b>>32);{u32 s=(b>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;r0=(t1)&0xffffff;}
{{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;x0=4194304;}
{u32 t1=r2;int t2=X[atx(t1)];u32 t3=r7;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r7=(r7+1)&0xffffff;a=((i64)x0<<32);x1=t2;y0=t4;}
{fv=__builtin_sub_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;y0=8363442;}
{int t1=y0;u32 t2=r4;r4=(r4-1)&0xffffff;Y[toy(t2)]=t1;}
{int t1=lim(a);u32 t2=r0;int t3=Y[aty(t2)];r0=(r0+1)&0xffffff;x0=t1;y0=t3;}
{int t1=sx(b>>8);b=-((i64)x0*x0<<9);fv=0;fz=fe=b;x0=t1;}
{int t1=Y[aty(r0)];a=((i64)y0<<32);y1=t1;}
{int t1=y0;int t2=lim(b);fv=__builtin_sub_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;b=(i64)(t1)<<32;Y[toy(r4)]=t2;}
{int t1=X[atx(r2)];fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;r7=(t1)&0xffffff;}
{b=0;fz=fe=0;fv=0;y0=4128768;}
{{u64 q=((i64)y0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;set1(b,2);}
if((fz<0)==fv){a=((i64)y0<<32);}
{{i64 s=a;int n=12;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{int t1=Y[aty(r2)];if(a>=b){b=a;fc=0;}else fc=1;r0=(t1)&0xffffff;}
{m7=(33791)&0xffffff;}
{int t1=sx(b>>32);{u32 s=(b>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;n7=(t1)&0xffffff;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2-1)&0xffffff;{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;r5=(t2)&0xffffff;}
{int t1=sx(m7);m5=(t1)&0xffffff;}
{int t1=sx(b>>8);y0=t1;}
{r7=wrap(r7,-(int)n7,0x3ff);}
{r7=wrap(r7,-1,0x3ff);}
SPILL;S.call(r0,14);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r2=r2;S.r4=r4;S.r5=r5;S.r7=r7;S.n7=n7;S.m0=m0;S.m2=m2;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r2=S.r2;r4=S.r4;r5=S.r5;r7=S.r7;n7=S.n7;m0=S.m0;m2=S.m2;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_14de_14(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n7=S.n7;u32 m0=S.m0;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{u32 t1=r7;int t2=Y[aty(t1)];r7=wrap(r7,1,0x3ff);b=0;fz=fe=0;fv=0;a=(i64)(t2)<<32;}
{{i64 s=a;int n=17;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{u64 q=((i64)2409<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{r4=(2)&0xffffff;}
{int t1=sx(b>>32);{u32 s=(b>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;r0=(t1)&0xffffff;}
{{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;x0=4194304;}
{u32 t1=r2;int t2=X[atx(t1)];u32 t3=r7;int t4=Y[aty(t3)];r2=(r2+1)&0xffffff;r7=wrap(r7,1,0x3ff);a=((i64)x0<<32);x1=t2;y0=t4;}
{fv=__builtin_sub_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;y0=8363442;}
{int t1=y0;u32 t2=r4;r4=(r4-1)&0xffffff;Y[toy(t2)]=t1;}
{int t1=lim(a);u32 t2=r0;int t3=Y[aty(t2)];r0=(r0+1)&0xffffff;x0=t1;y0=t3;}
{int t1=sx(b>>8);b=-((i64)x0*x0<<9);fv=0;fz=fe=b;x0=t1;}
{int t1=Y[aty(r0)];a=((i64)y0<<32);y1=t1;}
{int t1=y0;int t2=lim(b);fv=__builtin_sub_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;b=(i64)(t1)<<32;Y[toy(r4)]=t2;}
{int t1=X[atx(r2)];fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;r7=(t1)&0xffffff;}
{b=0;fz=fe=0;fv=0;y0=4128768;}
{{u64 q=((i64)y0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;set1(b,2);}
if((fz<0)==fv){a=((i64)y0<<32);}
{{i64 s=a;int n=12;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{int t1=Y[aty(r2)];if(a>=b){b=a;fc=0;}else fc=1;r0=(t1)&0xffffff;}
{m7=(33791)&0xffffff;}
{int t1=sx(b>>32);{u32 s=(b>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;n7=(t1)&0xffffff;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2-1)&0xffffff;{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;r5=(t2)&0xffffff;}
{int t1=sx(m7);m5=(t1)&0xffffff;}
{int t1=sx(b>>8);y0=t1;}
{r7=wrap(r7,-(int)n7,0x3ff);}
{r7=wrap(r7,-1,0x3ff);}
SPILL;S.call(r0,14);return;
}
#undef SPILL
#undef FILL
#define SPILL S.b=b;S.y0=y0;S.r0=r0;S.r2=r2;S.r5=r5;S.r7=r7;S.n7=n7;S.m0=m0;S.m2=m2;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL b=S.b;y0=S.y0;r0=S.r0;r2=S.r2;r5=S.r5;r7=S.r7;n7=S.n7;m0=S.m0;m2=S.m2;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_14f6(State& S){
i64 b=S.b;int y0=S.y0;u32 r0=S.r0;u32 r2=S.r2;u32 r5=S.r5;u32 r7=S.r7;u32 n7=S.n7;u32 m0=S.m0;u32 m2=S.m2;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2-1)&0xffffff;{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;r5=(t2)&0xffffff;}
{int t1=sx(m7);m5=(t1)&0xffffff;}
{int t1=sx(b>>8);y0=t1;}
{r7=(r7-n7)&0xffffff;}
{r7=(r7-1)&0xffffff;}
SPILL;S.call(r0,0);return;
}
#undef SPILL
#undef FILL
#define SPILL S.b=b;S.y0=y0;S.r0=r0;S.r2=r2;S.r5=r5;S.r7=r7;S.n7=n7;S.m0=m0;S.m2=m2;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL b=S.b;y0=S.y0;r0=S.r0;r2=S.r2;r5=S.r5;r7=S.r7;n7=S.n7;m0=S.m0;m2=S.m2;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_14f6_7(State& S){
i64 b=S.b;int y0=S.y0;u32 r0=S.r0;u32 r2=S.r2;u32 r5=S.r5;u32 r7=S.r7;u32 n7=S.n7;u32 m0=S.m0;u32 m2=S.m2;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2-1)&0xffffff;{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;r5=(t2)&0xffffff;}
{int t1=sx(m7);m5=(t1)&0xffffff;}
{int t1=sx(b>>8);y0=t1;}
{r7=wrap(r7,-(int)n7,0x3ff);}
{r7=wrap(r7,-1,0x3ff);}
SPILL;S.call(r0,7);return;
}
#undef SPILL
#undef FILL
#define SPILL S.b=b;S.y0=y0;S.r0=r0;S.r2=r2;S.r5=r5;S.r7=r7;S.n7=n7;S.m0=m0;S.m2=m2;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL b=S.b;y0=S.y0;r0=S.r0;r2=S.r2;r5=S.r5;r7=S.r7;n7=S.n7;m0=S.m0;m2=S.m2;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_14f6_8(State& S){
i64 b=S.b;int y0=S.y0;u32 r0=S.r0;u32 r2=S.r2;u32 r5=S.r5;u32 r7=S.r7;u32 n7=S.n7;u32 m0=S.m0;u32 m2=S.m2;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2-1)&0xffffff;{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;r5=(t2)&0xffffff;}
{int t1=sx(m7);m5=(t1)&0xffffff;}
{int t1=sx(b>>8);y0=t1;}
{r7=(r7-n7)&0xffffff;}
{r7=(r7-1)&0xffffff;}
SPILL;S.call(r0,8);return;
}
#undef SPILL
#undef FILL
#define SPILL S.b=b;S.y0=y0;S.r0=r0;S.r2=r2;S.r5=r5;S.r7=r7;S.n7=n7;S.m0=m0;S.m2=m2;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL b=S.b;y0=S.y0;r0=S.r0;r2=S.r2;r5=S.r5;r7=S.r7;n7=S.n7;m0=S.m0;m2=S.m2;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_14f6_14(State& S){
i64 b=S.b;int y0=S.y0;u32 r0=S.r0;u32 r2=S.r2;u32 r5=S.r5;u32 r7=S.r7;u32 n7=S.n7;u32 m0=S.m0;u32 m2=S.m2;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2-1)&0xffffff;{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;r5=(t2)&0xffffff;}
{int t1=sx(m7);m5=(t1)&0xffffff;}
{int t1=sx(b>>8);y0=t1;}
{r7=wrap(r7,-(int)n7,0x3ff);}
{r7=wrap(r7,-1,0x3ff);}
SPILL;S.call(r0,14);return;
}
#undef SPILL
#undef FILL
#define SPILL S.r0=r0;S.m0=m0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL r0=S.r0;m0=S.m0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_14fb(State& S){
u32 r0=S.r0;u32 m0=S.m0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
SPILL;S.call(r0,0);return;
}
#undef SPILL
#undef FILL
#define SPILL S.r0=r0;S.m0=m0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL r0=S.r0;m0=S.m0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_14fb_7(State& S){
u32 r0=S.r0;u32 m0=S.m0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
SPILL;S.call(r0,7);return;
}
#undef SPILL
#undef FILL
#define SPILL S.r0=r0;S.m0=m0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL r0=S.r0;m0=S.m0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_14fb_8(State& S){
u32 r0=S.r0;u32 m0=S.m0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
SPILL;S.call(r0,8);return;
}
#undef SPILL
#undef FILL
#define SPILL S.r0=r0;S.m0=m0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL r0=S.r0;m0=S.m0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_14fb_14(State& S){
u32 r0=S.r0;u32 m0=S.m0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
SPILL;S.call(r0,14);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.r7=r7;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;r7=S.r7;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_14fc(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc14ff=0;
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;x0=t2;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;a=((i64)y0*x0<<9);fv=0;fz=fe=a;x0=t2;}
{int t1=y0;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;X[tox(r4)]=t1;}
lc14ff=16;if(!lc14ff)goto L150b;
L1501:;{int t1=X[atx(r1)];u32 t2=r4;int t3=Y[aty(t2)];r4=(r4+1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;b=(i64)(t1)<<32;y0=t3;}
{int t1=X[atx(r2)];{u64 q=a;b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;y1=t1;}
{int t1=lim(a);a=((i64)x0<<32);x1=t1;}
{int t1=lim(b);u32 t2=r1;u32 t3=r4;int t4=Y[aty(t3)];r1=(r1+1)&0xffffff;r4=(r4-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;X[tox(t2)]=t1;y0=t4;}
{int t1=Y[aty(r2)];x1=t1;}
{int t1=lim(b);{u64 q=((i64)y1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;X[tox(r2)]=t1;}
{int t1=X[atx(r4)];fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;y0=t1;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;a=((i64)y0*x0<<9);fv=0;fz=fe=a;x0=t2;}
{int t1=lim(b);u32 t2=r5;r5=(r5+1)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{int t1=lim(b);Y[toy(r2)]=t1;} E14ff:if(--lc14ff>0)goto L1501;
L150b:;{int t1=sx(m1);m7=(t1)&0xffffff;}
{int t1=sx(r5);u32 t2=r2;{u32&r=t2;r=(r+0x1)&0xffffff;}X[tox(t2)]=t1;}
{int t1=sx(m1);m5=(t1)&0xffffff;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.r7=r7;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;r7=S.r7;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_14fc_7(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc14ff=0;
{u32 t1=r7;int t2=Y[aty(t1)];r7=wrap(r7,1,0x3ff);x0=t2;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=wrap(r7,1,0x3ff);a=((i64)y0*x0<<9);fv=0;fz=fe=a;x0=t2;}
{int t1=y0;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;X[tox(r4)]=t1;}
lc14ff=16;if(!lc14ff)goto L150b;
L1501:;{int t1=X[atx(r1)];u32 t2=r4;int t3=Y[aty(t2)];r4=(r4+1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;b=(i64)(t1)<<32;y0=t3;}
{int t1=X[atx(r2)];{u64 q=a;b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;y1=t1;}
{int t1=lim(a);a=((i64)x0<<32);x1=t1;}
{int t1=lim(b);u32 t2=r1;u32 t3=r4;int t4=Y[aty(t3)];r1=(r1+1)&0xffffff;r4=(r4-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;X[tox(t2)]=t1;y0=t4;}
{int t1=Y[aty(r2)];x1=t1;}
{int t1=lim(b);{u64 q=((i64)y1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;X[tox(r2)]=t1;}
{int t1=X[atx(r4)];fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;y0=t1;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=wrap(r7,1,0x3ff);a=((i64)y0*x0<<9);fv=0;fz=fe=a;x0=t2;}
{int t1=lim(b);u32 t2=r5;r5=wrap(r5,1,0x3ff);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{int t1=lim(b);Y[toy(r2)]=t1;} E14ff:if(--lc14ff>0)goto L1501;
L150b:;{int t1=sx(m1);m7=(t1)&0xffffff;}
{int t1=sx(r5);u32 t2=r2;{u32&r=t2;r=(r+0x1)&0xffffff;}X[tox(t2)]=t1;}
{int t1=sx(m1);m5=(t1)&0xffffff;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.r7=r7;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;r7=S.r7;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_14fc_8(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc14ff=0;
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;x0=t2;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;a=((i64)y0*x0<<9);fv=0;fz=fe=a;x0=t2;}
{int t1=y0;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;X[tox(r4)]=t1;}
lc14ff=16;if(!lc14ff)goto L150b;
L1501:;{int t1=X[atx(r1)];u32 t2=r4;int t3=Y[aty(t2)];r4=(r4+1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;b=(i64)(t1)<<32;y0=t3;}
{int t1=X[atx(r2)];{u64 q=a;b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;y1=t1;}
{int t1=lim(a);a=((i64)x0<<32);x1=t1;}
{int t1=lim(b);u32 t2=r1;u32 t3=r4;int t4=Y[aty(t3)];r1=wrap(r1,1,0xf);r4=(r4-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;X[tox(t2)]=t1;y0=t4;}
{int t1=Y[aty(r2)];x1=t1;}
{int t1=lim(b);{u64 q=((i64)y1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;X[tox(r2)]=t1;}
{int t1=X[atx(r4)];fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;y0=t1;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;a=((i64)y0*x0<<9);fv=0;fz=fe=a;x0=t2;}
{int t1=lim(b);u32 t2=r5;r5=(r5+1)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{int t1=lim(b);Y[toy(r2)]=t1;} E14ff:if(--lc14ff>0)goto L1501;
L150b:;{int t1=sx(m1);m7=(t1)&0xffffff;}
{int t1=sx(r5);u32 t2=r2;{u32&r=t2;r=(r+0x1)&0xffffff;}X[tox(t2)]=t1;}
{int t1=sx(m1);m5=(t1)&0xffffff;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.r7=r7;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;r7=S.r7;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_14fc_14(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc14ff=0;
{u32 t1=r7;int t2=Y[aty(t1)];r7=wrap(r7,1,0x3ff);x0=t2;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=wrap(r7,1,0x3ff);a=((i64)y0*x0<<9);fv=0;fz=fe=a;x0=t2;}
{int t1=y0;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;X[tox(r4)]=t1;}
lc14ff=16;if(!lc14ff)goto L150b;
L1501:;{int t1=X[atx(r1)];u32 t2=r4;int t3=Y[aty(t2)];r4=(r4+1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;b=(i64)(t1)<<32;y0=t3;}
{int t1=X[atx(r2)];{u64 q=a;b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;y1=t1;}
{int t1=lim(a);a=((i64)x0<<32);x1=t1;}
{int t1=lim(b);u32 t2=r1;u32 t3=r4;int t4=Y[aty(t3)];r1=wrap(r1,1,0xf);r4=(r4-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;X[tox(t2)]=t1;y0=t4;}
{int t1=Y[aty(r2)];x1=t1;}
{int t1=lim(b);{u64 q=((i64)y1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;X[tox(r2)]=t1;}
{int t1=X[atx(r4)];fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;y0=t1;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=wrap(r7,1,0x3ff);a=((i64)y0*x0<<9);fv=0;fz=fe=a;x0=t2;}
{int t1=lim(b);u32 t2=r5;r5=wrap(r5,1,0x3ff);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{int t1=lim(b);Y[toy(r2)]=t1;} E14ff:if(--lc14ff>0)goto L1501;
L150b:;{int t1=sx(m1);m7=(t1)&0xffffff;}
{int t1=sx(r5);u32 t2=r2;{u32&r=t2;r=(r+0x1)&0xffffff;}X[tox(t2)]=t1;}
{int t1=sx(m1);m5=(t1)&0xffffff;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.r7=r7;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;r7=S.r7;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_1510(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc1514=0;
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;x0=t2;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;a=-((i64)y0*x0<<9);fv=0;fz=fe=a;x0=t2;}
{int t1=Y[aty(r4)];y1=t1;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
lc1514=16;if(!lc1514)goto L151c;
L1516:;{int t1=X[atx(r1)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;b=(i64)(t1)<<32;}
{{u64 q=a;b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{int t1=lim(a);x1=t1;}
{int t1=lim(b);u32 t2=r1;r1=(r1+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;X[tox(t2)]=t1;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;a=-((i64)y0*x0<<9);fv=0;fz=fe=a;x0=t2;}
{int t1=lim(b);u32 t2=r5;r5=(r5+1)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;Y[toy(t2)]=t1;} E1514:if(--lc1514>0)goto L1516;
L151c:;{int t1=sx(m1);m7=(t1)&0xffffff;}
{int t1=sx(r5);u32 t2=r2;{u32&r=t2;r=(r+0x1)&0xffffff;}X[tox(t2)]=t1;}
{int t1=sx(m1);m5=(t1)&0xffffff;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.r7=r7;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;r7=S.r7;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_1510_7(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc1514=0;
{u32 t1=r7;int t2=Y[aty(t1)];r7=wrap(r7,1,0x3ff);x0=t2;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=wrap(r7,1,0x3ff);a=-((i64)y0*x0<<9);fv=0;fz=fe=a;x0=t2;}
{int t1=Y[aty(r4)];y1=t1;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
lc1514=16;if(!lc1514)goto L151c;
L1516:;{int t1=X[atx(r1)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;b=(i64)(t1)<<32;}
{{u64 q=a;b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{int t1=lim(a);x1=t1;}
{int t1=lim(b);u32 t2=r1;r1=(r1+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;X[tox(t2)]=t1;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=wrap(r7,1,0x3ff);a=-((i64)y0*x0<<9);fv=0;fz=fe=a;x0=t2;}
{int t1=lim(b);u32 t2=r5;r5=wrap(r5,1,0x3ff);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;Y[toy(t2)]=t1;} E1514:if(--lc1514>0)goto L1516;
L151c:;{int t1=sx(m1);m7=(t1)&0xffffff;}
{int t1=sx(r5);u32 t2=r2;{u32&r=t2;r=(r+0x1)&0xffffff;}X[tox(t2)]=t1;}
{int t1=sx(m1);m5=(t1)&0xffffff;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.r7=r7;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;r7=S.r7;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_1510_8(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc1514=0;
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;x0=t2;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;a=-((i64)y0*x0<<9);fv=0;fz=fe=a;x0=t2;}
{int t1=Y[aty(r4)];y1=t1;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
lc1514=16;if(!lc1514)goto L151c;
L1516:;{int t1=X[atx(r1)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;b=(i64)(t1)<<32;}
{{u64 q=a;b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{int t1=lim(a);x1=t1;}
{int t1=lim(b);u32 t2=r1;r1=wrap(r1,1,0xf);fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;X[tox(t2)]=t1;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;a=-((i64)y0*x0<<9);fv=0;fz=fe=a;x0=t2;}
{int t1=lim(b);u32 t2=r5;r5=(r5+1)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;Y[toy(t2)]=t1;} E1514:if(--lc1514>0)goto L1516;
L151c:;{int t1=sx(m1);m7=(t1)&0xffffff;}
{int t1=sx(r5);u32 t2=r2;{u32&r=t2;r=(r+0x1)&0xffffff;}X[tox(t2)]=t1;}
{int t1=sx(m1);m5=(t1)&0xffffff;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.r7=r7;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;r7=S.r7;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_1510_14(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc1514=0;
{u32 t1=r7;int t2=Y[aty(t1)];r7=wrap(r7,1,0x3ff);x0=t2;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=wrap(r7,1,0x3ff);a=-((i64)y0*x0<<9);fv=0;fz=fe=a;x0=t2;}
{int t1=Y[aty(r4)];y1=t1;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
lc1514=16;if(!lc1514)goto L151c;
L1516:;{int t1=X[atx(r1)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;b=(i64)(t1)<<32;}
{{u64 q=a;b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{int t1=lim(a);x1=t1;}
{int t1=lim(b);u32 t2=r1;r1=wrap(r1,1,0xf);fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;X[tox(t2)]=t1;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=wrap(r7,1,0x3ff);a=-((i64)y0*x0<<9);fv=0;fz=fe=a;x0=t2;}
{int t1=lim(b);u32 t2=r5;r5=wrap(r5,1,0x3ff);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;Y[toy(t2)]=t1;} E1514:if(--lc1514>0)goto L1516;
L151c:;{int t1=sx(m1);m7=(t1)&0xffffff;}
{int t1=sx(r5);u32 t2=r2;{u32&r=t2;r=(r+0x1)&0xffffff;}X[tox(t2)]=t1;}
{int t1=sx(m1);m5=(t1)&0xffffff;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.m0=m0;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;m0=S.m0;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_1521(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 m0=S.m0;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{y0=5487;}
goto L152c;
L152c:;{y1=5424;}
{int t1=y0;u32 t2=r2;{u32&r=t2;r=(r+0x2)&0xffffff;}X[tox(t2)]=t1;}
{int t1=y1;u32 t2=r3;{u32&r=t2;r=(r-0x2)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;a=(i64)(t2)<<32;}
{{i64 s=a;int n=17;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)2612<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{u32 t1=r2;{u32&r=t1;r=(r+0x2)&0xffffff;}int t2=X[atx(t1)];r5=(t2)&0xffffff;}
{r4=(1)&0xffffff;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r0=(t1)&0xffffff;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;y0=t2;}
{y1=4325376;}
{b=-((i64)y1*y0<<9);fv=0;fz=fe=b;y1=4063232;}
{int t1=sx(a>>8);{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x0=t1;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+1)&0xffffff;y1=t2;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+n0)&0xffffff;a=((i64)y1<<32);y0=t2;}
{u32 t1=r2;int t2=X[atx(t1)];int t3=Y[aty(r7)];r2=(r2+1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;x1=t2;y1=t3;}
{int t1=lim(b);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;y1=t1;}
{int t1=Y[aty(r7)];b=(i64)(t1)<<32;}
{int t1=X[atx(r2)];fz=fe=b;fv=0;r0=(t1)&0xffffff;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=lim(a);y0=t1;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=(r2-1)&0xffffff;n0=(t2)&0xffffff;}
{{i64 s=a;int n=4;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{int t1=lim(b);x1=t1;}
{b=((i64)x1*y0<<9);fv=0;fz=fe=b;}
{int t1=lim(a);int t2=lim(b);b=a;X[tox(r4)]=t1;y0=t2;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=y0;r0=(r0+n0)&0xffffff;x0=t2;Y[toy(r4)]=t3;}
{int t1=Y[aty(r2)];fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;y0=t1;}
{{i64 s=b;int n=5;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=X[atx(r2)];a=(i64)(t1)<<32;}
{int t1=lim(b);x0=t1;}
SPILL;S.call(r5,0);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.m0=m0;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;m0=S.m0;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_1521_7(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 m0=S.m0;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{y0=5487;}
goto L152c;
L152c:;{y1=5424;}
{int t1=y0;u32 t2=r2;{u32&r=t2;r=(r+0x2)&0xffffff;}X[tox(t2)]=t1;}
{int t1=y1;u32 t2=r3;{u32&r=t2;r=(r-0x2)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=wrap(r7,1,0x3ff);a=(i64)(t2)<<32;}
{{i64 s=a;int n=17;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)2612<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{u32 t1=r2;{u32&r=t1;r=(r+0x2)&0xffffff;}int t2=X[atx(t1)];r5=(t2)&0xffffff;}
{r4=(1)&0xffffff;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r0=(t1)&0xffffff;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=wrap(r7,1,0x3ff);{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;y0=t2;}
{y1=4325376;}
{b=-((i64)y1*y0<<9);fv=0;fz=fe=b;y1=4063232;}
{int t1=sx(a>>8);{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x0=t1;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+1)&0xffffff;y1=t2;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+n0)&0xffffff;a=((i64)y1<<32);y0=t2;}
{u32 t1=r2;int t2=X[atx(t1)];int t3=Y[aty(r7)];r2=(r2+1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;x1=t2;y1=t3;}
{int t1=lim(b);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;y1=t1;}
{int t1=Y[aty(r7)];b=(i64)(t1)<<32;}
{int t1=X[atx(r2)];fz=fe=b;fv=0;r0=(t1)&0xffffff;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=lim(a);y0=t1;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=(r2-1)&0xffffff;n0=(t2)&0xffffff;}
{{i64 s=a;int n=4;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{int t1=lim(b);x1=t1;}
{b=((i64)x1*y0<<9);fv=0;fz=fe=b;}
{int t1=lim(a);int t2=lim(b);b=a;X[tox(r4)]=t1;y0=t2;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=y0;r0=(r0+n0)&0xffffff;x0=t2;Y[toy(r4)]=t3;}
{int t1=Y[aty(r2)];fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;y0=t1;}
{{i64 s=b;int n=5;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=X[atx(r2)];a=(i64)(t1)<<32;}
{int t1=lim(b);x0=t1;}
SPILL;S.call(r5,7);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.m0=m0;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;m0=S.m0;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_1521_8(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 m0=S.m0;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{y0=5487;}
goto L152c;
L152c:;{y1=5424;}
{int t1=y0;u32 t2=r2;{u32&r=t2;r=(r+0x2)&0xffffff;}X[tox(t2)]=t1;}
{int t1=y1;u32 t2=r3;{u32&r=t2;r=(r-0x2)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;a=(i64)(t2)<<32;}
{{i64 s=a;int n=17;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)2612<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{u32 t1=r2;{u32&r=t1;r=(r+0x2)&0xffffff;}int t2=X[atx(t1)];r5=(t2)&0xffffff;}
{r4=(1)&0xffffff;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r0=(t1)&0xffffff;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;y0=t2;}
{y1=4325376;}
{b=-((i64)y1*y0<<9);fv=0;fz=fe=b;y1=4063232;}
{int t1=sx(a>>8);{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x0=t1;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+1)&0xffffff;y1=t2;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+n0)&0xffffff;a=((i64)y1<<32);y0=t2;}
{u32 t1=r2;int t2=X[atx(t1)];int t3=Y[aty(r7)];r2=(r2+1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;x1=t2;y1=t3;}
{int t1=lim(b);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;y1=t1;}
{int t1=Y[aty(r7)];b=(i64)(t1)<<32;}
{int t1=X[atx(r2)];fz=fe=b;fv=0;r0=(t1)&0xffffff;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=lim(a);y0=t1;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=(r2-1)&0xffffff;n0=(t2)&0xffffff;}
{{i64 s=a;int n=4;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{int t1=lim(b);x1=t1;}
{b=((i64)x1*y0<<9);fv=0;fz=fe=b;}
{int t1=lim(a);int t2=lim(b);b=a;X[tox(r4)]=t1;y0=t2;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=y0;r0=(r0+n0)&0xffffff;x0=t2;Y[toy(r4)]=t3;}
{int t1=Y[aty(r2)];fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;y0=t1;}
{{i64 s=b;int n=5;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=X[atx(r2)];a=(i64)(t1)<<32;}
{int t1=lim(b);x0=t1;}
SPILL;S.call(r5,8);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.m0=m0;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;m0=S.m0;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_1521_14(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 m0=S.m0;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{y0=5487;}
goto L152c;
L152c:;{y1=5424;}
{int t1=y0;u32 t2=r2;{u32&r=t2;r=(r+0x2)&0xffffff;}X[tox(t2)]=t1;}
{int t1=y1;u32 t2=r3;{u32&r=t2;r=(r-0x2)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=wrap(r7,1,0x3ff);a=(i64)(t2)<<32;}
{{i64 s=a;int n=17;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)2612<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{u32 t1=r2;{u32&r=t1;r=(r+0x2)&0xffffff;}int t2=X[atx(t1)];r5=(t2)&0xffffff;}
{r4=(1)&0xffffff;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r0=(t1)&0xffffff;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=wrap(r7,1,0x3ff);{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;y0=t2;}
{y1=4325376;}
{b=-((i64)y1*y0<<9);fv=0;fz=fe=b;y1=4063232;}
{int t1=sx(a>>8);{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x0=t1;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+1)&0xffffff;y1=t2;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+n0)&0xffffff;a=((i64)y1<<32);y0=t2;}
{u32 t1=r2;int t2=X[atx(t1)];int t3=Y[aty(r7)];r2=(r2+1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;x1=t2;y1=t3;}
{int t1=lim(b);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;y1=t1;}
{int t1=Y[aty(r7)];b=(i64)(t1)<<32;}
{int t1=X[atx(r2)];fz=fe=b;fv=0;r0=(t1)&0xffffff;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=lim(a);y0=t1;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=(r2-1)&0xffffff;n0=(t2)&0xffffff;}
{{i64 s=a;int n=4;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{int t1=lim(b);x1=t1;}
{b=((i64)x1*y0<<9);fv=0;fz=fe=b;}
{int t1=lim(a);int t2=lim(b);b=a;X[tox(r4)]=t1;y0=t2;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=y0;r0=(r0+n0)&0xffffff;x0=t2;Y[toy(r4)]=t3;}
{int t1=Y[aty(r2)];fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;y0=t1;}
{{i64 s=b;int n=5;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=X[atx(r2)];a=(i64)(t1)<<32;}
{int t1=lim(b);x0=t1;}
SPILL;S.call(r5,14);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.m0=m0;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;m0=S.m0;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_1524(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 m0=S.m0;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{y0=5472;}
goto L152c;
L152c:;{y1=5424;}
{int t1=y0;u32 t2=r2;{u32&r=t2;r=(r+0x2)&0xffffff;}X[tox(t2)]=t1;}
{int t1=y1;u32 t2=r3;{u32&r=t2;r=(r-0x2)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;a=(i64)(t2)<<32;}
{{i64 s=a;int n=17;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)2612<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{u32 t1=r2;{u32&r=t1;r=(r+0x2)&0xffffff;}int t2=X[atx(t1)];r5=(t2)&0xffffff;}
{r4=(1)&0xffffff;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r0=(t1)&0xffffff;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;y0=t2;}
{y1=4325376;}
{b=-((i64)y1*y0<<9);fv=0;fz=fe=b;y1=4063232;}
{int t1=sx(a>>8);{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x0=t1;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+1)&0xffffff;y1=t2;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+n0)&0xffffff;a=((i64)y1<<32);y0=t2;}
{u32 t1=r2;int t2=X[atx(t1)];int t3=Y[aty(r7)];r2=(r2+1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;x1=t2;y1=t3;}
{int t1=lim(b);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;y1=t1;}
{int t1=Y[aty(r7)];b=(i64)(t1)<<32;}
{int t1=X[atx(r2)];fz=fe=b;fv=0;r0=(t1)&0xffffff;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=lim(a);y0=t1;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=(r2-1)&0xffffff;n0=(t2)&0xffffff;}
{{i64 s=a;int n=4;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{int t1=lim(b);x1=t1;}
{b=((i64)x1*y0<<9);fv=0;fz=fe=b;}
{int t1=lim(a);int t2=lim(b);b=a;X[tox(r4)]=t1;y0=t2;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=y0;r0=(r0+n0)&0xffffff;x0=t2;Y[toy(r4)]=t3;}
{int t1=Y[aty(r2)];fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;y0=t1;}
{{i64 s=b;int n=5;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=X[atx(r2)];a=(i64)(t1)<<32;}
{int t1=lim(b);x0=t1;}
SPILL;S.call(r5,0);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.m0=m0;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;m0=S.m0;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_1524_7(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 m0=S.m0;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{y0=5472;}
goto L152c;
L152c:;{y1=5424;}
{int t1=y0;u32 t2=r2;{u32&r=t2;r=(r+0x2)&0xffffff;}X[tox(t2)]=t1;}
{int t1=y1;u32 t2=r3;{u32&r=t2;r=(r-0x2)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=wrap(r7,1,0x3ff);a=(i64)(t2)<<32;}
{{i64 s=a;int n=17;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)2612<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{u32 t1=r2;{u32&r=t1;r=(r+0x2)&0xffffff;}int t2=X[atx(t1)];r5=(t2)&0xffffff;}
{r4=(1)&0xffffff;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r0=(t1)&0xffffff;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=wrap(r7,1,0x3ff);{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;y0=t2;}
{y1=4325376;}
{b=-((i64)y1*y0<<9);fv=0;fz=fe=b;y1=4063232;}
{int t1=sx(a>>8);{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x0=t1;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+1)&0xffffff;y1=t2;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+n0)&0xffffff;a=((i64)y1<<32);y0=t2;}
{u32 t1=r2;int t2=X[atx(t1)];int t3=Y[aty(r7)];r2=(r2+1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;x1=t2;y1=t3;}
{int t1=lim(b);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;y1=t1;}
{int t1=Y[aty(r7)];b=(i64)(t1)<<32;}
{int t1=X[atx(r2)];fz=fe=b;fv=0;r0=(t1)&0xffffff;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=lim(a);y0=t1;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=(r2-1)&0xffffff;n0=(t2)&0xffffff;}
{{i64 s=a;int n=4;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{int t1=lim(b);x1=t1;}
{b=((i64)x1*y0<<9);fv=0;fz=fe=b;}
{int t1=lim(a);int t2=lim(b);b=a;X[tox(r4)]=t1;y0=t2;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=y0;r0=(r0+n0)&0xffffff;x0=t2;Y[toy(r4)]=t3;}
{int t1=Y[aty(r2)];fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;y0=t1;}
{{i64 s=b;int n=5;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=X[atx(r2)];a=(i64)(t1)<<32;}
{int t1=lim(b);x0=t1;}
SPILL;S.call(r5,7);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.m0=m0;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;m0=S.m0;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_1524_8(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 m0=S.m0;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{y0=5472;}
goto L152c;
L152c:;{y1=5424;}
{int t1=y0;u32 t2=r2;{u32&r=t2;r=(r+0x2)&0xffffff;}X[tox(t2)]=t1;}
{int t1=y1;u32 t2=r3;{u32&r=t2;r=(r-0x2)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;a=(i64)(t2)<<32;}
{{i64 s=a;int n=17;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)2612<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{u32 t1=r2;{u32&r=t1;r=(r+0x2)&0xffffff;}int t2=X[atx(t1)];r5=(t2)&0xffffff;}
{r4=(1)&0xffffff;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r0=(t1)&0xffffff;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;y0=t2;}
{y1=4325376;}
{b=-((i64)y1*y0<<9);fv=0;fz=fe=b;y1=4063232;}
{int t1=sx(a>>8);{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x0=t1;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+1)&0xffffff;y1=t2;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+n0)&0xffffff;a=((i64)y1<<32);y0=t2;}
{u32 t1=r2;int t2=X[atx(t1)];int t3=Y[aty(r7)];r2=(r2+1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;x1=t2;y1=t3;}
{int t1=lim(b);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;y1=t1;}
{int t1=Y[aty(r7)];b=(i64)(t1)<<32;}
{int t1=X[atx(r2)];fz=fe=b;fv=0;r0=(t1)&0xffffff;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=lim(a);y0=t1;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=(r2-1)&0xffffff;n0=(t2)&0xffffff;}
{{i64 s=a;int n=4;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{int t1=lim(b);x1=t1;}
{b=((i64)x1*y0<<9);fv=0;fz=fe=b;}
{int t1=lim(a);int t2=lim(b);b=a;X[tox(r4)]=t1;y0=t2;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=y0;r0=(r0+n0)&0xffffff;x0=t2;Y[toy(r4)]=t3;}
{int t1=Y[aty(r2)];fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;y0=t1;}
{{i64 s=b;int n=5;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=X[atx(r2)];a=(i64)(t1)<<32;}
{int t1=lim(b);x0=t1;}
SPILL;S.call(r5,8);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.m0=m0;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;m0=S.m0;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_1524_14(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 m0=S.m0;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{y0=5472;}
goto L152c;
L152c:;{y1=5424;}
{int t1=y0;u32 t2=r2;{u32&r=t2;r=(r+0x2)&0xffffff;}X[tox(t2)]=t1;}
{int t1=y1;u32 t2=r3;{u32&r=t2;r=(r-0x2)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=wrap(r7,1,0x3ff);a=(i64)(t2)<<32;}
{{i64 s=a;int n=17;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)2612<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{u32 t1=r2;{u32&r=t1;r=(r+0x2)&0xffffff;}int t2=X[atx(t1)];r5=(t2)&0xffffff;}
{r4=(1)&0xffffff;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r0=(t1)&0xffffff;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=wrap(r7,1,0x3ff);{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;y0=t2;}
{y1=4325376;}
{b=-((i64)y1*y0<<9);fv=0;fz=fe=b;y1=4063232;}
{int t1=sx(a>>8);{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x0=t1;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+1)&0xffffff;y1=t2;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+n0)&0xffffff;a=((i64)y1<<32);y0=t2;}
{u32 t1=r2;int t2=X[atx(t1)];int t3=Y[aty(r7)];r2=(r2+1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;x1=t2;y1=t3;}
{int t1=lim(b);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;y1=t1;}
{int t1=Y[aty(r7)];b=(i64)(t1)<<32;}
{int t1=X[atx(r2)];fz=fe=b;fv=0;r0=(t1)&0xffffff;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=lim(a);y0=t1;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=(r2-1)&0xffffff;n0=(t2)&0xffffff;}
{{i64 s=a;int n=4;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{int t1=lim(b);x1=t1;}
{b=((i64)x1*y0<<9);fv=0;fz=fe=b;}
{int t1=lim(a);int t2=lim(b);b=a;X[tox(r4)]=t1;y0=t2;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=y0;r0=(r0+n0)&0xffffff;x0=t2;Y[toy(r4)]=t3;}
{int t1=Y[aty(r2)];fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;y0=t1;}
{{i64 s=b;int n=5;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=X[atx(r2)];a=(i64)(t1)<<32;}
{int t1=lim(b);x0=t1;}
SPILL;S.call(r5,14);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.m0=m0;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;m0=S.m0;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_1527(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 m0=S.m0;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{y0=5502;}
goto L152c;
L152c:;{y1=5424;}
{int t1=y0;u32 t2=r2;{u32&r=t2;r=(r+0x2)&0xffffff;}X[tox(t2)]=t1;}
{int t1=y1;u32 t2=r3;{u32&r=t2;r=(r-0x2)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;a=(i64)(t2)<<32;}
{{i64 s=a;int n=17;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)2612<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{u32 t1=r2;{u32&r=t1;r=(r+0x2)&0xffffff;}int t2=X[atx(t1)];r5=(t2)&0xffffff;}
{r4=(1)&0xffffff;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r0=(t1)&0xffffff;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;y0=t2;}
{y1=4325376;}
{b=-((i64)y1*y0<<9);fv=0;fz=fe=b;y1=4063232;}
{int t1=sx(a>>8);{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x0=t1;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+1)&0xffffff;y1=t2;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+n0)&0xffffff;a=((i64)y1<<32);y0=t2;}
{u32 t1=r2;int t2=X[atx(t1)];int t3=Y[aty(r7)];r2=(r2+1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;x1=t2;y1=t3;}
{int t1=lim(b);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;y1=t1;}
{int t1=Y[aty(r7)];b=(i64)(t1)<<32;}
{int t1=X[atx(r2)];fz=fe=b;fv=0;r0=(t1)&0xffffff;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=lim(a);y0=t1;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=(r2-1)&0xffffff;n0=(t2)&0xffffff;}
{{i64 s=a;int n=4;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{int t1=lim(b);x1=t1;}
{b=((i64)x1*y0<<9);fv=0;fz=fe=b;}
{int t1=lim(a);int t2=lim(b);b=a;X[tox(r4)]=t1;y0=t2;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=y0;r0=(r0+n0)&0xffffff;x0=t2;Y[toy(r4)]=t3;}
{int t1=Y[aty(r2)];fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;y0=t1;}
{{i64 s=b;int n=5;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=X[atx(r2)];a=(i64)(t1)<<32;}
{int t1=lim(b);x0=t1;}
SPILL;S.call(r5,0);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.m0=m0;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;m0=S.m0;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_1527_7(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 m0=S.m0;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{y0=5502;}
goto L152c;
L152c:;{y1=5424;}
{int t1=y0;u32 t2=r2;{u32&r=t2;r=(r+0x2)&0xffffff;}X[tox(t2)]=t1;}
{int t1=y1;u32 t2=r3;{u32&r=t2;r=(r-0x2)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=wrap(r7,1,0x3ff);a=(i64)(t2)<<32;}
{{i64 s=a;int n=17;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)2612<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{u32 t1=r2;{u32&r=t1;r=(r+0x2)&0xffffff;}int t2=X[atx(t1)];r5=(t2)&0xffffff;}
{r4=(1)&0xffffff;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r0=(t1)&0xffffff;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=wrap(r7,1,0x3ff);{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;y0=t2;}
{y1=4325376;}
{b=-((i64)y1*y0<<9);fv=0;fz=fe=b;y1=4063232;}
{int t1=sx(a>>8);{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x0=t1;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+1)&0xffffff;y1=t2;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+n0)&0xffffff;a=((i64)y1<<32);y0=t2;}
{u32 t1=r2;int t2=X[atx(t1)];int t3=Y[aty(r7)];r2=(r2+1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;x1=t2;y1=t3;}
{int t1=lim(b);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;y1=t1;}
{int t1=Y[aty(r7)];b=(i64)(t1)<<32;}
{int t1=X[atx(r2)];fz=fe=b;fv=0;r0=(t1)&0xffffff;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=lim(a);y0=t1;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=(r2-1)&0xffffff;n0=(t2)&0xffffff;}
{{i64 s=a;int n=4;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{int t1=lim(b);x1=t1;}
{b=((i64)x1*y0<<9);fv=0;fz=fe=b;}
{int t1=lim(a);int t2=lim(b);b=a;X[tox(r4)]=t1;y0=t2;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=y0;r0=(r0+n0)&0xffffff;x0=t2;Y[toy(r4)]=t3;}
{int t1=Y[aty(r2)];fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;y0=t1;}
{{i64 s=b;int n=5;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=X[atx(r2)];a=(i64)(t1)<<32;}
{int t1=lim(b);x0=t1;}
SPILL;S.call(r5,7);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.m0=m0;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;m0=S.m0;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_1527_8(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 m0=S.m0;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{y0=5502;}
goto L152c;
L152c:;{y1=5424;}
{int t1=y0;u32 t2=r2;{u32&r=t2;r=(r+0x2)&0xffffff;}X[tox(t2)]=t1;}
{int t1=y1;u32 t2=r3;{u32&r=t2;r=(r-0x2)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;a=(i64)(t2)<<32;}
{{i64 s=a;int n=17;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)2612<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{u32 t1=r2;{u32&r=t1;r=(r+0x2)&0xffffff;}int t2=X[atx(t1)];r5=(t2)&0xffffff;}
{r4=(1)&0xffffff;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r0=(t1)&0xffffff;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;y0=t2;}
{y1=4325376;}
{b=-((i64)y1*y0<<9);fv=0;fz=fe=b;y1=4063232;}
{int t1=sx(a>>8);{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x0=t1;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+1)&0xffffff;y1=t2;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+n0)&0xffffff;a=((i64)y1<<32);y0=t2;}
{u32 t1=r2;int t2=X[atx(t1)];int t3=Y[aty(r7)];r2=(r2+1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;x1=t2;y1=t3;}
{int t1=lim(b);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;y1=t1;}
{int t1=Y[aty(r7)];b=(i64)(t1)<<32;}
{int t1=X[atx(r2)];fz=fe=b;fv=0;r0=(t1)&0xffffff;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=lim(a);y0=t1;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=(r2-1)&0xffffff;n0=(t2)&0xffffff;}
{{i64 s=a;int n=4;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{int t1=lim(b);x1=t1;}
{b=((i64)x1*y0<<9);fv=0;fz=fe=b;}
{int t1=lim(a);int t2=lim(b);b=a;X[tox(r4)]=t1;y0=t2;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=y0;r0=(r0+n0)&0xffffff;x0=t2;Y[toy(r4)]=t3;}
{int t1=Y[aty(r2)];fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;y0=t1;}
{{i64 s=b;int n=5;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=X[atx(r2)];a=(i64)(t1)<<32;}
{int t1=lim(b);x0=t1;}
SPILL;S.call(r5,8);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.m0=m0;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;m0=S.m0;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_1527_14(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 m0=S.m0;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{y0=5502;}
goto L152c;
L152c:;{y1=5424;}
{int t1=y0;u32 t2=r2;{u32&r=t2;r=(r+0x2)&0xffffff;}X[tox(t2)]=t1;}
{int t1=y1;u32 t2=r3;{u32&r=t2;r=(r-0x2)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=wrap(r7,1,0x3ff);a=(i64)(t2)<<32;}
{{i64 s=a;int n=17;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)2612<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{u32 t1=r2;{u32&r=t1;r=(r+0x2)&0xffffff;}int t2=X[atx(t1)];r5=(t2)&0xffffff;}
{r4=(1)&0xffffff;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r0=(t1)&0xffffff;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=wrap(r7,1,0x3ff);{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;y0=t2;}
{y1=4325376;}
{b=-((i64)y1*y0<<9);fv=0;fz=fe=b;y1=4063232;}
{int t1=sx(a>>8);{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x0=t1;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+1)&0xffffff;y1=t2;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+n0)&0xffffff;a=((i64)y1<<32);y0=t2;}
{u32 t1=r2;int t2=X[atx(t1)];int t3=Y[aty(r7)];r2=(r2+1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;x1=t2;y1=t3;}
{int t1=lim(b);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;y1=t1;}
{int t1=Y[aty(r7)];b=(i64)(t1)<<32;}
{int t1=X[atx(r2)];fz=fe=b;fv=0;r0=(t1)&0xffffff;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=lim(a);y0=t1;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=(r2-1)&0xffffff;n0=(t2)&0xffffff;}
{{i64 s=a;int n=4;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{int t1=lim(b);x1=t1;}
{b=((i64)x1*y0<<9);fv=0;fz=fe=b;}
{int t1=lim(a);int t2=lim(b);b=a;X[tox(r4)]=t1;y0=t2;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=y0;r0=(r0+n0)&0xffffff;x0=t2;Y[toy(r4)]=t3;}
{int t1=Y[aty(r2)];fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;y0=t1;}
{{i64 s=b;int n=5;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=X[atx(r2)];a=(i64)(t1)<<32;}
{int t1=lim(b);x0=t1;}
SPILL;S.call(r5,14);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.m0=m0;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;m0=S.m0;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_152a(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 m0=S.m0;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{y0=5457;}
{y1=5424;}
{int t1=y0;u32 t2=r2;{u32&r=t2;r=(r+0x2)&0xffffff;}X[tox(t2)]=t1;}
{int t1=y1;u32 t2=r3;{u32&r=t2;r=(r-0x2)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;a=(i64)(t2)<<32;}
{{i64 s=a;int n=17;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)2612<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{u32 t1=r2;{u32&r=t1;r=(r+0x2)&0xffffff;}int t2=X[atx(t1)];r5=(t2)&0xffffff;}
{r4=(1)&0xffffff;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r0=(t1)&0xffffff;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;y0=t2;}
{y1=4325376;}
{b=-((i64)y1*y0<<9);fv=0;fz=fe=b;y1=4063232;}
{int t1=sx(a>>8);{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x0=t1;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+1)&0xffffff;y1=t2;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+n0)&0xffffff;a=((i64)y1<<32);y0=t2;}
{u32 t1=r2;int t2=X[atx(t1)];int t3=Y[aty(r7)];r2=(r2+1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;x1=t2;y1=t3;}
{int t1=lim(b);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;y1=t1;}
{int t1=Y[aty(r7)];b=(i64)(t1)<<32;}
{int t1=X[atx(r2)];fz=fe=b;fv=0;r0=(t1)&0xffffff;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=lim(a);y0=t1;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=(r2-1)&0xffffff;n0=(t2)&0xffffff;}
{{i64 s=a;int n=4;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{int t1=lim(b);x1=t1;}
{b=((i64)x1*y0<<9);fv=0;fz=fe=b;}
{int t1=lim(a);int t2=lim(b);b=a;X[tox(r4)]=t1;y0=t2;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=y0;r0=(r0+n0)&0xffffff;x0=t2;Y[toy(r4)]=t3;}
{int t1=Y[aty(r2)];fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;y0=t1;}
{{i64 s=b;int n=5;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=X[atx(r2)];a=(i64)(t1)<<32;}
{int t1=lim(b);x0=t1;}
SPILL;S.call(r5,0);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.m0=m0;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;m0=S.m0;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_152a_7(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 m0=S.m0;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{y0=5457;}
{y1=5424;}
{int t1=y0;u32 t2=r2;{u32&r=t2;r=(r+0x2)&0xffffff;}X[tox(t2)]=t1;}
{int t1=y1;u32 t2=r3;{u32&r=t2;r=(r-0x2)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=wrap(r7,1,0x3ff);a=(i64)(t2)<<32;}
{{i64 s=a;int n=17;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)2612<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{u32 t1=r2;{u32&r=t1;r=(r+0x2)&0xffffff;}int t2=X[atx(t1)];r5=(t2)&0xffffff;}
{r4=(1)&0xffffff;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r0=(t1)&0xffffff;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=wrap(r7,1,0x3ff);{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;y0=t2;}
{y1=4325376;}
{b=-((i64)y1*y0<<9);fv=0;fz=fe=b;y1=4063232;}
{int t1=sx(a>>8);{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x0=t1;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+1)&0xffffff;y1=t2;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+n0)&0xffffff;a=((i64)y1<<32);y0=t2;}
{u32 t1=r2;int t2=X[atx(t1)];int t3=Y[aty(r7)];r2=(r2+1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;x1=t2;y1=t3;}
{int t1=lim(b);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;y1=t1;}
{int t1=Y[aty(r7)];b=(i64)(t1)<<32;}
{int t1=X[atx(r2)];fz=fe=b;fv=0;r0=(t1)&0xffffff;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=lim(a);y0=t1;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=(r2-1)&0xffffff;n0=(t2)&0xffffff;}
{{i64 s=a;int n=4;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{int t1=lim(b);x1=t1;}
{b=((i64)x1*y0<<9);fv=0;fz=fe=b;}
{int t1=lim(a);int t2=lim(b);b=a;X[tox(r4)]=t1;y0=t2;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=y0;r0=(r0+n0)&0xffffff;x0=t2;Y[toy(r4)]=t3;}
{int t1=Y[aty(r2)];fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;y0=t1;}
{{i64 s=b;int n=5;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=X[atx(r2)];a=(i64)(t1)<<32;}
{int t1=lim(b);x0=t1;}
SPILL;S.call(r5,7);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.m0=m0;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;m0=S.m0;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_152a_8(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 m0=S.m0;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{y0=5457;}
{y1=5424;}
{int t1=y0;u32 t2=r2;{u32&r=t2;r=(r+0x2)&0xffffff;}X[tox(t2)]=t1;}
{int t1=y1;u32 t2=r3;{u32&r=t2;r=(r-0x2)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;a=(i64)(t2)<<32;}
{{i64 s=a;int n=17;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)2612<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{u32 t1=r2;{u32&r=t1;r=(r+0x2)&0xffffff;}int t2=X[atx(t1)];r5=(t2)&0xffffff;}
{r4=(1)&0xffffff;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r0=(t1)&0xffffff;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;y0=t2;}
{y1=4325376;}
{b=-((i64)y1*y0<<9);fv=0;fz=fe=b;y1=4063232;}
{int t1=sx(a>>8);{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x0=t1;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+1)&0xffffff;y1=t2;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+n0)&0xffffff;a=((i64)y1<<32);y0=t2;}
{u32 t1=r2;int t2=X[atx(t1)];int t3=Y[aty(r7)];r2=(r2+1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;x1=t2;y1=t3;}
{int t1=lim(b);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;y1=t1;}
{int t1=Y[aty(r7)];b=(i64)(t1)<<32;}
{int t1=X[atx(r2)];fz=fe=b;fv=0;r0=(t1)&0xffffff;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=lim(a);y0=t1;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=(r2-1)&0xffffff;n0=(t2)&0xffffff;}
{{i64 s=a;int n=4;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{int t1=lim(b);x1=t1;}
{b=((i64)x1*y0<<9);fv=0;fz=fe=b;}
{int t1=lim(a);int t2=lim(b);b=a;X[tox(r4)]=t1;y0=t2;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=y0;r0=(r0+n0)&0xffffff;x0=t2;Y[toy(r4)]=t3;}
{int t1=Y[aty(r2)];fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;y0=t1;}
{{i64 s=b;int n=5;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=X[atx(r2)];a=(i64)(t1)<<32;}
{int t1=lim(b);x0=t1;}
SPILL;S.call(r5,8);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.m0=m0;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;m0=S.m0;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_152a_14(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 m0=S.m0;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{y0=5457;}
{y1=5424;}
{int t1=y0;u32 t2=r2;{u32&r=t2;r=(r+0x2)&0xffffff;}X[tox(t2)]=t1;}
{int t1=y1;u32 t2=r3;{u32&r=t2;r=(r-0x2)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=wrap(r7,1,0x3ff);a=(i64)(t2)<<32;}
{{i64 s=a;int n=17;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)2612<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{u32 t1=r2;{u32&r=t1;r=(r+0x2)&0xffffff;}int t2=X[atx(t1)];r5=(t2)&0xffffff;}
{r4=(1)&0xffffff;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r0=(t1)&0xffffff;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=wrap(r7,1,0x3ff);{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;y0=t2;}
{y1=4325376;}
{b=-((i64)y1*y0<<9);fv=0;fz=fe=b;y1=4063232;}
{int t1=sx(a>>8);{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x0=t1;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+1)&0xffffff;y1=t2;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+n0)&0xffffff;a=((i64)y1<<32);y0=t2;}
{u32 t1=r2;int t2=X[atx(t1)];int t3=Y[aty(r7)];r2=(r2+1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;x1=t2;y1=t3;}
{int t1=lim(b);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;y1=t1;}
{int t1=Y[aty(r7)];b=(i64)(t1)<<32;}
{int t1=X[atx(r2)];fz=fe=b;fv=0;r0=(t1)&0xffffff;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=lim(a);y0=t1;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=(r2-1)&0xffffff;n0=(t2)&0xffffff;}
{{i64 s=a;int n=4;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{int t1=lim(b);x1=t1;}
{b=((i64)x1*y0<<9);fv=0;fz=fe=b;}
{int t1=lim(a);int t2=lim(b);b=a;X[tox(r4)]=t1;y0=t2;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=y0;r0=(r0+n0)&0xffffff;x0=t2;Y[toy(r4)]=t3;}
{int t1=Y[aty(r2)];fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;y0=t1;}
{{i64 s=b;int n=5;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=X[atx(r2)];a=(i64)(t1)<<32;}
{int t1=lim(b);x0=t1;}
SPILL;S.call(r5,14);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r2=r2;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.m0=m0;S.m2=m2;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r2=S.r2;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;m0=S.m0;m2=S.m2;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_1530(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 m0=S.m0;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;a=(i64)(t2)<<32;}
{{i64 s=a;int n=17;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)2612<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{u32 t1=r2;{u32&r=t1;r=(r+0x2)&0xffffff;}int t2=X[atx(t1)];r5=(t2)&0xffffff;}
{r4=(1)&0xffffff;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r0=(t1)&0xffffff;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;y0=t2;}
{y1=4325376;}
{b=-((i64)y1*y0<<9);fv=0;fz=fe=b;y1=4063232;}
{int t1=sx(a>>8);{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x0=t1;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+1)&0xffffff;y1=t2;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+n0)&0xffffff;a=((i64)y1<<32);y0=t2;}
{u32 t1=r2;int t2=X[atx(t1)];int t3=Y[aty(r7)];r2=(r2+1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;x1=t2;y1=t3;}
{int t1=lim(b);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;y1=t1;}
{int t1=Y[aty(r7)];b=(i64)(t1)<<32;}
{int t1=X[atx(r2)];fz=fe=b;fv=0;r0=(t1)&0xffffff;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=lim(a);y0=t1;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=(r2-1)&0xffffff;n0=(t2)&0xffffff;}
{{i64 s=a;int n=4;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{int t1=lim(b);x1=t1;}
{b=((i64)x1*y0<<9);fv=0;fz=fe=b;}
{int t1=lim(a);int t2=lim(b);b=a;X[tox(r4)]=t1;y0=t2;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=y0;r0=(r0+n0)&0xffffff;x0=t2;Y[toy(r4)]=t3;}
{int t1=Y[aty(r2)];fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;y0=t1;}
{{i64 s=b;int n=5;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=X[atx(r2)];a=(i64)(t1)<<32;}
{int t1=lim(b);x0=t1;}
SPILL;S.call(r5,0);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r2=r2;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.m0=m0;S.m2=m2;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r2=S.r2;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;m0=S.m0;m2=S.m2;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_1530_7(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 m0=S.m0;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{u32 t1=r7;int t2=Y[aty(t1)];r7=wrap(r7,1,0x3ff);a=(i64)(t2)<<32;}
{{i64 s=a;int n=17;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)2612<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{u32 t1=r2;{u32&r=t1;r=(r+0x2)&0xffffff;}int t2=X[atx(t1)];r5=(t2)&0xffffff;}
{r4=(1)&0xffffff;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r0=(t1)&0xffffff;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=wrap(r7,1,0x3ff);{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;y0=t2;}
{y1=4325376;}
{b=-((i64)y1*y0<<9);fv=0;fz=fe=b;y1=4063232;}
{int t1=sx(a>>8);{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x0=t1;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+1)&0xffffff;y1=t2;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+n0)&0xffffff;a=((i64)y1<<32);y0=t2;}
{u32 t1=r2;int t2=X[atx(t1)];int t3=Y[aty(r7)];r2=(r2+1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;x1=t2;y1=t3;}
{int t1=lim(b);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;y1=t1;}
{int t1=Y[aty(r7)];b=(i64)(t1)<<32;}
{int t1=X[atx(r2)];fz=fe=b;fv=0;r0=(t1)&0xffffff;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=lim(a);y0=t1;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=(r2-1)&0xffffff;n0=(t2)&0xffffff;}
{{i64 s=a;int n=4;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{int t1=lim(b);x1=t1;}
{b=((i64)x1*y0<<9);fv=0;fz=fe=b;}
{int t1=lim(a);int t2=lim(b);b=a;X[tox(r4)]=t1;y0=t2;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=y0;r0=(r0+n0)&0xffffff;x0=t2;Y[toy(r4)]=t3;}
{int t1=Y[aty(r2)];fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;y0=t1;}
{{i64 s=b;int n=5;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=X[atx(r2)];a=(i64)(t1)<<32;}
{int t1=lim(b);x0=t1;}
SPILL;S.call(r5,7);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r2=r2;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.m0=m0;S.m2=m2;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r2=S.r2;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;m0=S.m0;m2=S.m2;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_1530_8(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 m0=S.m0;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;a=(i64)(t2)<<32;}
{{i64 s=a;int n=17;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)2612<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{u32 t1=r2;{u32&r=t1;r=(r+0x2)&0xffffff;}int t2=X[atx(t1)];r5=(t2)&0xffffff;}
{r4=(1)&0xffffff;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r0=(t1)&0xffffff;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;y0=t2;}
{y1=4325376;}
{b=-((i64)y1*y0<<9);fv=0;fz=fe=b;y1=4063232;}
{int t1=sx(a>>8);{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x0=t1;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+1)&0xffffff;y1=t2;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+n0)&0xffffff;a=((i64)y1<<32);y0=t2;}
{u32 t1=r2;int t2=X[atx(t1)];int t3=Y[aty(r7)];r2=(r2+1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;x1=t2;y1=t3;}
{int t1=lim(b);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;y1=t1;}
{int t1=Y[aty(r7)];b=(i64)(t1)<<32;}
{int t1=X[atx(r2)];fz=fe=b;fv=0;r0=(t1)&0xffffff;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=lim(a);y0=t1;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=(r2-1)&0xffffff;n0=(t2)&0xffffff;}
{{i64 s=a;int n=4;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{int t1=lim(b);x1=t1;}
{b=((i64)x1*y0<<9);fv=0;fz=fe=b;}
{int t1=lim(a);int t2=lim(b);b=a;X[tox(r4)]=t1;y0=t2;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=y0;r0=(r0+n0)&0xffffff;x0=t2;Y[toy(r4)]=t3;}
{int t1=Y[aty(r2)];fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;y0=t1;}
{{i64 s=b;int n=5;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=X[atx(r2)];a=(i64)(t1)<<32;}
{int t1=lim(b);x0=t1;}
SPILL;S.call(r5,8);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r2=r2;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.m0=m0;S.m2=m2;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r2=S.r2;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;m0=S.m0;m2=S.m2;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_1530_14(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 m0=S.m0;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{u32 t1=r7;int t2=Y[aty(t1)];r7=wrap(r7,1,0x3ff);a=(i64)(t2)<<32;}
{{i64 s=a;int n=17;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)2612<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{u32 t1=r2;{u32&r=t1;r=(r+0x2)&0xffffff;}int t2=X[atx(t1)];r5=(t2)&0xffffff;}
{r4=(1)&0xffffff;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r0=(t1)&0xffffff;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=wrap(r7,1,0x3ff);{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;y0=t2;}
{y1=4325376;}
{b=-((i64)y1*y0<<9);fv=0;fz=fe=b;y1=4063232;}
{int t1=sx(a>>8);{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x0=t1;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+1)&0xffffff;y1=t2;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+n0)&0xffffff;a=((i64)y1<<32);y0=t2;}
{u32 t1=r2;int t2=X[atx(t1)];int t3=Y[aty(r7)];r2=(r2+1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;x1=t2;y1=t3;}
{int t1=lim(b);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;y1=t1;}
{int t1=Y[aty(r7)];b=(i64)(t1)<<32;}
{int t1=X[atx(r2)];fz=fe=b;fv=0;r0=(t1)&0xffffff;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=lim(a);y0=t1;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=(r2-1)&0xffffff;n0=(t2)&0xffffff;}
{{i64 s=a;int n=4;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{int t1=lim(b);x1=t1;}
{b=((i64)x1*y0<<9);fv=0;fz=fe=b;}
{int t1=lim(a);int t2=lim(b);b=a;X[tox(r4)]=t1;y0=t2;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=y0;r0=(r0+n0)&0xffffff;x0=t2;Y[toy(r4)]=t3;}
{int t1=Y[aty(r2)];fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;y0=t1;}
{{i64 s=b;int n=5;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=X[atx(r2)];a=(i64)(t1)<<32;}
{int t1=lim(b);x0=t1;}
SPILL;S.call(r5,14);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.n0=n0;S.n2=n2;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;n0=S.n0;n2=S.n2;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_1551(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 n0=S.n0;u32 n2=S.n2;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc1551=0;
lc1551=16;if(!lc1551)goto L155e;
L1553:;{int t1=X[atx(r1)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;b=(i64)(t1)<<32;}
{{u64 q=a;fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{int t1=lim(a);fv=__builtin_sub_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;X[tox(r2)]=t1;}
{int t1=lim(a);u32 t2=r1;r1=(r1+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=X[atx(r4)];int t2=lim(b);a=((i64)y0<<32);b=(i64)(t1)<<32;y0=t2;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=Y[aty(r4)];r0=(r0+n0)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;}
{{i64 s=b;int n=5;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=X[atx(r2)];int t2=lim(a);a=(i64)(t1)<<32;y0=t2;}
{int t1=lim(b);x0=t1;} E1551:if(--lc1551>0)goto L1553;
L155e:;{int t1=y0;u32 t2=r2;r2=(r2+n2)&0xffffff;Y[toy(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.n0=n0;S.n2=n2;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;n0=S.n0;n2=S.n2;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_1551_8(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 n0=S.n0;u32 n2=S.n2;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc1551=0;
lc1551=16;if(!lc1551)goto L155e;
L1553:;{int t1=X[atx(r1)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;b=(i64)(t1)<<32;}
{{u64 q=a;fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{int t1=lim(a);fv=__builtin_sub_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;X[tox(r2)]=t1;}
{int t1=lim(a);u32 t2=r1;r1=wrap(r1,1,0xf);X[tox(t2)]=t1;}
{int t1=X[atx(r4)];int t2=lim(b);a=((i64)y0<<32);b=(i64)(t1)<<32;y0=t2;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=Y[aty(r4)];r0=(r0+n0)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;}
{{i64 s=b;int n=5;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=X[atx(r2)];int t2=lim(a);a=(i64)(t1)<<32;y0=t2;}
{int t1=lim(b);x0=t1;} E1551:if(--lc1551>0)goto L1553;
L155e:;{int t1=y0;u32 t2=r2;r2=(r2+n2)&0xffffff;Y[toy(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.n0=n0;S.n2=n2;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;n0=S.n0;n2=S.n2;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_1560(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 n0=S.n0;u32 n2=S.n2;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc1560=0;
lc1560=16;if(!lc1560)goto L156d;
L1562:;{int t1=X[atx(r1)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;b=(i64)(t1)<<32;}
{{u64 q=a;fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{int t1=lim(a);fv=__builtin_sub_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;X[tox(r2)]=t1;}
{int t1=lim(b);u32 t2=r1;r1=(r1+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=X[atx(r4)];int t2=lim(b);a=((i64)y0<<32);b=(i64)(t1)<<32;y0=t2;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=Y[aty(r4)];r0=(r0+n0)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;}
{{i64 s=b;int n=5;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=X[atx(r2)];int t2=lim(a);a=(i64)(t1)<<32;y0=t2;}
{int t1=lim(b);x0=t1;} E1560:if(--lc1560>0)goto L1562;
L156d:;{int t1=y0;u32 t2=r2;r2=(r2+n2)&0xffffff;Y[toy(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.n0=n0;S.n2=n2;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;n0=S.n0;n2=S.n2;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_1560_8(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 n0=S.n0;u32 n2=S.n2;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc1560=0;
lc1560=16;if(!lc1560)goto L156d;
L1562:;{int t1=X[atx(r1)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;b=(i64)(t1)<<32;}
{{u64 q=a;fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{int t1=lim(a);fv=__builtin_sub_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;X[tox(r2)]=t1;}
{int t1=lim(b);u32 t2=r1;r1=wrap(r1,1,0xf);X[tox(t2)]=t1;}
{int t1=X[atx(r4)];int t2=lim(b);a=((i64)y0<<32);b=(i64)(t1)<<32;y0=t2;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=Y[aty(r4)];r0=(r0+n0)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;}
{{i64 s=b;int n=5;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=X[atx(r2)];int t2=lim(a);a=(i64)(t1)<<32;y0=t2;}
{int t1=lim(b);x0=t1;} E1560:if(--lc1560>0)goto L1562;
L156d:;{int t1=y0;u32 t2=r2;r2=(r2+n2)&0xffffff;Y[toy(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.n0=n0;S.n2=n2;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;n0=S.n0;n2=S.n2;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_156f(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 n0=S.n0;u32 n2=S.n2;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc156f=0;
lc156f=16;if(!lc156f)goto L157c;
L1571:;{int t1=X[atx(r1)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;b=(i64)(t1)<<32;}
{{u64 q=a;fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{int t1=lim(a);fv=__builtin_sub_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;X[tox(r2)]=t1;}
{int t1=y0;u32 t2=r1;r1=(r1+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=X[atx(r4)];int t2=lim(b);a=((i64)y0<<32);b=(i64)(t1)<<32;y0=t2;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=Y[aty(r4)];r0=(r0+n0)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;}
{{i64 s=b;int n=5;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=X[atx(r2)];int t2=lim(a);a=(i64)(t1)<<32;y0=t2;}
{int t1=lim(b);x0=t1;} E156f:if(--lc156f>0)goto L1571;
L157c:;{int t1=y0;u32 t2=r2;r2=(r2+n2)&0xffffff;Y[toy(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.n0=n0;S.n2=n2;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;n0=S.n0;n2=S.n2;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_156f_8(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 n0=S.n0;u32 n2=S.n2;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc156f=0;
lc156f=16;if(!lc156f)goto L157c;
L1571:;{int t1=X[atx(r1)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;b=(i64)(t1)<<32;}
{{u64 q=a;fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{int t1=lim(a);fv=__builtin_sub_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;X[tox(r2)]=t1;}
{int t1=y0;u32 t2=r1;r1=wrap(r1,1,0xf);X[tox(t2)]=t1;}
{int t1=X[atx(r4)];int t2=lim(b);a=((i64)y0<<32);b=(i64)(t1)<<32;y0=t2;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=Y[aty(r4)];r0=(r0+n0)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;}
{{i64 s=b;int n=5;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=X[atx(r2)];int t2=lim(a);a=(i64)(t1)<<32;y0=t2;}
{int t1=lim(b);x0=t1;} E156f:if(--lc156f>0)goto L1571;
L157c:;{int t1=y0;u32 t2=r2;r2=(r2+n2)&0xffffff;Y[toy(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.n0=n0;S.n2=n2;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;n0=S.n0;n2=S.n2;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_157e(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 n0=S.n0;u32 n2=S.n2;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc157e=0;
lc157e=16;if(!lc157e)goto L158b;
L1580:;{int t1=X[atx(r1)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;b=(i64)(t1)<<32;}
{{u64 q=a;fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{int t1=lim(a);fv=__builtin_sub_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;X[tox(r2)]=t1;}
{int t1=X[atx(r4)];{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x1=t1;}
{int t1=lim(a);u32 t2=r1;int t3=lim(b);r1=(r1+1)&0xffffff;a=((i64)y0<<32);X[tox(t2)]=t1;y0=t3;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=Y[aty(r4)];r0=(r0+n0)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{b=((i64)y0*x0<<9);fv=0;fz=fe=b;}
{int t1=X[atx(r2)];int t2=lim(a);{u64 q=((i64)x1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;a=(i64)(t1)<<32;y0=t2;}
{{i64 s=b;int n=5;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=lim(b);x0=t1;} E157e:if(--lc157e>0)goto L1580;
L158b:;{int t1=y0;u32 t2=r2;r2=(r2+n2)&0xffffff;Y[toy(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.n0=n0;S.n2=n2;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;n0=S.n0;n2=S.n2;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_157e_8(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 n0=S.n0;u32 n2=S.n2;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc157e=0;
lc157e=16;if(!lc157e)goto L158b;
L1580:;{int t1=X[atx(r1)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;b=(i64)(t1)<<32;}
{{u64 q=a;fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{int t1=lim(a);fv=__builtin_sub_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;X[tox(r2)]=t1;}
{int t1=X[atx(r4)];{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x1=t1;}
{int t1=lim(a);u32 t2=r1;int t3=lim(b);r1=wrap(r1,1,0xf);a=((i64)y0<<32);X[tox(t2)]=t1;y0=t3;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=Y[aty(r4)];r0=(r0+n0)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{b=((i64)y0*x0<<9);fv=0;fz=fe=b;}
{int t1=X[atx(r2)];int t2=lim(a);{u64 q=((i64)x1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;a=(i64)(t1)<<32;y0=t2;}
{{i64 s=b;int n=5;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=lim(b);x0=t1;} E157e:if(--lc157e>0)goto L1580;
L158b:;{int t1=y0;u32 t2=r2;r2=(r2+n2)&0xffffff;Y[toy(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n2=n2;S.n5=n5;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m6=m6;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n2=S.n2;n5=S.n5;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m6=S.m6;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_158d(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n2=S.n2;u32 n5=S.n5;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m6=S.m6;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{y0=5487;}
goto L1598;
L1598:;{y1=5532;}
{int t1=y0;u32 t2=r2;{u32&r=t2;r=(r+0x2)&0xffffff;}X[tox(t2)]=t1;}
{int t1=y1;u32 t2=r3;{u32&r=t2;r=(r-0x2)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;a=(i64)(t2)<<32;}
{{i64 s=a;int n=17;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)2612<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{u32 t1=r2;{u32&r=t1;r=(r+0x2)&0xffffff;}int t2=X[atx(t1)];r5=(t2)&0xffffff;}
{r4=(1)&0xffffff;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r0=(t1)&0xffffff;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;y0=t2;}
{y1=4325376;}
{b=-((i64)y1*y0<<9);fv=0;fz=fe=b;y1=4063232;}
{int t1=sx(a>>8);{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x0=t1;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+1)&0xffffff;y1=t2;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+n0)&0xffffff;a=((i64)y1<<32);y0=t2;}
{u32 t1=r2;int t2=X[atx(t1)];int t3=Y[aty(r7)];r2=(r2+1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;x1=t2;y1=t3;}
{int t1=lim(b);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;y1=t1;}
{int t1=Y[aty(r7)];b=(i64)(t1)<<32;}
{int t1=X[atx(r2)];fz=fe=b;fv=0;r0=(t1)&0xffffff;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=(r2-1)&0xffffff;n0=(t2)&0xffffff;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=lim(a);y0=t1;}
{int t1=lim(b);b=a;x1=t1;}
{int t1=sx(r0);a=((i64)x1*y0<<9);fv=0;fz=fe=a;n5=(t1)&0xffffff;}
{{i64 s=b;int n=4;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{int t1=lim(b);int t2=lim(a);X[tox(r4)]=t1;y0=t2;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=y0;r0=(r0+n0)&0xffffff;x0=t2;Y[toy(r4)]=t3;}
{int t1=Y[aty(r2)];fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;y0=t1;}
{{i64 s=b;int n=5;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=X[atx(r2)];a=(i64)(t1)<<32;}
{int t1=lim(b);x0=t1;}
{n2=(3)&0xffffff;}
{m1=(32783)&0xffffff;}
{SPILL;S.call(r5,8);FILL;}
{int t1=sx(n5);r0=(t1)&0xffffff;}
{int t1=sx(m6);m1=(t1)&0xffffff;}
{int t1=X[atx(r4)];b=(i64)(t1)<<32;}
{y1=8323072;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=Y[aty(r4)];r0=(r0+n0)&0xffffff;x0=t2;y0=t3;}
{int t1=Y[aty(r2)];fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;y0=t1;}
{{i64 s=b;int n=5;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=X[atx(r2)];a=(i64)(t1)<<32;}
{int t1=lim(b);x0=t1;}
SPILL;S.call(r5,0);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n2=n2;S.n5=n5;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m6=m6;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n2=S.n2;n5=S.n5;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m6=S.m6;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_158d_7(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n2=S.n2;u32 n5=S.n5;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m6=S.m6;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{y0=5487;}
goto L1598;
L1598:;{y1=5532;}
{int t1=y0;u32 t2=r2;{u32&r=t2;r=(r+0x2)&0xffffff;}X[tox(t2)]=t1;}
{int t1=y1;u32 t2=r3;{u32&r=t2;r=(r-0x2)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=wrap(r7,1,0x3ff);a=(i64)(t2)<<32;}
{{i64 s=a;int n=17;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)2612<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{u32 t1=r2;{u32&r=t1;r=(r+0x2)&0xffffff;}int t2=X[atx(t1)];r5=(t2)&0xffffff;}
{r4=(1)&0xffffff;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r0=(t1)&0xffffff;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=wrap(r7,1,0x3ff);{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;y0=t2;}
{y1=4325376;}
{b=-((i64)y1*y0<<9);fv=0;fz=fe=b;y1=4063232;}
{int t1=sx(a>>8);{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x0=t1;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+1)&0xffffff;y1=t2;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+n0)&0xffffff;a=((i64)y1<<32);y0=t2;}
{u32 t1=r2;int t2=X[atx(t1)];int t3=Y[aty(r7)];r2=(r2+1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;x1=t2;y1=t3;}
{int t1=lim(b);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;y1=t1;}
{int t1=Y[aty(r7)];b=(i64)(t1)<<32;}
{int t1=X[atx(r2)];fz=fe=b;fv=0;r0=(t1)&0xffffff;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=(r2-1)&0xffffff;n0=(t2)&0xffffff;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=lim(a);y0=t1;}
{int t1=lim(b);b=a;x1=t1;}
{int t1=sx(r0);a=((i64)x1*y0<<9);fv=0;fz=fe=a;n5=(t1)&0xffffff;}
{{i64 s=b;int n=4;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{int t1=lim(b);int t2=lim(a);X[tox(r4)]=t1;y0=t2;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=y0;r0=(r0+n0)&0xffffff;x0=t2;Y[toy(r4)]=t3;}
{int t1=Y[aty(r2)];fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;y0=t1;}
{{i64 s=b;int n=5;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=X[atx(r2)];a=(i64)(t1)<<32;}
{int t1=lim(b);x0=t1;}
{n2=(3)&0xffffff;}
{m1=(32783)&0xffffff;}
{SPILL;S.call(r5,14);FILL;}
{int t1=sx(n5);r0=(t1)&0xffffff;}
{int t1=sx(m6);m1=(t1)&0xffffff;}
{int t1=X[atx(r4)];b=(i64)(t1)<<32;}
{y1=8323072;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=Y[aty(r4)];r0=(r0+n0)&0xffffff;x0=t2;y0=t3;}
{int t1=Y[aty(r2)];fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;y0=t1;}
{{i64 s=b;int n=5;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=X[atx(r2)];a=(i64)(t1)<<32;}
{int t1=lim(b);x0=t1;}
SPILL;S.call(r5,7);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n2=n2;S.n5=n5;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m6=m6;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n2=S.n2;n5=S.n5;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m6=S.m6;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_1590(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n2=S.n2;u32 n5=S.n5;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m6=S.m6;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{y0=5472;}
goto L1598;
L1598:;{y1=5532;}
{int t1=y0;u32 t2=r2;{u32&r=t2;r=(r+0x2)&0xffffff;}X[tox(t2)]=t1;}
{int t1=y1;u32 t2=r3;{u32&r=t2;r=(r-0x2)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;a=(i64)(t2)<<32;}
{{i64 s=a;int n=17;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)2612<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{u32 t1=r2;{u32&r=t1;r=(r+0x2)&0xffffff;}int t2=X[atx(t1)];r5=(t2)&0xffffff;}
{r4=(1)&0xffffff;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r0=(t1)&0xffffff;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;y0=t2;}
{y1=4325376;}
{b=-((i64)y1*y0<<9);fv=0;fz=fe=b;y1=4063232;}
{int t1=sx(a>>8);{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x0=t1;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+1)&0xffffff;y1=t2;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+n0)&0xffffff;a=((i64)y1<<32);y0=t2;}
{u32 t1=r2;int t2=X[atx(t1)];int t3=Y[aty(r7)];r2=(r2+1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;x1=t2;y1=t3;}
{int t1=lim(b);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;y1=t1;}
{int t1=Y[aty(r7)];b=(i64)(t1)<<32;}
{int t1=X[atx(r2)];fz=fe=b;fv=0;r0=(t1)&0xffffff;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=(r2-1)&0xffffff;n0=(t2)&0xffffff;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=lim(a);y0=t1;}
{int t1=lim(b);b=a;x1=t1;}
{int t1=sx(r0);a=((i64)x1*y0<<9);fv=0;fz=fe=a;n5=(t1)&0xffffff;}
{{i64 s=b;int n=4;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{int t1=lim(b);int t2=lim(a);X[tox(r4)]=t1;y0=t2;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=y0;r0=(r0+n0)&0xffffff;x0=t2;Y[toy(r4)]=t3;}
{int t1=Y[aty(r2)];fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;y0=t1;}
{{i64 s=b;int n=5;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=X[atx(r2)];a=(i64)(t1)<<32;}
{int t1=lim(b);x0=t1;}
{n2=(3)&0xffffff;}
{m1=(32783)&0xffffff;}
{SPILL;S.call(r5,8);FILL;}
{int t1=sx(n5);r0=(t1)&0xffffff;}
{int t1=sx(m6);m1=(t1)&0xffffff;}
{int t1=X[atx(r4)];b=(i64)(t1)<<32;}
{y1=8323072;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=Y[aty(r4)];r0=(r0+n0)&0xffffff;x0=t2;y0=t3;}
{int t1=Y[aty(r2)];fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;y0=t1;}
{{i64 s=b;int n=5;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=X[atx(r2)];a=(i64)(t1)<<32;}
{int t1=lim(b);x0=t1;}
SPILL;S.call(r5,0);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n2=n2;S.n5=n5;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m6=m6;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n2=S.n2;n5=S.n5;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m6=S.m6;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_1590_7(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n2=S.n2;u32 n5=S.n5;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m6=S.m6;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{y0=5472;}
goto L1598;
L1598:;{y1=5532;}
{int t1=y0;u32 t2=r2;{u32&r=t2;r=(r+0x2)&0xffffff;}X[tox(t2)]=t1;}
{int t1=y1;u32 t2=r3;{u32&r=t2;r=(r-0x2)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=wrap(r7,1,0x3ff);a=(i64)(t2)<<32;}
{{i64 s=a;int n=17;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)2612<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{u32 t1=r2;{u32&r=t1;r=(r+0x2)&0xffffff;}int t2=X[atx(t1)];r5=(t2)&0xffffff;}
{r4=(1)&0xffffff;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r0=(t1)&0xffffff;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=wrap(r7,1,0x3ff);{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;y0=t2;}
{y1=4325376;}
{b=-((i64)y1*y0<<9);fv=0;fz=fe=b;y1=4063232;}
{int t1=sx(a>>8);{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x0=t1;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+1)&0xffffff;y1=t2;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+n0)&0xffffff;a=((i64)y1<<32);y0=t2;}
{u32 t1=r2;int t2=X[atx(t1)];int t3=Y[aty(r7)];r2=(r2+1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;x1=t2;y1=t3;}
{int t1=lim(b);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;y1=t1;}
{int t1=Y[aty(r7)];b=(i64)(t1)<<32;}
{int t1=X[atx(r2)];fz=fe=b;fv=0;r0=(t1)&0xffffff;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=(r2-1)&0xffffff;n0=(t2)&0xffffff;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=lim(a);y0=t1;}
{int t1=lim(b);b=a;x1=t1;}
{int t1=sx(r0);a=((i64)x1*y0<<9);fv=0;fz=fe=a;n5=(t1)&0xffffff;}
{{i64 s=b;int n=4;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{int t1=lim(b);int t2=lim(a);X[tox(r4)]=t1;y0=t2;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=y0;r0=(r0+n0)&0xffffff;x0=t2;Y[toy(r4)]=t3;}
{int t1=Y[aty(r2)];fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;y0=t1;}
{{i64 s=b;int n=5;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=X[atx(r2)];a=(i64)(t1)<<32;}
{int t1=lim(b);x0=t1;}
{n2=(3)&0xffffff;}
{m1=(32783)&0xffffff;}
{SPILL;S.call(r5,14);FILL;}
{int t1=sx(n5);r0=(t1)&0xffffff;}
{int t1=sx(m6);m1=(t1)&0xffffff;}
{int t1=X[atx(r4)];b=(i64)(t1)<<32;}
{y1=8323072;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=Y[aty(r4)];r0=(r0+n0)&0xffffff;x0=t2;y0=t3;}
{int t1=Y[aty(r2)];fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;y0=t1;}
{{i64 s=b;int n=5;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=X[atx(r2)];a=(i64)(t1)<<32;}
{int t1=lim(b);x0=t1;}
SPILL;S.call(r5,7);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n2=n2;S.n5=n5;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m6=m6;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n2=S.n2;n5=S.n5;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m6=S.m6;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_1593(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n2=S.n2;u32 n5=S.n5;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m6=S.m6;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{y0=5502;}
goto L1598;
L1598:;{y1=5532;}
{int t1=y0;u32 t2=r2;{u32&r=t2;r=(r+0x2)&0xffffff;}X[tox(t2)]=t1;}
{int t1=y1;u32 t2=r3;{u32&r=t2;r=(r-0x2)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;a=(i64)(t2)<<32;}
{{i64 s=a;int n=17;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)2612<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{u32 t1=r2;{u32&r=t1;r=(r+0x2)&0xffffff;}int t2=X[atx(t1)];r5=(t2)&0xffffff;}
{r4=(1)&0xffffff;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r0=(t1)&0xffffff;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;y0=t2;}
{y1=4325376;}
{b=-((i64)y1*y0<<9);fv=0;fz=fe=b;y1=4063232;}
{int t1=sx(a>>8);{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x0=t1;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+1)&0xffffff;y1=t2;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+n0)&0xffffff;a=((i64)y1<<32);y0=t2;}
{u32 t1=r2;int t2=X[atx(t1)];int t3=Y[aty(r7)];r2=(r2+1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;x1=t2;y1=t3;}
{int t1=lim(b);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;y1=t1;}
{int t1=Y[aty(r7)];b=(i64)(t1)<<32;}
{int t1=X[atx(r2)];fz=fe=b;fv=0;r0=(t1)&0xffffff;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=(r2-1)&0xffffff;n0=(t2)&0xffffff;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=lim(a);y0=t1;}
{int t1=lim(b);b=a;x1=t1;}
{int t1=sx(r0);a=((i64)x1*y0<<9);fv=0;fz=fe=a;n5=(t1)&0xffffff;}
{{i64 s=b;int n=4;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{int t1=lim(b);int t2=lim(a);X[tox(r4)]=t1;y0=t2;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=y0;r0=(r0+n0)&0xffffff;x0=t2;Y[toy(r4)]=t3;}
{int t1=Y[aty(r2)];fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;y0=t1;}
{{i64 s=b;int n=5;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=X[atx(r2)];a=(i64)(t1)<<32;}
{int t1=lim(b);x0=t1;}
{n2=(3)&0xffffff;}
{m1=(32783)&0xffffff;}
{SPILL;S.call(r5,8);FILL;}
{int t1=sx(n5);r0=(t1)&0xffffff;}
{int t1=sx(m6);m1=(t1)&0xffffff;}
{int t1=X[atx(r4)];b=(i64)(t1)<<32;}
{y1=8323072;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=Y[aty(r4)];r0=(r0+n0)&0xffffff;x0=t2;y0=t3;}
{int t1=Y[aty(r2)];fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;y0=t1;}
{{i64 s=b;int n=5;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=X[atx(r2)];a=(i64)(t1)<<32;}
{int t1=lim(b);x0=t1;}
SPILL;S.call(r5,0);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n2=n2;S.n5=n5;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m6=m6;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n2=S.n2;n5=S.n5;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m6=S.m6;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_1593_7(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n2=S.n2;u32 n5=S.n5;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m6=S.m6;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{y0=5502;}
goto L1598;
L1598:;{y1=5532;}
{int t1=y0;u32 t2=r2;{u32&r=t2;r=(r+0x2)&0xffffff;}X[tox(t2)]=t1;}
{int t1=y1;u32 t2=r3;{u32&r=t2;r=(r-0x2)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=wrap(r7,1,0x3ff);a=(i64)(t2)<<32;}
{{i64 s=a;int n=17;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)2612<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{u32 t1=r2;{u32&r=t1;r=(r+0x2)&0xffffff;}int t2=X[atx(t1)];r5=(t2)&0xffffff;}
{r4=(1)&0xffffff;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r0=(t1)&0xffffff;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=wrap(r7,1,0x3ff);{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;y0=t2;}
{y1=4325376;}
{b=-((i64)y1*y0<<9);fv=0;fz=fe=b;y1=4063232;}
{int t1=sx(a>>8);{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x0=t1;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+1)&0xffffff;y1=t2;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+n0)&0xffffff;a=((i64)y1<<32);y0=t2;}
{u32 t1=r2;int t2=X[atx(t1)];int t3=Y[aty(r7)];r2=(r2+1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;x1=t2;y1=t3;}
{int t1=lim(b);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;y1=t1;}
{int t1=Y[aty(r7)];b=(i64)(t1)<<32;}
{int t1=X[atx(r2)];fz=fe=b;fv=0;r0=(t1)&0xffffff;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=(r2-1)&0xffffff;n0=(t2)&0xffffff;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=lim(a);y0=t1;}
{int t1=lim(b);b=a;x1=t1;}
{int t1=sx(r0);a=((i64)x1*y0<<9);fv=0;fz=fe=a;n5=(t1)&0xffffff;}
{{i64 s=b;int n=4;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{int t1=lim(b);int t2=lim(a);X[tox(r4)]=t1;y0=t2;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=y0;r0=(r0+n0)&0xffffff;x0=t2;Y[toy(r4)]=t3;}
{int t1=Y[aty(r2)];fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;y0=t1;}
{{i64 s=b;int n=5;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=X[atx(r2)];a=(i64)(t1)<<32;}
{int t1=lim(b);x0=t1;}
{n2=(3)&0xffffff;}
{m1=(32783)&0xffffff;}
{SPILL;S.call(r5,14);FILL;}
{int t1=sx(n5);r0=(t1)&0xffffff;}
{int t1=sx(m6);m1=(t1)&0xffffff;}
{int t1=X[atx(r4)];b=(i64)(t1)<<32;}
{y1=8323072;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=Y[aty(r4)];r0=(r0+n0)&0xffffff;x0=t2;y0=t3;}
{int t1=Y[aty(r2)];fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;y0=t1;}
{{i64 s=b;int n=5;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=X[atx(r2)];a=(i64)(t1)<<32;}
{int t1=lim(b);x0=t1;}
SPILL;S.call(r5,7);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n2=n2;S.n5=n5;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m6=m6;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n2=S.n2;n5=S.n5;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m6=S.m6;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_1596(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n2=S.n2;u32 n5=S.n5;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m6=S.m6;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{y0=5457;}
{y1=5532;}
{int t1=y0;u32 t2=r2;{u32&r=t2;r=(r+0x2)&0xffffff;}X[tox(t2)]=t1;}
{int t1=y1;u32 t2=r3;{u32&r=t2;r=(r-0x2)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;a=(i64)(t2)<<32;}
{{i64 s=a;int n=17;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)2612<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{u32 t1=r2;{u32&r=t1;r=(r+0x2)&0xffffff;}int t2=X[atx(t1)];r5=(t2)&0xffffff;}
{r4=(1)&0xffffff;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r0=(t1)&0xffffff;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;y0=t2;}
{y1=4325376;}
{b=-((i64)y1*y0<<9);fv=0;fz=fe=b;y1=4063232;}
{int t1=sx(a>>8);{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x0=t1;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+1)&0xffffff;y1=t2;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+n0)&0xffffff;a=((i64)y1<<32);y0=t2;}
{u32 t1=r2;int t2=X[atx(t1)];int t3=Y[aty(r7)];r2=(r2+1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;x1=t2;y1=t3;}
{int t1=lim(b);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;y1=t1;}
{int t1=Y[aty(r7)];b=(i64)(t1)<<32;}
{int t1=X[atx(r2)];fz=fe=b;fv=0;r0=(t1)&0xffffff;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=(r2-1)&0xffffff;n0=(t2)&0xffffff;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=lim(a);y0=t1;}
{int t1=lim(b);b=a;x1=t1;}
{int t1=sx(r0);a=((i64)x1*y0<<9);fv=0;fz=fe=a;n5=(t1)&0xffffff;}
{{i64 s=b;int n=4;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{int t1=lim(b);int t2=lim(a);X[tox(r4)]=t1;y0=t2;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=y0;r0=(r0+n0)&0xffffff;x0=t2;Y[toy(r4)]=t3;}
{int t1=Y[aty(r2)];fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;y0=t1;}
{{i64 s=b;int n=5;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=X[atx(r2)];a=(i64)(t1)<<32;}
{int t1=lim(b);x0=t1;}
{n2=(3)&0xffffff;}
{m1=(32783)&0xffffff;}
{SPILL;S.call(r5,8);FILL;}
{int t1=sx(n5);r0=(t1)&0xffffff;}
{int t1=sx(m6);m1=(t1)&0xffffff;}
{int t1=X[atx(r4)];b=(i64)(t1)<<32;}
{y1=8323072;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=Y[aty(r4)];r0=(r0+n0)&0xffffff;x0=t2;y0=t3;}
{int t1=Y[aty(r2)];fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;y0=t1;}
{{i64 s=b;int n=5;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=X[atx(r2)];a=(i64)(t1)<<32;}
{int t1=lim(b);x0=t1;}
SPILL;S.call(r5,0);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n2=n2;S.n5=n5;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m6=m6;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n2=S.n2;n5=S.n5;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m6=S.m6;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_1596_7(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n2=S.n2;u32 n5=S.n5;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m6=S.m6;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{y0=5457;}
{y1=5532;}
{int t1=y0;u32 t2=r2;{u32&r=t2;r=(r+0x2)&0xffffff;}X[tox(t2)]=t1;}
{int t1=y1;u32 t2=r3;{u32&r=t2;r=(r-0x2)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=wrap(r7,1,0x3ff);a=(i64)(t2)<<32;}
{{i64 s=a;int n=17;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)2612<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{u32 t1=r2;{u32&r=t1;r=(r+0x2)&0xffffff;}int t2=X[atx(t1)];r5=(t2)&0xffffff;}
{r4=(1)&0xffffff;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r0=(t1)&0xffffff;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=wrap(r7,1,0x3ff);{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;y0=t2;}
{y1=4325376;}
{b=-((i64)y1*y0<<9);fv=0;fz=fe=b;y1=4063232;}
{int t1=sx(a>>8);{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x0=t1;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+1)&0xffffff;y1=t2;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+n0)&0xffffff;a=((i64)y1<<32);y0=t2;}
{u32 t1=r2;int t2=X[atx(t1)];int t3=Y[aty(r7)];r2=(r2+1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;x1=t2;y1=t3;}
{int t1=lim(b);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;y1=t1;}
{int t1=Y[aty(r7)];b=(i64)(t1)<<32;}
{int t1=X[atx(r2)];fz=fe=b;fv=0;r0=(t1)&0xffffff;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=(r2-1)&0xffffff;n0=(t2)&0xffffff;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=lim(a);y0=t1;}
{int t1=lim(b);b=a;x1=t1;}
{int t1=sx(r0);a=((i64)x1*y0<<9);fv=0;fz=fe=a;n5=(t1)&0xffffff;}
{{i64 s=b;int n=4;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{int t1=lim(b);int t2=lim(a);X[tox(r4)]=t1;y0=t2;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=y0;r0=(r0+n0)&0xffffff;x0=t2;Y[toy(r4)]=t3;}
{int t1=Y[aty(r2)];fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;y0=t1;}
{{i64 s=b;int n=5;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=X[atx(r2)];a=(i64)(t1)<<32;}
{int t1=lim(b);x0=t1;}
{n2=(3)&0xffffff;}
{m1=(32783)&0xffffff;}
{SPILL;S.call(r5,14);FILL;}
{int t1=sx(n5);r0=(t1)&0xffffff;}
{int t1=sx(m6);m1=(t1)&0xffffff;}
{int t1=X[atx(r4)];b=(i64)(t1)<<32;}
{y1=8323072;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=Y[aty(r4)];r0=(r0+n0)&0xffffff;x0=t2;y0=t3;}
{int t1=Y[aty(r2)];fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;y0=t1;}
{{i64 s=b;int n=5;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=X[atx(r2)];a=(i64)(t1)<<32;}
{int t1=lim(b);x0=t1;}
SPILL;S.call(r5,7);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r2=r2;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n2=n2;S.n5=n5;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.m6=m6;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r2=S.r2;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n2=S.n2;n5=S.n5;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;m6=S.m6;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_159c(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n2=S.n2;u32 n5=S.n5;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;u32 m6=S.m6;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;a=(i64)(t2)<<32;}
{{i64 s=a;int n=17;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)2612<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{u32 t1=r2;{u32&r=t1;r=(r+0x2)&0xffffff;}int t2=X[atx(t1)];r5=(t2)&0xffffff;}
{r4=(1)&0xffffff;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r0=(t1)&0xffffff;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;y0=t2;}
{y1=4325376;}
{b=-((i64)y1*y0<<9);fv=0;fz=fe=b;y1=4063232;}
{int t1=sx(a>>8);{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x0=t1;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+1)&0xffffff;y1=t2;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+n0)&0xffffff;a=((i64)y1<<32);y0=t2;}
{u32 t1=r2;int t2=X[atx(t1)];int t3=Y[aty(r7)];r2=(r2+1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;x1=t2;y1=t3;}
{int t1=lim(b);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;y1=t1;}
{int t1=Y[aty(r7)];b=(i64)(t1)<<32;}
{int t1=X[atx(r2)];fz=fe=b;fv=0;r0=(t1)&0xffffff;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=(r2-1)&0xffffff;n0=(t2)&0xffffff;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=lim(a);y0=t1;}
{int t1=lim(b);b=a;x1=t1;}
{int t1=sx(r0);a=((i64)x1*y0<<9);fv=0;fz=fe=a;n5=(t1)&0xffffff;}
{{i64 s=b;int n=4;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{int t1=lim(b);int t2=lim(a);X[tox(r4)]=t1;y0=t2;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=y0;r0=(r0+n0)&0xffffff;x0=t2;Y[toy(r4)]=t3;}
{int t1=Y[aty(r2)];fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;y0=t1;}
{{i64 s=b;int n=5;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=X[atx(r2)];a=(i64)(t1)<<32;}
{int t1=lim(b);x0=t1;}
{n2=(3)&0xffffff;}
{m1=(32783)&0xffffff;}
{SPILL;S.call(r5,8);FILL;}
{int t1=sx(n5);r0=(t1)&0xffffff;}
{int t1=sx(m6);m1=(t1)&0xffffff;}
{int t1=X[atx(r4)];b=(i64)(t1)<<32;}
{y1=8323072;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=Y[aty(r4)];r0=(r0+n0)&0xffffff;x0=t2;y0=t3;}
{int t1=Y[aty(r2)];fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;y0=t1;}
{{i64 s=b;int n=5;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=X[atx(r2)];a=(i64)(t1)<<32;}
{int t1=lim(b);x0=t1;}
SPILL;S.call(r5,0);return;
}
#undef SPILL
#undef FILL
}
