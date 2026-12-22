// SPDX-License-Identifier: GPL-3.0-or-later
// The Biofield's synthesis program, partly translated from an instrument's DSP code. Written by a tool, never edited by hand.
#include "vault_biofield_core.hpp"
namespace biofield {
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r2=r2;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n2=n2;S.n5=n5;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.m6=m6;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r2=S.r2;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n2=S.n2;n5=S.n5;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;m6=S.m6;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_159c_7(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n2=S.n2;u32 n5=S.n5;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;u32 m6=S.m6;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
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
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.r7=r7;S.n1=n1;S.n2=n2;S.n7=n7;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;r7=S.r7;n1=S.n1;n2=S.n2;n7=S.n7;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_15cb(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n1=S.n1;u32 n2=S.n2;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc15fd=0;
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;a=(i64)(t2)<<32;}
{{i64 s=a;int n=17;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{u64 q=((i64)2612<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a;x1=5636096;}
{int t1=sx(b>>32);{u32 s=(b>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;r0=(t1)&0xffffff;}
{{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;r4=(1)&0xffffff;}
{{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;n2=(2)&0xffffff;}
{int t1=sx(r1);{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;n1=(t1)&0xffffff;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+1)&0xffffff;{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;y1=t2;}
{int t1=sx(b>>8);b=((i64)y1<<32);x0=t1;}
{int t1=Y[aty(r0)];fv=__builtin_sub_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;y1=t1;}
{int t1=lim(a);fv=__builtin_add_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;n7=(t1)&0xffffff;}
{x0=6684672;}
{int t1=lim(b);u32 t2=r4;int t3=lim(b);r4=(r4+1)&0xffffff;fv=b==INT64_MIN;b=(i64)(0-(u64)b);fz=fe=b;X[tox(t2)]=t1;y0=t3;}
{fv=__builtin_sub_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x0=3735552;}
{a=((i64)y0*x0<<9);fv=0;fz=fe=a;x0=-8388608;}
{int t1=lim(a);fv=__builtin_add_overflow(b,((i64)x0*x0<<9),&b);fz=fe=b;y0=t1;}
{r4=(r4+1)&0xffffff;a=((i64)y0*y0<<9);fv=0;fz=fe=a;}
{int t1=lim(b);int t2=lim(b);{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;X[tox(r4)]=t1;y0=t2;}
{int t1=lim(a);u32 t2=r4;r4=(r4-1)&0xffffff;b=-((i64)y0*y0<<9);fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{int t1=sx(r1);{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;r5=(t1)&0xffffff;}
{int t1=lim(a);u32 t2=r4;r4=(r4-1)&0xffffff;{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{int t1=lim(a);u32 t2=r4;r4=(r4+1)&0xffffff;Y[toy(t2)]=t1;}
{int t1=lim(b);u32 t2=r4;r4=(r4-1)&0xffffff;X[tox(t2)]=t1;}
{SPILL;f_1337(S);FILL;}
{b=0;fz=fe=0;fv=0;r4=(1)&0xffffff;}
{int t1=sx(n1);a=0;fz=fe=0;fv=0;r1=(t1)&0xffffff;}
{int t1=sx(n1);set1(a,~(int)(a>>32));fz=sx(a>>32);fv=0;r5=(t1)&0xffffff;}
{r2=(r2+n2)&0xffffff;}
{int t1=lim(b);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;X[0x3]=t1;}
{int t1=lim(b);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;X[0x2]=t1;}
{SPILL;f_1334(S);FILL;}
{r2=(r2+n2)&0xffffff;}
{int t1=sx(n7);x0=t1;}
{y1=-3801088;}
{int t1=Y[aty(r7)];a=((i64)x0*y1<<9);fv=0;fz=fe=a;y0=t1;}
{int t1=X[0x1];b=(i64)(t1)<<32;}
{int t1=lim(a);{u32 s=(b>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;y1=t1;}
{fv=__builtin_add_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;y1=-8388608;}
{int t1=sx(n1);{u64 q=((i64)y1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;r1=(t1)&0xffffff;}
{int t1=sx(b>>32);x1=t1;}
{int t1=lim(a);y0=t1;}
{int t1=X[atx(r2)];a=((i64)y0*y0<<9);fv=0;fz=fe=a;x0=t1;}
{int t1=lim(a);{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;y1=t1;}
{fv=__builtin_sub_overflow(a,((i64)y1*(i64)(x1&0xffffff)<<9),&a);fz=fe=a;}
{int t1=Y[aty(r2)];b=(i64)(t1)<<32;}
{int t1=sx(a>>32);a=((i64)x0<<32);x0=t1;}
lc15fd=16;if(!lc15fd)goto L1607;
L15ff:;{int t1=X[atx(r1)];int t2=lim(a);a=(i64)(t1)<<32;y1=t2;}
{fv=__builtin_add_overflow(b,((i64)y1*(i64)(x1&0xffffff)<<9),&b);fz=fe=b;}
{fv=__builtin_sub_overflow(a,((i64)y1*(i64)(x0&0xffffff)<<9),&a);fz=fe=a;}
{int t1=lim(b);{u64 q=b;fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;y0=t1;}
{{i64 s=b;int n=2;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{int t1=lim(a);a=((i64)y1<<32);y1=t1;}
{fv=__builtin_add_overflow(a,((i64)y1*(i64)(x1&0xffffff)<<9),&a);fz=fe=a;}
{int t1=lim(b);u32 t2=r1;r1=(r1+1)&0xffffff;b=((i64)y0<<32);X[tox(t2)]=t1;} E15fd:if(--lc15fd>0)goto L15ff;
L1607:;{u32 t1=r2;int t2=lim(a),t3=lim(b);r2=(r2+1)&0xffffff;X[tox(t1)]=t2;Y[tox(t1)]=t3;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.r7=r7;S.n1=n1;S.n2=n2;S.n7=n7;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;r7=S.r7;n1=S.n1;n2=S.n2;n7=S.n7;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_15cb_7(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n1=S.n1;u32 n2=S.n2;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc15fd=0;
{u32 t1=r7;int t2=Y[aty(t1)];r7=wrap(r7,1,0x3ff);a=(i64)(t2)<<32;}
{{i64 s=a;int n=17;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{u64 q=((i64)2612<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a;x1=5636096;}
{int t1=sx(b>>32);{u32 s=(b>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;r0=(t1)&0xffffff;}
{{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;r4=(1)&0xffffff;}
{{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;n2=(2)&0xffffff;}
{int t1=sx(r1);{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;n1=(t1)&0xffffff;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+1)&0xffffff;{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;y1=t2;}
{int t1=sx(b>>8);b=((i64)y1<<32);x0=t1;}
{int t1=Y[aty(r0)];fv=__builtin_sub_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;y1=t1;}
{int t1=lim(a);fv=__builtin_add_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;n7=(t1)&0xffffff;}
{x0=6684672;}
{int t1=lim(b);u32 t2=r4;int t3=lim(b);r4=(r4+1)&0xffffff;fv=b==INT64_MIN;b=(i64)(0-(u64)b);fz=fe=b;X[tox(t2)]=t1;y0=t3;}
{fv=__builtin_sub_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x0=3735552;}
{a=((i64)y0*x0<<9);fv=0;fz=fe=a;x0=-8388608;}
{int t1=lim(a);fv=__builtin_add_overflow(b,((i64)x0*x0<<9),&b);fz=fe=b;y0=t1;}
{r4=(r4+1)&0xffffff;a=((i64)y0*y0<<9);fv=0;fz=fe=a;}
{int t1=lim(b);int t2=lim(b);{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;X[tox(r4)]=t1;y0=t2;}
{int t1=lim(a);u32 t2=r4;r4=(r4-1)&0xffffff;b=-((i64)y0*y0<<9);fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{int t1=sx(r1);{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;r5=(t1)&0xffffff;}
{int t1=lim(a);u32 t2=r4;r4=(r4-1)&0xffffff;{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{int t1=lim(a);u32 t2=r4;r4=(r4+1)&0xffffff;Y[toy(t2)]=t1;}
{int t1=lim(b);u32 t2=r4;r4=(r4-1)&0xffffff;X[tox(t2)]=t1;}
{SPILL;f_1337_7(S);FILL;}
{b=0;fz=fe=0;fv=0;r4=(1)&0xffffff;}
{int t1=sx(n1);a=0;fz=fe=0;fv=0;r1=(t1)&0xffffff;}
{int t1=sx(n1);set1(a,~(int)(a>>32));fz=sx(a>>32);fv=0;r5=(t1)&0xffffff;}
{r2=(r2+n2)&0xffffff;}
{int t1=lim(b);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;X[0x3]=t1;}
{int t1=lim(b);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;X[0x2]=t1;}
{SPILL;f_1334_7(S);FILL;}
{r2=(r2+n2)&0xffffff;}
{int t1=sx(n7);x0=t1;}
{y1=-3801088;}
{int t1=Y[aty(r7)];a=((i64)x0*y1<<9);fv=0;fz=fe=a;y0=t1;}
{int t1=X[0x1];b=(i64)(t1)<<32;}
{int t1=lim(a);{u32 s=(b>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;y1=t1;}
{fv=__builtin_add_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;y1=-8388608;}
{int t1=sx(n1);{u64 q=((i64)y1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;r1=(t1)&0xffffff;}
{int t1=sx(b>>32);x1=t1;}
{int t1=lim(a);y0=t1;}
{int t1=X[atx(r2)];a=((i64)y0*y0<<9);fv=0;fz=fe=a;x0=t1;}
{int t1=lim(a);{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;y1=t1;}
{fv=__builtin_sub_overflow(a,((i64)y1*(i64)(x1&0xffffff)<<9),&a);fz=fe=a;}
{int t1=Y[aty(r2)];b=(i64)(t1)<<32;}
{int t1=sx(a>>32);a=((i64)x0<<32);x0=t1;}
lc15fd=16;if(!lc15fd)goto L1607;
L15ff:;{int t1=X[atx(r1)];int t2=lim(a);a=(i64)(t1)<<32;y1=t2;}
{fv=__builtin_add_overflow(b,((i64)y1*(i64)(x1&0xffffff)<<9),&b);fz=fe=b;}
{fv=__builtin_sub_overflow(a,((i64)y1*(i64)(x0&0xffffff)<<9),&a);fz=fe=a;}
{int t1=lim(b);{u64 q=b;fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;y0=t1;}
{{i64 s=b;int n=2;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{int t1=lim(a);a=((i64)y1<<32);y1=t1;}
{fv=__builtin_add_overflow(a,((i64)y1*(i64)(x1&0xffffff)<<9),&a);fz=fe=a;}
{int t1=lim(b);u32 t2=r1;r1=(r1+1)&0xffffff;b=((i64)y0<<32);X[tox(t2)]=t1;} E15fd:if(--lc15fd>0)goto L15ff;
L1607:;{u32 t1=r2;int t2=lim(a),t3=lim(b);r2=(r2+1)&0xffffff;X[tox(t1)]=t2;Y[tox(t1)]=t3;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.r7=r7;S.n1=n1;S.n2=n2;S.n7=n7;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;r7=S.r7;n1=S.n1;n2=S.n2;n7=S.n7;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_15cb_8(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n1=S.n1;u32 n2=S.n2;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc15fd=0;
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;a=(i64)(t2)<<32;}
{{i64 s=a;int n=17;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{u64 q=((i64)2612<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a;x1=5636096;}
{int t1=sx(b>>32);{u32 s=(b>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;r0=(t1)&0xffffff;}
{{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;r4=(1)&0xffffff;}
{{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;n2=(2)&0xffffff;}
{int t1=sx(r1);{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;n1=(t1)&0xffffff;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+1)&0xffffff;{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;y1=t2;}
{int t1=sx(b>>8);b=((i64)y1<<32);x0=t1;}
{int t1=Y[aty(r0)];fv=__builtin_sub_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;y1=t1;}
{int t1=lim(a);fv=__builtin_add_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;n7=(t1)&0xffffff;}
{x0=6684672;}
{int t1=lim(b);u32 t2=r4;int t3=lim(b);r4=(r4+1)&0xffffff;fv=b==INT64_MIN;b=(i64)(0-(u64)b);fz=fe=b;X[tox(t2)]=t1;y0=t3;}
{fv=__builtin_sub_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x0=3735552;}
{a=((i64)y0*x0<<9);fv=0;fz=fe=a;x0=-8388608;}
{int t1=lim(a);fv=__builtin_add_overflow(b,((i64)x0*x0<<9),&b);fz=fe=b;y0=t1;}
{r4=(r4+1)&0xffffff;a=((i64)y0*y0<<9);fv=0;fz=fe=a;}
{int t1=lim(b);int t2=lim(b);{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;X[tox(r4)]=t1;y0=t2;}
{int t1=lim(a);u32 t2=r4;r4=(r4-1)&0xffffff;b=-((i64)y0*y0<<9);fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{int t1=sx(r1);{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;r5=(t1)&0xffffff;}
{int t1=lim(a);u32 t2=r4;r4=(r4-1)&0xffffff;{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{int t1=lim(a);u32 t2=r4;r4=(r4+1)&0xffffff;Y[toy(t2)]=t1;}
{int t1=lim(b);u32 t2=r4;r4=(r4-1)&0xffffff;X[tox(t2)]=t1;}
{SPILL;f_1337_8(S);FILL;}
{b=0;fz=fe=0;fv=0;r4=(1)&0xffffff;}
{int t1=sx(n1);a=0;fz=fe=0;fv=0;r1=(t1)&0xffffff;}
{int t1=sx(n1);set1(a,~(int)(a>>32));fz=sx(a>>32);fv=0;r5=(t1)&0xffffff;}
{r2=(r2+n2)&0xffffff;}
{int t1=lim(b);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;X[0x3]=t1;}
{int t1=lim(b);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;X[0x2]=t1;}
{SPILL;f_1334_8(S);FILL;}
{r2=(r2+n2)&0xffffff;}
{int t1=sx(n7);x0=t1;}
{y1=-3801088;}
{int t1=Y[aty(r7)];a=((i64)x0*y1<<9);fv=0;fz=fe=a;y0=t1;}
{int t1=X[0x1];b=(i64)(t1)<<32;}
{int t1=lim(a);{u32 s=(b>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;y1=t1;}
{fv=__builtin_add_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;y1=-8388608;}
{int t1=sx(n1);{u64 q=((i64)y1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;r1=(t1)&0xffffff;}
{int t1=sx(b>>32);x1=t1;}
{int t1=lim(a);y0=t1;}
{int t1=X[atx(r2)];a=((i64)y0*y0<<9);fv=0;fz=fe=a;x0=t1;}
{int t1=lim(a);{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;y1=t1;}
{fv=__builtin_sub_overflow(a,((i64)y1*(i64)(x1&0xffffff)<<9),&a);fz=fe=a;}
{int t1=Y[aty(r2)];b=(i64)(t1)<<32;}
{int t1=sx(a>>32);a=((i64)x0<<32);x0=t1;}
lc15fd=16;if(!lc15fd)goto L1607;
L15ff:;{int t1=X[atx(r1)];int t2=lim(a);a=(i64)(t1)<<32;y1=t2;}
{fv=__builtin_add_overflow(b,((i64)y1*(i64)(x1&0xffffff)<<9),&b);fz=fe=b;}
{fv=__builtin_sub_overflow(a,((i64)y1*(i64)(x0&0xffffff)<<9),&a);fz=fe=a;}
{int t1=lim(b);{u64 q=b;fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;y0=t1;}
{{i64 s=b;int n=2;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{int t1=lim(a);a=((i64)y1<<32);y1=t1;}
{fv=__builtin_add_overflow(a,((i64)y1*(i64)(x1&0xffffff)<<9),&a);fz=fe=a;}
{int t1=lim(b);u32 t2=r1;r1=wrap(r1,1,0xf);b=((i64)y0<<32);X[tox(t2)]=t1;} E15fd:if(--lc15fd>0)goto L15ff;
L1607:;{u32 t1=r2;int t2=lim(a),t3=lim(b);r2=(r2+1)&0xffffff;X[tox(t1)]=t2;Y[tox(t1)]=t3;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.r7=r7;S.n1=n1;S.n2=n2;S.n7=n7;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;r7=S.r7;n1=S.n1;n2=S.n2;n7=S.n7;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_15cb_14(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n1=S.n1;u32 n2=S.n2;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc15fd=0;
{u32 t1=r7;int t2=Y[aty(t1)];r7=wrap(r7,1,0x3ff);a=(i64)(t2)<<32;}
{{i64 s=a;int n=17;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{u64 q=((i64)2612<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a;x1=5636096;}
{int t1=sx(b>>32);{u32 s=(b>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;r0=(t1)&0xffffff;}
{{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;r4=(1)&0xffffff;}
{{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;n2=(2)&0xffffff;}
{int t1=sx(r1);{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;n1=(t1)&0xffffff;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+1)&0xffffff;{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;y1=t2;}
{int t1=sx(b>>8);b=((i64)y1<<32);x0=t1;}
{int t1=Y[aty(r0)];fv=__builtin_sub_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;y1=t1;}
{int t1=lim(a);fv=__builtin_add_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;n7=(t1)&0xffffff;}
{x0=6684672;}
{int t1=lim(b);u32 t2=r4;int t3=lim(b);r4=(r4+1)&0xffffff;fv=b==INT64_MIN;b=(i64)(0-(u64)b);fz=fe=b;X[tox(t2)]=t1;y0=t3;}
{fv=__builtin_sub_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x0=3735552;}
{a=((i64)y0*x0<<9);fv=0;fz=fe=a;x0=-8388608;}
{int t1=lim(a);fv=__builtin_add_overflow(b,((i64)x0*x0<<9),&b);fz=fe=b;y0=t1;}
{r4=(r4+1)&0xffffff;a=((i64)y0*y0<<9);fv=0;fz=fe=a;}
{int t1=lim(b);int t2=lim(b);{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;X[tox(r4)]=t1;y0=t2;}
{int t1=lim(a);u32 t2=r4;r4=(r4-1)&0xffffff;b=-((i64)y0*y0<<9);fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{int t1=sx(r1);{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;r5=(t1)&0xffffff;}
{int t1=lim(a);u32 t2=r4;r4=(r4-1)&0xffffff;{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{int t1=lim(a);u32 t2=r4;r4=(r4+1)&0xffffff;Y[toy(t2)]=t1;}
{int t1=lim(b);u32 t2=r4;r4=(r4-1)&0xffffff;X[tox(t2)]=t1;}
{SPILL;f_1337_14(S);FILL;}
{b=0;fz=fe=0;fv=0;r4=(1)&0xffffff;}
{int t1=sx(n1);a=0;fz=fe=0;fv=0;r1=(t1)&0xffffff;}
{int t1=sx(n1);set1(a,~(int)(a>>32));fz=sx(a>>32);fv=0;r5=(t1)&0xffffff;}
{r2=(r2+n2)&0xffffff;}
{int t1=lim(b);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;X[0x3]=t1;}
{int t1=lim(b);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;X[0x2]=t1;}
{SPILL;f_1334_14(S);FILL;}
{r2=(r2+n2)&0xffffff;}
{int t1=sx(n7);x0=t1;}
{y1=-3801088;}
{int t1=Y[aty(r7)];a=((i64)x0*y1<<9);fv=0;fz=fe=a;y0=t1;}
{int t1=X[0x1];b=(i64)(t1)<<32;}
{int t1=lim(a);{u32 s=(b>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;y1=t1;}
{fv=__builtin_add_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;y1=-8388608;}
{int t1=sx(n1);{u64 q=((i64)y1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;r1=(t1)&0xffffff;}
{int t1=sx(b>>32);x1=t1;}
{int t1=lim(a);y0=t1;}
{int t1=X[atx(r2)];a=((i64)y0*y0<<9);fv=0;fz=fe=a;x0=t1;}
{int t1=lim(a);{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;y1=t1;}
{fv=__builtin_sub_overflow(a,((i64)y1*(i64)(x1&0xffffff)<<9),&a);fz=fe=a;}
{int t1=Y[aty(r2)];b=(i64)(t1)<<32;}
{int t1=sx(a>>32);a=((i64)x0<<32);x0=t1;}
lc15fd=16;if(!lc15fd)goto L1607;
L15ff:;{int t1=X[atx(r1)];int t2=lim(a);a=(i64)(t1)<<32;y1=t2;}
{fv=__builtin_add_overflow(b,((i64)y1*(i64)(x1&0xffffff)<<9),&b);fz=fe=b;}
{fv=__builtin_sub_overflow(a,((i64)y1*(i64)(x0&0xffffff)<<9),&a);fz=fe=a;}
{int t1=lim(b);{u64 q=b;fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;y0=t1;}
{{i64 s=b;int n=2;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{int t1=lim(a);a=((i64)y1<<32);y1=t1;}
{fv=__builtin_add_overflow(a,((i64)y1*(i64)(x1&0xffffff)<<9),&a);fz=fe=a;}
{int t1=lim(b);u32 t2=r1;r1=wrap(r1,1,0xf);b=((i64)y0<<32);X[tox(t2)]=t1;} E15fd:if(--lc15fd>0)goto L15ff;
L1607:;{u32 t1=r2;int t2=lim(a),t3=lim(b);r2=(r2+1)&0xffffff;X[tox(t1)]=t2;Y[tox(t1)]=t3;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r1=r1;S.r2=r2;S.m1=m1;S.m2=m2;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r1=S.r1;r2=S.r2;m1=S.m1;m2=S.m2;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_15fb(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r1=S.r1;u32 r2=S.r2;u32 m1=S.m1;u32 m2=S.m2;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc15fd=0;
{int t1=Y[aty(r2)];b=(i64)(t1)<<32;}
{int t1=sx(a>>32);a=((i64)x0<<32);x0=t1;}
lc15fd=16;if(!lc15fd)goto L1607;
L15ff:;{int t1=X[atx(r1)];int t2=lim(a);a=(i64)(t1)<<32;y1=t2;}
{fv=__builtin_add_overflow(b,((i64)y1*(i64)(x1&0xffffff)<<9),&b);fz=fe=b;}
{fv=__builtin_sub_overflow(a,((i64)y1*(i64)(x0&0xffffff)<<9),&a);fz=fe=a;}
{int t1=lim(b);{u64 q=b;fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;y0=t1;}
{{i64 s=b;int n=2;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{int t1=lim(a);a=((i64)y1<<32);y1=t1;}
{fv=__builtin_add_overflow(a,((i64)y1*(i64)(x1&0xffffff)<<9),&a);fz=fe=a;}
{int t1=lim(b);u32 t2=r1;r1=(r1+1)&0xffffff;b=((i64)y0<<32);X[tox(t2)]=t1;} E15fd:if(--lc15fd>0)goto L15ff;
L1607:;{u32 t1=r2;int t2=lim(a),t3=lim(b);r2=(r2+1)&0xffffff;X[tox(t1)]=t2;Y[tox(t1)]=t3;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r1=r1;S.r2=r2;S.m1=m1;S.m2=m2;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r1=S.r1;r2=S.r2;m1=S.m1;m2=S.m2;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_15fb_8(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r1=S.r1;u32 r2=S.r2;u32 m1=S.m1;u32 m2=S.m2;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc15fd=0;
{int t1=Y[aty(r2)];b=(i64)(t1)<<32;}
{int t1=sx(a>>32);a=((i64)x0<<32);x0=t1;}
lc15fd=16;if(!lc15fd)goto L1607;
L15ff:;{int t1=X[atx(r1)];int t2=lim(a);a=(i64)(t1)<<32;y1=t2;}
{fv=__builtin_add_overflow(b,((i64)y1*(i64)(x1&0xffffff)<<9),&b);fz=fe=b;}
{fv=__builtin_sub_overflow(a,((i64)y1*(i64)(x0&0xffffff)<<9),&a);fz=fe=a;}
{int t1=lim(b);{u64 q=b;fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;y0=t1;}
{{i64 s=b;int n=2;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{int t1=lim(a);a=((i64)y1<<32);y1=t1;}
{fv=__builtin_add_overflow(a,((i64)y1*(i64)(x1&0xffffff)<<9),&a);fz=fe=a;}
{int t1=lim(b);u32 t2=r1;r1=wrap(r1,1,0xf);b=((i64)y0<<32);X[tox(t2)]=t1;} E15fd:if(--lc15fd>0)goto L15ff;
L1607:;{u32 t1=r2;int t2=lim(a),t3=lim(b);r2=(r2+1)&0xffffff;X[tox(t1)]=t2;Y[tox(t1)]=t3;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r1=r1;S.r2=r2;S.m1=m1;S.m2=m2;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r1=S.r1;r2=S.r2;m1=S.m1;m2=S.m2;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_1600(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r1=S.r1;u32 r2=S.r2;u32 m1=S.m1;u32 m2=S.m2;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{fv=__builtin_add_overflow(b,((i64)y1*(i64)(x1&0xffffff)<<9),&b);fz=fe=b;}
{fv=__builtin_sub_overflow(a,((i64)y1*(i64)(x0&0xffffff)<<9),&a);fz=fe=a;}
{int t1=lim(b);{u64 q=b;fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;y0=t1;}
{{i64 s=b;int n=2;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{int t1=lim(a);a=((i64)y1<<32);y1=t1;}
{fv=__builtin_add_overflow(a,((i64)y1*(i64)(x1&0xffffff)<<9),&a);fz=fe=a;}
{int t1=lim(b);u32 t2=r1;r1=(r1+1)&0xffffff;b=((i64)y0<<32);X[tox(t2)]=t1;}
{u32 t1=r2;int t2=lim(a),t3=lim(b);r2=(r2+1)&0xffffff;X[tox(t1)]=t2;Y[tox(t1)]=t3;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r1=r1;S.r2=r2;S.m1=m1;S.m2=m2;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r1=S.r1;r2=S.r2;m1=S.m1;m2=S.m2;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_1600_8(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r1=S.r1;u32 r2=S.r2;u32 m1=S.m1;u32 m2=S.m2;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{fv=__builtin_add_overflow(b,((i64)y1*(i64)(x1&0xffffff)<<9),&b);fz=fe=b;}
{fv=__builtin_sub_overflow(a,((i64)y1*(i64)(x0&0xffffff)<<9),&a);fz=fe=a;}
{int t1=lim(b);{u64 q=b;fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;y0=t1;}
{{i64 s=b;int n=2;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{int t1=lim(a);a=((i64)y1<<32);y1=t1;}
{fv=__builtin_add_overflow(a,((i64)y1*(i64)(x1&0xffffff)<<9),&a);fz=fe=a;}
{int t1=lim(b);u32 t2=r1;r1=wrap(r1,1,0xf);b=((i64)y0<<32);X[tox(t2)]=t1;}
{u32 t1=r2;int t2=lim(a),t3=lim(b);r2=(r2+1)&0xffffff;X[tox(t1)]=t2;Y[tox(t1)]=t3;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.r0=r0;S.m0=m0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;r0=S.r0;m0=S.m0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_1609(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;u32 r0=S.r0;u32 m0=S.m0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{b=0;fz=fe=0;fv=0;x0=5646;}
{int v=X[0x6];fc=v>>1&1;X[0x6]=sx(v|0x2);}
{int t1=lim(b);u32 t2=r0;r0=(r0-1)&0xffffff;X[tox(t2)]=t1;}
{int t1=x0;a=((i64)x1<<32);X[tox(r0)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_160e(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r2=r2;S.r6=r6;S.r7=r7;S.m0=m0;S.m2=m2;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r2=S.r2;r6=S.r6;r7=S.r7;m0=S.m0;m2=S.m2;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_160f(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r2=S.r2;u32 r6=S.r6;u32 r7=S.r7;u32 m0=S.m0;u32 m2=S.m2;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{u32 t1=r6;{u32&r=t1;r=(r+0x3)&0xffffff;}int t2=Y[aty(t1)];y0=t2;}
{fv=__builtin_sub_overflow(a,((i64)y0*128<<9),&a);fz=fe=a;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;y1=5641;}
if((fz!=0&&(fz<0)==fv)){a=((i64)x1<<32);}
{int t1=sx(a>>32);r2=(t1)&0xffffff;}
{int t1=X[atx(r0)];x0=t1;}
{int t1=Y[aty(r2)];b=((i64)x0<<32);y0=t1;}
{int t1=sx(r7);fv=__builtin_sub_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;a=(i64)(t1)<<32;}
if((fz==0||(fz<0)!=fv)){a=((i64)y1<<32);}
{int t1=lim(b);u32 t2=r0;r0=(r0-1)&0xffffff;X[tox(t2)]=t1;}
{int t1=sx(a>>32);u32 t2=r0;r0=(r0+1)&0xffffff;a=((i64)x1<<32);X[tox(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r2=r2;S.r6=r6;S.r7=r7;S.m0=m0;S.m2=m2;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r2=S.r2;r6=S.r6;r7=S.r7;m0=S.m0;m2=S.m2;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_161c(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r2=S.r2;u32 r6=S.r6;u32 r7=S.r7;u32 m0=S.m0;u32 m2=S.m2;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{u32 t1=r6;{u32&r=t1;r=(r+0x3)&0xffffff;}int t2=Y[aty(t1)];y0=t2;}
{fv=__builtin_sub_overflow(a,((i64)y0*128<<9),&a);fz=fe=a;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;y1=5741;}
if((fz!=0&&(fz<0)==fv)){a=((i64)x1<<32);}
{int t1=sx(a>>32);r2=(t1)&0xffffff;}
{int t1=X[atx(r0)];x0=t1;}
{int t1=Y[aty(r2)];b=((i64)x0<<32);y0=t1;}
{int t1=sx(r7);fv=__builtin_sub_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;a=(i64)(t1)<<32;}
if((fz==0||(fz<0)!=fv)){a=((i64)y1<<32);}
{int t1=lim(b);u32 t2=r0;r0=(r0-1)&0xffffff;X[tox(t2)]=t1;}
{int t1=sx(a>>32);u32 t2=r0;r0=(r0+1)&0xffffff;a=((i64)x1<<32);X[tox(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x1=x1;S.r0=r0;S.m0=m0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x1=S.x1;r0=S.r0;m0=S.m0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_1626(State& S){
i64 a=S.a;i64 b=S.b;int x1=S.x1;u32 r0=S.r0;u32 m0=S.m0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{int t1=lim(b);u32 t2=r0;r0=(r0-1)&0xffffff;X[tox(t2)]=t1;}
{int t1=sx(a>>32);u32 t2=r0;r0=(r0+1)&0xffffff;a=((i64)x1<<32);X[tox(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r2=r2;S.r6=r6;S.m0=m0;S.m2=m2;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r2=S.r2;r6=S.r6;m0=S.m0;m2=S.m2;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_1629(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r2=S.r2;u32 r6=S.r6;u32 m0=S.m0;u32 m2=S.m2;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{r6=(r6+1)&0xffffff;}
{u32 t1=r6;int t2=Y[aty(t1)];r6=(r6+1)&0xffffff;a=((i64)x1<<32);y0=t2;}
{fv=__builtin_sub_overflow(a,((i64)y0*128<<9),&a);fz=fe=a;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz!=0&&(fz<0)==fv)){a=((i64)x1<<32);}
{int t1=sx(a>>32);r2=(t1)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r6;int t4=Y[aty(t3)];r0=(r0-1)&0xffffff;r6=(r6+1)&0xffffff;x0=t2;y1=t4;}
{int t1=Y[aty(r2)];b=((i64)x0<<32);y0=t1;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;a=(i64)(t2)<<32;}
{fv=__builtin_sub_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x0=5708;}
{int t1=lim(b);u32 t2=r0;r0=(r0-1)&0xffffff;{u64 q=((i64)y1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;X[tox(t2)]=t1;}
{{u64 q=mag(((i64)x0<<32)),p=mag(b);fc=q>p;fz=fe=(i64)(p-q);}fv=0;}
if((fz<0)!=fv){a=((i64)x0<<32);}
{int t1=sx(a>>32);a=((i64)x1<<32);X[tox(r0)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r6=r6;S.m0=m0;S.m2=m2;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r6=S.r6;m0=S.m0;m2=S.m2;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_1639(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r6=S.r6;u32 m0=S.m0;u32 m2=S.m2;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{r6=(r6+1)&0xffffff;}
{u32 t1=r6;int t2=Y[aty(t1)];r6=(r6+1)&0xffffff;a=((i64)x1<<32);y0=t2;}
{fv=__builtin_sub_overflow(a,((i64)y0*128<<9),&a);fz=fe=a;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz!=0&&(fz<0)==fv)){a=((i64)x1<<32);}
{int t1=sx(a>>32);r2=(t1)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r6;int t4=Y[aty(t3)];r0=(r0+1)&0xffffff;r6=(r6+1)&0xffffff;x0=t2;y1=t4;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0-1)&0xffffff;b=((i64)x0<<32);r1=(t2)&0xffffff;}
{int t1=Y[aty(r2)];y0=t1;}
{fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;}
{int t1=sx(r6);fv=__builtin_sub_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x0=t1;}
{int t1=lim(b);u32 t2=r0;r0=(r0-1)&0xffffff;a=((i64)x1<<32);X[tox(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r6=r6;S.m0=m0;S.m2=m2;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r6=S.r6;m0=S.m0;m2=S.m2;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_163a(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r6=S.r6;u32 m0=S.m0;u32 m2=S.m2;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{u32 t1=r6;int t2=Y[aty(t1)];r6=(r6+1)&0xffffff;a=((i64)x1<<32);y0=t2;}
{fv=__builtin_sub_overflow(a,((i64)y0*128<<9),&a);fz=fe=a;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz!=0&&(fz<0)==fv)){a=((i64)x1<<32);}
{int t1=sx(a>>32);r2=(t1)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r6;int t4=Y[aty(t3)];r0=(r0+1)&0xffffff;r6=(r6+1)&0xffffff;x0=t2;y1=t4;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0-1)&0xffffff;b=((i64)x0<<32);r1=(t2)&0xffffff;}
{int t1=Y[aty(r2)];y0=t1;}
{fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;}
{int t1=sx(r6);fv=__builtin_sub_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x0=t1;}
{int t1=lim(b);u32 t2=r0;r0=(r0-1)&0xffffff;a=((i64)x1<<32);X[tox(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.b=b;S.x0=x0;S.y0=y0;S.y1=y1;S.r0=r0;S.n0=n0;S.m0=m0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL b=S.b;x0=S.x0;y0=S.y0;y1=S.y1;r0=S.r0;n0=S.n0;m0=S.m0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_1646(State& S){
i64 b=S.b;int x0=S.x0;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 n0=S.n0;u32 m0=S.m0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+n0)&0xffffff;x0=t2;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;b=((i64)x0<<32);y0=t2;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0-n0)&0xffffff;fv=__builtin_sub_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;y1=t2;}
{r0=(r0-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;}
{int t1=lim(b);X[tox(r0)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r7=r7;S.n0=n0;S.m0=m0;S.m1=m1;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r7=S.r7;n0=S.n0;m0=S.m0;m1=S.m1;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_164c(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r7=S.r7;u32 n0=S.n0;u32 m0=S.m0;u32 m1=S.m1;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+n0)&0xffffff;x0=t2;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;b=((i64)x0<<32);y0=t2;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0-n0)&0xffffff;fv=__builtin_sub_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;y1=t2;}
{r0=(r0-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;}
{int t1=sx(r7);y0=t1;}
{int t1=lim(b);u32 t2=r0;r0=(r0+1)&0xffffff;{u64 q=((i64)y1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;X[tox(t2)]=t1;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0-1)&0xffffff;{u64 q=mag(((i64)y0<<32)),p=mag(b);fc=q>p;fz=fe=(i64)(p-q);}fv=0;r1=(t2)&0xffffff;}
if((fz<0)!=fv)goto L1655;
SPILL;return;
L1655:;{int t1=X[atx(r1)];a=(i64)(t1)<<32;}
{set1(a,(int)(a>>32)&(7));fz=sx(a>>32);fv=0;}
{{u64 q=((i64)5696<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{int t1=sx(a>>32);r7=(t1)&0xffffff;}
{r0=(r0-1)&0xffffff;}
{int t1=Y[aty(r7)];b=(i64)(t1)<<32;}
{int t1=sx(b>>32);a=((i64)x1<<32);X[tox(r0)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.r0=r0;S.r2=r2;S.r6=r6;S.m0=m0;S.m2=m2;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;r0=S.r0;r2=S.r2;r6=S.r6;m0=S.m0;m2=S.m2;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_165e(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;u32 r0=S.r0;u32 r2=S.r2;u32 r6=S.r6;u32 m0=S.m0;u32 m2=S.m2;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{u32 t1=r6;int t2=Y[aty(t1)];r6=(r6+1)&0xffffff;a=(i64)(t2)<<32;}
{{i64 s=a;int n=16;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=X[atx(r0)];{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t1)<<32;}
{int t1=sx(a>>32);r2=(t1)&0xffffff;}
{int t1=Y[aty(r2)];a=((i64)x1<<32);x0=t1;}
{{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
if((fe>>55)!=(fe>>63))goto L1668;
{int t1=lim(b);a=((i64)x1<<32);X[tox(r0)]=t1;}
SPILL;return;
L1668:;{x0=5689;}
{int t1=lim(b);u32 t2=r0;r0=(r0-1)&0xffffff;a=((i64)x1<<32);X[tox(t2)]=t1;}
{int t1=x0;X[tox(r0)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r2=r2;S.r3=r3;S.r6=r6;S.r7=r7;S.n0=n0;S.m0=m0;S.m2=m2;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r2=S.r2;r3=S.r3;r6=S.r6;r7=S.r7;n0=S.n0;m0=S.m0;m2=S.m2;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_166d(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r2=S.r2;u32 r3=S.r3;u32 r6=S.r6;u32 r7=S.r7;u32 n0=S.n0;u32 m0=S.m0;u32 m2=S.m2;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{int t1=Y[aty(r6)];a=((i64)x1<<32);y0=t1;}
{fv=__builtin_add_overflow(a,((i64)y0*128<<9),&a);fz=fe=a;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0-1)&0xffffff;{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;b=(i64)(t2)<<32;}
if((fz<0)!=fv){a=((i64)x1<<32);}
{int t1=sx(a>>32);r2=(t1)&0xffffff;}
{r3=(5673)&0xffffff;}
{int t1=Y[aty(r2)];x0=t1;}
{u32 t1=r0;{u32&r=t1;r=(r+n0)&0xffffff;}int t2=X[atx(t1)];{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;y1=t2;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;{u64 q=((i64)y1<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;r7=(t2)&0xffffff;}
if((fz<0)==fv){b=((i64)y1<<32);r7=r3;}
{int t1=lim(b);u32 t2=r0;r0=(r0-1)&0xffffff;X[tox(t2)]=t1;}
{int t1=sx(r7);a=((i64)x1<<32);X[tox(r0)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.r0=r0;S.r1=r1;S.r7=r7;S.m0=m0;S.m1=m1;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;r0=S.r0;r1=S.r1;r7=S.r7;m0=S.m0;m1=S.m1;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_167b(State& S){
i64 a=S.a;int x0=S.x0;u32 r0=S.r0;u32 r1=S.r1;u32 r7=S.r7;u32 m0=S.m0;u32 m1=S.m1;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{u32 t1=r0;{u32&r=t1;r=(r+0x1)&0xffffff;}int t2=X[atx(t1)];r1=(t2)&0xffffff;}
{x0=5741;}
{int t1=X[atx(r1)];a=(i64)(t1)<<32;}
{set1(a,(int)(a>>32)&(7));fz=sx(a>>32);fv=0;}
{fz=fe=a;fv=0;a=(i64)(5726)<<32;}
if(fz!=0){a=((i64)x0<<32);}
{int t1=sx(a>>32);r7=(t1)&0xffffff;}
{int t1=sx(a>>32);u32 t2=r0;{u32&r=t2;r=(r-0x1)&0xffffff;}X[tox(t2)]=t1;}
SPILL;S.call(r7,0);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.r1=r1;S.r3=r3;S.r4=r4;S.n1=n1;S.n3=n3;S.n4=n4;S.m1=m1;S.m3=m3;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;r1=S.r1;r3=S.r3;r4=S.r4;n1=S.n1;n3=S.n3;n4=S.n4;m1=S.m1;m3=S.m3;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_1687(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;u32 r1=S.r1;u32 r3=S.r3;u32 r4=S.r4;u32 n1=S.n1;u32 n3=S.n3;u32 n4=S.n4;u32 m1=S.m1;u32 m3=S.m3;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc168e=0;
{u32 t1=r3;{u32&r=t1;r=(r+0x2)&0xffffff;}int t2=X[atx(t1)];r1=(t2)&0xffffff;}
{n1=(4)&0xffffff;}
{u32 t1=r3;{u32&r=t1;r=(r+0x3)&0xffffff;}r3=((int)t1)&0xffffff;}
{n3=(4)&0xffffff;}
{x1=32768;}
lc168e=4;if(!lc168e)goto L169c;
L1690:;{r4=(5832)&0xffffff;}
{r1=(r1+n1)&0xffffff;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+n1)&0xffffff;x0=t2;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1-1)&0xffffff;a=((i64)x1*x0<<9);fv=0;fz=fe=a;x0=t2;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;b=((i64)x1*x0<<9);fv=0;fz=fe=b;n4=(t2)&0xffffff;}
{int t1=sx(a>>8);u32 t2=r3;r3=(r3+1)&0xffffff;X[tox(t2)]=t1;}
{r4=(r4-n4)&0xffffff;}
{int t1=Y[aty(r4)];x0=t1;}
{r1=(r1+n1)&0xffffff;}
{int t1=x0;u32 t2=r3;r3=(r3+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=sx(b>>8);u32 t2=r3;r3=(r3+n3)&0xffffff;X[tox(t2)]=t1;} E168e:if(--lc168e>0)goto L1690;
L169c:;SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r7=r7;S.n3=n3;S.n5=n5;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r7=S.r7;n3=S.n3;n5=S.n5;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_169d(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r7=S.r7;u32 n3=S.n3;u32 n5=S.n5;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{x0=5962;}
{u32 t1=r1;{u32&r=t1;r=(r+0x0)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{set1(a,(int)(a>>32)&(7));fz=sx(a>>32);fv=0;}
{u32 t1=r1;{u32&r=t1;r=(r+0x4)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{set1(b,(int)(b>>32)&(1));fz=sx(b>>32);fv=0;}
{{u32 s=(b>>32)&0xffffff;int n=3;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{int t1=X[0x11];{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t1;}
{{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;n5=(2)&0xffffff;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x3)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r1;{u32&r=t1;r=(r+0x5)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{{i64 s=b;int n=17;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{fz=fe=b;fv=0;x1=131072;}
if(fz==0){b=((i64)x0<<32);}
{int t1=sx(a>>32);{u64 q=((i64)x1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;r2=(t1)&0xffffff;}
{u32 t1=r1;{u32&r=t1;r=(r+0x3)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{int t1=X[0x13];fz=fe=a;fv=0;y0=t1;}
if(fz==0)goto L16be;
{r7=(1746)&0xffffff;}
{int t1=X[0x14];x1=t1;}
L16b2:;{u32 t1=r7;int t2=X[atx(t1)];r7=(r7+1)&0xffffff;a=0;fz=fe=0;fv=0;x0=t2;}
{int t1=x0;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r3=(t1)&0xffffff;}
if(fz==0)goto L16be;
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0)goto L16b2;
{u32 t1=r3;{u32&r=t1;r=(r+0x8)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{int t1=sx(r0);{u64 q=((i64)y0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;a=(i64)(t1)<<32;}
if(fz!=0)goto L16b2;
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;n3=(1)&0xffffff;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{int t1=sx(a>>32);r3=(t1)&0xffffff;}
{u32 t1=r3;{u32&r=t1;r=(r+n3)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
L16be:;{int t1=Y[aty(r2)];x0=t1;}
{int t1=sx(b>>32);a=((i64)x0<<32);n3=(t1)&0xffffff;}
{a=(i64)(5946)<<32;}
{u32 t1=r1;{u32&r=t1;r=(r+0x7)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{x1=5971;}
{{u64 q=((i64)64<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz<0)!=fv){a=((i64)x1<<32);}
{u32 t1=r0;{u32&r=t1;r=(r+0x7)&0xffffff;}r7=((int)t1)&0xffffff;}
{u32 t1=r1;{u32&r=t1;r=(r+0x6)&0xffffff;}int t2=X[atx(t1)];y0=t2;}
{int t1=X[0x11];b=((i64)y0*y0<<9);fv=0;fz=fe=b;x1=t1;}
{int t1=sx(a>>32);r3=(t1)&0xffffff;}
{int t1=sx(b>>8);u32 t2=r0;r0=(r0-1)&0xffffff;b=0;fz=fe=0;fv=0;X[tox(t2)]=t1;}
{int t1=sx(a>>32);u32 t2=r0;r0=(r0+1)&0xffffff;a=0;fz=fe=0;fv=0;X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r7;u32 t3=r0;int t4=Y[aty(t3)];r7=(r7-1)&0xffffff;r0=(r0+1)&0xffffff;set1(a,~(int)(a>>32));fz=sx(a>>32);fv=0;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(b);u32 t2=r7;r7=(r7-1)&0xffffff;b=((i64)x1<<32);X[tox(t2)]=t1;}
{int t1=sx(n3);u32 t2=r0;r0=(r0-1)&0xffffff;{u32 s=(b>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;X[tox(t2)]=t1;}
{int t1=lim(a);u32 t2=r7;r7=(r7-1)&0xffffff;{u64 q=((i64)x1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;X[tox(t2)]=t1;}
{int t1=sx(b>>32);X[0x11]=t1;}
SPILL;S.call(r3,0);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.r0=r0;S.r1=r1;S.r3=r3;S.r7=r7;S.n3=n3;S.m0=m0;S.m1=m1;S.m3=m3;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;r0=S.r0;r1=S.r1;r3=S.r3;r7=S.r7;n3=S.n3;m0=S.m0;m1=S.m1;m3=S.m3;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_16c8(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;u32 r0=S.r0;u32 r1=S.r1;u32 r3=S.r3;u32 r7=S.r7;u32 n3=S.n3;u32 m0=S.m0;u32 m1=S.m1;u32 m3=S.m3;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{u32 t1=r0;{u32&r=t1;r=(r+0x7)&0xffffff;}r7=((int)t1)&0xffffff;}
{u32 t1=r1;{u32&r=t1;r=(r+0x6)&0xffffff;}int t2=X[atx(t1)];y0=t2;}
{int t1=X[0x11];b=((i64)y0*y0<<9);fv=0;fz=fe=b;x1=t1;}
{int t1=sx(a>>32);r3=(t1)&0xffffff;}
{int t1=sx(b>>8);u32 t2=r0;r0=(r0-1)&0xffffff;b=0;fz=fe=0;fv=0;X[tox(t2)]=t1;}
{int t1=sx(a>>32);u32 t2=r0;r0=(r0+1)&0xffffff;a=0;fz=fe=0;fv=0;X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r7;u32 t3=r0;int t4=Y[aty(t3)];r7=(r7-1)&0xffffff;r0=(r0+1)&0xffffff;set1(a,~(int)(a>>32));fz=sx(a>>32);fv=0;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(b);u32 t2=r7;r7=(r7-1)&0xffffff;b=((i64)x1<<32);X[tox(t2)]=t1;}
{int t1=sx(n3);u32 t2=r0;r0=(r0-1)&0xffffff;{u32 s=(b>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;X[tox(t2)]=t1;}
{int t1=lim(a);u32 t2=r7;r7=(r7-1)&0xffffff;{u64 q=((i64)x1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;X[tox(t2)]=t1;}
{int t1=sx(b>>32);X[0x11]=t1;}
SPILL;S.call(r3,0);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.r0=r0;S.r2=r2;S.r6=r6;S.m0=m0;S.m2=m2;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;r0=S.r0;r2=S.r2;r6=S.r6;m0=S.m0;m2=S.m2;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_16d4(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;u32 r0=S.r0;u32 r2=S.r2;u32 r6=S.r6;u32 m0=S.m0;u32 m2=S.m2;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r6;int t4=Y[aty(t3)];r0=(r0+1)&0xffffff;r6=(r6+1)&0xffffff;x0=t2;y0=t4;}
{b=(i64)(9618)<<32;}
{fv=__builtin_add_overflow(b,((i64)y0*128<<9),&b);fz=fe=b;}
{int t1=sx(b>>32);{u32 s=(b>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;r2=(t1)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;x1=t2;}
{int t1=x1;u32 t2=r0;r0=(r0-1)&0xffffff;a=((i64)x1<<32);X[tox(t2)]=t1;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2+1)&0xffffff;x0=t2;}
{int t1=sx(b>>8);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;y0=t1;}
{int t1=X[atx(r2)];fv=__builtin_sub_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t1;}
{fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;}
{int t1=sx(a>>32);X[tox(r0)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.y0=y0;S.r0=r0;S.r2=r2;S.r6=r6;S.m0=m0;S.m2=m2;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;y0=S.y0;r0=S.r0;r2=S.r2;r6=S.r6;m0=S.m0;m2=S.m2;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_16e1(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int y0=S.y0;u32 r0=S.r0;u32 r2=S.r2;u32 r6=S.r6;u32 m0=S.m0;u32 m2=S.m2;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r6;int t4=Y[aty(t3)];r0=(r0+1)&0xffffff;r6=(r6+1)&0xffffff;a=0;fz=fe=0;fv=0;x0=t2;y0=t4;}
{b=(i64)(9618)<<32;}
{fv=__builtin_add_overflow(b,((i64)y0*128<<9),&b);fz=fe=b;}
{int t1=sx(b>>32);{u32 s=(b>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;r2=(t1)&0xffffff;}
{int t1=X[atx(r0)];{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;a=(i64)(-8388608)<<32;}
if(fz>=0){i64 z=fz,e=fe;int v=fv,c=fc;fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2+1)&0xffffff;x0=t2;}
{int t1=sx(b>>8);b=((i64)x0<<32);y0=t1;}
{int t1=X[atx(r2)];fv=__builtin_sub_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x0=t1;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x0=t2;}
{int t1=lim(a);u32 t2=r0;r0=(r0-1)&0xffffff;{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;X[tox(t2)]=t1;}
{int t1=sx(b>>32);X[tox(r0)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.y0=y0;S.r0=r0;S.r2=r2;S.m0=m0;S.m2=m2;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;y0=S.y0;r0=S.r0;r2=S.r2;m0=S.m0;m2=S.m2;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_16e8(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int y0=S.y0;u32 r0=S.r0;u32 r2=S.r2;u32 m0=S.m0;u32 m2=S.m2;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
if(fz>=0){i64 z=fz,e=fe;int v=fv,c=fc;fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2+1)&0xffffff;x0=t2;}
{int t1=sx(b>>8);b=((i64)x0<<32);y0=t1;}
{int t1=X[atx(r2)];fv=__builtin_sub_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x0=t1;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x0=t2;}
{int t1=lim(a);u32 t2=r0;r0=(r0-1)&0xffffff;{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;X[tox(t2)]=t1;}
{int t1=sx(b>>32);X[tox(r0)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.r0=r0;S.r2=r2;S.r6=r6;S.m0=m0;S.m2=m2;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;r0=S.r0;r2=S.r2;r6=S.r6;m0=S.m0;m2=S.m2;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_16f0(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;u32 r0=S.r0;u32 r2=S.r2;u32 r6=S.r6;u32 m0=S.m0;u32 m2=S.m2;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r6;int t4=Y[aty(t3)];r0=(r0+1)&0xffffff;r6=(r6+1)&0xffffff;x1=t2;y0=t4;}
{b=(i64)(9618)<<32;}
{fv=__builtin_add_overflow(b,((i64)y0*128<<9),&b);fz=fe=b;}
{int t1=X[atx(r0)];a=(i64)(t1)<<32;}
{int t1=sx(b>>32);{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;r2=(t1)&0xffffff;}
if((fe>>55)!=(fe>>63)){i64 z=fz,e=fe;int v=fv,c=fc;set1(a,~(int)(a>>32));fz=sx(a>>32);fv=0; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;{u32 s=(b>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;x1=t2;}
{int t1=sx(a>>32);u32 t2=r0;r0=(r0-1)&0xffffff;{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;X[tox(t2)]=t1;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2+1)&0xffffff;x0=t2;}
{int t1=sx(b>>8);b=((i64)x0<<32);y0=t1;}
{int t1=X[atx(r2)];fv=__builtin_sub_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x0=t1;}
{fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;}
{{u64 q=((i64)x1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{int t1=sx(b>>32);X[tox(r0)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.r0=r0;S.r2=r2;S.r6=r6;S.m0=m0;S.m2=m2;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;r0=S.r0;r2=S.r2;r6=S.r6;m0=S.m0;m2=S.m2;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_1700(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;u32 r0=S.r0;u32 r2=S.r2;u32 r6=S.r6;u32 m0=S.m0;u32 m2=S.m2;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r6;int t4=Y[aty(t3)];r0=(r0+1)&0xffffff;r6=(r6+1)&0xffffff;a=0;fz=fe=0;fv=0;x0=t2;y0=t4;}
{b=(i64)(9618)<<32;}
{fv=__builtin_add_overflow(b,((i64)y0*128<<9),&b);fz=fe=b;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;x0=t2;}
{int t1=sx(b>>32);{u32 s=(b>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;r2=(t1)&0xffffff;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
if(fz>=0){i64 z=fz,e=fe;int v=fv,c=fc;fv=__builtin_sub_overflow(a,((i64)x0*x0<<9),&a);fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;fv=__builtin_add_overflow(a,((i64)x0*x0<<9),&a);fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2+1)&0xffffff;{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;x1=t2;}
{{i64 s=a;int n=2;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{int t1=sx(b>>8);b=((i64)x1<<32);y0=t1;}
{int t1=X[atx(r2)];fv=__builtin_sub_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;x1=t1;}
{int t1=lim(a);u32 t2=r0;r0=(r0-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;X[tox(t2)]=t1;}
{{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{int t1=sx(b>>32);X[tox(r0)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.r0=r0;S.r2=r2;S.r6=r6;S.n0=n0;S.m0=m0;S.m2=m2;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;r0=S.r0;r2=S.r2;r6=S.r6;n0=S.n0;m0=S.m0;m2=S.m2;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_1711(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;u32 r0=S.r0;u32 r2=S.r2;u32 r6=S.r6;u32 n0=S.n0;u32 m0=S.m0;u32 m2=S.m2;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r6;int t4=Y[aty(t3)];r0=(r0+1)&0xffffff;r6=(r6+1)&0xffffff;a=0;fz=fe=0;fv=0;x0=t2;y0=t4;}
{b=(i64)(9618)<<32;}
{fv=__builtin_add_overflow(b,((i64)y0*128<<9),&b);fz=fe=b;}
{{u64 q=((i64)9491<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz==0||(fz<0)!=fv))goto L1725;
{int t1=sx(b>>32);{u32 s=(b>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;r2=(t1)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+n0)&0xffffff;{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;a=(i64)(t2)<<32;}
{int t1=X[0x11];x1=t1;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2+1)&0xffffff;x0=t2;}
{int t1=sx(b>>8);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;y0=t1;}
{int t1=X[atx(r2)];fv=__builtin_sub_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t1;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0-n0)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;b=(i64)(t2)<<32;}
if((fe>>55)!=(fe>>63)){b=((i64)x1<<32);}
{int t1=sx(a>>32);u32 t2=r0;r0=(r0+1)&0xffffff;set1(a,(int)(a>>32)^(x1));fz=sx(a>>32);fv=0;X[tox(t2)]=t1;}
{int t1=sx(b>>32);u32 t2=r0;r0=(r0+1)&0xffffff;{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;X[tox(t2)]=t1;}
{int t1=sx(b>>32);u32 t2=r0;r0=(r0+1)&0xffffff;{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;X[tox(t2)]=t1;}
{int t1=sx(a>>32);X[0x11]=t1;}
SPILL;return;
L1725:;{u32 t1=r0;{u32&r=t1;r=(r+n0)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x1)&0xffffff;}X[tox(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.r0=r0;S.r2=r2;S.r6=r6;S.n0=n0;S.m0=m0;S.m2=m2;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;r0=S.r0;r2=S.r2;r6=S.r6;n0=S.n0;m0=S.m0;m2=S.m2;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_1728(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;u32 r0=S.r0;u32 r2=S.r2;u32 r6=S.r6;u32 n0=S.n0;u32 m0=S.m0;u32 m2=S.m2;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r6;int t4=Y[aty(t3)];r0=(r0+1)&0xffffff;r6=(r6+1)&0xffffff;a=0;fz=fe=0;fv=0;x0=t2;y0=t4;}
{b=(i64)(9618)<<32;}
{fv=__builtin_add_overflow(b,((i64)y0*128<<9),&b);fz=fe=b;}
{int t1=sx(b>>32);{u32 s=(b>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;r2=(t1)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+n0)&0xffffff;{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;a=(i64)(t2)<<32;}
{int t1=X[0x11];y0=t1;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2+1)&0xffffff;x0=t2;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0-n0)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t2)<<32;}
if((fe>>55)!=(fe>>63)){b=((i64)y0<<32);}
{int t1=sx(a>>32);u32 t2=r0;r0=(r0+n0)&0xffffff;set1(a,(int)(a>>32)^(y0));fz=sx(a>>32);fv=0;X[tox(t2)]=t1;}
{int t1=lim(b);u32 t2=r0;int t3=lim(b);r0=(r0+1)&0xffffff;{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;X[tox(t2)]=t1;y0=t3;}
{int t1=X[atx(r0)];b=((i64)y0*x0<<9);fv=0;fz=fe=b;x1=t1;}
{int t1=sx(a>>32);fv=__builtin_sub_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;X[0x11]=t1;}
{{u64 q=((i64)x1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{int t1=lim(b);u32 t2=r0;r0=(r0-n0)&0xffffff;X[tox(t2)]=t1;}
{int t1=lim(b);X[tox(r0)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.y0=y0;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r6=r6;S.r7=r7;S.n0=n0;S.n3=n3;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m6=m6;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;y0=S.y0;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r6=S.r6;r7=S.r7;n0=S.n0;n3=S.n3;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m6=S.m6;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_173a(State& S){
i64 a=S.a;i64 b=S.b;int y0=S.y0;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r6=S.r6;u32 r7=S.r7;u32 n0=S.n0;u32 n3=S.n3;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m6=S.m6;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{int t1=X[atx(r0)];b=0;fz=fe=0;fv=0;a=(i64)(t1)<<32;}
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
if(fz>=0)goto L1750;
{u32 t1=r0;{u32&r=t1;r=(r+0x7)&0xffffff;}r2=((int)t1)&0xffffff;}
{u32 t1=r1;{u32&r=t1;r=(r+0x7)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)64<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2-1)&0xffffff;{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r7=(t2)&0xffffff;}
if(fz!=0)goto L1748;
{int t1=lim(b);u32 t2=r0;r0=(r0-1)&0xffffff;X[tox(t2)]=t1;}
{int t1=lim(b);u32 t2=r2;r2=(r2-1)&0xffffff;set1(b,~(int)(b>>32));fz=sx(b>>32);fv=0;X[tox(t2)]=t1;}
{int t1=sx(r7);u32 t2=r0;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=lim(b);X[tox(r2)]=t1;}
SPILL;S.call(r7,0);return;
L1748:;{r3=(5832)&0xffffff;}
{int t1=sx(a>>32);b=0;fz=fe=0;fv=0;n3=(t1)&0xffffff;}
{int t1=sx(r7);u32 t2=r0;{u32&r=t2;r=(r-0x1)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r3;{u32&r=t1;r=(r+n3)&0xffffff;}int t2=Y[aty(t1)];y0=t2;}
{int t1=y0;u32 t2=r2;r2=(r2-1)&0xffffff;X[tox(t2)]=t1;}
{int t1=lim(b);X[tox(r2)]=t1;}
L1750:;{int t1=sx(a>>32);u32 t2=r0;r0=(r0+n0)&0xffffff;X[tox(t2)]=t1;}
{int t1=lim(b);u32 t2=r6;int t3=Y[aty(t2)];r6=(r6+1)&0xffffff;X[tox(r0)]=t1;b=(i64)(t3)<<32;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.y0=y0;S.r0=r0;S.r2=r2;S.r3=r3;S.r6=r6;S.r7=r7;S.n0=n0;S.n3=n3;S.m0=m0;S.m2=m2;S.m3=m3;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;y0=S.y0;r0=S.r0;r2=S.r2;r3=S.r3;r6=S.r6;r7=S.r7;n0=S.n0;n3=S.n3;m0=S.m0;m2=S.m2;m3=S.m3;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_174a(State& S){
i64 a=S.a;i64 b=S.b;int y0=S.y0;u32 r0=S.r0;u32 r2=S.r2;u32 r3=S.r3;u32 r6=S.r6;u32 r7=S.r7;u32 n0=S.n0;u32 n3=S.n3;u32 m0=S.m0;u32 m2=S.m2;u32 m3=S.m3;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{int t1=sx(a>>32);b=0;fz=fe=0;fv=0;n3=(t1)&0xffffff;}
{int t1=sx(r7);u32 t2=r0;{u32&r=t2;r=(r-0x1)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r3;{u32&r=t1;r=(r+n3)&0xffffff;}int t2=Y[aty(t1)];y0=t2;}
{int t1=y0;u32 t2=r2;r2=(r2-1)&0xffffff;X[tox(t2)]=t1;}
{int t1=lim(b);X[tox(r2)]=t1;}
{int t1=sx(a>>32);u32 t2=r0;r0=(r0+n0)&0xffffff;X[tox(t2)]=t1;}
{int t1=lim(b);u32 t2=r6;int t3=Y[aty(t2)];r6=(r6+1)&0xffffff;X[tox(r0)]=t1;b=(i64)(t3)<<32;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.r0=r0;S.r1=r1;S.r2=r2;S.r7=r7;S.m0=m0;S.m1=m1;S.m2=m2;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;r0=S.r0;r1=S.r1;r2=S.r2;r7=S.r7;m0=S.m0;m1=S.m1;m2=S.m2;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_1753(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r7=S.r7;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{int t1=X[atx(r0)];b=0;fz=fe=0;fv=0;a=(i64)(t1)<<32;}
{u32 t1=r0;{u32&r=t1;r=(r+0x7)&0xffffff;}int t2=X[atx(t1)];r7=(t2)&0xffffff;}
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{int t1=lim(a);X[tox(r0)]=t1;}
if(fz>=0){SPILL;S.call(r7,0);return;}
{u32 t1=r1;{u32&r=t1;r=(r+0x7)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{a=(i64)(5864)<<32;}
{x1=-4194304;}
{fv=__builtin_add_overflow(a,((i64)(x1&0xffffff)*(i64)(x0&0xffffff)<<9),&a);fz=fe=a;}
{int t1=sx(a>>32);r2=(t1)&0xffffff;}
{r0=(r0-1)&0xffffff;}
{int t1=Y[aty(r2)];a=(i64)(t1)<<32;}
{int t1=sx(r7);u32 t2=r0;r0=(r0+1)&0xffffff;fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a;X[tox(t2)]=t1;}
{int t1=lim(a);u32 t2=r0;{u32&r=t2;r=(r+0x6)&0xffffff;}X[tox(t2)]=t1;}
SPILL;S.call(r7,0);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.x1=x1;S.r0=r0;S.r2=r2;S.r7=r7;S.m0=m0;S.m2=m2;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;x1=S.x1;r0=S.r0;r2=S.r2;r7=S.r7;m0=S.m0;m2=S.m2;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_175a(State& S){
i64 a=S.a;int x0=S.x0;int x1=S.x1;u32 r0=S.r0;u32 r2=S.r2;u32 r7=S.r7;u32 m0=S.m0;u32 m2=S.m2;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{a=(i64)(5864)<<32;}
{x1=-4194304;}
{fv=__builtin_add_overflow(a,((i64)(x1&0xffffff)*(i64)(x0&0xffffff)<<9),&a);fz=fe=a;}
{int t1=sx(a>>32);r2=(t1)&0xffffff;}
{r0=(r0-1)&0xffffff;}
{int t1=Y[aty(r2)];a=(i64)(t1)<<32;}
{int t1=sx(r7);u32 t2=r0;r0=(r0+1)&0xffffff;fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a;X[tox(t2)]=t1;}
{int t1=lim(a);u32 t2=r0;{u32&r=t2;r=(r+0x6)&0xffffff;}X[tox(t2)]=t1;}
SPILL;S.call(r7,0);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r2=r2;S.r6=r6;S.m0=m0;S.m2=m2;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r2=S.r2;r6=S.r6;m0=S.m0;m2=S.m2;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_1764(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r2=S.r2;u32 r6=S.r6;u32 m0=S.m0;u32 m2=S.m2;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r6;int t4=Y[aty(t3)];r0=(r0+1)&0xffffff;r6=(r6+1)&0xffffff;x0=t2;y0=t4;}
{b=(i64)(9811)<<32;}
{fv=__builtin_add_overflow(b,((i64)y0*64<<9),&b);fz=fe=b;}
{int t1=sx(b>>32);{u32 s=(b>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;r2=(t1)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;x1=t2;}
{int t1=x1;u32 t2=r0;r0=(r0-1)&0xffffff;a=((i64)x1<<32);X[tox(t2)]=t1;}
{int t1=X[atx(r2)];x0=t1;}
{fv=__builtin_sub_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;}
{int t1=sx(a>>32);X[tox(r0)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r2=r2;S.r6=r6;S.m0=m0;S.m2=m2;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r2=S.r2;r6=S.r6;m0=S.m0;m2=S.m2;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_176f(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r2=S.r2;u32 r6=S.r6;u32 m0=S.m0;u32 m2=S.m2;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r6;int t4=Y[aty(t3)];r0=(r0+1)&0xffffff;r6=(r6+1)&0xffffff;a=0;fz=fe=0;fv=0;x0=t2;y0=t4;}
{b=(i64)(9811)<<32;}
{fv=__builtin_add_overflow(b,((i64)y0*64<<9),&b);fz=fe=b;}
{int t1=sx(b>>32);{u32 s=(b>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;r2=(t1)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;x1=t2;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;a=(i64)(-8388608)<<32;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2+1)&0xffffff;b=((i64)x1<<32);x0=t2;}
{int t1=lim(a);u32 t2=r0;r0=(r0-1)&0xffffff;fv=__builtin_sub_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;X[tox(t2)]=t1;}
{int t1=sx(b>>32);X[tox(r0)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r2=r2;S.r6=r6;S.m0=m0;S.m2=m2;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r2=S.r2;r6=S.r6;m0=S.m0;m2=S.m2;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_177b(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r2=S.r2;u32 r6=S.r6;u32 m0=S.m0;u32 m2=S.m2;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r6;int t4=Y[aty(t3)];r0=(r0+1)&0xffffff;r6=(r6+1)&0xffffff;x1=t2;y0=t4;}
{int t1=X[atx(r0)];a=(i64)(t1)<<32;}
{{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;b=(i64)(9811)<<32;}
{fv=__builtin_add_overflow(b,((i64)y0*64<<9),&b);fz=fe=b;}
{fv=a==INT64_MIN;a=mag(a);fz=fe=a;x0=-8388608;}
{int t1=sx(b>>32);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r2=(t1)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;b=(i64)(t2)<<32;}
{int t1=X[atx(r2)];x0=t1;}
{int t1=lim(a);u32 t2=r0;r0=(r0-1)&0xffffff;fv=__builtin_sub_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;X[tox(t2)]=t1;}
{int t1=sx(b>>32);X[tox(r0)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r2=r2;S.r6=r6;S.m0=m0;S.m2=m2;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r2=S.r2;r6=S.r6;m0=S.m0;m2=S.m2;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_1787(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r2=S.r2;u32 r6=S.r6;u32 m0=S.m0;u32 m2=S.m2;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r6;int t4=Y[aty(t3)];r0=(r0+1)&0xffffff;r6=(r6+1)&0xffffff;a=0;fz=fe=0;fv=0;x0=t2;y0=t4;}
{b=(i64)(9811)<<32;}
{fv=__builtin_add_overflow(b,((i64)y0*64<<9),&b);fz=fe=b;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;x0=t2;}
{int t1=sx(b>>32);{u32 s=(b>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;r2=(t1)&0xffffff;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
if(fz>=0){i64 z=fz,e=fe;int v=fv,c=fc;fv=__builtin_sub_overflow(a,((i64)x0*x0<<9),&a);fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;fv=__builtin_add_overflow(a,((i64)x0*x0<<9),&a);fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
{{i64 s=a;int n=2;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2+1)&0xffffff;b=((i64)x0<<32);x1=t2;}
{int t1=lim(a);u32 t2=r0;r0=(r0-1)&0xffffff;fv=__builtin_sub_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;X[tox(t2)]=t1;}
{int t1=sx(b>>32);X[tox(r0)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r2=r2;S.r6=r6;S.n0=n0;S.m0=m0;S.m2=m2;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r2=S.r2;r6=S.r6;n0=S.n0;m0=S.m0;m2=S.m2;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_1795(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r2=S.r2;u32 r6=S.r6;u32 n0=S.n0;u32 m0=S.m0;u32 m2=S.m2;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
goto L1795;
L1725:;{u32 t1=r0;{u32&r=t1;r=(r+n0)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x1)&0xffffff;}X[tox(t2)]=t1;}
SPILL;return;
L1795:;{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r6;int t4=Y[aty(t3)];r0=(r0+1)&0xffffff;r6=(r6+1)&0xffffff;a=0;fz=fe=0;fv=0;x0=t2;y0=t4;}
{b=(i64)(9811)<<32;}
{fv=__builtin_add_overflow(b,((i64)y0*64<<9),&b);fz=fe=b;}
{{u64 q=((i64)9748<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz==0||(fz<0)!=fv))goto L1725;
{int t1=sx(b>>32);{u32 s=(b>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;r2=(t1)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+n0)&0xffffff;{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;a=(i64)(t2)<<32;}
{int t1=X[0x11];x1=t1;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2+1)&0xffffff;x0=t2;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0-n0)&0xffffff;fv=__builtin_sub_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;b=(i64)(t2)<<32;}
if((fe>>55)!=(fe>>63)){b=((i64)x1<<32);}
{int t1=sx(a>>32);u32 t2=r0;r0=(r0+1)&0xffffff;set1(a,(int)(a>>32)^(x1));fz=sx(a>>32);fv=0;X[tox(t2)]=t1;}
{int t1=sx(b>>32);u32 t2=r0;r0=(r0+1)&0xffffff;{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;X[tox(t2)]=t1;}
{int t1=sx(b>>32);u32 t2=r0;r0=(r0+1)&0xffffff;{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;X[tox(t2)]=t1;}
{int t1=sx(a>>32);X[0x11]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r2=r2;S.r6=r6;S.n0=n0;S.m0=m0;S.m2=m2;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r2=S.r2;r6=S.r6;n0=S.n0;m0=S.m0;m2=S.m2;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_17a7(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r2=S.r2;u32 r6=S.r6;u32 n0=S.n0;u32 m0=S.m0;u32 m2=S.m2;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r6;int t4=Y[aty(t3)];r0=(r0+1)&0xffffff;r6=(r6+1)&0xffffff;a=0;fz=fe=0;fv=0;x0=t2;y0=t4;}
{b=(i64)(9811)<<32;}
{fv=__builtin_add_overflow(b,((i64)y0*128<<9),&b);fz=fe=b;}
{int t1=sx(b>>32);{u32 s=(b>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;r2=(t1)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+n0)&0xffffff;{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;a=(i64)(t2)<<32;}
{int t1=X[0x11];y0=t1;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2+1)&0xffffff;x0=t2;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0-n0)&0xffffff;fv=__builtin_sub_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;b=(i64)(t2)<<32;}
if((fe>>55)!=(fe>>63)){b=((i64)y0<<32);}
{int t1=sx(a>>32);u32 t2=r0;r0=(r0+n0)&0xffffff;{u64 q=((i64)y0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;X[tox(t2)]=t1;}
{int t1=lim(b);u32 t2=r0;int t3=lim(b);r0=(r0+1)&0xffffff;{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;X[tox(t2)]=t1;y0=t3;}
{int t1=X[atx(r0)];b=((i64)y0*x0<<9);fv=0;fz=fe=b;x1=t1;}
{int t1=sx(a>>32);fv=__builtin_sub_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;X[0x11]=t1;}
{{i64 s=b;int n=3;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{u64 q=((i64)x1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{int t1=lim(b);u32 t2=r0;r0=(r0-n0)&0xffffff;X[tox(t2)]=t1;}
{int t1=lim(b);X[tox(r0)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r2=r2;S.n0=n0;S.m0=m0;S.m2=m2;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r2=S.r2;n0=S.n0;m0=S.m0;m2=S.m2;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_17ac(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r2=S.r2;u32 n0=S.n0;u32 m0=S.m0;u32 m2=S.m2;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+n0)&0xffffff;{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;a=(i64)(t2)<<32;}
{int t1=X[0x11];y0=t1;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2+1)&0xffffff;x0=t2;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0-n0)&0xffffff;fv=__builtin_sub_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;b=(i64)(t2)<<32;}
if((fe>>55)!=(fe>>63)){b=((i64)y0<<32);}
{int t1=sx(a>>32);u32 t2=r0;r0=(r0+n0)&0xffffff;{u64 q=((i64)y0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;X[tox(t2)]=t1;}
{int t1=lim(b);u32 t2=r0;int t3=lim(b);r0=(r0+1)&0xffffff;{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;X[tox(t2)]=t1;y0=t3;}
{int t1=X[atx(r0)];b=((i64)y0*x0<<9);fv=0;fz=fe=b;x1=t1;}
{int t1=sx(a>>32);fv=__builtin_sub_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;X[0x11]=t1;}
{{i64 s=b;int n=3;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{u64 q=((i64)x1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{int t1=lim(b);u32 t2=r0;r0=(r0-n0)&0xffffff;X[tox(t2)]=t1;}
{int t1=lim(b);X[tox(r0)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.n0=n0;S.n2=n2;S.n4=n4;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;n0=S.n0;n2=S.n2;n4=S.n4;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_17ba(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 n0=S.n0;u32 n2=S.n2;u32 n4=S.n4;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc17c2=0;int lc17e4=0;
{r4=(7717)&0xffffff;}
{r1=(1344)&0xffffff;}
{m1=(63)&0xffffff;}
{int t1=X[0x11];a=(i64)(t1)<<32;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+1)&0xffffff;b=(i64)(t2)<<32;}
{int t1=sx(r0);r2=(t1)&0xffffff;}
lc17c2=383;if(!lc17c2)goto L17d3;
L17c4:;{{i64 s=b;int n=8;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{int t1=(int)(b>>56);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;x0=t1;}
{{i64 s=b;int n=8;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{int t1=sx(a>>32);set1(a,(int)(a>>32)^(x1));fz=sx(a>>32);fv=0;y0=t1;}
{int t1=(int)(b>>56);x1=t1;}
{{i64 s=b;int n=8;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{int t1=(int)(b>>56);b=((i64)x0<<32);y1=t1;}
{fv=__builtin_sub_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;}
{u32 t1=r1;int t2=X[atx(t1)];r1=modu(r1,sx(1),0x3f);fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;b=rnd(b,0);fz=fe=b;x1=t2;}
{set1(b,(int)(b>>32)&(127));fz=sx(b>>32);fv=0;}
{{i64 s=a;int n=2;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{int v=sx(a>>32);fc=v>>10&1;}
{int t1=S.pread(0xffff84);x0=t1;}
{int t1=lim(b);u32 t2=r0;u32 t3=r4;int t4=Y[aty(t3)];r0=(r0+1)&0xffffff;r4=(r4+1)&0xffffff;set1(a,(int)(a>>32)^(x0));fz=sx(a>>32);fv=0;X[tox(t2)]=t1;b=(i64)(t4)<<32;} E17c2:if(--lc17c2>0)goto L17c4;
L17d3:;{b=0;fz=fe=0;fv=0;set1(a,1);}
{int t1=sx(a>>32);X[tox(r2)]=t1;}
{int t1=lim(b);u32 t2=r2;{u32&r=t2;r=(r+0xf)&0xffffff;}X[tox(t2)]=t1;}
{int t1=lim(b);u32 t2=r2;{u32&r=t2;r=(r+0x1f)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r2;{u32&r=t1;r=(r+0x8a)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{set1(a,(int)(a>>32)&(1));fz=sx(a>>32);fv=0;}
{int t1=sx(a>>32);u32 t2=r2;{u32&r=t2;r=(r+0x8a)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r2;{u32&r=t1;r=(r+0x8b)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{set1(a,(int)(a>>32)&(7));fz=sx(a>>32);fv=0;}
{n2=(196)&0xffffff;}
{int t1=sx(a>>32);u32 t2=r2;{u32&r=t2;r=(r+0x8b)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r2;{u32&r=t1;r=(r+n2)&0xffffff;}r4=((int)t1)&0xffffff;}
{n4=(12)&0xffffff;}
lc17e4=4;if(!lc17e4)goto L17e9;
L17e6:;{int t1=X[atx(r4)];a=(i64)(t1)<<32;}
{set1(a,(int)(a>>32)&(35));fz=sx(a>>32);fv=0;}
{int t1=sx(a>>32);u32 t2=r4;r4=(r4+n4)&0xffffff;X[tox(t2)]=t1;} E17e4:if(--lc17e4>0)goto L17e6;
L17e9:;{u32 t1=r2;{u32&r=t1;r=(r+0x3a)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{set1(a,(int)(a>>32)&(17));fz=sx(a>>32);fv=0;}
{int t1=sx(a>>32);u32 t2=r2;{u32&r=t2;r=(r+0x3a)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r2;{u32&r=t1;r=(r+0x1)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{SPILL;f_1846_15(S);FILL;}
{int t1=sx(b>>32);u32 t2=r2;{u32&r=t2;r=(r+0x1)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r2;{u32&r=t1;r=(r+0x11)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{SPILL;f_1846_15(S);FILL;}
{int t1=sx(b>>32);u32 t2=r2;{u32&r=t2;r=(r+0x11)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r2;{u32&r=t1;r=(r+0x21)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{SPILL;f_1846_15(S);FILL;}
{int t1=sx(b>>32);u32 t2=r2;{u32&r=t2;r=(r+0x21)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r2;{u32&r=t1;r=(r+0x2)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{SPILL;f_1838_15(S);FILL;}
{int t1=sx(b>>32);u32 t2=r2;{u32&r=t2;r=(r+0x2)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r2;{u32&r=t1;r=(r+0x12)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{SPILL;f_1838_15(S);FILL;}
{int t1=sx(b>>32);u32 t2=r2;{u32&r=t2;r=(r+0x12)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r2;{u32&r=t1;r=(r+0x22)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{SPILL;f_1838_15(S);FILL;}
{int t1=sx(b>>32);u32 t2=r2;{u32&r=t2;r=(r+0x22)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r2;{u32&r=t1;r=(r+0x5)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{SPILL;f_184d(S);FILL;}
{int t1=sx(b>>32);u32 t2=r2;{u32&r=t2;r=(r+0x5)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r2;{u32&r=t1;r=(r+0x15)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{SPILL;f_184d(S);FILL;}
{int t1=sx(b>>32);u32 t2=r2;{u32&r=t2;r=(r+0x15)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r2;{u32&r=t1;r=(r+0x25)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{SPILL;f_184d(S);FILL;}
{int t1=sx(b>>32);u32 t2=r2;{u32&r=t2;r=(r+0x25)&0xffffff;}X[tox(t2)]=t1;}
{bool c=(X[0x11]>>1&1)==0;if(c)goto L180c;}
{u32 t1=r2;{u32&r=t1;r=(r+0x8)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{set1(b,(int)(b>>32)&(3));fz=sx(b>>32);fv=0;}
{int t1=lim(b);u32 t2=r2;{u32&r=t2;r=(r+0x8)&0xffffff;}X[tox(t2)]=t1;}
L180c:;{bool c=(X[0x11]>>2&1)==0;if(c)goto L1811;}
{u32 t1=r2;{u32&r=t1;r=(r+0x18)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{set1(b,(int)(b>>32)&(3));fz=sx(b>>32);fv=0;}
{int t1=lim(b);u32 t2=r2;{u32&r=t2;r=(r+0x18)&0xffffff;}X[tox(t2)]=t1;}
L1811:;{int t1=X[0x11];b=0;fz=fe=0;fv=0;a=(i64)(t1)<<32;}
{set1(a,(int)(a>>32)&(28));fz=sx(a>>32);fv=0;}
if(fz==0)goto L1816;
{int t1=lim(b);u32 t2=r2;{u32&r=t2;r=(r+0x43)&0xffffff;}X[tox(t2)]=t1;}
L1816:;{n0=(363)&0xffffff;}
{u32 t1=r2;{u32&r=t1;r=(r+0x7a)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{u32 t1=r2;{u32&r=t1;r=(r+0x79)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{int v=sx(a>>32);fc=v>>6&1;set1(a,sx(v|0x40));}
{int v=sx(b>>32);fc=v>>6&1;set1(b,sx(v|0x40));}
{int t1=sx(r2);r0=(t1)&0xffffff;}
{int t1=sx(b>>32);u32 t2=r2;{u32&r=t2;r=(r+0x79)&0xffffff;}X[tox(t2)]=t1;}
{b=(i64)(5398894)<<32;}
{int t1=sx(a>>32);u32 t2=r2;{u32&r=t2;r=(r+0x7a)&0xffffff;}X[tox(t2)]=t1;}
{r0=(r0+n0)&0xffffff;}
{SPILL;f_1831_15(S);FILL;}
{b=(i64)(6582125)<<32;}
{SPILL;f_1831_15(S);FILL;}
{a=0;fz=fe=0;fv=0;set1(b,32);}
for(int q=10;q>0;q--){{int t1=sx(b>>32);u32 t2=r0;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;}}
for(int q=4;q>0;q--){{int t1=lim(a);u32 t2=r0;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;}}
{int t1=sx(m6);m1=(t1)&0xffffff;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.b=b;S.r0=r0;S.m0=m0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL b=S.b;r0=S.r0;m0=S.m0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_1831_15(State& S){
i64 b=S.b;u32 r0=S.r0;u32 m0=S.m0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{{i64 s=b;int n=8;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{int t1=(int)(b>>56);u32 t2=r0;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;}
{{i64 s=b;int n=8;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{int t1=(int)(b>>56);u32 t2=r0;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;}
{{i64 s=b;int n=8;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{int t1=(int)(b>>56);u32 t2=r0;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.r0=r0;S.n0=n0;S.m0=m0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;r0=S.r0;n0=S.n0;m0=S.m0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_1838_15(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;u32 r0=S.r0;u32 n0=S.n0;u32 m0=S.m0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{int t1=S.pread(0xffff84);b=0;fz=fe=0;fv=0;x0=t1;}
{a=((i64)x0*x0<<9);fv=0;fz=fe=a;r0=(9875)&0xffffff;}
{{u32 s=(a>>32)&0xffffff;int n=19;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;}
{{u64 q=((i64)12<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz!=0&&(fz<0)==fv)){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int v=S.pread(0xffff84);fc=v>>0&1;}
{int t1=sx(a>>32);n0=(t1)&0xffffff;}
{set1(b,64);}
{u32 t1=r0;{u32&r=t1;r=(r+n0)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
if(!fc){i64 z=fz,e=fe;int v=fv,c=fc;fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
{{u64 q=a;b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.r0=r0;S.n0=n0;S.m0=m0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;r0=S.r0;n0=S.n0;m0=S.m0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_1846_15(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;u32 r0=S.r0;u32 n0=S.n0;u32 m0=S.m0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
goto L1846;
L183e:;if((fz!=0&&(fz<0)==fv)){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int v=S.pread(0xffff84);fc=v>>0&1;}
{int t1=sx(a>>32);n0=(t1)&0xffffff;}
{set1(b,64);}
{u32 t1=r0;{u32&r=t1;r=(r+n0)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
if(!fc){i64 z=fz,e=fe;int v=fv,c=fc;fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
{{u64 q=a;b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
SPILL;return;
L1846:;{int t1=S.pread(0xffff84);b=0;fz=fe=0;fv=0;x0=t1;}
{a=((i64)x0*x0<<9);fv=0;fz=fe=a;r0=(9875)&0xffffff;}
{{u32 s=(a>>32)&0xffffff;int n=20;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;}
{{u64 q=((i64)4<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
goto L183e;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_184d(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{int t1=S.pread(0xffff84);a=b;x0=t1;}
{set1(a,(int)(a>>32)&(x0));fz=sx(a>>32);fv=0;x0=96;}
if(fz!=0){b=((i64)x0<<32);}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x1=x1;S.r1=r1;S.r2=r2;S.m1=m1;S.m2=m2;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x1=S.x1;r1=S.r1;r2=S.r2;m1=S.m1;m2=S.m2;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_187a(State& S){
i64 a=S.a;i64 b=S.b;int x1=S.x1;u32 r1=S.r1;u32 r2=S.r2;u32 m1=S.m1;u32 m2=S.m2;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc18ef=0;
goto L187a;
L1879:;SPILL;return;
L187a:;{int t1=X[0x2a1a];r1=(t1)&0xffffff;}
{int v=X[0x6];fc=v>>10&1;X[0x6]=sx(v&~0x400);}
{SPILL;S.call(r1,0);FILL;}
{int t1=X[0x2a15];x1=t1;}
{int t1=X[0x2a14];set1(a,t1);}
{int t1=x1;set1(a,(int)(a>>32)^(x1));fz=sx(a>>32);fv=0;r2=(t1)&0xffffff;}
if(fz!=0)goto L1885;
SPILL;return;
L1885:;{bool c=(X[0x6]>>10&1)==0;if(c)goto L1889;}
{bool c=(X[atx(r2)]>>12&1);if(c)goto L1879;}
L1889:;
{bool c=(S.pread(0xffff8b)>>12&1)==0;if(c)goto L1889;}
{m2=(33023)&0xffffff;}
{int v=X[0x6];fc=v>>13&1;X[0x6]=sx(v|0x2000);}
;
{u32 t1=r2;int t2=X[atx(t1)];r2=wrap(r2,1,0xff);set1(a,t2);}
{bool c=(sx(a>>32)>>10&1)==0;if(c)goto L18a5;}
{int v=S.pread(0xffffbd);fc=v>>8&1;}
{int v=S.pread(0xffffbd);fc=v>>10&1;}
{int v=S.pread(0xffffbd);fc=v>>9&1;}
;
;
;
{int v=S.pread(0xffffbd);fc=v>>9&1;}
{int t1=sx(a>>32);X[0x2b]=t1;}


{int v=S.pread(0xffffbd);fc=v>>9&1;}
for(int q=10;q>0;q--){}
goto L18c3;
L18a5:;{int v=S.pread(0xffffbd);fc=v>>8&1;}
{int v=S.pread(0xffffbd);fc=v>>10&1;}
{int v=S.pread(0xffffbd);fc=v>>9&1;}
;
;
{int t1=sx(a>>32);}
{int v=S.pread(0xffffbd);fc=v>>9&1;}
{int t1=sx(a>>32);X[0x2b]=t1;}

{int v=S.pread(0xffffbd);fc=v>>9&1;}
for(int q=2;q>0;q--){}
{bool c=(sx(a>>32)>>9&1)==0;if(c)goto L18bd;}
;
{int v=S.pread(0xffffbd);fc=v>>9&1;}


{int v=S.pread(0xffffbd);fc=v>>9&1;}
for(int q=2;q>0;q--){}
L18bd:;{int v=S.pread(0xffffbd);fc=v>>10&1;}
{int v=S.pread(0xffffbd);fc=v>>11&1;}
{int v=S.pread(0xffffbd);fc=v>>9&1;}
{{u32 s=(a>>32)&0xffffff;int n=16;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;}
{int t1=sx(a>>32);}
{int v=S.pread(0xffffbd);fc=v>>9&1;}
L18c3:;{u32 t1=r2;int t2=X[atx(t1)];r2=wrap(r2,1,0xff);set1(a,t2);}
{int t1=sx(a>>32);X[0x2a18]=t1;}
{int v=S.pread(0xffffbd);fc=v>>10&1;}
{int v=S.pread(0xffffbd);fc=v>>11&1;}
{int v=S.pread(0xffffbd);fc=v>>9&1;}
{int t1=sx(a>>32);}

{int v=S.pread(0xffffbd);fc=v>>9&1;}
{{u32 s=(a>>32)&0xffffff;int n=8;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;}

{int v=S.pread(0xffffbd);fc=v>>9&1;}
{int t1=sx(a>>32);}


{int v=S.pread(0xffffbd);fc=v>>9&1;}
{{u32 s=(a>>32)&0xffffff;int n=8;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;}
{set1(a,(int)(a>>32)&(1));fz=sx(a>>32);fv=0;}
{int v=S.pread(0xffffbd);fc=v>>9&1;}
{int t1=sx(a>>32);}
{u32 t1=r2;int t2=X[atx(t1)];r2=wrap(r2,1,0xff);set1(a,t2);}
{int v=S.pread(0xffffbd);fc=v>>9&1;}
{u32 t1=r2;int t2=X[atx(t1)];r2=wrap(r2,1,0xff);x1=t2;}
{int t1=sx(a>>32);X[0x2a16]=t1;}
{int t1=x1;X[0x2a17]=t1;}
{bool c=(X[0x2b]>>12&1)==0;if(c)goto L18e2;}
{int t1=sx(a>>32);X[0x2a1a]=t1;}
L18e2:;{int t1=sx(r2);X[0x2a15]=t1;}
{bool c=(X[0x2b]>>8&1);if(c)goto L190e;}
{set1(b,208);}
{int v=S.pread(0xffffbd);fc=v>>11&1;}
{bool c=(X[0x2b]>>10&1);if(c)goto L18ff;}
{int t1=sx(a>>32);r1=(t1)&0xffffff;}
{bool c=(X[0x2b]>>11&1)==0;if(c)goto L18ef;}
{r1=(10240)&0xffffff;}
L18ef:;lc18ef=x1&0xffffff;if(!lc18ef)goto L18fe;
L18f1:;{int v=S.pread(0xffffbd);fc=v>>9&1;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;}





{int v=S.pread(0xffffbd);fc=v>>9&1;}




 E18ef:if(--lc18ef>0)goto L18f1;
L18fe:;{set1(b,16);}
L18ff:;{int v=S.pread(0xffffbd);fc=v>>10&1;}
{int v=S.pread(0xffffbd);fc=v>>9&1;}
;
;
{int t1=sx(b>>32);}

{int v=S.pread(0xffffbd);fc=v>>9&1;}



{int v=S.pread(0xffffbd);fc=v>>9&1;}
for(int q=5;q>0;q--){}
L190e:;{set1(b,1);}
{int v=S.pread(0xffffbd);fc=v>>10&1;}
{int v=S.pread(0xffffbd);fc=v>>11&1;}
{r2=wrap(r2,-1,0xff);}
{r2=wrap(r2,-1,0xff);}
{r2=wrap(r2,-1,0xff);}
{r2=wrap(r2,-1,0xff);}
{int t1=sx(b>>32);X[0x2c]=t1;}
for(int q=25;q>0;q--){}
{int t1=sx(m1);m2=(t1)&0xffffff;}
{int v=X[0x6];fc=v>>13&1;X[0x6]=sx(v&~0x2000);}
{bool c=(S.pread(0xffff8b)>>12&1);if(c)goto L1885;}
;
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x1=x1;S.r1=r1;S.r2=r2;S.m1=m1;S.m2=m2;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x1=S.x1;r1=S.r1;r2=S.r2;m1=S.m1;m2=S.m2;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_1885(State& S){
i64 a=S.a;i64 b=S.b;int x1=S.x1;u32 r1=S.r1;u32 r2=S.r2;u32 m1=S.m1;u32 m2=S.m2;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc18ef=0;
goto L1885;
L1879:;SPILL;return;
L1885:;{bool c=(X[0x6]>>10&1)==0;if(c)goto L1889;}
{bool c=(X[atx(r2)]>>12&1);if(c)goto L1879;}
L1889:;
{bool c=(S.pread(0xffff8b)>>12&1)==0;if(c)goto L1889;}
{m2=(33023)&0xffffff;}
{int v=X[0x6];fc=v>>13&1;X[0x6]=sx(v|0x2000);}
;
{u32 t1=r2;int t2=X[atx(t1)];r2=wrap(r2,1,0xff);set1(a,t2);}
{bool c=(sx(a>>32)>>10&1)==0;if(c)goto L18a5;}
{int v=S.pread(0xffffbd);fc=v>>8&1;}
{int v=S.pread(0xffffbd);fc=v>>10&1;}
{int v=S.pread(0xffffbd);fc=v>>9&1;}
;
;
;
{int v=S.pread(0xffffbd);fc=v>>9&1;}
{int t1=sx(a>>32);X[0x2b]=t1;}


{int v=S.pread(0xffffbd);fc=v>>9&1;}
for(int q=10;q>0;q--){}
goto L18c3;
L18a5:;{int v=S.pread(0xffffbd);fc=v>>8&1;}
{int v=S.pread(0xffffbd);fc=v>>10&1;}
{int v=S.pread(0xffffbd);fc=v>>9&1;}
;
;
{int t1=sx(a>>32);}
{int v=S.pread(0xffffbd);fc=v>>9&1;}
{int t1=sx(a>>32);X[0x2b]=t1;}

{int v=S.pread(0xffffbd);fc=v>>9&1;}
for(int q=2;q>0;q--){}
{bool c=(sx(a>>32)>>9&1)==0;if(c)goto L18bd;}
;
{int v=S.pread(0xffffbd);fc=v>>9&1;}


{int v=S.pread(0xffffbd);fc=v>>9&1;}
for(int q=2;q>0;q--){}
L18bd:;{int v=S.pread(0xffffbd);fc=v>>10&1;}
{int v=S.pread(0xffffbd);fc=v>>11&1;}
{int v=S.pread(0xffffbd);fc=v>>9&1;}
{{u32 s=(a>>32)&0xffffff;int n=16;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;}
{int t1=sx(a>>32);}
{int v=S.pread(0xffffbd);fc=v>>9&1;}
L18c3:;{u32 t1=r2;int t2=X[atx(t1)];r2=wrap(r2,1,0xff);set1(a,t2);}
{int t1=sx(a>>32);X[0x2a18]=t1;}
{int v=S.pread(0xffffbd);fc=v>>10&1;}
{int v=S.pread(0xffffbd);fc=v>>11&1;}
{int v=S.pread(0xffffbd);fc=v>>9&1;}
{int t1=sx(a>>32);}

{int v=S.pread(0xffffbd);fc=v>>9&1;}
{{u32 s=(a>>32)&0xffffff;int n=8;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;}

{int v=S.pread(0xffffbd);fc=v>>9&1;}
{int t1=sx(a>>32);}


{int v=S.pread(0xffffbd);fc=v>>9&1;}
{{u32 s=(a>>32)&0xffffff;int n=8;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;}
{set1(a,(int)(a>>32)&(1));fz=sx(a>>32);fv=0;}
{int v=S.pread(0xffffbd);fc=v>>9&1;}
{int t1=sx(a>>32);}
{u32 t1=r2;int t2=X[atx(t1)];r2=wrap(r2,1,0xff);set1(a,t2);}
{int v=S.pread(0xffffbd);fc=v>>9&1;}
{u32 t1=r2;int t2=X[atx(t1)];r2=wrap(r2,1,0xff);x1=t2;}
{int t1=sx(a>>32);X[0x2a16]=t1;}
{int t1=x1;X[0x2a17]=t1;}
{bool c=(X[0x2b]>>12&1)==0;if(c)goto L18e2;}
{int t1=sx(a>>32);X[0x2a1a]=t1;}
L18e2:;{int t1=sx(r2);X[0x2a15]=t1;}
{bool c=(X[0x2b]>>8&1);if(c)goto L190e;}
{set1(b,208);}
{int v=S.pread(0xffffbd);fc=v>>11&1;}
{bool c=(X[0x2b]>>10&1);if(c)goto L18ff;}
{int t1=sx(a>>32);r1=(t1)&0xffffff;}
{bool c=(X[0x2b]>>11&1)==0;if(c)goto L18ef;}
{r1=(10240)&0xffffff;}
L18ef:;lc18ef=x1&0xffffff;if(!lc18ef)goto L18fe;
L18f1:;{int v=S.pread(0xffffbd);fc=v>>9&1;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;}





{int v=S.pread(0xffffbd);fc=v>>9&1;}




 E18ef:if(--lc18ef>0)goto L18f1;
L18fe:;{set1(b,16);}
L18ff:;{int v=S.pread(0xffffbd);fc=v>>10&1;}
{int v=S.pread(0xffffbd);fc=v>>9&1;}
;
;
{int t1=sx(b>>32);}

{int v=S.pread(0xffffbd);fc=v>>9&1;}



{int v=S.pread(0xffffbd);fc=v>>9&1;}
for(int q=5;q>0;q--){}
L190e:;{set1(b,1);}
{int v=S.pread(0xffffbd);fc=v>>10&1;}
{int v=S.pread(0xffffbd);fc=v>>11&1;}
{r2=wrap(r2,-1,0xff);}
{r2=wrap(r2,-1,0xff);}
{r2=wrap(r2,-1,0xff);}
{r2=wrap(r2,-1,0xff);}
{int t1=sx(b>>32);X[0x2c]=t1;}
for(int q=25;q>0;q--){}
{int t1=sx(m1);m2=(t1)&0xffffff;}
{int v=X[0x6];fc=v>>13&1;X[0x6]=sx(v&~0x2000);}
{bool c=(S.pread(0xffff8b)>>12&1);if(c)goto L1885;}
;
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x1=x1;S.r1=r1;S.r2=r2;S.m1=m1;S.m2=m2;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x1=S.x1;r1=S.r1;r2=S.r2;m1=S.m1;m2=S.m2;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_1900(State& S){
i64 a=S.a;i64 b=S.b;int x1=S.x1;u32 r1=S.r1;u32 r2=S.r2;u32 m1=S.m1;u32 m2=S.m2;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc18ef=0;
goto L1900;
L1879:;SPILL;return;
L1885:;{bool c=(X[0x6]>>10&1)==0;if(c)goto L1889;}
{bool c=(X[atx(r2)]>>12&1);if(c)goto L1879;}
L1889:;
{bool c=(S.pread(0xffff8b)>>12&1)==0;if(c)goto L1889;}
{m2=(33023)&0xffffff;}
{int v=X[0x6];fc=v>>13&1;X[0x6]=sx(v|0x2000);}
;
{u32 t1=r2;int t2=X[atx(t1)];r2=wrap(r2,1,0xff);set1(a,t2);}
{bool c=(sx(a>>32)>>10&1)==0;if(c)goto L18a5;}
{int v=S.pread(0xffffbd);fc=v>>8&1;}
{int v=S.pread(0xffffbd);fc=v>>10&1;}
{int v=S.pread(0xffffbd);fc=v>>9&1;}
;
;
;
{int v=S.pread(0xffffbd);fc=v>>9&1;}
{int t1=sx(a>>32);X[0x2b]=t1;}


{int v=S.pread(0xffffbd);fc=v>>9&1;}
for(int q=10;q>0;q--){}
goto L18c3;
L18a5:;{int v=S.pread(0xffffbd);fc=v>>8&1;}
{int v=S.pread(0xffffbd);fc=v>>10&1;}
{int v=S.pread(0xffffbd);fc=v>>9&1;}
;
;
{int t1=sx(a>>32);}
{int v=S.pread(0xffffbd);fc=v>>9&1;}
{int t1=sx(a>>32);X[0x2b]=t1;}

{int v=S.pread(0xffffbd);fc=v>>9&1;}
for(int q=2;q>0;q--){}
{bool c=(sx(a>>32)>>9&1)==0;if(c)goto L18bd;}
;
{int v=S.pread(0xffffbd);fc=v>>9&1;}


{int v=S.pread(0xffffbd);fc=v>>9&1;}
for(int q=2;q>0;q--){}
L18bd:;{int v=S.pread(0xffffbd);fc=v>>10&1;}
{int v=S.pread(0xffffbd);fc=v>>11&1;}
{int v=S.pread(0xffffbd);fc=v>>9&1;}
{{u32 s=(a>>32)&0xffffff;int n=16;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;}
{int t1=sx(a>>32);}
{int v=S.pread(0xffffbd);fc=v>>9&1;}
L18c3:;{u32 t1=r2;int t2=X[atx(t1)];r2=wrap(r2,1,0xff);set1(a,t2);}
{int t1=sx(a>>32);X[0x2a18]=t1;}
{int v=S.pread(0xffffbd);fc=v>>10&1;}
{int v=S.pread(0xffffbd);fc=v>>11&1;}
{int v=S.pread(0xffffbd);fc=v>>9&1;}
{int t1=sx(a>>32);}

{int v=S.pread(0xffffbd);fc=v>>9&1;}
{{u32 s=(a>>32)&0xffffff;int n=8;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;}

{int v=S.pread(0xffffbd);fc=v>>9&1;}
{int t1=sx(a>>32);}


{int v=S.pread(0xffffbd);fc=v>>9&1;}
{{u32 s=(a>>32)&0xffffff;int n=8;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;}
{set1(a,(int)(a>>32)&(1));fz=sx(a>>32);fv=0;}
{int v=S.pread(0xffffbd);fc=v>>9&1;}
{int t1=sx(a>>32);}
{u32 t1=r2;int t2=X[atx(t1)];r2=wrap(r2,1,0xff);set1(a,t2);}
{int v=S.pread(0xffffbd);fc=v>>9&1;}
{u32 t1=r2;int t2=X[atx(t1)];r2=wrap(r2,1,0xff);x1=t2;}
{int t1=sx(a>>32);X[0x2a16]=t1;}
{int t1=x1;X[0x2a17]=t1;}
{bool c=(X[0x2b]>>12&1)==0;if(c)goto L18e2;}
{int t1=sx(a>>32);X[0x2a1a]=t1;}
L18e2:;{int t1=sx(r2);X[0x2a15]=t1;}
{bool c=(X[0x2b]>>8&1);if(c)goto L190e;}
{set1(b,208);}
{int v=S.pread(0xffffbd);fc=v>>11&1;}
{bool c=(X[0x2b]>>10&1);if(c)goto L18ff;}
{int t1=sx(a>>32);r1=(t1)&0xffffff;}
{bool c=(X[0x2b]>>11&1)==0;if(c)goto L18ef;}
{r1=(10240)&0xffffff;}
L18ef:;lc18ef=x1&0xffffff;if(!lc18ef)goto L18fe;
L18f1:;{int v=S.pread(0xffffbd);fc=v>>9&1;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;}





{int v=S.pread(0xffffbd);fc=v>>9&1;}




 E18ef:if(--lc18ef>0)goto L18f1;
L18fe:;{set1(b,16);}
L18ff:;{int v=S.pread(0xffffbd);fc=v>>10&1;}
L1900:;{int v=S.pread(0xffffbd);fc=v>>9&1;}
;
;
{int t1=sx(b>>32);}

{int v=S.pread(0xffffbd);fc=v>>9&1;}



{int v=S.pread(0xffffbd);fc=v>>9&1;}
for(int q=5;q>0;q--){}
L190e:;{set1(b,1);}
{int v=S.pread(0xffffbd);fc=v>>10&1;}
{int v=S.pread(0xffffbd);fc=v>>11&1;}
{r2=agu(r2,-sx(1),m2);}
{r2=agu(r2,-sx(1),m2);}
{r2=agu(r2,-sx(1),m2);}
{r2=agu(r2,-sx(1),m2);}
{int t1=sx(b>>32);X[0x2c]=t1;}
for(int q=25;q>0;q--){}
{int t1=sx(m1);m2=(t1)&0xffffff;}
{int v=X[0x6];fc=v>>13&1;X[0x6]=sx(v&~0x2000);}
{bool c=(S.pread(0xffff8b)>>12&1);if(c)goto L1885;}
;
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x1=x1;S.r1=r1;S.r2=r2;S.m1=m1;S.m2=m2;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x1=S.x1;r1=S.r1;r2=S.r2;m1=S.m1;m2=S.m2;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_1a00(State& S){
i64 a=S.a;i64 b=S.b;int x1=S.x1;u32 r1=S.r1;u32 r2=S.r2;u32 m1=S.m1;u32 m2=S.m2;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;

{int t1=X[0x2a18];set1(a,t1);}
{set1(a,(int)(a>>32)&(63));fz=sx(a>>32);fv=0;}
{int t1=sx(a>>32);u32 t2=r1;r1=(r1+1)&0xffffff;Y[toy(t2)]=t1;}
goto L1a1e;
L1a1e:;;
;
;
{x1=0;}
{int t1=X[0x2a16];r1=(t1)&0xffffff;}
{int t1=x1;X[0x2c]=t1;}
goto L1a44;
L1a44:;{int v=S.pread(0xffffbd);fc=v>>8&1;}
{bool c=(X[0x2b]>>11&1)==0;if(c)goto L1a4c;}
{bool c=(X[0x2b]>>12&1)==0;if(c)goto L1a4b;}
{int v=X[0x6];fc=v>>10&1;X[0x6]=sx(v|0x400);}
goto L1a4c;
L1a4b:;{SPILL;S.call(r1,0);FILL;}
L1a4c:;{int t1=X[0x2a15];x1=t1;}
{int t1=X[0x2a14];set1(a,t1);}
{int t1=x1;set1(a,(int)(a>>32)^(x1));fz=sx(a>>32);fv=0;r2=(t1)&0xffffff;}
if(fz==0)goto L1a54;
{SPILL;f_1885(S);FILL;}
L1a54:;{int t1=X[0x2a1b];r2=(t1)&0xffffff;}
{int t1=X[0x2a1c];m2=(t1)&0xffffff;}
{int t1=X[0x2a1d];x1=t1;}
{int t1=X[0x2a1e];set1(a,t1);}
{int t1=X[0x2a22];set2(a,t1);}
{int t1=X[0x2a1f];set1(b,t1);}
{int t1=X[0x2a21];r1=(t1)&0xffffff;}
{int t1=X[0x2a20];m1=(t1)&0xffffff;}
{int v=X[0x6];fc=v>>13&1;X[0x6]=sx(v&~0x2000);}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.r0=r0;S.r1=r1;S.m0=m0;S.m1=m1;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;r0=S.r0;r1=S.r1;m0=S.m0;m1=S.m1;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_1a88(State& S){
i64 a=S.a;int x0=S.x0;u32 r0=S.r0;u32 r1=S.r1;u32 m0=S.m0;u32 m1=S.m1;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc1a8d=0;
{r0=(10240)&0xffffff;}
{r1=(9893)&0xffffff;}
{int v=X[0x6];fc=v>>10&1;X[0x6]=sx(v&~0x400);}
lc1a8d=15;if(!lc1a8d)goto L1a96;
L1a8f:;{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;a=(i64)(t2)<<32;}
{{u32 s=(a>>32)&0xffffff;int n=8;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;x0=t2;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;set1(a,(int)(a>>32)|(x0));fz=sx(a>>32);fv=0;x0=t2;}
{{u32 s=(a>>32)&0xffffff;int n=8;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;}
{set1(a,(int)(a>>32)|(x0));fz=sx(a>>32);fv=0;}
{int t1=lim(a);u32 t2=r1;r1=(r1+1)&0xffffff;X[tox(t2)]=t1;} E1a8d:if(--lc1a8d>0)goto L1a8f;
L1a96:;SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.b=b;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL b=S.b;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_1a97(State& S){
i64 b=S.b;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
;
;
;
{int t1=sx(b>>32);}
;

;
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.r2=r2;S.n2=n2;S.m2=m2;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;r2=S.r2;n2=S.n2;m2=S.m2;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_1aa4(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;u32 r2=S.r2;u32 n2=S.n2;u32 m2=S.m2;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
;
{int t1=X[0x2a15];r2=(t1)&0xffffff;}
{n2=(4)&0xffffff;}
{m2=(33023)&0xffffff;}
;
;
{r2=wrap(r2,-(int)n2,0xff);}
;
;
;
;
;
{int t1=sx(r2);X[0x2a15]=t1;}
{a=0;fz=fe=0;fv=0;b=(i64)(-1)<<32;}
{int v=S.pread(0xffff9d);fc=v>>7&1;}
{int t1=lim(a);X[0x2b]=t1;}
{int t1=X[0x2f1b];x0=t1;}
{int t1=lim(a);X[0x2d90]=t1;}
{int t1=x0;X[0x2f1a]=t1;}
{set1(a,1);}
{int t1=sx(m6);m2=(t1)&0xffffff;}
{int t1=sx(a>>32);X[0x2c]=t1;}
{SPILL;f_1a97(S);FILL;}
;
;
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.r0=r0;S.m0=m0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;r0=S.r0;m0=S.m0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_1acd(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;u32 r0=S.r0;u32 m0=S.m0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{int t1=sx(b>>32);x0=t1;}
{a=((i64)x0*83<<9);fv=0;fz=fe=a;}
{{i64 s=a;int n=23;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{{u64 q=((i64)5978<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{int t1=sx(a>>32);a=0;fz=fe=0;fv=0;r0=(t1)&0xffffff;}
{int t1=lim(a);u32 t2=r0;{u32&r=t2;r=(r+0x41)&0xffffff;}Y[toy(t2)]=t1;}
{int t1=lim(a);u32 t2=r0;{u32&r=t2;r=(r+0x42)&0xffffff;}Y[toy(t2)]=t1;}
{int t1=lim(a);u32 t2=r0;{u32&r=t2;r=(r+0x43)&0xffffff;}Y[toy(t2)]=t1;}
{int t1=lim(a);u32 t2=r0;{u32&r=t2;r=(r+0x44)&0xffffff;}Y[toy(t2)]=t1;}
{int t1=lim(a);u32 t2=r0;{u32&r=t2;r=(r+0x45)&0xffffff;}Y[toy(t2)]=t1;}
{int t1=Y[0x1ce5];a=0;fz=fe=0;fv=0;x0=t1;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x4b)&0xffffff;}Y[toy(t2)]=t1;}
{set1(a,1);}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x4c)&0xffffff;}Y[toy(t2)]=t1;}
{int t1=sx(a>>32);u32 t2=r0;{u32&r=t2;r=(r+0x4d)&0xffffff;}Y[toy(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.r0=r0;S.r1=r1;S.r4=r4;S.n4=n4;S.m0=m0;S.m1=m1;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;r0=S.r0;r1=S.r1;r4=S.r4;n4=S.n4;m0=S.m0;m1=S.m1;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_1ae8(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;u32 r0=S.r0;u32 r1=S.r1;u32 r4=S.r4;u32 n4=S.n4;u32 m0=S.m0;u32 m1=S.m1;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{u32 t1=r0;{u32&r=t1;r=(r+0x40)&0xffffff;}int t2=Y[aty(t1)];r1=(t2)&0xffffff;}
{u32 t1=r1;{u32&r=t1;r=(r+0x3)&0xffffff;}int t2=X[atx(t1)];n4=(t2)&0xffffff;}
{b=0;fz=fe=0;fv=0;x0=24;}
{fz=fe=a;fv=0;r4=(7399)&0xffffff;}
{bool c=(X[0x6]>>19&1);if(c)goto L1af6;}
{bool c=(X[0x7]>>23&1);if(c)goto L1af6;}
{int t1=lim(b);Y[0x1ce6]=t1;}
L1af6:;{u32 t1=r4;{u32&r=t1;r=(r+n4)&0xffffff;}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{int t1=Y[0x1ce6];{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;b=(i64)(t1)<<32;}
if((fz!=0&&(fz<0)==fv)){a=((i64)x0<<32);}
{int t1=lim(a);a=0;fz=fe=0;fv=0;x0=t1;}
{fz=fe=b;fv=0;}
if(fz==0)goto L1b00;
L1afd:;{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{{u64 q=b;fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)!=fv)goto L1afd;
L1b00:;{int t1=x0;{u64 q=b;fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;b=(i64)(t1)<<32;}
{{u32 s=(b>>32)&0xffffff;int n=1;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;}
{{u64 q=b;fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz!=0&&(fz<0)==fv)){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
{int t1=sx(a>>32);u32 t2=r0;{u32&r=t2;r=(r+0x48)&0xffffff;}Y[toy(t2)]=t1;}
{int t1=Y[0x1ce5];a=0;fz=fe=0;fv=0;x0=t1;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x4b)&0xffffff;}Y[toy(t2)]=t1;}
{int t1=lim(a);u32 t2=r0;{u32&r=t2;r=(r+0x45)&0xffffff;}Y[toy(t2)]=t1;}
{set1(a,1);}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x4c)&0xffffff;}Y[toy(t2)]=t1;}
{int t1=sx(a>>32);u32 t2=r0;{u32&r=t2;r=(r+0x4d)&0xffffff;}Y[toy(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.r0=r0;S.m0=m0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;r0=S.r0;m0=S.m0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_1b04(State& S){
i64 a=S.a;int x0=S.x0;u32 r0=S.r0;u32 m0=S.m0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{int t1=sx(a>>32);u32 t2=r0;{u32&r=t2;r=(r+0x48)&0xffffff;}Y[toy(t2)]=t1;}
{int t1=Y[0x1ce5];a=0;fz=fe=0;fv=0;x0=t1;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x4b)&0xffffff;}Y[toy(t2)]=t1;}
{int t1=lim(a);u32 t2=r0;{u32&r=t2;r=(r+0x45)&0xffffff;}Y[toy(t2)]=t1;}
{set1(a,1);}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x4c)&0xffffff;}Y[toy(t2)]=t1;}
{int t1=sx(a>>32);u32 t2=r0;{u32&r=t2;r=(r+0x4d)&0xffffff;}Y[toy(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.r0=r0;S.r7=r7;S.n7=n7;S.m0=m0;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;r0=S.r0;r7=S.r7;n7=S.n7;m0=S.m0;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_1b12(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;u32 r0=S.r0;u32 r7=S.r7;u32 n7=S.n7;u32 m0=S.m0;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc1b1f=0;
{int t1=sx(r0);b=0;fz=fe=0;fv=0;r7=(t1)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x44)&0xffffff;}int t2=Y[aty(t1)];x0=t2;}
{int t1=lim(b);u32 t2=r0;{u32&r=t2;r=(r+0x44)&0xffffff;}Y[toy(t2)]=t1;}
{int t1=lim(b);u32 t2=r0;{u32&r=t2;r=(r+0x43)&0xffffff;}Y[toy(t2)]=t1;}
{int t1=lim(b);u32 t2=r0;{u32&r=t2;r=(r+0x42)&0xffffff;}Y[toy(t2)]=t1;}
{fz=fe=a;fv=0;n7=(48)&0xffffff;}
if(fz!=0)goto L1b2a;
{r7=(r7+n7)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;a=(i64)(t2)<<32;}
lc1b1f=x0&0xffffff;if(!lc1b1f)goto L1b2a;
L1b21:;{x0=8323072;}
{set1(a,(int)(a>>32)&(x0));fz=sx(a>>32);fv=0;x0=-7340032;}
{u32 t1=r0;{u32&r=t1;r=(r+0x52)&0xffffff;}int t2=Y[aty(t1)];x0=t2;}
{{u32 s=(a>>32)&0xffffff;int n=8;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;}
{set1(a,(int)(a>>32)|(x0));fz=sx(a>>32);fv=0;}
{SPILL;f_1c88(S);FILL;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;a=(i64)(t2)<<32;} E1b1f:if(--lc1b1f>0)goto L1b21;
L1b2a:;SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.r0=r0;S.r1=r1;S.r2=r2;S.r7=r7;S.n7=n7;S.m0=m0;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;r0=S.r0;r1=S.r1;r2=S.r2;r7=S.r7;n7=S.n7;m0=S.m0;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_1b3f(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r7=S.r7;u32 n7=S.n7;u32 m0=S.m0;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc1b32=0;int lc1b51=0;
goto L1b3f;
L1b2b:;{u32 t1=r0;{u32&r=t1;r=(r+0x44)&0xffffff;}int t2=Y[aty(t1)];x0=t2;}
{u32 t1=r0;{u32&r=t1;r=(r+0x30)&0xffffff;}r7=((int)t1)&0xffffff;}
{int t1=Y[0x1ce5];b=0;fz=fe=0;fv=0;x1=t1;}
{set1(b,~(int)(b>>32));fz=sx(b>>32);fv=0;y0=65535;}
lc1b32=x0&0xffffff;if(!lc1b32)goto L1b3a;
L1b34:;{int t1=Y[aty(r7)];a=(i64)(t1)<<32;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;r1=(t2)&0xffffff;}
{set1(a,(int)(a>>32)&(y0));fz=sx(a>>32);fv=0;}
{int t1=sx(a>>32);a=(i64)(t1)<<32;}
{{u64 q=b;fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)!=fv){b=a;r2=r1;} E1b32:if(--lc1b32>0)goto L1b34;
L1b3a:;{int t1=sx(r2);a=(i64)(t1)<<32;}
{set1(a,(int)(a>>32)&(y0));fz=sx(a>>32);fv=0;}
{int t1=sx(a>>32);u32 t2=r0;{u32&r=t2;r=(r+0x4c)&0xffffff;}Y[toy(t2)]=t1;}
SPILL;return;
L1b3f:;{int t1=sx(r0);b=a;x0=t1;}
{{u64 q=((i64)48<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=8323072;}
{int t1=sx(a>>32);r7=(t1)&0xffffff;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;a=(i64)(t2)<<32;}
{set1(a,(int)(a>>32)&(x0));fz=sx(a>>32);fv=0;x0=-7340032;}
{u32 t1=r0;{u32&r=t1;r=(r+0x52)&0xffffff;}int t2=Y[aty(t1)];x0=t2;}
{{u32 s=(a>>32)&0xffffff;int n=8;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;}
{set1(a,(int)(a>>32)|(x0));fz=sx(a>>32);fv=0;n7=(2)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x44)&0xffffff;}int t2=Y[aty(t1)];x1=t2;}
{int t1=lim(b);b=((i64)x1<<32);x1=t1;}
{{u64 q=((i64)1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{int t1=sx(b>>32);u32 t2=r0;{u32&r=t2;r=(r+0x44)&0xffffff;}Y[toy(t2)]=t1;}
{{u64 q=((i64)x1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
if((fz==0||(fz<0)!=fv))goto L1b55;
lc1b51=sx(b>>32)&0xffffff;if(!lc1b51)goto L1b55;
L1b53:;{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7-1)&0xffffff;x0=t2;}
{int t1=x0;u32 t2=r7;r7=(r7+n7)&0xffffff;Y[toy(t2)]=t1;} E1b51:if(--lc1b51>0)goto L1b53;
L1b55:;{SPILL;f_1c88(S);FILL;}
goto L1b2b;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.r0=r0;S.r1=r1;S.r2=r2;S.r5=r5;S.r7=r7;S.n7=n7;S.m0=m0;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;r0=S.r0;r1=S.r1;r2=S.r2;r5=S.r5;r7=S.r7;n7=S.n7;m0=S.m0;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_1b67(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r5=S.r5;u32 r7=S.r7;u32 n7=S.n7;u32 m0=S.m0;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc1b32=0;int lc1b74=0;
goto L1b67;
L1b2b:;{u32 t1=r0;{u32&r=t1;r=(r+0x44)&0xffffff;}int t2=Y[aty(t1)];x0=t2;}
{u32 t1=r0;{u32&r=t1;r=(r+0x30)&0xffffff;}r7=((int)t1)&0xffffff;}
{int t1=Y[0x1ce5];b=0;fz=fe=0;fv=0;x1=t1;}
{set1(b,~(int)(b>>32));fz=sx(b>>32);fv=0;y0=65535;}
lc1b32=x0&0xffffff;if(!lc1b32)goto L1b3a;
L1b34:;{int t1=Y[aty(r7)];a=(i64)(t1)<<32;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;r1=(t2)&0xffffff;}
{set1(a,(int)(a>>32)&(y0));fz=sx(a>>32);fv=0;}
{int t1=sx(a>>32);a=(i64)(t1)<<32;}
{{u64 q=b;fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)!=fv){b=a;r2=r1;} E1b32:if(--lc1b32>0)goto L1b34;
L1b3a:;{int t1=sx(r2);a=(i64)(t1)<<32;}
{set1(a,(int)(a>>32)&(y0));fz=sx(a>>32);fv=0;}
{int t1=sx(a>>32);u32 t2=r0;{u32&r=t2;r=(r+0x4c)&0xffffff;}Y[toy(t2)]=t1;}
SPILL;return;
L1b67:;{u32 t1=r0;{u32&r=t1;r=(r+0x4c)&0xffffff;}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{int t1=Y[0x1ce5];x0=t1;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;n7=(48)&0xffffff;}
if(fz!=0)goto L1b8a;
{int t1=sx(r0);r7=(t1)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x44)&0xffffff;}int t2=Y[aty(t1)];x0=t2;}
{r7=(r7+n7)&0xffffff;}
{a=(i64)(8323072)<<32;}
{int t1=sx(r7);b=a;r5=(t1)&0xffffff;}
{int t1=sx(r7);n7=(t1)&0xffffff;}
lc1b74=x0&0xffffff;if(!lc1b74)goto L1b86;
L1b76:;{u32 t1=r5;int t2=Y[aty(t1)];r5=(r5+1)&0xffffff;set1(b,~(int)(b>>32));fz=sx(b>>32);fv=0;x0=t2;}
{int t1=Y[0x1ce5];set1(b,(int)(b>>32)&(x0));fz=sx(b>>32);fv=0;x1=t1;}
{int v=X[0x6];fc=v>>19&1;X[0x6]=sx(v|0x80000);}
{int t1=x0;u32 t2=r7;r7=(r7+1)&0xffffff;{u64 q=((i64)x1<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;Y[toy(t2)]=t1;}
if(fz!=0)goto L1b83;
{set1(a,(int)(a>>32)&(x0));fz=sx(a>>32);fv=0;x0=-7340032;}
{u32 t1=r0;{u32&r=t1;r=(r+0x52)&0xffffff;}int t2=Y[aty(t1)];x0=t2;}
{{u32 s=(a>>32)&0xffffff;int n=8;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;}
{r7=(r7-1)&0xffffff;set1(a,(int)(a>>32)|(x0));fz=sx(a>>32);fv=0;}
{SPILL;f_1c88(S);FILL;}
L1b83:;{a=(i64)(8323072)<<32;}
{int t1=Y[0x1ce5];b=a;x1=t1;} E1b74:if(--lc1b74>0)goto L1b76;
L1b86:;{r7=(r7-n7)&0xffffff;}
{int t1=sx(r7);u32 t2=r0;{u32&r=t2;r=(r+0x44)&0xffffff;}Y[toy(t2)]=t1;}
goto L1b2b;
L1b8a:;{u32 t1=r0;{u32&r=t1;r=(r+0x44)&0xffffff;}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{fz=fe=a;fv=0;}
if(fz==0)goto L1b8f;
{int v=X[0x6];fc=v>>19&1;X[0x6]=sx(v|0x80000);}
L1b8f:;SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.n1=n1;S.n2=n2;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;n1=S.n1;n2=S.n2;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_1b90(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 n1=S.n1;u32 n2=S.n2;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc1b99=0;int lc1bc7=0;int lc1bd4=0;
{int t1=sx(r0);b=a;x0=t1;}
{{u64 q=((i64)1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{int t1=sx(b>>32);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;y1=t1;}
{u32 t1=r0;{u32&r=t1;r=(r+0x43)&0xffffff;}int t2=Y[aty(t1)];b=(i64)(t2)<<32;}
{int t1=sx(a>>32);{u64 q=((i64)y1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;r1=(t1)&0xffffff;}
{{u64 q=((i64)1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
if((fz==0||(fz<0)!=fv))goto L1b9d;
{a=0;fz=fe=0;fv=0;n1=(2)&0xffffff;}
lc1b99=sx(b>>32)&0xffffff;if(!lc1b99)goto L1b9d;
L1b9b:;{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1-1)&0xffffff;x0=t2;}
{int t1=x0;u32 t2=r1;r1=(r1+n1)&0xffffff;Y[toy(t2)]=t1;} E1b99:if(--lc1b99>0)goto L1b9b;
L1b9d:;{u32 t1=r0;{u32&r=t1;r=(r+0x47)&0xffffff;}int t2=Y[aty(t1)];b=(i64)(t2)<<32;}
{{u64 q=((i64)y1<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;set1(a,1);}
if((fz!=0&&(fz<0)==fv)){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=a;fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
{fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a;}
{u32 t1=r0;{u32&r=t1;r=(r+0x43)&0xffffff;}int t2=Y[aty(t1)];x0=t2;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{int t1=sx(b>>32);u32 t2=r0;{u32&r=t2;r=(r+0x47)&0xffffff;}Y[toy(t2)]=t1;}
{int t1=sx(a>>32);u32 t2=r0;{u32&r=t2;r=(r+0x43)&0xffffff;}Y[toy(t2)]=t1;}
goto L1bb8;
L1bb8:;{int t1=sx(r0);r1=(t1)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x10)&0xffffff;}r2=((int)t1)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x43)&0xffffff;}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{fz=fe=a;fv=0;x1=32512;}
if(fz==0)goto L1be6;
{SPILL;f_1bc6(S);FILL;}
{int t1=sx(r0);r1=(t1)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x20)&0xffffff;}r2=((int)t1)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x43)&0xffffff;}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{x1=127;}
{int t1=sx(a>>32);b=0;fz=fe=0;fv=0;n2=(t1)&0xffffff;}
lc1bc7=sx(a>>32)&0xffffff;if(!lc1bc7)goto L1bcf;
L1bc9:;{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+1)&0xffffff;a=(i64)(t2)<<32;}
{set1(a,(int)(a>>32)&(x1));fz=sx(a>>32);fv=0;}
{{u32 s=(a>>32)&0xffffff;int n=8;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;}
{{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{{u64 q=((i64)1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{int t1=sx(a>>32);u32 t2=r2;r2=(r2+1)&0xffffff;Y[toy(t2)]=t1;} E1bc7:if(--lc1bc7>0)goto L1bc9;
L1bcf:;{r2=(r2-n2)&0xffffff;a=((i64)x1<<32);}
{{u32 s=(a>>32)&0xffffff;int n=8;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;}
{int t1=sx(a>>32);x1=t1;}
{int t1=sx(n2);a=0;fz=fe=0;fv=0;r4=(t1)&0xffffff;}
goto L1bdf;
L1bd4:;lc1bd4=sx(r4)&0xffffff;if(!lc1bd4)goto L1bda;
L1bd6:;{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+1)&0xffffff;b=((i64)x1<<32);x0=t2;}
{set1(b,(int)(b>>32)&(x0));fz=sx(b>>32);fv=0;}
{{u64 q=b;fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz!=0&&(fz<0)==fv)){a=b;r5=r1;} E1bd4:if(--lc1bd4>0)goto L1bd6;
L1bda:;{u32 t1=r5;int t2=X[atx(t1)];int t3=Y[aty(r2)];r5=(r5-1)&0xffffff;b=(i64)(t2)<<32;a=(i64)(t3)<<32;}
{int t1=Y[aty(r5)];b=(i64)(t1)<<32;}
{int t1=sx(a>>32);Y[toy(r5)]=t1;}
{set1(b,(int)(b>>32)&(15));fz=sx(b>>32);fv=0;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r2;r4=(r4-1)&0xffffff;r2=(r2+1)&0xffffff;a=0;fz=fe=0;fv=0;b=(i64)(t2)<<32;Y[toy(t4)]=t3;}
L1bdf:;{int t1=sx(r2);set1(a,~(int)(a>>32));fz=sx(a>>32);fv=0;r1=(t1)&0xffffff;}
{int t1=sx(r4);b=(i64)(t1)<<32;}
{{u64 q=((i64)2<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz<0)==fv)goto L1bd4;
{int t1=Y[aty(r2)];b=(i64)(t1)<<32;}
{set1(b,(int)(b>>32)&(15));fz=sx(b>>32);fv=0;}
{int t1=sx(b>>32);Y[toy(r2)]=t1;}
L1be6:;SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.n2=n2;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;n2=S.n2;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_1bc6(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 n2=S.n2;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc1bc7=0;int lc1bd4=0;
{int t1=sx(a>>32);b=0;fz=fe=0;fv=0;n2=(t1)&0xffffff;}
lc1bc7=sx(a>>32)&0xffffff;if(!lc1bc7)goto L1bcf;
L1bc9:;{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+1)&0xffffff;a=(i64)(t2)<<32;}
{set1(a,(int)(a>>32)&(x1));fz=sx(a>>32);fv=0;}
{{u32 s=(a>>32)&0xffffff;int n=8;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;}
{{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{{u64 q=((i64)1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{int t1=sx(a>>32);u32 t2=r2;r2=(r2+1)&0xffffff;Y[toy(t2)]=t1;} E1bc7:if(--lc1bc7>0)goto L1bc9;
L1bcf:;{r2=(r2-n2)&0xffffff;a=((i64)x1<<32);}
{{u32 s=(a>>32)&0xffffff;int n=8;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;}
{int t1=sx(a>>32);x1=t1;}
{int t1=sx(n2);a=0;fz=fe=0;fv=0;r4=(t1)&0xffffff;}
goto L1bdf;
L1bd4:;lc1bd4=sx(r4)&0xffffff;if(!lc1bd4)goto L1bda;
L1bd6:;{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+1)&0xffffff;b=((i64)x1<<32);x0=t2;}
{set1(b,(int)(b>>32)&(x0));fz=sx(b>>32);fv=0;}
{{u64 q=b;fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz!=0&&(fz<0)==fv)){a=b;r5=r1;} E1bd4:if(--lc1bd4>0)goto L1bd6;
L1bda:;{u32 t1=r5;int t2=X[atx(t1)];int t3=Y[aty(r2)];r5=(r5-1)&0xffffff;b=(i64)(t2)<<32;a=(i64)(t3)<<32;}
{int t1=Y[aty(r5)];b=(i64)(t1)<<32;}
{int t1=sx(a>>32);Y[toy(r5)]=t1;}
{set1(b,(int)(b>>32)&(15));fz=sx(b>>32);fv=0;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r2;r4=(r4-1)&0xffffff;r2=(r2+1)&0xffffff;a=0;fz=fe=0;fv=0;b=(i64)(t2)<<32;Y[toy(t4)]=t3;}
L1bdf:;{int t1=sx(r2);set1(a,~(int)(a>>32));fz=sx(a>>32);fv=0;r1=(t1)&0xffffff;}
{int t1=sx(r4);b=(i64)(t1)<<32;}
{{u64 q=((i64)2<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz<0)==fv)goto L1bd4;
{int t1=Y[aty(r2)];b=(i64)(t1)<<32;}
{set1(b,(int)(b>>32)&(15));fz=sx(b>>32);fv=0;}
{int t1=sx(b>>32);Y[toy(r2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.r0=r0;S.r1=r1;S.r2=r2;S.m0=m0;S.m1=m1;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;r0=S.r0;r1=S.r1;r2=S.r2;m0=S.m0;m1=S.m1;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_1be7(State& S){
i64 a=S.a;i64 b=S.b;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 m0=S.m0;u32 m1=S.m1;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{u32 t1=r0;{u32&r=t1;r=(r+0x40)&0xffffff;}int t2=Y[aty(t1)];r1=(t2)&0xffffff;}
{b=(i64)(10789)<<32;}
{u32 t1=r1;{u32&r=t1;r=(r+0x1)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{{u32 s=(a>>32)&0xffffff;int n=5;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;}
if(fz==0)goto L1bf2;
if(fz>=0){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=a;b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
{int t1=sx(b>>32);r2=(t1)&0xffffff;}
SPILL;return;
L1bf2:;{u32 t1=r1;{u32&r=t1;r=(r+0x10)&0xffffff;}r2=((int)t1)&0xffffff;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.r0=r0;S.r1=r1;S.n0=n0;S.n1=n1;S.n7=n7;S.m0=m0;S.m1=m1;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;r0=S.r0;r1=S.r1;n0=S.n0;n1=S.n1;n7=S.n7;m0=S.m0;m1=S.m1;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_1bf4(State& S){
i64 a=S.a;int x0=S.x0;u32 r0=S.r0;u32 r1=S.r1;u32 n0=S.n0;u32 n1=S.n1;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc1e90=0;
{a=0;fz=fe=0;fv=0;r1=(6042)&0xffffff;}
{n1=(83)&0xffffff;}
{set1(a,2669);}
{x0=428;}
for(int q=16;q>0;q--){{int t1=sx(a>>32);u32 t2=r1;r1=(r1+n1)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}}
{a=(i64)(-7340032)<<32;}
{x0=65536;}
{r1=(6060)&0xffffff;}
for(int q=16;q>0;q--){{int t1=sx(a>>32);u32 t2=r1;r1=(r1+n1)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}}
goto L1e8c;
L1e8c:;{a=0;fz=fe=0;fv=0;r0=(5978)&0xffffff;}
{set1(a,~(int)(a>>32));fz=sx(a>>32);fv=0;n0=(83)&0xffffff;}
{n7=(0)&0xffffff;}
lc1e90=16;if(!lc1e90)goto L1e98;
L1e92:;{a=(i64)(8323072)<<32;}
{SPILL;f_1b12(S);FILL;}
{int t1=sx(n7);u32 t2=r0;{u32&r=t2;r=(r+0x41)&0xffffff;}Y[toy(t2)]=t1;}
{r0=(r0+n0)&0xffffff;a=0;fz=fe=0;fv=0;} E1e90:if(--lc1e90>0)goto L1e92;
L1e98:;{int t1=sx(a>>32);Y[0x1ce5]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r7=r7;S.n0=n0;S.n3=n3;S.n4=n4;S.m0=m0;S.m1=m1;S.m3=m3;S.m4=m4;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r7=S.r7;n0=S.n0;n3=S.n3;n4=S.n4;m0=S.m0;m1=S.m1;m3=S.m3;m4=S.m4;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_1c05(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r7=S.r7;u32 n0=S.n0;u32 n3=S.n3;u32 n4=S.n4;u32 m0=S.m0;u32 m1=S.m1;u32 m3=S.m3;u32 m4=S.m4;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc1b32=0;
goto L1c05;
L1b2b:;{u32 t1=r0;{u32&r=t1;r=(r+0x44)&0xffffff;}int t2=Y[aty(t1)];x0=t2;}
{u32 t1=r0;{u32&r=t1;r=(r+0x30)&0xffffff;}r7=((int)t1)&0xffffff;}
{int t1=Y[0x1ce5];b=0;fz=fe=0;fv=0;x1=t1;}
{set1(b,~(int)(b>>32));fz=sx(b>>32);fv=0;y0=65535;}
lc1b32=x0&0xffffff;if(!lc1b32)goto L1b3a;
L1b34:;{int t1=Y[aty(r7)];a=(i64)(t1)<<32;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;r1=(t2)&0xffffff;}
{set1(a,(int)(a>>32)&(y0));fz=sx(a>>32);fv=0;}
{int t1=sx(a>>32);a=(i64)(t1)<<32;}
{{u64 q=b;fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)!=fv){b=a;r2=r1;} E1b32:if(--lc1b32>0)goto L1b34;
L1b3a:;{int t1=sx(r2);a=(i64)(t1)<<32;}
{set1(a,(int)(a>>32)&(y0));fz=sx(a>>32);fv=0;}
{int t1=sx(a>>32);u32 t2=r0;{u32&r=t2;r=(r+0x4c)&0xffffff;}Y[toy(t2)]=t1;}
SPILL;return;
L1b58:;{int t1=sx(a>>32);a=0;fz=fe=0;fv=0;r3=(t1)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x44)&0xffffff;}int t2=Y[aty(t1)];b=(i64)(t2)<<32;}
{{u64 q=((i64)16<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz<0)==fv){SPILL;f_1b3f(S);FILL;}
{u32 t1=r0;{u32&r=t1;r=(r+0x44)&0xffffff;}int t2=Y[aty(t1)];x0=t2;}
{int t1=sx(r0);b=0;fz=fe=0;fv=0;a=(i64)(t1)<<32;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;set1(b,1);}
{int t1=sx(a>>32);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r1=(t1)&0xffffff;}
{int t1=sx(b>>32);u32 t2=r0;{u32&r=t2;r=(r+0x44)&0xffffff;}Y[toy(t2)]=t1;}
{int t1=sx(r3);u32 t2=r1;{u32&r=t2;r=(r+0x30)&0xffffff;}Y[toy(t2)]=t1;}
goto L1b2b;
L1c05:;{u32 t1=r0;{u32&r=t1;r=(r+0x40)&0xffffff;}int t2=Y[aty(t1)];r1=(t2)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x43)&0xffffff;}int t2=Y[aty(t1)];b=(i64)(t2)<<32;}
{{u64 q=((i64)1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{x0=15;}
{int t1=x1;{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;n4=(t1)&0xffffff;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=lim(b);fv=b==INT64_MIN;b=(i64)(0-(u64)b);fz=fe=b;x1=t1;}
{{u64 q=a;b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{int t1=sx(b>>32);x0=t1;}
{u32 t1=r1;{u32&r=t1;r=(r+0x7)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{int t1=sx(a>>32);fz=fe=b;fv=0;n0=(t1)&0xffffff;}
if(fz==0)goto L1c45;
L1c14:;{{u64 q=((i64)1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
if(fz!=0)goto L1c1c;
{u32 t1=r0;{u32&r=t1;r=(r+0x43)&0xffffff;}int t2=Y[aty(t1)];b=(i64)(t2)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{{u64 q=((i64)1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{int t1=sx(b>>32);n0=(t1)&0xffffff;}
goto L1c45;
L1c1c:;{{u64 q=((i64)1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
if(fz!=0)goto L1c2e;
{u32 t1=r0;{u32&r=t1;r=(r+0x43)&0xffffff;}int t2=Y[aty(t1)];r4=(t2)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x10)&0xffffff;}r3=((int)t1)&0xffffff;}
L1c21:;{r4=(r4-1)&0xffffff;a=0;fz=fe=0;fv=0;}
{b=((i64)x0<<32);y0=-1;}
{bool c=(sx(r4)>>23&1);if(c)goto L1c2c;}
L1c26:;{u32 t1=r3;int t2=Y[aty(t1)];r3=(r3+1)&0xffffff;a=(i64)(t2)<<32;}
{r4=(r4-1)&0xffffff;{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)==fv){{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
if(fz<0)goto L1c2c;
{bool c=(sx(r4)>>23&1)==0;if(c)goto L1c26;}
L1c2c:;{int t1=sx(a>>32);n0=(t1)&0xffffff;}
goto L1c45;
L1c2e:;{{u64 q=((i64)1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
if(fz!=0)goto L1c37;
{u32 t1=r0;{u32&r=t1;r=(r+0xf)&0xffffff;}r3=((int)t1)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x43)&0xffffff;}int t2=Y[aty(t1)];b=(i64)(t2)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{int t1=sx(b>>32);n3=(t1)&0xffffff;}
{u32 t1=r3;{u32&r=t1;r=(r+n3)&0xffffff;}int t2=Y[aty(t1)];n0=(t2)&0xffffff;}
goto L1c45;
L1c37:;{{u64 q=((i64)1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
if(fz!=0)goto L1c3d;
{u32 t1=r0;{u32&r=t1;r=(r+0x43)&0xffffff;}int t2=Y[aty(t1)];r4=(t2)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x20)&0xffffff;}r3=((int)t1)&0xffffff;}
goto L1c21;
L1c3d:;{{u64 q=((i64)1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
if(fz!=0)goto L1c14;
{u32 t1=r0;{u32&r=t1;r=(r+0x1f)&0xffffff;}r3=((int)t1)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x43)&0xffffff;}int t2=Y[aty(t1)];b=(i64)(t2)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{int t1=sx(b>>32);n3=(t1)&0xffffff;}
{u32 t1=r3;{u32&r=t1;r=(r+n3)&0xffffff;}int t2=Y[aty(t1)];n0=(t2)&0xffffff;}
L1c45:;{u32 t1=r0;{u32&r=t1;r=(r+n0)&0xffffff;}int t2=Y[aty(t1)];set0(a,t2);}
{u32 t1=r0;{u32&r=t1;r=(r+0x46)&0xffffff;}int t2=Y[aty(t1)];x0=t2;}
{fv=__builtin_add_overflow(a,((i64)x0*1536<<9),&a);fz=fe=a;}
{{i64 s=a;int n=24;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
goto L1c4f;
L1c4d:;{{u64 q=((i64)3072<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
L1c4f:;{bool c=(sx(a>>32)>>15&1);if(c)goto L1c4d;}
{int t1=sx(a>>32);b=0;fz=fe=0;fv=0;y0=t1;}
{set1(b,127);}
{int t1=sx(b>>32);set1(b,(int)(b>>32)&(y0));fz=sx(b>>32);fv=0;x1=t1;}
{u32 t1=r1;{u32&r=t1;r=(r+0x8)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{r4=(7389)&0xffffff;}
{{u64 q=((i64)2<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz==0||(fz<0)!=fv))goto L1c5c;
{{u64 q=((i64)2<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{{i64 s=a;int n=5;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
goto L1c63;
L1c5c:;{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
if(fz<0)goto L1c63;
{u32 t1=r0;{u32&r=t1;r=(r+0x50)&0xffffff;}int t2=Y[aty(t1)];b=(i64)(t2)<<32;}
{u32 t1=r0;{u32&r=t1;r=(r+0x4f)&0xffffff;}int t2=Y[aty(t1)];x0=t2;}
if(fz!=0){b=((i64)x0<<32);}
L1c63:;{u32 t1=r4;{u32&r=t1;r=(r+n4)&0xffffff;}int t2=Y[aty(t1)];x0=t2;}
{int t1=x1;{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;a=(i64)(t1)<<32;}
if(fz<0)goto L1c93;
{{u64 q=((i64)x1<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz<0)==fv){b=((i64)x1<<32);}
{set1(a,~(int)(a>>32));fz=sx(a>>32);fv=0;}
{set1(a,(int)(a>>32)&(y0));fz=sx(a>>32);fv=0;}
{int t1=Y[0x1ce5];{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t1)<<32;}
{{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{{i64 s=b;int n=16;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{int t1=sx(a>>32);set1(b,t1);}
{{u32 s=(b>>32)&0xffffff;int n=8;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;}
{{i64 s=b;int n=16;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{u32 t1=r0;{u32&r=t1;r=(r+0x30)&0xffffff;}n3=((int)t1)&0xffffff;}
{int t1=sx(a>>32);X[0x0]=t1;}
{int t1=sx(b>>32);Y[0x0]=t1;}
{r3=(0)&0xffffff;}
goto L1c7f;
L1c76:;{u32 t1=r3;{u32&r=t1;r=(r+n3)&0xffffff;}int t2=Y[aty(t1)];b=(i64)(t2)<<32;}
{int t1=X[0x0];y0=t1;}
{{u32 s=(b>>32)&0xffffff;int n=8;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;}
{int t1=sx(r3);set1(b,(int)(b>>32)^(y0));fz=sx(b>>32);fv=0;a=(i64)(t1)<<32;}
{set1(b,(int)(b>>32)&(65280));fz=sx(b>>32);fv=0;}
if(fz==0){SPILL;f_1b3f(S);FILL;}
{r3=(r3+1)&0xffffff;}
L1c7f:;{u32 t1=r0;{u32&r=t1;r=(r+0x44)&0xffffff;}int t2=Y[aty(t1)];y0=t2;}
{int t1=sx(r3);a=(i64)(t1)<<32;}
{int t1=X[0x0],t2=Y[0x0];{u64 q=((i64)y0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;a=(i64)(t1)<<32;b=(i64)(t2)<<32;}
if((fz<0)!=fv)goto L1c76;
{SPILL;f_1c88(S);FILL;}
{a=b;}
goto L1b58;
L1c93:;SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.r4=r4;S.m0=m0;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;r4=S.r4;m0=S.m0;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_1c88(State& S){
i64 a=S.a;u32 r4=S.r4;u32 m0=S.m0;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{m4=(63)&0xffffff;}
{int t1=Y[0x1d12];r4=(t1)&0xffffff;}
{bool c=(X[0x6]>>5&1)==0;if(c)goto L1c8e;}
{int v=sx(a>>32);fc=v>>7&1;set1(a,sx(v|0x80));}
L1c8e:;{int t1=sx(a>>32);u32 t2=r4;r4=modu(r4,sx(1),0x3f);Y[toy(t2)]=t1;}
{int v=sx(a>>32);fc=v>>7&1;set1(a,sx(v&~0x80));}
{int t1=sx(r4);Y[0x1d12]=t1;}
{int t1=sx(m0);m4=(t1)&0xffffff;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.r0=r0;S.r1=r1;S.r4=r4;S.m0=m0;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;r0=S.r0;r1=S.r1;r4=S.r4;m0=S.m0;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_1c94(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;u32 r0=S.r0;u32 r1=S.r1;u32 r4=S.r4;u32 m0=S.m0;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
L1c94:;{int t1=Y[aty(r4)];x0=t1;}
{m4=(63)&0xffffff;}
{a=((i64)x0<<32);b=(i64)(983040)<<32;}
{set1(b,(int)(b>>32)&(x0));fz=sx(b>>32);fv=0;r1=(7552)&0xffffff;}
{{u32 s=(b>>32)&0xffffff;int n=16;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;}
{set0(a,2358);}
{int t1=sx(b>>32);y0=t1;}
{fv=__builtin_add_overflow(a,((i64)y0*214<<9),&a);fz=fe=a;}
{int t1=sx(a>>8);r0=(t1)&0xffffff;}
{int t1=X[0x24];set0(a,t1);}
{{i64 s=a;int n=8;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{int t1=X[0x25];set0(a,t1);}
{{i64 s=a;int n=8;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{int t1=X[0x26];set0(a,t1);}
{{i64 s=a;int n=8;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{int t1=sx(a>>32);a=((i64)x0<<32);Y[0x1d81]=t1;}
{b=((i64)x0<<32);x1=-65536;}
{r4=modu(r4,sx(1),0x3f);set1(a,(int)(a>>32)&(x1));fz=sx(a>>32);fv=0;}
{{u32 s=(b>>32)&0xffffff;int n=8;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{int t1=sx(a>>32);set1(b,(int)(b>>32)&(x1));fz=sx(b>>32);fv=0;X[0x24]=t1;}
{int t1=sx(b>>32);a=((i64)x0<<32);X[0x25]=t1;}
{int t1=sx(r4);Y[0x1d13]=t1;}
{{i64 s=a;int n=8;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{int v=sx(a>>8);fc=v>>7&1;set0(a,sx(v&~0x80));}
if(!fc)goto L1cb3;
{int v=X[0x6];fc=v>>5&1;X[0x6]=sx(v|0x20);}
L1cb3:;{int t1=sx(a>>8);X[0x26]=t1;}
{int t1=sx(m0);m4=(t1)&0xffffff;}
{SPILL;f_116f(S);FILL;}
{int t1=Y[0x1d81];x0=t1;}
{a=((i64)x0<<32);x1=-65536;}
{int t1=x0;set1(a,(int)(a>>32)&(x1));fz=sx(a>>32);fv=0;b=(i64)(t1)<<32;}
{{u32 s=(b>>32)&0xffffff;int n=8;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{int t1=sx(a>>32);set1(b,(int)(b>>32)&(x1));fz=sx(b>>32);fv=0;X[0x24]=t1;}
{int v=X[0x6];fc=v>>5&1;X[0x6]=sx(v&~0x20);}
{int t1=sx(b>>32);a=((i64)x0<<32);X[0x25]=t1;}
{{i64 s=a;int n=8;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{int t1=sx(a>>8);X[0x26]=t1;}
{int t1=Y[0x1d13];b=0;fz=fe=0;fv=0;x0=t1;}
{int t1=Y[0x1d12];{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;a=(i64)(t1)<<32;}
{int t1=x0;{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;r4=(t1)&0xffffff;}
if(fz!=0)goto L1c94;
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.r0=r0;S.r1=r1;S.r4=r4;S.m0=m0;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;r0=S.r0;r1=S.r1;r4=S.r4;m0=S.m0;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_1cc1(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;u32 r0=S.r0;u32 r1=S.r1;u32 r4=S.r4;u32 m0=S.m0;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
goto L1cc1;
L1c94:;{int t1=Y[aty(r4)];x0=t1;}
{m4=(63)&0xffffff;}
{a=((i64)x0<<32);b=(i64)(983040)<<32;}
{set1(b,(int)(b>>32)&(x0));fz=sx(b>>32);fv=0;r1=(7552)&0xffffff;}
{{u32 s=(b>>32)&0xffffff;int n=16;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;}
{set0(a,2358);}
{int t1=sx(b>>32);y0=t1;}
{fv=__builtin_add_overflow(a,((i64)y0*214<<9),&a);fz=fe=a;}
{int t1=sx(a>>8);r0=(t1)&0xffffff;}
{int t1=X[0x24];set0(a,t1);}
{{i64 s=a;int n=8;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{int t1=X[0x25];set0(a,t1);}
{{i64 s=a;int n=8;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{int t1=X[0x26];set0(a,t1);}
{{i64 s=a;int n=8;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{int t1=sx(a>>32);a=((i64)x0<<32);Y[0x1d81]=t1;}
{b=((i64)x0<<32);x1=-65536;}
{r4=modu(r4,sx(1),0x3f);set1(a,(int)(a>>32)&(x1));fz=sx(a>>32);fv=0;}
{{u32 s=(b>>32)&0xffffff;int n=8;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{int t1=sx(a>>32);set1(b,(int)(b>>32)&(x1));fz=sx(b>>32);fv=0;X[0x24]=t1;}
{int t1=sx(b>>32);a=((i64)x0<<32);X[0x25]=t1;}
{int t1=sx(r4);Y[0x1d13]=t1;}
{{i64 s=a;int n=8;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{int v=sx(a>>8);fc=v>>7&1;set0(a,sx(v&~0x80));}
if(!fc)goto L1cb3;
{int v=X[0x6];fc=v>>5&1;X[0x6]=sx(v|0x20);}
L1cb3:;{int t1=sx(a>>8);X[0x26]=t1;}
{int t1=sx(m0);m4=(t1)&0xffffff;}
{SPILL;f_116f(S);FILL;}
{int t1=Y[0x1d81];x0=t1;}
{a=((i64)x0<<32);x1=-65536;}
{int t1=x0;set1(a,(int)(a>>32)&(x1));fz=sx(a>>32);fv=0;b=(i64)(t1)<<32;}
{{u32 s=(b>>32)&0xffffff;int n=8;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{int t1=sx(a>>32);set1(b,(int)(b>>32)&(x1));fz=sx(b>>32);fv=0;X[0x24]=t1;}
{int v=X[0x6];fc=v>>5&1;X[0x6]=sx(v&~0x20);}
{int t1=sx(b>>32);a=((i64)x0<<32);X[0x25]=t1;}
{{i64 s=a;int n=8;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{int t1=sx(a>>8);X[0x26]=t1;}
L1cc1:;{int t1=Y[0x1d13];b=0;fz=fe=0;fv=0;x0=t1;}
{int t1=Y[0x1d12];{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;a=(i64)(t1)<<32;}
{int t1=x0;{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;r4=(t1)&0xffffff;}
if(fz!=0)goto L1c94;
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r6=r6;S.r7=r7;S.n0=n0;S.n1=n1;S.n2=n2;S.n3=n3;S.n4=n4;S.n5=n5;S.n6=n6;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m6=m6;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r6=S.r6;r7=S.r7;n0=S.n0;n1=S.n1;n2=S.n2;n3=S.n3;n4=S.n4;n5=S.n5;n6=S.n6;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m6=S.m6;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_1cc8(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r6=S.r6;u32 r7=S.r7;u32 n0=S.n0;u32 n1=S.n1;u32 n2=S.n2;u32 n3=S.n3;u32 n4=S.n4;u32 n5=S.n5;u32 n6=S.n6;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m6=S.m6;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc1b32=0;int lc1e01=0;
goto L1cc8;
L1b2b:;{u32 t1=r0;{u32&r=t1;r=(r+0x44)&0xffffff;}int t2=Y[aty(t1)];x0=t2;}
{u32 t1=r0;{u32&r=t1;r=(r+0x30)&0xffffff;}r7=((int)t1)&0xffffff;}
{int t1=Y[0x1ce5];b=0;fz=fe=0;fv=0;x1=t1;}
{set1(b,~(int)(b>>32));fz=sx(b>>32);fv=0;y0=65535;}
lc1b32=x0&0xffffff;if(!lc1b32)goto L1b3a;
L1b34:;{int t1=Y[aty(r7)];a=(i64)(t1)<<32;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;r1=(t2)&0xffffff;}
{set1(a,(int)(a>>32)&(y0));fz=sx(a>>32);fv=0;}
{int t1=sx(a>>32);a=(i64)(t1)<<32;}
{{u64 q=b;fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)!=fv){b=a;r2=r1;} E1b32:if(--lc1b32>0)goto L1b34;
L1b3a:;{int t1=sx(r2);a=(i64)(t1)<<32;}
{set1(a,(int)(a>>32)&(y0));fz=sx(a>>32);fv=0;}
{int t1=sx(a>>32);u32 t2=r0;{u32&r=t2;r=(r+0x4c)&0xffffff;}Y[toy(t2)]=t1;}
SPILL;return;
L1b58:;{int t1=sx(a>>32);a=0;fz=fe=0;fv=0;r3=(t1)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x44)&0xffffff;}int t2=Y[aty(t1)];b=(i64)(t2)<<32;}
{{u64 q=((i64)16<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz<0)==fv){SPILL;f_1b3f(S);FILL;}
{u32 t1=r0;{u32&r=t1;r=(r+0x44)&0xffffff;}int t2=Y[aty(t1)];x0=t2;}
{int t1=sx(r0);b=0;fz=fe=0;fv=0;a=(i64)(t1)<<32;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;set1(b,1);}
{int t1=sx(a>>32);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r1=(t1)&0xffffff;}
{int t1=sx(b>>32);u32 t2=r0;{u32&r=t2;r=(r+0x44)&0xffffff;}Y[toy(t2)]=t1;}
{int t1=sx(r3);u32 t2=r1;{u32&r=t2;r=(r+0x30)&0xffffff;}Y[toy(t2)]=t1;}
goto L1b2b;
L1c05:;{u32 t1=r0;{u32&r=t1;r=(r+0x40)&0xffffff;}int t2=Y[aty(t1)];r1=(t2)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x43)&0xffffff;}int t2=Y[aty(t1)];b=(i64)(t2)<<32;}
{{u64 q=((i64)1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{x0=15;}
{int t1=x1;{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;n4=(t1)&0xffffff;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=lim(b);fv=b==INT64_MIN;b=(i64)(0-(u64)b);fz=fe=b;x1=t1;}
{{u64 q=a;b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{int t1=sx(b>>32);x0=t1;}
{u32 t1=r1;{u32&r=t1;r=(r+0x7)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{int t1=sx(a>>32);fz=fe=b;fv=0;n0=(t1)&0xffffff;}
if(fz==0)goto L1c45;
L1c14:;{{u64 q=((i64)1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
if(fz!=0)goto L1c1c;
{u32 t1=r0;{u32&r=t1;r=(r+0x43)&0xffffff;}int t2=Y[aty(t1)];b=(i64)(t2)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{{u64 q=((i64)1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{int t1=sx(b>>32);n0=(t1)&0xffffff;}
goto L1c45;
L1c1c:;{{u64 q=((i64)1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
if(fz!=0)goto L1c2e;
{u32 t1=r0;{u32&r=t1;r=(r+0x43)&0xffffff;}int t2=Y[aty(t1)];r4=(t2)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x10)&0xffffff;}r3=((int)t1)&0xffffff;}
L1c21:;{r4=(r4-1)&0xffffff;a=0;fz=fe=0;fv=0;}
{b=((i64)x0<<32);y0=-1;}
{bool c=(sx(r4)>>23&1);if(c)goto L1c2c;}
L1c26:;{u32 t1=r3;int t2=Y[aty(t1)];r3=(r3+1)&0xffffff;a=(i64)(t2)<<32;}
{r4=(r4-1)&0xffffff;{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)==fv){{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
if(fz<0)goto L1c2c;
{bool c=(sx(r4)>>23&1)==0;if(c)goto L1c26;}
L1c2c:;{int t1=sx(a>>32);n0=(t1)&0xffffff;}
goto L1c45;
L1c2e:;{{u64 q=((i64)1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
if(fz!=0)goto L1c37;
{u32 t1=r0;{u32&r=t1;r=(r+0xf)&0xffffff;}r3=((int)t1)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x43)&0xffffff;}int t2=Y[aty(t1)];b=(i64)(t2)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{int t1=sx(b>>32);n3=(t1)&0xffffff;}
{u32 t1=r3;{u32&r=t1;r=(r+n3)&0xffffff;}int t2=Y[aty(t1)];n0=(t2)&0xffffff;}
goto L1c45;
L1c37:;{{u64 q=((i64)1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
if(fz!=0)goto L1c3d;
{u32 t1=r0;{u32&r=t1;r=(r+0x43)&0xffffff;}int t2=Y[aty(t1)];r4=(t2)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x20)&0xffffff;}r3=((int)t1)&0xffffff;}
goto L1c21;
L1c3d:;{{u64 q=((i64)1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
if(fz!=0)goto L1c14;
{u32 t1=r0;{u32&r=t1;r=(r+0x1f)&0xffffff;}r3=((int)t1)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x43)&0xffffff;}int t2=Y[aty(t1)];b=(i64)(t2)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{int t1=sx(b>>32);n3=(t1)&0xffffff;}
{u32 t1=r3;{u32&r=t1;r=(r+n3)&0xffffff;}int t2=Y[aty(t1)];n0=(t2)&0xffffff;}
L1c45:;{u32 t1=r0;{u32&r=t1;r=(r+n0)&0xffffff;}int t2=Y[aty(t1)];set0(a,t2);}
{u32 t1=r0;{u32&r=t1;r=(r+0x46)&0xffffff;}int t2=Y[aty(t1)];x0=t2;}
{fv=__builtin_add_overflow(a,((i64)x0*1536<<9),&a);fz=fe=a;}
{{i64 s=a;int n=24;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
goto L1c4f;
L1c4d:;{{u64 q=((i64)3072<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
L1c4f:;{bool c=(sx(a>>32)>>15&1);if(c)goto L1c4d;}
{int t1=sx(a>>32);b=0;fz=fe=0;fv=0;y0=t1;}
{set1(b,127);}
{int t1=sx(b>>32);set1(b,(int)(b>>32)&(y0));fz=sx(b>>32);fv=0;x1=t1;}
{u32 t1=r1;{u32&r=t1;r=(r+0x8)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{r4=(7389)&0xffffff;}
{{u64 q=((i64)2<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz==0||(fz<0)!=fv))goto L1c5c;
{{u64 q=((i64)2<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{{i64 s=a;int n=5;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
goto L1c63;
L1c5c:;{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
if(fz<0)goto L1c63;
{u32 t1=r0;{u32&r=t1;r=(r+0x50)&0xffffff;}int t2=Y[aty(t1)];b=(i64)(t2)<<32;}
{u32 t1=r0;{u32&r=t1;r=(r+0x4f)&0xffffff;}int t2=Y[aty(t1)];x0=t2;}
if(fz!=0){b=((i64)x0<<32);}
L1c63:;{u32 t1=r4;{u32&r=t1;r=(r+n4)&0xffffff;}int t2=Y[aty(t1)];x0=t2;}
{int t1=x1;{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;a=(i64)(t1)<<32;}
if(fz<0)goto L1c93;
{{u64 q=((i64)x1<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz<0)==fv){b=((i64)x1<<32);}
{set1(a,~(int)(a>>32));fz=sx(a>>32);fv=0;}
{set1(a,(int)(a>>32)&(y0));fz=sx(a>>32);fv=0;}
{int t1=Y[0x1ce5];{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t1)<<32;}
{{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{{i64 s=b;int n=16;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{int t1=sx(a>>32);set1(b,t1);}
{{u32 s=(b>>32)&0xffffff;int n=8;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;}
{{i64 s=b;int n=16;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{u32 t1=r0;{u32&r=t1;r=(r+0x30)&0xffffff;}n3=((int)t1)&0xffffff;}
{int t1=sx(a>>32);X[0x0]=t1;}
{int t1=sx(b>>32);Y[0x0]=t1;}
{r3=(0)&0xffffff;}
goto L1c7f;
L1c76:;{u32 t1=r3;{u32&r=t1;r=(r+n3)&0xffffff;}int t2=Y[aty(t1)];b=(i64)(t2)<<32;}
{int t1=X[0x0];y0=t1;}
{{u32 s=(b>>32)&0xffffff;int n=8;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;}
{int t1=sx(r3);set1(b,(int)(b>>32)^(y0));fz=sx(b>>32);fv=0;a=(i64)(t1)<<32;}
{set1(b,(int)(b>>32)&(65280));fz=sx(b>>32);fv=0;}
if(fz==0){SPILL;f_1b3f(S);FILL;}
{r3=(r3+1)&0xffffff;}
L1c7f:;{u32 t1=r0;{u32&r=t1;r=(r+0x44)&0xffffff;}int t2=Y[aty(t1)];y0=t2;}
{int t1=sx(r3);a=(i64)(t1)<<32;}
{int t1=X[0x0],t2=Y[0x0];{u64 q=((i64)y0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;a=(i64)(t1)<<32;b=(i64)(t2)<<32;}
if((fz<0)!=fv)goto L1c76;
{SPILL;f_1c88(S);FILL;}
{a=b;}
goto L1b58;
L1c93:;SPILL;return;
L1cc8:;{u32 t1=r0;{u32&r=t1;r=(r+0x40)&0xffffff;}int t2=Y[aty(t1)];r1=(t2)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x4d)&0xffffff;}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0)goto L1cdc;
{int t1=Y[0x1ce5];b=0;fz=fe=0;fv=0;a=(i64)(t1)<<32;}
{u32 t1=r0;{u32&r=t1;r=(r+0x4b)&0xffffff;}int t2=Y[aty(t1)];x0=t2;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;set1(b,2);}
if(fz!=0)goto L1d45;
{u32 t1=r0;{u32&r=t1;r=(r+0x41)&0xffffff;}int t2=Y[aty(t1)];x0=t2;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;set1(b,3);}
if(fz!=0)goto L1cdc;
{u32 t1=r0;{u32&r=t1;r=(r+0x45)&0xffffff;}int t2=Y[aty(t1)];x0=t2;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if(fz==0)goto L1d45;
L1cdc:;{u32 t1=r0;{u32&r=t1;r=(r+0x43)&0xffffff;}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{fz=fe=a;fv=0;x0=0;}
if(fz==0)goto L1d45;
{int v=X[0x6];fc=v>>19&1;X[0x6]=sx(v|0x80000);}
{u32 t1=r0;{u32&r=t1;r=(r+0x4d)&0xffffff;}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{fz=fe=a;fv=0;set1(b,-10);}
if(fz==0)goto L1cf0;
{int t1=sx(b>>32);u32 t2=r0;{u32&r=t2;r=(r+0x47)&0xffffff;}Y[toy(t2)]=t1;}
{int t1=sx(b>>32);u32 t2=r0;{u32&r=t2;r=(r+0x46)&0xffffff;}Y[toy(t2)]=t1;}
{int t1=sx(m1);u32 t2=r0;{u32&r=t2;r=(r+0x49)&0xffffff;}Y[toy(t2)]=t1;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x4a)&0xffffff;}Y[toy(t2)]=t1;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x4e)&0xffffff;}Y[toy(t2)]=t1;}
L1cf0:;{y0=15;}
{{u64 q=((i64)y0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;set1(b,1);}
{int t1=sx(b>>32);{u64 q=b;fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;y0=t1;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r0;{u32&r=t1;r=(r+0x49)&0xffffff;}int t2=Y[aty(t1)];b=(i64)(t2)<<32;}
{int t1=sx(a>>32);{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;y1=t1;}
{u32 t1=r1;{u32&r=t1;r=(r+0xc)&0xffffff;}int t2=X[atx(t1)];x1=t2;}
{{u64 q=((i64)x1<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz==0||(fz<0)!=fv))goto L1d09;
{u32 t1=r0;{u32&r=t1;r=(r+0x45)&0xffffff;}int t2=Y[aty(t1)];b=(i64)(t2)<<32;}
{int v=sx(b>>32);fc=v>>0&1;set1(b,sx(v|0x1));}
{int t1=sx(b>>32);u32 t2=r0;{u32&r=t2;r=(r+0x45)&0xffffff;}Y[toy(t2)]=t1;}
{u32 t1=r1;{u32&r=t1;r=(r+0xb)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{fz=fe=b;fv=0;}
if(fz==0)goto L1d09;
{b=0;fz=fe=0;fv=0;n2=(16777206)&0xffffff;}
{int t1=lim(b);u32 t2=r0;{u32&r=t2;r=(r+0x4a)&0xffffff;}Y[toy(t2)]=t1;}
{int t1=sx(n2);u32 t2=r0;{u32&r=t2;r=(r+0x47)&0xffffff;}Y[toy(t2)]=t1;}
L1d09:;{int t1=sx(b>>32);u32 t2=r0;{u32&r=t2;r=(r+0x49)&0xffffff;}Y[toy(t2)]=t1;}
{int t1=sx(b>>32);n2=(t1)&0xffffff;}
{SPILL;f_1be7(S);FILL;}
{int t1=sx(r2);a=0;fz=fe=0;fv=0;r4=(t1)&0xffffff;}
{r2=(r2+n2)&0xffffff;}
{int t1=sx(n2);b=(i64)(t1)<<32;}
{int t1=sx(r2);r3=(t1)&0xffffff;}
{u32 t1=r1;{u32&r=t1;r=(r+0xc)&0xffffff;}int t2=X[atx(t1)];x1=t2;}
{r3=(r3+1)&0xffffff;{u64 q=((i64)x1<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz<0)==fv){r3=r4;}
{u32 t1=r3;{u32&r=t1;r=(r+0x10)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{set1(b,(int)(b>>32)&(7));fz=sx(b>>32);fv=0;}
{int t1=X[0x11];fz=fe=b;fv=0;x0=t1;}
if(fz==0){b=((i64)x0<<32);}
{set1(a,1);}
{set1(b,(int)(b>>32)&(7));fz=sx(b>>32);fv=0;}
{if(a>=b){b=a;fc=0;}else fc=1;r4=(7399)&0xffffff;}
{{u64 q=((i64)4<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{u32 t1=r1;{u32&r=t1;r=(r+0x9)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=sx(b>>32);a=0;fz=fe=0;fv=0;y0=t1;}
{b=((i64)y0*x0<<9);fv=0;fz=fe=b;set0(a,1625);}
{{u64 q=a;b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x0=165256;}
{u32 t1=r1;{u32&r=t1;r=(r+0x3)&0xffffff;}int t2=X[atx(t1)];n4=(t2)&0xffffff;}
{int t1=sx(b>>8);y0=t1;}
{u32 t1=r4;{u32&r=t1;r=(r+n4)&0xffffff;}int t2=Y[aty(t1)];b=((i64)y0*x0<<9);fv=0;fz=fe=b;x0=t2;}
{u32 t1=r0;{u32&r=t1;r=(r+0x4e)&0xffffff;}int t2=Y[aty(t1)];y0=t2;}
{int t1=sx(b>>32);b=((i64)y0<<32);x1=t1;}
{a=((i64)x1*x0<<9);fv=0;fz=fe=a;n2=(16)&0xffffff;}
{{i64 s=a;int n=18;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{int t1=sx(a>>32);{u64 q=a;b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;y0=t1;}
{u32 t1=r0;{u32&r=t1;r=(r+0x48)&0xffffff;}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=a;b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;a=(i64)(0)<<32;}
{int t1=lim(a);u32 t2=r0;{u32&r=t2;r=(r+0x48)&0xffffff;}Y[toy(t2)]=t1;}
{set1(a,1);}
{int t1=x0;if(a>=b){b=a;fc=0;}else fc=1;a=(i64)(t1)<<32;}
{int t1=Y[0x1ce5];{u64 q=((i64)y0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;y0=t1;}
{int t1=sx(b>>32);{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x0=t1;}
{int t1=sx(a>>32);u32 t2=r0;{u32&r=t2;r=(r+0x4e)&0xffffff;}Y[toy(t2)]=t1;}
{set1(b,(int)(b>>32)&(65535));fz=sx(b>>32);fv=0;}
{int t1=sx(b>>32);u32 t2=r0;{u32&r=t2;r=(r+0x4b)&0xffffff;}Y[toy(t2)]=t1;}
{int t1=X[atx(r2)];b=0;fz=fe=0;fv=0;a=(i64)(t1)<<32;}
{set1(a,(int)(a>>32)&(112));fz=sx(a>>32);fv=0;}
{{u64 q=((i64)16<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0)goto L1d46;
{int t1=lim(b);u32 t2=r0;{u32&r=t2;r=(r+0x4d)&0xffffff;}Y[toy(t2)]=t1;}
L1d45:;SPILL;return;
L1d46:;{u32 t1=r2;{u32&r=t1;r=(r+n2)&0xffffff;}int t2=X[atx(t1)];b=((i64)x0<<32);a=(i64)(t2)<<32;}
{set1(a,(int)(a>>32)&(112));fz=sx(a>>32);fv=0;}
if(fz==0)goto L1d51;
{u32 t1=r1;{u32&r=t1;r=(r+0x4)&0xffffff;}int t2=X[atx(t1)];n4=(t2)&0xffffff;}
{{u32 s=(a>>32)&0xffffff;int n=2;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;}
{u32 t1=r4;{u32&r=t1;r=(r+n4)&0xffffff;}int t2=Y[aty(t1)];b=(i64)(t2)<<32;}
{{u64 q=a;b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;set1(a,16);}
{{u64 q=a;fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;set1(a,1);}
{if(a>=b){b=a;fc=0;}else fc=1;}
L1d51:;{u32 t1=r1;{u32&r=t1;r=(r+0x6)&0xffffff;}int t2=X[atx(t1)];n4=(t2)&0xffffff;}
{int t1=sx(b>>32);b=0;fz=fe=0;fv=0;n5=(t1)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x4a)&0xffffff;}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{bool c=(sx(n4)>>1&1);if(c)goto L1d5e;}
{bool c=(sx(n4)>>0&1);if(c)goto L1d5c;}
{set1(b,2);}
goto L1d7a;
L1d5c:;{set1(b,6);}
goto L1d7a;
L1d5e:;{bool c=(sx(n4)>>0&1);if(c)goto L1d6d;}
{b=0;fz=fe=0;fv=0;n1=(1)&0xffffff;}
{fz=fe=a;fv=0;set1(b,1);}
if(fz==0){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
if(fz==0)goto L1d66;
{{u64 q=((i64)3<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0)goto L1d69;
L1d66:;{int t1=sx(n1);u32 t2=r0;{u32&r=t2;r=(r+0x4a)&0xffffff;}Y[toy(t2)]=t1;}
goto L1d7a;
L1d69:;{bool c=(sx(a>>32)>>1&1)==0;if(c)goto L1d7a;}
{set1(b,(int)(b>>32)|(6));fz=sx(b>>32);fv=0;}
goto L1d7a;
L1d6d:;{fz=fe=a;fv=0;set1(b,1);}
if(fz==0){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
if(fz==0)goto L1d73;
{{u64 q=((i64)3<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0)goto L1d76;
L1d73:;{set1(a,1);}
{int t1=sx(a>>32);u32 t2=r0;{u32&r=t2;r=(r+0x4a)&0xffffff;}Y[toy(t2)]=t1;}
L1d76:;{set1(a,(int)(a>>32)&(3));fz=sx(a>>32);fv=0;}
{set1(a,(int)(a>>32)^(3));fz=sx(a>>32);fv=0;}
{{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;}
{{u64 q=a;b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
L1d7a:;{int t1=X[atx(r2)];a=(i64)(t1)<<32;}
{set1(a,(int)(a>>32)&(112));fz=sx(a>>32);fv=0;}
{{u64 q=((i64)32<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0)goto L1d80;
{set1(b,(int)(b>>32)^(4));fz=sx(b>>32);fv=0;}
L1d80:;{int t1=sx(b>>32);n4=(t1)&0xffffff;}
{bool c=(sx(b>>32)>>2&1);if(c)goto L1da6;}
{set1(a,1);}
{u32 t1=r0;{u32&r=t1;r=(r+0x47)&0xffffff;}int t2=Y[aty(t1)];x0=t2;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{u32 t1=r0;{u32&r=t1;r=(r+0x43)&0xffffff;}int t2=Y[aty(t1)];x0=t2;}
{int t1=sx(a>>32);u32 t2=r0;{u32&r=t2;r=(r+0x47)&0xffffff;}Y[toy(t2)]=t1;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)==fv)goto L1d8f;
{{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)==fv)goto L1dd5;
L1d8f:;{u32 t1=r0;{u32&r=t1;r=(r+0x46)&0xffffff;}int t2=Y[aty(t1)];set1(b,t2);}
{{u64 q=((i64)1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{u32 t1=r1;{u32&r=t1;r=(r+0x5)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=y1;{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;a=(i64)(t1)<<32;}
if((fz==0||(fz<0)!=fv))goto L1dd1;
{bool c=(sx(n4)>>0&1)==0;if(c)goto L1da4;}
{{u64 q=((i64)1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{u32 t1=r0;{u32&r=t1;r=(r+0x47)&0xffffff;}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)2<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)==fv)goto L1d9f;
{a=((i64)y1<<32);}
{{u64 q=((i64)1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
L1d9f:;{u32 t1=r0;{u32&r=t1;r=(r+0x4a)&0xffffff;}int t2=Y[aty(t1)];r5=(t2)&0xffffff;}
{r5=(r5+1)&0xffffff;fz=fe=b;fv=0;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
goto L1dc9;
L1da4:;{b=0;fz=fe=0;fv=0;}
goto L1dcd;
L1da6:;{u32 t1=r0;{u32&r=t1;r=(r+0x47)&0xffffff;}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{u32 t1=r0;{u32&r=t1;r=(r+0x43)&0xffffff;}int t2=Y[aty(t1)];x0=t2;}
{int t1=sx(a>>32);u32 t2=r0;{u32&r=t2;r=(r+0x47)&0xffffff;}Y[toy(t2)]=t1;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)==fv)goto L1db1;
{{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)==fv)goto L1dd5;
L1db1:;{u32 t1=r0;{u32&r=t1;r=(r+0x46)&0xffffff;}int t2=Y[aty(t1)];b=(i64)(t2)<<32;}
{a=((i64)x0<<32);}
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{{u64 q=((i64)1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
if(fz>=0)goto L1dd1;
{bool c=(sx(n4)>>0&1)==0;if(c)goto L1dcc;}
{u32 t1=r0;{u32&r=t1;r=(r+0x47)&0xffffff;}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)2<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{{u64 q=((i64)1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{u32 t1=r0;{u32&r=t1;r=(r+0x43)&0xffffff;}int t2=Y[aty(t1)];x0=t2;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)!=fv)goto L1dc4;
{a=((i64)x0<<32);}
{{u64 q=((i64)1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
L1dc4:;{u32 t1=r0;{u32&r=t1;r=(r+0x4a)&0xffffff;}int t2=Y[aty(t1)];r5=(t2)&0xffffff;}
{u32 t1=r1;{u32&r=t1;r=(r+0x5)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{r5=(r5+1)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz!=0&&(fz<0)==fv)){b=((i64)x0<<32);}
L1dc9:;{int t1=sx(r5);u32 t2=r0;{u32&r=t2;r=(r+0x4a)&0xffffff;}Y[toy(t2)]=t1;}
goto L1dcd;
L1dcc:;{u32 t1=r1;{u32&r=t1;r=(r+0x5)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
L1dcd:;{n0=(69)&0xffffff;}
{bool c=(sx(n4)>>1&1)==0;if(c)goto L1dd1;}
{u32 t1=r0;{u32&r=t1;r=(r+n0)&0xffffff;}int v=Y[aty(t1)];fc=v>>1&1;Y[toy(t1)]=sx(v|0x2);}
L1dd1:;{int t1=sx(a>>32);u32 t2=r0;{u32&r=t2;r=(r+0x47)&0xffffff;}Y[toy(t2)]=t1;}
{int t1=sx(b>>32);u32 t2=r0;{u32&r=t2;r=(r+0x46)&0xffffff;}Y[toy(t2)]=t1;}
L1dd5:;{u32 t1=r0;{u32&r=t1;r=(r+0x4d)&0xffffff;}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{fz=fe=a;fv=0;x0=0;}
if(fz==0)goto L1ddd;
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x45)&0xffffff;}Y[toy(t2)]=t1;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x4d)&0xffffff;}Y[toy(t2)]=t1;}
L1ddd:;{u32 t1=r0;{u32&r=t1;r=(r+0x41)&0xffffff;}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)2<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0)goto L1df0;
{u32 t1=r0;{u32&r=t1;r=(r+0x45)&0xffffff;}int t2=Y[aty(t1)];x0=t2;}
{set1(a,3);}
{set1(a,(int)(a>>32)&(x0));fz=sx(a>>32);fv=0;}
{{u64 q=((i64)3<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0)goto L1ded;
{int t1=x0;b=0;fz=fe=0;fv=0;a=(i64)(t1)<<32;}
{{u64 q=((i64)3<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0)goto L1d45;
{int t1=lim(b);u32 t2=r0;{u32&r=t2;r=(r+0x45)&0xffffff;}Y[toy(t2)]=t1;}
goto L1df0;
L1ded:;{int v=x0;fc=v>>3&1;x0=sx(v&~0x8);}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x45)&0xffffff;}Y[toy(t2)]=t1;}
L1df0:;{int t1=X[atx(r2)];a=(i64)(t1)<<32;}
{set1(a,(int)(a>>32)&(112));fz=sx(a>>32);fv=0;}
{{u64 q=((i64)96<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
{int t1=sx(a>>32);y0=t1;}
if(fz==0)goto L1dfa;
{u32 t1=r1;{u32&r=t1;r=(r+0x4)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)43<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0)goto L1e09;
L1dfa:;{u32 t1=r0;{u32&r=t1;r=(r+0x44)&0xffffff;}int t2=Y[aty(t1)];x1=t2;}
{u32 t1=r0;{u32&r=t1;r=(r+0x30)&0xffffff;}r7=((int)t1)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x52)&0xffffff;}int t2=Y[aty(t1)];x0=t2;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;a=(i64)(t2)<<32;}
{{u32 s=(a>>32)&0xffffff;int n=16;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;}
lc1e01=x1&0xffffff;if(!lc1e01)goto L1e09;
L1e03:;{{u32 s=(a>>32)&0xffffff;int n=8;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;}
{set1(a,(int)(a>>32)|(x0));fz=sx(a>>32);fv=0;}
{SPILL;f_1c88(S);FILL;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;a=(i64)(t2)<<32;}
{{u32 s=(a>>32)&0xffffff;int n=16;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;} E1e01:if(--lc1e01>0)goto L1e03;
L1e09:;{int v=X[0x6];fc=v>>5&1;X[0x6]=sx(v&~0x20);}
{int v=X[atx(r2)];fc=v>>3&1;}
if(!fc)goto L1e0d;
{int v=X[0x6];fc=v>>5&1;X[0x6]=sx(v|0x20);}
L1e0d:;{a=((i64)y0<<32);}
{{u64 q=((i64)112<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0)goto L1e19;
{u32 t1=r0;{u32&r=t1;r=(r+0x43)&0xffffff;}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{int t1=X[0x11];{u64 q=((i64)y1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t1;}
{int t1=sx(a>>32);x1=t1;}
{a=((i64)(x0&0xffffff)*(i64)(x1&0xffffff)<<9);fv=0;fz=fe=a;}
{{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)y1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
goto L1e50;
L1e19:;{{u64 q=((i64)96<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0)goto L1e2b;
{int t1=X[atx(r2)];b=(i64)(t1)<<32;}
{set1(b,(int)(b>>32)&(7));fz=sx(b>>32);fv=0;}
{int t1=sx(b>>32);n6=(t1)&0xffffff;}
{int t1=y1;a=((i64)y1<<32);r6=(t1)&0xffffff;}
L1e20:;{int t1=sx(n6);x1=t1;}
{int t1=sx(n5);y1=t1;}
{r6=(r6+1)&0xffffff;}
{SPILL;f_1c05(S);FILL;}
{int t1=sx(r6);a=(i64)(t1)<<32;}
{u32 t1=r0;{u32&r=t1;r=(r+0x43)&0xffffff;}int t2=Y[aty(t1)];x0=t2;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)!=fv)goto L1e20;
SPILL;return;
L1e2b:;{int t1=y1;set1(b,t1);}
{{u64 q=((i64)48<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0)goto L1e4f;
{{u64 q=((i64)80<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0)goto L1e3d;
{int t1=X[atx(r2)];a=((i64)y1<<32);b=(i64)(t1)<<32;}
{set1(b,(int)(b>>32)&(7));fz=sx(b>>32);fv=0;}
{int t1=sx(n5);y1=t1;}
{int t1=sx(b>>32);x1=t1;}
{int t1=sx(r2);r6=(t1)&0xffffff;}
{SPILL;f_1c05(S);FILL;}
{int t1=sx(r6);r2=(t1)&0xffffff;}
L1e39:;{u32 t1=r0;{u32&r=t1;r=(r+0x43)&0xffffff;}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
goto L1e50;
L1e3d:;{{u64 q=((i64)64<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0)goto L1e39;
{{u64 q=((i64)32<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
{u32 t1=r0;{u32&r=t1;r=(r+0x47)&0xffffff;}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
if(fz!=0)goto L1e50;
{u32 t1=r0;{u32&r=t1;r=(r+0x43)&0xffffff;}int t2=Y[aty(t1)];b=(i64)(t2)<<32;}
{{u64 q=((i64)1<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if(fz!=0)goto L1e50;
{SPILL;f_1e50(S);FILL;}
{u32 t1=r0;{u32&r=t1;r=(r+0x47)&0xffffff;}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{int t1=sx(a>>32);u32 t2=r0;{u32&r=t2;r=(r+0x47)&0xffffff;}Y[toy(t2)]=t1;}
SPILL;return;
L1e4f:;{a=((i64)y1<<32);}
L1e50:;{int t1=X[atx(r2)];b=(i64)(t1)<<32;}
{set1(b,(int)(b>>32)&(7));fz=sx(b>>32);fv=0;}
{int t1=sx(n5);y1=t1;}
{int t1=sx(b>>32);x1=t1;}
goto L1c05;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r6=r6;S.r7=r7;S.n0=n0;S.n1=n1;S.n2=n2;S.n3=n3;S.n4=n4;S.n5=n5;S.n6=n6;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m6=m6;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r6=S.r6;r7=S.r7;n0=S.n0;n1=S.n1;n2=S.n2;n3=S.n3;n4=S.n4;n5=S.n5;n6=S.n6;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m6=S.m6;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_1d46(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r6=S.r6;u32 r7=S.r7;u32 n0=S.n0;u32 n1=S.n1;u32 n2=S.n2;u32 n3=S.n3;u32 n4=S.n4;u32 n5=S.n5;u32 n6=S.n6;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m6=S.m6;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc1b32=0;int lc1e01=0;
goto L1d46;
L1b2b:;{u32 t1=r0;{u32&r=t1;r=(r+0x44)&0xffffff;}int t2=Y[aty(t1)];x0=t2;}
{u32 t1=r0;{u32&r=t1;r=(r+0x30)&0xffffff;}r7=((int)t1)&0xffffff;}
{int t1=Y[0x1ce5];b=0;fz=fe=0;fv=0;x1=t1;}
{set1(b,~(int)(b>>32));fz=sx(b>>32);fv=0;y0=65535;}
lc1b32=x0&0xffffff;if(!lc1b32)goto L1b3a;
L1b34:;{int t1=Y[aty(r7)];a=(i64)(t1)<<32;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;r1=(t2)&0xffffff;}
{set1(a,(int)(a>>32)&(y0));fz=sx(a>>32);fv=0;}
{int t1=sx(a>>32);a=(i64)(t1)<<32;}
{{u64 q=b;fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)!=fv){b=a;r2=r1;} E1b32:if(--lc1b32>0)goto L1b34;
L1b3a:;{int t1=sx(r2);a=(i64)(t1)<<32;}
{set1(a,(int)(a>>32)&(y0));fz=sx(a>>32);fv=0;}
{int t1=sx(a>>32);u32 t2=r0;{u32&r=t2;r=(r+0x4c)&0xffffff;}Y[toy(t2)]=t1;}
SPILL;return;
L1b58:;{int t1=sx(a>>32);a=0;fz=fe=0;fv=0;r3=(t1)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x44)&0xffffff;}int t2=Y[aty(t1)];b=(i64)(t2)<<32;}
{{u64 q=((i64)16<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz<0)==fv){SPILL;f_1b3f(S);FILL;}
{u32 t1=r0;{u32&r=t1;r=(r+0x44)&0xffffff;}int t2=Y[aty(t1)];x0=t2;}
{int t1=sx(r0);b=0;fz=fe=0;fv=0;a=(i64)(t1)<<32;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;set1(b,1);}
{int t1=sx(a>>32);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r1=(t1)&0xffffff;}
{int t1=sx(b>>32);u32 t2=r0;{u32&r=t2;r=(r+0x44)&0xffffff;}Y[toy(t2)]=t1;}
{int t1=sx(r3);u32 t2=r1;{u32&r=t2;r=(r+0x30)&0xffffff;}Y[toy(t2)]=t1;}
goto L1b2b;
L1c05:;{u32 t1=r0;{u32&r=t1;r=(r+0x40)&0xffffff;}int t2=Y[aty(t1)];r1=(t2)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x43)&0xffffff;}int t2=Y[aty(t1)];b=(i64)(t2)<<32;}
{{u64 q=((i64)1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{x0=15;}
{int t1=x1;{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;n4=(t1)&0xffffff;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=lim(b);fv=b==INT64_MIN;b=(i64)(0-(u64)b);fz=fe=b;x1=t1;}
{{u64 q=a;b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{int t1=sx(b>>32);x0=t1;}
{u32 t1=r1;{u32&r=t1;r=(r+0x7)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{int t1=sx(a>>32);fz=fe=b;fv=0;n0=(t1)&0xffffff;}
if(fz==0)goto L1c45;
L1c14:;{{u64 q=((i64)1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
if(fz!=0)goto L1c1c;
{u32 t1=r0;{u32&r=t1;r=(r+0x43)&0xffffff;}int t2=Y[aty(t1)];b=(i64)(t2)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{{u64 q=((i64)1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{int t1=sx(b>>32);n0=(t1)&0xffffff;}
goto L1c45;
L1c1c:;{{u64 q=((i64)1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
if(fz!=0)goto L1c2e;
{u32 t1=r0;{u32&r=t1;r=(r+0x43)&0xffffff;}int t2=Y[aty(t1)];r4=(t2)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x10)&0xffffff;}r3=((int)t1)&0xffffff;}
L1c21:;{r4=(r4-1)&0xffffff;a=0;fz=fe=0;fv=0;}
{b=((i64)x0<<32);y0=-1;}
{bool c=(sx(r4)>>23&1);if(c)goto L1c2c;}
L1c26:;{u32 t1=r3;int t2=Y[aty(t1)];r3=(r3+1)&0xffffff;a=(i64)(t2)<<32;}
{r4=(r4-1)&0xffffff;{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)==fv){{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
if(fz<0)goto L1c2c;
{bool c=(sx(r4)>>23&1)==0;if(c)goto L1c26;}
L1c2c:;{int t1=sx(a>>32);n0=(t1)&0xffffff;}
goto L1c45;
L1c2e:;{{u64 q=((i64)1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
if(fz!=0)goto L1c37;
{u32 t1=r0;{u32&r=t1;r=(r+0xf)&0xffffff;}r3=((int)t1)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x43)&0xffffff;}int t2=Y[aty(t1)];b=(i64)(t2)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{int t1=sx(b>>32);n3=(t1)&0xffffff;}
{u32 t1=r3;{u32&r=t1;r=(r+n3)&0xffffff;}int t2=Y[aty(t1)];n0=(t2)&0xffffff;}
goto L1c45;
L1c37:;{{u64 q=((i64)1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
if(fz!=0)goto L1c3d;
{u32 t1=r0;{u32&r=t1;r=(r+0x43)&0xffffff;}int t2=Y[aty(t1)];r4=(t2)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x20)&0xffffff;}r3=((int)t1)&0xffffff;}
goto L1c21;
L1c3d:;{{u64 q=((i64)1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
if(fz!=0)goto L1c14;
{u32 t1=r0;{u32&r=t1;r=(r+0x1f)&0xffffff;}r3=((int)t1)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x43)&0xffffff;}int t2=Y[aty(t1)];b=(i64)(t2)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{int t1=sx(b>>32);n3=(t1)&0xffffff;}
{u32 t1=r3;{u32&r=t1;r=(r+n3)&0xffffff;}int t2=Y[aty(t1)];n0=(t2)&0xffffff;}
L1c45:;{u32 t1=r0;{u32&r=t1;r=(r+n0)&0xffffff;}int t2=Y[aty(t1)];set0(a,t2);}
{u32 t1=r0;{u32&r=t1;r=(r+0x46)&0xffffff;}int t2=Y[aty(t1)];x0=t2;}
{fv=__builtin_add_overflow(a,((i64)x0*1536<<9),&a);fz=fe=a;}
{{i64 s=a;int n=24;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
goto L1c4f;
L1c4d:;{{u64 q=((i64)3072<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
L1c4f:;{bool c=(sx(a>>32)>>15&1);if(c)goto L1c4d;}
{int t1=sx(a>>32);b=0;fz=fe=0;fv=0;y0=t1;}
{set1(b,127);}
{int t1=sx(b>>32);set1(b,(int)(b>>32)&(y0));fz=sx(b>>32);fv=0;x1=t1;}
{u32 t1=r1;{u32&r=t1;r=(r+0x8)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{r4=(7389)&0xffffff;}
{{u64 q=((i64)2<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz==0||(fz<0)!=fv))goto L1c5c;
{{u64 q=((i64)2<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{{i64 s=a;int n=5;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
goto L1c63;
L1c5c:;{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
if(fz<0)goto L1c63;
{u32 t1=r0;{u32&r=t1;r=(r+0x50)&0xffffff;}int t2=Y[aty(t1)];b=(i64)(t2)<<32;}
{u32 t1=r0;{u32&r=t1;r=(r+0x4f)&0xffffff;}int t2=Y[aty(t1)];x0=t2;}
if(fz!=0){b=((i64)x0<<32);}
L1c63:;{u32 t1=r4;{u32&r=t1;r=(r+n4)&0xffffff;}int t2=Y[aty(t1)];x0=t2;}
{int t1=x1;{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;a=(i64)(t1)<<32;}
if(fz<0)goto L1c93;
{{u64 q=((i64)x1<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz<0)==fv){b=((i64)x1<<32);}
{set1(a,~(int)(a>>32));fz=sx(a>>32);fv=0;}
{set1(a,(int)(a>>32)&(y0));fz=sx(a>>32);fv=0;}
{int t1=Y[0x1ce5];{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t1)<<32;}
{{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{{i64 s=b;int n=16;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{int t1=sx(a>>32);set1(b,t1);}
{{u32 s=(b>>32)&0xffffff;int n=8;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;}
{{i64 s=b;int n=16;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{u32 t1=r0;{u32&r=t1;r=(r+0x30)&0xffffff;}n3=((int)t1)&0xffffff;}
{int t1=sx(a>>32);X[0x0]=t1;}
{int t1=sx(b>>32);Y[0x0]=t1;}
{r3=(0)&0xffffff;}
goto L1c7f;
L1c76:;{u32 t1=r3;{u32&r=t1;r=(r+n3)&0xffffff;}int t2=Y[aty(t1)];b=(i64)(t2)<<32;}
{int t1=X[0x0];y0=t1;}
{{u32 s=(b>>32)&0xffffff;int n=8;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;}
{int t1=sx(r3);set1(b,(int)(b>>32)^(y0));fz=sx(b>>32);fv=0;a=(i64)(t1)<<32;}
{set1(b,(int)(b>>32)&(65280));fz=sx(b>>32);fv=0;}
if(fz==0){SPILL;f_1b3f(S);FILL;}
{r3=(r3+1)&0xffffff;}
L1c7f:;{u32 t1=r0;{u32&r=t1;r=(r+0x44)&0xffffff;}int t2=Y[aty(t1)];y0=t2;}
{int t1=sx(r3);a=(i64)(t1)<<32;}
{int t1=X[0x0],t2=Y[0x0];{u64 q=((i64)y0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;a=(i64)(t1)<<32;b=(i64)(t2)<<32;}
if((fz<0)!=fv)goto L1c76;
{SPILL;f_1c88(S);FILL;}
{a=b;}
goto L1b58;
L1c93:;SPILL;return;
L1d45:;SPILL;return;
L1d46:;{u32 t1=r2;{u32&r=t1;r=(r+n2)&0xffffff;}int t2=X[atx(t1)];b=((i64)x0<<32);a=(i64)(t2)<<32;}
{set1(a,(int)(a>>32)&(112));fz=sx(a>>32);fv=0;}
if(fz==0)goto L1d51;
{u32 t1=r1;{u32&r=t1;r=(r+0x4)&0xffffff;}int t2=X[atx(t1)];n4=(t2)&0xffffff;}
{{u32 s=(a>>32)&0xffffff;int n=2;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;}
{u32 t1=r4;{u32&r=t1;r=(r+n4)&0xffffff;}int t2=Y[aty(t1)];b=(i64)(t2)<<32;}
{{u64 q=a;b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;set1(a,16);}
{{u64 q=a;fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;set1(a,1);}
{if(a>=b){b=a;fc=0;}else fc=1;}
L1d51:;{u32 t1=r1;{u32&r=t1;r=(r+0x6)&0xffffff;}int t2=X[atx(t1)];n4=(t2)&0xffffff;}
{int t1=sx(b>>32);b=0;fz=fe=0;fv=0;n5=(t1)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x4a)&0xffffff;}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{bool c=(sx(n4)>>1&1);if(c)goto L1d5e;}
{bool c=(sx(n4)>>0&1);if(c)goto L1d5c;}
{set1(b,2);}
goto L1d7a;
L1d5c:;{set1(b,6);}
goto L1d7a;
L1d5e:;{bool c=(sx(n4)>>0&1);if(c)goto L1d6d;}
{b=0;fz=fe=0;fv=0;n1=(1)&0xffffff;}
{fz=fe=a;fv=0;set1(b,1);}
if(fz==0){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
if(fz==0)goto L1d66;
{{u64 q=((i64)3<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0)goto L1d69;
L1d66:;{int t1=sx(n1);u32 t2=r0;{u32&r=t2;r=(r+0x4a)&0xffffff;}Y[toy(t2)]=t1;}
goto L1d7a;
L1d69:;{bool c=(sx(a>>32)>>1&1)==0;if(c)goto L1d7a;}
{set1(b,(int)(b>>32)|(6));fz=sx(b>>32);fv=0;}
goto L1d7a;
L1d6d:;{fz=fe=a;fv=0;set1(b,1);}
if(fz==0){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
if(fz==0)goto L1d73;
{{u64 q=((i64)3<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0)goto L1d76;
L1d73:;{set1(a,1);}
{int t1=sx(a>>32);u32 t2=r0;{u32&r=t2;r=(r+0x4a)&0xffffff;}Y[toy(t2)]=t1;}
L1d76:;{set1(a,(int)(a>>32)&(3));fz=sx(a>>32);fv=0;}
{set1(a,(int)(a>>32)^(3));fz=sx(a>>32);fv=0;}
{{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;}
{{u64 q=a;b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
L1d7a:;{int t1=X[atx(r2)];a=(i64)(t1)<<32;}
{set1(a,(int)(a>>32)&(112));fz=sx(a>>32);fv=0;}
{{u64 q=((i64)32<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0)goto L1d80;
{set1(b,(int)(b>>32)^(4));fz=sx(b>>32);fv=0;}
L1d80:;{int t1=sx(b>>32);n4=(t1)&0xffffff;}
{bool c=(sx(b>>32)>>2&1);if(c)goto L1da6;}
{set1(a,1);}
{u32 t1=r0;{u32&r=t1;r=(r+0x47)&0xffffff;}int t2=Y[aty(t1)];x0=t2;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{u32 t1=r0;{u32&r=t1;r=(r+0x43)&0xffffff;}int t2=Y[aty(t1)];x0=t2;}
{int t1=sx(a>>32);u32 t2=r0;{u32&r=t2;r=(r+0x47)&0xffffff;}Y[toy(t2)]=t1;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)==fv)goto L1d8f;
{{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)==fv)goto L1dd5;
L1d8f:;{u32 t1=r0;{u32&r=t1;r=(r+0x46)&0xffffff;}int t2=Y[aty(t1)];set1(b,t2);}
{{u64 q=((i64)1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{u32 t1=r1;{u32&r=t1;r=(r+0x5)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=y1;{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;a=(i64)(t1)<<32;}
if((fz==0||(fz<0)!=fv))goto L1dd1;
{bool c=(sx(n4)>>0&1)==0;if(c)goto L1da4;}
{{u64 q=((i64)1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{u32 t1=r0;{u32&r=t1;r=(r+0x47)&0xffffff;}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)2<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)==fv)goto L1d9f;
{a=((i64)y1<<32);}
{{u64 q=((i64)1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
L1d9f:;{u32 t1=r0;{u32&r=t1;r=(r+0x4a)&0xffffff;}int t2=Y[aty(t1)];r5=(t2)&0xffffff;}
{r5=(r5+1)&0xffffff;fz=fe=b;fv=0;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
goto L1dc9;
L1da4:;{b=0;fz=fe=0;fv=0;}
goto L1dcd;
L1da6:;{u32 t1=r0;{u32&r=t1;r=(r+0x47)&0xffffff;}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{u32 t1=r0;{u32&r=t1;r=(r+0x43)&0xffffff;}int t2=Y[aty(t1)];x0=t2;}
{int t1=sx(a>>32);u32 t2=r0;{u32&r=t2;r=(r+0x47)&0xffffff;}Y[toy(t2)]=t1;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)==fv)goto L1db1;
{{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)==fv)goto L1dd5;
L1db1:;{u32 t1=r0;{u32&r=t1;r=(r+0x46)&0xffffff;}int t2=Y[aty(t1)];b=(i64)(t2)<<32;}
{a=((i64)x0<<32);}
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{{u64 q=((i64)1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
if(fz>=0)goto L1dd1;
{bool c=(sx(n4)>>0&1)==0;if(c)goto L1dcc;}
{u32 t1=r0;{u32&r=t1;r=(r+0x47)&0xffffff;}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)2<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{{u64 q=((i64)1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{u32 t1=r0;{u32&r=t1;r=(r+0x43)&0xffffff;}int t2=Y[aty(t1)];x0=t2;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)!=fv)goto L1dc4;
{a=((i64)x0<<32);}
{{u64 q=((i64)1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
L1dc4:;{u32 t1=r0;{u32&r=t1;r=(r+0x4a)&0xffffff;}int t2=Y[aty(t1)];r5=(t2)&0xffffff;}
{u32 t1=r1;{u32&r=t1;r=(r+0x5)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{r5=(r5+1)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz!=0&&(fz<0)==fv)){b=((i64)x0<<32);}
L1dc9:;{int t1=sx(r5);u32 t2=r0;{u32&r=t2;r=(r+0x4a)&0xffffff;}Y[toy(t2)]=t1;}
goto L1dcd;
L1dcc:;{u32 t1=r1;{u32&r=t1;r=(r+0x5)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
L1dcd:;{n0=(69)&0xffffff;}
{bool c=(sx(n4)>>1&1)==0;if(c)goto L1dd1;}
{u32 t1=r0;{u32&r=t1;r=(r+n0)&0xffffff;}int v=Y[aty(t1)];fc=v>>1&1;Y[toy(t1)]=sx(v|0x2);}
L1dd1:;{int t1=sx(a>>32);u32 t2=r0;{u32&r=t2;r=(r+0x47)&0xffffff;}Y[toy(t2)]=t1;}
{int t1=sx(b>>32);u32 t2=r0;{u32&r=t2;r=(r+0x46)&0xffffff;}Y[toy(t2)]=t1;}
L1dd5:;{u32 t1=r0;{u32&r=t1;r=(r+0x4d)&0xffffff;}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{fz=fe=a;fv=0;x0=0;}
if(fz==0)goto L1ddd;
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x45)&0xffffff;}Y[toy(t2)]=t1;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x4d)&0xffffff;}Y[toy(t2)]=t1;}
L1ddd:;{u32 t1=r0;{u32&r=t1;r=(r+0x41)&0xffffff;}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)2<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0)goto L1df0;
{u32 t1=r0;{u32&r=t1;r=(r+0x45)&0xffffff;}int t2=Y[aty(t1)];x0=t2;}
{set1(a,3);}
{set1(a,(int)(a>>32)&(x0));fz=sx(a>>32);fv=0;}
{{u64 q=((i64)3<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0)goto L1ded;
{int t1=x0;b=0;fz=fe=0;fv=0;a=(i64)(t1)<<32;}
{{u64 q=((i64)3<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0)goto L1d45;
{int t1=lim(b);u32 t2=r0;{u32&r=t2;r=(r+0x45)&0xffffff;}Y[toy(t2)]=t1;}
goto L1df0;
L1ded:;{int v=x0;fc=v>>3&1;x0=sx(v&~0x8);}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x45)&0xffffff;}Y[toy(t2)]=t1;}
L1df0:;{int t1=X[atx(r2)];a=(i64)(t1)<<32;}
{set1(a,(int)(a>>32)&(112));fz=sx(a>>32);fv=0;}
{{u64 q=((i64)96<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
{int t1=sx(a>>32);y0=t1;}
if(fz==0)goto L1dfa;
{u32 t1=r1;{u32&r=t1;r=(r+0x4)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)43<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0)goto L1e09;
L1dfa:;{u32 t1=r0;{u32&r=t1;r=(r+0x44)&0xffffff;}int t2=Y[aty(t1)];x1=t2;}
{u32 t1=r0;{u32&r=t1;r=(r+0x30)&0xffffff;}r7=((int)t1)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x52)&0xffffff;}int t2=Y[aty(t1)];x0=t2;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;a=(i64)(t2)<<32;}
{{u32 s=(a>>32)&0xffffff;int n=16;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;}
lc1e01=x1&0xffffff;if(!lc1e01)goto L1e09;
L1e03:;{{u32 s=(a>>32)&0xffffff;int n=8;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;}
{set1(a,(int)(a>>32)|(x0));fz=sx(a>>32);fv=0;}
{SPILL;f_1c88(S);FILL;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;a=(i64)(t2)<<32;}
{{u32 s=(a>>32)&0xffffff;int n=16;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;} E1e01:if(--lc1e01>0)goto L1e03;
L1e09:;{int v=X[0x6];fc=v>>5&1;X[0x6]=sx(v&~0x20);}
{int v=X[atx(r2)];fc=v>>3&1;}
if(!fc)goto L1e0d;
{int v=X[0x6];fc=v>>5&1;X[0x6]=sx(v|0x20);}
L1e0d:;{a=((i64)y0<<32);}
{{u64 q=((i64)112<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0)goto L1e19;
{u32 t1=r0;{u32&r=t1;r=(r+0x43)&0xffffff;}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{int t1=X[0x11];{u64 q=((i64)y1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t1;}
{int t1=sx(a>>32);x1=t1;}
{a=((i64)(x0&0xffffff)*(i64)(x1&0xffffff)<<9);fv=0;fz=fe=a;}
{{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)y1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
goto L1e50;
L1e19:;{{u64 q=((i64)96<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0)goto L1e2b;
{int t1=X[atx(r2)];b=(i64)(t1)<<32;}
{set1(b,(int)(b>>32)&(7));fz=sx(b>>32);fv=0;}
{int t1=sx(b>>32);n6=(t1)&0xffffff;}
{int t1=y1;a=((i64)y1<<32);r6=(t1)&0xffffff;}
L1e20:;{int t1=sx(n6);x1=t1;}
{int t1=sx(n5);y1=t1;}
{r6=(r6+1)&0xffffff;}
{SPILL;f_1c05(S);FILL;}
{int t1=sx(r6);a=(i64)(t1)<<32;}
{u32 t1=r0;{u32&r=t1;r=(r+0x43)&0xffffff;}int t2=Y[aty(t1)];x0=t2;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)!=fv)goto L1e20;
SPILL;return;
L1e2b:;{int t1=y1;set1(b,t1);}
{{u64 q=((i64)48<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0)goto L1e4f;
{{u64 q=((i64)80<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0)goto L1e3d;
{int t1=X[atx(r2)];a=((i64)y1<<32);b=(i64)(t1)<<32;}
{set1(b,(int)(b>>32)&(7));fz=sx(b>>32);fv=0;}
{int t1=sx(n5);y1=t1;}
{int t1=sx(b>>32);x1=t1;}
{int t1=sx(r2);r6=(t1)&0xffffff;}
{SPILL;f_1c05(S);FILL;}
{int t1=sx(r6);r2=(t1)&0xffffff;}
L1e39:;{u32 t1=r0;{u32&r=t1;r=(r+0x43)&0xffffff;}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
goto L1e50;
L1e3d:;{{u64 q=((i64)64<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0)goto L1e39;
{{u64 q=((i64)32<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
{u32 t1=r0;{u32&r=t1;r=(r+0x47)&0xffffff;}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
if(fz!=0)goto L1e50;
{u32 t1=r0;{u32&r=t1;r=(r+0x43)&0xffffff;}int t2=Y[aty(t1)];b=(i64)(t2)<<32;}
{{u64 q=((i64)1<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if(fz!=0)goto L1e50;
{SPILL;f_1e50(S);FILL;}
{u32 t1=r0;{u32&r=t1;r=(r+0x47)&0xffffff;}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{int t1=sx(a>>32);u32 t2=r0;{u32&r=t2;r=(r+0x47)&0xffffff;}Y[toy(t2)]=t1;}
SPILL;return;
L1e4f:;{a=((i64)y1<<32);}
L1e50:;{int t1=X[atx(r2)];b=(i64)(t1)<<32;}
{set1(b,(int)(b>>32)&(7));fz=sx(b>>32);fv=0;}
{int t1=sx(n5);y1=t1;}
{int t1=sx(b>>32);x1=t1;}
goto L1c05;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r6=r6;S.r7=r7;S.n0=n0;S.n3=n3;S.n4=n4;S.n5=n5;S.n6=n6;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m6=m6;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r6=S.r6;r7=S.r7;n0=S.n0;n3=S.n3;n4=S.n4;n5=S.n5;n6=S.n6;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m6=S.m6;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_1d6d(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r6=S.r6;u32 r7=S.r7;u32 n0=S.n0;u32 n3=S.n3;u32 n4=S.n4;u32 n5=S.n5;u32 n6=S.n6;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m6=S.m6;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc1b32=0;int lc1e01=0;
goto L1d6d;
L1b2b:;{u32 t1=r0;{u32&r=t1;r=(r+0x44)&0xffffff;}int t2=Y[aty(t1)];x0=t2;}
{u32 t1=r0;{u32&r=t1;r=(r+0x30)&0xffffff;}r7=((int)t1)&0xffffff;}
{int t1=Y[0x1ce5];b=0;fz=fe=0;fv=0;x1=t1;}
{set1(b,~(int)(b>>32));fz=sx(b>>32);fv=0;y0=65535;}
lc1b32=x0&0xffffff;if(!lc1b32)goto L1b3a;
L1b34:;{int t1=Y[aty(r7)];a=(i64)(t1)<<32;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;r1=(t2)&0xffffff;}
{set1(a,(int)(a>>32)&(y0));fz=sx(a>>32);fv=0;}
{int t1=sx(a>>32);a=(i64)(t1)<<32;}
{{u64 q=b;fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)!=fv){b=a;r2=r1;} E1b32:if(--lc1b32>0)goto L1b34;
L1b3a:;{int t1=sx(r2);a=(i64)(t1)<<32;}
{set1(a,(int)(a>>32)&(y0));fz=sx(a>>32);fv=0;}
{int t1=sx(a>>32);u32 t2=r0;{u32&r=t2;r=(r+0x4c)&0xffffff;}Y[toy(t2)]=t1;}
SPILL;return;
L1b58:;{int t1=sx(a>>32);a=0;fz=fe=0;fv=0;r3=(t1)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x44)&0xffffff;}int t2=Y[aty(t1)];b=(i64)(t2)<<32;}
{{u64 q=((i64)16<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz<0)==fv){SPILL;f_1b3f(S);FILL;}
{u32 t1=r0;{u32&r=t1;r=(r+0x44)&0xffffff;}int t2=Y[aty(t1)];x0=t2;}
{int t1=sx(r0);b=0;fz=fe=0;fv=0;a=(i64)(t1)<<32;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;set1(b,1);}
{int t1=sx(a>>32);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r1=(t1)&0xffffff;}
{int t1=sx(b>>32);u32 t2=r0;{u32&r=t2;r=(r+0x44)&0xffffff;}Y[toy(t2)]=t1;}
{int t1=sx(r3);u32 t2=r1;{u32&r=t2;r=(r+0x30)&0xffffff;}Y[toy(t2)]=t1;}
goto L1b2b;
L1c05:;{u32 t1=r0;{u32&r=t1;r=(r+0x40)&0xffffff;}int t2=Y[aty(t1)];r1=(t2)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x43)&0xffffff;}int t2=Y[aty(t1)];b=(i64)(t2)<<32;}
{{u64 q=((i64)1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{x0=15;}
{int t1=x1;{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;n4=(t1)&0xffffff;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=lim(b);fv=b==INT64_MIN;b=(i64)(0-(u64)b);fz=fe=b;x1=t1;}
{{u64 q=a;b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{int t1=sx(b>>32);x0=t1;}
{u32 t1=r1;{u32&r=t1;r=(r+0x7)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{int t1=sx(a>>32);fz=fe=b;fv=0;n0=(t1)&0xffffff;}
if(fz==0)goto L1c45;
L1c14:;{{u64 q=((i64)1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
if(fz!=0)goto L1c1c;
{u32 t1=r0;{u32&r=t1;r=(r+0x43)&0xffffff;}int t2=Y[aty(t1)];b=(i64)(t2)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{{u64 q=((i64)1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{int t1=sx(b>>32);n0=(t1)&0xffffff;}
goto L1c45;
L1c1c:;{{u64 q=((i64)1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
if(fz!=0)goto L1c2e;
{u32 t1=r0;{u32&r=t1;r=(r+0x43)&0xffffff;}int t2=Y[aty(t1)];r4=(t2)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x10)&0xffffff;}r3=((int)t1)&0xffffff;}
L1c21:;{r4=(r4-1)&0xffffff;a=0;fz=fe=0;fv=0;}
{b=((i64)x0<<32);y0=-1;}
{bool c=(sx(r4)>>23&1);if(c)goto L1c2c;}
L1c26:;{u32 t1=r3;int t2=Y[aty(t1)];r3=(r3+1)&0xffffff;a=(i64)(t2)<<32;}
{r4=(r4-1)&0xffffff;{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)==fv){{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
if(fz<0)goto L1c2c;
{bool c=(sx(r4)>>23&1)==0;if(c)goto L1c26;}
L1c2c:;{int t1=sx(a>>32);n0=(t1)&0xffffff;}
goto L1c45;
L1c2e:;{{u64 q=((i64)1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
if(fz!=0)goto L1c37;
{u32 t1=r0;{u32&r=t1;r=(r+0xf)&0xffffff;}r3=((int)t1)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x43)&0xffffff;}int t2=Y[aty(t1)];b=(i64)(t2)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{int t1=sx(b>>32);n3=(t1)&0xffffff;}
{u32 t1=r3;{u32&r=t1;r=(r+n3)&0xffffff;}int t2=Y[aty(t1)];n0=(t2)&0xffffff;}
goto L1c45;
L1c37:;{{u64 q=((i64)1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
if(fz!=0)goto L1c3d;
{u32 t1=r0;{u32&r=t1;r=(r+0x43)&0xffffff;}int t2=Y[aty(t1)];r4=(t2)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x20)&0xffffff;}r3=((int)t1)&0xffffff;}
goto L1c21;
L1c3d:;{{u64 q=((i64)1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
if(fz!=0)goto L1c14;
{u32 t1=r0;{u32&r=t1;r=(r+0x1f)&0xffffff;}r3=((int)t1)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x43)&0xffffff;}int t2=Y[aty(t1)];b=(i64)(t2)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{int t1=sx(b>>32);n3=(t1)&0xffffff;}
{u32 t1=r3;{u32&r=t1;r=(r+n3)&0xffffff;}int t2=Y[aty(t1)];n0=(t2)&0xffffff;}
L1c45:;{u32 t1=r0;{u32&r=t1;r=(r+n0)&0xffffff;}int t2=Y[aty(t1)];set0(a,t2);}
{u32 t1=r0;{u32&r=t1;r=(r+0x46)&0xffffff;}int t2=Y[aty(t1)];x0=t2;}
{fv=__builtin_add_overflow(a,((i64)x0*1536<<9),&a);fz=fe=a;}
{{i64 s=a;int n=24;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
goto L1c4f;
L1c4d:;{{u64 q=((i64)3072<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
L1c4f:;{bool c=(sx(a>>32)>>15&1);if(c)goto L1c4d;}
{int t1=sx(a>>32);b=0;fz=fe=0;fv=0;y0=t1;}
{set1(b,127);}
{int t1=sx(b>>32);set1(b,(int)(b>>32)&(y0));fz=sx(b>>32);fv=0;x1=t1;}
{u32 t1=r1;{u32&r=t1;r=(r+0x8)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{r4=(7389)&0xffffff;}
{{u64 q=((i64)2<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz==0||(fz<0)!=fv))goto L1c5c;
{{u64 q=((i64)2<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{{i64 s=a;int n=5;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
goto L1c63;
L1c5c:;{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
if(fz<0)goto L1c63;
{u32 t1=r0;{u32&r=t1;r=(r+0x50)&0xffffff;}int t2=Y[aty(t1)];b=(i64)(t2)<<32;}
{u32 t1=r0;{u32&r=t1;r=(r+0x4f)&0xffffff;}int t2=Y[aty(t1)];x0=t2;}
if(fz!=0){b=((i64)x0<<32);}
L1c63:;{u32 t1=r4;{u32&r=t1;r=(r+n4)&0xffffff;}int t2=Y[aty(t1)];x0=t2;}
{int t1=x1;{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;a=(i64)(t1)<<32;}
if(fz<0)goto L1c93;
{{u64 q=((i64)x1<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz<0)==fv){b=((i64)x1<<32);}
{set1(a,~(int)(a>>32));fz=sx(a>>32);fv=0;}
{set1(a,(int)(a>>32)&(y0));fz=sx(a>>32);fv=0;}
{int t1=Y[0x1ce5];{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t1)<<32;}
{{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{{i64 s=b;int n=16;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{int t1=sx(a>>32);set1(b,t1);}
{{u32 s=(b>>32)&0xffffff;int n=8;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;}
{{i64 s=b;int n=16;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{u32 t1=r0;{u32&r=t1;r=(r+0x30)&0xffffff;}n3=((int)t1)&0xffffff;}
{int t1=sx(a>>32);X[0x0]=t1;}
{int t1=sx(b>>32);Y[0x0]=t1;}
{r3=(0)&0xffffff;}
goto L1c7f;
L1c76:;{u32 t1=r3;{u32&r=t1;r=(r+n3)&0xffffff;}int t2=Y[aty(t1)];b=(i64)(t2)<<32;}
{int t1=X[0x0];y0=t1;}
{{u32 s=(b>>32)&0xffffff;int n=8;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;}
{int t1=sx(r3);set1(b,(int)(b>>32)^(y0));fz=sx(b>>32);fv=0;a=(i64)(t1)<<32;}
{set1(b,(int)(b>>32)&(65280));fz=sx(b>>32);fv=0;}
if(fz==0){SPILL;f_1b3f(S);FILL;}
{r3=(r3+1)&0xffffff;}
L1c7f:;{u32 t1=r0;{u32&r=t1;r=(r+0x44)&0xffffff;}int t2=Y[aty(t1)];y0=t2;}
{int t1=sx(r3);a=(i64)(t1)<<32;}
{int t1=X[0x0],t2=Y[0x0];{u64 q=((i64)y0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;a=(i64)(t1)<<32;b=(i64)(t2)<<32;}
if((fz<0)!=fv)goto L1c76;
{SPILL;f_1c88(S);FILL;}
{a=b;}
goto L1b58;
L1c93:;SPILL;return;
L1d45:;SPILL;return;
L1d6d:;{fz=fe=a;fv=0;set1(b,1);}
if(fz==0){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
if(fz==0)goto L1d73;
{{u64 q=((i64)3<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0)goto L1d76;
L1d73:;{set1(a,1);}
{int t1=sx(a>>32);u32 t2=r0;{u32&r=t2;r=(r+0x4a)&0xffffff;}Y[toy(t2)]=t1;}
L1d76:;{set1(a,(int)(a>>32)&(3));fz=sx(a>>32);fv=0;}
{set1(a,(int)(a>>32)^(3));fz=sx(a>>32);fv=0;}
{{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;}
{{u64 q=a;b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{int t1=X[atx(r2)];a=(i64)(t1)<<32;}
{set1(a,(int)(a>>32)&(112));fz=sx(a>>32);fv=0;}
{{u64 q=((i64)32<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0)goto L1d80;
{set1(b,(int)(b>>32)^(4));fz=sx(b>>32);fv=0;}
L1d80:;{int t1=sx(b>>32);n4=(t1)&0xffffff;}
{bool c=(sx(b>>32)>>2&1);if(c)goto L1da6;}
{set1(a,1);}
{u32 t1=r0;{u32&r=t1;r=(r+0x47)&0xffffff;}int t2=Y[aty(t1)];x0=t2;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{u32 t1=r0;{u32&r=t1;r=(r+0x43)&0xffffff;}int t2=Y[aty(t1)];x0=t2;}
{int t1=sx(a>>32);u32 t2=r0;{u32&r=t2;r=(r+0x47)&0xffffff;}Y[toy(t2)]=t1;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)==fv)goto L1d8f;
{{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)==fv)goto L1dd5;
L1d8f:;{u32 t1=r0;{u32&r=t1;r=(r+0x46)&0xffffff;}int t2=Y[aty(t1)];set1(b,t2);}
{{u64 q=((i64)1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{u32 t1=r1;{u32&r=t1;r=(r+0x5)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=y1;{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;a=(i64)(t1)<<32;}
if((fz==0||(fz<0)!=fv))goto L1dd1;
{bool c=(sx(n4)>>0&1)==0;if(c)goto L1da4;}
{{u64 q=((i64)1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{u32 t1=r0;{u32&r=t1;r=(r+0x47)&0xffffff;}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)2<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)==fv)goto L1d9f;
{a=((i64)y1<<32);}
{{u64 q=((i64)1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
L1d9f:;{u32 t1=r0;{u32&r=t1;r=(r+0x4a)&0xffffff;}int t2=Y[aty(t1)];r5=(t2)&0xffffff;}
{r5=(r5+1)&0xffffff;fz=fe=b;fv=0;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
goto L1dc9;
L1da4:;{b=0;fz=fe=0;fv=0;}
goto L1dcd;
L1da6:;{u32 t1=r0;{u32&r=t1;r=(r+0x47)&0xffffff;}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{u32 t1=r0;{u32&r=t1;r=(r+0x43)&0xffffff;}int t2=Y[aty(t1)];x0=t2;}
{int t1=sx(a>>32);u32 t2=r0;{u32&r=t2;r=(r+0x47)&0xffffff;}Y[toy(t2)]=t1;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)==fv)goto L1db1;
{{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)==fv)goto L1dd5;
L1db1:;{u32 t1=r0;{u32&r=t1;r=(r+0x46)&0xffffff;}int t2=Y[aty(t1)];b=(i64)(t2)<<32;}
{a=((i64)x0<<32);}
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{{u64 q=((i64)1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
if(fz>=0)goto L1dd1;
{bool c=(sx(n4)>>0&1)==0;if(c)goto L1dcc;}
{u32 t1=r0;{u32&r=t1;r=(r+0x47)&0xffffff;}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)2<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{{u64 q=((i64)1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{u32 t1=r0;{u32&r=t1;r=(r+0x43)&0xffffff;}int t2=Y[aty(t1)];x0=t2;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)!=fv)goto L1dc4;
{a=((i64)x0<<32);}
{{u64 q=((i64)1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
L1dc4:;{u32 t1=r0;{u32&r=t1;r=(r+0x4a)&0xffffff;}int t2=Y[aty(t1)];r5=(t2)&0xffffff;}
{u32 t1=r1;{u32&r=t1;r=(r+0x5)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{r5=(r5+1)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz!=0&&(fz<0)==fv)){b=((i64)x0<<32);}
L1dc9:;{int t1=sx(r5);u32 t2=r0;{u32&r=t2;r=(r+0x4a)&0xffffff;}Y[toy(t2)]=t1;}
goto L1dcd;
L1dcc:;{u32 t1=r1;{u32&r=t1;r=(r+0x5)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
L1dcd:;{n0=(69)&0xffffff;}
{bool c=(sx(n4)>>1&1)==0;if(c)goto L1dd1;}
{u32 t1=r0;{u32&r=t1;r=(r+n0)&0xffffff;}int v=Y[aty(t1)];fc=v>>1&1;Y[toy(t1)]=sx(v|0x2);}
L1dd1:;{int t1=sx(a>>32);u32 t2=r0;{u32&r=t2;r=(r+0x47)&0xffffff;}Y[toy(t2)]=t1;}
{int t1=sx(b>>32);u32 t2=r0;{u32&r=t2;r=(r+0x46)&0xffffff;}Y[toy(t2)]=t1;}
L1dd5:;{u32 t1=r0;{u32&r=t1;r=(r+0x4d)&0xffffff;}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{fz=fe=a;fv=0;x0=0;}
if(fz==0)goto L1ddd;
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x45)&0xffffff;}Y[toy(t2)]=t1;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x4d)&0xffffff;}Y[toy(t2)]=t1;}
L1ddd:;{u32 t1=r0;{u32&r=t1;r=(r+0x41)&0xffffff;}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)2<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0)goto L1df0;
{u32 t1=r0;{u32&r=t1;r=(r+0x45)&0xffffff;}int t2=Y[aty(t1)];x0=t2;}
{set1(a,3);}
{set1(a,(int)(a>>32)&(x0));fz=sx(a>>32);fv=0;}
{{u64 q=((i64)3<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0)goto L1ded;
{int t1=x0;b=0;fz=fe=0;fv=0;a=(i64)(t1)<<32;}
{{u64 q=((i64)3<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0)goto L1d45;
{int t1=lim(b);u32 t2=r0;{u32&r=t2;r=(r+0x45)&0xffffff;}Y[toy(t2)]=t1;}
goto L1df0;
L1ded:;{int v=x0;fc=v>>3&1;x0=sx(v&~0x8);}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x45)&0xffffff;}Y[toy(t2)]=t1;}
L1df0:;{int t1=X[atx(r2)];a=(i64)(t1)<<32;}
{set1(a,(int)(a>>32)&(112));fz=sx(a>>32);fv=0;}
{{u64 q=((i64)96<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
{int t1=sx(a>>32);y0=t1;}
if(fz==0)goto L1dfa;
{u32 t1=r1;{u32&r=t1;r=(r+0x4)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)43<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0)goto L1e09;
L1dfa:;{u32 t1=r0;{u32&r=t1;r=(r+0x44)&0xffffff;}int t2=Y[aty(t1)];x1=t2;}
{u32 t1=r0;{u32&r=t1;r=(r+0x30)&0xffffff;}r7=((int)t1)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x52)&0xffffff;}int t2=Y[aty(t1)];x0=t2;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;a=(i64)(t2)<<32;}
{{u32 s=(a>>32)&0xffffff;int n=16;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;}
lc1e01=x1&0xffffff;if(!lc1e01)goto L1e09;
L1e03:;{{u32 s=(a>>32)&0xffffff;int n=8;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;}
{set1(a,(int)(a>>32)|(x0));fz=sx(a>>32);fv=0;}
{SPILL;f_1c88(S);FILL;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;a=(i64)(t2)<<32;}
{{u32 s=(a>>32)&0xffffff;int n=16;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;} E1e01:if(--lc1e01>0)goto L1e03;
L1e09:;{int v=X[0x6];fc=v>>5&1;X[0x6]=sx(v&~0x20);}
{int v=X[atx(r2)];fc=v>>3&1;}
if(!fc)goto L1e0d;
{int v=X[0x6];fc=v>>5&1;X[0x6]=sx(v|0x20);}
L1e0d:;{a=((i64)y0<<32);}
{{u64 q=((i64)112<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0)goto L1e19;
{u32 t1=r0;{u32&r=t1;r=(r+0x43)&0xffffff;}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{int t1=X[0x11];{u64 q=((i64)y1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t1;}
{int t1=sx(a>>32);x1=t1;}
{a=((i64)(x0&0xffffff)*(i64)(x1&0xffffff)<<9);fv=0;fz=fe=a;}
{{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)y1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
goto L1e50;
L1e19:;{{u64 q=((i64)96<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0)goto L1e2b;
{int t1=X[atx(r2)];b=(i64)(t1)<<32;}
{set1(b,(int)(b>>32)&(7));fz=sx(b>>32);fv=0;}
{int t1=sx(b>>32);n6=(t1)&0xffffff;}
{int t1=y1;a=((i64)y1<<32);r6=(t1)&0xffffff;}
L1e20:;{int t1=sx(n6);x1=t1;}
{int t1=sx(n5);y1=t1;}
{r6=(r6+1)&0xffffff;}
{SPILL;f_1c05(S);FILL;}
{int t1=sx(r6);a=(i64)(t1)<<32;}
{u32 t1=r0;{u32&r=t1;r=(r+0x43)&0xffffff;}int t2=Y[aty(t1)];x0=t2;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)!=fv)goto L1e20;
SPILL;return;
L1e2b:;{int t1=y1;set1(b,t1);}
{{u64 q=((i64)48<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0)goto L1e4f;
{{u64 q=((i64)80<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0)goto L1e3d;
{int t1=X[atx(r2)];a=((i64)y1<<32);b=(i64)(t1)<<32;}
{set1(b,(int)(b>>32)&(7));fz=sx(b>>32);fv=0;}
{int t1=sx(n5);y1=t1;}
{int t1=sx(b>>32);x1=t1;}
{int t1=sx(r2);r6=(t1)&0xffffff;}
{SPILL;f_1c05(S);FILL;}
{int t1=sx(r6);r2=(t1)&0xffffff;}
L1e39:;{u32 t1=r0;{u32&r=t1;r=(r+0x43)&0xffffff;}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
goto L1e50;
L1e3d:;{{u64 q=((i64)64<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0)goto L1e39;
{{u64 q=((i64)32<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
{u32 t1=r0;{u32&r=t1;r=(r+0x47)&0xffffff;}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
if(fz!=0)goto L1e50;
{u32 t1=r0;{u32&r=t1;r=(r+0x43)&0xffffff;}int t2=Y[aty(t1)];b=(i64)(t2)<<32;}
{{u64 q=((i64)1<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if(fz!=0)goto L1e50;
{SPILL;f_1e50(S);FILL;}
{u32 t1=r0;{u32&r=t1;r=(r+0x47)&0xffffff;}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{int t1=sx(a>>32);u32 t2=r0;{u32&r=t2;r=(r+0x47)&0xffffff;}Y[toy(t2)]=t1;}
SPILL;return;
L1e4f:;{a=((i64)y1<<32);}
L1e50:;{int t1=X[atx(r2)];b=(i64)(t1)<<32;}
{set1(b,(int)(b>>32)&(7));fz=sx(b>>32);fv=0;}
{int t1=sx(n5);y1=t1;}
{int t1=sx(b>>32);x1=t1;}
goto L1c05;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r6=r6;S.r7=r7;S.n0=n0;S.n3=n3;S.n4=n4;S.n5=n5;S.n6=n6;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m6=m6;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r6=S.r6;r7=S.r7;n0=S.n0;n3=S.n3;n4=S.n4;n5=S.n5;n6=S.n6;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m6=S.m6;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_1d84(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r6=S.r6;u32 r7=S.r7;u32 n0=S.n0;u32 n3=S.n3;u32 n4=S.n4;u32 n5=S.n5;u32 n6=S.n6;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m6=S.m6;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc1e01=0;int lc1b32=0;
goto L1d84;
L1b2b:;{u32 t1=r0;{u32&r=t1;r=(r+0x44)&0xffffff;}int t2=Y[aty(t1)];x0=t2;}
{u32 t1=r0;{u32&r=t1;r=(r+0x30)&0xffffff;}r7=((int)t1)&0xffffff;}
{int t1=Y[0x1ce5];b=0;fz=fe=0;fv=0;x1=t1;}
{set1(b,~(int)(b>>32));fz=sx(b>>32);fv=0;y0=65535;}
lc1b32=x0&0xffffff;if(!lc1b32)goto L1b3a;
L1b34:;{int t1=Y[aty(r7)];a=(i64)(t1)<<32;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;r1=(t2)&0xffffff;}
{set1(a,(int)(a>>32)&(y0));fz=sx(a>>32);fv=0;}
{int t1=sx(a>>32);a=(i64)(t1)<<32;}
{{u64 q=b;fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)!=fv){b=a;r2=r1;} E1b32:if(--lc1b32>0)goto L1b34;
L1b3a:;{int t1=sx(r2);a=(i64)(t1)<<32;}
{set1(a,(int)(a>>32)&(y0));fz=sx(a>>32);fv=0;}
{int t1=sx(a>>32);u32 t2=r0;{u32&r=t2;r=(r+0x4c)&0xffffff;}Y[toy(t2)]=t1;}
SPILL;return;
L1b58:;{int t1=sx(a>>32);a=0;fz=fe=0;fv=0;r3=(t1)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x44)&0xffffff;}int t2=Y[aty(t1)];b=(i64)(t2)<<32;}
{{u64 q=((i64)16<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz<0)==fv){SPILL;f_1b3f(S);FILL;}
{u32 t1=r0;{u32&r=t1;r=(r+0x44)&0xffffff;}int t2=Y[aty(t1)];x0=t2;}
{int t1=sx(r0);b=0;fz=fe=0;fv=0;a=(i64)(t1)<<32;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;set1(b,1);}
{int t1=sx(a>>32);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r1=(t1)&0xffffff;}
{int t1=sx(b>>32);u32 t2=r0;{u32&r=t2;r=(r+0x44)&0xffffff;}Y[toy(t2)]=t1;}
{int t1=sx(r3);u32 t2=r1;{u32&r=t2;r=(r+0x30)&0xffffff;}Y[toy(t2)]=t1;}
goto L1b2b;
L1c05:;{u32 t1=r0;{u32&r=t1;r=(r+0x40)&0xffffff;}int t2=Y[aty(t1)];r1=(t2)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x43)&0xffffff;}int t2=Y[aty(t1)];b=(i64)(t2)<<32;}
{{u64 q=((i64)1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{x0=15;}
{int t1=x1;{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;n4=(t1)&0xffffff;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=lim(b);fv=b==INT64_MIN;b=(i64)(0-(u64)b);fz=fe=b;x1=t1;}
{{u64 q=a;b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{int t1=sx(b>>32);x0=t1;}
{u32 t1=r1;{u32&r=t1;r=(r+0x7)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{int t1=sx(a>>32);fz=fe=b;fv=0;n0=(t1)&0xffffff;}
if(fz==0)goto L1c45;
L1c14:;{{u64 q=((i64)1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
if(fz!=0)goto L1c1c;
{u32 t1=r0;{u32&r=t1;r=(r+0x43)&0xffffff;}int t2=Y[aty(t1)];b=(i64)(t2)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{{u64 q=((i64)1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{int t1=sx(b>>32);n0=(t1)&0xffffff;}
goto L1c45;
L1c1c:;{{u64 q=((i64)1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
if(fz!=0)goto L1c2e;
{u32 t1=r0;{u32&r=t1;r=(r+0x43)&0xffffff;}int t2=Y[aty(t1)];r4=(t2)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x10)&0xffffff;}r3=((int)t1)&0xffffff;}
L1c21:;{r4=(r4-1)&0xffffff;a=0;fz=fe=0;fv=0;}
{b=((i64)x0<<32);y0=-1;}
{bool c=(sx(r4)>>23&1);if(c)goto L1c2c;}
L1c26:;{u32 t1=r3;int t2=Y[aty(t1)];r3=(r3+1)&0xffffff;a=(i64)(t2)<<32;}
{r4=(r4-1)&0xffffff;{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)==fv){{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
if(fz<0)goto L1c2c;
{bool c=(sx(r4)>>23&1)==0;if(c)goto L1c26;}
L1c2c:;{int t1=sx(a>>32);n0=(t1)&0xffffff;}
goto L1c45;
L1c2e:;{{u64 q=((i64)1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
if(fz!=0)goto L1c37;
{u32 t1=r0;{u32&r=t1;r=(r+0xf)&0xffffff;}r3=((int)t1)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x43)&0xffffff;}int t2=Y[aty(t1)];b=(i64)(t2)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{int t1=sx(b>>32);n3=(t1)&0xffffff;}
{u32 t1=r3;{u32&r=t1;r=(r+n3)&0xffffff;}int t2=Y[aty(t1)];n0=(t2)&0xffffff;}
goto L1c45;
L1c37:;{{u64 q=((i64)1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
if(fz!=0)goto L1c3d;
{u32 t1=r0;{u32&r=t1;r=(r+0x43)&0xffffff;}int t2=Y[aty(t1)];r4=(t2)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x20)&0xffffff;}r3=((int)t1)&0xffffff;}
goto L1c21;
L1c3d:;{{u64 q=((i64)1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
if(fz!=0)goto L1c14;
{u32 t1=r0;{u32&r=t1;r=(r+0x1f)&0xffffff;}r3=((int)t1)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x43)&0xffffff;}int t2=Y[aty(t1)];b=(i64)(t2)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{int t1=sx(b>>32);n3=(t1)&0xffffff;}
{u32 t1=r3;{u32&r=t1;r=(r+n3)&0xffffff;}int t2=Y[aty(t1)];n0=(t2)&0xffffff;}
L1c45:;{u32 t1=r0;{u32&r=t1;r=(r+n0)&0xffffff;}int t2=Y[aty(t1)];set0(a,t2);}
{u32 t1=r0;{u32&r=t1;r=(r+0x46)&0xffffff;}int t2=Y[aty(t1)];x0=t2;}
{fv=__builtin_add_overflow(a,((i64)x0*1536<<9),&a);fz=fe=a;}
{{i64 s=a;int n=24;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
goto L1c4f;
L1c4d:;{{u64 q=((i64)3072<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
L1c4f:;{bool c=(sx(a>>32)>>15&1);if(c)goto L1c4d;}
{int t1=sx(a>>32);b=0;fz=fe=0;fv=0;y0=t1;}
{set1(b,127);}
{int t1=sx(b>>32);set1(b,(int)(b>>32)&(y0));fz=sx(b>>32);fv=0;x1=t1;}
{u32 t1=r1;{u32&r=t1;r=(r+0x8)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{r4=(7389)&0xffffff;}
{{u64 q=((i64)2<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz==0||(fz<0)!=fv))goto L1c5c;
{{u64 q=((i64)2<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{{i64 s=a;int n=5;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
goto L1c63;
L1c5c:;{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
if(fz<0)goto L1c63;
{u32 t1=r0;{u32&r=t1;r=(r+0x50)&0xffffff;}int t2=Y[aty(t1)];b=(i64)(t2)<<32;}
{u32 t1=r0;{u32&r=t1;r=(r+0x4f)&0xffffff;}int t2=Y[aty(t1)];x0=t2;}
if(fz!=0){b=((i64)x0<<32);}
L1c63:;{u32 t1=r4;{u32&r=t1;r=(r+n4)&0xffffff;}int t2=Y[aty(t1)];x0=t2;}
{int t1=x1;{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;a=(i64)(t1)<<32;}
if(fz<0)goto L1c93;
{{u64 q=((i64)x1<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz<0)==fv){b=((i64)x1<<32);}
{set1(a,~(int)(a>>32));fz=sx(a>>32);fv=0;}
{set1(a,(int)(a>>32)&(y0));fz=sx(a>>32);fv=0;}
{int t1=Y[0x1ce5];{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t1)<<32;}
{{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{{i64 s=b;int n=16;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{int t1=sx(a>>32);set1(b,t1);}
{{u32 s=(b>>32)&0xffffff;int n=8;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;}
{{i64 s=b;int n=16;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{u32 t1=r0;{u32&r=t1;r=(r+0x30)&0xffffff;}n3=((int)t1)&0xffffff;}
{int t1=sx(a>>32);X[0x0]=t1;}
{int t1=sx(b>>32);Y[0x0]=t1;}
{r3=(0)&0xffffff;}
goto L1c7f;
L1c76:;{u32 t1=r3;{u32&r=t1;r=(r+n3)&0xffffff;}int t2=Y[aty(t1)];b=(i64)(t2)<<32;}
{int t1=X[0x0];y0=t1;}
{{u32 s=(b>>32)&0xffffff;int n=8;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;}
{int t1=sx(r3);set1(b,(int)(b>>32)^(y0));fz=sx(b>>32);fv=0;a=(i64)(t1)<<32;}
{set1(b,(int)(b>>32)&(65280));fz=sx(b>>32);fv=0;}
if(fz==0){SPILL;f_1b3f(S);FILL;}
{r3=(r3+1)&0xffffff;}
L1c7f:;{u32 t1=r0;{u32&r=t1;r=(r+0x44)&0xffffff;}int t2=Y[aty(t1)];y0=t2;}
{int t1=sx(r3);a=(i64)(t1)<<32;}
{int t1=X[0x0],t2=Y[0x0];{u64 q=((i64)y0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;a=(i64)(t1)<<32;b=(i64)(t2)<<32;}
if((fz<0)!=fv)goto L1c76;
{SPILL;f_1c88(S);FILL;}
{a=b;}
goto L1b58;
L1c93:;SPILL;return;
L1d45:;SPILL;return;
L1d84:;{u32 t1=r0;{u32&r=t1;r=(r+0x47)&0xffffff;}int t2=Y[aty(t1)];x0=t2;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{u32 t1=r0;{u32&r=t1;r=(r+0x43)&0xffffff;}int t2=Y[aty(t1)];x0=t2;}
{int t1=sx(a>>32);u32 t2=r0;{u32&r=t2;r=(r+0x47)&0xffffff;}Y[toy(t2)]=t1;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)==fv)goto L1d8f;
{{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)==fv)goto L1dd5;
L1d8f:;{u32 t1=r0;{u32&r=t1;r=(r+0x46)&0xffffff;}int t2=Y[aty(t1)];set1(b,t2);}
{{u64 q=((i64)1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{u32 t1=r1;{u32&r=t1;r=(r+0x5)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=y1;{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;a=(i64)(t1)<<32;}
if((fz==0||(fz<0)!=fv))goto L1dd1;
{bool c=(sx(n4)>>0&1)==0;if(c)goto L1da4;}
{{u64 q=((i64)1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{u32 t1=r0;{u32&r=t1;r=(r+0x47)&0xffffff;}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)2<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)==fv)goto L1d9f;
{a=((i64)y1<<32);}
{{u64 q=((i64)1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
L1d9f:;{u32 t1=r0;{u32&r=t1;r=(r+0x4a)&0xffffff;}int t2=Y[aty(t1)];r5=(t2)&0xffffff;}
{r5=(r5+1)&0xffffff;fz=fe=b;fv=0;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
goto L1dc9;
L1da4:;{b=0;fz=fe=0;fv=0;}
goto L1dcd;
L1dc9:;{int t1=sx(r5);u32 t2=r0;{u32&r=t2;r=(r+0x4a)&0xffffff;}Y[toy(t2)]=t1;}
goto L1dcd;
L1dcd:;{n0=(69)&0xffffff;}
{bool c=(sx(n4)>>1&1)==0;if(c)goto L1dd1;}
{u32 t1=r0;{u32&r=t1;r=(r+n0)&0xffffff;}int v=Y[aty(t1)];fc=v>>1&1;Y[toy(t1)]=sx(v|0x2);}
L1dd1:;{int t1=sx(a>>32);u32 t2=r0;{u32&r=t2;r=(r+0x47)&0xffffff;}Y[toy(t2)]=t1;}
{int t1=sx(b>>32);u32 t2=r0;{u32&r=t2;r=(r+0x46)&0xffffff;}Y[toy(t2)]=t1;}
L1dd5:;{u32 t1=r0;{u32&r=t1;r=(r+0x4d)&0xffffff;}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{fz=fe=a;fv=0;x0=0;}
if(fz==0)goto L1ddd;
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x45)&0xffffff;}Y[toy(t2)]=t1;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x4d)&0xffffff;}Y[toy(t2)]=t1;}
L1ddd:;{u32 t1=r0;{u32&r=t1;r=(r+0x41)&0xffffff;}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)2<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0)goto L1df0;
{u32 t1=r0;{u32&r=t1;r=(r+0x45)&0xffffff;}int t2=Y[aty(t1)];x0=t2;}
{set1(a,3);}
{set1(a,(int)(a>>32)&(x0));fz=sx(a>>32);fv=0;}
{{u64 q=((i64)3<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0)goto L1ded;
{int t1=x0;b=0;fz=fe=0;fv=0;a=(i64)(t1)<<32;}
{{u64 q=((i64)3<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0)goto L1d45;
{int t1=lim(b);u32 t2=r0;{u32&r=t2;r=(r+0x45)&0xffffff;}Y[toy(t2)]=t1;}
goto L1df0;
L1ded:;{int v=x0;fc=v>>3&1;x0=sx(v&~0x8);}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x45)&0xffffff;}Y[toy(t2)]=t1;}
L1df0:;{int t1=X[atx(r2)];a=(i64)(t1)<<32;}
{set1(a,(int)(a>>32)&(112));fz=sx(a>>32);fv=0;}
{{u64 q=((i64)96<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
{int t1=sx(a>>32);y0=t1;}
if(fz==0)goto L1dfa;
{u32 t1=r1;{u32&r=t1;r=(r+0x4)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)43<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0)goto L1e09;
L1dfa:;{u32 t1=r0;{u32&r=t1;r=(r+0x44)&0xffffff;}int t2=Y[aty(t1)];x1=t2;}
{u32 t1=r0;{u32&r=t1;r=(r+0x30)&0xffffff;}r7=((int)t1)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x52)&0xffffff;}int t2=Y[aty(t1)];x0=t2;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;a=(i64)(t2)<<32;}
{{u32 s=(a>>32)&0xffffff;int n=16;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;}
lc1e01=x1&0xffffff;if(!lc1e01)goto L1e09;
L1e03:;{{u32 s=(a>>32)&0xffffff;int n=8;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;}
{set1(a,(int)(a>>32)|(x0));fz=sx(a>>32);fv=0;}
{SPILL;f_1c88(S);FILL;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;a=(i64)(t2)<<32;}
{{u32 s=(a>>32)&0xffffff;int n=16;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;} E1e01:if(--lc1e01>0)goto L1e03;
L1e09:;{int v=X[0x6];fc=v>>5&1;X[0x6]=sx(v&~0x20);}
{int v=X[atx(r2)];fc=v>>3&1;}
if(!fc)goto L1e0d;
{int v=X[0x6];fc=v>>5&1;X[0x6]=sx(v|0x20);}
L1e0d:;{a=((i64)y0<<32);}
{{u64 q=((i64)112<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0)goto L1e19;
{u32 t1=r0;{u32&r=t1;r=(r+0x43)&0xffffff;}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{int t1=X[0x11];{u64 q=((i64)y1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t1;}
{int t1=sx(a>>32);x1=t1;}
{a=((i64)(x0&0xffffff)*(i64)(x1&0xffffff)<<9);fv=0;fz=fe=a;}
{{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)y1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
goto L1e50;
L1e19:;{{u64 q=((i64)96<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0)goto L1e2b;
{int t1=X[atx(r2)];b=(i64)(t1)<<32;}
{set1(b,(int)(b>>32)&(7));fz=sx(b>>32);fv=0;}
{int t1=sx(b>>32);n6=(t1)&0xffffff;}
{int t1=y1;a=((i64)y1<<32);r6=(t1)&0xffffff;}
L1e20:;{int t1=sx(n6);x1=t1;}
{int t1=sx(n5);y1=t1;}
{r6=(r6+1)&0xffffff;}
{SPILL;f_1c05(S);FILL;}
{int t1=sx(r6);a=(i64)(t1)<<32;}
{u32 t1=r0;{u32&r=t1;r=(r+0x43)&0xffffff;}int t2=Y[aty(t1)];x0=t2;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)!=fv)goto L1e20;
SPILL;return;
L1e2b:;{int t1=y1;set1(b,t1);}
{{u64 q=((i64)48<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0)goto L1e4f;
{{u64 q=((i64)80<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0)goto L1e3d;
{int t1=X[atx(r2)];a=((i64)y1<<32);b=(i64)(t1)<<32;}
{set1(b,(int)(b>>32)&(7));fz=sx(b>>32);fv=0;}
{int t1=sx(n5);y1=t1;}
{int t1=sx(b>>32);x1=t1;}
{int t1=sx(r2);r6=(t1)&0xffffff;}
{SPILL;f_1c05(S);FILL;}
{int t1=sx(r6);r2=(t1)&0xffffff;}
L1e39:;{u32 t1=r0;{u32&r=t1;r=(r+0x43)&0xffffff;}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
goto L1e50;
L1e3d:;{{u64 q=((i64)64<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0)goto L1e39;
{{u64 q=((i64)32<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
{u32 t1=r0;{u32&r=t1;r=(r+0x47)&0xffffff;}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
if(fz!=0)goto L1e50;
{u32 t1=r0;{u32&r=t1;r=(r+0x43)&0xffffff;}int t2=Y[aty(t1)];b=(i64)(t2)<<32;}
{{u64 q=((i64)1<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if(fz!=0)goto L1e50;
{SPILL;f_1e50(S);FILL;}
{u32 t1=r0;{u32&r=t1;r=(r+0x47)&0xffffff;}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{int t1=sx(a>>32);u32 t2=r0;{u32&r=t2;r=(r+0x47)&0xffffff;}Y[toy(t2)]=t1;}
SPILL;return;
L1e4f:;{a=((i64)y1<<32);}
L1e50:;{int t1=X[atx(r2)];b=(i64)(t1)<<32;}
{set1(b,(int)(b>>32)&(7));fz=sx(b>>32);fv=0;}
{int t1=sx(n5);y1=t1;}
{int t1=sx(b>>32);x1=t1;}
goto L1c05;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r6=r6;S.r7=r7;S.n0=n0;S.n3=n3;S.n4=n4;S.n5=n5;S.n6=n6;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m6=m6;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r6=S.r6;r7=S.r7;n0=S.n0;n3=S.n3;n4=S.n4;n5=S.n5;n6=S.n6;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m6=S.m6;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_1d86(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r6=S.r6;u32 r7=S.r7;u32 n0=S.n0;u32 n3=S.n3;u32 n4=S.n4;u32 n5=S.n5;u32 n6=S.n6;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m6=S.m6;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc1e01=0;int lc1b32=0;
goto L1d86;
L1b2b:;{u32 t1=r0;{u32&r=t1;r=(r+0x44)&0xffffff;}int t2=Y[aty(t1)];x0=t2;}
{u32 t1=r0;{u32&r=t1;r=(r+0x30)&0xffffff;}r7=((int)t1)&0xffffff;}
{int t1=Y[0x1ce5];b=0;fz=fe=0;fv=0;x1=t1;}
{set1(b,~(int)(b>>32));fz=sx(b>>32);fv=0;y0=65535;}
lc1b32=x0&0xffffff;if(!lc1b32)goto L1b3a;
L1b34:;{int t1=Y[aty(r7)];a=(i64)(t1)<<32;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;r1=(t2)&0xffffff;}
{set1(a,(int)(a>>32)&(y0));fz=sx(a>>32);fv=0;}
{int t1=sx(a>>32);a=(i64)(t1)<<32;}
{{u64 q=b;fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)!=fv){b=a;r2=r1;} E1b32:if(--lc1b32>0)goto L1b34;
L1b3a:;{int t1=sx(r2);a=(i64)(t1)<<32;}
{set1(a,(int)(a>>32)&(y0));fz=sx(a>>32);fv=0;}
{int t1=sx(a>>32);u32 t2=r0;{u32&r=t2;r=(r+0x4c)&0xffffff;}Y[toy(t2)]=t1;}
SPILL;return;
L1b58:;{int t1=sx(a>>32);a=0;fz=fe=0;fv=0;r3=(t1)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x44)&0xffffff;}int t2=Y[aty(t1)];b=(i64)(t2)<<32;}
{{u64 q=((i64)16<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz<0)==fv){SPILL;f_1b3f(S);FILL;}
{u32 t1=r0;{u32&r=t1;r=(r+0x44)&0xffffff;}int t2=Y[aty(t1)];x0=t2;}
{int t1=sx(r0);b=0;fz=fe=0;fv=0;a=(i64)(t1)<<32;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;set1(b,1);}
{int t1=sx(a>>32);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r1=(t1)&0xffffff;}
{int t1=sx(b>>32);u32 t2=r0;{u32&r=t2;r=(r+0x44)&0xffffff;}Y[toy(t2)]=t1;}
{int t1=sx(r3);u32 t2=r1;{u32&r=t2;r=(r+0x30)&0xffffff;}Y[toy(t2)]=t1;}
goto L1b2b;
L1c05:;{u32 t1=r0;{u32&r=t1;r=(r+0x40)&0xffffff;}int t2=Y[aty(t1)];r1=(t2)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x43)&0xffffff;}int t2=Y[aty(t1)];b=(i64)(t2)<<32;}
{{u64 q=((i64)1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{x0=15;}
{int t1=x1;{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;n4=(t1)&0xffffff;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=lim(b);fv=b==INT64_MIN;b=(i64)(0-(u64)b);fz=fe=b;x1=t1;}
{{u64 q=a;b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{int t1=sx(b>>32);x0=t1;}
{u32 t1=r1;{u32&r=t1;r=(r+0x7)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{int t1=sx(a>>32);fz=fe=b;fv=0;n0=(t1)&0xffffff;}
if(fz==0)goto L1c45;
L1c14:;{{u64 q=((i64)1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
if(fz!=0)goto L1c1c;
{u32 t1=r0;{u32&r=t1;r=(r+0x43)&0xffffff;}int t2=Y[aty(t1)];b=(i64)(t2)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{{u64 q=((i64)1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{int t1=sx(b>>32);n0=(t1)&0xffffff;}
goto L1c45;
L1c1c:;{{u64 q=((i64)1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
if(fz!=0)goto L1c2e;
{u32 t1=r0;{u32&r=t1;r=(r+0x43)&0xffffff;}int t2=Y[aty(t1)];r4=(t2)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x10)&0xffffff;}r3=((int)t1)&0xffffff;}
L1c21:;{r4=(r4-1)&0xffffff;a=0;fz=fe=0;fv=0;}
{b=((i64)x0<<32);y0=-1;}
{bool c=(sx(r4)>>23&1);if(c)goto L1c2c;}
L1c26:;{u32 t1=r3;int t2=Y[aty(t1)];r3=(r3+1)&0xffffff;a=(i64)(t2)<<32;}
{r4=(r4-1)&0xffffff;{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)==fv){{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
if(fz<0)goto L1c2c;
{bool c=(sx(r4)>>23&1)==0;if(c)goto L1c26;}
L1c2c:;{int t1=sx(a>>32);n0=(t1)&0xffffff;}
goto L1c45;
L1c2e:;{{u64 q=((i64)1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
if(fz!=0)goto L1c37;
{u32 t1=r0;{u32&r=t1;r=(r+0xf)&0xffffff;}r3=((int)t1)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x43)&0xffffff;}int t2=Y[aty(t1)];b=(i64)(t2)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{int t1=sx(b>>32);n3=(t1)&0xffffff;}
{u32 t1=r3;{u32&r=t1;r=(r+n3)&0xffffff;}int t2=Y[aty(t1)];n0=(t2)&0xffffff;}
goto L1c45;
L1c37:;{{u64 q=((i64)1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
if(fz!=0)goto L1c3d;
{u32 t1=r0;{u32&r=t1;r=(r+0x43)&0xffffff;}int t2=Y[aty(t1)];r4=(t2)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x20)&0xffffff;}r3=((int)t1)&0xffffff;}
goto L1c21;
L1c3d:;{{u64 q=((i64)1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
if(fz!=0)goto L1c14;
{u32 t1=r0;{u32&r=t1;r=(r+0x1f)&0xffffff;}r3=((int)t1)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x43)&0xffffff;}int t2=Y[aty(t1)];b=(i64)(t2)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{int t1=sx(b>>32);n3=(t1)&0xffffff;}
{u32 t1=r3;{u32&r=t1;r=(r+n3)&0xffffff;}int t2=Y[aty(t1)];n0=(t2)&0xffffff;}
L1c45:;{u32 t1=r0;{u32&r=t1;r=(r+n0)&0xffffff;}int t2=Y[aty(t1)];set0(a,t2);}
{u32 t1=r0;{u32&r=t1;r=(r+0x46)&0xffffff;}int t2=Y[aty(t1)];x0=t2;}
{fv=__builtin_add_overflow(a,((i64)x0*1536<<9),&a);fz=fe=a;}
{{i64 s=a;int n=24;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
goto L1c4f;
L1c4d:;{{u64 q=((i64)3072<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
L1c4f:;{bool c=(sx(a>>32)>>15&1);if(c)goto L1c4d;}
{int t1=sx(a>>32);b=0;fz=fe=0;fv=0;y0=t1;}
{set1(b,127);}
{int t1=sx(b>>32);set1(b,(int)(b>>32)&(y0));fz=sx(b>>32);fv=0;x1=t1;}
{u32 t1=r1;{u32&r=t1;r=(r+0x8)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{r4=(7389)&0xffffff;}
{{u64 q=((i64)2<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz==0||(fz<0)!=fv))goto L1c5c;
{{u64 q=((i64)2<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{{i64 s=a;int n=5;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
goto L1c63;
L1c5c:;{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
if(fz<0)goto L1c63;
{u32 t1=r0;{u32&r=t1;r=(r+0x50)&0xffffff;}int t2=Y[aty(t1)];b=(i64)(t2)<<32;}
{u32 t1=r0;{u32&r=t1;r=(r+0x4f)&0xffffff;}int t2=Y[aty(t1)];x0=t2;}
if(fz!=0){b=((i64)x0<<32);}
L1c63:;{u32 t1=r4;{u32&r=t1;r=(r+n4)&0xffffff;}int t2=Y[aty(t1)];x0=t2;}
{int t1=x1;{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;a=(i64)(t1)<<32;}
if(fz<0)goto L1c93;
{{u64 q=((i64)x1<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz<0)==fv){b=((i64)x1<<32);}
{set1(a,~(int)(a>>32));fz=sx(a>>32);fv=0;}
{set1(a,(int)(a>>32)&(y0));fz=sx(a>>32);fv=0;}
{int t1=Y[0x1ce5];{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t1)<<32;}
{{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{{i64 s=b;int n=16;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{int t1=sx(a>>32);set1(b,t1);}
{{u32 s=(b>>32)&0xffffff;int n=8;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;}
{{i64 s=b;int n=16;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{u32 t1=r0;{u32&r=t1;r=(r+0x30)&0xffffff;}n3=((int)t1)&0xffffff;}
{int t1=sx(a>>32);X[0x0]=t1;}
{int t1=sx(b>>32);Y[0x0]=t1;}
{r3=(0)&0xffffff;}
goto L1c7f;
L1c76:;{u32 t1=r3;{u32&r=t1;r=(r+n3)&0xffffff;}int t2=Y[aty(t1)];b=(i64)(t2)<<32;}
{int t1=X[0x0];y0=t1;}
{{u32 s=(b>>32)&0xffffff;int n=8;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;}
{int t1=sx(r3);set1(b,(int)(b>>32)^(y0));fz=sx(b>>32);fv=0;a=(i64)(t1)<<32;}
{set1(b,(int)(b>>32)&(65280));fz=sx(b>>32);fv=0;}
if(fz==0){SPILL;f_1b3f(S);FILL;}
{r3=(r3+1)&0xffffff;}
L1c7f:;{u32 t1=r0;{u32&r=t1;r=(r+0x44)&0xffffff;}int t2=Y[aty(t1)];y0=t2;}
{int t1=sx(r3);a=(i64)(t1)<<32;}
{int t1=X[0x0],t2=Y[0x0];{u64 q=((i64)y0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;a=(i64)(t1)<<32;b=(i64)(t2)<<32;}
if((fz<0)!=fv)goto L1c76;
{SPILL;f_1c88(S);FILL;}
{a=b;}
goto L1b58;
L1c93:;SPILL;return;
L1d45:;SPILL;return;
L1d86:;{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{u32 t1=r0;{u32&r=t1;r=(r+0x43)&0xffffff;}int t2=Y[aty(t1)];x0=t2;}
{int t1=sx(a>>32);u32 t2=r0;{u32&r=t2;r=(r+0x47)&0xffffff;}Y[toy(t2)]=t1;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)==fv)goto L1d8f;
{{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)==fv)goto L1dd5;
L1d8f:;{u32 t1=r0;{u32&r=t1;r=(r+0x46)&0xffffff;}int t2=Y[aty(t1)];set1(b,t2);}
{{u64 q=((i64)1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{u32 t1=r1;{u32&r=t1;r=(r+0x5)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=y1;{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;a=(i64)(t1)<<32;}
if((fz==0||(fz<0)!=fv))goto L1dd1;
{bool c=(sx(n4)>>0&1)==0;if(c)goto L1da4;}
{{u64 q=((i64)1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{u32 t1=r0;{u32&r=t1;r=(r+0x47)&0xffffff;}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)2<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)==fv)goto L1d9f;
{a=((i64)y1<<32);}
{{u64 q=((i64)1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
L1d9f:;{u32 t1=r0;{u32&r=t1;r=(r+0x4a)&0xffffff;}int t2=Y[aty(t1)];r5=(t2)&0xffffff;}
{r5=(r5+1)&0xffffff;fz=fe=b;fv=0;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
goto L1dc9;
L1da4:;{b=0;fz=fe=0;fv=0;}
goto L1dcd;
L1dc9:;{int t1=sx(r5);u32 t2=r0;{u32&r=t2;r=(r+0x4a)&0xffffff;}Y[toy(t2)]=t1;}
goto L1dcd;
L1dcd:;{n0=(69)&0xffffff;}
{bool c=(sx(n4)>>1&1)==0;if(c)goto L1dd1;}
{u32 t1=r0;{u32&r=t1;r=(r+n0)&0xffffff;}int v=Y[aty(t1)];fc=v>>1&1;Y[toy(t1)]=sx(v|0x2);}
L1dd1:;{int t1=sx(a>>32);u32 t2=r0;{u32&r=t2;r=(r+0x47)&0xffffff;}Y[toy(t2)]=t1;}
{int t1=sx(b>>32);u32 t2=r0;{u32&r=t2;r=(r+0x46)&0xffffff;}Y[toy(t2)]=t1;}
L1dd5:;{u32 t1=r0;{u32&r=t1;r=(r+0x4d)&0xffffff;}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{fz=fe=a;fv=0;x0=0;}
if(fz==0)goto L1ddd;
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x45)&0xffffff;}Y[toy(t2)]=t1;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x4d)&0xffffff;}Y[toy(t2)]=t1;}
L1ddd:;{u32 t1=r0;{u32&r=t1;r=(r+0x41)&0xffffff;}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)2<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0)goto L1df0;
{u32 t1=r0;{u32&r=t1;r=(r+0x45)&0xffffff;}int t2=Y[aty(t1)];x0=t2;}
{set1(a,3);}
{set1(a,(int)(a>>32)&(x0));fz=sx(a>>32);fv=0;}
{{u64 q=((i64)3<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0)goto L1ded;
{int t1=x0;b=0;fz=fe=0;fv=0;a=(i64)(t1)<<32;}
{{u64 q=((i64)3<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0)goto L1d45;
{int t1=lim(b);u32 t2=r0;{u32&r=t2;r=(r+0x45)&0xffffff;}Y[toy(t2)]=t1;}
goto L1df0;
L1ded:;{int v=x0;fc=v>>3&1;x0=sx(v&~0x8);}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x45)&0xffffff;}Y[toy(t2)]=t1;}
L1df0:;{int t1=X[atx(r2)];a=(i64)(t1)<<32;}
{set1(a,(int)(a>>32)&(112));fz=sx(a>>32);fv=0;}
{{u64 q=((i64)96<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
{int t1=sx(a>>32);y0=t1;}
if(fz==0)goto L1dfa;
{u32 t1=r1;{u32&r=t1;r=(r+0x4)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)43<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0)goto L1e09;
L1dfa:;{u32 t1=r0;{u32&r=t1;r=(r+0x44)&0xffffff;}int t2=Y[aty(t1)];x1=t2;}
{u32 t1=r0;{u32&r=t1;r=(r+0x30)&0xffffff;}r7=((int)t1)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x52)&0xffffff;}int t2=Y[aty(t1)];x0=t2;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;a=(i64)(t2)<<32;}
{{u32 s=(a>>32)&0xffffff;int n=16;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;}
lc1e01=x1&0xffffff;if(!lc1e01)goto L1e09;
L1e03:;{{u32 s=(a>>32)&0xffffff;int n=8;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;}
{set1(a,(int)(a>>32)|(x0));fz=sx(a>>32);fv=0;}
{SPILL;f_1c88(S);FILL;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;a=(i64)(t2)<<32;}
{{u32 s=(a>>32)&0xffffff;int n=16;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;} E1e01:if(--lc1e01>0)goto L1e03;
L1e09:;{int v=X[0x6];fc=v>>5&1;X[0x6]=sx(v&~0x20);}
{int v=X[atx(r2)];fc=v>>3&1;}
if(!fc)goto L1e0d;
{int v=X[0x6];fc=v>>5&1;X[0x6]=sx(v|0x20);}
L1e0d:;{a=((i64)y0<<32);}
{{u64 q=((i64)112<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0)goto L1e19;
{u32 t1=r0;{u32&r=t1;r=(r+0x43)&0xffffff;}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{int t1=X[0x11];{u64 q=((i64)y1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t1;}
{int t1=sx(a>>32);x1=t1;}
{a=((i64)(x0&0xffffff)*(i64)(x1&0xffffff)<<9);fv=0;fz=fe=a;}
{{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)y1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
goto L1e50;
L1e19:;{{u64 q=((i64)96<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0)goto L1e2b;
{int t1=X[atx(r2)];b=(i64)(t1)<<32;}
{set1(b,(int)(b>>32)&(7));fz=sx(b>>32);fv=0;}
{int t1=sx(b>>32);n6=(t1)&0xffffff;}
{int t1=y1;a=((i64)y1<<32);r6=(t1)&0xffffff;}
L1e20:;{int t1=sx(n6);x1=t1;}
{int t1=sx(n5);y1=t1;}
{r6=(r6+1)&0xffffff;}
{SPILL;f_1c05(S);FILL;}
{int t1=sx(r6);a=(i64)(t1)<<32;}
{u32 t1=r0;{u32&r=t1;r=(r+0x43)&0xffffff;}int t2=Y[aty(t1)];x0=t2;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)!=fv)goto L1e20;
SPILL;return;
L1e2b:;{int t1=y1;set1(b,t1);}
{{u64 q=((i64)48<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0)goto L1e4f;
{{u64 q=((i64)80<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0)goto L1e3d;
{int t1=X[atx(r2)];a=((i64)y1<<32);b=(i64)(t1)<<32;}
{set1(b,(int)(b>>32)&(7));fz=sx(b>>32);fv=0;}
{int t1=sx(n5);y1=t1;}
{int t1=sx(b>>32);x1=t1;}
{int t1=sx(r2);r6=(t1)&0xffffff;}
{SPILL;f_1c05(S);FILL;}
{int t1=sx(r6);r2=(t1)&0xffffff;}
L1e39:;{u32 t1=r0;{u32&r=t1;r=(r+0x43)&0xffffff;}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
goto L1e50;
L1e3d:;{{u64 q=((i64)64<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0)goto L1e39;
{{u64 q=((i64)32<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
{u32 t1=r0;{u32&r=t1;r=(r+0x47)&0xffffff;}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
if(fz!=0)goto L1e50;
{u32 t1=r0;{u32&r=t1;r=(r+0x43)&0xffffff;}int t2=Y[aty(t1)];b=(i64)(t2)<<32;}
{{u64 q=((i64)1<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if(fz!=0)goto L1e50;
{SPILL;f_1e50(S);FILL;}
{u32 t1=r0;{u32&r=t1;r=(r+0x47)&0xffffff;}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{int t1=sx(a>>32);u32 t2=r0;{u32&r=t2;r=(r+0x47)&0xffffff;}Y[toy(t2)]=t1;}
SPILL;return;
L1e4f:;{a=((i64)y1<<32);}
L1e50:;{int t1=X[atx(r2)];b=(i64)(t1)<<32;}
{set1(b,(int)(b>>32)&(7));fz=sx(b>>32);fv=0;}
{int t1=sx(n5);y1=t1;}
{int t1=sx(b>>32);x1=t1;}
goto L1c05;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r6=r6;S.r7=r7;S.n0=n0;S.n3=n3;S.n4=n4;S.n5=n5;S.n6=n6;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m6=m6;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r6=S.r6;r7=S.r7;n0=S.n0;n3=S.n3;n4=S.n4;n5=S.n5;n6=S.n6;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m6=S.m6;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_1d9e(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r6=S.r6;u32 r7=S.r7;u32 n0=S.n0;u32 n3=S.n3;u32 n4=S.n4;u32 n5=S.n5;u32 n6=S.n6;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m6=S.m6;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc1e01=0;int lc1b32=0;
goto L1d9e;
L1b2b:;{u32 t1=r0;{u32&r=t1;r=(r+0x44)&0xffffff;}int t2=Y[aty(t1)];x0=t2;}
{u32 t1=r0;{u32&r=t1;r=(r+0x30)&0xffffff;}r7=((int)t1)&0xffffff;}
{int t1=Y[0x1ce5];b=0;fz=fe=0;fv=0;x1=t1;}
{set1(b,~(int)(b>>32));fz=sx(b>>32);fv=0;y0=65535;}
lc1b32=x0&0xffffff;if(!lc1b32)goto L1b3a;
L1b34:;{int t1=Y[aty(r7)];a=(i64)(t1)<<32;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;r1=(t2)&0xffffff;}
{set1(a,(int)(a>>32)&(y0));fz=sx(a>>32);fv=0;}
{int t1=sx(a>>32);a=(i64)(t1)<<32;}
{{u64 q=b;fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)!=fv){b=a;r2=r1;} E1b32:if(--lc1b32>0)goto L1b34;
L1b3a:;{int t1=sx(r2);a=(i64)(t1)<<32;}
{set1(a,(int)(a>>32)&(y0));fz=sx(a>>32);fv=0;}
{int t1=sx(a>>32);u32 t2=r0;{u32&r=t2;r=(r+0x4c)&0xffffff;}Y[toy(t2)]=t1;}
SPILL;return;
L1b58:;{int t1=sx(a>>32);a=0;fz=fe=0;fv=0;r3=(t1)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x44)&0xffffff;}int t2=Y[aty(t1)];b=(i64)(t2)<<32;}
{{u64 q=((i64)16<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz<0)==fv){SPILL;f_1b3f(S);FILL;}
{u32 t1=r0;{u32&r=t1;r=(r+0x44)&0xffffff;}int t2=Y[aty(t1)];x0=t2;}
{int t1=sx(r0);b=0;fz=fe=0;fv=0;a=(i64)(t1)<<32;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;set1(b,1);}
{int t1=sx(a>>32);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r1=(t1)&0xffffff;}
{int t1=sx(b>>32);u32 t2=r0;{u32&r=t2;r=(r+0x44)&0xffffff;}Y[toy(t2)]=t1;}
{int t1=sx(r3);u32 t2=r1;{u32&r=t2;r=(r+0x30)&0xffffff;}Y[toy(t2)]=t1;}
goto L1b2b;
L1c05:;{u32 t1=r0;{u32&r=t1;r=(r+0x40)&0xffffff;}int t2=Y[aty(t1)];r1=(t2)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x43)&0xffffff;}int t2=Y[aty(t1)];b=(i64)(t2)<<32;}
{{u64 q=((i64)1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{x0=15;}
{int t1=x1;{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;n4=(t1)&0xffffff;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=lim(b);fv=b==INT64_MIN;b=(i64)(0-(u64)b);fz=fe=b;x1=t1;}
{{u64 q=a;b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{int t1=sx(b>>32);x0=t1;}
{u32 t1=r1;{u32&r=t1;r=(r+0x7)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{int t1=sx(a>>32);fz=fe=b;fv=0;n0=(t1)&0xffffff;}
if(fz==0)goto L1c45;
L1c14:;{{u64 q=((i64)1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
if(fz!=0)goto L1c1c;
{u32 t1=r0;{u32&r=t1;r=(r+0x43)&0xffffff;}int t2=Y[aty(t1)];b=(i64)(t2)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{{u64 q=((i64)1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{int t1=sx(b>>32);n0=(t1)&0xffffff;}
goto L1c45;
L1c1c:;{{u64 q=((i64)1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
if(fz!=0)goto L1c2e;
{u32 t1=r0;{u32&r=t1;r=(r+0x43)&0xffffff;}int t2=Y[aty(t1)];r4=(t2)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x10)&0xffffff;}r3=((int)t1)&0xffffff;}
L1c21:;{r4=(r4-1)&0xffffff;a=0;fz=fe=0;fv=0;}
{b=((i64)x0<<32);y0=-1;}
{bool c=(sx(r4)>>23&1);if(c)goto L1c2c;}
L1c26:;{u32 t1=r3;int t2=Y[aty(t1)];r3=(r3+1)&0xffffff;a=(i64)(t2)<<32;}
{r4=(r4-1)&0xffffff;{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)==fv){{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
if(fz<0)goto L1c2c;
{bool c=(sx(r4)>>23&1)==0;if(c)goto L1c26;}
L1c2c:;{int t1=sx(a>>32);n0=(t1)&0xffffff;}
goto L1c45;
L1c2e:;{{u64 q=((i64)1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
if(fz!=0)goto L1c37;
{u32 t1=r0;{u32&r=t1;r=(r+0xf)&0xffffff;}r3=((int)t1)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x43)&0xffffff;}int t2=Y[aty(t1)];b=(i64)(t2)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{int t1=sx(b>>32);n3=(t1)&0xffffff;}
{u32 t1=r3;{u32&r=t1;r=(r+n3)&0xffffff;}int t2=Y[aty(t1)];n0=(t2)&0xffffff;}
goto L1c45;
L1c37:;{{u64 q=((i64)1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
if(fz!=0)goto L1c3d;
{u32 t1=r0;{u32&r=t1;r=(r+0x43)&0xffffff;}int t2=Y[aty(t1)];r4=(t2)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x20)&0xffffff;}r3=((int)t1)&0xffffff;}
goto L1c21;
L1c3d:;{{u64 q=((i64)1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
if(fz!=0)goto L1c14;
{u32 t1=r0;{u32&r=t1;r=(r+0x1f)&0xffffff;}r3=((int)t1)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x43)&0xffffff;}int t2=Y[aty(t1)];b=(i64)(t2)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{int t1=sx(b>>32);n3=(t1)&0xffffff;}
{u32 t1=r3;{u32&r=t1;r=(r+n3)&0xffffff;}int t2=Y[aty(t1)];n0=(t2)&0xffffff;}
L1c45:;{u32 t1=r0;{u32&r=t1;r=(r+n0)&0xffffff;}int t2=Y[aty(t1)];set0(a,t2);}
{u32 t1=r0;{u32&r=t1;r=(r+0x46)&0xffffff;}int t2=Y[aty(t1)];x0=t2;}
{fv=__builtin_add_overflow(a,((i64)x0*1536<<9),&a);fz=fe=a;}
{{i64 s=a;int n=24;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
goto L1c4f;
L1c4d:;{{u64 q=((i64)3072<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
L1c4f:;{bool c=(sx(a>>32)>>15&1);if(c)goto L1c4d;}
{int t1=sx(a>>32);b=0;fz=fe=0;fv=0;y0=t1;}
{set1(b,127);}
{int t1=sx(b>>32);set1(b,(int)(b>>32)&(y0));fz=sx(b>>32);fv=0;x1=t1;}
{u32 t1=r1;{u32&r=t1;r=(r+0x8)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{r4=(7389)&0xffffff;}
{{u64 q=((i64)2<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz==0||(fz<0)!=fv))goto L1c5c;
{{u64 q=((i64)2<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{{i64 s=a;int n=5;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
goto L1c63;
L1c5c:;{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
if(fz<0)goto L1c63;
{u32 t1=r0;{u32&r=t1;r=(r+0x50)&0xffffff;}int t2=Y[aty(t1)];b=(i64)(t2)<<32;}
{u32 t1=r0;{u32&r=t1;r=(r+0x4f)&0xffffff;}int t2=Y[aty(t1)];x0=t2;}
if(fz!=0){b=((i64)x0<<32);}
L1c63:;{u32 t1=r4;{u32&r=t1;r=(r+n4)&0xffffff;}int t2=Y[aty(t1)];x0=t2;}
{int t1=x1;{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;a=(i64)(t1)<<32;}
if(fz<0)goto L1c93;
{{u64 q=((i64)x1<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz<0)==fv){b=((i64)x1<<32);}
{set1(a,~(int)(a>>32));fz=sx(a>>32);fv=0;}
{set1(a,(int)(a>>32)&(y0));fz=sx(a>>32);fv=0;}
{int t1=Y[0x1ce5];{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t1)<<32;}
{{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{{i64 s=b;int n=16;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{int t1=sx(a>>32);set1(b,t1);}
{{u32 s=(b>>32)&0xffffff;int n=8;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;}
{{i64 s=b;int n=16;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{u32 t1=r0;{u32&r=t1;r=(r+0x30)&0xffffff;}n3=((int)t1)&0xffffff;}
{int t1=sx(a>>32);X[0x0]=t1;}
{int t1=sx(b>>32);Y[0x0]=t1;}
{r3=(0)&0xffffff;}
goto L1c7f;
L1c76:;{u32 t1=r3;{u32&r=t1;r=(r+n3)&0xffffff;}int t2=Y[aty(t1)];b=(i64)(t2)<<32;}
{int t1=X[0x0];y0=t1;}
{{u32 s=(b>>32)&0xffffff;int n=8;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;}
{int t1=sx(r3);set1(b,(int)(b>>32)^(y0));fz=sx(b>>32);fv=0;a=(i64)(t1)<<32;}
{set1(b,(int)(b>>32)&(65280));fz=sx(b>>32);fv=0;}
if(fz==0){SPILL;f_1b3f(S);FILL;}
{r3=(r3+1)&0xffffff;}
L1c7f:;{u32 t1=r0;{u32&r=t1;r=(r+0x44)&0xffffff;}int t2=Y[aty(t1)];y0=t2;}
{int t1=sx(r3);a=(i64)(t1)<<32;}
{int t1=X[0x0],t2=Y[0x0];{u64 q=((i64)y0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;a=(i64)(t1)<<32;b=(i64)(t2)<<32;}
if((fz<0)!=fv)goto L1c76;
{SPILL;f_1c88(S);FILL;}
{a=b;}
goto L1b58;
L1c93:;SPILL;return;
L1d45:;SPILL;return;
L1d9e:;{{u64 q=((i64)1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{u32 t1=r0;{u32&r=t1;r=(r+0x4a)&0xffffff;}int t2=Y[aty(t1)];r5=(t2)&0xffffff;}
{r5=(r5+1)&0xffffff;fz=fe=b;fv=0;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
goto L1dc9;
L1dc9:;{int t1=sx(r5);u32 t2=r0;{u32&r=t2;r=(r+0x4a)&0xffffff;}Y[toy(t2)]=t1;}
goto L1dcd;
L1dcd:;{n0=(69)&0xffffff;}
{bool c=(sx(n4)>>1&1)==0;if(c)goto L1dd1;}
{u32 t1=r0;{u32&r=t1;r=(r+n0)&0xffffff;}int v=Y[aty(t1)];fc=v>>1&1;Y[toy(t1)]=sx(v|0x2);}
L1dd1:;{int t1=sx(a>>32);u32 t2=r0;{u32&r=t2;r=(r+0x47)&0xffffff;}Y[toy(t2)]=t1;}
{int t1=sx(b>>32);u32 t2=r0;{u32&r=t2;r=(r+0x46)&0xffffff;}Y[toy(t2)]=t1;}
{u32 t1=r0;{u32&r=t1;r=(r+0x4d)&0xffffff;}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{fz=fe=a;fv=0;x0=0;}
if(fz==0)goto L1ddd;
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x45)&0xffffff;}Y[toy(t2)]=t1;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x4d)&0xffffff;}Y[toy(t2)]=t1;}
L1ddd:;{u32 t1=r0;{u32&r=t1;r=(r+0x41)&0xffffff;}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)2<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0)goto L1df0;
{u32 t1=r0;{u32&r=t1;r=(r+0x45)&0xffffff;}int t2=Y[aty(t1)];x0=t2;}
{set1(a,3);}
{set1(a,(int)(a>>32)&(x0));fz=sx(a>>32);fv=0;}
{{u64 q=((i64)3<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0)goto L1ded;
{int t1=x0;b=0;fz=fe=0;fv=0;a=(i64)(t1)<<32;}
{{u64 q=((i64)3<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0)goto L1d45;
{int t1=lim(b);u32 t2=r0;{u32&r=t2;r=(r+0x45)&0xffffff;}Y[toy(t2)]=t1;}
goto L1df0;
L1ded:;{int v=x0;fc=v>>3&1;x0=sx(v&~0x8);}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x45)&0xffffff;}Y[toy(t2)]=t1;}
L1df0:;{int t1=X[atx(r2)];a=(i64)(t1)<<32;}
{set1(a,(int)(a>>32)&(112));fz=sx(a>>32);fv=0;}
{{u64 q=((i64)96<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
{int t1=sx(a>>32);y0=t1;}
if(fz==0)goto L1dfa;
{u32 t1=r1;{u32&r=t1;r=(r+0x4)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)43<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0)goto L1e09;
L1dfa:;{u32 t1=r0;{u32&r=t1;r=(r+0x44)&0xffffff;}int t2=Y[aty(t1)];x1=t2;}
{u32 t1=r0;{u32&r=t1;r=(r+0x30)&0xffffff;}r7=((int)t1)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x52)&0xffffff;}int t2=Y[aty(t1)];x0=t2;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;a=(i64)(t2)<<32;}
{{u32 s=(a>>32)&0xffffff;int n=16;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;}
lc1e01=x1&0xffffff;if(!lc1e01)goto L1e09;
L1e03:;{{u32 s=(a>>32)&0xffffff;int n=8;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;}
{set1(a,(int)(a>>32)|(x0));fz=sx(a>>32);fv=0;}
{SPILL;f_1c88(S);FILL;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;a=(i64)(t2)<<32;}
{{u32 s=(a>>32)&0xffffff;int n=16;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;} E1e01:if(--lc1e01>0)goto L1e03;
L1e09:;{int v=X[0x6];fc=v>>5&1;X[0x6]=sx(v&~0x20);}
{int v=X[atx(r2)];fc=v>>3&1;}
if(!fc)goto L1e0d;
{int v=X[0x6];fc=v>>5&1;X[0x6]=sx(v|0x20);}
L1e0d:;{a=((i64)y0<<32);}
{{u64 q=((i64)112<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0)goto L1e19;
{u32 t1=r0;{u32&r=t1;r=(r+0x43)&0xffffff;}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{int t1=X[0x11];{u64 q=((i64)y1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t1;}
{int t1=sx(a>>32);x1=t1;}
{a=((i64)(x0&0xffffff)*(i64)(x1&0xffffff)<<9);fv=0;fz=fe=a;}
{{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)y1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
goto L1e50;
L1e19:;{{u64 q=((i64)96<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0)goto L1e2b;
{int t1=X[atx(r2)];b=(i64)(t1)<<32;}
{set1(b,(int)(b>>32)&(7));fz=sx(b>>32);fv=0;}
{int t1=sx(b>>32);n6=(t1)&0xffffff;}
{int t1=y1;a=((i64)y1<<32);r6=(t1)&0xffffff;}
L1e20:;{int t1=sx(n6);x1=t1;}
{int t1=sx(n5);y1=t1;}
{r6=(r6+1)&0xffffff;}
{SPILL;f_1c05(S);FILL;}
{int t1=sx(r6);a=(i64)(t1)<<32;}
{u32 t1=r0;{u32&r=t1;r=(r+0x43)&0xffffff;}int t2=Y[aty(t1)];x0=t2;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)!=fv)goto L1e20;
SPILL;return;
L1e2b:;{int t1=y1;set1(b,t1);}
{{u64 q=((i64)48<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0)goto L1e4f;
{{u64 q=((i64)80<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0)goto L1e3d;
{int t1=X[atx(r2)];a=((i64)y1<<32);b=(i64)(t1)<<32;}
{set1(b,(int)(b>>32)&(7));fz=sx(b>>32);fv=0;}
{int t1=sx(n5);y1=t1;}
{int t1=sx(b>>32);x1=t1;}
{int t1=sx(r2);r6=(t1)&0xffffff;}
{SPILL;f_1c05(S);FILL;}
{int t1=sx(r6);r2=(t1)&0xffffff;}
L1e39:;{u32 t1=r0;{u32&r=t1;r=(r+0x43)&0xffffff;}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
goto L1e50;
L1e3d:;{{u64 q=((i64)64<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0)goto L1e39;
{{u64 q=((i64)32<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
{u32 t1=r0;{u32&r=t1;r=(r+0x47)&0xffffff;}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
if(fz!=0)goto L1e50;
{u32 t1=r0;{u32&r=t1;r=(r+0x43)&0xffffff;}int t2=Y[aty(t1)];b=(i64)(t2)<<32;}
{{u64 q=((i64)1<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if(fz!=0)goto L1e50;
{SPILL;f_1e50(S);FILL;}
{u32 t1=r0;{u32&r=t1;r=(r+0x47)&0xffffff;}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{int t1=sx(a>>32);u32 t2=r0;{u32&r=t2;r=(r+0x47)&0xffffff;}Y[toy(t2)]=t1;}
SPILL;return;
L1e4f:;{a=((i64)y1<<32);}
L1e50:;{int t1=X[atx(r2)];b=(i64)(t1)<<32;}
{set1(b,(int)(b>>32)&(7));fz=sx(b>>32);fv=0;}
{int t1=sx(n5);y1=t1;}
{int t1=sx(b>>32);x1=t1;}
goto L1c05;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r6=r6;S.r7=r7;S.n0=n0;S.n3=n3;S.n4=n4;S.n5=n5;S.n6=n6;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m6=m6;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r6=S.r6;r7=S.r7;n0=S.n0;n3=S.n3;n4=S.n4;n5=S.n5;n6=S.n6;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m6=S.m6;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_1dcc(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r6=S.r6;u32 r7=S.r7;u32 n0=S.n0;u32 n3=S.n3;u32 n4=S.n4;u32 n5=S.n5;u32 n6=S.n6;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m6=S.m6;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc1e01=0;int lc1b32=0;
goto L1dcc;
L1b2b:;{u32 t1=r0;{u32&r=t1;r=(r+0x44)&0xffffff;}int t2=Y[aty(t1)];x0=t2;}
{u32 t1=r0;{u32&r=t1;r=(r+0x30)&0xffffff;}r7=((int)t1)&0xffffff;}
{int t1=Y[0x1ce5];b=0;fz=fe=0;fv=0;x1=t1;}
{set1(b,~(int)(b>>32));fz=sx(b>>32);fv=0;y0=65535;}
lc1b32=x0&0xffffff;if(!lc1b32)goto L1b3a;
L1b34:;{int t1=Y[aty(r7)];a=(i64)(t1)<<32;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;r1=(t2)&0xffffff;}
{set1(a,(int)(a>>32)&(y0));fz=sx(a>>32);fv=0;}
{int t1=sx(a>>32);a=(i64)(t1)<<32;}
{{u64 q=b;fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)!=fv){b=a;r2=r1;} E1b32:if(--lc1b32>0)goto L1b34;
L1b3a:;{int t1=sx(r2);a=(i64)(t1)<<32;}
{set1(a,(int)(a>>32)&(y0));fz=sx(a>>32);fv=0;}
{int t1=sx(a>>32);u32 t2=r0;{u32&r=t2;r=(r+0x4c)&0xffffff;}Y[toy(t2)]=t1;}
SPILL;return;
L1b58:;{int t1=sx(a>>32);a=0;fz=fe=0;fv=0;r3=(t1)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x44)&0xffffff;}int t2=Y[aty(t1)];b=(i64)(t2)<<32;}
{{u64 q=((i64)16<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz<0)==fv){SPILL;f_1b3f(S);FILL;}
{u32 t1=r0;{u32&r=t1;r=(r+0x44)&0xffffff;}int t2=Y[aty(t1)];x0=t2;}
{int t1=sx(r0);b=0;fz=fe=0;fv=0;a=(i64)(t1)<<32;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;set1(b,1);}
{int t1=sx(a>>32);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r1=(t1)&0xffffff;}
{int t1=sx(b>>32);u32 t2=r0;{u32&r=t2;r=(r+0x44)&0xffffff;}Y[toy(t2)]=t1;}
{int t1=sx(r3);u32 t2=r1;{u32&r=t2;r=(r+0x30)&0xffffff;}Y[toy(t2)]=t1;}
goto L1b2b;
L1c05:;{u32 t1=r0;{u32&r=t1;r=(r+0x40)&0xffffff;}int t2=Y[aty(t1)];r1=(t2)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x43)&0xffffff;}int t2=Y[aty(t1)];b=(i64)(t2)<<32;}
{{u64 q=((i64)1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{x0=15;}
{int t1=x1;{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;n4=(t1)&0xffffff;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=lim(b);fv=b==INT64_MIN;b=(i64)(0-(u64)b);fz=fe=b;x1=t1;}
{{u64 q=a;b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{int t1=sx(b>>32);x0=t1;}
{u32 t1=r1;{u32&r=t1;r=(r+0x7)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{int t1=sx(a>>32);fz=fe=b;fv=0;n0=(t1)&0xffffff;}
if(fz==0)goto L1c45;
L1c14:;{{u64 q=((i64)1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
if(fz!=0)goto L1c1c;
{u32 t1=r0;{u32&r=t1;r=(r+0x43)&0xffffff;}int t2=Y[aty(t1)];b=(i64)(t2)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{{u64 q=((i64)1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{int t1=sx(b>>32);n0=(t1)&0xffffff;}
goto L1c45;
L1c1c:;{{u64 q=((i64)1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
if(fz!=0)goto L1c2e;
{u32 t1=r0;{u32&r=t1;r=(r+0x43)&0xffffff;}int t2=Y[aty(t1)];r4=(t2)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x10)&0xffffff;}r3=((int)t1)&0xffffff;}
L1c21:;{r4=(r4-1)&0xffffff;a=0;fz=fe=0;fv=0;}
{b=((i64)x0<<32);y0=-1;}
{bool c=(sx(r4)>>23&1);if(c)goto L1c2c;}
L1c26:;{u32 t1=r3;int t2=Y[aty(t1)];r3=(r3+1)&0xffffff;a=(i64)(t2)<<32;}
{r4=(r4-1)&0xffffff;{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)==fv){{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
if(fz<0)goto L1c2c;
{bool c=(sx(r4)>>23&1)==0;if(c)goto L1c26;}
L1c2c:;{int t1=sx(a>>32);n0=(t1)&0xffffff;}
goto L1c45;
L1c2e:;{{u64 q=((i64)1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
if(fz!=0)goto L1c37;
{u32 t1=r0;{u32&r=t1;r=(r+0xf)&0xffffff;}r3=((int)t1)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x43)&0xffffff;}int t2=Y[aty(t1)];b=(i64)(t2)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{int t1=sx(b>>32);n3=(t1)&0xffffff;}
{u32 t1=r3;{u32&r=t1;r=(r+n3)&0xffffff;}int t2=Y[aty(t1)];n0=(t2)&0xffffff;}
goto L1c45;
L1c37:;{{u64 q=((i64)1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
if(fz!=0)goto L1c3d;
{u32 t1=r0;{u32&r=t1;r=(r+0x43)&0xffffff;}int t2=Y[aty(t1)];r4=(t2)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x20)&0xffffff;}r3=((int)t1)&0xffffff;}
goto L1c21;
L1c3d:;{{u64 q=((i64)1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
if(fz!=0)goto L1c14;
{u32 t1=r0;{u32&r=t1;r=(r+0x1f)&0xffffff;}r3=((int)t1)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x43)&0xffffff;}int t2=Y[aty(t1)];b=(i64)(t2)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{int t1=sx(b>>32);n3=(t1)&0xffffff;}
{u32 t1=r3;{u32&r=t1;r=(r+n3)&0xffffff;}int t2=Y[aty(t1)];n0=(t2)&0xffffff;}
L1c45:;{u32 t1=r0;{u32&r=t1;r=(r+n0)&0xffffff;}int t2=Y[aty(t1)];set0(a,t2);}
{u32 t1=r0;{u32&r=t1;r=(r+0x46)&0xffffff;}int t2=Y[aty(t1)];x0=t2;}
{fv=__builtin_add_overflow(a,((i64)x0*1536<<9),&a);fz=fe=a;}
{{i64 s=a;int n=24;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
goto L1c4f;
L1c4d:;{{u64 q=((i64)3072<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
L1c4f:;{bool c=(sx(a>>32)>>15&1);if(c)goto L1c4d;}
{int t1=sx(a>>32);b=0;fz=fe=0;fv=0;y0=t1;}
{set1(b,127);}
{int t1=sx(b>>32);set1(b,(int)(b>>32)&(y0));fz=sx(b>>32);fv=0;x1=t1;}
{u32 t1=r1;{u32&r=t1;r=(r+0x8)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{r4=(7389)&0xffffff;}
{{u64 q=((i64)2<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz==0||(fz<0)!=fv))goto L1c5c;
{{u64 q=((i64)2<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{{i64 s=a;int n=5;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
goto L1c63;
L1c5c:;{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
if(fz<0)goto L1c63;
{u32 t1=r0;{u32&r=t1;r=(r+0x50)&0xffffff;}int t2=Y[aty(t1)];b=(i64)(t2)<<32;}
{u32 t1=r0;{u32&r=t1;r=(r+0x4f)&0xffffff;}int t2=Y[aty(t1)];x0=t2;}
if(fz!=0){b=((i64)x0<<32);}
L1c63:;{u32 t1=r4;{u32&r=t1;r=(r+n4)&0xffffff;}int t2=Y[aty(t1)];x0=t2;}
{int t1=x1;{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;a=(i64)(t1)<<32;}
if(fz<0)goto L1c93;
{{u64 q=((i64)x1<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz<0)==fv){b=((i64)x1<<32);}
{set1(a,~(int)(a>>32));fz=sx(a>>32);fv=0;}
{set1(a,(int)(a>>32)&(y0));fz=sx(a>>32);fv=0;}
{int t1=Y[0x1ce5];{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t1)<<32;}
{{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{{i64 s=b;int n=16;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{int t1=sx(a>>32);set1(b,t1);}
{{u32 s=(b>>32)&0xffffff;int n=8;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;}
{{i64 s=b;int n=16;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{u32 t1=r0;{u32&r=t1;r=(r+0x30)&0xffffff;}n3=((int)t1)&0xffffff;}
{int t1=sx(a>>32);X[0x0]=t1;}
{int t1=sx(b>>32);Y[0x0]=t1;}
{r3=(0)&0xffffff;}
goto L1c7f;
L1c76:;{u32 t1=r3;{u32&r=t1;r=(r+n3)&0xffffff;}int t2=Y[aty(t1)];b=(i64)(t2)<<32;}
{int t1=X[0x0];y0=t1;}
{{u32 s=(b>>32)&0xffffff;int n=8;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;}
{int t1=sx(r3);set1(b,(int)(b>>32)^(y0));fz=sx(b>>32);fv=0;a=(i64)(t1)<<32;}
{set1(b,(int)(b>>32)&(65280));fz=sx(b>>32);fv=0;}
if(fz==0){SPILL;f_1b3f(S);FILL;}
{r3=(r3+1)&0xffffff;}
L1c7f:;{u32 t1=r0;{u32&r=t1;r=(r+0x44)&0xffffff;}int t2=Y[aty(t1)];y0=t2;}
{int t1=sx(r3);a=(i64)(t1)<<32;}
{int t1=X[0x0],t2=Y[0x0];{u64 q=((i64)y0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;a=(i64)(t1)<<32;b=(i64)(t2)<<32;}
if((fz<0)!=fv)goto L1c76;
{SPILL;f_1c88(S);FILL;}
{a=b;}
goto L1b58;
L1c93:;SPILL;return;
L1d45:;SPILL;return;
L1dcc:;{u32 t1=r1;{u32&r=t1;r=(r+0x5)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{n0=(69)&0xffffff;}
{bool c=(sx(n4)>>1&1)==0;if(c)goto L1dd1;}
{u32 t1=r0;{u32&r=t1;r=(r+n0)&0xffffff;}int v=Y[aty(t1)];fc=v>>1&1;Y[toy(t1)]=sx(v|0x2);}
L1dd1:;{int t1=sx(a>>32);u32 t2=r0;{u32&r=t2;r=(r+0x47)&0xffffff;}Y[toy(t2)]=t1;}
{int t1=sx(b>>32);u32 t2=r0;{u32&r=t2;r=(r+0x46)&0xffffff;}Y[toy(t2)]=t1;}
{u32 t1=r0;{u32&r=t1;r=(r+0x4d)&0xffffff;}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{fz=fe=a;fv=0;x0=0;}
if(fz==0)goto L1ddd;
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x45)&0xffffff;}Y[toy(t2)]=t1;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x4d)&0xffffff;}Y[toy(t2)]=t1;}
L1ddd:;{u32 t1=r0;{u32&r=t1;r=(r+0x41)&0xffffff;}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)2<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0)goto L1df0;
{u32 t1=r0;{u32&r=t1;r=(r+0x45)&0xffffff;}int t2=Y[aty(t1)];x0=t2;}
{set1(a,3);}
{set1(a,(int)(a>>32)&(x0));fz=sx(a>>32);fv=0;}
{{u64 q=((i64)3<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0)goto L1ded;
{int t1=x0;b=0;fz=fe=0;fv=0;a=(i64)(t1)<<32;}
{{u64 q=((i64)3<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0)goto L1d45;
{int t1=lim(b);u32 t2=r0;{u32&r=t2;r=(r+0x45)&0xffffff;}Y[toy(t2)]=t1;}
goto L1df0;
L1ded:;{int v=x0;fc=v>>3&1;x0=sx(v&~0x8);}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x45)&0xffffff;}Y[toy(t2)]=t1;}
L1df0:;{int t1=X[atx(r2)];a=(i64)(t1)<<32;}
{set1(a,(int)(a>>32)&(112));fz=sx(a>>32);fv=0;}
{{u64 q=((i64)96<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
{int t1=sx(a>>32);y0=t1;}
if(fz==0)goto L1dfa;
{u32 t1=r1;{u32&r=t1;r=(r+0x4)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)43<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0)goto L1e09;
L1dfa:;{u32 t1=r0;{u32&r=t1;r=(r+0x44)&0xffffff;}int t2=Y[aty(t1)];x1=t2;}
{u32 t1=r0;{u32&r=t1;r=(r+0x30)&0xffffff;}r7=((int)t1)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x52)&0xffffff;}int t2=Y[aty(t1)];x0=t2;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;a=(i64)(t2)<<32;}
{{u32 s=(a>>32)&0xffffff;int n=16;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;}
lc1e01=x1&0xffffff;if(!lc1e01)goto L1e09;
L1e03:;{{u32 s=(a>>32)&0xffffff;int n=8;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;}
{set1(a,(int)(a>>32)|(x0));fz=sx(a>>32);fv=0;}
{SPILL;f_1c88(S);FILL;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;a=(i64)(t2)<<32;}
{{u32 s=(a>>32)&0xffffff;int n=16;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;} E1e01:if(--lc1e01>0)goto L1e03;
L1e09:;{int v=X[0x6];fc=v>>5&1;X[0x6]=sx(v&~0x20);}
{int v=X[atx(r2)];fc=v>>3&1;}
if(!fc)goto L1e0d;
{int v=X[0x6];fc=v>>5&1;X[0x6]=sx(v|0x20);}
L1e0d:;{a=((i64)y0<<32);}
{{u64 q=((i64)112<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0)goto L1e19;
{u32 t1=r0;{u32&r=t1;r=(r+0x43)&0xffffff;}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{int t1=X[0x11];{u64 q=((i64)y1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t1;}
{int t1=sx(a>>32);x1=t1;}
{a=((i64)(x0&0xffffff)*(i64)(x1&0xffffff)<<9);fv=0;fz=fe=a;}
{{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)y1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
goto L1e50;
L1e19:;{{u64 q=((i64)96<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0)goto L1e2b;
{int t1=X[atx(r2)];b=(i64)(t1)<<32;}
{set1(b,(int)(b>>32)&(7));fz=sx(b>>32);fv=0;}
{int t1=sx(b>>32);n6=(t1)&0xffffff;}
{int t1=y1;a=((i64)y1<<32);r6=(t1)&0xffffff;}
L1e20:;{int t1=sx(n6);x1=t1;}
{int t1=sx(n5);y1=t1;}
{r6=(r6+1)&0xffffff;}
{SPILL;f_1c05(S);FILL;}
{int t1=sx(r6);a=(i64)(t1)<<32;}
{u32 t1=r0;{u32&r=t1;r=(r+0x43)&0xffffff;}int t2=Y[aty(t1)];x0=t2;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)!=fv)goto L1e20;
SPILL;return;
L1e2b:;{int t1=y1;set1(b,t1);}
{{u64 q=((i64)48<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0)goto L1e4f;
{{u64 q=((i64)80<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0)goto L1e3d;
{int t1=X[atx(r2)];a=((i64)y1<<32);b=(i64)(t1)<<32;}
{set1(b,(int)(b>>32)&(7));fz=sx(b>>32);fv=0;}
{int t1=sx(n5);y1=t1;}
{int t1=sx(b>>32);x1=t1;}
{int t1=sx(r2);r6=(t1)&0xffffff;}
{SPILL;f_1c05(S);FILL;}
{int t1=sx(r6);r2=(t1)&0xffffff;}
L1e39:;{u32 t1=r0;{u32&r=t1;r=(r+0x43)&0xffffff;}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
goto L1e50;
L1e3d:;{{u64 q=((i64)64<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0)goto L1e39;
{{u64 q=((i64)32<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
{u32 t1=r0;{u32&r=t1;r=(r+0x47)&0xffffff;}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
if(fz!=0)goto L1e50;
{u32 t1=r0;{u32&r=t1;r=(r+0x43)&0xffffff;}int t2=Y[aty(t1)];b=(i64)(t2)<<32;}
{{u64 q=((i64)1<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if(fz!=0)goto L1e50;
{SPILL;f_1e50(S);FILL;}
{u32 t1=r0;{u32&r=t1;r=(r+0x47)&0xffffff;}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{int t1=sx(a>>32);u32 t2=r0;{u32&r=t2;r=(r+0x47)&0xffffff;}Y[toy(t2)]=t1;}
SPILL;return;
L1e4f:;{a=((i64)y1<<32);}
L1e50:;{int t1=X[atx(r2)];b=(i64)(t1)<<32;}
{set1(b,(int)(b>>32)&(7));fz=sx(b>>32);fv=0;}
{int t1=sx(n5);y1=t1;}
{int t1=sx(b>>32);x1=t1;}
goto L1c05;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r6=r6;S.r7=r7;S.n0=n0;S.n3=n3;S.n4=n4;S.n5=n5;S.n6=n6;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m6=m6;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r6=S.r6;r7=S.r7;n0=S.n0;n3=S.n3;n4=S.n4;n5=S.n5;n6=S.n6;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m6=S.m6;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_1de0(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r6=S.r6;u32 r7=S.r7;u32 n0=S.n0;u32 n3=S.n3;u32 n4=S.n4;u32 n5=S.n5;u32 n6=S.n6;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m6=S.m6;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc1e01=0;int lc1b32=0;
goto L1de0;
L1b2b:;{u32 t1=r0;{u32&r=t1;r=(r+0x44)&0xffffff;}int t2=Y[aty(t1)];x0=t2;}
{u32 t1=r0;{u32&r=t1;r=(r+0x30)&0xffffff;}r7=((int)t1)&0xffffff;}
{int t1=Y[0x1ce5];b=0;fz=fe=0;fv=0;x1=t1;}
{set1(b,~(int)(b>>32));fz=sx(b>>32);fv=0;y0=65535;}
lc1b32=x0&0xffffff;if(!lc1b32)goto L1b3a;
L1b34:;{int t1=Y[aty(r7)];a=(i64)(t1)<<32;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;r1=(t2)&0xffffff;}
{set1(a,(int)(a>>32)&(y0));fz=sx(a>>32);fv=0;}
{int t1=sx(a>>32);a=(i64)(t1)<<32;}
{{u64 q=b;fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)!=fv){b=a;r2=r1;} E1b32:if(--lc1b32>0)goto L1b34;
L1b3a:;{int t1=sx(r2);a=(i64)(t1)<<32;}
{set1(a,(int)(a>>32)&(y0));fz=sx(a>>32);fv=0;}
{int t1=sx(a>>32);u32 t2=r0;{u32&r=t2;r=(r+0x4c)&0xffffff;}Y[toy(t2)]=t1;}
SPILL;return;
L1b58:;{int t1=sx(a>>32);a=0;fz=fe=0;fv=0;r3=(t1)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x44)&0xffffff;}int t2=Y[aty(t1)];b=(i64)(t2)<<32;}
{{u64 q=((i64)16<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz<0)==fv){SPILL;f_1b3f(S);FILL;}
{u32 t1=r0;{u32&r=t1;r=(r+0x44)&0xffffff;}int t2=Y[aty(t1)];x0=t2;}
{int t1=sx(r0);b=0;fz=fe=0;fv=0;a=(i64)(t1)<<32;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;set1(b,1);}
{int t1=sx(a>>32);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r1=(t1)&0xffffff;}
{int t1=sx(b>>32);u32 t2=r0;{u32&r=t2;r=(r+0x44)&0xffffff;}Y[toy(t2)]=t1;}
{int t1=sx(r3);u32 t2=r1;{u32&r=t2;r=(r+0x30)&0xffffff;}Y[toy(t2)]=t1;}
goto L1b2b;
L1c05:;{u32 t1=r0;{u32&r=t1;r=(r+0x40)&0xffffff;}int t2=Y[aty(t1)];r1=(t2)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x43)&0xffffff;}int t2=Y[aty(t1)];b=(i64)(t2)<<32;}
{{u64 q=((i64)1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{x0=15;}
{int t1=x1;{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;n4=(t1)&0xffffff;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=lim(b);fv=b==INT64_MIN;b=(i64)(0-(u64)b);fz=fe=b;x1=t1;}
{{u64 q=a;b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{int t1=sx(b>>32);x0=t1;}
{u32 t1=r1;{u32&r=t1;r=(r+0x7)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{int t1=sx(a>>32);fz=fe=b;fv=0;n0=(t1)&0xffffff;}
if(fz==0)goto L1c45;
L1c14:;{{u64 q=((i64)1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
if(fz!=0)goto L1c1c;
{u32 t1=r0;{u32&r=t1;r=(r+0x43)&0xffffff;}int t2=Y[aty(t1)];b=(i64)(t2)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{{u64 q=((i64)1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{int t1=sx(b>>32);n0=(t1)&0xffffff;}
goto L1c45;
L1c1c:;{{u64 q=((i64)1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
if(fz!=0)goto L1c2e;
{u32 t1=r0;{u32&r=t1;r=(r+0x43)&0xffffff;}int t2=Y[aty(t1)];r4=(t2)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x10)&0xffffff;}r3=((int)t1)&0xffffff;}
L1c21:;{r4=(r4-1)&0xffffff;a=0;fz=fe=0;fv=0;}
{b=((i64)x0<<32);y0=-1;}
{bool c=(sx(r4)>>23&1);if(c)goto L1c2c;}
L1c26:;{u32 t1=r3;int t2=Y[aty(t1)];r3=(r3+1)&0xffffff;a=(i64)(t2)<<32;}
{r4=(r4-1)&0xffffff;{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)==fv){{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
if(fz<0)goto L1c2c;
{bool c=(sx(r4)>>23&1)==0;if(c)goto L1c26;}
L1c2c:;{int t1=sx(a>>32);n0=(t1)&0xffffff;}
goto L1c45;
L1c2e:;{{u64 q=((i64)1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
if(fz!=0)goto L1c37;
{u32 t1=r0;{u32&r=t1;r=(r+0xf)&0xffffff;}r3=((int)t1)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x43)&0xffffff;}int t2=Y[aty(t1)];b=(i64)(t2)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{int t1=sx(b>>32);n3=(t1)&0xffffff;}
{u32 t1=r3;{u32&r=t1;r=(r+n3)&0xffffff;}int t2=Y[aty(t1)];n0=(t2)&0xffffff;}
goto L1c45;
L1c37:;{{u64 q=((i64)1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
if(fz!=0)goto L1c3d;
{u32 t1=r0;{u32&r=t1;r=(r+0x43)&0xffffff;}int t2=Y[aty(t1)];r4=(t2)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x20)&0xffffff;}r3=((int)t1)&0xffffff;}
goto L1c21;
L1c3d:;{{u64 q=((i64)1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
if(fz!=0)goto L1c14;
{u32 t1=r0;{u32&r=t1;r=(r+0x1f)&0xffffff;}r3=((int)t1)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x43)&0xffffff;}int t2=Y[aty(t1)];b=(i64)(t2)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{int t1=sx(b>>32);n3=(t1)&0xffffff;}
{u32 t1=r3;{u32&r=t1;r=(r+n3)&0xffffff;}int t2=Y[aty(t1)];n0=(t2)&0xffffff;}
L1c45:;{u32 t1=r0;{u32&r=t1;r=(r+n0)&0xffffff;}int t2=Y[aty(t1)];set0(a,t2);}
{u32 t1=r0;{u32&r=t1;r=(r+0x46)&0xffffff;}int t2=Y[aty(t1)];x0=t2;}
{fv=__builtin_add_overflow(a,((i64)x0*1536<<9),&a);fz=fe=a;}
{{i64 s=a;int n=24;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
goto L1c4f;
L1c4d:;{{u64 q=((i64)3072<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
L1c4f:;{bool c=(sx(a>>32)>>15&1);if(c)goto L1c4d;}
{int t1=sx(a>>32);b=0;fz=fe=0;fv=0;y0=t1;}
{set1(b,127);}
{int t1=sx(b>>32);set1(b,(int)(b>>32)&(y0));fz=sx(b>>32);fv=0;x1=t1;}
{u32 t1=r1;{u32&r=t1;r=(r+0x8)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{r4=(7389)&0xffffff;}
{{u64 q=((i64)2<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz==0||(fz<0)!=fv))goto L1c5c;
{{u64 q=((i64)2<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{{i64 s=a;int n=5;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
goto L1c63;
L1c5c:;{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
if(fz<0)goto L1c63;
{u32 t1=r0;{u32&r=t1;r=(r+0x50)&0xffffff;}int t2=Y[aty(t1)];b=(i64)(t2)<<32;}
{u32 t1=r0;{u32&r=t1;r=(r+0x4f)&0xffffff;}int t2=Y[aty(t1)];x0=t2;}
if(fz!=0){b=((i64)x0<<32);}
L1c63:;{u32 t1=r4;{u32&r=t1;r=(r+n4)&0xffffff;}int t2=Y[aty(t1)];x0=t2;}
{int t1=x1;{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;a=(i64)(t1)<<32;}
if(fz<0)goto L1c93;
{{u64 q=((i64)x1<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz<0)==fv){b=((i64)x1<<32);}
{set1(a,~(int)(a>>32));fz=sx(a>>32);fv=0;}
{set1(a,(int)(a>>32)&(y0));fz=sx(a>>32);fv=0;}
{int t1=Y[0x1ce5];{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t1)<<32;}
{{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{{i64 s=b;int n=16;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{int t1=sx(a>>32);set1(b,t1);}
{{u32 s=(b>>32)&0xffffff;int n=8;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;}
{{i64 s=b;int n=16;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{u32 t1=r0;{u32&r=t1;r=(r+0x30)&0xffffff;}n3=((int)t1)&0xffffff;}
{int t1=sx(a>>32);X[0x0]=t1;}
{int t1=sx(b>>32);Y[0x0]=t1;}
{r3=(0)&0xffffff;}
goto L1c7f;
L1c76:;{u32 t1=r3;{u32&r=t1;r=(r+n3)&0xffffff;}int t2=Y[aty(t1)];b=(i64)(t2)<<32;}
{int t1=X[0x0];y0=t1;}
{{u32 s=(b>>32)&0xffffff;int n=8;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;}
{int t1=sx(r3);set1(b,(int)(b>>32)^(y0));fz=sx(b>>32);fv=0;a=(i64)(t1)<<32;}
{set1(b,(int)(b>>32)&(65280));fz=sx(b>>32);fv=0;}
if(fz==0){SPILL;f_1b3f(S);FILL;}
{r3=(r3+1)&0xffffff;}
L1c7f:;{u32 t1=r0;{u32&r=t1;r=(r+0x44)&0xffffff;}int t2=Y[aty(t1)];y0=t2;}
{int t1=sx(r3);a=(i64)(t1)<<32;}
{int t1=X[0x0],t2=Y[0x0];{u64 q=((i64)y0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;a=(i64)(t1)<<32;b=(i64)(t2)<<32;}
if((fz<0)!=fv)goto L1c76;
{SPILL;f_1c88(S);FILL;}
{a=b;}
goto L1b58;
L1c93:;SPILL;return;
L1d45:;SPILL;return;
L1de0:;if(fz!=0)goto L1df0;
{u32 t1=r0;{u32&r=t1;r=(r+0x45)&0xffffff;}int t2=Y[aty(t1)];x0=t2;}
{set1(a,3);}
{set1(a,(int)(a>>32)&(x0));fz=sx(a>>32);fv=0;}
{{u64 q=((i64)3<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0)goto L1ded;
{int t1=x0;b=0;fz=fe=0;fv=0;a=(i64)(t1)<<32;}
{{u64 q=((i64)3<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0)goto L1d45;
{int t1=lim(b);u32 t2=r0;{u32&r=t2;r=(r+0x45)&0xffffff;}Y[toy(t2)]=t1;}
goto L1df0;
L1ded:;{int v=x0;fc=v>>3&1;x0=sx(v&~0x8);}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x45)&0xffffff;}Y[toy(t2)]=t1;}
L1df0:;{int t1=X[atx(r2)];a=(i64)(t1)<<32;}
{set1(a,(int)(a>>32)&(112));fz=sx(a>>32);fv=0;}
{{u64 q=((i64)96<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
{int t1=sx(a>>32);y0=t1;}
if(fz==0)goto L1dfa;
{u32 t1=r1;{u32&r=t1;r=(r+0x4)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)43<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0)goto L1e09;
L1dfa:;{u32 t1=r0;{u32&r=t1;r=(r+0x44)&0xffffff;}int t2=Y[aty(t1)];x1=t2;}
{u32 t1=r0;{u32&r=t1;r=(r+0x30)&0xffffff;}r7=((int)t1)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x52)&0xffffff;}int t2=Y[aty(t1)];x0=t2;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;a=(i64)(t2)<<32;}
{{u32 s=(a>>32)&0xffffff;int n=16;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;}
lc1e01=x1&0xffffff;if(!lc1e01)goto L1e09;
L1e03:;{{u32 s=(a>>32)&0xffffff;int n=8;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;}
{set1(a,(int)(a>>32)|(x0));fz=sx(a>>32);fv=0;}
{SPILL;f_1c88(S);FILL;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;a=(i64)(t2)<<32;}
{{u32 s=(a>>32)&0xffffff;int n=16;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;} E1e01:if(--lc1e01>0)goto L1e03;
L1e09:;{int v=X[0x6];fc=v>>5&1;X[0x6]=sx(v&~0x20);}
{int v=X[atx(r2)];fc=v>>3&1;}
if(!fc)goto L1e0d;
{int v=X[0x6];fc=v>>5&1;X[0x6]=sx(v|0x20);}
L1e0d:;{a=((i64)y0<<32);}
{{u64 q=((i64)112<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0)goto L1e19;
{u32 t1=r0;{u32&r=t1;r=(r+0x43)&0xffffff;}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{int t1=X[0x11];{u64 q=((i64)y1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t1;}
{int t1=sx(a>>32);x1=t1;}
{a=((i64)(x0&0xffffff)*(i64)(x1&0xffffff)<<9);fv=0;fz=fe=a;}
{{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)y1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
goto L1e50;
L1e19:;{{u64 q=((i64)96<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0)goto L1e2b;
{int t1=X[atx(r2)];b=(i64)(t1)<<32;}
{set1(b,(int)(b>>32)&(7));fz=sx(b>>32);fv=0;}
{int t1=sx(b>>32);n6=(t1)&0xffffff;}
{int t1=y1;a=((i64)y1<<32);r6=(t1)&0xffffff;}
L1e20:;{int t1=sx(n6);x1=t1;}
{int t1=sx(n5);y1=t1;}
{r6=(r6+1)&0xffffff;}
{SPILL;f_1c05(S);FILL;}
{int t1=sx(r6);a=(i64)(t1)<<32;}
{u32 t1=r0;{u32&r=t1;r=(r+0x43)&0xffffff;}int t2=Y[aty(t1)];x0=t2;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)!=fv)goto L1e20;
SPILL;return;
L1e2b:;{int t1=y1;set1(b,t1);}
{{u64 q=((i64)48<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0)goto L1e4f;
{{u64 q=((i64)80<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0)goto L1e3d;
{int t1=X[atx(r2)];a=((i64)y1<<32);b=(i64)(t1)<<32;}
{set1(b,(int)(b>>32)&(7));fz=sx(b>>32);fv=0;}
{int t1=sx(n5);y1=t1;}
{int t1=sx(b>>32);x1=t1;}
{int t1=sx(r2);r6=(t1)&0xffffff;}
{SPILL;f_1c05(S);FILL;}
{int t1=sx(r6);r2=(t1)&0xffffff;}
L1e39:;{u32 t1=r0;{u32&r=t1;r=(r+0x43)&0xffffff;}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
goto L1e50;
L1e3d:;{{u64 q=((i64)64<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0)goto L1e39;
{{u64 q=((i64)32<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
{u32 t1=r0;{u32&r=t1;r=(r+0x47)&0xffffff;}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
if(fz!=0)goto L1e50;
{u32 t1=r0;{u32&r=t1;r=(r+0x43)&0xffffff;}int t2=Y[aty(t1)];b=(i64)(t2)<<32;}
{{u64 q=((i64)1<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if(fz!=0)goto L1e50;
{SPILL;f_1e50(S);FILL;}
{u32 t1=r0;{u32&r=t1;r=(r+0x47)&0xffffff;}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{int t1=sx(a>>32);u32 t2=r0;{u32&r=t2;r=(r+0x47)&0xffffff;}Y[toy(t2)]=t1;}
SPILL;return;
L1e4f:;{a=((i64)y1<<32);}
L1e50:;{int t1=X[atx(r2)];b=(i64)(t1)<<32;}
{set1(b,(int)(b>>32)&(7));fz=sx(b>>32);fv=0;}
{int t1=sx(n5);y1=t1;}
{int t1=sx(b>>32);x1=t1;}
goto L1c05;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r6=r6;S.r7=r7;S.n0=n0;S.n3=n3;S.n4=n4;S.n5=n5;S.n6=n6;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m6=m6;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r6=S.r6;r7=S.r7;n0=S.n0;n3=S.n3;n4=S.n4;n5=S.n5;n6=S.n6;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m6=S.m6;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_1dec(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r6=S.r6;u32 r7=S.r7;u32 n0=S.n0;u32 n3=S.n3;u32 n4=S.n4;u32 n5=S.n5;u32 n6=S.n6;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m6=S.m6;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc1e01=0;int lc1b32=0;
goto L1dec;
L1b2b:;{u32 t1=r0;{u32&r=t1;r=(r+0x44)&0xffffff;}int t2=Y[aty(t1)];x0=t2;}
{u32 t1=r0;{u32&r=t1;r=(r+0x30)&0xffffff;}r7=((int)t1)&0xffffff;}
{int t1=Y[0x1ce5];b=0;fz=fe=0;fv=0;x1=t1;}
{set1(b,~(int)(b>>32));fz=sx(b>>32);fv=0;y0=65535;}
lc1b32=x0&0xffffff;if(!lc1b32)goto L1b3a;
L1b34:;{int t1=Y[aty(r7)];a=(i64)(t1)<<32;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;r1=(t2)&0xffffff;}
{set1(a,(int)(a>>32)&(y0));fz=sx(a>>32);fv=0;}
{int t1=sx(a>>32);a=(i64)(t1)<<32;}
{{u64 q=b;fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)!=fv){b=a;r2=r1;} E1b32:if(--lc1b32>0)goto L1b34;
L1b3a:;{int t1=sx(r2);a=(i64)(t1)<<32;}
{set1(a,(int)(a>>32)&(y0));fz=sx(a>>32);fv=0;}
{int t1=sx(a>>32);u32 t2=r0;{u32&r=t2;r=(r+0x4c)&0xffffff;}Y[toy(t2)]=t1;}
SPILL;return;
L1b58:;{int t1=sx(a>>32);a=0;fz=fe=0;fv=0;r3=(t1)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x44)&0xffffff;}int t2=Y[aty(t1)];b=(i64)(t2)<<32;}
{{u64 q=((i64)16<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz<0)==fv){SPILL;f_1b3f(S);FILL;}
{u32 t1=r0;{u32&r=t1;r=(r+0x44)&0xffffff;}int t2=Y[aty(t1)];x0=t2;}
{int t1=sx(r0);b=0;fz=fe=0;fv=0;a=(i64)(t1)<<32;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;set1(b,1);}
{int t1=sx(a>>32);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r1=(t1)&0xffffff;}
{int t1=sx(b>>32);u32 t2=r0;{u32&r=t2;r=(r+0x44)&0xffffff;}Y[toy(t2)]=t1;}
{int t1=sx(r3);u32 t2=r1;{u32&r=t2;r=(r+0x30)&0xffffff;}Y[toy(t2)]=t1;}
goto L1b2b;
L1c05:;{u32 t1=r0;{u32&r=t1;r=(r+0x40)&0xffffff;}int t2=Y[aty(t1)];r1=(t2)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x43)&0xffffff;}int t2=Y[aty(t1)];b=(i64)(t2)<<32;}
{{u64 q=((i64)1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{x0=15;}
{int t1=x1;{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;n4=(t1)&0xffffff;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=lim(b);fv=b==INT64_MIN;b=(i64)(0-(u64)b);fz=fe=b;x1=t1;}
{{u64 q=a;b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{int t1=sx(b>>32);x0=t1;}
{u32 t1=r1;{u32&r=t1;r=(r+0x7)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{int t1=sx(a>>32);fz=fe=b;fv=0;n0=(t1)&0xffffff;}
if(fz==0)goto L1c45;
L1c14:;{{u64 q=((i64)1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
if(fz!=0)goto L1c1c;
{u32 t1=r0;{u32&r=t1;r=(r+0x43)&0xffffff;}int t2=Y[aty(t1)];b=(i64)(t2)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{{u64 q=((i64)1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{int t1=sx(b>>32);n0=(t1)&0xffffff;}
goto L1c45;
L1c1c:;{{u64 q=((i64)1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
if(fz!=0)goto L1c2e;
{u32 t1=r0;{u32&r=t1;r=(r+0x43)&0xffffff;}int t2=Y[aty(t1)];r4=(t2)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x10)&0xffffff;}r3=((int)t1)&0xffffff;}
L1c21:;{r4=(r4-1)&0xffffff;a=0;fz=fe=0;fv=0;}
{b=((i64)x0<<32);y0=-1;}
{bool c=(sx(r4)>>23&1);if(c)goto L1c2c;}
L1c26:;{u32 t1=r3;int t2=Y[aty(t1)];r3=(r3+1)&0xffffff;a=(i64)(t2)<<32;}
{r4=(r4-1)&0xffffff;{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)==fv){{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
if(fz<0)goto L1c2c;
{bool c=(sx(r4)>>23&1)==0;if(c)goto L1c26;}
L1c2c:;{int t1=sx(a>>32);n0=(t1)&0xffffff;}
goto L1c45;
L1c2e:;{{u64 q=((i64)1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
if(fz!=0)goto L1c37;
{u32 t1=r0;{u32&r=t1;r=(r+0xf)&0xffffff;}r3=((int)t1)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x43)&0xffffff;}int t2=Y[aty(t1)];b=(i64)(t2)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{int t1=sx(b>>32);n3=(t1)&0xffffff;}
{u32 t1=r3;{u32&r=t1;r=(r+n3)&0xffffff;}int t2=Y[aty(t1)];n0=(t2)&0xffffff;}
goto L1c45;
L1c37:;{{u64 q=((i64)1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
if(fz!=0)goto L1c3d;
{u32 t1=r0;{u32&r=t1;r=(r+0x43)&0xffffff;}int t2=Y[aty(t1)];r4=(t2)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x20)&0xffffff;}r3=((int)t1)&0xffffff;}
goto L1c21;
L1c3d:;{{u64 q=((i64)1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
if(fz!=0)goto L1c14;
{u32 t1=r0;{u32&r=t1;r=(r+0x1f)&0xffffff;}r3=((int)t1)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x43)&0xffffff;}int t2=Y[aty(t1)];b=(i64)(t2)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{int t1=sx(b>>32);n3=(t1)&0xffffff;}
{u32 t1=r3;{u32&r=t1;r=(r+n3)&0xffffff;}int t2=Y[aty(t1)];n0=(t2)&0xffffff;}
L1c45:;{u32 t1=r0;{u32&r=t1;r=(r+n0)&0xffffff;}int t2=Y[aty(t1)];set0(a,t2);}
{u32 t1=r0;{u32&r=t1;r=(r+0x46)&0xffffff;}int t2=Y[aty(t1)];x0=t2;}
{fv=__builtin_add_overflow(a,((i64)x0*1536<<9),&a);fz=fe=a;}
{{i64 s=a;int n=24;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
goto L1c4f;
L1c4d:;{{u64 q=((i64)3072<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
L1c4f:;{bool c=(sx(a>>32)>>15&1);if(c)goto L1c4d;}
{int t1=sx(a>>32);b=0;fz=fe=0;fv=0;y0=t1;}
{set1(b,127);}
{int t1=sx(b>>32);set1(b,(int)(b>>32)&(y0));fz=sx(b>>32);fv=0;x1=t1;}
{u32 t1=r1;{u32&r=t1;r=(r+0x8)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{r4=(7389)&0xffffff;}
{{u64 q=((i64)2<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz==0||(fz<0)!=fv))goto L1c5c;
{{u64 q=((i64)2<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{{i64 s=a;int n=5;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
goto L1c63;
L1c5c:;{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
if(fz<0)goto L1c63;
{u32 t1=r0;{u32&r=t1;r=(r+0x50)&0xffffff;}int t2=Y[aty(t1)];b=(i64)(t2)<<32;}
{u32 t1=r0;{u32&r=t1;r=(r+0x4f)&0xffffff;}int t2=Y[aty(t1)];x0=t2;}
if(fz!=0){b=((i64)x0<<32);}
L1c63:;{u32 t1=r4;{u32&r=t1;r=(r+n4)&0xffffff;}int t2=Y[aty(t1)];x0=t2;}
{int t1=x1;{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;a=(i64)(t1)<<32;}
if(fz<0)goto L1c93;
{{u64 q=((i64)x1<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz<0)==fv){b=((i64)x1<<32);}
{set1(a,~(int)(a>>32));fz=sx(a>>32);fv=0;}
{set1(a,(int)(a>>32)&(y0));fz=sx(a>>32);fv=0;}
{int t1=Y[0x1ce5];{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t1)<<32;}
{{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{{i64 s=b;int n=16;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{int t1=sx(a>>32);set1(b,t1);}
{{u32 s=(b>>32)&0xffffff;int n=8;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;}
{{i64 s=b;int n=16;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{u32 t1=r0;{u32&r=t1;r=(r+0x30)&0xffffff;}n3=((int)t1)&0xffffff;}
{int t1=sx(a>>32);X[0x0]=t1;}
{int t1=sx(b>>32);Y[0x0]=t1;}
{r3=(0)&0xffffff;}
goto L1c7f;
L1c76:;{u32 t1=r3;{u32&r=t1;r=(r+n3)&0xffffff;}int t2=Y[aty(t1)];b=(i64)(t2)<<32;}
{int t1=X[0x0];y0=t1;}
{{u32 s=(b>>32)&0xffffff;int n=8;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;}
{int t1=sx(r3);set1(b,(int)(b>>32)^(y0));fz=sx(b>>32);fv=0;a=(i64)(t1)<<32;}
{set1(b,(int)(b>>32)&(65280));fz=sx(b>>32);fv=0;}
if(fz==0){SPILL;f_1b3f(S);FILL;}
{r3=(r3+1)&0xffffff;}
L1c7f:;{u32 t1=r0;{u32&r=t1;r=(r+0x44)&0xffffff;}int t2=Y[aty(t1)];y0=t2;}
{int t1=sx(r3);a=(i64)(t1)<<32;}
{int t1=X[0x0],t2=Y[0x0];{u64 q=((i64)y0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;a=(i64)(t1)<<32;b=(i64)(t2)<<32;}
if((fz<0)!=fv)goto L1c76;
{SPILL;f_1c88(S);FILL;}
{a=b;}
goto L1b58;
L1c93:;SPILL;return;
L1dec:;goto L1df0;
L1df0:;{int t1=X[atx(r2)];a=(i64)(t1)<<32;}
{set1(a,(int)(a>>32)&(112));fz=sx(a>>32);fv=0;}
{{u64 q=((i64)96<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
{int t1=sx(a>>32);y0=t1;}
if(fz==0)goto L1dfa;
{u32 t1=r1;{u32&r=t1;r=(r+0x4)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)43<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0)goto L1e09;
L1dfa:;{u32 t1=r0;{u32&r=t1;r=(r+0x44)&0xffffff;}int t2=Y[aty(t1)];x1=t2;}
{u32 t1=r0;{u32&r=t1;r=(r+0x30)&0xffffff;}r7=((int)t1)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x52)&0xffffff;}int t2=Y[aty(t1)];x0=t2;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;a=(i64)(t2)<<32;}
{{u32 s=(a>>32)&0xffffff;int n=16;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;}
lc1e01=x1&0xffffff;if(!lc1e01)goto L1e09;
L1e03:;{{u32 s=(a>>32)&0xffffff;int n=8;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;}
{set1(a,(int)(a>>32)|(x0));fz=sx(a>>32);fv=0;}
{SPILL;f_1c88(S);FILL;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;a=(i64)(t2)<<32;}
{{u32 s=(a>>32)&0xffffff;int n=16;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;} E1e01:if(--lc1e01>0)goto L1e03;
L1e09:;{int v=X[0x6];fc=v>>5&1;X[0x6]=sx(v&~0x20);}
{int v=X[atx(r2)];fc=v>>3&1;}
if(!fc)goto L1e0d;
{int v=X[0x6];fc=v>>5&1;X[0x6]=sx(v|0x20);}
L1e0d:;{a=((i64)y0<<32);}
{{u64 q=((i64)112<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0)goto L1e19;
{u32 t1=r0;{u32&r=t1;r=(r+0x43)&0xffffff;}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{int t1=X[0x11];{u64 q=((i64)y1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t1;}
{int t1=sx(a>>32);x1=t1;}
{a=((i64)(x0&0xffffff)*(i64)(x1&0xffffff)<<9);fv=0;fz=fe=a;}
{{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)y1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
goto L1e50;
L1e19:;{{u64 q=((i64)96<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0)goto L1e2b;
{int t1=X[atx(r2)];b=(i64)(t1)<<32;}
{set1(b,(int)(b>>32)&(7));fz=sx(b>>32);fv=0;}
{int t1=sx(b>>32);n6=(t1)&0xffffff;}
{int t1=y1;a=((i64)y1<<32);r6=(t1)&0xffffff;}
L1e20:;{int t1=sx(n6);x1=t1;}
{int t1=sx(n5);y1=t1;}
{r6=(r6+1)&0xffffff;}
{SPILL;f_1c05(S);FILL;}
{int t1=sx(r6);a=(i64)(t1)<<32;}
{u32 t1=r0;{u32&r=t1;r=(r+0x43)&0xffffff;}int t2=Y[aty(t1)];x0=t2;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)!=fv)goto L1e20;
SPILL;return;
L1e2b:;{int t1=y1;set1(b,t1);}
{{u64 q=((i64)48<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0)goto L1e4f;
{{u64 q=((i64)80<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0)goto L1e3d;
{int t1=X[atx(r2)];a=((i64)y1<<32);b=(i64)(t1)<<32;}
{set1(b,(int)(b>>32)&(7));fz=sx(b>>32);fv=0;}
{int t1=sx(n5);y1=t1;}
{int t1=sx(b>>32);x1=t1;}
{int t1=sx(r2);r6=(t1)&0xffffff;}
{SPILL;f_1c05(S);FILL;}
{int t1=sx(r6);r2=(t1)&0xffffff;}
L1e39:;{u32 t1=r0;{u32&r=t1;r=(r+0x43)&0xffffff;}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
goto L1e50;
L1e3d:;{{u64 q=((i64)64<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0)goto L1e39;
{{u64 q=((i64)32<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
{u32 t1=r0;{u32&r=t1;r=(r+0x47)&0xffffff;}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
if(fz!=0)goto L1e50;
{u32 t1=r0;{u32&r=t1;r=(r+0x43)&0xffffff;}int t2=Y[aty(t1)];b=(i64)(t2)<<32;}
{{u64 q=((i64)1<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if(fz!=0)goto L1e50;
{SPILL;f_1e50(S);FILL;}
{u32 t1=r0;{u32&r=t1;r=(r+0x47)&0xffffff;}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{int t1=sx(a>>32);u32 t2=r0;{u32&r=t2;r=(r+0x47)&0xffffff;}Y[toy(t2)]=t1;}
SPILL;return;
L1e4f:;{a=((i64)y1<<32);}
L1e50:;{int t1=X[atx(r2)];b=(i64)(t1)<<32;}
{set1(b,(int)(b>>32)&(7));fz=sx(b>>32);fv=0;}
{int t1=sx(n5);y1=t1;}
{int t1=sx(b>>32);x1=t1;}
goto L1c05;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r6=r6;S.r7=r7;S.n0=n0;S.n3=n3;S.n4=n4;S.n5=n5;S.n6=n6;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m6=m6;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r6=S.r6;r7=S.r7;n0=S.n0;n3=S.n3;n4=S.n4;n5=S.n5;n6=S.n6;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m6=S.m6;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_1e04(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r6=S.r6;u32 r7=S.r7;u32 n0=S.n0;u32 n3=S.n3;u32 n4=S.n4;u32 n5=S.n5;u32 n6=S.n6;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m6=S.m6;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc1b32=0;
goto L1e04;
L1b2b:;{u32 t1=r0;{u32&r=t1;r=(r+0x44)&0xffffff;}int t2=Y[aty(t1)];x0=t2;}
{u32 t1=r0;{u32&r=t1;r=(r+0x30)&0xffffff;}r7=((int)t1)&0xffffff;}
{int t1=Y[0x1ce5];b=0;fz=fe=0;fv=0;x1=t1;}
{set1(b,~(int)(b>>32));fz=sx(b>>32);fv=0;y0=65535;}
lc1b32=x0&0xffffff;if(!lc1b32)goto L1b3a;
L1b34:;{int t1=Y[aty(r7)];a=(i64)(t1)<<32;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;r1=(t2)&0xffffff;}
{set1(a,(int)(a>>32)&(y0));fz=sx(a>>32);fv=0;}
{int t1=sx(a>>32);a=(i64)(t1)<<32;}
{{u64 q=b;fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)!=fv){b=a;r2=r1;} E1b32:if(--lc1b32>0)goto L1b34;
L1b3a:;{int t1=sx(r2);a=(i64)(t1)<<32;}
{set1(a,(int)(a>>32)&(y0));fz=sx(a>>32);fv=0;}
{int t1=sx(a>>32);u32 t2=r0;{u32&r=t2;r=(r+0x4c)&0xffffff;}Y[toy(t2)]=t1;}
SPILL;return;
L1b58:;{int t1=sx(a>>32);a=0;fz=fe=0;fv=0;r3=(t1)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x44)&0xffffff;}int t2=Y[aty(t1)];b=(i64)(t2)<<32;}
{{u64 q=((i64)16<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz<0)==fv){SPILL;f_1b3f(S);FILL;}
{u32 t1=r0;{u32&r=t1;r=(r+0x44)&0xffffff;}int t2=Y[aty(t1)];x0=t2;}
{int t1=sx(r0);b=0;fz=fe=0;fv=0;a=(i64)(t1)<<32;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;set1(b,1);}
{int t1=sx(a>>32);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r1=(t1)&0xffffff;}
{int t1=sx(b>>32);u32 t2=r0;{u32&r=t2;r=(r+0x44)&0xffffff;}Y[toy(t2)]=t1;}
{int t1=sx(r3);u32 t2=r1;{u32&r=t2;r=(r+0x30)&0xffffff;}Y[toy(t2)]=t1;}
goto L1b2b;
L1c05:;{u32 t1=r0;{u32&r=t1;r=(r+0x40)&0xffffff;}int t2=Y[aty(t1)];r1=(t2)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x43)&0xffffff;}int t2=Y[aty(t1)];b=(i64)(t2)<<32;}
{{u64 q=((i64)1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{x0=15;}
{int t1=x1;{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;n4=(t1)&0xffffff;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=lim(b);fv=b==INT64_MIN;b=(i64)(0-(u64)b);fz=fe=b;x1=t1;}
{{u64 q=a;b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{int t1=sx(b>>32);x0=t1;}
{u32 t1=r1;{u32&r=t1;r=(r+0x7)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{int t1=sx(a>>32);fz=fe=b;fv=0;n0=(t1)&0xffffff;}
if(fz==0)goto L1c45;
L1c14:;{{u64 q=((i64)1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
if(fz!=0)goto L1c1c;
{u32 t1=r0;{u32&r=t1;r=(r+0x43)&0xffffff;}int t2=Y[aty(t1)];b=(i64)(t2)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{{u64 q=((i64)1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{int t1=sx(b>>32);n0=(t1)&0xffffff;}
goto L1c45;
L1c1c:;{{u64 q=((i64)1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
if(fz!=0)goto L1c2e;
{u32 t1=r0;{u32&r=t1;r=(r+0x43)&0xffffff;}int t2=Y[aty(t1)];r4=(t2)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x10)&0xffffff;}r3=((int)t1)&0xffffff;}
L1c21:;{r4=(r4-1)&0xffffff;a=0;fz=fe=0;fv=0;}
{b=((i64)x0<<32);y0=-1;}
{bool c=(sx(r4)>>23&1);if(c)goto L1c2c;}
L1c26:;{u32 t1=r3;int t2=Y[aty(t1)];r3=(r3+1)&0xffffff;a=(i64)(t2)<<32;}
{r4=(r4-1)&0xffffff;{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)==fv){{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
if(fz<0)goto L1c2c;
{bool c=(sx(r4)>>23&1)==0;if(c)goto L1c26;}
L1c2c:;{int t1=sx(a>>32);n0=(t1)&0xffffff;}
goto L1c45;
L1c2e:;{{u64 q=((i64)1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
if(fz!=0)goto L1c37;
{u32 t1=r0;{u32&r=t1;r=(r+0xf)&0xffffff;}r3=((int)t1)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x43)&0xffffff;}int t2=Y[aty(t1)];b=(i64)(t2)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{int t1=sx(b>>32);n3=(t1)&0xffffff;}
{u32 t1=r3;{u32&r=t1;r=(r+n3)&0xffffff;}int t2=Y[aty(t1)];n0=(t2)&0xffffff;}
goto L1c45;
L1c37:;{{u64 q=((i64)1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
if(fz!=0)goto L1c3d;
{u32 t1=r0;{u32&r=t1;r=(r+0x43)&0xffffff;}int t2=Y[aty(t1)];r4=(t2)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x20)&0xffffff;}r3=((int)t1)&0xffffff;}
goto L1c21;
L1c3d:;{{u64 q=((i64)1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
if(fz!=0)goto L1c14;
{u32 t1=r0;{u32&r=t1;r=(r+0x1f)&0xffffff;}r3=((int)t1)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x43)&0xffffff;}int t2=Y[aty(t1)];b=(i64)(t2)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{int t1=sx(b>>32);n3=(t1)&0xffffff;}
{u32 t1=r3;{u32&r=t1;r=(r+n3)&0xffffff;}int t2=Y[aty(t1)];n0=(t2)&0xffffff;}
L1c45:;{u32 t1=r0;{u32&r=t1;r=(r+n0)&0xffffff;}int t2=Y[aty(t1)];set0(a,t2);}
{u32 t1=r0;{u32&r=t1;r=(r+0x46)&0xffffff;}int t2=Y[aty(t1)];x0=t2;}
{fv=__builtin_add_overflow(a,((i64)x0*1536<<9),&a);fz=fe=a;}
{{i64 s=a;int n=24;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
goto L1c4f;
L1c4d:;{{u64 q=((i64)3072<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
L1c4f:;{bool c=(sx(a>>32)>>15&1);if(c)goto L1c4d;}
{int t1=sx(a>>32);b=0;fz=fe=0;fv=0;y0=t1;}
{set1(b,127);}
{int t1=sx(b>>32);set1(b,(int)(b>>32)&(y0));fz=sx(b>>32);fv=0;x1=t1;}
{u32 t1=r1;{u32&r=t1;r=(r+0x8)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{r4=(7389)&0xffffff;}
{{u64 q=((i64)2<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz==0||(fz<0)!=fv))goto L1c5c;
{{u64 q=((i64)2<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{{i64 s=a;int n=5;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
goto L1c63;
L1c5c:;{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
if(fz<0)goto L1c63;
{u32 t1=r0;{u32&r=t1;r=(r+0x50)&0xffffff;}int t2=Y[aty(t1)];b=(i64)(t2)<<32;}
{u32 t1=r0;{u32&r=t1;r=(r+0x4f)&0xffffff;}int t2=Y[aty(t1)];x0=t2;}
if(fz!=0){b=((i64)x0<<32);}
L1c63:;{u32 t1=r4;{u32&r=t1;r=(r+n4)&0xffffff;}int t2=Y[aty(t1)];x0=t2;}
{int t1=x1;{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;a=(i64)(t1)<<32;}
if(fz<0)goto L1c93;
{{u64 q=((i64)x1<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz<0)==fv){b=((i64)x1<<32);}
{set1(a,~(int)(a>>32));fz=sx(a>>32);fv=0;}
{set1(a,(int)(a>>32)&(y0));fz=sx(a>>32);fv=0;}
{int t1=Y[0x1ce5];{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t1)<<32;}
{{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{{i64 s=b;int n=16;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{int t1=sx(a>>32);set1(b,t1);}
{{u32 s=(b>>32)&0xffffff;int n=8;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;}
{{i64 s=b;int n=16;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{u32 t1=r0;{u32&r=t1;r=(r+0x30)&0xffffff;}n3=((int)t1)&0xffffff;}
{int t1=sx(a>>32);X[0x0]=t1;}
{int t1=sx(b>>32);Y[0x0]=t1;}
{r3=(0)&0xffffff;}
goto L1c7f;
L1c76:;{u32 t1=r3;{u32&r=t1;r=(r+n3)&0xffffff;}int t2=Y[aty(t1)];b=(i64)(t2)<<32;}
{int t1=X[0x0];y0=t1;}
{{u32 s=(b>>32)&0xffffff;int n=8;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;}
{int t1=sx(r3);set1(b,(int)(b>>32)^(y0));fz=sx(b>>32);fv=0;a=(i64)(t1)<<32;}
{set1(b,(int)(b>>32)&(65280));fz=sx(b>>32);fv=0;}
if(fz==0){SPILL;f_1b3f(S);FILL;}
{r3=(r3+1)&0xffffff;}
L1c7f:;{u32 t1=r0;{u32&r=t1;r=(r+0x44)&0xffffff;}int t2=Y[aty(t1)];y0=t2;}
{int t1=sx(r3);a=(i64)(t1)<<32;}
{int t1=X[0x0],t2=Y[0x0];{u64 q=((i64)y0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;a=(i64)(t1)<<32;b=(i64)(t2)<<32;}
if((fz<0)!=fv)goto L1c76;
{SPILL;f_1c88(S);FILL;}
{a=b;}
goto L1b58;
L1c93:;SPILL;return;
L1e04:;{set1(a,(int)(a>>32)|(x0));fz=sx(a>>32);fv=0;}
{SPILL;f_1c88(S);FILL;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;a=(i64)(t2)<<32;}
{{u32 s=(a>>32)&0xffffff;int n=16;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;}
{int v=X[0x6];fc=v>>5&1;X[0x6]=sx(v&~0x20);}
{int v=X[atx(r2)];fc=v>>3&1;}
if(!fc)goto L1e0d;
{int v=X[0x6];fc=v>>5&1;X[0x6]=sx(v|0x20);}
L1e0d:;{a=((i64)y0<<32);}
{{u64 q=((i64)112<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0)goto L1e19;
{u32 t1=r0;{u32&r=t1;r=(r+0x43)&0xffffff;}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{int t1=X[0x11];{u64 q=((i64)y1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t1;}
{int t1=sx(a>>32);x1=t1;}
{a=((i64)(x0&0xffffff)*(i64)(x1&0xffffff)<<9);fv=0;fz=fe=a;}
{{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)y1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
goto L1e50;
L1e19:;{{u64 q=((i64)96<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0)goto L1e2b;
{int t1=X[atx(r2)];b=(i64)(t1)<<32;}
{set1(b,(int)(b>>32)&(7));fz=sx(b>>32);fv=0;}
{int t1=sx(b>>32);n6=(t1)&0xffffff;}
{int t1=y1;a=((i64)y1<<32);r6=(t1)&0xffffff;}
L1e20:;{int t1=sx(n6);x1=t1;}
{int t1=sx(n5);y1=t1;}
{r6=(r6+1)&0xffffff;}
{SPILL;f_1c05(S);FILL;}
{int t1=sx(r6);a=(i64)(t1)<<32;}
{u32 t1=r0;{u32&r=t1;r=(r+0x43)&0xffffff;}int t2=Y[aty(t1)];x0=t2;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)!=fv)goto L1e20;
SPILL;return;
L1e2b:;{int t1=y1;set1(b,t1);}
{{u64 q=((i64)48<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0)goto L1e4f;
{{u64 q=((i64)80<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0)goto L1e3d;
{int t1=X[atx(r2)];a=((i64)y1<<32);b=(i64)(t1)<<32;}
{set1(b,(int)(b>>32)&(7));fz=sx(b>>32);fv=0;}
{int t1=sx(n5);y1=t1;}
{int t1=sx(b>>32);x1=t1;}
{int t1=sx(r2);r6=(t1)&0xffffff;}
{SPILL;f_1c05(S);FILL;}
{int t1=sx(r6);r2=(t1)&0xffffff;}
L1e39:;{u32 t1=r0;{u32&r=t1;r=(r+0x43)&0xffffff;}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
goto L1e50;
L1e3d:;{{u64 q=((i64)64<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0)goto L1e39;
{{u64 q=((i64)32<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
{u32 t1=r0;{u32&r=t1;r=(r+0x47)&0xffffff;}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
if(fz!=0)goto L1e50;
{u32 t1=r0;{u32&r=t1;r=(r+0x43)&0xffffff;}int t2=Y[aty(t1)];b=(i64)(t2)<<32;}
{{u64 q=((i64)1<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if(fz!=0)goto L1e50;
{SPILL;f_1e50(S);FILL;}
{u32 t1=r0;{u32&r=t1;r=(r+0x47)&0xffffff;}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{int t1=sx(a>>32);u32 t2=r0;{u32&r=t2;r=(r+0x47)&0xffffff;}Y[toy(t2)]=t1;}
SPILL;return;
L1e4f:;{a=((i64)y1<<32);}
L1e50:;{int t1=X[atx(r2)];b=(i64)(t1)<<32;}
{set1(b,(int)(b>>32)&(7));fz=sx(b>>32);fv=0;}
{int t1=sx(n5);y1=t1;}
{int t1=sx(b>>32);x1=t1;}
goto L1c05;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.x1=x1;S.y1=y1;S.r0=r0;S.r6=r6;S.n5=n5;S.n6=n6;S.m0=m0;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;x1=S.x1;y1=S.y1;r0=S.r0;r6=S.r6;n5=S.n5;n6=S.n6;m0=S.m0;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_1e25(State& S){
i64 a=S.a;int x0=S.x0;int x1=S.x1;int y1=S.y1;u32 r0=S.r0;u32 r6=S.r6;u32 n5=S.n5;u32 n6=S.n6;u32 m0=S.m0;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
goto L1e25;
L1e20:;{int t1=sx(n6);x1=t1;}
{int t1=sx(n5);y1=t1;}
{r6=(r6+1)&0xffffff;}
{SPILL;f_1c05(S);FILL;}
L1e25:;{int t1=sx(r6);a=(i64)(t1)<<32;}
{u32 t1=r0;{u32&r=t1;r=(r+0x43)&0xffffff;}int t2=Y[aty(t1)];x0=t2;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)!=fv)goto L1e20;
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r7=r7;S.n0=n0;S.n3=n3;S.n4=n4;S.n5=n5;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r7=S.r7;n0=S.n0;n3=S.n3;n4=S.n4;n5=S.n5;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_1e50(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r7=S.r7;u32 n0=S.n0;u32 n3=S.n3;u32 n4=S.n4;u32 n5=S.n5;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc1b32=0;
goto L1e50;
L1b2b:;{u32 t1=r0;{u32&r=t1;r=(r+0x44)&0xffffff;}int t2=Y[aty(t1)];x0=t2;}
{u32 t1=r0;{u32&r=t1;r=(r+0x30)&0xffffff;}r7=((int)t1)&0xffffff;}
{int t1=Y[0x1ce5];b=0;fz=fe=0;fv=0;x1=t1;}
{set1(b,~(int)(b>>32));fz=sx(b>>32);fv=0;y0=65535;}
lc1b32=x0&0xffffff;if(!lc1b32)goto L1b3a;
L1b34:;{int t1=Y[aty(r7)];a=(i64)(t1)<<32;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;r1=(t2)&0xffffff;}
{set1(a,(int)(a>>32)&(y0));fz=sx(a>>32);fv=0;}
{int t1=sx(a>>32);a=(i64)(t1)<<32;}
{{u64 q=b;fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)!=fv){b=a;r2=r1;} E1b32:if(--lc1b32>0)goto L1b34;
L1b3a:;{int t1=sx(r2);a=(i64)(t1)<<32;}
{set1(a,(int)(a>>32)&(y0));fz=sx(a>>32);fv=0;}
{int t1=sx(a>>32);u32 t2=r0;{u32&r=t2;r=(r+0x4c)&0xffffff;}Y[toy(t2)]=t1;}
SPILL;return;
L1b58:;{int t1=sx(a>>32);a=0;fz=fe=0;fv=0;r3=(t1)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x44)&0xffffff;}int t2=Y[aty(t1)];b=(i64)(t2)<<32;}
{{u64 q=((i64)16<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz<0)==fv){SPILL;f_1b3f(S);FILL;}
{u32 t1=r0;{u32&r=t1;r=(r+0x44)&0xffffff;}int t2=Y[aty(t1)];x0=t2;}
{int t1=sx(r0);b=0;fz=fe=0;fv=0;a=(i64)(t1)<<32;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;set1(b,1);}
{int t1=sx(a>>32);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r1=(t1)&0xffffff;}
{int t1=sx(b>>32);u32 t2=r0;{u32&r=t2;r=(r+0x44)&0xffffff;}Y[toy(t2)]=t1;}
{int t1=sx(r3);u32 t2=r1;{u32&r=t2;r=(r+0x30)&0xffffff;}Y[toy(t2)]=t1;}
goto L1b2b;
L1c05:;{u32 t1=r0;{u32&r=t1;r=(r+0x40)&0xffffff;}int t2=Y[aty(t1)];r1=(t2)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x43)&0xffffff;}int t2=Y[aty(t1)];b=(i64)(t2)<<32;}
{{u64 q=((i64)1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{x0=15;}
{int t1=x1;{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;n4=(t1)&0xffffff;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=lim(b);fv=b==INT64_MIN;b=(i64)(0-(u64)b);fz=fe=b;x1=t1;}
{{u64 q=a;b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{int t1=sx(b>>32);x0=t1;}
{u32 t1=r1;{u32&r=t1;r=(r+0x7)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{int t1=sx(a>>32);fz=fe=b;fv=0;n0=(t1)&0xffffff;}
if(fz==0)goto L1c45;
L1c14:;{{u64 q=((i64)1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
if(fz!=0)goto L1c1c;
{u32 t1=r0;{u32&r=t1;r=(r+0x43)&0xffffff;}int t2=Y[aty(t1)];b=(i64)(t2)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{{u64 q=((i64)1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{int t1=sx(b>>32);n0=(t1)&0xffffff;}
goto L1c45;
L1c1c:;{{u64 q=((i64)1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
if(fz!=0)goto L1c2e;
{u32 t1=r0;{u32&r=t1;r=(r+0x43)&0xffffff;}int t2=Y[aty(t1)];r4=(t2)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x10)&0xffffff;}r3=((int)t1)&0xffffff;}
L1c21:;{r4=(r4-1)&0xffffff;a=0;fz=fe=0;fv=0;}
{b=((i64)x0<<32);y0=-1;}
{bool c=(sx(r4)>>23&1);if(c)goto L1c2c;}
L1c26:;{u32 t1=r3;int t2=Y[aty(t1)];r3=(r3+1)&0xffffff;a=(i64)(t2)<<32;}
{r4=(r4-1)&0xffffff;{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)==fv){{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
if(fz<0)goto L1c2c;
{bool c=(sx(r4)>>23&1)==0;if(c)goto L1c26;}
L1c2c:;{int t1=sx(a>>32);n0=(t1)&0xffffff;}
goto L1c45;
L1c2e:;{{u64 q=((i64)1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
if(fz!=0)goto L1c37;
{u32 t1=r0;{u32&r=t1;r=(r+0xf)&0xffffff;}r3=((int)t1)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x43)&0xffffff;}int t2=Y[aty(t1)];b=(i64)(t2)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{int t1=sx(b>>32);n3=(t1)&0xffffff;}
{u32 t1=r3;{u32&r=t1;r=(r+n3)&0xffffff;}int t2=Y[aty(t1)];n0=(t2)&0xffffff;}
goto L1c45;
L1c37:;{{u64 q=((i64)1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
if(fz!=0)goto L1c3d;
{u32 t1=r0;{u32&r=t1;r=(r+0x43)&0xffffff;}int t2=Y[aty(t1)];r4=(t2)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x20)&0xffffff;}r3=((int)t1)&0xffffff;}
goto L1c21;
L1c3d:;{{u64 q=((i64)1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
if(fz!=0)goto L1c14;
{u32 t1=r0;{u32&r=t1;r=(r+0x1f)&0xffffff;}r3=((int)t1)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x43)&0xffffff;}int t2=Y[aty(t1)];b=(i64)(t2)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{int t1=sx(b>>32);n3=(t1)&0xffffff;}
{u32 t1=r3;{u32&r=t1;r=(r+n3)&0xffffff;}int t2=Y[aty(t1)];n0=(t2)&0xffffff;}
L1c45:;{u32 t1=r0;{u32&r=t1;r=(r+n0)&0xffffff;}int t2=Y[aty(t1)];set0(a,t2);}
{u32 t1=r0;{u32&r=t1;r=(r+0x46)&0xffffff;}int t2=Y[aty(t1)];x0=t2;}
{fv=__builtin_add_overflow(a,((i64)x0*1536<<9),&a);fz=fe=a;}
{{i64 s=a;int n=24;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
goto L1c4f;
L1c4d:;{{u64 q=((i64)3072<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
L1c4f:;{bool c=(sx(a>>32)>>15&1);if(c)goto L1c4d;}
{int t1=sx(a>>32);b=0;fz=fe=0;fv=0;y0=t1;}
{set1(b,127);}
{int t1=sx(b>>32);set1(b,(int)(b>>32)&(y0));fz=sx(b>>32);fv=0;x1=t1;}
{u32 t1=r1;{u32&r=t1;r=(r+0x8)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{r4=(7389)&0xffffff;}
{{u64 q=((i64)2<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz==0||(fz<0)!=fv))goto L1c5c;
{{u64 q=((i64)2<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{{i64 s=a;int n=5;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
goto L1c63;
L1c5c:;{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
if(fz<0)goto L1c63;
{u32 t1=r0;{u32&r=t1;r=(r+0x50)&0xffffff;}int t2=Y[aty(t1)];b=(i64)(t2)<<32;}
{u32 t1=r0;{u32&r=t1;r=(r+0x4f)&0xffffff;}int t2=Y[aty(t1)];x0=t2;}
if(fz!=0){b=((i64)x0<<32);}
L1c63:;{u32 t1=r4;{u32&r=t1;r=(r+n4)&0xffffff;}int t2=Y[aty(t1)];x0=t2;}
{int t1=x1;{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;a=(i64)(t1)<<32;}
if(fz<0)goto L1c93;
{{u64 q=((i64)x1<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz<0)==fv){b=((i64)x1<<32);}
{set1(a,~(int)(a>>32));fz=sx(a>>32);fv=0;}
{set1(a,(int)(a>>32)&(y0));fz=sx(a>>32);fv=0;}
{int t1=Y[0x1ce5];{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t1)<<32;}
{{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{{i64 s=b;int n=16;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{int t1=sx(a>>32);set1(b,t1);}
{{u32 s=(b>>32)&0xffffff;int n=8;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;}
{{i64 s=b;int n=16;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{u32 t1=r0;{u32&r=t1;r=(r+0x30)&0xffffff;}n3=((int)t1)&0xffffff;}
{int t1=sx(a>>32);X[0x0]=t1;}
{int t1=sx(b>>32);Y[0x0]=t1;}
{r3=(0)&0xffffff;}
goto L1c7f;
L1c76:;{u32 t1=r3;{u32&r=t1;r=(r+n3)&0xffffff;}int t2=Y[aty(t1)];b=(i64)(t2)<<32;}
{int t1=X[0x0];y0=t1;}
{{u32 s=(b>>32)&0xffffff;int n=8;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;}
{int t1=sx(r3);set1(b,(int)(b>>32)^(y0));fz=sx(b>>32);fv=0;a=(i64)(t1)<<32;}
{set1(b,(int)(b>>32)&(65280));fz=sx(b>>32);fv=0;}
if(fz==0){SPILL;f_1b3f(S);FILL;}
{r3=(r3+1)&0xffffff;}
L1c7f:;{u32 t1=r0;{u32&r=t1;r=(r+0x44)&0xffffff;}int t2=Y[aty(t1)];y0=t2;}
{int t1=sx(r3);a=(i64)(t1)<<32;}
{int t1=X[0x0],t2=Y[0x0];{u64 q=((i64)y0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;a=(i64)(t1)<<32;b=(i64)(t2)<<32;}
if((fz<0)!=fv)goto L1c76;
{SPILL;f_1c88(S);FILL;}
{a=b;}
goto L1b58;
L1c93:;SPILL;return;
L1e50:;{int t1=X[atx(r2)];b=(i64)(t1)<<32;}
{set1(b,(int)(b>>32)&(7));fz=sx(b>>32);fv=0;}
{int t1=sx(n5);y1=t1;}
{int t1=sx(b>>32);x1=t1;}
goto L1c05;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.y1=y1;S.r0=r0;S.r1=r1;S.n0=n0;S.m0=m0;S.m1=m1;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;y1=S.y1;r0=S.r0;r1=S.r1;n0=S.n0;m0=S.m0;m1=S.m1;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_1e56(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 n0=S.n0;u32 m0=S.m0;u32 m1=S.m1;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc1e58=0;
{a=0;fz=fe=0;fv=0;r0=(5978)&0xffffff;}
lc1e58=16;if(!lc1e58)goto L1e7b;
L1e5a:;{u32 t1=r0;{u32&r=t1;r=(r+0x40)&0xffffff;}int t2=Y[aty(t1)];b=(i64)(t2)<<32;}
{int t1=sx(b>>32);fz=fe=b;fv=0;r1=(t1)&0xffffff;}
if(fz==0)goto L1e7a;
{u32 t1=r1;{u32&r=t1;r=(r+0x0)&0xffffff;}int t2=X[atx(t1)];y1=t2;}
{u32 t1=r0;{u32&r=t1;r=(r+0x41)&0xffffff;}int t2=Y[aty(t1)];b=(i64)(t2)<<32;}
{{u64 q=((i64)y1<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;a=(i64)(0)<<32;}
if(fz==0)goto L1e72;
{if((y1>>1&1)==0){SPILL;f_1b12(S);FILL;}}
{int t1=y1;u32 t2=r0;{u32&r=t2;r=(r+0x41)&0xffffff;}Y[toy(t2)]=t1;}
{a=0;fz=fe=0;fv=0;b=(i64)(2)<<32;}
{{u64 q=((i64)y1<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;set1(b,3);}
{u32 t1=r0;{u32&r=t1;r=(r+0x45)&0xffffff;}int t2=Y[aty(t1)];x0=t2;}
{int t1=lim(a);u32 t2=r0;{u32&r=t2;r=(r+0x45)&0xffffff;}Y[toy(t2)]=t1;}
if(fz==0){i64 z=fz,e=fe;int v=fv,c=fc;set1(b,~(int)(b>>32));fz=sx(b>>32);fv=0; fz=z;fe=e;fv=v;fc=c;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;a=(i64)(0)<<32;}
if(fz==0){SPILL;f_1b04(S);FILL;}
L1e72:;{a=((i64)y1<<32);n0=(83)&0xffffff;}
{fz=fe=a;fv=0;}
if(fz==0)goto L1e7a;
{SPILL;f_1b67(S);FILL;}
{SPILL;f_1cc8(S);FILL;}
{n0=(83)&0xffffff;}
L1e7a:;{r0=(r0+n0)&0xffffff;} E1e58:if(--lc1e58>0)goto L1e5a;
L1e7b:;{int t1=Y[0x1ce5];a=(i64)(t1)<<32;}
{int t1=Y[0x1ce6];b=(i64)(t1)<<32;}
{{u64 q=((i64)1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{{u64 q=((i64)1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{set1(a,(int)(a>>32)&(65535));fz=sx(a>>32);fv=0;}
{{u64 q=((i64)48<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz<0)!=fv)goto L1e87;
{int v=X[0x6];fc=v>>19&1;X[0x6]=sx(v&~0x80000);}
{b=0;fz=fe=0;fv=0;}
L1e87:;{int t1=sx(a>>32);Y[0x1ce5]=t1;}
{int t1=sx(b>>32);Y[0x1ce6]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r6=r6;S.r7=r7;S.n0=n0;S.n1=n1;S.n2=n2;S.n4=n4;S.n5=n5;S.n6=n6;S.n7=n7;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m6=m6;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r6=S.r6;r7=S.r7;n0=S.n0;n1=S.n1;n2=S.n2;n4=S.n4;n5=S.n5;n6=S.n6;n7=S.n7;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m6=S.m6;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_1ea8(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r6=S.r6;u32 r7=S.r7;u32 n0=S.n0;u32 n1=S.n1;u32 n2=S.n2;u32 n4=S.n4;u32 n5=S.n5;u32 n6=S.n6;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m6=S.m6;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lce00=0;int lc1bc7=0;int lc1f0c=0;int lc1b1f=0;int lc1177=0;int lc119a=0;int lc11a9=0;int lc1bd4=0;
goto L1ea8;
Ldca:;{b=0;fz=fe=0;fv=0;r5=(1746)&0xffffff;}
{int t1=X[0x24];set1(b,t1);}
{{u32 s=(b>>32)&0xffffff;int n=16;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;}
{set1(b,(int)(b>>32)&(15));fz=sx(b>>32);fv=0;}
{int t1=X[0x25];x1=t1;}
{set1(b,(int)(b>>32)|(x1));fz=sx(b>>32);fv=0;n2=(5647)&0xffffff;}
{int t1=sx(b>>32);y1=t1;}
{int t1=X[0x12];r4=(t1)&0xffffff;}
goto Ldf9;
Ldd5:;{u32 t1=r1;{u32&r=t1;r=(r+0x9)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{u32 t1=r1;{u32&r=t1;r=(r+0xa)&0xffffff;}int t2=X[atx(t1)];x1=t2;}
{int t1=X[0x26];set1(a,(int)(a>>32)|(x1));fz=sx(a>>32);fv=0;x0=t1;}
{{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x1=7;}
if(fz!=0)goto Ldf9;
{int t1=sx(r1);u32 t2=r4;r4=(r4+1)&0xffffff;Y[toy(t2)]=t1;}
{u32 t1=r0;{u32&r=t1;r=(r+0xc4)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{set1(a,(int)(a>>32)&(x1));fz=sx(a>>32);fv=0;}
{{u64 q=((i64)2<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0)goto Lde3;
{int t1=sx(n2);u32 t2=r1;{u32&r=t2;r=(r+0x38)&0xffffff;}X[tox(t2)]=t1;}
Lde3:;{u32 t1=r0;{u32&r=t1;r=(r+0xd0)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{set1(a,(int)(a>>32)&(x1));fz=sx(a>>32);fv=0;}
{{u64 q=((i64)2<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0)goto Ldea;
{int t1=sx(n2);u32 t2=r1;{u32&r=t2;r=(r+0x3e)&0xffffff;}X[tox(t2)]=t1;}
Ldea:;{u32 t1=r0;{u32&r=t1;r=(r+0xdc)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{set1(a,(int)(a>>32)&(x1));fz=sx(a>>32);fv=0;}
{{u64 q=((i64)2<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0)goto Ldf1;
{int t1=sx(n2);u32 t2=r1;{u32&r=t2;r=(r+0x44)&0xffffff;}X[tox(t2)]=t1;}
Ldf1:;{u32 t1=r0;{u32&r=t1;r=(r+0xe8)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{set1(a,(int)(a>>32)&(x1));fz=sx(a>>32);fv=0;}
{{u64 q=((i64)2<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0)goto Ldf8;
{int t1=sx(n2);u32 t2=r1;{u32&r=t2;r=(r+0x4a)&0xffffff;}X[tox(t2)]=t1;}
Ldf8:;{int t1=x0;u32 t2=r1;{u32&r=t2;r=(r+0x13)&0xffffff;}X[tox(t2)]=t1;}
Ldf9:;{u32 t1=r5;int t2=X[atx(t1)];r5=(r5+1)&0xffffff;a=0;fz=fe=0;fv=0;x1=t2;}
{int t1=x1;{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r1=(t1)&0xffffff;}
if(fz!=0)goto Ldd5;
{int t1=sx(r4);a=(i64)(t1)<<32;}
{int t1=X[0x12];x0=t1;}
{r4=(r4-1)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{set1(a,(int)(a>>32)&(31));fz=sx(a>>32);fv=0;}
lce00=sx(a>>32)&0xffffff;if(!lce00)goto Le05;
Le02:;{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4-1)&0xffffff;r1=(t2)&0xffffff;}
{SPILL;f_4af(S);FILL;}
 Ee00:if(--lce00>0)goto Le02;
Le05:;SPILL;return;
L116e:;{int t1=sx(r2);r0=(t1)&0xffffff;}
{int t1=X[0x26];b=(i64)(t1)<<32;}
{{u32 s=(b>>32)&0xffffff;int n=8;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;}
if(fz==0)goto L11a0;
{int t1=sx(r0);r1=(t1)&0xffffff;}
{n1=(406)&0xffffff;}
{int t1=X[0x25];a=(i64)(t1)<<32;}
{r1=(r1+n1)&0xffffff;{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
lc1177=16;if(!lc1177)goto L117b;
L1179:;{int t1=X[atx(r1)];x0=t1;}
{int t1=lim(a);u32 t2=r1;r1=(r1+1)&0xffffff;a=((i64)x0<<32);X[tox(t2)]=t1;} E1177:if(--lc1177>0)goto L1179;
L117b:;{SPILL;f_126b(S);FILL;}
{u32 t1=r0;{u32&r=t1;r=(r+0x3a)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{bool c=(x0>>0&1)==0;if(c)goto L1191;}
L117f:;{b=0;fz=fe=0;fv=0;r5=(1746)&0xffffff;}
{r7=(0)&0xffffff;}
{int t1=X[0x24];set1(b,t1);}
{{u32 s=(b>>32)&0xffffff;int n=16;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;}
{set1(b,(int)(b>>32)&(15));fz=sx(b>>32);fv=0;}
goto L118b;
L1186:;{u32 t1=r2;{u32&r=t1;r=(r+0xa)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=sx(b>>32);{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;n7=(t1)&0xffffff;}
if(fz==0){SPILL;f_1062(S);FILL;}
{int t1=sx(n7);b=(i64)(t1)<<32;}
L118b:;{u32 t1=r5;int t2=X[atx(t1)];r5=(r5+1)&0xffffff;a=0;fz=fe=0;fv=0;x0=t2;}
{int t1=x0;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r2=(t1)&0xffffff;}
if(fz!=0)goto L1186;
{int t1=sx(r7);a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;}
if(fz!=0)goto L119e;
L1191:;{u32 t1=r0;{u32&r=t1;r=(r+0x3a)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{{u32 s=(a>>32)&0xffffff;int n=4;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;}
{set1(a,(int)(a>>32)&(7));fz=sx(a>>32);fv=0;}
{{u64 q=((i64)1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{r6=(5690)&0xffffff;}
{{u64 q=((i64)2<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0)goto L119a;
{r6=(r6+1)&0xffffff;}
L119a:;lc119a=sx(a>>32)&0xffffff;if(!lc119a)goto L119e;
L119c:;{SPILL;f_e06(S);FILL;}
{int t1=X[0x2];r6=(t1)&0xffffff;} E119a:if(--lc119a>0)goto L119c;
L119e:;SPILL;return;
L119f:;{int t1=sx(r2);r0=(t1)&0xffffff;}
L11a0:;{int t1=sx(r0);b=0;fz=fe=0;fv=0;r1=(t1)&0xffffff;}
{set1(b,~(int)(b>>32));fz=sx(b>>32);fv=0;n1=(406)&0xffffff;}
{int t1=X[0x25];fv=b==INT64_MIN;b=(i64)(0-(u64)b);fz=fe=b;x1=t1;}
{y1=8323072;}
{r1=(r1+n1)&0xffffff;}
{int t1=sx(r1);r3=(t1)&0xffffff;}
{int t1=sx(r1);a=0;fz=fe=0;fv=0;r4=(t1)&0xffffff;}
{int t1=X[atx(r1)];b=(i64)(t1)<<32;}
lc11a9=16;if(!lc11a9)goto L11af;
L11ab:;{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;a=((i64)y1<<32);x0=t2;}
{int t1=sx(r3);set1(a,(int)(a>>32)&(x0));fz=sx(a>>32);fv=0;r2=(t1)&0xffffff;}
{int t1=x0;u32 t2=r3;r3=(r3+1)&0xffffff;{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;X[tox(t2)]=t1;}
if(fz==0){r3=r2;} E11a9:if(--lc11a9>0)goto L11ab;
L11af:;{int t1=sx(r3);set1(b,(int)(b>>32)&(y1));fz=sx(b>>32);fv=0;x0=t1;}
{int t1=sx(r1);a=(i64)(t1)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=0;}
if(fz==0)goto L11b5;
for(int q=sx(a>>32)&0xffffff;q>0;q--){{int t1=x0;u32 t2=r3;r3=(r3+1)&0xffffff;X[tox(t2)]=t1;}}
L11b5:;{u32 t1=r0;{u32&r=t1;r=(r+0x3a)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{bool c=(x0>>0&1)==0;if(c)goto Ldca;}
{int t1=X[atx(r4)];a=(i64)(t1)<<32;}
{int t1=X[0x25];fz=fe=a;fv=0;x0=t1;}
if(fz==0)goto Ldca;
{{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if(fz==0)goto L11be;
SPILL;return;
L11be:;{int t1=sx(a>>32);set1(a,(int)(a>>32)&(y1));fz=sx(a>>32);fv=0;b=(i64)(t1)<<32;}
{{u32 s=(b>>32)&0xffffff;int n=8;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{int t1=sx(a>>32);X[0x25]=t1;}
{int t1=sx(b>>32);X[0x26]=t1;}
goto L117f;
L1b12:;{int t1=sx(r0);b=0;fz=fe=0;fv=0;r7=(t1)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x44)&0xffffff;}int t2=Y[aty(t1)];x0=t2;}
{int t1=lim(b);u32 t2=r0;{u32&r=t2;r=(r+0x44)&0xffffff;}Y[toy(t2)]=t1;}
{int t1=lim(b);u32 t2=r0;{u32&r=t2;r=(r+0x43)&0xffffff;}Y[toy(t2)]=t1;}
{int t1=lim(b);u32 t2=r0;{u32&r=t2;r=(r+0x42)&0xffffff;}Y[toy(t2)]=t1;}
{fz=fe=a;fv=0;n7=(48)&0xffffff;}
if(fz!=0)goto L1b2a;
{r7=(r7+n7)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;a=(i64)(t2)<<32;}
lc1b1f=x0&0xffffff;if(!lc1b1f)goto L1b2a;
L1b21:;{x0=8323072;}
{set1(a,(int)(a>>32)&(x0));fz=sx(a>>32);fv=0;x0=-7340032;}
{u32 t1=r0;{u32&r=t1;r=(r+0x52)&0xffffff;}int t2=Y[aty(t1)];x0=t2;}
{{u32 s=(a>>32)&0xffffff;int n=8;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;}
{set1(a,(int)(a>>32)|(x0));fz=sx(a>>32);fv=0;}
{SPILL;f_1c88(S);FILL;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;a=(i64)(t2)<<32;} E1b1f:if(--lc1b1f>0)goto L1b21;
L1b2a:;SPILL;return;
L1baa:;{int t1=sx(a>>32);a=0;fz=fe=0;fv=0;r3=(t1)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x43)&0xffffff;}int t2=Y[aty(t1)];b=(i64)(t2)<<32;}
{{u64 q=((i64)16<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz<0)==fv){SPILL;f_1b90(S);FILL;}
{u32 t1=r0;{u32&r=t1;r=(r+0x43)&0xffffff;}int t2=Y[aty(t1)];x0=t2;}
{int t1=sx(r0);b=0;fz=fe=0;fv=0;a=(i64)(t1)<<32;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;set1(b,1);}
{int t1=sx(a>>32);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r1=(t1)&0xffffff;}
{int t1=sx(b>>32);u32 t2=r0;{u32&r=t2;r=(r+0x43)&0xffffff;}Y[toy(t2)]=t1;}
{int t1=sx(r3);u32 t2=r1;{u32&r=t2;r=(r+0x0)&0xffffff;}Y[toy(t2)]=t1;}
{int t1=sx(r0);r1=(t1)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x10)&0xffffff;}r2=((int)t1)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x43)&0xffffff;}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{fz=fe=a;fv=0;x1=32512;}
if(fz==0)goto L1be6;
{SPILL;f_1bc6(S);FILL;}
{int t1=sx(r0);r1=(t1)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x20)&0xffffff;}r2=((int)t1)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x43)&0xffffff;}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{x1=127;}
{int t1=sx(a>>32);b=0;fz=fe=0;fv=0;n2=(t1)&0xffffff;}
lc1bc7=sx(a>>32)&0xffffff;if(!lc1bc7)goto L1bcf;
L1bc9:;{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+1)&0xffffff;a=(i64)(t2)<<32;}
{set1(a,(int)(a>>32)&(x1));fz=sx(a>>32);fv=0;}
{{u32 s=(a>>32)&0xffffff;int n=8;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;}
{{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{{u64 q=((i64)1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{int t1=sx(a>>32);u32 t2=r2;r2=(r2+1)&0xffffff;Y[toy(t2)]=t1;} E1bc7:if(--lc1bc7>0)goto L1bc9;
L1bcf:;{r2=(r2-n2)&0xffffff;a=((i64)x1<<32);}
{{u32 s=(a>>32)&0xffffff;int n=8;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;}
{int t1=sx(a>>32);x1=t1;}
{int t1=sx(n2);a=0;fz=fe=0;fv=0;r4=(t1)&0xffffff;}
goto L1bdf;
L1bd4:;lc1bd4=sx(r4)&0xffffff;if(!lc1bd4)goto L1bda;
L1bd6:;{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+1)&0xffffff;b=((i64)x1<<32);x0=t2;}
{set1(b,(int)(b>>32)&(x0));fz=sx(b>>32);fv=0;}
{{u64 q=b;fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz!=0&&(fz<0)==fv)){a=b;r5=r1;} E1bd4:if(--lc1bd4>0)goto L1bd6;
L1bda:;{u32 t1=r5;int t2=X[atx(t1)];int t3=Y[aty(r2)];r5=(r5-1)&0xffffff;b=(i64)(t2)<<32;a=(i64)(t3)<<32;}
{int t1=Y[aty(r5)];b=(i64)(t1)<<32;}
{int t1=sx(a>>32);Y[toy(r5)]=t1;}
{set1(b,(int)(b>>32)&(15));fz=sx(b>>32);fv=0;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r2;r4=(r4-1)&0xffffff;r2=(r2+1)&0xffffff;a=0;fz=fe=0;fv=0;b=(i64)(t2)<<32;Y[toy(t4)]=t3;}
L1bdf:;{int t1=sx(r2);set1(a,~(int)(a>>32));fz=sx(a>>32);fv=0;r1=(t1)&0xffffff;}
{int t1=sx(r4);b=(i64)(t1)<<32;}
{{u64 q=((i64)2<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz<0)==fv)goto L1bd4;
{int t1=Y[aty(r2)];b=(i64)(t1)<<32;}
{set1(b,(int)(b>>32)&(15));fz=sx(b>>32);fv=0;}
{int t1=sx(b>>32);Y[toy(r2)]=t1;}
L1be6:;SPILL;return;
L1ea7:;SPILL;return;
L1ea8:;{int t1=sx(r0);r2=(t1)&0xffffff;}
{int t1=X[0x24];b=(i64)(t1)<<32;}
{a=0;fz=fe=0;fv=0;x0=983040;}
{int t1=sx(b>>32);set1(b,(int)(b>>32)|(x0));fz=sx(b>>32);fv=0;set1(a,t1);}
{set1(a,(int)(a>>32)&(x0));fz=sx(a>>32);fv=0;x1=5978;}
{set1(b,(int)(b>>32)^(x0));fz=sx(b>>32);fv=0;}
{int t1=sx(a>>32);a=((i64)x1<<32);x1=t1;}
{fv=__builtin_add_overflow(a,((i64)x1*10624<<9),&a);fz=fe=a;}
{x0=-7340032;}
{int t1=sx(a>>32);{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;r0=(t1)&0xffffff;}
if(fz!=0)goto L1eea;
{u32 t1=r0;{u32&r=t1;r=(r+0x41)&0xffffff;}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{int t1=X[0x26];fz=fe=a;fv=0;x0=t1;}
if(fz==0)goto L116e;
{a=((i64)x0*128<<9);fv=0;fz=fe=a;}
if(fz==0)goto L1eed;
{u32 t1=r0;{u32&r=t1;r=(r+0x43)&0xffffff;}int t2=Y[aty(t1)];b=(i64)(t2)<<32;}
{int t1=sx(a>>32);fz=fe=b;fv=0;n4=(t1)&0xffffff;}
if(fz!=0)goto L1ec5;
{int t1=sx(n4);u32 t2=r0;{u32&r=t2;r=(r+0x50)&0xffffff;}Y[toy(t2)]=t1;}
{SPILL;f_1ae8(S);FILL;}
goto L1ed7;
L1ec5:;{set1(a,2);}
{u32 t1=r0;{u32&r=t1;r=(r+0x41)&0xffffff;}int t2=Y[aty(t1)];x0=t2;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;set1(a,3);}
if(fz!=0)goto L1ecf;
{u32 t1=r0;{u32&r=t1;r=(r+0x45)&0xffffff;}int t2=Y[aty(t1)];x0=t2;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;a=(i64)(0)<<32;}
if(fz==0){SPILL;f_1b04(S);FILL;}
L1ecf:;{u32 t1=r0;{u32&r=t1;r=(r+0x42)&0xffffff;}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{fz=fe=a;fv=0;b=(i64)(0)<<32;}
if(fz!=0)goto L1ed7;
{int t1=sx(b>>32);u32 t2=r0;{u32&r=t2;r=(r+0x43)&0xffffff;}Y[toy(t2)]=t1;}
{int t1=sx(n4);u32 t2=r0;{u32&r=t2;r=(r+0x50)&0xffffff;}Y[toy(t2)]=t1;}
L1ed7:;{u32 t1=r0;{u32&r=t1;r=(r+0x42)&0xffffff;}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{b=0;fz=fe=0;fv=0;n0=(69)&0xffffff;}
{{u64 q=((i64)1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{set1(b,16);}
{{u64 q=b;fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz!=0&&(fz<0)==fv)){a=b;}
{u32 t1=r0;{u32&r=t1;r=(r+n0)&0xffffff;}int v=Y[aty(t1)];fc=v>>3&1;Y[toy(t1)]=sx(v|0x8);}
{int t1=sx(a>>32);u32 t2=r0;{u32&r=t2;r=(r+0x42)&0xffffff;}Y[toy(t2)]=t1;}
{int t1=sx(n4);u32 t2=r0;{u32&r=t2;r=(r+0x4f)&0xffffff;}Y[toy(t2)]=t1;}
{int t1=sx(n4);b=0;fz=fe=0;fv=0;a=(i64)(t1)<<32;}
{int t1=X[0x24];x1=t1;}
{int t1=X[0x25];set1(a,(int)(a>>32)|(x1));fz=sx(a>>32);fv=0;set1(b,t1);}
{{u32 s=(b>>32)&0xffffff;int n=8;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;}
{{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
goto L1baa;
L1eea:;{x0=-8388608;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;x0=-5242880;}
if(fz!=0)goto L1f2b;
L1eed:;{u32 t1=r0;{u32&r=t1;r=(r+0x43)&0xffffff;}int t2=Y[aty(t1)];x0=t2;}
{u32 t1=r0;{u32&r=t1;r=(r+0x41)&0xffffff;}int t2=Y[aty(t1)];x1=t2;}
{a=((i64)x1*x0<<9);fv=0;fz=fe=a;}
if(fz==0)goto L119f;
{u32 t1=r0;{u32&r=t1;r=(r+0x42)&0xffffff;}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=sx(a>>32);u32 t2=r0;{u32&r=t2;r=(r+0x42)&0xffffff;}Y[toy(t2)]=t1;}
{set1(a,1);}
{u32 t1=r0;{u32&r=t1;r=(r+0x41)&0xffffff;}int t2=Y[aty(t1)];x0=t2;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;set1(a,64);}
if(fz!=0)goto L1f20;
{u32 t1=r0;{u32&r=t1;r=(r+0x51)&0xffffff;}int t2=Y[aty(t1)];x0=t2;}
{int t1=X[0x25];{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;a=(i64)(t1)<<32;}
if((fz==0||(fz<0)!=fv))goto L1f20;
{{u32 s=(a>>32)&0xffffff;int n=8;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;}
{b=0;fz=fe=0;fv=0;x0=65280;}
{u32 t1=r0;{u32&r=t1;r=(r+0x43)&0xffffff;}int t2=Y[aty(t1)];y0=t2;}
{int t1=sx(r0);r3=(t1)&0xffffff;}
{int t1=sx(a>>32);a=0;fz=fe=0;fv=0;x1=t1;}
{set1(a,1);}
{u32 t1=r3;int t2=Y[aty(t1)];r3=(r3+1)&0xffffff;y1=t2;}
lc1f0c=y0&0xffffff;if(!lc1f0c)goto L1f14;
L1f0e:;{int t1=sx(a>>32);a=((i64)y1<<32);y1=t1;}
{set2(a,0);}
{set1(a,(int)(a>>32)&(x0));fz=sx(a>>32);fv=0;}
{int t1=y1;{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;a=(i64)(t1)<<32;}
if(fz==0){i64 z=fz,e=fe;int v=fv,c=fc;set1(b,(int)(b>>32)|(y1));fz=sx(b>>32);fv=0; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r3;int t2=Y[aty(t1)];r3=(r3+1)&0xffffff;{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;y1=t2;} E1f0c:if(--lc1f0c>0)goto L1f0e;
L1f14:;{fz=fe=b;fv=0;}
if(fz==0)goto L1f20;
{a=0;fz=fe=0;fv=0;n6=(0)&0xffffff;}
L1f17:;{int v=lim(b);fc=v>>0&1;}
{int t1=sx(b>>32);n5=(t1)&0xffffff;}
if(fc){SPILL;f_1b90(S);FILL;}
{int t1=sx(n6);a=(i64)(t1)<<32;}
{{u64 q=((i64)1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{int t1=sx(n5);b=(i64)(t1)<<32;}
{int t1=sx(a>>32);{u32 s=(b>>32)&0xffffff;int n=1;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;n6=(t1)&0xffffff;}
if(fz!=0)goto L1f17;
L1f20:;{set1(a,1);}
{u32 t1=r0;{u32&r=t1;r=(r+0x41)&0xffffff;}int t2=Y[aty(t1)];x0=t2;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0)goto L1ea7;
{u32 t1=r0;{u32&r=t1;r=(r+0x43)&0xffffff;}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{fz=fe=a;fv=0;}
if(fz!=0)goto L1ea7;
goto L1b12;
L1f2b:;SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.r0=r0;S.r3=r3;S.r4=r4;S.m0=m0;S.m3=m3;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;r0=S.r0;r3=S.r3;r4=S.r4;m0=S.m0;m3=S.m3;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_1f2c(State& S){
i64 a=S.a;int x0=S.x0;u32 r0=S.r0;u32 r3=S.r3;u32 r4=S.r4;u32 m0=S.m0;u32 m3=S.m3;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc1f2f=0;int lc1f34=0;
{x0=8000;}
{int t1=X[atx(r4)];a=0;fz=fe=0;fv=0;r3=(t1)&0xffffff;}
lc1f2f=256;if(!lc1f2f)goto L1f33;
L1f31:;{int t1=lim(a);u32 t2=r3;r3=(r3+1)&0xffffff;Y[toy(t2)]=t1;}
{int t1=lim(a);u32 t2=r3;r3=(r3+1)&0xffffff;Y[toy(t2)]=t1;} E1f2f:if(--lc1f2f>0)goto L1f31;
L1f33:;{int t1=X[0x12];r0=(t1)&0xffffff;}
lc1f34=16;if(!lc1f34)goto L1f38;
L1f36:;{int t1=lim(a);u32 t2=r0;r0=(r0+1)&0xffffff;Y[toy(t2)]=t1;}
{int t1=lim(a);u32 t2=r0;r0=(r0+1)&0xffffff;Y[toy(t2)]=t1;} E1f34:if(--lc1f34>0)goto L1f36;
L1f38:;{int t1=sx(r3);a=(i64)(t1)<<32;}
{int t1=sx(r3);X[tox(r4)]=t1;}
{{u64 q=((i64)90112<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)!=fv)goto L1f3f;
{int t1=x0;X[0x6cc]=t1;}
L1f3f:;SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n1=n1;S.n3=n3;S.n4=n4;S.n5=n5;S.m0=m0;S.m1=m1;S.m3=m3;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n1=S.n1;n3=S.n3;n4=S.n4;n5=S.n5;m0=S.m0;m1=S.m1;m3=S.m3;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_1f40(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n1=S.n1;u32 n3=S.n3;u32 n4=S.n4;u32 n5=S.n5;u32 m0=S.m0;u32 m1=S.m1;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc1f4d=0;int lc1f5c=0;int lc1f73=0;int lc1f7e=0;int lc1f87=0;int lc1f94=0;int lc1fac=0;
{int t1=X[atx(r4)];r3=(t1)&0xffffff;}
{m3=(24575)&0xffffff;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+1)&0xffffff;y0=t2;}
{int t1=X[atx(r4)];x1=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+1)&0xffffff;y1=t2;}
{int t1=Y[aty(r4)];x0=t1;}
{n4=(3)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;a=(i64)(t2)<<32;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;b=((i64)x1*x0<<9);fv=0;fz=fe=b;x0=t2;}
{int t1=X[atx(r4)];{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t1;}
{int t1=lim(a);fv=__builtin_add_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;x1=t1;}
{int t1=Y[aty(r4)];fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;x0=t1;}
lc1f4d=15;if(!lc1f4d)goto L1f54;
L1f4f:;{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;a=(i64)(t2)<<32;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=lim(b);r0=(r0+1)&0xffffff;b=((i64)x1*x0<<9);fv=0;fz=fe=b;x0=t2;y1=t3;}
{int t1=X[atx(r4)];{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t1;}
{int t1=lim(a);int t2=y1;u32 t3=r3;r3=modu(r3,sx(1),0x5fff);fv=__builtin_add_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;x1=t1;Y[toy(t3)]=t2;}
{int t1=Y[aty(r4)];fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;x0=t1;} E1f4d:if(--lc1f4d>0)goto L1f4f;
L1f54:;{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r3;r4=(r4-1)&0xffffff;r3=modu(r3,sx(1),0x5fff);x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r4;int t2=lim(a),t3=lim(b);r4=(r4-1)&0xffffff;X[tox(t1)]=t2;Y[tox(t1)]=t3;}
{r7=(50176)&0xffffff;}
{int t1=sx(r3);u32 t2=r4;r4=(r4+n4)&0xffffff;X[tox(t2)]=t1;}
{int t1=sx(r3);r1=(t1)&0xffffff;}
{int t1=sx(m3);m1=(t1)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+1)&0xffffff;n1=(t2)&0xffffff;}
lc1f5c=6;if(!lc1f5c)goto L1f72;
L1f5e:;{r1=modu(r1,-sx(n1),0x5fff);}
{u32 t1=r1;int t2=Y[aty(t1)];r1=modu(r1,sx(1),0x5fff);a=(i64)(t2)<<32;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=modu(r1,sx(1),0x5fff);b=(i64)(t2)<<32;}
{int t1=lim(a);u32 t2=r7;u32 t3=r1;int t4=Y[aty(t3)];r7=(r7+1)&0xffffff;r1=modu(r1,sx(1),0x5fff);X[tox(t2)]=t1;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r7;u32 t3=r1;int t4=Y[aty(t3)];r7=(r7+1)&0xffffff;r1=modu(r1,sx(1),0x5fff);X[tox(t2)]=t1;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r7;u32 t3=r1;int t4=Y[aty(t3)];r7=(r7+1)&0xffffff;r1=modu(r1,sx(1),0x5fff);X[tox(t2)]=t1;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r7;u32 t3=r1;int t4=Y[aty(t3)];r7=(r7+1)&0xffffff;r1=modu(r1,sx(1),0x5fff);X[tox(t2)]=t1;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r7;u32 t3=r1;int t4=Y[aty(t3)];r7=(r7+1)&0xffffff;r1=modu(r1,sx(1),0x5fff);X[tox(t2)]=t1;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r7;u32 t3=r1;int t4=Y[aty(t3)];r7=(r7+1)&0xffffff;r1=modu(r1,sx(1),0x5fff);X[tox(t2)]=t1;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r7;u32 t3=r1;int t4=Y[aty(t3)];r7=(r7+1)&0xffffff;r1=modu(r1,sx(1),0x5fff);X[tox(t2)]=t1;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r7;u32 t3=r1;int t4=Y[aty(t3)];r7=(r7+1)&0xffffff;r1=modu(r1,sx(1),0x5fff);X[tox(t2)]=t1;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r7;u32 t3=r1;int t4=Y[aty(t3)];r7=(r7+1)&0xffffff;r1=modu(r1,sx(1),0x5fff);X[tox(t2)]=t1;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r7;u32 t3=r1;int t4=Y[aty(t3)];r7=(r7+1)&0xffffff;r1=modu(r1,sx(1),0x5fff);X[tox(t2)]=t1;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r7;u32 t3=r1;int t4=Y[aty(t3)];r7=(r7+1)&0xffffff;r1=modu(r1,sx(1),0x5fff);X[tox(t2)]=t1;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r7;u32 t3=r1;int t4=Y[aty(t3)];r7=(r7+1)&0xffffff;r1=modu(r1,sx(1),0x5fff);X[tox(t2)]=t1;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r7;u32 t3=r1;int t4=Y[aty(t3)];r7=(r7+1)&0xffffff;r1=modu(r1,sx(1),0x5fff);X[tox(t2)]=t1;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r7;u32 t3=r1;int t4=Y[aty(t3)];r7=(r7+1)&0xffffff;r1=modu(r1,sx(1),0x5fff);X[tox(t2)]=t1;b=(i64)(t4)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+1)&0xffffff;n1=(t2)&0xffffff;}
{int t1=lim(a);u32 t2=r7;r7=(r7+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=lim(b);u32 t2=r7;r7=(r7+1)&0xffffff;X[tox(t2)]=t1;} E1f5c:if(--lc1f5c>0)goto L1f5e;
L1f72:;{int t1=sx(n1);{u64 q=a;b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r4=(t1)&0xffffff;}
lc1f73=6;if(!lc1f73)goto L1f85;
L1f75:;{int t1=sx(r3);r1=(t1)&0xffffff;}
{int t1=X[atx(r4)];n3=(t1)&0xffffff;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+1)&0xffffff;r5=(t2)&0xffffff;}
{int t1=Y[aty(r4)];y1=t1;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+1)&0xffffff;x1=t2;}
{r3=modu(r3,sx(n3),0x5fff);}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r1;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r1=modu(r1,sx(1),0x5fff);x0=t2;y0=t4;}
{b=((i64)x1*y0<<9);fv=0;fz=fe=b;}
{int t1=x0;fv=__builtin_sub_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;b=rnd(b,0);fz=fe=b;a=(i64)(t1)<<32;}
lc1f7e=15;if(!lc1f7e)goto L1f83;
L1f80:;{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r1;int t4=Y[aty(t3)];r5=(r5-1)&0xffffff;r1=modu(r1,sx(1),0x5fff);fv=__builtin_add_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;a=rnd(a,0);fz=fe=a;x0=t2;y0=t4;}
{int t1=lim(b);u32 t2=r5;r5=(r5+1)&0xffffff;b=((i64)x1*y0<<9);fv=0;fz=fe=b;X[tox(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r3;r5=(r5+1)&0xffffff;r3=modu(r3,sx(1),0x5fff);fv=__builtin_sub_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;b=rnd(b,0);fz=fe=b;a=(i64)(t2)<<32;Y[toy(t4)]=t3;} E1f7e:if(--lc1f7e>0)goto L1f80;
L1f83:;{r5=(r5-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;a=rnd(a,0);fz=fe=a;}
{int t1=lim(b);int t2=lim(a);u32 t3=r3;r3=modu(r3,sx(1),0x5fff);X[tox(r5)]=t1;Y[toy(t3)]=t2;} E1f73:if(--lc1f73>0)goto L1f75;
L1f85:;{r5=(50176)&0xffffff;}
lc1f87=12;if(!lc1f87)goto L1fa0;
L1f89:;{r7=(50256)&0xffffff;}
{int t1=Y[aty(r4)];y1=t1;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+1)&0xffffff;x0=t2;}
{int t1=sx(r3);r1=(t1)&0xffffff;}
{int t1=X[atx(r4)];n3=(t1)&0xffffff;}
{int t1=Y[aty(r4)];x1=t1;}
{u32 t1=r7;int t2=X[atx(t1)];u32 t3=r1;int t4=Y[aty(t3)];r7=(r7+1)&0xffffff;r1=modu(r1,sx(1),0x5fff);a=(i64)(t2)<<32;y0=t4;}
{int t1=y0;u32 t2=r5;r5=(r5+1)&0xffffff;Y[toy(t2)]=t1;}
{u32 t1=r7;int t2=X[atx(t1)];u32 t3=r1;int t4=Y[aty(t3)];r7=(r7+1)&0xffffff;r1=modu(r1,sx(1),0x5fff);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;b=(i64)(t2)<<32;y0=t4;}
{u32 t1=r3;int t2=X[atx(t1)];int t3=y0;u32 t4=r5;r3=modu(r3,sx(n3),0x5fff);r5=(r5+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y1*x1<<9),&a);fz=fe=a;a=rnd(a,0);fz=fe=a;x1=t2;Y[toy(t4)]=t3;}
lc1f94=7;if(!lc1f94)goto L1f9c;
L1f96:;{int t1=lim(a);int t2=lim(a);u32 t3=r3;r3=modu(r3,sx(1),0x5fff);fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x1=t1;Y[toy(t3)]=t2;}
{u32 t1=r7;int t2=X[atx(t1)];u32 t3=r1;int t4=Y[aty(t3)];r7=(r7+1)&0xffffff;r1=modu(r1,sx(1),0x5fff);fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;b=rnd(b,0);fz=fe=b;a=(i64)(t2)<<32;y0=t4;}
{int t1=y0;u32 t2=r5;r5=(r5+1)&0xffffff;Y[toy(t2)]=t1;}
{int t1=lim(b);int t2=lim(b);u32 t3=r3;r3=modu(r3,sx(1),0x5fff);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t1;Y[toy(t3)]=t2;}
{u32 t1=r7;int t2=X[atx(t1)];u32 t3=r1;int t4=Y[aty(t3)];r7=(r7+1)&0xffffff;r1=modu(r1,sx(1),0x5fff);fv=__builtin_add_overflow(a,((i64)y1*x1<<9),&a);fz=fe=a;a=rnd(a,0);fz=fe=a;b=(i64)(t2)<<32;y0=t4;}
{int t1=y0;u32 t2=r5;r5=(r5+1)&0xffffff;Y[toy(t2)]=t1;} E1f94:if(--lc1f94>0)goto L1f96;
L1f9c:;{int t1=lim(a);int t2=lim(a);u32 t3=r3;r3=modu(r3,sx(1),0x5fff);fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x1=t1;Y[toy(t3)]=t2;}
{fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;b=rnd(b,0);fz=fe=b;}
{int t1=lim(b);u32 t2=r3;r3=modu(r3,sx(1),0x5fff);Y[toy(t2)]=t1;}
{int t1=lim(b);u32 t2=r4;r4=(r4+1)&0xffffff;Y[toy(t2)]=t1;} E1f87:if(--lc1f87>0)goto L1f89;
L1fa0:;{r5=(50176)&0xffffff;}
{r1=(50176)&0xffffff;}
{m5=(191)&0xffffff;}
{m1=(95)&0xffffff;}
{n1=(16)&0xffffff;}
{n5=(16)&0xffffff;}
{int t1=sx(m0);m3=(t1)&0xffffff;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r5;int t4=Y[aty(t3)];r1=modu(r1,sx(n1),0x5f);r5=modu(r5,sx(n5),0xbf);x0=t2;a=(i64)(t4)<<32;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r5;int t4=Y[aty(t3)];r1=modu(r1,sx(n1),0x5f);r5=modu(r5,sx(n5),0xbf);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t2;y0=t4;}
{int t1=X[0x12];{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r7=(t1)&0xffffff;}
lc1fac=16;if(!lc1fac)goto L1fc0;
L1fae:;{u32 t1=r5;int t2=Y[aty(t1)];r5=modu(r5,sx(n5),0xbf);{u64 q=((i64)y0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;y0=t2;}
{u32 t1=r5;int t2=Y[aty(t1)];r5=modu(r5,sx(n5),0xbf);{u64 q=((i64)y0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;y0=t2;}
{u32 t1=r5;int t2=Y[aty(t1)];r5=modu(r5,sx(n5),0xbf);{u64 q=((i64)y0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;y0=t2;}
{u32 t1=r5;int t2=Y[aty(t1)];r5=modu(r5,sx(n5),0xbf);{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;y0=t2;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r5;int t4=Y[aty(t3)];r1=modu(r1,sx(n1),0x5f);r5=modu(r5,sx(n5),0xbf);{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t2;b=(i64)(t4)<<32;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r5;int t4=Y[aty(t3)];r1=modu(r1,sx(n1),0x5f);r5=modu(r5,sx(n5),0xbf);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r5;int t2=Y[aty(t1)];r5=modu(r5,sx(n5),0xbf);{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;y0=t2;}
{u32 t1=r5;int t2=Y[aty(t1)];r5=modu(r5,sx(n5),0xbf);{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;y0=t2;}
{{i64 s=a;int n=2;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{u32 t1=r5;int t2=Y[aty(t1)];r5=modu(r5,sx(n5),0xbf);{u64 q=((i64)y0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;y0=t2;}
{u32 t1=r5;int t2=Y[aty(t1)];r5=modu(r5,sx(n5),0xbf);{u64 q=((i64)y0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;y0=t2;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r5;int t4=Y[aty(t3)];r1=modu(r1,sx(n1),0x5f);r5=modu(r5,sx(1),0xbf);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=t2;y1=t4;}
{u32 t1=r1;int t2=X[atx(t1)];r1=modu(r1,sx(n1),0x5f);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x0=t2;}
{u32 t1=r1;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r7;r1=modu(r1,sx(1),0x5f);r7=(r7+1)&0xffffff;{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r5;int t4=Y[aty(t3)];r1=modu(r1,sx(n1),0x5f);r5=modu(r5,sx(n5),0xbf);{u64 q=((i64)y0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=t2;a=(i64)(t4)<<32;}
{{i64 s=b;int n=2;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r5;int t4=Y[aty(t3)];r1=modu(r1,sx(n1),0x5f);r5=modu(r5,sx(n5),0xbf);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t2;y0=t4;}
{int t1=lim(b);u32 t2=r7;r7=(r7+1)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;} E1fac:if(--lc1fac>0)goto L1fae;
L1fc0:;{int t1=sx(m0);m5=(t1)&0xffffff;}
{int t1=sx(m0);m1=(t1)&0xffffff;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.y0=y0;S.y1=y1;S.r1=r1;S.r5=r5;S.r7=r7;S.n1=n1;S.n5=n5;S.m0=m0;S.m1=m1;S.m3=m3;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;y0=S.y0;y1=S.y1;r1=S.r1;r5=S.r5;r7=S.r7;n1=S.n1;n5=S.n5;m0=S.m0;m1=S.m1;m3=S.m3;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_1fa4(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int y0=S.y0;int y1=S.y1;u32 r1=S.r1;u32 r5=S.r5;u32 r7=S.r7;u32 n1=S.n1;u32 n5=S.n5;u32 m0=S.m0;u32 m1=S.m1;u32 m3=S.m3;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc1fac=0;
{m5=(191)&0xffffff;}
{m1=(95)&0xffffff;}
{n1=(16)&0xffffff;}
{n5=(16)&0xffffff;}
{int t1=sx(m0);m3=(t1)&0xffffff;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r5;int t4=Y[aty(t3)];r1=modu(r1,sx(n1),0x5f);r5=modu(r5,sx(n5),0xbf);x0=t2;a=(i64)(t4)<<32;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r5;int t4=Y[aty(t3)];r1=modu(r1,sx(n1),0x5f);r5=modu(r5,sx(n5),0xbf);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t2;y0=t4;}
{int t1=X[0x12];{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r7=(t1)&0xffffff;}
lc1fac=16;if(!lc1fac)goto L1fc0;
L1fae:;{u32 t1=r5;int t2=Y[aty(t1)];r5=modu(r5,sx(n5),0xbf);{u64 q=((i64)y0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;y0=t2;}
{u32 t1=r5;int t2=Y[aty(t1)];r5=modu(r5,sx(n5),0xbf);{u64 q=((i64)y0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;y0=t2;}
{u32 t1=r5;int t2=Y[aty(t1)];r5=modu(r5,sx(n5),0xbf);{u64 q=((i64)y0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;y0=t2;}
{u32 t1=r5;int t2=Y[aty(t1)];r5=modu(r5,sx(n5),0xbf);{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;y0=t2;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r5;int t4=Y[aty(t3)];r1=modu(r1,sx(n1),0x5f);r5=modu(r5,sx(n5),0xbf);{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t2;b=(i64)(t4)<<32;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r5;int t4=Y[aty(t3)];r1=modu(r1,sx(n1),0x5f);r5=modu(r5,sx(n5),0xbf);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r5;int t2=Y[aty(t1)];r5=modu(r5,sx(n5),0xbf);{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;y0=t2;}
{u32 t1=r5;int t2=Y[aty(t1)];r5=modu(r5,sx(n5),0xbf);{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;y0=t2;}
{{i64 s=a;int n=2;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{u32 t1=r5;int t2=Y[aty(t1)];r5=modu(r5,sx(n5),0xbf);{u64 q=((i64)y0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;y0=t2;}
{u32 t1=r5;int t2=Y[aty(t1)];r5=modu(r5,sx(n5),0xbf);{u64 q=((i64)y0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;y0=t2;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r5;int t4=Y[aty(t3)];r1=modu(r1,sx(n1),0x5f);r5=modu(r5,sx(1),0xbf);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=t2;y1=t4;}
{u32 t1=r1;int t2=X[atx(t1)];r1=modu(r1,sx(n1),0x5f);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x0=t2;}
{u32 t1=r1;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r7;r1=modu(r1,sx(1),0x5f);r7=(r7+1)&0xffffff;{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r5;int t4=Y[aty(t3)];r1=modu(r1,sx(n1),0x5f);r5=modu(r5,sx(n5),0xbf);{u64 q=((i64)y0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=t2;a=(i64)(t4)<<32;}
{{i64 s=b;int n=2;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r5;int t4=Y[aty(t3)];r1=modu(r1,sx(n1),0x5f);r5=modu(r5,sx(n5),0xbf);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t2;y0=t4;}
{int t1=lim(b);u32 t2=r7;r7=(r7+1)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;} E1fac:if(--lc1fac>0)goto L1fae;
L1fc0:;{int t1=sx(m0);m5=(t1)&0xffffff;}
{int t1=sx(m0);m1=(t1)&0xffffff;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r6=r6;S.n3=n3;S.n6=n6;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r6=S.r6;n3=S.n3;n6=S.n6;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_1fc3(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r6=S.r6;u32 n3=S.n3;u32 n6=S.n6;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc2007=0;
{int t1=X[0x6];a=(i64)(t1)<<32;}
{set1(a,(int)(a>>32)&(1048575));fz=sx(a>>32);fv=0;}
{int t1=X[0x6];n6=(t1)&0xffffff;}
{int t1=sx(a>>32);X[0x6]=t1;}
{if((sx(n6)>>20&1)){SPILL;f_c0a(S);FILL;}}
{r6=(7556)&0xffffff;}
{if((sx(n6)>>21&1)){SPILL;f_1fe1(S);FILL;}}
{r6=(7558)&0xffffff;}
{if((sx(n6)>>22&1)){SPILL;f_1fe1(S);FILL;}}
{r6=(7560)&0xffffff;}
{if((sx(n6)>>23&1)){SPILL;f_1fe1(S);FILL;}}
{bool c=(sx(n6)>>20&1)==0;if(c)goto L2058;}
{r0=(2502)&0xffffff;}
{r1=(1736)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;b=0;fz=fe=0;fv=0;a=(i64)(t2)<<32;}
{set1(b,8);}
{SPILL;f_1fe5(S);FILL;}
{r6=(7554)&0xffffff;}
{u32 t1=r6;int t2=Y[aty(t1)];r6=(r6+1)&0xffffff;r0=(t2)&0xffffff;}
{int t1=Y[aty(r6)];r1=(t1)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;b=0;fz=fe=0;fv=0;a=(i64)(t2)<<32;}
{set1(b,5);}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0-1)&0xffffff;{u64 q=b;fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;b=(i64)(t2)<<32;}
if((fz!=0&&(fz<0)==fv)){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int v=X[0x6];fc=v>>11&1;X[0x6]=sx(v&~0x800);}
{{u64 q=((i64)7562<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{x0=8323072;}
{{i64 s=b;int n=16;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{int t1=sx(a>>32);{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;r2=(t1)&0xffffff;}
if(fz==0){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r1;{u32&r=t1;r=(r+0x5)&0xffffff;}int t2=X[atx(t1)];r5=(t2)&0xffffff;}
{set1(a,96);}
{int t1=sx(r0);r3=(t1)&0xffffff;}
{n3=(277)&0xffffff;}
{int t1=lim(b);u32 t2=r1;r1=(r1+1)&0xffffff;X[tox(t2)]=t1;}
{u32 t1=r0;{u32&r=t1;r=(r+0x11)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{u32 t1=r5;{u32&r=t1;r=(r+0xd)&0xffffff;}r4=((int)t1)&0xffffff;}
{{i64 s=b;int n=16;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{u32 t1=r2;{u32&r=t1;r=(r+0xa)&0xffffff;}int t2=Y[aty(t1)];y0=t2;}
{int t1=Y[aty(r2)];{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;r2=(t1)&0xffffff;}
if(fz==0){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
{r3=(r3+n3)&0xffffff;}
{int t1=lim(b);u32 t2=r1;r1=(r1-1)&0xffffff;X[tox(t2)]=t1;}
{bool c=(X[0x6]>>8&1);if(c)goto L2004;}
{int t1=lim(b);u32 t2=r3;r3=(r3-1)&0xffffff;b=0;fz=fe=0;fv=0;X[tox(t2)]=t1;}
{int t1=X[0x15];b=(i64)(t1)<<32;}
{{u64 q=((i64)63<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz<0)!=fv)goto L2004;
{int v=X[0x6];fc=v>>7&1;X[0x6]=sx(v&~0x80);}
L2004:;{u32 t1=r1;{u32&r=t1;r=(r+0x6)&0xffffff;}int t2=X[atx(t1)];x1=t2;}
{u32 t1=r1;{u32&r=t1;r=(r+0x7)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=x1;b=0;fz=fe=0;fv=0;r3=(t1)&0xffffff;}
lc2007=128;if(!lc2007)goto L200b;
L2009:;{u32 t1=r3;i64 qt2=lim48(b,0);int t2=(int)(qt2>>24),t3=sx(qt2);r3=(r3+1)&0xffffff;X[tox(t1)]=t2;Y[tox(t1)]=t3;}
{u32 t1=r3;i64 qt2=lim48(b,0);int t2=(int)(qt2>>24),t3=sx(qt2);r3=(r3+1)&0xffffff;X[tox(t1)]=t2;Y[tox(t1)]=t3;} E2007:if(--lc2007>0)goto L2009;
L200b:;{u32 t1=r4;int t2=x1,t3=x0;r4=(r4+1)&0xffffff;X[tox(t1)]=t2;Y[tox(t1)]=t3;}
{int t1=sx(a>>32);u32 t2=r4;r4=(r4+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=y0;X[tox(r4)]=t1;}
{x1=8211;}
{int t1=sx(r1);u32 t2=r4;r4=(r4+1)&0xffffff;Y[toy(t2)]=t1;}
{int t1=y0;u32 t2=r1;{u32&r=t2;r=(r+0x4)&0xffffff;}X[tox(t2)]=t1;}
SPILL;S.call(r2,0);return;
L2058:;SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r6=r6;S.n3=n3;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r6=S.r6;n3=S.n3;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_1fe1(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r6=S.r6;u32 n3=S.n3;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc2007=0;
{u32 t1=r6;int t2=Y[aty(t1)];r6=(r6+1)&0xffffff;r0=(t2)&0xffffff;}
{int t1=Y[aty(r6)];r1=(t1)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;b=0;fz=fe=0;fv=0;a=(i64)(t2)<<32;}
{set1(b,5);}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0-1)&0xffffff;{u64 q=b;fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;b=(i64)(t2)<<32;}
if((fz!=0&&(fz<0)==fv)){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int v=X[0x6];fc=v>>11&1;X[0x6]=sx(v&~0x800);}
{{u64 q=((i64)7562<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{x0=8323072;}
{{i64 s=b;int n=16;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{int t1=sx(a>>32);{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;r2=(t1)&0xffffff;}
if(fz==0){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r1;{u32&r=t1;r=(r+0x5)&0xffffff;}int t2=X[atx(t1)];r5=(t2)&0xffffff;}
{set1(a,96);}
{int t1=sx(r0);r3=(t1)&0xffffff;}
{n3=(277)&0xffffff;}
{int t1=lim(b);u32 t2=r1;r1=(r1+1)&0xffffff;X[tox(t2)]=t1;}
{u32 t1=r0;{u32&r=t1;r=(r+0x11)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{u32 t1=r5;{u32&r=t1;r=(r+0xd)&0xffffff;}r4=((int)t1)&0xffffff;}
{{i64 s=b;int n=16;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{u32 t1=r2;{u32&r=t1;r=(r+0xa)&0xffffff;}int t2=Y[aty(t1)];y0=t2;}
{int t1=Y[aty(r2)];{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;r2=(t1)&0xffffff;}
if(fz==0){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
{r3=(r3+n3)&0xffffff;}
{int t1=lim(b);u32 t2=r1;r1=(r1-1)&0xffffff;X[tox(t2)]=t1;}
{bool c=(X[0x6]>>8&1);if(c)goto L2004;}
{int t1=lim(b);u32 t2=r3;r3=(r3-1)&0xffffff;b=0;fz=fe=0;fv=0;X[tox(t2)]=t1;}
{int t1=X[0x15];b=(i64)(t1)<<32;}
{{u64 q=((i64)63<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz<0)!=fv)goto L2004;
{int v=X[0x6];fc=v>>7&1;X[0x6]=sx(v&~0x80);}
L2004:;{u32 t1=r1;{u32&r=t1;r=(r+0x6)&0xffffff;}int t2=X[atx(t1)];x1=t2;}
{u32 t1=r1;{u32&r=t1;r=(r+0x7)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=x1;b=0;fz=fe=0;fv=0;r3=(t1)&0xffffff;}
lc2007=128;if(!lc2007)goto L200b;
L2009:;{u32 t1=r3;i64 qt2=lim48(b,0);int t2=(int)(qt2>>24),t3=sx(qt2);r3=(r3+1)&0xffffff;X[tox(t1)]=t2;Y[tox(t1)]=t3;}
{u32 t1=r3;i64 qt2=lim48(b,0);int t2=(int)(qt2>>24),t3=sx(qt2);r3=(r3+1)&0xffffff;X[tox(t1)]=t2;Y[tox(t1)]=t3;} E2007:if(--lc2007>0)goto L2009;
L200b:;{u32 t1=r4;int t2=x1,t3=x0;r4=(r4+1)&0xffffff;X[tox(t1)]=t2;Y[tox(t1)]=t3;}
{int t1=sx(a>>32);u32 t2=r4;r4=(r4+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=y0;X[tox(r4)]=t1;}
{x1=8211;}
{int t1=sx(r1);u32 t2=r4;r4=(r4+1)&0xffffff;Y[toy(t2)]=t1;}
{int t1=y0;u32 t2=r1;{u32&r=t2;r=(r+0x4)&0xffffff;}X[tox(t2)]=t1;}
SPILL;S.call(r2,0);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.n3=n3;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;n3=S.n3;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_1fe5(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 n3=S.n3;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc2007=0;
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0-1)&0xffffff;{u64 q=b;fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;b=(i64)(t2)<<32;}
if((fz!=0&&(fz<0)==fv)){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int v=X[0x6];fc=v>>11&1;X[0x6]=sx(v&~0x800);}
{{u64 q=((i64)7562<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{x0=8323072;}
{{i64 s=b;int n=16;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{int t1=sx(a>>32);{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;r2=(t1)&0xffffff;}
if(fz==0){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r1;{u32&r=t1;r=(r+0x5)&0xffffff;}int t2=X[atx(t1)];r5=(t2)&0xffffff;}
{set1(a,96);}
{int t1=sx(r0);r3=(t1)&0xffffff;}
{n3=(277)&0xffffff;}
{int t1=lim(b);u32 t2=r1;r1=(r1+1)&0xffffff;X[tox(t2)]=t1;}
{u32 t1=r0;{u32&r=t1;r=(r+0x11)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{u32 t1=r5;{u32&r=t1;r=(r+0xd)&0xffffff;}r4=((int)t1)&0xffffff;}
{{i64 s=b;int n=16;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{u32 t1=r2;{u32&r=t1;r=(r+0xa)&0xffffff;}int t2=Y[aty(t1)];y0=t2;}
{int t1=Y[aty(r2)];{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;r2=(t1)&0xffffff;}
if(fz==0){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
{r3=(r3+n3)&0xffffff;}
{int t1=lim(b);u32 t2=r1;r1=(r1-1)&0xffffff;X[tox(t2)]=t1;}
{bool c=(X[0x6]>>8&1);if(c)goto L2004;}
{int t1=lim(b);u32 t2=r3;r3=(r3-1)&0xffffff;b=0;fz=fe=0;fv=0;X[tox(t2)]=t1;}
{int t1=X[0x15];b=(i64)(t1)<<32;}
{{u64 q=((i64)63<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz<0)!=fv)goto L2004;
{int v=X[0x6];fc=v>>7&1;X[0x6]=sx(v&~0x80);}
L2004:;{u32 t1=r1;{u32&r=t1;r=(r+0x6)&0xffffff;}int t2=X[atx(t1)];x1=t2;}
{u32 t1=r1;{u32&r=t1;r=(r+0x7)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=x1;b=0;fz=fe=0;fv=0;r3=(t1)&0xffffff;}
lc2007=128;if(!lc2007)goto L200b;
L2009:;{u32 t1=r3;i64 qt2=lim48(b,0);int t2=(int)(qt2>>24),t3=sx(qt2);r3=(r3+1)&0xffffff;X[tox(t1)]=t2;Y[tox(t1)]=t3;}
{u32 t1=r3;i64 qt2=lim48(b,0);int t2=(int)(qt2>>24),t3=sx(qt2);r3=(r3+1)&0xffffff;X[tox(t1)]=t2;Y[tox(t1)]=t3;} E2007:if(--lc2007>0)goto L2009;
L200b:;{u32 t1=r4;int t2=x1,t3=x0;r4=(r4+1)&0xffffff;X[tox(t1)]=t2;Y[tox(t1)]=t3;}
{int t1=sx(a>>32);u32 t2=r4;r4=(r4+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=y0;X[tox(r4)]=t1;}
{x1=8211;}
{int t1=sx(r1);u32 t2=r4;r4=(r4+1)&0xffffff;Y[toy(t2)]=t1;}
{int t1=y0;u32 t2=r1;{u32&r=t2;r=(r+0x4)&0xffffff;}X[tox(t2)]=t1;}
SPILL;S.call(r2,0);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2013(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc201f=0;int lc2025=0;
{u32 t1=r4;{u32&r=t1;r=(r+0xd)&0xffffff;}r4=((int)t1)&0xffffff;}
{int t1=X[0x12];a=0;fz=fe=0;fv=0;r5=(t1)&0xffffff;}
{int t1=X[atx(r4)];r1=(t1)&0xffffff;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+1)&0xffffff;r2=(t2)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4-1)&0xffffff;b=(i64)(t2)<<32;}
{m2=(33791)&0xffffff;}
{bool c=(sx(r2)>>16&1)==0;if(c)goto L201e;}
{m2=(24575)&0xffffff;}
L201e:;{m1=(255)&0xffffff;}
lc201f=256;if(!lc201f)goto L2023;
L2021:;{u32 t1=r1;i64 qt2=lim48(a,0);int t2=(int)(qt2>>24),t3=sx(qt2);r1=modu(r1,sx(1),0xff);X[tox(t1)]=t2;Y[tox(t1)]=t3;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(1),m2);Y[toy(t2)]=t1;} E201f:if(--lc201f>0)goto L2021;
L2023:;{int t1=sx(m0);m1=(t1)&0xffffff;}
{int t1=sx(m0);m2=(t1)&0xffffff;}
lc2025=16;if(!lc2025)goto L2029;
L2027:;{int t1=lim(a);u32 t2=r5;r5=(r5+1)&0xffffff;Y[toy(t2)]=t1;}
{int t1=lim(a);u32 t2=r5;r5=(r5+1)&0xffffff;Y[toy(t2)]=t1;} E2025:if(--lc2025>0)goto L2027;
L2029:;{int t1=sx(r2);fv=b==INT64_MIN;b=(i64)(0-(u64)b);fz=fe=b;Y[toy(r4)]=t1;}
{int t1=sx(r1);u32 t2=r4;r4=(r4+1)&0xffffff;set1(b,~(int)(b>>32));fz=sx(b>>32);fv=0;X[tox(t2)]=t1;}
{int t1=sx(b>>32);u32 t2=r4;r4=(r4+1)&0xffffff;{u32 s=(b>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;X[tox(t2)]=t1;}
if(fz!=0)goto L2030;
{int t1=Y[aty(r4)];r1=(t1)&0xffffff;}
{int t1=X[atx(r4)];x0=t1;}
{int t1=x0;u32 t2=r1;{u32&r=t2;r=(r+0x4)&0xffffff;}X[tox(t2)]=t1;}
L2030:;SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.r0=r0;S.r1=r1;S.r5=r5;S.m0=m0;S.m1=m1;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;r0=S.r0;r1=S.r1;r5=S.r5;m0=S.m0;m1=S.m1;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_203b(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;u32 r0=S.r0;u32 r1=S.r1;u32 r5=S.r5;u32 m0=S.m0;u32 m1=S.m1;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{u32 t1=r0;{u32&r=t1;r=(r+0x5)&0xffffff;}int t2=X[atx(t1)];y0=t2;}
{b=0;fz=fe=0;fv=0;x1=8478;}
{u32 t1=r0;{u32&r=t1;r=(r+0x2)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{set0(b,200);}
{fv=__builtin_add_overflow(b,((i64)x0*x0<<9),&b);fz=fe=b;}
{{i64 s=b;int n=2;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{u32 t1=r1;{u32&r=t1;r=(r+0x7)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{bool c=(X[0x6]>>11&1);if(c)goto L2046;}
{int t1=x0;X[tox(r5)]=t1;}
L2046:;{int t1=sx(b>>8);u32 t2=r5;r5=(r5+1)&0xffffff;Y[toy(t2)]=t1;}
{u32 t1=r0;{u32&r=t1;r=(r+0x3)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{a=((i64)x0*x0<<9);fv=0;fz=fe=a;set1(b,128);}
{{i64 s=a;int n=29;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a;b=(i64)(-512000)<<32;}
{if(a>=b){b=a;fc=0;}else fc=1;a=(i64)(131072)<<32;}
{fv=b==INT64_MIN;b=(i64)(0-(u64)b);fz=fe=b;x0=6711;}
{int t1=lim(b);u32 t2=r5;r5=(r5+1)&0xffffff;b=a;X[tox(t2)]=t1;}
{int t1=sx(b>>32);X[tox(r5)]=t1;}
{int t1=x0;u32 t2=r5;{u32&r=t2;r=(r+0x2)&0xffffff;}X[tox(t2)]=t1;}
{bool c=(X[0x6]>>11&1);if(c)goto L2058;}
{int t1=x1;u32 t2=r1;{u32&r=t2;r=(r+0x4)&0xffffff;}X[tox(t2)]=t1;}
{int t1=sx(b>>32);set0(b,t1);}
{u32 t1=r5;int t2=sx(b>>32),t3=sx(b>>8);r5=(r5+1)&0xffffff;X[tox(t1)]=t2;Y[tox(t1)]=t3;}
{u32 t1=r5;int t2=sx(b>>32),t3=sx(b>>8);r5=(r5+1)&0xffffff;X[tox(t1)]=t2;Y[tox(t1)]=t3;}
L2058:;SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.x0=x0;S.r1=r1;S.m1=m1;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL x0=S.x0;r1=S.r1;m1=S.m1;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2059(State& S){
int x0=S.x0;u32 r1=S.r1;u32 m1=S.m1;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{x0=664;}
{int t1=x0;u32 t2=r1;{u32&r=t2;r=(r+0x4)&0xffffff;}X[tox(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y1=y1;S.r0=r0;S.r1=r1;S.r5=r5;S.m0=m0;S.m1=m1;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y1=S.y1;r0=S.r0;r1=S.r1;r5=S.r5;m0=S.m0;m1=S.m1;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_205d(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r5=S.r5;u32 m0=S.m0;u32 m1=S.m1;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{u32 t1=r0;{u32&r=t1;r=(r+0x2)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{set0(b,200);}
{fv=__builtin_add_overflow(b,((i64)x0*x0<<9),&b);fz=fe=b;x1=500;}
{u32 t1=r0;{u32&r=t1;r=(r+0x3)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=sx(b>>8);u32 t2=r5;r5=(r5+1)&0xffffff;a=((i64)x1*x0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;}
{u32 t1=r0;{u32&r=t1;r=(r+0x6)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=sx(a>>8);X[tox(r5)]=t1;}
{b=((i64)x0*x0<<9);fv=0;fz=fe=b;x0=4194304;}
{{i64 s=b;int n=31;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x1=8547;}
{bool c=(X[0x6]>>11&1);if(c)goto L206e;}
{u32 t1=r1;{u32&r=t1;r=(r+0x6)&0xffffff;}int t2=X[atx(t1)];y1=t2;}
{int t1=x1;u32 t2=r1;{u32&r=t2;r=(r+0x4)&0xffffff;}X[tox(t2)]=t1;}
{int t1=y1;Y[toy(r5)]=t1;}
L206e:;{u32 t1=r0;{u32&r=t1;r=(r+0xa)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{r5=(r5+1)&0xffffff;fz=fe=a;fv=0;}
if(fz!=0){i64 z=fz,e=fe;int v=fv,c=fc;fv=b==INT64_MIN;b=(i64)(0-(u64)b);fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
{a=((i64)x0*65536<<9);fv=0;fz=fe=a;}
{int t1=lim(b);u32 t2=r5;{u32&r=t2;r=(r+0x2)&0xffffff;}Y[toy(t2)]=t1;}
{int t1=sx(a>>32);u32 t2=r5;r5=(r5+1)&0xffffff;X[tox(t2)]=t1;}
{bool c=(X[0x6]>>11&1);if(c)goto L2077;}
{i64 qt1=lim48(a,0);int t1=(int)(qt1>>24),t2=sx(qt1);X[tox(r5)]=t1;Y[tox(r5)]=t2;}
L2077:;SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r3=r3;S.r5=r5;S.m0=m0;S.m1=m1;S.m3=m3;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r3=S.r3;r5=S.r5;m0=S.m0;m1=S.m1;m3=S.m3;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2078(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r3=S.r3;u32 r5=S.r5;u32 m0=S.m0;u32 m1=S.m1;u32 m3=S.m3;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc208f=0;
{u32 t1=r0;{u32&r=t1;r=(r+0x2)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{set0(b,200);}
{fv=__builtin_add_overflow(b,((i64)x0*x0<<9),&b);fz=fe=b;x1=8610;}
{u32 t1=r0;{u32&r=t1;r=(r+0x7)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{{i64 s=a;int n=14;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{int t1=sx(b>>8);u32 t2=r5;r5=(r5+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=lim(a);a=0;fz=fe=0;fv=0;X[tox(r5)]=t1;}
{u32 t1=r0;{u32&r=t1;r=(r+0x3)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{{i64 s=b;int n=16;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{set1(a,128);}
{u32 t1=r0;{u32&r=t1;r=(r+0x8)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=lim(b);u32 t2=r5;r5=(r5+1)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r1;{u32&r=t1;r=(r+0x6)&0xffffff;}int t2=X[atx(t1)];y0=t2;}
{int t1=lim(a);x0=t1;}
{bool c=(X[0x6]>>11&1);if(c)goto L2093;}
{int t1=sx(r5);a=0;fz=fe=0;fv=0;r3=(t1)&0xffffff;}
{b=((i64)y0<<32);set1(a,32);}
{int t1=y0;u32 t2=r3;r3=(r3+1)&0xffffff;{u64 q=a;b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;X[tox(t2)]=t1;}
{int t1=sx(b>>32);u32 t2=r3;r3=(r3+1)&0xffffff;{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;X[tox(t2)]=t1;}
{int t1=sx(a>>32);X[tox(r3)]=t1;}
{int t1=sx(b>>32);a=0;fz=fe=0;fv=0;r3=(t1)&0xffffff;}
lc208f=32;if(!lc208f)goto L2093;
L2091:;{u32 t1=r3;i64 qt2=lim48(a,0);int t2=(int)(qt2>>24),t3=sx(qt2);r3=(r3+1)&0xffffff;X[tox(t1)]=t2;Y[tox(t1)]=t3;}
{u32 t1=r3;i64 qt2=lim48(a,0);int t2=(int)(qt2>>24),t3=sx(qt2);r3=(r3+1)&0xffffff;X[tox(t1)]=t2;Y[tox(t1)]=t3;} E208f:if(--lc208f>0)goto L2091;
L2093:;{a=((i64)x0*-25000<<9);fv=0;fz=fe=a;}
{u32 t1=r0;{u32&r=t1;r=(r+0x6)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{int t1=sx(a>>8);u32 t2=r5;r5=(r5+1)&0xffffff;Y[toy(t2)]=t1;}
{u32 t1=r0;{u32&r=t1;r=(r+0xa)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{{i64 s=b;int n=16;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{fz=fe=a;fv=0;y1=1048576;}
if(fz!=0){i64 z=fz,e=fe;int v=fv,c=fc;fv=b==INT64_MIN;b=(i64)(0-(u64)b);fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
{int t1=y1;u32 t2=r5;r5=(r5+1)&0xffffff;Y[toy(t2)]=t1;}
{int t1=lim(b);Y[toy(r5)]=t1;}
{int t1=x1;u32 t2=r1;{u32&r=t2;r=(r+0x4)&0xffffff;}X[tox(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.r0=r0;S.r1=r1;S.r5=r5;S.n5=n5;S.m0=m0;S.m1=m1;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;r0=S.r0;r1=S.r1;r5=S.r5;n5=S.n5;m0=S.m0;m1=S.m1;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_20b6(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;u32 r0=S.r0;u32 r1=S.r1;u32 r5=S.r5;u32 n5=S.n5;u32 m0=S.m0;u32 m1=S.m1;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
goto L20b6;
L203e:;{u32 t1=r0;{u32&r=t1;r=(r+0x2)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{set0(b,200);}
{fv=__builtin_add_overflow(b,((i64)x0*x0<<9),&b);fz=fe=b;}
{{i64 s=b;int n=2;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{u32 t1=r1;{u32&r=t1;r=(r+0x7)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{bool c=(X[0x6]>>11&1);if(c)goto L2046;}
{int t1=x0;X[tox(r5)]=t1;}
L2046:;{int t1=sx(b>>8);u32 t2=r5;r5=(r5+1)&0xffffff;Y[toy(t2)]=t1;}
{u32 t1=r0;{u32&r=t1;r=(r+0x3)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{a=((i64)x0*x0<<9);fv=0;fz=fe=a;set1(b,128);}
{{i64 s=a;int n=29;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a;b=(i64)(-512000)<<32;}
{if(a>=b){b=a;fc=0;}else fc=1;a=(i64)(131072)<<32;}
{fv=b==INT64_MIN;b=(i64)(0-(u64)b);fz=fe=b;x0=6711;}
{int t1=lim(b);u32 t2=r5;r5=(r5+1)&0xffffff;b=a;X[tox(t2)]=t1;}
{int t1=sx(b>>32);X[tox(r5)]=t1;}
{int t1=x0;u32 t2=r5;{u32&r=t2;r=(r+0x2)&0xffffff;}X[tox(t2)]=t1;}
{bool c=(X[0x6]>>11&1);if(c)goto L2058;}
{int t1=x1;u32 t2=r1;{u32&r=t2;r=(r+0x4)&0xffffff;}X[tox(t2)]=t1;}
{int t1=sx(b>>32);set0(b,t1);}
{u32 t1=r5;int t2=sx(b>>32),t3=sx(b>>8);r5=(r5+1)&0xffffff;X[tox(t1)]=t2;Y[tox(t1)]=t3;}
{u32 t1=r5;int t2=sx(b>>32),t3=sx(b>>8);r5=(r5+1)&0xffffff;X[tox(t1)]=t2;Y[tox(t1)]=t3;}
L2058:;SPILL;return;
L20b6:;{set1(a,128);}
{u32 t1=r0;{u32&r=t1;r=(r+0x6)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{int t1=sx(a>>32);b=0;fz=fe=0;fv=0;x0=t1;}
{a=-((i64)x0*x0<<9);fv=0;fz=fe=a;n5=(4)&0xffffff;}
{{i64 s=a;int n=33;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{{u32 s=(a>>32)&0xffffff;int n=1;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;}
{u32 t1=r0;{u32&r=t1;r=(r+0x7)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=sx(a>>32);u32 t2=r5;r5=(r5+1)&0xffffff;X[tox(t2)]=t1;}
{u32 t1=r5;i64 qt2=lim48(b,0);int t2=(int)(qt2>>24),t3=sx(qt2);r5=(r5+1)&0xffffff;X[tox(t1)]=t2;Y[tox(t1)]=t3;}
{b=((i64)x0*x0<<9);fv=0;fz=fe=b;x1=32768;}
{{i64 s=b;int n=30;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{{u64 q=((i64)x1<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;a=(i64)(2097152)<<32;}
if((fz!=0&&(fz<0)==fv))goto L20cc;
{set0(a,600);}
{fv=__builtin_sub_overflow(a,((i64)x0*x0<<9),&a);fz=fe=a;y0=6990;}
{int t1=sx(a>>8);x0=t1;}
{a=((i64)y0*x0<<9);fv=0;fz=fe=a;}
{{i64 s=a;int n=24;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
L20cc:;{{u64 q=((i64)x1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x1=8825;}
{u32 t1=r5;int t2=lim(b),t3=lim(a);r5=(r5+1)&0xffffff;a=0;fz=fe=0;fv=0;X[tox(t1)]=t2;Y[tox(t1)]=t3;}
{u32 t1=r0;{u32&r=t1;r=(r+0x5)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{{i64 s=b;int n=16;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{u32 t1=r5;i64 qt2=lim48(a,0);int t2=(int)(qt2>>24),t3=sx(qt2);r5=(r5+1)&0xffffff;X[tox(t1)]=t2;Y[tox(t1)]=t3;}
{u32 t1=r0;{u32&r=t1;r=(r+0x4)&0xffffff;}int t2=X[atx(t1)];y0=t2;}
{int t1=lim(b);u32 t2=r5;{u32&r=t2;r=(r+n5)&0xffffff;}b=0;fz=fe=0;fv=0;Y[toy(t2)]=t1;}
goto L203e;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r5=r5;S.n5=n5;S.m0=m0;S.m1=m1;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r5=S.r5;n5=S.n5;m0=S.m0;m1=S.m1;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_20d5(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r5=S.r5;u32 n5=S.n5;u32 m0=S.m0;u32 m1=S.m1;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{u32 t1=r0;{u32&r=t1;r=(r+0x5)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{set1(b,66);}
{{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x1=8891;}
{int t1=sx(b>>32);y0=t1;}
{a=((i64)y0*x0<<9);fv=0;fz=fe=a;}
{{i64 s=a;int n=23;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{{u64 q=((i64)48<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
goto L20fb;
L20fb:;{{u64 q=((i64)24560<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz==0||(fz<0)!=fv))goto L2100;
{{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;n5=(2)&0xffffff;}
goto L20fb;
L2100:;{b=(i64)(65536)<<32;}
{bool c=(X[0x6]>>11&1)==0;if(c)goto L2106;}
{int t1=X[atx(r5)];b=(i64)(t1)<<32;}
{x1=8899;}
L2106:;{u32 t1=r0;{u32&r=t1;r=(r+0x7)&0xffffff;}int t2=X[atx(t1)];y0=t2;}
{int t1=lim(b);int t2=lim(a);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;X[tox(r5)]=t1;y1=t2;}
{int t1=sx(a>>32);u32 t2=r5;r5=(r5+1)&0xffffff;a=0;fz=fe=0;fv=0;Y[toy(t2)]=t1;}
{u32 t1=r5;i64 qt2=lim48(a,0);int t2=(int)(qt2>>24),t3=sx(qt2);r5=(r5+1)&0xffffff;b=((i64)y0*y0<<9);fv=0;fz=fe=b;X[tox(t1)]=t2;Y[tox(t1)]=t3;}
{{i64 s=b;int n=32;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{u32 t1=r0;{u32&r=t1;r=(r+0x6)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{int t1=lim(b);X[tox(r5)]=t1;}
{u32 t1=r0;{u32&r=t1;r=(r+0xa)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{{i64 s=a;int n=16;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{fz=fe=b;fv=0;}
if(fz!=0){i64 z=fz,e=fe;int v=fv,c=fc;fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
{int t1=lim(a);u32 t2=r5;r5=(r5+1)&0xffffff;b=0;fz=fe=0;fv=0;Y[toy(t2)]=t1;}
{int t1=x1;u32 t2=r1;{u32&r=t2;r=(r+0x4)&0xffffff;}X[tox(t2)]=t1;}
{set1(b,64);}
{u32 t1=r0;{u32&r=t1;r=(r+0xb)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=X[0x12];{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;a=(i64)(t1)<<32;}
{{i64 s=b;int n=17;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
if(fz>=0)goto L211a;
{fv=b==INT64_MIN;b=(i64)(0-(u64)b);fz=fe=b;}
{{u64 q=((i64)1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
L211a:;{int t1=lim(b);b=((i64)y1<<32);x0=t1;}
{int t1=sx(a>>32);b=((i64)x0*y1<<9);fv=0;fz=fe=b;X[tox(r5)]=t1;}
{int t1=sx(b>>32);Y[toy(r5)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r3=r3;S.r5=r5;S.n3=n3;S.n5=n5;S.m0=m0;S.m1=m1;S.m3=m3;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r3=S.r3;r5=S.r5;n3=S.n3;n5=S.n5;m0=S.m0;m1=S.m1;m3=S.m3;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_20f1(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r3=S.r3;u32 r5=S.r5;u32 n3=S.n3;u32 n5=S.n5;u32 m0=S.m0;u32 m1=S.m1;u32 m3=S.m3;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{a=0;fz=fe=0;fv=0;x1=8891;}
{fz=fe=b;fv=0;r3=(7582)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0xc)&0xffffff;}int t2=X[atx(t1)];n3=(t2)&0xffffff;}
{int t1=X[0x1d];{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t1;}
{u32 t1=r3;{u32&r=t1;r=(r+n3)&0xffffff;}int t2=Y[aty(t1)];b=0;fz=fe=0;fv=0;y0=t2;}
{a=((i64)y0*x0<<9);fv=0;fz=fe=a;}
{int t1=x0;u32 t2=r5;{u32&r=t2;r=(r+0x7)&0xffffff;}X[tox(t2)]=t1;}
L20fb:;{{u64 q=((i64)24560<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz==0||(fz<0)!=fv))goto L2100;
{{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;n5=(2)&0xffffff;}
goto L20fb;
L2100:;{b=(i64)(65536)<<32;}
{bool c=(X[0x6]>>11&1)==0;if(c)goto L2106;}
{int t1=X[atx(r5)];b=(i64)(t1)<<32;}
{x1=8899;}
L2106:;{u32 t1=r0;{u32&r=t1;r=(r+0x7)&0xffffff;}int t2=X[atx(t1)];y0=t2;}
{int t1=lim(b);int t2=lim(a);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;X[tox(r5)]=t1;y1=t2;}
{int t1=sx(a>>32);u32 t2=r5;r5=(r5+1)&0xffffff;a=0;fz=fe=0;fv=0;Y[toy(t2)]=t1;}
{u32 t1=r5;i64 qt2=lim48(a,0);int t2=(int)(qt2>>24),t3=sx(qt2);r5=(r5+1)&0xffffff;b=((i64)y0*y0<<9);fv=0;fz=fe=b;X[tox(t1)]=t2;Y[tox(t1)]=t3;}
{{i64 s=b;int n=32;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{u32 t1=r0;{u32&r=t1;r=(r+0x6)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{int t1=lim(b);X[tox(r5)]=t1;}
{u32 t1=r0;{u32&r=t1;r=(r+0xa)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{{i64 s=a;int n=16;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{fz=fe=b;fv=0;}
if(fz!=0){i64 z=fz,e=fe;int v=fv,c=fc;fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
{int t1=lim(a);u32 t2=r5;r5=(r5+1)&0xffffff;b=0;fz=fe=0;fv=0;Y[toy(t2)]=t1;}
{int t1=x1;u32 t2=r1;{u32&r=t2;r=(r+0x4)&0xffffff;}X[tox(t2)]=t1;}
{set1(b,64);}
{u32 t1=r0;{u32&r=t1;r=(r+0xb)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=X[0x12];{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;a=(i64)(t1)<<32;}
{{i64 s=b;int n=17;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
if(fz>=0)goto L211a;
{fv=b==INT64_MIN;b=(i64)(0-(u64)b);fz=fe=b;}
{{u64 q=((i64)1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
L211a:;{int t1=lim(b);b=((i64)y1<<32);x0=t1;}
{int t1=sx(a>>32);b=((i64)x0*y1<<9);fv=0;fz=fe=b;X[tox(r5)]=t1;}
{int t1=sx(b>>32);Y[toy(r5)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.r7=r7;S.n1=n1;S.n2=n2;S.n4=n4;S.n5=n5;S.n7=n7;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;r7=S.r7;n1=S.n1;n2=S.n2;n4=S.n4;n5=S.n5;n7=S.n7;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_211e(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n1=S.n1;u32 n2=S.n2;u32 n4=S.n4;u32 n5=S.n5;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc2125=0;int lc2131=0;
{m5=(33791)&0xffffff;}
{int t1=X[atx(r4)];r5=(t1)&0xffffff;}
{x1=4194304;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r0=(r0+1)&0xffffff;r4=(r4+1)&0xffffff;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r0=(r0+1)&0xffffff;r4=(r4-1)&0xffffff;b=((i64)x1*x0<<9);fv=0;fz=fe=b;x0=t2;y1=t4;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;x0=t2;}
lc2125=8;if(!lc2125)goto L212b;
L2127:;{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;a=((i64)x1*x0<<9);fv=0;fz=fe=a;x0=t2;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r5;r0=(r0+1)&0xffffff;r5=wrap(r5,1,0x3ff);fv=__builtin_add_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;b=((i64)x1*x0<<9);fv=0;fz=fe=b;x0=t2;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r5;r0=(r0+1)&0xffffff;r5=wrap(r5,1,0x3ff);fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;x0=t2;Y[toy(t4)]=t3;} E2125:if(--lc2125>0)goto L2127;
L212b:;{int t1=X[0x12];r1=(t1)&0xffffff;}
{r2=(2145)&0xffffff;}
{int t1=sx(m5);m7=(t1)&0xffffff;}
{int t1=sx(r5);r7=(t1)&0xffffff;}
{int t1=sx(r5);u32 t2=r4;r4=(r4+1)&0xffffff;X[tox(t2)]=t1;}
lc2131=8;if(!lc2131)goto L2160;
L2133:;{int t1=y1;a=((i64)y0<<32);b=(i64)(t1)<<32;}
{fv=b==INT64_MIN;b=mag(b);fz=fe=b;y0=-8388608;}
{int t1=sx(r7);{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r5=(t1)&0xffffff;}
{{u64 q=((i64)y1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;n7=(2)&0xffffff;}
{int t1=X[atx(r4)];int t2=lim(b);x1=t1;y0=t2;}
{int t1=sx(a>>32);u32 t2=r4;r4=(r4+1)&0xffffff;b=((i64)y1*y0<<9);fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{int t1=X[atx(r4)];int t2=lim(b);a=(i64)(t1)<<32;y1=t2;}
{int t1=X[atx(r4)];fv=__builtin_add_overflow(a,((i64)y1*x1<<9),&a);fz=fe=a;b=(i64)(t1)<<32;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+1)&0xffffff;fv=__builtin_sub_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;y0=t2;}
{u32 t1=r4;{u32&r=t1;r=(r+0x1)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=lim(b);u32 t2=r4;r4=(r4-1)&0xffffff;b=((i64)y0<<32);X[tox(t2)]=t1;}
{int t1=lim(a);fv=__builtin_sub_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;y0=t1;}
{fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;n2=(2)&0xffffff;}
{{i64 s=b;int n=8;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{int t1=lim(b);u32 t2=r4;r4=(r4+1)&0xffffff;Y[toy(t2)]=t1;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;n5=(t1)&0xffffff;}
{{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;b=(i64)(-8388608)<<32;}
{int t1=sx(a>>8);y1=t1;}
{r5=wrap(r5,(int)n5,0x3ff);{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{int t1=lim(b);u32 t2=r5;int t3=Y[aty(t2)];r5=wrap(r5,1,0x3ff);x1=t1;y0=t3;}
{u32 t1=r5;int t2=Y[aty(t1)];r5=wrap(r5,1,0x3ff);b=-((i64)x1*y0<<9);fv=0;fz=fe=b;y0=t2;}
{fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;n1=(2)&0xffffff;}
{u32 t1=r5;int t2=Y[aty(t1)];r5=wrap(r5,1,0x3ff);a=-((i64)x1*y0<<9);fv=0;fz=fe=a;y0=t2;}
{int t1=lim(b);u32 t2=r1;r1=(r1+n1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=Y[aty(t1)];r5=wrap(r5,1,0x3ff);b=-((i64)x1*y0<<9);fv=0;fz=fe=b;y0=t2;}
{int t1=lim(a);u32 t2=r1;r1=(r1+n1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;Y[toy(t2)]=t1;}
{int t1=X[atx(r4)],t2=Y[atx(r4)];y1=t1;y0=t2;}
{b=((i64)y0<<32);n4=(3)&0xffffff;}
{int t1=sx(r7);fv=__builtin_sub_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;r5=(t1)&0xffffff;}
{fv=__builtin_add_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;y1=-8388608;}
{{i64 s=b;int n=8;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{int t1=lim(b);u32 t2=r4;r4=(r4-n4)&0xffffff;b=((i64)y1<<32);Y[toy(t2)]=t1;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;n5=(t1)&0xffffff;}
{{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{int t1=sx(a>>8);y1=t1;}
{r5=wrap(r5,(int)n5,0x3ff);{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{int t1=lim(b);u32 t2=r5;int t3=Y[aty(t2)];r5=wrap(r5,1,0x3ff);x1=t1;y0=t3;}
{u32 t1=r5;int t2=Y[aty(t1)];r5=wrap(r5,1,0x3ff);b=-((i64)x1*y0<<9);fv=0;fz=fe=b;y0=t2;}
{r7=wrap(r7,(int)n7,0x3ff);fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;}
{u32 t1=r5;int t2=Y[aty(t1)];r5=wrap(r5,1,0x3ff);a=-((i64)x1*y0<<9);fv=0;fz=fe=a;y0=t2;}
{int t1=lim(b);u32 t2=r2;r2=(r2+n2)&0xffffff;fv=__builtin_add_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=Y[aty(t1)];r5=wrap(r5,1,0x3ff);b=-((i64)x1*y0<<9);fv=0;fz=fe=b;y0=t2;}
{int t1=lim(a);u32 t2=r2;r2=(r2+n2)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+1)&0xffffff;y0=t2;}
{int t1=Y[aty(r4)];y1=t1;} E2131:if(--lc2131>0)goto L2133;
L2160:;{int t1=sx(m1);m5=(t1)&0xffffff;}
{int t1=sx(m1);m7=(t1)&0xffffff;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r3=r3;S.r4=r4;S.r5=r5;S.n5=n5;S.m0=m0;S.m1=m1;S.m3=m3;S.m4=m4;S.m5=m5;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r3=S.r3;r4=S.r4;r5=S.r5;n5=S.n5;m0=S.m0;m1=S.m1;m3=S.m3;m4=S.m4;m5=S.m5;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2163(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 n5=S.n5;u32 m0=S.m0;u32 m1=S.m1;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc2184=0;int lc2170=0;
{int t1=X[atx(r4)],t2=Y[atx(r4)];a=(i64)(t1)<<32;b=(i64)(t2)<<32;}
{{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;y0=-8388608;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+1)&0xffffff;fv=b==INT64_MIN;b=mag(b);fz=fe=b;y1=t2;}
{int t1=Y[aty(r4)];{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r3=(t1)&0xffffff;}
{m5=(33023)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);r4=(r4-1)&0xffffff;x1=t2;y0=t3;}
{int t1=sx(a>>32);u32 t2=r4;r4=(r4+1)&0xffffff;b=((i64)y1*y0<<9);fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{r4=(r4+1)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);r4=(r4+1)&0xffffff;a=(i64)(t2)<<32;y1=t3;}
{int t1=Y[aty(r4)];fv=__builtin_add_overflow(a,((i64)y1*x1<<9),&a);fz=fe=a;y0=t1;}
{int t1=X[0x12];r1=(t1)&0xffffff;}
{int t1=lim(a);X[tox(r4)]=t1;}
lc2170=8;if(!lc2170)goto L2190;
L2172:;{b=((i64)y0<<32);x0=419430;}
{{i64 s=b;int n=8;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{int t1=X[atx(r4)];fv=__builtin_sub_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x1=t1;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;n5=(t1)&0xffffff;}
{int t1=sx(r3);fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;r5=(t1)&0xffffff;}
{{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;y1=-8388608;}
{int t1=lim(b);u32 t2=r4;r4=(r4+1)&0xffffff;b=((i64)y1<<32);Y[toy(t2)]=t1;}
{int t1=sx(a>>8);y1=t1;}
{int t1=Y[aty(r4)];{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;y0=t1;}
{int t1=sx(m5);m3=(t1)&0xffffff;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(b);r5=wrap(r5,(int)n5,0xff);a=((i64)y1*y0<<9);fv=0;fz=fe=a;x0=t2;y1=t3;}
{int t1=Y[aty(r5)];b=-((i64)y1*y0<<9);fv=0;fz=fe=b;y0=t1;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(a);r5=wrap(r5,1,0xff);x0=t2;y1=t3;}
{int t1=lim(b);X[tox(r4)]=t1;}
{int t1=lim(b);x1=t1;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=Y[aty(r5)];r0=(r0+1)&0xffffff;b=((i64)x1*y0<<9);fv=0;fz=fe=b;x1=t2;y0=t3;}
{fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;}
lc2184=2;if(!lc2184)goto L218e;
L2186:;{int t1=X[atx(r4)];int t2=lim(b);u32 t3=r1;r1=(r1+1)&0xffffff;{u64 q=((i64)x1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x1=t1;Y[toy(t3)]=t2;}
{u32 t1=r5;int t2=X[atx(t1)];r5=wrap(r5,1,0xff);a=((i64)x1*x0<<9);fv=0;fz=fe=a;x0=t2;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;x1=t2;}
{int t1=lim(b);b=((i64)y0<<32);Y[toy(r3)]=t1;}
{int t1=X[atx(r4)];int t2=lim(a);u32 t3=r1;r1=(r1+1)&0xffffff;{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x1=t1;Y[toy(t3)]=t2;}
{int t1=Y[aty(r5)];b=((i64)x1*y0<<9);fv=0;fz=fe=b;y0=t1;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;x1=t2;}
{int t1=lim(a);u32 t2=r3;r3=wrap(r3,1,0xff);a=((i64)x0<<32);X[tox(t2)]=t1;} E2184:if(--lc2184>0)goto L2186;
L218e:;{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r0=(r0-1)&0xffffff;r4=(r4-1)&0xffffff;x1=t2;y1=t4;}
{int t1=Y[aty(r4)];y0=t1;} E2170:if(--lc2170>0)goto L2172;
L2190:;{int t1=sx(r3);u32 t2=r4;{u32&r=t2;r=(r-0x2)&0xffffff;}Y[toy(t2)]=t1;}
{int t1=sx(m6);m5=(t1)&0xffffff;}
{int t1=sx(m6);m3=(t1)&0xffffff;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n1=n1;S.n2=n2;S.n5=n5;S.n7=n7;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m6=m6;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n1=S.n1;n2=S.n2;n5=S.n5;n7=S.n7;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m6=S.m6;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_21a2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n1=S.n1;u32 n2=S.n2;u32 n5=S.n5;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m6=S.m6;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc2205=0;int lc2215=0;int lc21a9=0;int lc21d7=0;int lc21dc=0;int lc21ee=0;int lc21f3=0;
{u32 t1=r4;{u32&r=t1;r=(r+0x4)&0xffffff;}int t2=X[atx(t1)];r2=(t2)&0xffffff;}
{int t1=X[0x12];a=0;fz=fe=0;fv=0;r5=(t1)&0xffffff;}
{b=0;fz=fe=0;fv=0;y0=1048576;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;x0=t2;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2+1)&0xffffff;a=-((i64)y0*x0<<9);fv=0;fz=fe=a;x1=t2;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;x0=t2;}
lc21a9=16;if(!lc21a9)goto L21af;
L21ab:;{u32 t1=r2;int t2=X[atx(t1)];r2=(r2+1)&0xffffff;b=-((i64)y0*x0<<9);fv=0;fz=fe=b;x1=t2;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r5;r0=(r0+1)&0xffffff;r5=(r5+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2+1)&0xffffff;a=-((i64)y0*x0<<9);fv=0;fz=fe=a;x1=t2;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r5;r0=(r0+1)&0xffffff;r5=(r5+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;x0=t2;Y[toy(t4)]=t3;} E21a9:if(--lc21a9>0)goto L21ab;
L21af:;{int t1=X[atx(r4)],t2=Y[atx(r4)];a=(i64)(t1)<<32;b=(i64)(t2)<<32;}
{int t1=Y[aty(r4)];{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;y1=t1;}
{fv=b==INT64_MIN;b=mag(b);fz=fe=b;y0=-4194304;}
{int t1=sx(a>>32);u32 t2=r4;r4=(r4+1)&0xffffff;{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{m2=(32799)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)],t3=Y[atx(t1)];r4=(r4+1)&0xffffff;{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;y1=t2;y0=t3;}
{int t1=X[0x12];a=((i64)y1<<32);r2=(t1)&0xffffff;}
{int t1=lim(b);b=(i64)(2676)<<32;y1=t1;}
{fv=__builtin_add_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;x0=2549;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{{i64 s=a;int n=14;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{int t1=Y[aty(r4)];{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;y1=t1;}
{int t1=sx(r2);{u64 q=b;fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;r5=(t1)&0xffffff;}
if((fz<0)==fv){a=b;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+1)&0xffffff;r7=(t2)&0xffffff;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r3=(t1)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+1)&0xffffff;{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;r1=(t2)&0xffffff;}
{n5=(2)&0xffffff;}
{u32 t1=r3;int t2=Y[aty(t1)];r3=(r3+1)&0xffffff;y0=t2;}
{int t1=sx(a>>8);a=((i64)y0<<32);x0=t1;}
{u32 t1=r3;int t2=Y[aty(t1)];r3=(r3+1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;y0=t2;}
{fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;b=(i64)(-8388608)<<32;}
{int t1=sx(n5);{u64 q=a;b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;n2=(t1)&0xffffff;}
{{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;x1=-4194304;}
{int t1=lim(a);a=((i64)y1<<32);y0=t1;}
{if(a>=b){b=a;fc=0;}else fc=1;a=(i64)(4194304)<<32;}
{int t1=sx(n5);fv=__builtin_sub_overflow(a,((i64)y0*y0<<9),&a);fz=fe=a;n7=(t1)&0xffffff;}
{int t1=lim(b);{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;y1=t1;}
{int t1=x1;fv=__builtin_add_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;b=(i64)(t1)<<32;}
{int t1=sx(n2);fv=__builtin_sub_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;n1=(t1)&0xffffff;}
{int t1=sx(m2);m5=(t1)&0xffffff;}
{int t1=lim(b);u32 t2=r7;r7=(r7+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=x1;u32 t2=r7;r7=(r7+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=lim(a);X[tox(r7)]=t1;}
{int t1=lim(a);u32 t2=r7;r7=(r7-1)&0xffffff;Y[toy(t2)]=t1;}
{int t1=lim(b);u32 t2=r7;r7=(r7-1)&0xffffff;Y[toy(t2)]=t1;}
;
lc21d7=6;if(!lc21d7)goto L21ed;
L21d9:;{int t1=Y[aty(r1)];y0=t1;}
{u32 t1=r7;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r7=(r7+1)&0xffffff;r2=wrap(r2,(int)n2,0x1f);x0=t2;y1=t4;}
{u32 t1=r7;int t2=X[atx(t1)];int t3=y1;u32 t4=r1;r7=(r7+1)&0xffffff;r1=(r1+1)&0xffffff;a=-((i64)x0*y1<<9);fv=0;fz=fe=a;x0=t2;Y[toy(t4)]=t3;}
lc21dc=8;if(!lc21dc)goto L21ea;
L21de:;{int t1=X[atx(r7)];int t2=Y[aty(r1)];fv=__builtin_sub_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t1;y1=t2;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r7;int t4=Y[aty(t3)];r1=(r1-1)&0xffffff;r7=(r7-1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r7;int t4=Y[aty(t3)];r1=(r1+1)&0xffffff;r7=(r7-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r7;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r7=(r7+1)&0xffffff;r2=wrap(r2,(int)n2,0x1f);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,1);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r7;int t2=X[atx(t1)];int t3=y0;u32 t4=r1;r7=(r7+1)&0xffffff;r1=(r1-1)&0xffffff;b=-((i64)y0*x0<<9);fv=0;fz=fe=b;x0=t2;Y[toy(t4)]=t3;}
{int t1=lim(up(a));int t2=lim(up(a));u32 t3=r5;r5=wrap(r5,(int)n5,0x1f);X[tox(r1)]=t1;Y[toy(t3)]=t2;}
{int t1=X[atx(r7)];int t2=Y[aty(r1)];fv=__builtin_sub_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;x0=t1;y0=t2;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r7;int t4=Y[aty(t3)];r1=(r1+1)&0xffffff;r7=(r7-1)&0xffffff;fv=__builtin_sub_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r7;int t4=Y[aty(t3)];r1=(r1-1)&0xffffff;r7=(r7-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{u32 t1=r7;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r7=(r7+1)&0xffffff;r2=wrap(r2,(int)n2,0x1f);fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;b=rnd(b,1);fz=fe=b;x0=t2;y1=t4;}
{u32 t1=r7;int t2=X[atx(t1)];int t3=y1;u32 t4=r1;r7=(r7+1)&0xffffff;r1=(r1+1)&0xffffff;a=-((i64)x0*y1<<9);fv=0;fz=fe=a;x0=t2;Y[toy(t4)]=t3;}
{int t1=lim(up(b));int t2=lim(up(b));u32 t3=r5;r5=wrap(r5,(int)n5,0x1f);X[tox(r1)]=t1;Y[toy(t3)]=t2;} E21dc:if(--lc21dc>0)goto L21de;
L21ea:;{u32 t1=r7;int t2=X[atx(t1)];u32 t3=r1;int t4=Y[aty(t3)];r7=(r7-1)&0xffffff;r1=(r1-1)&0xffffff;x1=t2;y1=t4;}
{u32 t1=r7;int t2=X[atx(t1)];int t3=y0;u32 t4=r1;r7=(r7-1)&0xffffff;r1=(r1+n1)&0xffffff;x0=t2;Y[toy(t4)]=t3;}
{r2=wrap(r2,-(int)n2,0x1f);} E21d7:if(--lc21d7>0)goto L21d9;
L21ed:;{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=wrap(r5,1,0x1f);r2=wrap(r2,1,0x1f);x0=t2;y0=t4;}
lc21ee=6;if(!lc21ee)goto L2204;
L21f0:;{int t1=Y[aty(r1)];y0=t1;}
{u32 t1=r7;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r7=(r7+1)&0xffffff;r2=wrap(r2,(int)n2,0x1f);x0=t2;y1=t4;}
{u32 t1=r7;int t2=X[atx(t1)];int t3=y1;u32 t4=r1;r7=(r7+1)&0xffffff;r1=(r1+1)&0xffffff;a=-((i64)x0*y1<<9);fv=0;fz=fe=a;x0=t2;Y[toy(t4)]=t3;}
lc21f3=8;if(!lc21f3)goto L2201;
L21f5:;{int t1=X[atx(r7)];int t2=Y[aty(r1)];fv=__builtin_sub_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t1;y1=t2;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r7;int t4=Y[aty(t3)];r1=(r1-1)&0xffffff;r7=(r7-1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r7;int t4=Y[aty(t3)];r1=(r1+1)&0xffffff;r7=(r7-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r7;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r7=(r7+1)&0xffffff;r2=wrap(r2,(int)n2,0x1f);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,1);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r7;int t2=X[atx(t1)];int t3=y0;u32 t4=r1;r7=(r7+1)&0xffffff;r1=(r1-1)&0xffffff;b=-((i64)y0*x0<<9);fv=0;fz=fe=b;x0=t2;Y[toy(t4)]=t3;}
{int t1=lim(up(a));int t2=lim(up(a));u32 t3=r5;r5=wrap(r5,(int)n5,0x1f);X[tox(r1)]=t1;Y[toy(t3)]=t2;}
{int t1=X[atx(r7)];int t2=Y[aty(r1)];fv=__builtin_sub_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;x0=t1;y0=t2;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r7;int t4=Y[aty(t3)];r1=(r1+1)&0xffffff;r7=(r7-1)&0xffffff;fv=__builtin_sub_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r7;int t4=Y[aty(t3)];r1=(r1-1)&0xffffff;r7=(r7-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{u32 t1=r7;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r7=(r7+1)&0xffffff;r2=wrap(r2,(int)n2,0x1f);fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;b=rnd(b,1);fz=fe=b;x0=t2;y1=t4;}
{u32 t1=r7;int t2=X[atx(t1)];int t3=y1;u32 t4=r1;r7=(r7+1)&0xffffff;r1=(r1+1)&0xffffff;a=-((i64)x0*y1<<9);fv=0;fz=fe=a;x0=t2;Y[toy(t4)]=t3;}
{int t1=lim(up(b));int t2=lim(up(b));u32 t3=r5;r5=wrap(r5,(int)n5,0x1f);X[tox(r1)]=t1;Y[toy(t3)]=t2;} E21f3:if(--lc21f3>0)goto L21f5;
L2201:;{u32 t1=r7;int t2=X[atx(t1)];u32 t3=r1;int t4=Y[aty(t3)];r7=(r7-1)&0xffffff;r1=(r1-1)&0xffffff;x1=t2;y1=t4;}
{u32 t1=r7;int t2=X[atx(t1)];int t3=y0;u32 t4=r1;r7=(r7-1)&0xffffff;r1=(r1+n1)&0xffffff;x0=t2;Y[toy(t4)]=t3;}
{r2=wrap(r2,-(int)n2,0x1f);} E21ee:if(--lc21ee>0)goto L21f0;
L2204:;{int t1=X[0x12];r2=(t1)&0xffffff;}
lc2205=16;if(!lc2205)goto L220d;
L2207:;{u32 t1=r2;int t2=Y[aty(t1)];r2=wrap(r2,1,0x1f);a=(i64)(t2)<<32;}
{{i64 s=a;int n=2;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=wrap(r2,-1,0x1f);b=(i64)(t2)<<32;}
{{i64 s=b;int n=2;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{int t1=lim(up(a));u32 t2=r2;r2=wrap(r2,1,0x1f);Y[toy(t2)]=t1;}
{int t1=lim(up(b));u32 t2=r2;r2=wrap(r2,1,0x1f);Y[toy(t2)]=t1;} E2205:if(--lc2205>0)goto L2207;
L220d:;{int t1=sx(m6);m2=(t1)&0xffffff;}
{int t1=sx(m6);m5=(t1)&0xffffff;}
;
{int t1=X[atx(r4)];r5=(t1)&0xffffff;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+1)&0xffffff;y1=t2;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=(r2+1)&0xffffff;y0=t2;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=(r2+1)&0xffffff;a=((i64)y1*y0<<9);fv=0;fz=fe=a;y0=t2;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=(r2+1)&0xffffff;b=((i64)y1*y0<<9);fv=0;fz=fe=b;y0=t2;}
lc2215=16;if(!lc2215)goto L2219;
L2217:;{int t1=lim(a);u32 t2=r5;u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2+1)&0xffffff;a=((i64)y1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(b);u32 t2=r5;u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2+1)&0xffffff;b=((i64)y1*y0<<9);fv=0;fz=fe=b;X[tox(t2)]=t1;y0=t4;} E2215:if(--lc2215>0)goto L2217;
L2219:;SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r4=r4;S.n4=n4;S.m0=m0;S.m1=m1;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r4=S.r4;n4=S.n4;m0=S.m0;m1=S.m1;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_221a(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r4=S.r4;u32 n4=S.n4;u32 m0=S.m0;u32 m1=S.m1;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc221e=0;
{u32 t1=r0;int t2=X[atx(t1)];int t3=Y[aty(r4)];r0=(r0+1)&0xffffff;x0=t2;y0=t3;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;a=((i64)y0*x0<<9);fv=0;fz=fe=a;x0=t2;}
{int t1=X[0x12];b=((i64)y0*x0<<9);fv=0;fz=fe=b;r1=(t1)&0xffffff;}
{n4=(2)&0xffffff;}
lc221e=16;if(!lc221e)goto L2232;
L2220:;{{i64 s=a;int n=6;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{{i64 s=b;int n=6;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{int t1=lim(a);x0=t1;}
{int t1=lim(b);a=-((i64)x0*x0<<9);fv=0;fz=fe=a;y0=t1;}
{int t1=x0;x1=t1;}
{int t1=lim(a);b=-((i64)y0*y0<<9);fv=0;fz=fe=b;x0=t1;}
{int t1=y0;fv=__builtin_add_overflow(a,((i64)x0*x0<<9),&a);fz=fe=a;y1=t1;}
{{i64 s=a;int n=2;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);r4=(r4+n4)&0xffffff;{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t2;y0=t3;}
{int t1=Y[aty(r4)];fv=__builtin_add_overflow(b,((i64)y0*y0<<9),&b);fz=fe=b;y0=t1;}
{{i64 s=b;int n=2;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(a);r4=(r4-1)&0xffffff;{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x0=t2;y1=t3;}
{int t1=X[atx(r4)];a=((i64)y1*y0<<9);fv=0;fz=fe=a;x1=t1;}
{int t1=lim(b);u32 t2=r4;int t3=Y[aty(t2)];r4=(r4-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;x1=t1;y1=t3;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r0=(r0+1)&0xffffff;r4=(r4+1)&0xffffff;b=((i64)x1*y0<<9);fv=0;fz=fe=b;x1=t2;y0=t4;}
{int t1=lim(a);int t2=lim(a);u32 t3=r1;r1=(r1+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;X[tox(r4)]=t1;Y[toy(t3)]=t2;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r4;r0=(r0+1)&0xffffff;r4=(r4-1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;x1=t2;Y[toy(t4)]=t3;}
{int t1=lim(b);u32 t2=r1;r1=(r1+1)&0xffffff;b=((i64)x1*y0<<9);fv=0;fz=fe=b;Y[toy(t2)]=t1;} E221e:if(--lc221e>0)goto L2220;
L2232:;SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r5=r5;S.m0=m0;S.m1=m1;S.m2=m2;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r5=S.r5;m0=S.m0;m1=S.m1;m2=S.m2;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2233(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r5=S.r5;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{u32 t1=r0;{u32&r=t1;r=(r+0x3)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{y1=8786;}
{{i64 s=a;int n=16;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{u32 t1=r0;{u32&r=t1;r=(r+0x7)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=lim(a);b=-((i64)x0*x0<<9);fv=0;fz=fe=b;Y[toy(r5)]=t1;}
{u32 t1=r0;{u32&r=t1;r=(r+0xb)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)11<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz!=0&&(fz<0)==fv)){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=lim(a);u32 t2=r0;{u32&r=t2;r=(r+0xb)&0xffffff;}X[tox(t2)]=t1;}
{{u64 q=((i64)12086<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{int t1=sx(a>>32);r2=(t1)&0xffffff;}
{{i64 s=b;int n=33;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{int t1=sx(a>>32);{u32 s=(b>>32)&0xffffff;int n=1;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;x1=t1;}
{int t1=X[atx(r2)];x0=t1;}
{u32 t1=r0;{u32&r=t1;r=(r+0x4)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{int t1=x0;u32 t2=r5;r5=(r5+1)&0xffffff;X[tox(t2)]=t1;}
{{u64 q=((i64)1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{int t1=sx(a>>32);x0=t1;}
{int t1=sx(b>>32);a=((i64)x0*x0<<9);fv=0;fz=fe=a;X[tox(r5)]=t1;}
{{i64 s=a;int n=32;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{int t1=y1;u32 t2=r1;{u32&r=t2;r=(r+0x4)&0xffffff;}X[tox(t2)]=t1;}
{int t1=lim(a);a=0;fz=fe=0;fv=0;x0=t1;}
{a=-((i64)x1*x0<<9);fv=0;fz=fe=a;}
{int t1=lim(a);u32 t2=r5;r5=(r5+1)&0xffffff;b=0;fz=fe=0;fv=0;Y[toy(t2)]=t1;}
{bool c=(X[0x6]>>11&1);if(c)goto L2251;}
{i64 qt1=lim48(b,0);int t1=(int)(qt1>>24),t2=sx(qt1);X[tox(r5)]=t1;Y[tox(r5)]=t2;}
L2251:;SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y1=y1;S.r1=r1;S.r5=r5;S.m1=m1;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y1=S.y1;r1=S.r1;r5=S.r5;m1=S.m1;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_224a(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y1=S.y1;u32 r1=S.r1;u32 r5=S.r5;u32 m1=S.m1;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{int t1=y1;u32 t2=r1;{u32&r=t2;r=(r+0x4)&0xffffff;}X[tox(t2)]=t1;}
{int t1=lim(a);a=0;fz=fe=0;fv=0;x0=t1;}
{a=-((i64)x1*x0<<9);fv=0;fz=fe=a;}
{int t1=lim(a);u32 t2=r5;r5=(r5+1)&0xffffff;b=0;fz=fe=0;fv=0;Y[toy(t2)]=t1;}
{bool c=(X[0x6]>>11&1);if(c)goto L2251;}
{i64 qt1=lim48(b,0);int t1=(int)(qt1>>24),t2=sx(qt1);X[tox(r5)]=t1;Y[tox(r5)]=t2;}
L2251:;SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2252(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc225a=0;int lc226f=0;
{r5=(1785)&0xffffff;}
{int t1=sx(r4);r2=(t1)&0xffffff;}
{r3=(1801)&0xffffff;}
{int t1=sx(r5);b=0;fz=fe=0;fv=0;r7=(t1)&0xffffff;}
{int t1=Y[aty(r2)];a=0;fz=fe=0;fv=0;y0=t1;}
{int t1=X[atx(r2)];{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r1=(t1)&0xffffff;}
lc225a=16;if(!lc225a)goto L2260;
L225c:;{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;x0=t2;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;x1=t2;}
{int t1=x0;u32 t2=r5;r5=(r5+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=x1;u32 t2=r3;r3=(r3+1)&0xffffff;{u64 q=a;fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;X[tox(t2)]=t1;} E225a:if(--lc225a>0)goto L225c;
L2260:;{SPILL;S.call(r1,0);FILL;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=(r2+1)&0xffffff;b=0;fz=fe=0;fv=0;y0=t2;}
{int t1=sx(r7);a=((i64)y0<<32);r5=(t1)&0xffffff;}
{{u64 q=a;fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
{SPILL;S.call(r1,0);FILL;}
{r5=(1785)&0xffffff;}
{r4=(1801)&0xffffff;}
{int t1=X[0x12];r1=(t1)&0xffffff;}
{u32 t1=r2;int t2=X[atx(t1)],t3=Y[atx(t1)];r2=(r2+1)&0xffffff;y1=t2;y0=t3;}
{u32 t1=r5;int t2=X[atx(t1)];r5=(r5+1)&0xffffff;x0=t2;}
{int t1=X[atx(r2)];a=((i64)y0*x0<<9);fv=0;fz=fe=a;x0=t1;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;x0=t2;}
{int t1=Y[aty(r2)];b=((i64)y0*x0<<9);fv=0;fz=fe=b;x0=t1;}
lc226f=15;if(!lc226f)goto L2275;
L2271:;{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r1;r5=(r5+1)&0xffffff;r1=(r1+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;x0=t2;Y[toy(t4)]=t3;}
{int t1=lim(a);a=((i64)y0*x0<<9);fv=0;fz=fe=a;x0=t1;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r1;r4=(r4+1)&0xffffff;r1=(r1+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;x0=t2;Y[toy(t4)]=t3;}
{int t1=lim(b);b=((i64)y0*x0<<9);fv=0;fz=fe=b;x0=t1;} E226f:if(--lc226f>0)goto L2271;
L2275:;{int t1=lim(a);u32 t2=r1;r1=(r1+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;Y[toy(t2)]=t1;}
{int t1=lim(b);Y[toy(r1)]=t1;}
{int t1=lim(a),t2=lim(b);X[tox(r2)]=t1;Y[tox(r2)]=t2;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n1=n1;S.n4=n4;S.n5=n5;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n1=S.n1;n4=S.n4;n5=S.n5;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2279(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n1=S.n1;u32 n4=S.n4;u32 n5=S.n5;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc2281=0;int lc2293=0;int lc22b2=0;
{n4=(2)&0xffffff;}
{m5=(32799)&0xffffff;}
{b=0;fz=fe=0;fv=0;r5=(1792)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)],t3=Y[atx(t1)];r4=(r4+1)&0xffffff;set1(b,~(int)(b>>32));fz=sx(b>>32);fv=0;y1=t2;y0=t3;}
{int t1=Y[aty(r4)];{u32 s=(b>>32)&0xffffff;int n=1;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;r7=(t1)&0xffffff;}
{int t1=X[atx(r4)];int t2=lim(b);a=((i64)y0<<32);b=(i64)(t1)<<32;y0=t2;}
lc2281=16;if(!lc2281)goto L2288;
L2283:;{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;set1(a,(int)(a>>32)&(y0));fz=sx(a>>32);fv=0;r2=(t2)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;{u64 q=((i64)y1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x1=t2;}
{int t1=lim(b);u32 t2=r5;r5=wrap(r5,1,0x1f);X[tox(t2)]=t1;}
{int t1=sx(r7);u32 t2=r5;r5=wrap(r5,1,0x1f);X[tox(t2)]=t1;}
if(!((fe>>55)!=(fe>>63))){b=((i64)x1<<32);r7=r2;} E2281:if(--lc2281>0)goto L2283;
L2288:;{int t1=lim(b);set1(a,(int)(a>>32)&(y0));fz=sx(a>>32);fv=0;X[tox(r4)]=t1;}
{int t1=sx(r7);u32 t2=r4;r4=(r4-1)&0xffffff;Y[toy(t2)]=t1;}
{int t1=lim(a);u32 t2=r4;r4=(r4+n4)&0xffffff;a=0;fz=fe=0;fv=0;Y[toy(t2)]=t1;}
{int t1=X[atx(r4)];x1=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+1)&0xffffff;{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;y1=t2;}
if(fz==0)goto L229d;
{int t1=sx(r5);r0=(t1)&0xffffff;}
{u32 t1=r5;int t2=X[atx(t1)];r5=wrap(r5,1,0x1f);x0=t2;}
{u32 t1=r5;int t2=X[atx(t1)];r5=wrap(r5,1,0x1f);a=((i64)x1*x0<<9);fv=0;fz=fe=a;x0=t2;}
{{i64 s=a;int n=8;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{b=((i64)x1*x0<<9);fv=0;fz=fe=b;n5=(2)&0xffffff;}
lc2293=16;if(!lc2293)goto L229c;
L2295:;{{i64 s=b;int n=8;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{int t1=lim(a);y0=t1;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(b);r5=wrap(r5,1,0x1f);a=((i64)y1*y0<<9);fv=0;fz=fe=a;x0=t2;y0=t3;}
{u32 t1=r5;int t2=X[atx(t1)];r5=wrap(r5,1,0x1f);b=((i64)y1*y0<<9);fv=0;fz=fe=b;y0=t2;}
{int t1=lim(a);u32 t2=r0;r0=(r0+1)&0xffffff;a=((i64)x1*x0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;}
{{i64 s=a;int n=8;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{int t1=lim(b);u32 t2=r0;r0=(r0+1)&0xffffff;b=((i64)x1*y0<<9);fv=0;fz=fe=b;X[tox(t2)]=t1;} E2293:if(--lc2293>0)goto L2295;
L229c:;{r5=wrap(r5,-(int)n5,0x1f);}
L229d:;{int t1=X[atx(r4)];r1=(t1)&0xffffff;}
{int t1=sx(r5);r0=(t1)&0xffffff;}
{int t1=sx(n0);n1=(t1)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r0=(r0+1)&0xffffff;r4=(r4+1)&0xffffff;b=0;fz=fe=0;fv=0;x0=t2;y1=t4;}
{r1=(r1+n1)&0xffffff;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;{u64 q=((i64)y1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;y0=t2;}
{u32 t1=r4;{u32&r=t1;r=(r+0x4)&0xffffff;}int t2=Y[aty(t1)];y0=t2;}
{int t1=sx(r5);r0=(t1)&0xffffff;}
{int t1=y0;X[0x9]=t1;}
{SPILL;f_211e(S);FILL;}
{int t1=X[0x9];y0=t1;}
{int t1=X[0x12];a=0;fz=fe=0;fv=0;r5=(t1)&0xffffff;}
{{u64 q=((i64)y0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=-8388608;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;r0=(1792)&0xffffff;}
{int t1=sx(r5);r2=(t1)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r5;int t4=Y[aty(t3)];r0=(r0+1)&0xffffff;r5=(r5+1)&0xffffff;x0=t2;y1=t4;}
{int t1=lim(a);b=((i64)y1*y0<<9);fv=0;fz=fe=b;x1=t1;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r5;int t4=Y[aty(t3)];r0=(r0+1)&0xffffff;r5=(r5+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;x0=t2;y1=t4;}
{a=((i64)y1*y0<<9);fv=0;fz=fe=a;}
lc22b2=15;if(!lc22b2)goto L22b8;
L22b4:;{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r5;int t4=Y[aty(t3)];r0=(r0+1)&0xffffff;r5=(r5+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;x0=t2;y1=t4;}
{int t1=lim(b);u32 t2=r2;r2=(r2+1)&0xffffff;b=((i64)y1*y0<<9);fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r5;int t4=Y[aty(t3)];r0=(r0+1)&0xffffff;r5=(r5+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;x0=t2;y1=t4;}
{int t1=lim(a);u32 t2=r2;r2=(r2+1)&0xffffff;a=((i64)y1*y0<<9);fv=0;fz=fe=a;Y[toy(t2)]=t1;} E22b2:if(--lc22b2>0)goto L22b4;
L22b8:;{int t1=lim(b);u32 t2=r2;r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;Y[toy(t2)]=t1;}
{int t1=lim(a);u32 t2=r2;r2=(r2+1)&0xffffff;Y[toy(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.r0=r0;S.r3=r3;S.r4=r4;S.m0=m0;S.m3=m3;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;r0=S.r0;r3=S.r3;r4=S.r4;m0=S.m0;m3=S.m3;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_22bb(State& S){
i64 a=S.a;int x0=S.x0;u32 r0=S.r0;u32 r3=S.r3;u32 r4=S.r4;u32 m0=S.m0;u32 m3=S.m3;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc1f2f=0;int lc1f34=0;
goto L22bb;
L1f2e:;{int t1=X[atx(r4)];a=0;fz=fe=0;fv=0;r3=(t1)&0xffffff;}
lc1f2f=256;if(!lc1f2f)goto L1f33;
L1f31:;{int t1=lim(a);u32 t2=r3;r3=(r3+1)&0xffffff;Y[toy(t2)]=t1;}
{int t1=lim(a);u32 t2=r3;r3=(r3+1)&0xffffff;Y[toy(t2)]=t1;} E1f2f:if(--lc1f2f>0)goto L1f31;
L1f33:;{int t1=X[0x12];r0=(t1)&0xffffff;}
lc1f34=16;if(!lc1f34)goto L1f38;
L1f36:;{int t1=lim(a);u32 t2=r0;r0=(r0+1)&0xffffff;Y[toy(t2)]=t1;}
{int t1=lim(a);u32 t2=r0;r0=(r0+1)&0xffffff;Y[toy(t2)]=t1;} E1f34:if(--lc1f34>0)goto L1f36;
L1f38:;{int t1=sx(r3);a=(i64)(t1)<<32;}
{int t1=sx(r3);X[tox(r4)]=t1;}
{{u64 q=((i64)90112<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)!=fv)goto L1f3f;
{int t1=x0;X[0x6cc]=t1;}
L1f3f:;SPILL;return;
L22bb:;{x0=8899;}
goto L1f2e;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r4=r4;S.r5=r5;S.r6=r6;S.r7=r7;S.n1=n1;S.n5=n5;S.n6=n6;S.m0=m0;S.m4=m4;S.m5=m5;S.m6=m6;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r4=S.r4;r5=S.r5;r6=S.r6;r7=S.r7;n1=S.n1;n5=S.n5;n6=S.n6;m0=S.m0;m4=S.m4;m5=S.m5;m6=S.m6;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_22c3(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r4=S.r4;u32 r5=S.r5;u32 r6=S.r6;u32 r7=S.r7;u32 n1=S.n1;u32 n5=S.n5;u32 n6=S.n6;u32 m0=S.m0;u32 m4=S.m4;u32 m5=S.m5;u32 m6=S.m6;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc22d1=0;int lc22e0=0;
{m5=(24575)&0xffffff;}
{int t1=X[atx(r4)];r5=(t1)&0xffffff;}
{int t1=Y[aty(r4)];n5=(t1)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+1)&0xffffff;r7=(t2)&0xffffff;}
{int t1=sx(m5);m7=(t1)&0xffffff;}
{r5=modu(r5,sx(n5),0x5fff);}
{u32 t1=r4;int t2=X[atx(t1)],t3=Y[atx(t1)];r4=(r4+1)&0xffffff;y1=t2;y0=t3;}
{u32 t1=r4;int t2=X[atx(t1)],t3=Y[atx(t1)];r4=(r4+1)&0xffffff;b=((i64)y0<<32);x1=t2;x0=t3;}
{n6=(2)&0xffffff;}
{int t1=X[atx(r4)];r6=(t1)&0xffffff;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4-1)&0xffffff;n5=(t2)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r0=(r0+1)&0xffffff;r4=(r4-1)&0xffffff;a=(i64)(t2)<<32;b=(i64)(t4)<<32;}
{int t1=sx(r6);b=((i64)y0<<32);n1=(t1)&0xffffff;}
lc22d1=16;if(!lc22d1)goto L22d8;
L22d3:;{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;y0=t2;}
{int t1=lim(b);{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;y1=t1;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=modu(r7,sx(1),0x5fff);fv=__builtin_sub_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;y0=t2;}
{int t1=lim(a);u32 t2=r5;r5=modu(r5,sx(1),0x5fff);fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=y0;u32 t4=r6;r0=(r0+1)&0xffffff;r6=(r6+n6)&0xffffff;a=(i64)(t2)<<32;Y[toy(t4)]=t3;} E22d1:if(--lc22d1>0)goto L22d3;
L22d8:;{int v=sx(n1);fc=v>>0&1;n1=(sx(v^0x1))&0xffffff;}
{int t1=lim(b);Y[toy(r4)]=t1;}
{int t1=y1;u32 t2=r4;r4=(r4-1)&0xffffff;X[tox(t2)]=t1;}
{int t1=X[atx(r4)];r5=(t1)&0xffffff;}
{int t1=sx(r7);u32 t2=r4;r4=(r4+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=sx(n1);r6=(t1)&0xffffff;}
{int t1=sx(m0);m7=(t1)&0xffffff;}
{r5=modu(r5,-sx(n5),0x5fff);}
lc22e0=8;if(!lc22e0)goto L22e6;
L22e2:;{u32 t1=r5;int t2=Y[aty(t1)];r5=modu(r5,sx(1),0x5fff);y0=t2;}
{u32 t1=r5;int t2=Y[aty(t1)];r5=modu(r5,sx(1),0x5fff);y1=t2;}
{int t1=y0;u32 t2=r6;r6=(r6+n6)&0xffffff;Y[toy(t2)]=t1;}
{int t1=y1;u32 t2=r6;r6=(r6+n6)&0xffffff;Y[toy(t2)]=t1;} E22e0:if(--lc22e0>0)goto L22e2;
L22e6:;{int t1=sx(m0);m5=(t1)&0xffffff;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n1=n1;S.n2=n2;S.n4=n4;S.n6=n6;S.n7=n7;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n1=S.n1;n2=S.n2;n4=S.n4;n6=S.n6;n7=S.n7;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_22e8(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n1=S.n1;u32 n2=S.n2;u32 n4=S.n4;u32 n6=S.n6;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc2329=0;int lc2348=0;
{u32 t1=r1;{u32&r=t1;r=(r+0x7)&0xffffff;}int t2=X[atx(t1)];y1=t2;}
{u32 t1=r0;{u32&r=t1;r=(r+0x7)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{set0(a,254);}
{fv=__builtin_add_overflow(a,((i64)x0*x0<<9),&a);fz=fe=a;y0=-8388608;}
{{i64 s=a;int n=32;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{u32 t1=r0;{u32&r=t1;r=(r+0x8)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{{i64 s=b;int n=16;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{int t1=lim(a);x0=t1;}
{int t1=lim(b);b=0;fz=fe=0;fv=0;x1=t1;}
{b=-((i64)x1*x0<<9);fv=0;fz=fe=b;x1=0;}
{int t1=y1;u32 t2=r5;r5=(r5+1)&0xffffff;{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;X[tox(t2)]=t1;}
{int t1=x1;u32 t2=r5;r5=(r5-1)&0xffffff;{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{{i64 s=a;int n=2;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{i64 s=b;int n=2;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{int t1=lim(a);u32 t2=r5;r5=(r5+1)&0xffffff;a=((i64)y0*x0<<9);fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{int t1=x1;u32 t2=r5;r5=(r5+1)&0xffffff;{u64 q=((i64)y0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;X[tox(t2)]=t1;}
{r2=(7642)&0xffffff;}
{u32 t1=r5;int t2=lim(a),t3=lim(b);r5=(r5+1)&0xffffff;X[tox(t1)]=t2;Y[tox(t1)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=(r2+1)&0xffffff;b=(i64)(t2)<<32;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=(r2+1)&0xffffff;a=(i64)(t2)<<32;}
{int t1=sx(r5);r7=(t1)&0xffffff;}
{int t1=lim(b);u32 t2=r5;u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2+1)&0xffffff;X[tox(t2)]=t1;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r5;u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2+1)&0xffffff;X[tox(t2)]=t1;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r5;u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2+1)&0xffffff;X[tox(t2)]=t1;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r5;int t3=Y[aty(r2)];r5=(r5+1)&0xffffff;X[tox(t2)]=t1;a=(i64)(t3)<<32;}
{int t1=lim(b);u32 t2=r5;r5=(r5+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=lim(a);u32 t2=r5;r5=(r5+1)&0xffffff;X[tox(t2)]=t1;}
{set1(a,192);}
{u32 t1=r1;{u32&r=t1;r=(r+0x6)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;n4=(3)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x2)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=sx(a>>32);X[tox(r5)]=t1;}
{int t1=sx(a>>32);a=0;fz=fe=0;fv=0;r4=(t1)&0xffffff;}
{b=0;fz=fe=0;fv=0;set0(a,206);}
{fv=__builtin_add_overflow(a,((i64)x0*11<<9),&a);fz=fe=a;}
{u32 t1=r0;{u32&r=t1;r=(r+0x3)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{{u64 q=((i64)64<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{{i64 s=b;int n=17;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{{i64 s=a;int n=24;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{int t1=lim(b);fz=fe=b;fv=0;x0=t1;}
{int t1=lim(a);x1=t1;}
if(fz<0)goto L2319;
{fv=__builtin_add_overflow(a,((i64)x0*3000<<9),&a);fz=fe=a;}
{fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;n7=(0)&0xffffff;}
goto L231c;
L2319:;{fv=__builtin_add_overflow(a,((i64)x0*-206<<9),&a);fz=fe=a;}
{fv=__builtin_add_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;n7=(0)&0xffffff;}
L231c:;{{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;b=(i64)(5000)<<32;}
{{u64 q=b;fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;r2=(7648)&0xffffff;}
if((fz<0)!=fv){b=a;}
{u32 t1=r0;{u32&r=t1;r=(r+0x9)&0xffffff;}int t2=X[atx(t1)];x1=t2;}
{int t1=lim(b);b=0;fz=fe=0;fv=0;y0=t1;}
{{u64 q=((i64)x1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;a=(i64)(-8388608)<<32;}
{{i64 s=b;int n=16;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{int t1=lim(b);fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a;x0=t1;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=(r2+1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)x0*x0<<9),&a);fz=fe=a;y1=t2;}
{r4=(r4+1)&0xffffff;b=((i64)y1*y0<<9);fv=0;fz=fe=b;}
{int t1=lim(a);a=0;fz=fe=0;fv=0;x1=t1;}
lc2329=6;if(!lc2329)goto L232f;
L232b:;{u32 t1=r2;int t2=Y[aty(t1)];r2=(r2+1)&0xffffff;{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;set0(b,t2);}
{u32 t1=r4;int t2=x1,t3=x0;r4=(r4-1)&0xffffff;X[tox(t1)]=t2;Y[tox(t1)]=t3;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=(r2+1)&0xffffff;y1=t2;}
{u32 t1=r4;int t2=sx(b>>32),t3=sx(b>>8);r4=(r4+n4)&0xffffff;b=((i64)y1*y0<<9);fv=0;fz=fe=b;X[tox(t1)]=t2;Y[tox(t1)]=t3;} E2329:if(--lc2329>0)goto L232b;
L232f:;{b=(i64)(20695)<<32;}
{{u64 q=a;fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;a=(i64)(0)<<32;}
{u32 t1=r0;{u32&r=t1;r=(r+0x2)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{set0(a,2653);}
{fv=__builtin_add_overflow(a,((i64)x0*72<<9),&a);fz=fe=a;}
{{i64 s=a;int n=24;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{int t1=lim(b);{u64 q=b;fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;n6=(t1)&0xffffff;}
if((fz!=0&&(fz<0)==fv)){a=b;}
{set1(b,127);}
{u32 t1=r0;{u32&r=t1;r=(r+0xa)&0xffffff;}int t2=X[atx(t1)];y0=t2;}
{{u64 q=((i64)y0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;r2=(7660)&0xffffff;}
{{u32 s=(b>>32)&0xffffff;int n=16;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{int t1=sx(b>>32);b=0;fz=fe=0;fv=0;n1=(t1)&0xffffff;}
{set1(b,128);}
{u32 t1=r0;{u32&r=t1;r=(r+0x4)&0xffffff;}int t2=X[atx(t1)];y0=t2;}
{int t1=lim(a);{u64 q=((i64)y0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=t1;}
{{u32 s=(b>>32)&0xffffff;int n=16;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{int t1=sx(b>>32);y0=t1;}
{b=((i64)y0*y0<<9);fv=0;fz=fe=b;n2=(7980)&0xffffff;}
{int t1=lim(b);x1=t1;}
lc2348=12;if(!lc2348)goto L235b;
L234a:;{u32 t1=r2;int t2=Y[aty(t1)];r2=(r2+1)&0xffffff;b=0;fz=fe=0;fv=0;y0=t2;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=(r2+1)&0xffffff;a=((i64)y0*x0<<9);fv=0;fz=fe=a;y1=t2;}
{set0(a,0);}
{b=((i64)y1*x1<<9);fv=0;fz=fe=b;y0=7684;}
{{i64 s=b;int n=18;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{u32 t1=r4;int t2=sx(a>>32),t3=sx(a>>8);r4=(r4-1)&0xffffff;{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;X[tox(t1)]=t2;Y[tox(t1)]=t3;}
{int t1=sx(b>>32);{u32 s=(b>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;r3=(t1)&0xffffff;}
{int t1=sx(n7);{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;y0=t1;}
{u32 t1=r3;int t2=Y[aty(t1)];r3=(r3+1)&0xffffff;{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;y0=t2;}
{int t1=sx(b>>8);b=((i64)y0<<32);y1=t1;}
{int t1=Y[aty(r3)];fv=__builtin_sub_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;y0=t1;}
{int t1=sx(n1);fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;y1=t1;}
{int t1=lim(b);y0=t1;}
{int t1=lim(a);a=((i64)y1*y0<<9);fv=0;fz=fe=a;n7=(t1)&0xffffff;}
{{u64 q=a;fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{u32 t1=r4;int t2=lim(b),t3=lim(a);r4=(r4+n4)&0xffffff;X[tox(t1)]=t2;Y[tox(t1)]=t3;} E2348:if(--lc2348>0)goto L234a;
L235b:;{int t1=sx(n7);a=(i64)(t1)<<32;}
{int t1=sx(n6);b=(i64)(t1)<<32;}
{{u64 q=a;fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{int t1=sx(n2);u32 t2=r1;{u32&r=t2;r=(r+0x4)&0xffffff;}X[tox(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.r0=r0;S.m0=m0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;r0=S.r0;m0=S.m0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_238f(State& S){
i64 a=S.a;int x0=S.x0;u32 r0=S.r0;u32 m0=S.m0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;a=(i64)(t2)<<32;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;x0=t2;}
{{i64 s=a;int n=7;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;set1(a,(int)(a>>32)|(x0));fz=sx(a>>32);fv=0;x0=t2;}
{{i64 s=a;int n=7;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;set1(a,(int)(a>>32)|(x0));fz=sx(a>>32);fv=0;x0=t2;}
{{i64 s=a;int n=7;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{set1(a,(int)(a>>32)|(x0));fz=sx(a>>32);fv=0;}
{{i64 s=a;int n=5;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.r1=r1;S.r2=r2;S.r4=r4;S.n1=n1;S.m1=m1;S.m2=m2;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;r1=S.r1;r2=S.r2;r4=S.r4;n1=S.n1;m1=S.m1;m2=S.m2;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_23f6(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 n1=S.n1;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
goto L23f6;
L23df:;{int t1=X[0x25];a=(i64)(t1)<<32;}
{x0=2359296;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;r1=(11318)&0xffffff;}
if(fz<0)goto L23fd;
{{u32 s=(a>>32)&0xffffff;int n=16;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;}
{{u64 q=((i64)48<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
{int t1=sx(a>>32);n1=(t1)&0xffffff;}
if((fz!=0&&(fz<0)==fv))goto L23fd;
{u32 t1=r1;{u32&r=t1;r=(r+n1)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=x0;X[0x25]=t1;}
goto L23fd;
L23eb:;{x0=4194304;}
{int t1=X[0x76f];a=(i64)(t1)<<32;}
{{u32 s=(a>>32)&0xffffff;int n=16;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;}
{int t1=X[0x25];{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;b=(i64)(t1)<<32;}
{{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x1=8323072;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x0=2359296;}
if((fz!=0&&(fz<0)==fv)){a=((i64)x1<<32);}
{int t1=sx(a>>32);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;X[0x25]=t1;}
if(fz<0)goto L23fd;
L23f6:;{r1=(11318)&0xffffff;}
{{u32 s=(b>>32)&0xffffff;int n=16;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;}
{{u64 q=((i64)48<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
{int t1=sx(b>>32);n1=(t1)&0xffffff;}
if((fz!=0&&(fz<0)==fv))goto L23fd;
{int t1=sx(a>>32);u32 t2=r1;{u32&r=t2;r=(r+n1)&0xffffff;}X[tox(t2)]=t1;}
L23fd:;{SPILL;f_2430(S);FILL;}
{r4=(11313)&0xffffff;}
{r1=(36)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+1)&0xffffff;x0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+1)&0xffffff;x1=t2;}
{int t1=X[atx(r4)];y0=t1;}
{int t1=x0;u32 t2=r1;r1=(r1+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=x1;u32 t2=r1;r1=(r1+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=y0;X[tox(r1)]=t1;}
{int t1=X[0x2c34];x0=t1;}
{int t1=X[0x2c35];a=(i64)(t1)<<32;}
{int t1=x0;{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;r2=(t1)&0xffffff;}
if(fz==0)goto L242e;
{int v=X[0x7];fc=v>>0&1;X[0x7]=sx(v|0x1);}
{int v=X[0x6];fc=v>>3&1;X[0x6]=sx(v|0x8);}
{r1=(36)&0xffffff;}
{a=0;fz=fe=0;fv=0;r4=(11313)&0xffffff;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2+1)&0xffffff;set0(a,t2);}
{{i64 s=a;int n=8;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{{u32 s=(b>>32)&0xffffff;int n=16;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{int t1=X[atx(r1)];x0=t1;}
{int v=sx(r2);fc=v>>6&1;r2=(sx(v&~0x40))&0xffffff;}
{int t1=sx(b>>32);u32 t2=r1;r1=(r1+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r4;r4=(r4+1)&0xffffff;X[tox(t2)]=t1;}
{{i64 s=a;int n=16;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{{u32 s=(b>>32)&0xffffff;int n=16;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{int t1=X[atx(r1)];x0=t1;}
{int t1=sx(b>>32);u32 t2=r1;r1=(r1+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r4;r4=(r4+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=sx(r2);X[0x2c34]=t1;}
{{i64 s=a;int n=40;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{int t1=X[atx(r1)];x0=t1;}
{int t1=sx(b>>32);u32 t2=r1;r1=(r1+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r4;r4=(r4+1)&0xffffff;X[tox(t2)]=t1;}
{x0=-7340032;}
{int t1=X[0x24];a=(i64)(t1)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x0=-8388608;}
if(fz==0)goto L23eb;
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x0=-3145728;}
if(fz==0)goto L23df;
{int t1=X[0x26];{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;a=(i64)(t1)<<32;}
if(fz!=0)goto L23fd;
{int t1=sx(a>>32);X[0x25]=t1;}
goto L23fd;
L242e:;{int v=X[0x6];fc=v>>3&1;X[0x6]=sx(v&~0x8);}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.r1=r1;S.r2=r2;S.r4=r4;S.n1=n1;S.m1=m1;S.m2=m2;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;r1=S.r1;r2=S.r2;r4=S.r4;n1=S.n1;m1=S.m1;m2=S.m2;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2407(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 n1=S.n1;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
goto L2407;
L23df:;{int t1=X[0x25];a=(i64)(t1)<<32;}
{x0=2359296;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;r1=(11318)&0xffffff;}
if(fz<0)goto L23fd;
{{u32 s=(a>>32)&0xffffff;int n=16;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;}
{{u64 q=((i64)48<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
{int t1=sx(a>>32);n1=(t1)&0xffffff;}
if((fz!=0&&(fz<0)==fv))goto L23fd;
{u32 t1=r1;{u32&r=t1;r=(r+n1)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=x0;X[0x25]=t1;}
goto L23fd;
L23eb:;{x0=4194304;}
{int t1=X[0x76f];a=(i64)(t1)<<32;}
{{u32 s=(a>>32)&0xffffff;int n=16;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;}
{int t1=X[0x25];{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;b=(i64)(t1)<<32;}
{{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x1=8323072;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x0=2359296;}
if((fz!=0&&(fz<0)==fv)){a=((i64)x1<<32);}
{int t1=sx(a>>32);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;X[0x25]=t1;}
if(fz<0)goto L23fd;
{r1=(11318)&0xffffff;}
{{u32 s=(b>>32)&0xffffff;int n=16;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;}
{{u64 q=((i64)48<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
{int t1=sx(b>>32);n1=(t1)&0xffffff;}
if((fz!=0&&(fz<0)==fv))goto L23fd;
{int t1=sx(a>>32);u32 t2=r1;{u32&r=t2;r=(r+n1)&0xffffff;}X[tox(t2)]=t1;}
L23fd:;{SPILL;f_2430(S);FILL;}
{r4=(11313)&0xffffff;}
{r1=(36)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+1)&0xffffff;x0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+1)&0xffffff;x1=t2;}
{int t1=X[atx(r4)];y0=t1;}
{int t1=x0;u32 t2=r1;r1=(r1+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=x1;u32 t2=r1;r1=(r1+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=y0;X[tox(r1)]=t1;}
L2407:;{int t1=X[0x2c34];x0=t1;}
{int t1=X[0x2c35];a=(i64)(t1)<<32;}
{int t1=x0;{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;r2=(t1)&0xffffff;}
if(fz==0)goto L242e;
{int v=X[0x7];fc=v>>0&1;X[0x7]=sx(v|0x1);}
{int v=X[0x6];fc=v>>3&1;X[0x6]=sx(v|0x8);}
{r1=(36)&0xffffff;}
{a=0;fz=fe=0;fv=0;r4=(11313)&0xffffff;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2+1)&0xffffff;set0(a,t2);}
{{i64 s=a;int n=8;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{{u32 s=(b>>32)&0xffffff;int n=16;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{int t1=X[atx(r1)];x0=t1;}
{int v=sx(r2);fc=v>>6&1;r2=(sx(v&~0x40))&0xffffff;}
{int t1=sx(b>>32);u32 t2=r1;r1=(r1+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r4;r4=(r4+1)&0xffffff;X[tox(t2)]=t1;}
{{i64 s=a;int n=16;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{{u32 s=(b>>32)&0xffffff;int n=16;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{int t1=X[atx(r1)];x0=t1;}
{int t1=sx(b>>32);u32 t2=r1;r1=(r1+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r4;r4=(r4+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=sx(r2);X[0x2c34]=t1;}
{{i64 s=a;int n=40;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{int t1=X[atx(r1)];x0=t1;}
{int t1=sx(b>>32);u32 t2=r1;r1=(r1+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r4;r4=(r4+1)&0xffffff;X[tox(t2)]=t1;}
{x0=-7340032;}
{int t1=X[0x24];a=(i64)(t1)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x0=-8388608;}
if(fz==0)goto L23eb;
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x0=-3145728;}
if(fz==0)goto L23df;
{int t1=X[0x26];{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;a=(i64)(t1)<<32;}
if(fz!=0)goto L23fd;
{int t1=sx(a>>32);X[0x25]=t1;}
goto L23fd;
L242e:;{int v=X[0x6];fc=v>>3&1;X[0x6]=sx(v&~0x8);}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_242f(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r2=r2;S.r3=r3;S.r5=r5;S.m2=m2;S.m3=m3;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r2=S.r2;r3=S.r3;r5=S.r5;m2=S.m2;m3=S.m3;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2430(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r2=S.r2;u32 r3=S.r3;u32 r5=S.r5;u32 m2=S.m2;u32 m3=S.m3;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
goto L2430;
Lae6:;{bool c=(X[0x6]>>12&1);if(c)goto Laf1;}
;
for(int q=2;q>0;q--){}
;
Laf1:;SPILL;return;
L2430:;{int t1=X[0x24];x1=t1;}
{int t1=X[0x744];a=((i64)x1<<32);b=(i64)(t1)<<32;}
{{u64 q=((i64)1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x0=11367;}
{{u32 s=(a>>32)&0xffffff;int n=21;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{{u32 s=(b>>32)&0xffffff;int n=16;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{int t1=sx(a>>32);{u64 q=((i64)x1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r2=(t1)&0xffffff;}
{int t1=sx(b>>32);X[0x24]=t1;}
{SPILL;f_29e3(S);FILL;}
{int v=X[0x759];fc=v>>0&1;}
if(!fc)goto L2461;
{int t1=X[atx(r2)];r2=(t1)&0xffffff;}
{bool c=(X[0x6]>>18&1);if(c)goto L24ba;}
{int t1=x1;X[0x24]=t1;}
{r0=(2358)&0xffffff;}
SPILL;S.call(r2,0);return;
L2461:;SPILL;return;
L24ba:;{r0=(2358)&0xffffff;}
{x0=-1048576;}
{int t1=X[0x24];a=0;fz=fe=0;fv=0;b=(i64)(t1)<<32;}
{int t1=X[0x25];{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;x0=t1;}
if((fz<0)==fv){SPILL;S.call(r2,0);return;}
{r5=(59446)&0xffffff;}
{int t1=X[0x26];x1=t1;}
{int t1=lim(b);Y[0x4]=t1;}
{int t1=sx(r0);Y[0x8]=t1;}
{int t1=x0;Y[0x5]=t1;}
{int t1=x1;Y[0x6]=t1;}
{int t1=lim(a);Y[0x9]=t1;}
{int t1=sx(r2);Y[0x7]=t1;}
{int t1=sx(r5);Y[0xa]=t1;}
{int t1=sx(r2);a=((i64)x0<<32);b=(i64)(t1)<<32;}
{bool c=(X[0x27]>>6&1)==0;if(c)goto L24df;}
{{u64 q=((i64)3218<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if(fz!=0)goto L24df;
{int t1=X[0x744];b=(i64)(t1)<<32;}
{x0=-4194304;}
{{u64 q=((i64)1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
if(fz<0)goto L24d9;
{{u32 s=(b>>32)&0xffffff;int n=16;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{int t1=X[0x24];{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x0=t1;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if(fz!=0)goto L24df;
L24d9:;{{u32 s=(a>>32)&0xffffff;int n=16;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;}
{int t1=sx(a>>32);X[0x742]=t1;}
{int v=X[0x27];fc=v>>23&1;X[0x27]=sx(v&~0x800000);}
{SPILL;f_25d9(S);FILL;}
goto Lae6;
L24df:;{u32 t1=r5;{u32&r=t1;r=(r+0x7)&0xffffff;}int t2=X[atx(t1)];y0=t2;}
{a=((i64)y0<<32);b=(i64)(11482)<<32;}
{int t1=Y[0x4];x0=t1;}
{fv=__builtin_add_overflow(b,((i64)x0*8<<9),&b);fz=fe=b;}
{int t1=sx(b>>32);r3=(t1)&0xffffff;}
{u32 t1=r5;{u32&r=t1;r=(r+0xc)&0xffffff;}int t2=X[atx(t1)];y1=t2;}
{bool c=(y1>>6&1);if(c)goto L2509;}
{bool c=(X[0x6]>>3&1)==0;if(c)goto L24f2;}
{bool c=(y1>>2&1)==0;if(c)goto L2509;}
{int t1=X[0x744];b=(i64)(t1)<<32;}
{fz=fe=b;fv=0;}
if(fz!=0)goto L24f9;
{b=0;fz=fe=0;fv=0;a=(i64)(0)<<32;}
goto L2504;
L24f2:;{bool c=(X[0x6]>>4&1);if(c)goto L24f7;}
{bool c=(y1>>0&1)==0;if(c)goto L2509;}
goto L24f9;
L24f7:;{bool c=(y1>>1&1)==0;if(c)goto L2509;}
L24f9:;{{u64 q=((i64)2<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
if(fz>=0)goto L2503;
{int t1=X[0x744];b=(i64)(t1)<<32;}
{{u64 q=((i64)1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{int v=sx(a>>32);fc=v>>0&1;}
{int t1=X[atx(r3)];r3=(t1)&0xffffff;}
if(fz==0){a=b;}
{int t1=Y[0x7];fz=fe=a;fv=0;r2=(t1)&0xffffff;}
if(fz<0){SPILL;S.call(r3,0);return;}
L2503:;{b=(i64)(983040)<<32;}
L2504:;{int t1=X[atx(r3)];set1(b,(int)(b>>32)&(x0));fz=sx(b>>32);fv=0;r3=(t1)&0xffffff;}
{{u32 s=(a>>32)&0xffffff;int n=16;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;}
{int t1=Y[0x7];{u64 q=a;fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;r2=(t1)&0xffffff;}
{u32 t1=r5;{u32&r=t1;r=(r+0xd)&0xffffff;}int t2=X[atx(t1)];y1=t2;}
if(fz==0){SPILL;S.call(r3,0);return;}
L2509:;{int t1=Y[0x8];b=(i64)(t1)<<32;}
{{u64 q=((i64)428<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{x0=65536;}
{int t1=Y[0x9];a=(i64)(t1)<<32;}
{int t1=sx(b>>32);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r0=(t1)&0xffffff;}
{int t1=sx(b>>32);Y[0x8]=t1;}
{int t1=Y[0xa];b=(i64)(t1)<<32;}
{{u64 q=((i64)24<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{int t1=lim(a);Y[0x9]=t1;}
{int t1=sx(b>>32);Y[0xa]=t1;}
{int t1=sx(b>>32);r5=(t1)&0xffffff;}
{bool c=(sx(a>>32)>>20&1)==0;if(c)goto L24df;}
{int t1=Y[0x4];x0=t1;}
{int t1=x0;X[0x24]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r5=r5;S.n1=n1;S.m1=m1;S.m2=m2;S.m3=m3;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r5=S.r5;n1=S.n1;m1=S.m1;m2=S.m2;m3=S.m3;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2473(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r5=S.r5;u32 n1=S.n1;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
goto L2473;
Lae6:;{bool c=(X[0x6]>>12&1);if(c)goto Laf1;}
;
for(int q=2;q>0;q--){}
;
Laf1:;SPILL;return;
L2430:;{int t1=X[0x24];x1=t1;}
{int t1=X[0x744];a=((i64)x1<<32);b=(i64)(t1)<<32;}
{{u64 q=((i64)1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x0=11367;}
{{u32 s=(a>>32)&0xffffff;int n=21;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{{u32 s=(b>>32)&0xffffff;int n=16;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{int t1=sx(a>>32);{u64 q=((i64)x1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r2=(t1)&0xffffff;}
{int t1=sx(b>>32);X[0x24]=t1;}
{SPILL;f_29e3(S);FILL;}
{int v=X[0x759];fc=v>>0&1;}
if(!fc)goto L2461;
{int t1=X[atx(r2)];r2=(t1)&0xffffff;}
{bool c=(X[0x6]>>18&1);if(c)goto L24ba;}
{int t1=x1;X[0x24]=t1;}
{r0=(2358)&0xffffff;}
SPILL;S.call(r2,0);return;
L2461:;SPILL;return;
L2473:;{{u32 s=(a>>32)&0xffffff;int n=7;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;}
{{u64 q=((i64)2<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0)goto L248b;
{{u64 q=((i64)3<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0)goto L249c;
{bool c=(x0>>16&1)==0;if(c)goto L248a;}
{b=((i64)x0<<32);x1=393216;}
{set1(b,(int)(b>>32)&(x1));fz=sx(b>>32);fv=0;}
{{u64 q=((i64)x1<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;set1(b,64);}
if(fz==0)goto L2488;
{set1(b,12);}
{int v=sx(a>>32);fc=v>>0&1;}
{int t1=X[0x76f];a=(i64)(t1)<<32;}
if(fc){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=b;fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
if(!fc){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
{set1(b,28);}
{if(a>=b){b=a;fc=0;}else fc=1;set1(a,100);}
{{u64 q=a;fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz!=0&&(fz<0)==fv)){b=a;}
L2488:;{int t1=lim(b);X[0x76f]=t1;}
L248a:;SPILL;return;
L248b:;{int t1=X[0x75b];b=(i64)(t1)<<32;}
{set1(b,(int)(b>>32)&(15));fz=sx(b>>32);fv=0;}
{r1=(11458)&0xffffff;}
{int t1=sx(b>>32);n1=(t1)&0xffffff;}
{b=(i64)(8323072)<<32;}
{int v=x0;fc=v>>16&1;}
if(!fc){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r1;{u32&r=t1;r=(r+n1)&0xffffff;}int t2=X[atx(t1)];r1=(t2)&0xffffff;}
{int t1=X[0x2cc1];a=b;x1=t1;}
{int t1=sx(b>>32);set1(a,(int)(a>>32)^(x1));fz=sx(a>>32);fv=0;X[0x2cc0]=t1;}
{int t1=sx(a>>32);X[0x2cc1]=t1;}
SPILL;S.call(r1,0);return;
L249c:;{a=((i64)x0*x0<<9);fv=0;fz=fe=a;x0=8323072;}
if(fz!=0){a=((i64)x0<<32);}
{int v=X[0x75c];fc=v>>0&1;}
if(fc){i64 z=fz,e=fe;int v=fv,c=fc;set1(a,(int)(a>>32)^(x0));fz=sx(a>>32);fv=0; fz=z;fe=e;fv=v;fc=c;}
{bool c=(x0>>16&1)==0;if(c)goto L248a;}
{b=a;}
{a=(i64)(4194304)<<32;}
{x0=-5242880;}
{int t1=sx(b>>32);X[0x26]=t1;}
{int t1=sx(a>>32);X[0x25]=t1;}
{int t1=x0;X[0x24]=t1;}
goto L2430;
L24ba:;{r0=(2358)&0xffffff;}
{x0=-1048576;}
{int t1=X[0x24];a=0;fz=fe=0;fv=0;b=(i64)(t1)<<32;}
{int t1=X[0x25];{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;x0=t1;}
if((fz<0)==fv){SPILL;S.call(r2,0);return;}
{r5=(59446)&0xffffff;}
{int t1=X[0x26];x1=t1;}
{int t1=lim(b);Y[0x4]=t1;}
{int t1=sx(r0);Y[0x8]=t1;}
{int t1=x0;Y[0x5]=t1;}
{int t1=x1;Y[0x6]=t1;}
{int t1=lim(a);Y[0x9]=t1;}
{int t1=sx(r2);Y[0x7]=t1;}
{int t1=sx(r5);Y[0xa]=t1;}
{int t1=sx(r2);a=((i64)x0<<32);b=(i64)(t1)<<32;}
{bool c=(X[0x27]>>6&1)==0;if(c)goto L24df;}
{{u64 q=((i64)3218<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if(fz!=0)goto L24df;
{int t1=X[0x744];b=(i64)(t1)<<32;}
{x0=-4194304;}
{{u64 q=((i64)1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
if(fz<0)goto L24d9;
{{u32 s=(b>>32)&0xffffff;int n=16;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{int t1=X[0x24];{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x0=t1;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if(fz!=0)goto L24df;
L24d9:;{{u32 s=(a>>32)&0xffffff;int n=16;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;}
{int t1=sx(a>>32);X[0x742]=t1;}
{int v=X[0x27];fc=v>>23&1;X[0x27]=sx(v&~0x800000);}
{SPILL;f_25d9(S);FILL;}
goto Lae6;
L24df:;{u32 t1=r5;{u32&r=t1;r=(r+0x7)&0xffffff;}int t2=X[atx(t1)];y0=t2;}
{a=((i64)y0<<32);b=(i64)(11482)<<32;}
{int t1=Y[0x4];x0=t1;}
{fv=__builtin_add_overflow(b,((i64)x0*8<<9),&b);fz=fe=b;}
{int t1=sx(b>>32);r3=(t1)&0xffffff;}
{u32 t1=r5;{u32&r=t1;r=(r+0xc)&0xffffff;}int t2=X[atx(t1)];y1=t2;}
{bool c=(y1>>6&1);if(c)goto L2509;}
{bool c=(X[0x6]>>3&1)==0;if(c)goto L24f2;}
{bool c=(y1>>2&1)==0;if(c)goto L2509;}
{int t1=X[0x744];b=(i64)(t1)<<32;}
{fz=fe=b;fv=0;}
if(fz!=0)goto L24f9;
{b=0;fz=fe=0;fv=0;a=(i64)(0)<<32;}
goto L2504;
L24f2:;{bool c=(X[0x6]>>4&1);if(c)goto L24f7;}
{bool c=(y1>>0&1)==0;if(c)goto L2509;}
goto L24f9;
L24f7:;{bool c=(y1>>1&1)==0;if(c)goto L2509;}
L24f9:;{{u64 q=((i64)2<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
if(fz>=0)goto L2503;
{int t1=X[0x744];b=(i64)(t1)<<32;}
{{u64 q=((i64)1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{int v=sx(a>>32);fc=v>>0&1;}
{int t1=X[atx(r3)];r3=(t1)&0xffffff;}
if(fz==0){a=b;}
{int t1=Y[0x7];fz=fe=a;fv=0;r2=(t1)&0xffffff;}
if(fz<0){SPILL;S.call(r3,0);return;}
L2503:;{b=(i64)(983040)<<32;}
L2504:;{int t1=X[atx(r3)];set1(b,(int)(b>>32)&(x0));fz=sx(b>>32);fv=0;r3=(t1)&0xffffff;}
{{u32 s=(a>>32)&0xffffff;int n=16;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;}
{int t1=Y[0x7];{u64 q=a;fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;r2=(t1)&0xffffff;}
{u32 t1=r5;{u32&r=t1;r=(r+0xd)&0xffffff;}int t2=X[atx(t1)];y1=t2;}
if(fz==0){SPILL;S.call(r3,0);return;}
L2509:;{int t1=Y[0x8];b=(i64)(t1)<<32;}
{{u64 q=((i64)428<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{x0=65536;}
{int t1=Y[0x9];a=(i64)(t1)<<32;}
{int t1=sx(b>>32);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r0=(t1)&0xffffff;}
{int t1=sx(b>>32);Y[0x8]=t1;}
{int t1=Y[0xa];b=(i64)(t1)<<32;}
{{u64 q=((i64)24<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{int t1=lim(a);Y[0x9]=t1;}
{int t1=sx(b>>32);Y[0xa]=t1;}
{int t1=sx(b>>32);r5=(t1)&0xffffff;}
{bool c=(sx(a>>32)>>20&1)==0;if(c)goto L24df;}
{int t1=Y[0x4];x0=t1;}
{int t1=x0;X[0x24]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_248a(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r2=r2;S.r3=r3;S.r5=r5;S.m2=m2;S.m3=m3;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r2=S.r2;r3=S.r3;r5=S.r5;m2=S.m2;m3=S.m3;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_24a1(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r2=S.r2;u32 r3=S.r3;u32 r5=S.r5;u32 m2=S.m2;u32 m3=S.m3;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
goto L24a1;
Lae6:;{bool c=(X[0x6]>>12&1);if(c)goto Laf1;}
;
for(int q=2;q>0;q--){}
;
Laf1:;SPILL;return;
L2430:;{int t1=X[0x24];x1=t1;}
{int t1=X[0x744];a=((i64)x1<<32);b=(i64)(t1)<<32;}
{{u64 q=((i64)1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x0=11367;}
{{u32 s=(a>>32)&0xffffff;int n=21;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{{u32 s=(b>>32)&0xffffff;int n=16;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{int t1=sx(a>>32);{u64 q=((i64)x1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r2=(t1)&0xffffff;}
{int t1=sx(b>>32);X[0x24]=t1;}
{SPILL;f_29e3(S);FILL;}
{int v=X[0x759];fc=v>>0&1;}
if(!fc)goto L2461;
{int t1=X[atx(r2)];r2=(t1)&0xffffff;}
{bool c=(X[0x6]>>18&1);if(c)goto L24ba;}
{int t1=x1;X[0x24]=t1;}
{r0=(2358)&0xffffff;}
SPILL;S.call(r2,0);return;
L2461:;SPILL;return;
L248a:;SPILL;return;
L24a1:;{bool c=(x0>>16&1)==0;if(c)goto L248a;}
{b=a;}
{a=(i64)(4194304)<<32;}
{x0=-5242880;}
{int t1=sx(b>>32);X[0x26]=t1;}
{int t1=sx(a>>32);X[0x25]=t1;}
{int t1=x0;X[0x24]=t1;}
goto L2430;
L24ba:;{r0=(2358)&0xffffff;}
{x0=-1048576;}
{int t1=X[0x24];a=0;fz=fe=0;fv=0;b=(i64)(t1)<<32;}
{int t1=X[0x25];{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;x0=t1;}
if((fz<0)==fv){SPILL;S.call(r2,0);return;}
{r5=(59446)&0xffffff;}
{int t1=X[0x26];x1=t1;}
{int t1=lim(b);Y[0x4]=t1;}
{int t1=sx(r0);Y[0x8]=t1;}
{int t1=x0;Y[0x5]=t1;}
{int t1=x1;Y[0x6]=t1;}
{int t1=lim(a);Y[0x9]=t1;}
{int t1=sx(r2);Y[0x7]=t1;}
{int t1=sx(r5);Y[0xa]=t1;}
{int t1=sx(r2);a=((i64)x0<<32);b=(i64)(t1)<<32;}
{bool c=(X[0x27]>>6&1)==0;if(c)goto L24df;}
{{u64 q=((i64)3218<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if(fz!=0)goto L24df;
{int t1=X[0x744];b=(i64)(t1)<<32;}
{x0=-4194304;}
{{u64 q=((i64)1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
if(fz<0)goto L24d9;
{{u32 s=(b>>32)&0xffffff;int n=16;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{int t1=X[0x24];{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x0=t1;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if(fz!=0)goto L24df;
L24d9:;{{u32 s=(a>>32)&0xffffff;int n=16;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;}
{int t1=sx(a>>32);X[0x742]=t1;}
{int v=X[0x27];fc=v>>23&1;X[0x27]=sx(v&~0x800000);}
{SPILL;f_25d9(S);FILL;}
goto Lae6;
L24df:;{u32 t1=r5;{u32&r=t1;r=(r+0x7)&0xffffff;}int t2=X[atx(t1)];y0=t2;}
{a=((i64)y0<<32);b=(i64)(11482)<<32;}
{int t1=Y[0x4];x0=t1;}
{fv=__builtin_add_overflow(b,((i64)x0*8<<9),&b);fz=fe=b;}
{int t1=sx(b>>32);r3=(t1)&0xffffff;}
{u32 t1=r5;{u32&r=t1;r=(r+0xc)&0xffffff;}int t2=X[atx(t1)];y1=t2;}
{bool c=(y1>>6&1);if(c)goto L2509;}
{bool c=(X[0x6]>>3&1)==0;if(c)goto L24f2;}
{bool c=(y1>>2&1)==0;if(c)goto L2509;}
{int t1=X[0x744];b=(i64)(t1)<<32;}
{fz=fe=b;fv=0;}
if(fz!=0)goto L24f9;
{b=0;fz=fe=0;fv=0;a=(i64)(0)<<32;}
goto L2504;
L24f2:;{bool c=(X[0x6]>>4&1);if(c)goto L24f7;}
{bool c=(y1>>0&1)==0;if(c)goto L2509;}
goto L24f9;
L24f7:;{bool c=(y1>>1&1)==0;if(c)goto L2509;}
L24f9:;{{u64 q=((i64)2<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
if(fz>=0)goto L2503;
{int t1=X[0x744];b=(i64)(t1)<<32;}
{{u64 q=((i64)1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{int v=sx(a>>32);fc=v>>0&1;}
{int t1=X[atx(r3)];r3=(t1)&0xffffff;}
if(fz==0){a=b;}
{int t1=Y[0x7];fz=fe=a;fv=0;r2=(t1)&0xffffff;}
if(fz<0){SPILL;S.call(r3,0);return;}
L2503:;{b=(i64)(983040)<<32;}
L2504:;{int t1=X[atx(r3)];set1(b,(int)(b>>32)&(x0));fz=sx(b>>32);fv=0;r3=(t1)&0xffffff;}
{{u32 s=(a>>32)&0xffffff;int n=16;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;}
{int t1=Y[0x7];{u64 q=a;fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;r2=(t1)&0xffffff;}
{u32 t1=r5;{u32&r=t1;r=(r+0xd)&0xffffff;}int t2=X[atx(t1)];y1=t2;}
if(fz==0){SPILL;S.call(r3,0);return;}
L2509:;{int t1=Y[0x8];b=(i64)(t1)<<32;}
{{u64 q=((i64)428<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{x0=65536;}
{int t1=Y[0x9];a=(i64)(t1)<<32;}
{int t1=sx(b>>32);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r0=(t1)&0xffffff;}
{int t1=sx(b>>32);Y[0x8]=t1;}
{int t1=Y[0xa];b=(i64)(t1)<<32;}
{{u64 q=((i64)24<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{int t1=lim(a);Y[0x9]=t1;}
{int t1=sx(b>>32);Y[0xa]=t1;}
{int t1=sx(b>>32);r5=(t1)&0xffffff;}
{bool c=(sx(a>>32)>>20&1)==0;if(c)goto L24df;}
{int t1=Y[0x4];x0=t1;}
{int t1=x0;X[0x24]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r2=r2;S.r3=r3;S.r5=r5;S.m2=m2;S.m3=m3;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r2=S.r2;r3=S.r3;r5=S.r5;m2=S.m2;m3=S.m3;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_24a4(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r2=S.r2;u32 r3=S.r3;u32 r5=S.r5;u32 m2=S.m2;u32 m3=S.m3;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
goto L24a4;
Lae6:;{bool c=(X[0x6]>>12&1);if(c)goto Laf1;}
;
for(int q=2;q>0;q--){}
;
Laf1:;SPILL;return;
L2430:;{int t1=X[0x24];x1=t1;}
{int t1=X[0x744];a=((i64)x1<<32);b=(i64)(t1)<<32;}
{{u64 q=((i64)1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x0=11367;}
{{u32 s=(a>>32)&0xffffff;int n=21;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{{u32 s=(b>>32)&0xffffff;int n=16;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{int t1=sx(a>>32);{u64 q=((i64)x1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r2=(t1)&0xffffff;}
{int t1=sx(b>>32);X[0x24]=t1;}
{SPILL;f_29e3(S);FILL;}
{int v=X[0x759];fc=v>>0&1;}
if(!fc)goto L2461;
{int t1=X[atx(r2)];r2=(t1)&0xffffff;}
{bool c=(X[0x6]>>18&1);if(c)goto L24ba;}
{int t1=x1;X[0x24]=t1;}
{r0=(2358)&0xffffff;}
SPILL;S.call(r2,0);return;
L2461:;SPILL;return;
L24a4:;{a=(i64)(4194304)<<32;}
{x0=-5242880;}
{int t1=sx(b>>32);X[0x26]=t1;}
{int t1=sx(a>>32);X[0x25]=t1;}
{int t1=x0;X[0x24]=t1;}
goto L2430;
L24ba:;{r0=(2358)&0xffffff;}
{x0=-1048576;}
{int t1=X[0x24];a=0;fz=fe=0;fv=0;b=(i64)(t1)<<32;}
{int t1=X[0x25];{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;x0=t1;}
if((fz<0)==fv){SPILL;S.call(r2,0);return;}
{r5=(59446)&0xffffff;}
{int t1=X[0x26];x1=t1;}
{int t1=lim(b);Y[0x4]=t1;}
{int t1=sx(r0);Y[0x8]=t1;}
{int t1=x0;Y[0x5]=t1;}
{int t1=x1;Y[0x6]=t1;}
{int t1=lim(a);Y[0x9]=t1;}
{int t1=sx(r2);Y[0x7]=t1;}
{int t1=sx(r5);Y[0xa]=t1;}
{int t1=sx(r2);a=((i64)x0<<32);b=(i64)(t1)<<32;}
{bool c=(X[0x27]>>6&1)==0;if(c)goto L24df;}
{{u64 q=((i64)3218<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if(fz!=0)goto L24df;
{int t1=X[0x744];b=(i64)(t1)<<32;}
{x0=-4194304;}
{{u64 q=((i64)1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
if(fz<0)goto L24d9;
{{u32 s=(b>>32)&0xffffff;int n=16;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{int t1=X[0x24];{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x0=t1;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if(fz!=0)goto L24df;
L24d9:;{{u32 s=(a>>32)&0xffffff;int n=16;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;}
{int t1=sx(a>>32);X[0x742]=t1;}
{int v=X[0x27];fc=v>>23&1;X[0x27]=sx(v&~0x800000);}
{SPILL;f_25d9(S);FILL;}
goto Lae6;
L24df:;{u32 t1=r5;{u32&r=t1;r=(r+0x7)&0xffffff;}int t2=X[atx(t1)];y0=t2;}
{a=((i64)y0<<32);b=(i64)(11482)<<32;}
{int t1=Y[0x4];x0=t1;}
{fv=__builtin_add_overflow(b,((i64)x0*8<<9),&b);fz=fe=b;}
{int t1=sx(b>>32);r3=(t1)&0xffffff;}
{u32 t1=r5;{u32&r=t1;r=(r+0xc)&0xffffff;}int t2=X[atx(t1)];y1=t2;}
{bool c=(y1>>6&1);if(c)goto L2509;}
{bool c=(X[0x6]>>3&1)==0;if(c)goto L24f2;}
{bool c=(y1>>2&1)==0;if(c)goto L2509;}
{int t1=X[0x744];b=(i64)(t1)<<32;}
{fz=fe=b;fv=0;}
if(fz!=0)goto L24f9;
{b=0;fz=fe=0;fv=0;a=(i64)(0)<<32;}
goto L2504;
L24f2:;{bool c=(X[0x6]>>4&1);if(c)goto L24f7;}
{bool c=(y1>>0&1)==0;if(c)goto L2509;}
goto L24f9;
L24f7:;{bool c=(y1>>1&1)==0;if(c)goto L2509;}
L24f9:;{{u64 q=((i64)2<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
if(fz>=0)goto L2503;
{int t1=X[0x744];b=(i64)(t1)<<32;}
{{u64 q=((i64)1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{int v=sx(a>>32);fc=v>>0&1;}
{int t1=X[atx(r3)];r3=(t1)&0xffffff;}
if(fz==0){a=b;}
{int t1=Y[0x7];fz=fe=a;fv=0;r2=(t1)&0xffffff;}
if(fz<0){SPILL;S.call(r3,0);return;}
L2503:;{b=(i64)(983040)<<32;}
L2504:;{int t1=X[atx(r3)];set1(b,(int)(b>>32)&(x0));fz=sx(b>>32);fv=0;r3=(t1)&0xffffff;}
{{u32 s=(a>>32)&0xffffff;int n=16;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;}
{int t1=Y[0x7];{u64 q=a;fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;r2=(t1)&0xffffff;}
{u32 t1=r5;{u32&r=t1;r=(r+0xd)&0xffffff;}int t2=X[atx(t1)];y1=t2;}
if(fz==0){SPILL;S.call(r3,0);return;}
L2509:;{int t1=Y[0x8];b=(i64)(t1)<<32;}
{{u64 q=((i64)428<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{x0=65536;}
{int t1=Y[0x9];a=(i64)(t1)<<32;}
{int t1=sx(b>>32);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r0=(t1)&0xffffff;}
{int t1=sx(b>>32);Y[0x8]=t1;}
{int t1=Y[0xa];b=(i64)(t1)<<32;}
{{u64 q=((i64)24<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{int t1=lim(a);Y[0x9]=t1;}
{int t1=sx(b>>32);Y[0xa]=t1;}
{int t1=sx(b>>32);r5=(t1)&0xffffff;}
{bool c=(sx(a>>32)>>20&1)==0;if(c)goto L24df;}
{int t1=Y[0x4];x0=t1;}
{int t1=x0;X[0x24]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r5=r5;S.n1=n1;S.m1=m1;S.m2=m2;S.m3=m3;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r5=S.r5;n1=S.n1;m1=S.m1;m2=S.m2;m3=S.m3;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_24aa(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r5=S.r5;u32 n1=S.n1;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
goto L24aa;
Lae6:;{bool c=(X[0x6]>>12&1);if(c)goto Laf1;}
;
for(int q=2;q>0;q--){}
;
Laf1:;SPILL;return;
L2430:;{int t1=X[0x24];x1=t1;}
{int t1=X[0x744];a=((i64)x1<<32);b=(i64)(t1)<<32;}
{{u64 q=((i64)1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x0=11367;}
{{u32 s=(a>>32)&0xffffff;int n=21;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{{u32 s=(b>>32)&0xffffff;int n=16;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{int t1=sx(a>>32);{u64 q=((i64)x1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r2=(t1)&0xffffff;}
{int t1=sx(b>>32);X[0x24]=t1;}
{SPILL;f_29e3(S);FILL;}
{int v=X[0x759];fc=v>>0&1;}
if(!fc)goto L2461;
{int t1=X[atx(r2)];r2=(t1)&0xffffff;}
{bool c=(X[0x6]>>18&1);if(c)goto L24ba;}
{int t1=x1;X[0x24]=t1;}
{r0=(2358)&0xffffff;}
SPILL;S.call(r2,0);return;
L2461:;SPILL;return;
L248a:;SPILL;return;
L24a5:;{x0=-5242880;}
{int t1=sx(b>>32);X[0x26]=t1;}
{int t1=sx(a>>32);X[0x25]=t1;}
{int t1=x0;X[0x24]=t1;}
goto L2430;
L24aa:;{b=a;r1=(1868)&0xffffff;}
{bool c=(x0>>16&1)==0;if(c)goto L248a;}
goto L24b1;
L24b1:;{u32 t1=r1;{u32&r=t1;r=(r+n1)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{{u32 s=(a>>32)&0xffffff;int n=16;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;}
goto L24a5;
L24ba:;{r0=(2358)&0xffffff;}
{x0=-1048576;}
{int t1=X[0x24];a=0;fz=fe=0;fv=0;b=(i64)(t1)<<32;}
{int t1=X[0x25];{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;x0=t1;}
if((fz<0)==fv){SPILL;S.call(r2,0);return;}
{r5=(59446)&0xffffff;}
{int t1=X[0x26];x1=t1;}
{int t1=lim(b);Y[0x4]=t1;}
{int t1=sx(r0);Y[0x8]=t1;}
{int t1=x0;Y[0x5]=t1;}
{int t1=x1;Y[0x6]=t1;}
{int t1=lim(a);Y[0x9]=t1;}
{int t1=sx(r2);Y[0x7]=t1;}
{int t1=sx(r5);Y[0xa]=t1;}
{int t1=sx(r2);a=((i64)x0<<32);b=(i64)(t1)<<32;}
{bool c=(X[0x27]>>6&1)==0;if(c)goto L24df;}
{{u64 q=((i64)3218<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if(fz!=0)goto L24df;
{int t1=X[0x744];b=(i64)(t1)<<32;}
{x0=-4194304;}
{{u64 q=((i64)1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
if(fz<0)goto L24d9;
{{u32 s=(b>>32)&0xffffff;int n=16;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{int t1=X[0x24];{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x0=t1;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if(fz!=0)goto L24df;
L24d9:;{{u32 s=(a>>32)&0xffffff;int n=16;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;}
{int t1=sx(a>>32);X[0x742]=t1;}
{int v=X[0x27];fc=v>>23&1;X[0x27]=sx(v&~0x800000);}
{SPILL;f_25d9(S);FILL;}
goto Lae6;
L24df:;{u32 t1=r5;{u32&r=t1;r=(r+0x7)&0xffffff;}int t2=X[atx(t1)];y0=t2;}
{a=((i64)y0<<32);b=(i64)(11482)<<32;}
{int t1=Y[0x4];x0=t1;}
{fv=__builtin_add_overflow(b,((i64)x0*8<<9),&b);fz=fe=b;}
{int t1=sx(b>>32);r3=(t1)&0xffffff;}
{u32 t1=r5;{u32&r=t1;r=(r+0xc)&0xffffff;}int t2=X[atx(t1)];y1=t2;}
{bool c=(y1>>6&1);if(c)goto L2509;}
{bool c=(X[0x6]>>3&1)==0;if(c)goto L24f2;}
{bool c=(y1>>2&1)==0;if(c)goto L2509;}
{int t1=X[0x744];b=(i64)(t1)<<32;}
{fz=fe=b;fv=0;}
if(fz!=0)goto L24f9;
{b=0;fz=fe=0;fv=0;a=(i64)(0)<<32;}
goto L2504;
L24f2:;{bool c=(X[0x6]>>4&1);if(c)goto L24f7;}
{bool c=(y1>>0&1)==0;if(c)goto L2509;}
goto L24f9;
L24f7:;{bool c=(y1>>1&1)==0;if(c)goto L2509;}
L24f9:;{{u64 q=((i64)2<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
if(fz>=0)goto L2503;
{int t1=X[0x744];b=(i64)(t1)<<32;}
{{u64 q=((i64)1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{int v=sx(a>>32);fc=v>>0&1;}
{int t1=X[atx(r3)];r3=(t1)&0xffffff;}
if(fz==0){a=b;}
{int t1=Y[0x7];fz=fe=a;fv=0;r2=(t1)&0xffffff;}
if(fz<0){SPILL;S.call(r3,0);return;}
L2503:;{b=(i64)(983040)<<32;}
L2504:;{int t1=X[atx(r3)];set1(b,(int)(b>>32)&(x0));fz=sx(b>>32);fv=0;r3=(t1)&0xffffff;}
{{u32 s=(a>>32)&0xffffff;int n=16;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;}
{int t1=Y[0x7];{u64 q=a;fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;r2=(t1)&0xffffff;}
{u32 t1=r5;{u32&r=t1;r=(r+0xd)&0xffffff;}int t2=X[atx(t1)];y1=t2;}
if(fz==0){SPILL;S.call(r3,0);return;}
L2509:;{int t1=Y[0x8];b=(i64)(t1)<<32;}
{{u64 q=((i64)428<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{x0=65536;}
{int t1=Y[0x9];a=(i64)(t1)<<32;}
{int t1=sx(b>>32);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r0=(t1)&0xffffff;}
{int t1=sx(b>>32);Y[0x8]=t1;}
{int t1=Y[0xa];b=(i64)(t1)<<32;}
{{u64 q=((i64)24<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{int t1=lim(a);Y[0x9]=t1;}
{int t1=sx(b>>32);Y[0xa]=t1;}
{int t1=sx(b>>32);r5=(t1)&0xffffff;}
{bool c=(sx(a>>32)>>20&1)==0;if(c)goto L24df;}
{int t1=Y[0x4];x0=t1;}
{int t1=x0;X[0x24]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r5=r5;S.n1=n1;S.m1=m1;S.m2=m2;S.m3=m3;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r5=S.r5;n1=S.n1;m1=S.m1;m2=S.m2;m3=S.m3;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_24af(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r5=S.r5;u32 n1=S.n1;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
goto L24af;
Lae6:;{bool c=(X[0x6]>>12&1);if(c)goto Laf1;}
;
for(int q=2;q>0;q--){}
;
Laf1:;SPILL;return;
L2430:;{int t1=X[0x24];x1=t1;}
{int t1=X[0x744];a=((i64)x1<<32);b=(i64)(t1)<<32;}
{{u64 q=((i64)1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x0=11367;}
{{u32 s=(a>>32)&0xffffff;int n=21;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{{u32 s=(b>>32)&0xffffff;int n=16;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{int t1=sx(a>>32);{u64 q=((i64)x1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r2=(t1)&0xffffff;}
{int t1=sx(b>>32);X[0x24]=t1;}
{SPILL;f_29e3(S);FILL;}
{int v=X[0x759];fc=v>>0&1;}
if(!fc)goto L2461;
{int t1=X[atx(r2)];r2=(t1)&0xffffff;}
{bool c=(X[0x6]>>18&1);if(c)goto L24ba;}
{int t1=x1;X[0x24]=t1;}
{r0=(2358)&0xffffff;}
SPILL;S.call(r2,0);return;
L2461:;SPILL;return;
L24a5:;{x0=-5242880;}
{int t1=sx(b>>32);X[0x26]=t1;}
{int t1=sx(a>>32);X[0x25]=t1;}
{int t1=x0;X[0x24]=t1;}
goto L2430;
L24af:;{r1=(1872)&0xffffff;}
{u32 t1=r1;{u32&r=t1;r=(r+n1)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{{u32 s=(a>>32)&0xffffff;int n=16;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;}
goto L24a5;
L24ba:;{r0=(2358)&0xffffff;}
{x0=-1048576;}
{int t1=X[0x24];a=0;fz=fe=0;fv=0;b=(i64)(t1)<<32;}
{int t1=X[0x25];{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;x0=t1;}
if((fz<0)==fv){SPILL;S.call(r2,0);return;}
{r5=(59446)&0xffffff;}
{int t1=X[0x26];x1=t1;}
{int t1=lim(b);Y[0x4]=t1;}
{int t1=sx(r0);Y[0x8]=t1;}
{int t1=x0;Y[0x5]=t1;}
{int t1=x1;Y[0x6]=t1;}
{int t1=lim(a);Y[0x9]=t1;}
{int t1=sx(r2);Y[0x7]=t1;}
{int t1=sx(r5);Y[0xa]=t1;}
{int t1=sx(r2);a=((i64)x0<<32);b=(i64)(t1)<<32;}
{bool c=(X[0x27]>>6&1)==0;if(c)goto L24df;}
{{u64 q=((i64)3218<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if(fz!=0)goto L24df;
{int t1=X[0x744];b=(i64)(t1)<<32;}
{x0=-4194304;}
{{u64 q=((i64)1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
if(fz<0)goto L24d9;
{{u32 s=(b>>32)&0xffffff;int n=16;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{int t1=X[0x24];{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x0=t1;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if(fz!=0)goto L24df;
L24d9:;{{u32 s=(a>>32)&0xffffff;int n=16;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;}
{int t1=sx(a>>32);X[0x742]=t1;}
{int v=X[0x27];fc=v>>23&1;X[0x27]=sx(v&~0x800000);}
{SPILL;f_25d9(S);FILL;}
goto Lae6;
L24df:;{u32 t1=r5;{u32&r=t1;r=(r+0x7)&0xffffff;}int t2=X[atx(t1)];y0=t2;}
{a=((i64)y0<<32);b=(i64)(11482)<<32;}
{int t1=Y[0x4];x0=t1;}
{fv=__builtin_add_overflow(b,((i64)x0*8<<9),&b);fz=fe=b;}
{int t1=sx(b>>32);r3=(t1)&0xffffff;}
{u32 t1=r5;{u32&r=t1;r=(r+0xc)&0xffffff;}int t2=X[atx(t1)];y1=t2;}
{bool c=(y1>>6&1);if(c)goto L2509;}
{bool c=(X[0x6]>>3&1)==0;if(c)goto L24f2;}
{bool c=(y1>>2&1)==0;if(c)goto L2509;}
{int t1=X[0x744];b=(i64)(t1)<<32;}
{fz=fe=b;fv=0;}
if(fz!=0)goto L24f9;
{b=0;fz=fe=0;fv=0;a=(i64)(0)<<32;}
goto L2504;
L24f2:;{bool c=(X[0x6]>>4&1);if(c)goto L24f7;}
{bool c=(y1>>0&1)==0;if(c)goto L2509;}
goto L24f9;
L24f7:;{bool c=(y1>>1&1)==0;if(c)goto L2509;}
L24f9:;{{u64 q=((i64)2<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
if(fz>=0)goto L2503;
{int t1=X[0x744];b=(i64)(t1)<<32;}
{{u64 q=((i64)1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{int v=sx(a>>32);fc=v>>0&1;}
{int t1=X[atx(r3)];r3=(t1)&0xffffff;}
if(fz==0){a=b;}
{int t1=Y[0x7];fz=fe=a;fv=0;r2=(t1)&0xffffff;}
if(fz<0){SPILL;S.call(r3,0);return;}
L2503:;{b=(i64)(983040)<<32;}
L2504:;{int t1=X[atx(r3)];set1(b,(int)(b>>32)&(x0));fz=sx(b>>32);fv=0;r3=(t1)&0xffffff;}
{{u32 s=(a>>32)&0xffffff;int n=16;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;}
{int t1=Y[0x7];{u64 q=a;fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;r2=(t1)&0xffffff;}
{u32 t1=r5;{u32&r=t1;r=(r+0xd)&0xffffff;}int t2=X[atx(t1)];y1=t2;}
if(fz==0){SPILL;S.call(r3,0);return;}
L2509:;{int t1=Y[0x8];b=(i64)(t1)<<32;}
{{u64 q=((i64)428<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{x0=65536;}
{int t1=Y[0x9];a=(i64)(t1)<<32;}
{int t1=sx(b>>32);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r0=(t1)&0xffffff;}
{int t1=sx(b>>32);Y[0x8]=t1;}
{int t1=Y[0xa];b=(i64)(t1)<<32;}
{{u64 q=((i64)24<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{int t1=lim(a);Y[0x9]=t1;}
{int t1=sx(b>>32);Y[0xa]=t1;}
{int t1=sx(b>>32);r5=(t1)&0xffffff;}
{bool c=(sx(a>>32)>>20&1)==0;if(c)goto L24df;}
{int t1=Y[0x4];x0=t1;}
{int t1=x0;X[0x24]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.r2=r2;S.m2=m2;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;r2=S.r2;m2=S.m2;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_24b4(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;u32 r2=S.r2;u32 m2=S.m2;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
goto L24b4;
L93c:;{int t1=X[0x757];a=(i64)(t1)<<32;}
{{u32 s=(a>>32)&0xffffff;int n=16;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;}
{int t1=sx(a>>32);x0=t1;}
{int v=X[0x19];fc=v>>12&1;X[0x19]=sx(v|0x1000);}
{a=((i64)x0*x0<<9);fv=0;fz=fe=a;b=(i64)(23)<<32;}
{bool c=(X[0x6]>>18&1)==0;if(c)goto Ld80;}
{int t1=X[0x757];b=0;fz=fe=0;fv=0;x0=t1;}
{int t1=X[0xe827];x1=t1;}
{a=((i64)x1*x0<<9);fv=0;fz=fe=a;set1(b,23);}
{{i64 s=a;int n=32;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{int t1=lim(a);x0=t1;}
{a=((i64)x0*x0<<9);fv=0;fz=fe=a;}
goto Ld80;
Ld80:;{bool c=(X[0x6]>>7&1)==0;if(c)goto Ld87;}
{int t1=X[0x15];x1=t1;}
{int t1=X[0x15];{u64 q=((i64)x1<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;r2=(t1)&0xffffff;}
if(fz==0)goto Ld88;
{int t1=X[0x16];x1=t1;}
{int t1=x1;X[tox(r2)]=t1;}
Ld87:;{int t1=sx(b>>32);X[0x15]=t1;}
Ld88:;{int t1=lim(a);X[0x16]=t1;}
{int v=X[0x6];fc=v>>7&1;X[0x6]=sx(v|0x80);}
SPILL;return;
L24b4:;{fz=fe=b;fv=0;b=(i64)(23)<<32;}
if(fz==0)goto L93c;
{a=0;fz=fe=0;fv=0;}
goto Ld80;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r2=r2;S.r3=r3;S.r5=r5;S.m2=m2;S.m3=m3;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r2=S.r2;r3=S.r3;r5=S.r5;m2=S.m2;m3=S.m3;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_24ba(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r2=S.r2;u32 r3=S.r3;u32 r5=S.r5;u32 m2=S.m2;u32 m3=S.m3;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
goto L24ba;
Lae6:;{bool c=(X[0x6]>>12&1);if(c)goto Laf1;}
;
for(int q=2;q>0;q--){}
;
Laf1:;SPILL;return;
L24ba:;{r0=(2358)&0xffffff;}
{x0=-1048576;}
{int t1=X[0x24];a=0;fz=fe=0;fv=0;b=(i64)(t1)<<32;}
{int t1=X[0x25];{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;x0=t1;}
if((fz<0)==fv){SPILL;S.call(r2,0);return;}
{r5=(59446)&0xffffff;}
{int t1=X[0x26];x1=t1;}
{int t1=lim(b);Y[0x4]=t1;}
{int t1=sx(r0);Y[0x8]=t1;}
{int t1=x0;Y[0x5]=t1;}
{int t1=x1;Y[0x6]=t1;}
{int t1=lim(a);Y[0x9]=t1;}
{int t1=sx(r2);Y[0x7]=t1;}
{int t1=sx(r5);Y[0xa]=t1;}
{int t1=sx(r2);a=((i64)x0<<32);b=(i64)(t1)<<32;}
{bool c=(X[0x27]>>6&1)==0;if(c)goto L24df;}
{{u64 q=((i64)3218<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if(fz!=0)goto L24df;
{int t1=X[0x744];b=(i64)(t1)<<32;}
{x0=-4194304;}
{{u64 q=((i64)1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
if(fz<0)goto L24d9;
{{u32 s=(b>>32)&0xffffff;int n=16;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{int t1=X[0x24];{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x0=t1;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if(fz!=0)goto L24df;
L24d9:;{{u32 s=(a>>32)&0xffffff;int n=16;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;}
{int t1=sx(a>>32);X[0x742]=t1;}
{int v=X[0x27];fc=v>>23&1;X[0x27]=sx(v&~0x800000);}
{SPILL;f_25d9(S);FILL;}
goto Lae6;
L24df:;{u32 t1=r5;{u32&r=t1;r=(r+0x7)&0xffffff;}int t2=X[atx(t1)];y0=t2;}
{a=((i64)y0<<32);b=(i64)(11482)<<32;}
{int t1=Y[0x4];x0=t1;}
{fv=__builtin_add_overflow(b,((i64)x0*8<<9),&b);fz=fe=b;}
{int t1=sx(b>>32);r3=(t1)&0xffffff;}
{u32 t1=r5;{u32&r=t1;r=(r+0xc)&0xffffff;}int t2=X[atx(t1)];y1=t2;}
{bool c=(y1>>6&1);if(c)goto L2509;}
{bool c=(X[0x6]>>3&1)==0;if(c)goto L24f2;}
{bool c=(y1>>2&1)==0;if(c)goto L2509;}
{int t1=X[0x744];b=(i64)(t1)<<32;}
{fz=fe=b;fv=0;}
if(fz!=0)goto L24f9;
{b=0;fz=fe=0;fv=0;a=(i64)(0)<<32;}
goto L2504;
L24f2:;{bool c=(X[0x6]>>4&1);if(c)goto L24f7;}
{bool c=(y1>>0&1)==0;if(c)goto L2509;}
goto L24f9;
L24f7:;{bool c=(y1>>1&1)==0;if(c)goto L2509;}
L24f9:;{{u64 q=((i64)2<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
if(fz>=0)goto L2503;
{int t1=X[0x744];b=(i64)(t1)<<32;}
{{u64 q=((i64)1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{int v=sx(a>>32);fc=v>>0&1;}
{int t1=X[atx(r3)];r3=(t1)&0xffffff;}
if(fz==0){a=b;}
{int t1=Y[0x7];fz=fe=a;fv=0;r2=(t1)&0xffffff;}
if(fz<0){SPILL;S.call(r3,0);return;}
L2503:;{b=(i64)(983040)<<32;}
L2504:;{int t1=X[atx(r3)];set1(b,(int)(b>>32)&(x0));fz=sx(b>>32);fv=0;r3=(t1)&0xffffff;}
{{u32 s=(a>>32)&0xffffff;int n=16;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;}
{int t1=Y[0x7];{u64 q=a;fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;r2=(t1)&0xffffff;}
{u32 t1=r5;{u32&r=t1;r=(r+0xd)&0xffffff;}int t2=X[atx(t1)];y1=t2;}
if(fz==0){SPILL;S.call(r3,0);return;}
L2509:;{int t1=Y[0x8];b=(i64)(t1)<<32;}
{{u64 q=((i64)428<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{x0=65536;}
{int t1=Y[0x9];a=(i64)(t1)<<32;}
{int t1=sx(b>>32);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r0=(t1)&0xffffff;}
{int t1=sx(b>>32);Y[0x8]=t1;}
{int t1=Y[0xa];b=(i64)(t1)<<32;}
{{u64 q=((i64)24<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{int t1=lim(a);Y[0x9]=t1;}
{int t1=sx(b>>32);Y[0xa]=t1;}
{int t1=sx(b>>32);r5=(t1)&0xffffff;}
{bool c=(sx(a>>32)>>20&1)==0;if(c)goto L24df;}
{int t1=Y[0x4];x0=t1;}
{int t1=x0;X[0x24]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.y0=y0;S.y1=y1;S.r0=r0;S.r2=r2;S.r3=r3;S.r5=r5;S.m3=m3;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;y0=S.y0;y1=S.y1;r0=S.r0;r2=S.r2;r3=S.r3;r5=S.r5;m3=S.m3;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_24fa(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r2=S.r2;u32 r3=S.r3;u32 r5=S.r5;u32 m3=S.m3;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
goto L24fa;
L24df:;{u32 t1=r5;{u32&r=t1;r=(r+0x7)&0xffffff;}int t2=X[atx(t1)];y0=t2;}
{a=((i64)y0<<32);b=(i64)(11482)<<32;}
{int t1=Y[0x4];x0=t1;}
{fv=__builtin_add_overflow(b,((i64)x0*8<<9),&b);fz=fe=b;}
{int t1=sx(b>>32);r3=(t1)&0xffffff;}
{u32 t1=r5;{u32&r=t1;r=(r+0xc)&0xffffff;}int t2=X[atx(t1)];y1=t2;}
{bool c=(y1>>6&1);if(c)goto L2509;}
{bool c=(X[0x6]>>3&1)==0;if(c)goto L24f2;}
{bool c=(y1>>2&1)==0;if(c)goto L2509;}
{int t1=X[0x744];b=(i64)(t1)<<32;}
{fz=fe=b;fv=0;}
if(fz!=0)goto L24f9;
{b=0;fz=fe=0;fv=0;a=(i64)(0)<<32;}
goto L2504;
L24f2:;{bool c=(X[0x6]>>4&1);if(c)goto L24f7;}
{bool c=(y1>>0&1)==0;if(c)goto L2509;}
goto L24f9;
L24f7:;{bool c=(y1>>1&1)==0;if(c)goto L2509;}
L24f9:;{{u64 q=((i64)2<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
L24fa:;if(fz>=0)goto L2503;
{int t1=X[0x744];b=(i64)(t1)<<32;}
{{u64 q=((i64)1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{int v=sx(a>>32);fc=v>>0&1;}
{int t1=X[atx(r3)];r3=(t1)&0xffffff;}
if(fz==0){a=b;}
{int t1=Y[0x7];fz=fe=a;fv=0;r2=(t1)&0xffffff;}
if(fz<0){SPILL;S.call(r3,0);return;}
L2503:;{b=(i64)(983040)<<32;}
L2504:;{int t1=X[atx(r3)];set1(b,(int)(b>>32)&(x0));fz=sx(b>>32);fv=0;r3=(t1)&0xffffff;}
{{u32 s=(a>>32)&0xffffff;int n=16;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;}
{int t1=Y[0x7];{u64 q=a;fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;r2=(t1)&0xffffff;}
{u32 t1=r5;{u32&r=t1;r=(r+0xd)&0xffffff;}int t2=X[atx(t1)];y1=t2;}
if(fz==0){SPILL;S.call(r3,0);return;}
L2509:;{int t1=Y[0x8];b=(i64)(t1)<<32;}
{{u64 q=((i64)428<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{x0=65536;}
{int t1=Y[0x9];a=(i64)(t1)<<32;}
{int t1=sx(b>>32);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r0=(t1)&0xffffff;}
{int t1=sx(b>>32);Y[0x8]=t1;}
{int t1=Y[0xa];b=(i64)(t1)<<32;}
{{u64 q=((i64)24<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{int t1=lim(a);Y[0x9]=t1;}
{int t1=sx(b>>32);Y[0xa]=t1;}
{int t1=sx(b>>32);r5=(t1)&0xffffff;}
{bool c=(sx(a>>32)>>20&1)==0;if(c)goto L24df;}
{int t1=Y[0x4];x0=t1;}
{int t1=x0;X[0x24]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.y0=y0;S.y1=y1;S.r0=r0;S.r2=r2;S.r3=r3;S.r5=r5;S.m3=m3;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;y0=S.y0;y1=S.y1;r0=S.r0;r2=S.r2;r3=S.r3;r5=S.r5;m3=S.m3;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2509(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r2=S.r2;u32 r3=S.r3;u32 r5=S.r5;u32 m3=S.m3;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
goto L2509;
L24df:;{u32 t1=r5;{u32&r=t1;r=(r+0x7)&0xffffff;}int t2=X[atx(t1)];y0=t2;}
{a=((i64)y0<<32);b=(i64)(11482)<<32;}
{int t1=Y[0x4];x0=t1;}
{fv=__builtin_add_overflow(b,((i64)x0*8<<9),&b);fz=fe=b;}
{int t1=sx(b>>32);r3=(t1)&0xffffff;}
{u32 t1=r5;{u32&r=t1;r=(r+0xc)&0xffffff;}int t2=X[atx(t1)];y1=t2;}
{bool c=(y1>>6&1);if(c)goto L2509;}
{bool c=(X[0x6]>>3&1)==0;if(c)goto L24f2;}
{bool c=(y1>>2&1)==0;if(c)goto L2509;}
{int t1=X[0x744];b=(i64)(t1)<<32;}
{fz=fe=b;fv=0;}
if(fz!=0)goto L24f9;
{b=0;fz=fe=0;fv=0;a=(i64)(0)<<32;}
goto L2504;
L24f2:;{bool c=(X[0x6]>>4&1);if(c)goto L24f7;}
{bool c=(y1>>0&1)==0;if(c)goto L2509;}
goto L24f9;
L24f7:;{bool c=(y1>>1&1)==0;if(c)goto L2509;}
L24f9:;{{u64 q=((i64)2<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
if(fz>=0)goto L2503;
{int t1=X[0x744];b=(i64)(t1)<<32;}
{{u64 q=((i64)1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{int v=sx(a>>32);fc=v>>0&1;}
{int t1=X[atx(r3)];r3=(t1)&0xffffff;}
if(fz==0){a=b;}
{int t1=Y[0x7];fz=fe=a;fv=0;r2=(t1)&0xffffff;}
if(fz<0){SPILL;S.call(r3,0);return;}
L2503:;{b=(i64)(983040)<<32;}
L2504:;{int t1=X[atx(r3)];set1(b,(int)(b>>32)&(x0));fz=sx(b>>32);fv=0;r3=(t1)&0xffffff;}
{{u32 s=(a>>32)&0xffffff;int n=16;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;}
{int t1=Y[0x7];{u64 q=a;fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;r2=(t1)&0xffffff;}
{u32 t1=r5;{u32&r=t1;r=(r+0xd)&0xffffff;}int t2=X[atx(t1)];y1=t2;}
if(fz==0){SPILL;S.call(r3,0);return;}
L2509:;{int t1=Y[0x8];b=(i64)(t1)<<32;}
{{u64 q=((i64)428<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{x0=65536;}
{int t1=Y[0x9];a=(i64)(t1)<<32;}
{int t1=sx(b>>32);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r0=(t1)&0xffffff;}
{int t1=sx(b>>32);Y[0x8]=t1;}
{int t1=Y[0xa];b=(i64)(t1)<<32;}
{{u64 q=((i64)24<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{int t1=lim(a);Y[0x9]=t1;}
{int t1=sx(b>>32);Y[0xa]=t1;}
{int t1=sx(b>>32);r5=(t1)&0xffffff;}
{bool c=(sx(a>>32)>>20&1)==0;if(c)goto L24df;}
{int t1=Y[0x4];x0=t1;}
{int t1=x0;X[0x24]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.y0=y0;S.y1=y1;S.r0=r0;S.r2=r2;S.r3=r3;S.r5=r5;S.m3=m3;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;y0=S.y0;y1=S.y1;r0=S.r0;r2=S.r2;r3=S.r3;r5=S.r5;m3=S.m3;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2513(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r2=S.r2;u32 r3=S.r3;u32 r5=S.r5;u32 m3=S.m3;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
goto L2513;
L24df:;{u32 t1=r5;{u32&r=t1;r=(r+0x7)&0xffffff;}int t2=X[atx(t1)];y0=t2;}
{a=((i64)y0<<32);b=(i64)(11482)<<32;}
{int t1=Y[0x4];x0=t1;}
{fv=__builtin_add_overflow(b,((i64)x0*8<<9),&b);fz=fe=b;}
{int t1=sx(b>>32);r3=(t1)&0xffffff;}
{u32 t1=r5;{u32&r=t1;r=(r+0xc)&0xffffff;}int t2=X[atx(t1)];y1=t2;}
{bool c=(y1>>6&1);if(c)goto L2509;}
{bool c=(X[0x6]>>3&1)==0;if(c)goto L24f2;}
{bool c=(y1>>2&1)==0;if(c)goto L2509;}
{int t1=X[0x744];b=(i64)(t1)<<32;}
{fz=fe=b;fv=0;}
if(fz!=0)goto L24f9;
{b=0;fz=fe=0;fv=0;a=(i64)(0)<<32;}
goto L2504;
L24f2:;{bool c=(X[0x6]>>4&1);if(c)goto L24f7;}
{bool c=(y1>>0&1)==0;if(c)goto L2509;}
goto L24f9;
L24f7:;{bool c=(y1>>1&1)==0;if(c)goto L2509;}
L24f9:;{{u64 q=((i64)2<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
if(fz>=0)goto L2503;
{int t1=X[0x744];b=(i64)(t1)<<32;}
{{u64 q=((i64)1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{int v=sx(a>>32);fc=v>>0&1;}
{int t1=X[atx(r3)];r3=(t1)&0xffffff;}
if(fz==0){a=b;}
{int t1=Y[0x7];fz=fe=a;fv=0;r2=(t1)&0xffffff;}
if(fz<0){SPILL;S.call(r3,0);return;}
L2503:;{b=(i64)(983040)<<32;}
L2504:;{int t1=X[atx(r3)];set1(b,(int)(b>>32)&(x0));fz=sx(b>>32);fv=0;r3=(t1)&0xffffff;}
{{u32 s=(a>>32)&0xffffff;int n=16;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;}
{int t1=Y[0x7];{u64 q=a;fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;r2=(t1)&0xffffff;}
{u32 t1=r5;{u32&r=t1;r=(r+0xd)&0xffffff;}int t2=X[atx(t1)];y1=t2;}
if(fz==0){SPILL;S.call(r3,0);return;}
L2509:;{int t1=Y[0x8];b=(i64)(t1)<<32;}
{{u64 q=((i64)428<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{x0=65536;}
{int t1=Y[0x9];a=(i64)(t1)<<32;}
{int t1=sx(b>>32);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r0=(t1)&0xffffff;}
{int t1=sx(b>>32);Y[0x8]=t1;}
{int t1=Y[0xa];b=(i64)(t1)<<32;}
{{u64 q=((i64)24<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{int t1=lim(a);Y[0x9]=t1;}
L2513:;{int t1=sx(b>>32);Y[0xa]=t1;}
{int t1=sx(b>>32);r5=(t1)&0xffffff;}
{bool c=(sx(a>>32)>>20&1)==0;if(c)goto L24df;}
{int t1=Y[0x4];x0=t1;}
{int t1=x0;X[0x24]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r2=r2;S.r3=r3;S.r5=r5;S.m2=m2;S.m3=m3;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r2=S.r2;r3=S.r3;r5=S.r5;m2=S.m2;m3=S.m3;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_251a(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r2=S.r2;u32 r3=S.r3;u32 r5=S.r5;u32 m2=S.m2;u32 m3=S.m3;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
goto L251a;
L24df:;{u32 t1=r5;{u32&r=t1;r=(r+0x7)&0xffffff;}int t2=X[atx(t1)];y0=t2;}
{a=((i64)y0<<32);b=(i64)(11482)<<32;}
{int t1=Y[0x4];x0=t1;}
{fv=__builtin_add_overflow(b,((i64)x0*8<<9),&b);fz=fe=b;}
{int t1=sx(b>>32);r3=(t1)&0xffffff;}
{u32 t1=r5;{u32&r=t1;r=(r+0xc)&0xffffff;}int t2=X[atx(t1)];y1=t2;}
{bool c=(y1>>6&1);if(c)goto L2509;}
{bool c=(X[0x6]>>3&1)==0;if(c)goto L24f2;}
{bool c=(y1>>2&1)==0;if(c)goto L2509;}
{int t1=X[0x744];b=(i64)(t1)<<32;}
{fz=fe=b;fv=0;}
if(fz!=0)goto L24f9;
{b=0;fz=fe=0;fv=0;a=(i64)(0)<<32;}
goto L2504;
L24f2:;{bool c=(X[0x6]>>4&1);if(c)goto L24f7;}
{bool c=(y1>>0&1)==0;if(c)goto L2509;}
goto L24f9;
L24f7:;{bool c=(y1>>1&1)==0;if(c)goto L2509;}
L24f9:;{{u64 q=((i64)2<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
if(fz>=0)goto L2503;
{int t1=X[0x744];b=(i64)(t1)<<32;}
{{u64 q=((i64)1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{int v=sx(a>>32);fc=v>>0&1;}
{int t1=X[atx(r3)];r3=(t1)&0xffffff;}
if(fz==0){a=b;}
{int t1=Y[0x7];fz=fe=a;fv=0;r2=(t1)&0xffffff;}
if(fz<0){SPILL;S.call(r3,0);return;}
L2503:;{b=(i64)(983040)<<32;}
L2504:;{int t1=X[atx(r3)];set1(b,(int)(b>>32)&(x0));fz=sx(b>>32);fv=0;r3=(t1)&0xffffff;}
{{u32 s=(a>>32)&0xffffff;int n=16;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;}
{int t1=Y[0x7];{u64 q=a;fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;r2=(t1)&0xffffff;}
{u32 t1=r5;{u32&r=t1;r=(r+0xd)&0xffffff;}int t2=X[atx(t1)];y1=t2;}
if(fz==0){SPILL;S.call(r3,0);return;}
L2509:;{int t1=Y[0x8];b=(i64)(t1)<<32;}
{{u64 q=((i64)428<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{x0=65536;}
{int t1=Y[0x9];a=(i64)(t1)<<32;}
{int t1=sx(b>>32);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r0=(t1)&0xffffff;}
{int t1=sx(b>>32);Y[0x8]=t1;}
{int t1=Y[0xa];b=(i64)(t1)<<32;}
{{u64 q=((i64)24<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{int t1=lim(a);Y[0x9]=t1;}
{int t1=sx(b>>32);Y[0xa]=t1;}
{int t1=sx(b>>32);r5=(t1)&0xffffff;}
{bool c=(sx(a>>32)>>20&1)==0;if(c)goto L24df;}
{int t1=Y[0x4];x0=t1;}
{int t1=x0;X[0x24]=t1;}
SPILL;return;
L251a:;{int t1=Y[0x5];a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;x1=4194304;}
if(fz==0)goto L252a;
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x1=65536;}
if(fz==0)goto L2524;
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0)goto L2551;
{bool c=(y1>>1&1);if(c)goto L2551;}
goto L2509;
L2524:;{bool c=(y1>>3&1);if(c)goto L2551;}
goto L2509;
L252a:;{bool c=(y1>>5&1)==0;if(c)goto L2509;}
goto L2551;
L2551:;{int t1=Y[0x5];b=(i64)(t1)<<32;}
{x0=-1048576;}
{int t1=Y[0x4];a=(i64)(t1)<<32;}
{int t1=Y[0x9];set1(a,(int)(a>>32)&(x0));fz=sx(a>>32);fv=0;x0=t1;}
{int t1=sx(b>>32);set1(a,(int)(a>>32)|(x0));fz=sx(a>>32);fv=0;X[0x25]=t1;}
{int t1=Y[0x6];b=a;x0=t1;}
{int t1=sx(a>>32);a=((i64)x0<<32);X[0x24]=t1;}
{int t1=x0;fz=fe=a;fv=0;X[0x26]=t1;}
{SPILL;S.call(r2,0);FILL;}
goto L2509;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.y0=y0;S.y1=y1;S.r0=r0;S.r2=r2;S.r3=r3;S.r5=r5;S.m2=m2;S.m3=m3;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;y0=S.y0;y1=S.y1;r0=S.r0;r2=S.r2;r3=S.r3;r5=S.r5;m2=S.m2;m3=S.m3;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2527(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r2=S.r2;u32 r3=S.r3;u32 r5=S.r5;u32 m2=S.m2;u32 m3=S.m3;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
goto L2527;
L24df:;{u32 t1=r5;{u32&r=t1;r=(r+0x7)&0xffffff;}int t2=X[atx(t1)];y0=t2;}
{a=((i64)y0<<32);b=(i64)(11482)<<32;}
{int t1=Y[0x4];x0=t1;}
{fv=__builtin_add_overflow(b,((i64)x0*8<<9),&b);fz=fe=b;}
{int t1=sx(b>>32);r3=(t1)&0xffffff;}
{u32 t1=r5;{u32&r=t1;r=(r+0xc)&0xffffff;}int t2=X[atx(t1)];y1=t2;}
{bool c=(y1>>6&1);if(c)goto L2509;}
{bool c=(X[0x6]>>3&1)==0;if(c)goto L24f2;}
{bool c=(y1>>2&1)==0;if(c)goto L2509;}
{int t1=X[0x744];b=(i64)(t1)<<32;}
{fz=fe=b;fv=0;}
if(fz!=0)goto L24f9;
{b=0;fz=fe=0;fv=0;a=(i64)(0)<<32;}
goto L2504;
L24f2:;{bool c=(X[0x6]>>4&1);if(c)goto L24f7;}
{bool c=(y1>>0&1)==0;if(c)goto L2509;}
goto L24f9;
L24f7:;{bool c=(y1>>1&1)==0;if(c)goto L2509;}
L24f9:;{{u64 q=((i64)2<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
if(fz>=0)goto L2503;
{int t1=X[0x744];b=(i64)(t1)<<32;}
{{u64 q=((i64)1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{int v=sx(a>>32);fc=v>>0&1;}
{int t1=X[atx(r3)];r3=(t1)&0xffffff;}
if(fz==0){a=b;}
{int t1=Y[0x7];fz=fe=a;fv=0;r2=(t1)&0xffffff;}
if(fz<0){SPILL;S.call(r3,0);return;}
L2503:;{b=(i64)(983040)<<32;}
L2504:;{int t1=X[atx(r3)];set1(b,(int)(b>>32)&(x0));fz=sx(b>>32);fv=0;r3=(t1)&0xffffff;}
{{u32 s=(a>>32)&0xffffff;int n=16;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;}
{int t1=Y[0x7];{u64 q=a;fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;r2=(t1)&0xffffff;}
{u32 t1=r5;{u32&r=t1;r=(r+0xd)&0xffffff;}int t2=X[atx(t1)];y1=t2;}
if(fz==0){SPILL;S.call(r3,0);return;}
L2509:;{int t1=Y[0x8];b=(i64)(t1)<<32;}
{{u64 q=((i64)428<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{x0=65536;}
{int t1=Y[0x9];a=(i64)(t1)<<32;}
{int t1=sx(b>>32);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r0=(t1)&0xffffff;}
{int t1=sx(b>>32);Y[0x8]=t1;}
{int t1=Y[0xa];b=(i64)(t1)<<32;}
{{u64 q=((i64)24<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{int t1=lim(a);Y[0x9]=t1;}
{int t1=sx(b>>32);Y[0xa]=t1;}
{int t1=sx(b>>32);r5=(t1)&0xffffff;}
{bool c=(sx(a>>32)>>20&1)==0;if(c)goto L24df;}
{int t1=Y[0x4];x0=t1;}
{int t1=x0;X[0x24]=t1;}
SPILL;return;
L2527:;{bool c=(y1>>2&1);if(c)goto L2551;}
goto L2509;
L2551:;{int t1=Y[0x5];b=(i64)(t1)<<32;}
{x0=-1048576;}
{int t1=Y[0x4];a=(i64)(t1)<<32;}
{int t1=Y[0x9];set1(a,(int)(a>>32)&(x0));fz=sx(a>>32);fv=0;x0=t1;}
{int t1=sx(b>>32);set1(a,(int)(a>>32)|(x0));fz=sx(a>>32);fv=0;X[0x25]=t1;}
{int t1=Y[0x6];b=a;x0=t1;}
{int t1=sx(a>>32);a=((i64)x0<<32);X[0x24]=t1;}
{int t1=x0;fz=fe=a;fv=0;X[0x26]=t1;}
{SPILL;S.call(r2,0);FILL;}
goto L2509;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.y0=y0;S.y1=y1;S.r0=r0;S.r2=r2;S.r3=r3;S.r5=r5;S.m0=m0;S.m2=m2;S.m3=m3;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;y0=S.y0;y1=S.y1;r0=S.r0;r2=S.r2;r3=S.r3;r5=S.r5;m0=S.m0;m2=S.m2;m3=S.m3;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_252d(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r2=S.r2;u32 r3=S.r3;u32 r5=S.r5;u32 m0=S.m0;u32 m2=S.m2;u32 m3=S.m3;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
goto L252d;
L24df:;{u32 t1=r5;{u32&r=t1;r=(r+0x7)&0xffffff;}int t2=X[atx(t1)];y0=t2;}
{a=((i64)y0<<32);b=(i64)(11482)<<32;}
{int t1=Y[0x4];x0=t1;}
{fv=__builtin_add_overflow(b,((i64)x0*8<<9),&b);fz=fe=b;}
{int t1=sx(b>>32);r3=(t1)&0xffffff;}
{u32 t1=r5;{u32&r=t1;r=(r+0xc)&0xffffff;}int t2=X[atx(t1)];y1=t2;}
{bool c=(y1>>6&1);if(c)goto L2509;}
{bool c=(X[0x6]>>3&1)==0;if(c)goto L24f2;}
{bool c=(y1>>2&1)==0;if(c)goto L2509;}
{int t1=X[0x744];b=(i64)(t1)<<32;}
{fz=fe=b;fv=0;}
if(fz!=0)goto L24f9;
{b=0;fz=fe=0;fv=0;a=(i64)(0)<<32;}
goto L2504;
L24f2:;{bool c=(X[0x6]>>4&1);if(c)goto L24f7;}
{bool c=(y1>>0&1)==0;if(c)goto L2509;}
goto L24f9;
L24f7:;{bool c=(y1>>1&1)==0;if(c)goto L2509;}
L24f9:;{{u64 q=((i64)2<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
if(fz>=0)goto L2503;
{int t1=X[0x744];b=(i64)(t1)<<32;}
{{u64 q=((i64)1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{int v=sx(a>>32);fc=v>>0&1;}
{int t1=X[atx(r3)];r3=(t1)&0xffffff;}
if(fz==0){a=b;}
{int t1=Y[0x7];fz=fe=a;fv=0;r2=(t1)&0xffffff;}
if(fz<0){SPILL;S.call(r3,0);return;}
L2503:;{b=(i64)(983040)<<32;}
L2504:;{int t1=X[atx(r3)];set1(b,(int)(b>>32)&(x0));fz=sx(b>>32);fv=0;r3=(t1)&0xffffff;}
{{u32 s=(a>>32)&0xffffff;int n=16;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;}
{int t1=Y[0x7];{u64 q=a;fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;r2=(t1)&0xffffff;}
{u32 t1=r5;{u32&r=t1;r=(r+0xd)&0xffffff;}int t2=X[atx(t1)];y1=t2;}
if(fz==0){SPILL;S.call(r3,0);return;}
L2509:;{int t1=Y[0x8];b=(i64)(t1)<<32;}
{{u64 q=((i64)428<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{x0=65536;}
{int t1=Y[0x9];a=(i64)(t1)<<32;}
{int t1=sx(b>>32);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r0=(t1)&0xffffff;}
{int t1=sx(b>>32);Y[0x8]=t1;}
{int t1=Y[0xa];b=(i64)(t1)<<32;}
{{u64 q=((i64)24<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{int t1=lim(a);Y[0x9]=t1;}
{int t1=sx(b>>32);Y[0xa]=t1;}
{int t1=sx(b>>32);r5=(t1)&0xffffff;}
{bool c=(sx(a>>32)>>20&1)==0;if(c)goto L24df;}
{int t1=Y[0x4];x0=t1;}
{int t1=x0;X[0x24]=t1;}
SPILL;return;
L252d:;{bool c=(y1>>5&1)==0;if(c)goto L2509;}
{int t1=Y[0x5];b=(i64)(t1)<<32;}
{u32 t1=r0;{u32&r=t1;r=(r+0x183)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{int t1=sx(b>>32);Y[0x6]=t1;}
{{u32 s=(b>>32)&0xffffff;int n=16;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;}
{int t1=sx(b>>32);u32 t2=r5;{u32&r=t2;r=(r+0x1)&0xffffff;}X[tox(t2)]=t1;}
{int t1=sx(a>>32);X[tox(r5)]=t1;}
goto L2551;
L2551:;{int t1=Y[0x5];b=(i64)(t1)<<32;}
{x0=-1048576;}
{int t1=Y[0x4];a=(i64)(t1)<<32;}
{int t1=Y[0x9];set1(a,(int)(a>>32)&(x0));fz=sx(a>>32);fv=0;x0=t1;}
{int t1=sx(b>>32);set1(a,(int)(a>>32)|(x0));fz=sx(a>>32);fv=0;X[0x25]=t1;}
{int t1=Y[0x6];b=a;x0=t1;}
{int t1=sx(a>>32);a=((i64)x0<<32);X[0x24]=t1;}
{int t1=x0;fz=fe=a;fv=0;X[0x26]=t1;}
{SPILL;S.call(r2,0);FILL;}
goto L2509;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.y0=y0;S.y1=y1;S.r0=r0;S.r2=r2;S.r3=r3;S.r5=r5;S.m2=m2;S.m3=m3;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;y0=S.y0;y1=S.y1;r0=S.r0;r2=S.r2;r3=S.r3;r5=S.r5;m2=S.m2;m3=S.m3;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2537(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r2=S.r2;u32 r3=S.r3;u32 r5=S.r5;u32 m2=S.m2;u32 m3=S.m3;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
goto L2537;
L24df:;{u32 t1=r5;{u32&r=t1;r=(r+0x7)&0xffffff;}int t2=X[atx(t1)];y0=t2;}
{a=((i64)y0<<32);b=(i64)(11482)<<32;}
{int t1=Y[0x4];x0=t1;}
{fv=__builtin_add_overflow(b,((i64)x0*8<<9),&b);fz=fe=b;}
{int t1=sx(b>>32);r3=(t1)&0xffffff;}
{u32 t1=r5;{u32&r=t1;r=(r+0xc)&0xffffff;}int t2=X[atx(t1)];y1=t2;}
{bool c=(y1>>6&1);if(c)goto L2509;}
{bool c=(X[0x6]>>3&1)==0;if(c)goto L24f2;}
{bool c=(y1>>2&1)==0;if(c)goto L2509;}
{int t1=X[0x744];b=(i64)(t1)<<32;}
{fz=fe=b;fv=0;}
if(fz!=0)goto L24f9;
{b=0;fz=fe=0;fv=0;a=(i64)(0)<<32;}
goto L2504;
L24f2:;{bool c=(X[0x6]>>4&1);if(c)goto L24f7;}
{bool c=(y1>>0&1)==0;if(c)goto L2509;}
goto L24f9;
L24f7:;{bool c=(y1>>1&1)==0;if(c)goto L2509;}
L24f9:;{{u64 q=((i64)2<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
if(fz>=0)goto L2503;
{int t1=X[0x744];b=(i64)(t1)<<32;}
{{u64 q=((i64)1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{int v=sx(a>>32);fc=v>>0&1;}
{int t1=X[atx(r3)];r3=(t1)&0xffffff;}
if(fz==0){a=b;}
{int t1=Y[0x7];fz=fe=a;fv=0;r2=(t1)&0xffffff;}
if(fz<0){SPILL;S.call(r3,0);return;}
L2503:;{b=(i64)(983040)<<32;}
L2504:;{int t1=X[atx(r3)];set1(b,(int)(b>>32)&(x0));fz=sx(b>>32);fv=0;r3=(t1)&0xffffff;}
{{u32 s=(a>>32)&0xffffff;int n=16;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;}
{int t1=Y[0x7];{u64 q=a;fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;r2=(t1)&0xffffff;}
{u32 t1=r5;{u32&r=t1;r=(r+0xd)&0xffffff;}int t2=X[atx(t1)];y1=t2;}
if(fz==0){SPILL;S.call(r3,0);return;}
L2509:;{int t1=Y[0x8];b=(i64)(t1)<<32;}
{{u64 q=((i64)428<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{x0=65536;}
{int t1=Y[0x9];a=(i64)(t1)<<32;}
{int t1=sx(b>>32);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r0=(t1)&0xffffff;}
{int t1=sx(b>>32);Y[0x8]=t1;}
{int t1=Y[0xa];b=(i64)(t1)<<32;}
{{u64 q=((i64)24<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{int t1=lim(a);Y[0x9]=t1;}
{int t1=sx(b>>32);Y[0xa]=t1;}
{int t1=sx(b>>32);r5=(t1)&0xffffff;}
{bool c=(sx(a>>32)>>20&1)==0;if(c)goto L24df;}
{int t1=Y[0x4];x0=t1;}
{int t1=x0;X[0x24]=t1;}
SPILL;return;
L2537:;{int t1=Y[0x6];a=0;fz=fe=0;fv=0;b=(i64)(t1)<<32;}
{{u32 s=(b>>32)&0xffffff;int n=16;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;}
if(fz==0)goto L2540;
{u32 t1=r5;{u32&r=t1;r=(r+0xb)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz!=0&&(fz<0)==fv))goto L2509;
{u32 t1=r5;{u32&r=t1;r=(r+0xa)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz<0)!=fv)goto L2509;
L2540:;{int t1=Y[0x5];a=0;fz=fe=0;fv=0;b=(i64)(t1)<<32;}
{{u32 s=(b>>32)&0xffffff;int n=16;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;}
{u32 t1=r5;{u32&r=t1;r=(r+0x9)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz!=0&&(fz<0)==fv))goto L2509;
{u32 t1=r5;{u32&r=t1;r=(r+0x8)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz<0)!=fv)goto L2509;
{u32 t1=r5;{u32&r=t1;r=(r+0x5)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)64<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{{u64 q=a;b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{{i64 s=b;int n=16;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
if(!((fe>>55)!=(fe>>63)))goto L2552;
goto L2509;
L2552:;{x0=-1048576;}
{int t1=Y[0x4];a=(i64)(t1)<<32;}
{int t1=Y[0x9];set1(a,(int)(a>>32)&(x0));fz=sx(a>>32);fv=0;x0=t1;}
{int t1=sx(b>>32);set1(a,(int)(a>>32)|(x0));fz=sx(a>>32);fv=0;X[0x25]=t1;}
{int t1=Y[0x6];b=a;x0=t1;}
{int t1=sx(a>>32);a=((i64)x0<<32);X[0x24]=t1;}
{int t1=x0;fz=fe=a;fv=0;X[0x26]=t1;}
{SPILL;S.call(r2,0);FILL;}
goto L2509;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.y0=y0;S.y1=y1;S.r0=r0;S.r2=r2;S.r3=r3;S.r5=r5;S.m2=m2;S.m3=m3;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;y0=S.y0;y1=S.y1;r0=S.r0;r2=S.r2;r3=S.r3;r5=S.r5;m2=S.m2;m3=S.m3;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2540(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r2=S.r2;u32 r3=S.r3;u32 r5=S.r5;u32 m2=S.m2;u32 m3=S.m3;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
goto L2540;
L24df:;{u32 t1=r5;{u32&r=t1;r=(r+0x7)&0xffffff;}int t2=X[atx(t1)];y0=t2;}
{a=((i64)y0<<32);b=(i64)(11482)<<32;}
{int t1=Y[0x4];x0=t1;}
{fv=__builtin_add_overflow(b,((i64)x0*8<<9),&b);fz=fe=b;}
{int t1=sx(b>>32);r3=(t1)&0xffffff;}
{u32 t1=r5;{u32&r=t1;r=(r+0xc)&0xffffff;}int t2=X[atx(t1)];y1=t2;}
{bool c=(y1>>6&1);if(c)goto L2509;}
{bool c=(X[0x6]>>3&1)==0;if(c)goto L24f2;}
{bool c=(y1>>2&1)==0;if(c)goto L2509;}
{int t1=X[0x744];b=(i64)(t1)<<32;}
{fz=fe=b;fv=0;}
if(fz!=0)goto L24f9;
{b=0;fz=fe=0;fv=0;a=(i64)(0)<<32;}
goto L2504;
L24f2:;{bool c=(X[0x6]>>4&1);if(c)goto L24f7;}
{bool c=(y1>>0&1)==0;if(c)goto L2509;}
goto L24f9;
L24f7:;{bool c=(y1>>1&1)==0;if(c)goto L2509;}
L24f9:;{{u64 q=((i64)2<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
if(fz>=0)goto L2503;
{int t1=X[0x744];b=(i64)(t1)<<32;}
{{u64 q=((i64)1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{int v=sx(a>>32);fc=v>>0&1;}
{int t1=X[atx(r3)];r3=(t1)&0xffffff;}
if(fz==0){a=b;}
{int t1=Y[0x7];fz=fe=a;fv=0;r2=(t1)&0xffffff;}
if(fz<0){SPILL;S.call(r3,0);return;}
L2503:;{b=(i64)(983040)<<32;}
L2504:;{int t1=X[atx(r3)];set1(b,(int)(b>>32)&(x0));fz=sx(b>>32);fv=0;r3=(t1)&0xffffff;}
{{u32 s=(a>>32)&0xffffff;int n=16;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;}
{int t1=Y[0x7];{u64 q=a;fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;r2=(t1)&0xffffff;}
{u32 t1=r5;{u32&r=t1;r=(r+0xd)&0xffffff;}int t2=X[atx(t1)];y1=t2;}
if(fz==0){SPILL;S.call(r3,0);return;}
L2509:;{int t1=Y[0x8];b=(i64)(t1)<<32;}
{{u64 q=((i64)428<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{x0=65536;}
{int t1=Y[0x9];a=(i64)(t1)<<32;}
{int t1=sx(b>>32);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r0=(t1)&0xffffff;}
{int t1=sx(b>>32);Y[0x8]=t1;}
{int t1=Y[0xa];b=(i64)(t1)<<32;}
{{u64 q=((i64)24<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{int t1=lim(a);Y[0x9]=t1;}
{int t1=sx(b>>32);Y[0xa]=t1;}
{int t1=sx(b>>32);r5=(t1)&0xffffff;}
{bool c=(sx(a>>32)>>20&1)==0;if(c)goto L24df;}
{int t1=Y[0x4];x0=t1;}
{int t1=x0;X[0x24]=t1;}
SPILL;return;
L2540:;{int t1=Y[0x5];a=0;fz=fe=0;fv=0;b=(i64)(t1)<<32;}
{{u32 s=(b>>32)&0xffffff;int n=16;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;}
{u32 t1=r5;{u32&r=t1;r=(r+0x9)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz!=0&&(fz<0)==fv))goto L2509;
{u32 t1=r5;{u32&r=t1;r=(r+0x8)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz<0)!=fv)goto L2509;
{u32 t1=r5;{u32&r=t1;r=(r+0x5)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)64<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{{u64 q=a;b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{{i64 s=b;int n=16;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
if(!((fe>>55)!=(fe>>63)))goto L2552;
goto L2509;
L2552:;{x0=-1048576;}
{int t1=Y[0x4];a=(i64)(t1)<<32;}
{int t1=Y[0x9];set1(a,(int)(a>>32)&(x0));fz=sx(a>>32);fv=0;x0=t1;}
{int t1=sx(b>>32);set1(a,(int)(a>>32)|(x0));fz=sx(a>>32);fv=0;X[0x25]=t1;}
{int t1=Y[0x6];b=a;x0=t1;}
{int t1=sx(a>>32);a=((i64)x0<<32);X[0x24]=t1;}
{int t1=x0;fz=fe=a;fv=0;X[0x26]=t1;}
{SPILL;S.call(r2,0);FILL;}
goto L2509;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.y0=y0;S.y1=y1;S.r0=r0;S.r2=r2;S.r3=r3;S.r5=r5;S.m2=m2;S.m3=m3;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;y0=S.y0;y1=S.y1;r0=S.r0;r2=S.r2;r3=S.r3;r5=S.r5;m2=S.m2;m3=S.m3;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_254f(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r2=S.r2;u32 r3=S.r3;u32 r5=S.r5;u32 m2=S.m2;u32 m3=S.m3;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
goto L254f;
L24df:;{u32 t1=r5;{u32&r=t1;r=(r+0x7)&0xffffff;}int t2=X[atx(t1)];y0=t2;}
{a=((i64)y0<<32);b=(i64)(11482)<<32;}
{int t1=Y[0x4];x0=t1;}
{fv=__builtin_add_overflow(b,((i64)x0*8<<9),&b);fz=fe=b;}
{int t1=sx(b>>32);r3=(t1)&0xffffff;}
{u32 t1=r5;{u32&r=t1;r=(r+0xc)&0xffffff;}int t2=X[atx(t1)];y1=t2;}
{bool c=(y1>>6&1);if(c)goto L2509;}
{bool c=(X[0x6]>>3&1)==0;if(c)goto L24f2;}
{bool c=(y1>>2&1)==0;if(c)goto L2509;}
{int t1=X[0x744];b=(i64)(t1)<<32;}
{fz=fe=b;fv=0;}
if(fz!=0)goto L24f9;
{b=0;fz=fe=0;fv=0;a=(i64)(0)<<32;}
goto L2504;
L24f2:;{bool c=(X[0x6]>>4&1);if(c)goto L24f7;}
{bool c=(y1>>0&1)==0;if(c)goto L2509;}
goto L24f9;
L24f7:;{bool c=(y1>>1&1)==0;if(c)goto L2509;}
L24f9:;{{u64 q=((i64)2<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
if(fz>=0)goto L2503;
{int t1=X[0x744];b=(i64)(t1)<<32;}
{{u64 q=((i64)1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{int v=sx(a>>32);fc=v>>0&1;}
{int t1=X[atx(r3)];r3=(t1)&0xffffff;}
if(fz==0){a=b;}
{int t1=Y[0x7];fz=fe=a;fv=0;r2=(t1)&0xffffff;}
if(fz<0){SPILL;S.call(r3,0);return;}
L2503:;{b=(i64)(983040)<<32;}
L2504:;{int t1=X[atx(r3)];set1(b,(int)(b>>32)&(x0));fz=sx(b>>32);fv=0;r3=(t1)&0xffffff;}
{{u32 s=(a>>32)&0xffffff;int n=16;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;}
{int t1=Y[0x7];{u64 q=a;fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;r2=(t1)&0xffffff;}
{u32 t1=r5;{u32&r=t1;r=(r+0xd)&0xffffff;}int t2=X[atx(t1)];y1=t2;}
if(fz==0){SPILL;S.call(r3,0);return;}
L2509:;{int t1=Y[0x8];b=(i64)(t1)<<32;}
{{u64 q=((i64)428<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{x0=65536;}
{int t1=Y[0x9];a=(i64)(t1)<<32;}
{int t1=sx(b>>32);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r0=(t1)&0xffffff;}
{int t1=sx(b>>32);Y[0x8]=t1;}
{int t1=Y[0xa];b=(i64)(t1)<<32;}
{{u64 q=((i64)24<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{int t1=lim(a);Y[0x9]=t1;}
{int t1=sx(b>>32);Y[0xa]=t1;}
{int t1=sx(b>>32);r5=(t1)&0xffffff;}
{bool c=(sx(a>>32)>>20&1)==0;if(c)goto L24df;}
{int t1=Y[0x4];x0=t1;}
{int t1=x0;X[0x24]=t1;}
SPILL;return;
L254f:;{bool c=(y1>>0&1)==0;if(c)goto L2509;}
{int t1=Y[0x5];b=(i64)(t1)<<32;}
{x0=-1048576;}
{int t1=Y[0x4];a=(i64)(t1)<<32;}
{int t1=Y[0x9];set1(a,(int)(a>>32)&(x0));fz=sx(a>>32);fv=0;x0=t1;}
{int t1=sx(b>>32);set1(a,(int)(a>>32)|(x0));fz=sx(a>>32);fv=0;X[0x25]=t1;}
{int t1=Y[0x6];b=a;x0=t1;}
{int t1=sx(a>>32);a=((i64)x0<<32);X[0x24]=t1;}
{int t1=x0;fz=fe=a;fv=0;X[0x26]=t1;}
{SPILL;S.call(r2,0);FILL;}
goto L2509;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.n1=n1;S.n4=n4;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;n1=S.n1;n4=S.n4;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2564(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 n1=S.n1;u32 n4=S.n4;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc258b=0;int lc256d=0;
{r1=(10240)&0xffffff;}
{r0=(59414)&0xffffff;}
{r4=(59830)&0xffffff;}
{r3=(59862)&0xffffff;}
{r2=(2)&0xffffff;}
lc256d=416;if(!lc256d)goto L2584;
L256f:;{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+1)&0xffffff;a=(i64)(t2)<<32;}
{{i64 s=a;int n=8;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{int t1=(int)(a>>56);x0=t1;}
{{i64 s=a;int n=8;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{int t1=(int)(a>>56);y1=t1;}
{{i64 s=a;int n=8;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{int t1=sx(r4);b=(i64)(t1)<<32;}
{{u64 q=((i64)59870<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if(fz!=0)goto L257b;
{int t1=sx(r2);set2(a,t1);}
{r2=(r2+1)&0xffffff;}
L257b:;{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;b=(i64)(t2)<<32;}
{int t1=(int)(a>>56);{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;x0=t1;}
if((fz<0)!=fv){b=((i64)x0<<32);}
{int t1=sx(r4);{u64 q=((i64)y1<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;a=(i64)(t1)<<32;}
if((fz!=0&&(fz<0)==fv)){b=((i64)x0<<32);}
{{u64 q=((i64)59886<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)==fv){r4=r3;}
{int t1=sx(b>>32);u32 t2=r0;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;} E256d:if(--lc256d>0)goto L256f;
L2584:;{r1=(59446)&0xffffff;}
{n1=(21)&0xffffff;}
{r4=(2358)&0xffffff;}
{a=0;fz=fe=0;fv=0;n4=(428)&0xffffff;}
lc258b=16;if(!lc258b)goto L25a6;
L258d:;{u32 t1=r1;{u32&r=t1;r=(r+0x6)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{{u64 q=((i64)64<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{{i64 s=b;int n=9;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;a=(i64)(t2)<<32;}
{int t1=sx(b>>32);u32 t2=r4;{u32&r=t2;r=(r+0x1aa)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;b=(i64)(t2)<<32;}
{int t1=sx(a>>32);u32 t2=r4;{u32&r=t2;r=(r+0x183)&0xffffff;}X[tox(t2)]=t1;}
{{u32 s=(a>>32)&0xffffff;int n=7;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t2)<<32;}
{{u32 s=(b>>32)&0xffffff;int n=16;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{int t1=sx(a>>32);u32 t2=r4;{u32&r=t2;r=(r+0x182)&0xffffff;}X[tox(t2)]=t1;}
{int t1=sx(b>>32);x0=t1;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+n1)&0xffffff;b=((i64)x0*x0<<9);fv=0;fz=fe=b;a=(i64)(t2)<<32;}
{{u64 q=((i64)64<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{{i64 s=a;int n=17;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{int t1=sx(b>>32);u32 t2=r4;{u32&r=t2;r=(r+0x194)&0xffffff;}X[tox(t2)]=t1;}
{int t1=sx(a>>32);u32 t2=r4;{u32&r=t2;r=(r+0x1a9)&0xffffff;}X[tox(t2)]=t1;}
{r4=(r4+n4)&0xffffff;} E258b:if(--lc258b>0)goto L258d;
L25a6:;SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.r1=r1;S.r4=r4;S.n1=n1;S.n4=n4;S.m1=m1;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;r1=S.r1;r4=S.r4;n1=S.n1;n4=S.n4;m1=S.m1;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2592(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;u32 r1=S.r1;u32 r4=S.r4;u32 n1=S.n1;u32 n4=S.n4;u32 m1=S.m1;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{int t1=sx(b>>32);u32 t2=r4;{u32&r=t2;r=(r+0x1aa)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;b=(i64)(t2)<<32;}
{int t1=sx(a>>32);u32 t2=r4;{u32&r=t2;r=(r+0x183)&0xffffff;}X[tox(t2)]=t1;}
{{u32 s=(a>>32)&0xffffff;int n=7;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t2)<<32;}
{{u32 s=(b>>32)&0xffffff;int n=16;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{int t1=sx(a>>32);u32 t2=r4;{u32&r=t2;r=(r+0x182)&0xffffff;}X[tox(t2)]=t1;}
{int t1=sx(b>>32);x0=t1;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+n1)&0xffffff;b=((i64)x0*x0<<9);fv=0;fz=fe=b;a=(i64)(t2)<<32;}
{{u64 q=((i64)64<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{{i64 s=a;int n=17;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{int t1=sx(b>>32);u32 t2=r4;{u32&r=t2;r=(r+0x194)&0xffffff;}X[tox(t2)]=t1;}
{int t1=sx(a>>32);u32 t2=r4;{u32&r=t2;r=(r+0x1a9)&0xffffff;}X[tox(t2)]=t1;}
{r4=(r4+n4)&0xffffff;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.n0=n0;S.n1=n1;S.n7=n7;S.m0=m0;S.m1=m1;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;n0=S.n0;n1=S.n1;n7=S.n7;m0=S.m0;m1=S.m1;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_25d9(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 n0=S.n0;u32 n1=S.n1;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc1e90=0;
goto L25d9;
L1bf4:;{a=0;fz=fe=0;fv=0;r1=(6042)&0xffffff;}
{n1=(83)&0xffffff;}
{set1(a,2669);}
{x0=428;}
for(int q=16;q>0;q--){{int t1=sx(a>>32);u32 t2=r1;r1=(r1+n1)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}}
{a=(i64)(-7340032)<<32;}
{x0=65536;}
{r1=(6060)&0xffffff;}
for(int q=16;q>0;q--){{int t1=sx(a>>32);u32 t2=r1;r1=(r1+n1)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}}
goto L1e8c;
L1e8c:;{a=0;fz=fe=0;fv=0;r0=(5978)&0xffffff;}
{set1(a,~(int)(a>>32));fz=sx(a>>32);fv=0;n0=(83)&0xffffff;}
{n7=(0)&0xffffff;}
lc1e90=16;if(!lc1e90)goto L1e98;
L1e92:;{a=(i64)(8323072)<<32;}
{SPILL;f_1b12(S);FILL;}
{int t1=sx(n7);u32 t2=r0;{u32&r=t2;r=(r+0x41)&0xffffff;}Y[toy(t2)]=t1;}
{r0=(r0+n0)&0xffffff;a=0;fz=fe=0;fv=0;} E1e90:if(--lc1e90>0)goto L1e92;
L1e98:;{int t1=sx(a>>32);Y[0x1ce5]=t1;}
SPILL;return;
L25d9:;{int t1=X[0x742];a=(i64)(t1)<<32;}
{{u64 q=((i64)4096<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{b=0;fz=fe=0;fv=0;y0=6400;}
{int t1=sx(a>>32);y1=t1;}
{r0=(9712)&0xffffff;}
{int t1=lim(b);X[0x6d2]=t1;}
{int t1=lim(b);X[0x758]=t1;}
{SPILL;S.flash(0x210,0);FILL;}
goto L1bf4;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r3=r3;S.r4=r4;S.m0=m0;S.m1=m1;S.m4=m4;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r3=S.r3;r4=S.r4;m0=S.m0;m1=S.m1;m4=S.m4;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_25f0(State& S){
i64 a=S.a;i64 b=S.b;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r3=S.r3;u32 r4=S.r4;u32 m0=S.m0;u32 m1=S.m1;u32 m4=S.m4;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc2782=0;
{SPILL;f_2564(S);FILL;}
{int v=X[0x6];fc=v>>17&1;X[0x6]=sx(v|0x20000);}
{int t1=X[0xab8];a=(i64)(t1)<<32;}
{y0=2358;}
goto L274e;
L274e:;{int t1=y0;r3=(t1)&0xffffff;}
{r0=(10123)&0xffffff;}
{y0=6400;}
{int t1=X[0x2d90];b=(i64)(t1)<<32;}
{int t1=X[0x2f1b];fz=fe=b;fv=0;r1=(t1)&0xffffff;}
if(fz==0)goto L2771;
{bool c=(X[0x6]>>17&1);if(c)goto L2765;}
{m1=(63)&0xffffff;}
{int t1=sx(r3);u32 t2=r1;r1=modu(r1,sx(1),0x3f);X[tox(t2)]=t1;}
{int v=X[0x8];fc=v>>23&1;X[0x8]=sx(v&~0x800000);}
{{i64 s=a;int n=10;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{int t1=sx(r0);set1(a,t1);}
{{i64 s=a;int n=10;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{int t1=sx(a>>32);u32 t2=r1;r1=modu(r1,sx(1),0x3f);X[tox(t2)]=t1;}
{int t1=sx(m6);m1=(t1)&0xffffff;}
{int v=X[0x3a];fc=v>>0&1;X[0x3a]=sx(v|0x1);}
{int t1=sx(r1);X[0x2f1b]=t1;}
L2765:;SPILL;return;
L2771:;{{u64 q=((i64)1024<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{int t1=sx(a>>32);b=0;fz=fe=0;fv=0;X[0x2d92]=t1;}
{int t1=sx(r3);X[0x2d90]=t1;}
{int t1=sx(a>>32);y1=t1;}
{int t1=lim(b);X[0x3a]=t1;}
{SPILL;S.flash(0x210,0);FILL;}
{r0=(7717)&0xffffff;}
{int t1=sx(r3);r4=(t1)&0xffffff;}
{x1=127;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+1)&0xffffff;a=(i64)(t2)<<32;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+1)&0xffffff;set1(a,(int)(a>>32)&(x1));fz=sx(a>>32);fv=0;b=(i64)(t2)<<32;}
lc2782=191;if(!lc2782)goto L2786;
L2784:;{int t1=lim(a);u32 t2=r4;u32 t3=r0;int t4=Y[aty(t3)];r4=(r4+1)&0xffffff;r0=(r0+1)&0xffffff;set1(b,(int)(b>>32)&(x1));fz=sx(b>>32);fv=0;X[tox(t2)]=t1;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r4;u32 t3=r0;int t4=Y[aty(t3)];r4=(r4+1)&0xffffff;r0=(r0+1)&0xffffff;set1(a,(int)(a>>32)&(x1));fz=sx(a>>32);fv=0;X[tox(t2)]=t1;b=(i64)(t4)<<32;} E2782:if(--lc2782>0)goto L2784;
L2786:;{int t1=X[0x6];set1(a,(int)(a>>32)&(x1));fz=sx(a>>32);fv=0;b=(i64)(t1)<<32;}
{x1=-1048576;}
{int t1=sx(a>>32);u32 t2=r4;r4=(r4+1)&0xffffff;set1(b,(int)(b>>32)|(x1));fz=sx(b>>32);fv=0;X[tox(t2)]=t1;}
{int t1=sx(b>>32);X[0x6]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r3=r3;S.r4=r4;S.n0=n0;S.n1=n1;S.n7=n7;S.m0=m0;S.m1=m1;S.m4=m4;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r3=S.r3;r4=S.r4;n0=S.n0;n1=S.n1;n7=S.n7;m0=S.m0;m1=S.m1;m4=S.m4;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2616(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r3=S.r3;u32 r4=S.r4;u32 n0=S.n0;u32 n1=S.n1;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m4=S.m4;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc2656=0;int lc1e90=0;int lc2782=0;int lc25ed=0;
goto L2616;
L1853:;SPILL;S.flash(0x210,0);return;
L1bf4:;{a=0;fz=fe=0;fv=0;r1=(6042)&0xffffff;}
{n1=(83)&0xffffff;}
{set1(a,2669);}
{x0=428;}
for(int q=16;q>0;q--){{int t1=sx(a>>32);u32 t2=r1;r1=(r1+n1)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}}
{a=(i64)(-7340032)<<32;}
{x0=65536;}
{r1=(6060)&0xffffff;}
for(int q=16;q>0;q--){{int t1=sx(a>>32);u32 t2=r1;r1=(r1+n1)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}}
goto L1e8c;
L1e8c:;{a=0;fz=fe=0;fv=0;r0=(5978)&0xffffff;}
{set1(a,~(int)(a>>32));fz=sx(a>>32);fv=0;n0=(83)&0xffffff;}
{n7=(0)&0xffffff;}
lc1e90=16;if(!lc1e90)goto L1e98;
L1e92:;{a=(i64)(8323072)<<32;}
{SPILL;f_1b12(S);FILL;}
{int t1=sx(n7);u32 t2=r0;{u32&r=t2;r=(r+0x41)&0xffffff;}Y[toy(t2)]=t1;}
{r0=(r0+n0)&0xffffff;a=0;fz=fe=0;fv=0;} E1e90:if(--lc1e90>0)goto L1e92;
L1e98:;{int t1=sx(a>>32);Y[0x1ce5]=t1;}
SPILL;return;
L25a7:;{int v=X[0x6];fc=v>>15&1;X[0x6]=sx(v|0x8000);}
if(fc)goto L25d8;
{{u64 q=((i64)4096<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{int v=X[0x6];fc=v>>16&1;X[0x6]=sx(v|0x10000);}
{int t1=sx(a>>32);X[0x2d92]=t1;}
goto L2855;
L25d8:;SPILL;return;
L25d9:;{int t1=X[0x742];a=(i64)(t1)<<32;}
{{u64 q=((i64)4096<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{b=0;fz=fe=0;fv=0;y0=6400;}
{int t1=sx(a>>32);y1=t1;}
{r0=(9712)&0xffffff;}
{int t1=lim(b);X[0x6d2]=t1;}
{int t1=lim(b);X[0x758]=t1;}
{SPILL;S.flash(0x210,0);FILL;}
goto L1bf4;
L25ea:;{x0=-65536;}
{r0=(10240)&0xffffff;}
lc25ed=420;if(!lc25ed)goto L25f0;
L25ef:;{int t1=x0;u32 t2=r0;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;} E25ed:if(--lc25ed>0)goto L25ef;
L25f0:;{SPILL;f_2564(S);FILL;}
{int v=X[0x6];fc=v>>17&1;X[0x6]=sx(v|0x20000);}
{int t1=X[0xab8];a=(i64)(t1)<<32;}
{y0=2358;}
goto L274e;
L2616:;{b=((i64)x0<<32);x0=65536;}
{fz=fe=b;fv=0;}
if(fz==0)goto L25a7;
{{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;x0=131072;}
if(fz==0)goto L25ea;
{{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;x0=327680;}
if(fz==0)goto L265f;
{{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;x0=196608;}
if(fz==0)goto L25d9;
{{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;x0=262144;}
if(fz==0)goto L2628;
{{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;set1(b,16);}
if(fz!=0)goto L25d8;
{r1=(59414)&0xffffff;}
{x1=416;}
goto L2654;
L2628:;{r0=(9777)&0xffffff;}
L262a:;{{u64 q=((i64)4096<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{b=0;fz=fe=0;fv=0;y0=6400;}
{int t1=sx(a>>32);y1=t1;}
goto L1853;
L2654:;{a=0;fz=fe=0;fv=0;x0=0;}
{int t1=sx(r1);r0=(t1)&0xffffff;}
lc2656=416;if(!lc2656)goto L2659;
L2658:;{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t2;} E2656:if(--lc2656>0)goto L2658;
L2659:;{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x1=417;}
{set1(a,(int)(a>>32)&(127));fz=sx(a>>32);fv=0;}
{int t1=sx(a>>32);X[tox(r0)]=t1;}
goto L26dd;
L265f:;{r0=(9786)&0xffffff;}
goto L262a;
L26dd:;{int t1=sx(r1);b=0;fz=fe=0;fv=0;X[0x1a]=t1;}
{int v=X[0x6];fc=v>>12&1;X[0x6]=sx(v|0x1000);}
{int t1=lim(b);X[0x35]=t1;}
{int t1=x1;X[0x1b]=t1;}
SPILL;return;
L274e:;{int t1=y0;r3=(t1)&0xffffff;}
{r0=(10123)&0xffffff;}
{y0=6400;}
{int t1=X[0x2d90];b=(i64)(t1)<<32;}
{int t1=X[0x2f1b];fz=fe=b;fv=0;r1=(t1)&0xffffff;}
if(fz==0)goto L2771;
{bool c=(X[0x6]>>17&1);if(c)goto L2765;}
{m1=(63)&0xffffff;}
{int t1=sx(r3);u32 t2=r1;r1=modu(r1,sx(1),0x3f);X[tox(t2)]=t1;}
{int v=X[0x8];fc=v>>23&1;X[0x8]=sx(v&~0x800000);}
{{i64 s=a;int n=10;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{int t1=sx(r0);set1(a,t1);}
{{i64 s=a;int n=10;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{int t1=sx(a>>32);u32 t2=r1;r1=modu(r1,sx(1),0x3f);X[tox(t2)]=t1;}
{int t1=sx(m6);m1=(t1)&0xffffff;}
{int v=X[0x3a];fc=v>>0&1;X[0x3a]=sx(v|0x1);}
{int t1=sx(r1);X[0x2f1b]=t1;}
L2765:;SPILL;return;
L2771:;{{u64 q=((i64)1024<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{int t1=sx(a>>32);b=0;fz=fe=0;fv=0;X[0x2d92]=t1;}
{int t1=sx(r3);X[0x2d90]=t1;}
{int t1=sx(a>>32);y1=t1;}
{int t1=lim(b);X[0x3a]=t1;}
{SPILL;S.flash(0x210,0);FILL;}
{r0=(7717)&0xffffff;}
{int t1=sx(r3);r4=(t1)&0xffffff;}
{x1=127;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+1)&0xffffff;a=(i64)(t2)<<32;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+1)&0xffffff;set1(a,(int)(a>>32)&(x1));fz=sx(a>>32);fv=0;b=(i64)(t2)<<32;}
lc2782=191;if(!lc2782)goto L2786;
L2784:;{int t1=lim(a);u32 t2=r4;u32 t3=r0;int t4=Y[aty(t3)];r4=(r4+1)&0xffffff;r0=(r0+1)&0xffffff;set1(b,(int)(b>>32)&(x1));fz=sx(b>>32);fv=0;X[tox(t2)]=t1;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r4;u32 t3=r0;int t4=Y[aty(t3)];r4=(r4+1)&0xffffff;r0=(r0+1)&0xffffff;set1(a,(int)(a>>32)&(x1));fz=sx(a>>32);fv=0;X[tox(t2)]=t1;b=(i64)(t4)<<32;} E2782:if(--lc2782>0)goto L2784;
L2786:;{int t1=X[0x6];set1(a,(int)(a>>32)&(x1));fz=sx(a>>32);fv=0;b=(i64)(t1)<<32;}
{x1=-1048576;}
{int t1=sx(a>>32);u32 t2=r4;r4=(r4+1)&0xffffff;set1(b,(int)(b>>32)|(x1));fz=sx(b>>32);fv=0;X[tox(t2)]=t1;}
{int t1=sx(b>>32);X[0x6]=t1;}
SPILL;return;
L2855:;{int t1=X[0x6];a=(i64)(t1)<<32;}
{{u32 s=(a>>32)&0xffffff;int n=4;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;}
{{u32 s=(a>>32)&0xffffff;int n=4;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;}
{int v=sx(a>>32);fc=v>>9&1;set1(a,sx(v|0x200));}
{set1(b,664);}
{int t1=sx(a>>32);a=0;fz=fe=0;fv=0;X[0x6]=t1;}
{r4=(65536)&0xffffff;}
{int t1=lim(a);X[0x19]=t1;}
{int t1=X[0x2d92];a=(i64)(t1)<<32;}
{set1(a,(int)(a>>32)&(1048544));fz=sx(a>>32);fv=0;}
{int t1=sx(b>>32);X[0x6cc]=t1;}
{int t1=sx(a>>32);y1=t1;}
{int t1=y1;X[0x2d93]=t1;}
{y0=14592;}
{r0=(10350)&0xffffff;}
goto L1853;
}
#undef SPILL
#undef FILL
#define SPILL S.b=b;S.x1=x1;S.r0=r0;S.r1=r1;S.m1=m1;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL b=S.b;x1=S.x1;r0=S.r0;r1=S.r1;m1=S.m1;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2631(State& S){
i64 b=S.b;int x1=S.x1;u32 r0=S.r0;u32 r1=S.r1;u32 m1=S.m1;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{r1=(10240)&0xffffff;}
{r0=(59830)&0xffffff;}
{x1=16;}
{int v=X[atx(r1)];fc=v>>7&1;}
if(fc){r1=r0;}
goto L26dd;
L26dd:;{int t1=sx(r1);b=0;fz=fe=0;fv=0;X[0x1a]=t1;}
{int v=X[0x6];fc=v>>12&1;X[0x6]=sx(v|0x1000);}
{int t1=lim(b);X[0x35]=t1;}
{int t1=x1;X[0x1b]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.m0=m0;S.m2=m2;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;m0=S.m0;m2=S.m2;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_263a(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 m0=S.m0;u32 m2=S.m2;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc2643=0;int lc2656=0;
{int t1=X[0x2800];a=(i64)(t1)<<32;}
{bool c=(sx(a>>32)>>7&1)==0;if(c)goto L2652;}
{r4=(59830)&0xffffff;}
{r0=(10240)&0xffffff;}
{r2=(2)&0xffffff;}
lc2643=416;if(!lc2643)goto L2652;
L2645:;{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+1)&0xffffff;b=(i64)(t2)<<32;}
{r3=(59862)&0xffffff;}
{int t1=sx(r4);a=(i64)(t1)<<32;}
{{u64 q=((i64)59870<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0)goto L264e;
{int t1=sx(r2);b=(i64)(t1)<<32;}
{r2=(r2+1)&0xffffff;}
L264e:;{{u64 q=((i64)59886<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)==fv){r4=r3;}
{int t1=sx(b>>32);u32 t2=r0;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;} E2643:if(--lc2643>0)goto L2645;
L2652:;{r1=(10240)&0xffffff;}
{a=0;fz=fe=0;fv=0;x0=0;}
{int t1=sx(r1);r0=(t1)&0xffffff;}
lc2656=416;if(!lc2656)goto L2659;
L2658:;{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t2;} E2656:if(--lc2656>0)goto L2658;
L2659:;{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x1=417;}
{set1(a,(int)(a>>32)&(127));fz=sx(a>>32);fv=0;}
{int t1=sx(a>>32);X[tox(r0)]=t1;}
goto L26dd;
L26dd:;{int t1=sx(r1);b=0;fz=fe=0;fv=0;X[0x1a]=t1;}
{int v=X[0x6];fc=v>>12&1;X[0x6]=sx(v|0x1000);}
{int t1=lim(b);X[0x35]=t1;}
{int t1=x1;X[0x1b]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.r6=r6;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;r6=S.r6;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2693(State& S){
i64 a=S.a;int x0=S.x0;u32 r6=S.r6;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{int t1=X[atx(r6)];set1(a,(int)(a>>32)|(x0));fz=sx(a>>32);fv=0;x0=t1;}
{int t1=X[0x38];{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t1;}
{int t1=sx(a>>32);r6=(t1)&0xffffff;}
;
;
{int t1=X[atx(r6)];x0=t1;}
{int v=x0;fc=v>>7&1;x0=sx(v|0x80);}
{int t1=X[0x34];set1(a,t1);}
{a=(a&~((i64)0xffull<<32))|((i64)(x0&0xff)<<32);fc=0;fv=0;fz=fe=a;}
{int t1=X[0x37];r6=(t1)&0xffffff;}
{int t1=X[0x38];x0=t1;}
{int t1=sx(a>>32);}
{int t1=X[0x36];set1(a,t1);}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.r6=r6;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;r6=S.r6;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_26a5(State& S){
i64 a=S.a;int x0=S.x0;u32 r6=S.r6;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
goto L26a5;
L2695:;{int t1=sx(a>>32);r6=(t1)&0xffffff;}
;
;
{int t1=X[atx(r6)];x0=t1;}
{int v=x0;fc=v>>7&1;x0=sx(v|0x80);}
{int t1=X[0x34];set1(a,t1);}
{a=(a&~((i64)0xffull<<32))|((i64)(x0&0xff)<<32);fc=0;fv=0;fz=fe=a;}
{int t1=X[0x37];r6=(t1)&0xffffff;}
{int t1=X[0x38];x0=t1;}
{int t1=sx(a>>32);}
{int t1=X[0x36];set1(a,t1);}
SPILL;return;
L26a5:;{bool c=(sx(a>>32)>>5&1);if(c)goto L26c1;}
{set1(a,(int)(a>>32)&(15));fz=sx(a>>32);fv=0;}
{{u32 s=(a>>32)&0xffffff;int n=3;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;}
{int t1=sx(a>>32);X[0x34]=t1;}
{set1(a,127);}
{set1(a,(int)(a>>32)&(x0));fz=sx(a>>32);fv=0;}
{int v=sx(a>>32);fc=v>>6&1;set1(a,sx(v&~0x40));}
if(!fc)goto L26b1;
{{u64 q=((i64)59414<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
goto L2695;
L26b1:;{int t1=X[0x34];x0=t1;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=59446;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
goto L2695;
L26b8:;{int v=S.pread(0xffffbd);fc=v>>7&1;}
;
;
{int t1=X[0x37];r6=(t1)&0xffffff;}
{int t1=X[0x38];x0=t1;}
{int t1=X[0x36];set1(a,t1);}
SPILL;return;
L26c1:;{bool c=(sx(a>>32)>>4&1);if(c)goto L26c9;}
{int t1=x0;set1(a,t1);}
{set1(a,(int)(a>>32)&(127));fz=sx(a>>32);fv=0;}
{{u64 q=((i64)1824<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
goto L2695;
L26c9:;{int v=x0;fc=v>>23&1;x0=sx(v|0x800000);}
{int t1=x0;X[0x35]=t1;}
{int t1=X[0x38];x0=t1;}
goto L26b8;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.r6=r6;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;r6=S.r6;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_26b1(State& S){
i64 a=S.a;int x0=S.x0;u32 r6=S.r6;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
goto L26b1;
L2695:;{int t1=sx(a>>32);r6=(t1)&0xffffff;}
;
;
{int t1=X[atx(r6)];x0=t1;}
{int v=x0;fc=v>>7&1;x0=sx(v|0x80);}
{int t1=X[0x34];set1(a,t1);}
{a=(a&~((i64)0xffull<<32))|((i64)(x0&0xff)<<32);fc=0;fv=0;fz=fe=a;}
{int t1=X[0x37];r6=(t1)&0xffffff;}
{int t1=X[0x38];x0=t1;}
{int t1=sx(a>>32);}
{int t1=X[0x36];set1(a,t1);}
SPILL;return;
L26b1:;{int t1=X[0x34];x0=t1;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=59446;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
goto L2695;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.y0=y0;S.y1=y1;S.r0=r0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;y0=S.y0;y1=S.y1;r0=S.r0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_26cd(State& S){
i64 a=S.a;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
goto L26cd;
L1853:;SPILL;S.flash(0x210,0);return;
L26cd:;{int t1=X[0x35];a=(i64)(t1)<<32;}
{set1(a,(int)(a>>32)&(127));fz=sx(a>>32);fv=0;}
{{u64 q=((i64)896<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{y0=6400;}
{int t1=sx(a>>32);y1=t1;}
{r0=(9945)&0xffffff;}
goto L1853;
}
#undef SPILL
#undef FILL
#define SPILL S.b=b;S.x1=x1;S.r1=r1;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL b=S.b;x1=S.x1;r1=S.r1;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_26d9(State& S){
i64 b=S.b;int x1=S.x1;u32 r1=S.r1;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{x1=528;}
{r1=(10240)&0xffffff;}
{int t1=sx(r1);b=0;fz=fe=0;fv=0;X[0x1a]=t1;}
{int v=X[0x6];fc=v>>12&1;X[0x6]=sx(v|0x1000);}
{int t1=lim(b);X[0x35]=t1;}
{int t1=x1;X[0x1b]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.r1=r1;S.r2=r2;S.m1=m1;S.m2=m2;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;r1=S.r1;r2=S.r2;m1=S.m1;m2=S.m2;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_26e2(State& S){
i64 a=S.a;int x0=S.x0;u32 r1=S.r1;u32 r2=S.r2;u32 m1=S.m1;u32 m2=S.m2;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc26e9=0;
{int t1=X[0x1b];a=(i64)(t1)<<32;}
{int t1=X[0x1a];fz=fe=a;fv=0;r1=(t1)&0xffffff;}
if((fz==0||(fz<0)!=fv))goto L26f2;
{bool c=(X[0x6]>>0&1);if(c)goto L26f3;}
{r2=(61440)&0xffffff;}
lc26e9=16;if(!lc26e9)goto L26ed;
L26eb:;{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;x0=t2;}
{int t1=x0;u32 t2=r2;r2=(r2+1)&0xffffff;X[tox(t2)]=t1;} E26e9:if(--lc26e9>0)goto L26eb;
L26ed:;{{u64 q=((i64)16<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{int t1=lim(a);X[0x1b]=t1;}
{int t1=sx(r1);a=0;fz=fe=0;fv=0;X[0x1a]=t1;}
{set1(a,14);}
goto L270b;
L26f2:;{int v=X[0x6];fc=v>>12&1;X[0x6]=sx(v&~0x1000);}
L26f3:;SPILL;return;
L270b:;;
;
{int t1=sx(a>>32);}
{int v=S.pread(0xffff9e);fc=v>>9&1;}
{int v=S.pread(0xffff9d);fc=v>>9&1;}
for(int q=32;q>0;q--){}
{int v=S.pread(0xffff9d);fc=v>>9&1;}
{int v=S.pread(0xffff9e);fc=v>>9&1;}
{int v=X[0x6];fc=v>>0&1;X[0x6]=sx(v|0x1);}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.y1=y1;S.r0=r0;S.r4=r4;S.m0=m0;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;y1=S.y1;r0=S.r0;r4=S.r4;m0=S.m0;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2718(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int y1=S.y1;u32 r0=S.r0;u32 r4=S.r4;u32 m0=S.m0;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc271a=0;
{a=0;fz=fe=0;fv=0;r4=(7717)&0xffffff;}
lc271a=383;if(!lc271a)goto L2727;
L271c:;{int t1=X[atx(r0)];u32 t2=r4;int t3=Y[aty(t2)];r4=(r4+1)&0xffffff;b=(i64)(t1)<<32;a=(i64)(t3)<<32;}
{{i64 s=a;int n=8;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{int t1=(int)(a>>56);x0=t1;}
{{i64 s=a;int n=8;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{int t1=(int)(a>>56);y1=t1;}
{{i64 s=a;int n=8;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{int t1=(int)(a>>56);{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;x0=t1;}
if((fz<0)!=fv){b=((i64)x0<<32);}
{{u64 q=((i64)y1<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz!=0&&(fz<0)==fv)){b=((i64)x0<<32);}
{int t1=sx(b>>32);u32 t2=r0;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;} E271a:if(--lc271a>0)goto L271c;
L2727:;SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x1=x1;S.y0=y0;S.y1=y1;S.r4=r4;S.n0=n0;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x1=S.x1;y0=S.y0;y1=S.y1;r4=S.r4;n0=S.n0;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2728(State& S){
i64 a=S.a;i64 b=S.b;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r4=S.r4;u32 n0=S.n0;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{{u64 q=((i64)1<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if(fz==0)goto L273e;
{{u64 q=((i64)17<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if(fz==0)goto L273e;
{{u64 q=((i64)33<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if(fz==0)goto L273e;
{{u64 q=((i64)7717<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{int t1=sx(b>>32);r4=(t1)&0xffffff;}
{int t1=sx(a>>32);y1=t1;}
{int t1=Y[aty(r4)];a=((i64)y1<<32);b=(i64)(t1)<<32;}
{{i64 s=b;int n=8;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{int t1=(int)(b>>56);x1=t1;}
{{i64 s=b;int n=8;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{int t1=(int)(b>>56);y0=t1;}
{{i64 s=b;int n=8;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{int t1=(int)(b>>56);{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x1=t1;}
if((fz<0)!=fv){a=((i64)x1<<32);}
{int t1=sx(n0);{u64 q=((i64)y0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;b=(i64)(t1)<<32;}
if((fz!=0&&(fz<0)==fv)){a=((i64)x1<<32);}
{{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
SPILL;return;
L273e:;{int t1=lim(a);b=0;fz=fe=0;fv=0;y1=t1;}
{a=((i64)y1<<32);set1(b,112);}
{{u64 q=b;fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz!=0&&(fz<0)==fv)){a=b;}
{{u64 q=((i64)16<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=sx(a>>32);y0=t1;}
{a=((i64)y0*699051<<9);fv=0;fz=fe=a;}
{set0(b,16);}
{int t1=sx(a>>32);y0=t1;}
{fv=__builtin_add_overflow(b,((i64)y0*6<<9),&b);fz=fe=b;}
{int t1=sx(b>>8);a=(i64)(t1)<<32;}
{{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r3=r3;S.r4=r4;S.m0=m0;S.m1=m1;S.m4=m4;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r3=S.r3;r4=S.r4;m0=S.m0;m1=S.m1;m4=S.m4;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_274e(State& S){
i64 a=S.a;i64 b=S.b;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r3=S.r3;u32 r4=S.r4;u32 m0=S.m0;u32 m1=S.m1;u32 m4=S.m4;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc2782=0;
{int t1=y0;r3=(t1)&0xffffff;}
{r0=(10123)&0xffffff;}
{y0=6400;}
{int t1=X[0x2d90];b=(i64)(t1)<<32;}
{int t1=X[0x2f1b];fz=fe=b;fv=0;r1=(t1)&0xffffff;}
if(fz==0)goto L2771;
{bool c=(X[0x6]>>17&1);if(c)goto L2765;}
{m1=(63)&0xffffff;}
{int t1=sx(r3);u32 t2=r1;r1=modu(r1,sx(1),0x3f);X[tox(t2)]=t1;}
{int v=X[0x8];fc=v>>23&1;X[0x8]=sx(v&~0x800000);}
{{i64 s=a;int n=10;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{int t1=sx(r0);set1(a,t1);}
{{i64 s=a;int n=10;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{int t1=sx(a>>32);u32 t2=r1;r1=modu(r1,sx(1),0x3f);X[tox(t2)]=t1;}
{int t1=sx(m6);m1=(t1)&0xffffff;}
{int v=X[0x3a];fc=v>>0&1;X[0x3a]=sx(v|0x1);}
{int t1=sx(r1);X[0x2f1b]=t1;}
L2765:;SPILL;return;
L2771:;{{u64 q=((i64)1024<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{int t1=sx(a>>32);b=0;fz=fe=0;fv=0;X[0x2d92]=t1;}
{int t1=sx(r3);X[0x2d90]=t1;}
{int t1=sx(a>>32);y1=t1;}
{int t1=lim(b);X[0x3a]=t1;}
{SPILL;S.flash(0x210,0);FILL;}
{r0=(7717)&0xffffff;}
{int t1=sx(r3);r4=(t1)&0xffffff;}
{x1=127;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+1)&0xffffff;a=(i64)(t2)<<32;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+1)&0xffffff;set1(a,(int)(a>>32)&(x1));fz=sx(a>>32);fv=0;b=(i64)(t2)<<32;}
lc2782=191;if(!lc2782)goto L2786;
L2784:;{int t1=lim(a);u32 t2=r4;u32 t3=r0;int t4=Y[aty(t3)];r4=(r4+1)&0xffffff;r0=(r0+1)&0xffffff;set1(b,(int)(b>>32)&(x1));fz=sx(b>>32);fv=0;X[tox(t2)]=t1;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r4;u32 t3=r0;int t4=Y[aty(t3)];r4=(r4+1)&0xffffff;r0=(r0+1)&0xffffff;set1(a,(int)(a>>32)&(x1));fz=sx(a>>32);fv=0;X[tox(t2)]=t1;b=(i64)(t4)<<32;} E2782:if(--lc2782>0)goto L2784;
L2786:;{int t1=X[0x6];set1(a,(int)(a>>32)&(x1));fz=sx(a>>32);fv=0;b=(i64)(t1)<<32;}
{x1=-1048576;}
{int t1=sx(a>>32);u32 t2=r4;r4=(r4+1)&0xffffff;set1(b,(int)(b>>32)|(x1));fz=sx(b>>32);fv=0;X[tox(t2)]=t1;}
{int t1=sx(b>>32);X[0x6]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r3=r3;S.r4=r4;S.m0=m0;S.m1=m1;S.m4=m4;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r3=S.r3;r4=S.r4;m0=S.m0;m1=S.m1;m4=S.m4;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2766(State& S){
i64 a=S.a;i64 b=S.b;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r3=S.r3;u32 r4=S.r4;u32 m0=S.m0;u32 m1=S.m1;u32 m4=S.m4;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc2782=0;
goto L2766;
L2751:;{y0=6400;}
{int t1=X[0x2d90];b=(i64)(t1)<<32;}
{int t1=X[0x2f1b];fz=fe=b;fv=0;r1=(t1)&0xffffff;}
if(fz==0)goto L2771;
{bool c=(X[0x6]>>17&1);if(c)goto L2765;}
{m1=(63)&0xffffff;}
{int t1=sx(r3);u32 t2=r1;r1=modu(r1,sx(1),0x3f);X[tox(t2)]=t1;}
{int v=X[0x8];fc=v>>23&1;X[0x8]=sx(v&~0x800000);}
{{i64 s=a;int n=10;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{int t1=sx(r0);set1(a,t1);}
{{i64 s=a;int n=10;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{int t1=sx(a>>32);u32 t2=r1;r1=modu(r1,sx(1),0x3f);X[tox(t2)]=t1;}
{int t1=sx(m6);m1=(t1)&0xffffff;}
{int v=X[0x3a];fc=v>>0&1;X[0x3a]=sx(v|0x1);}
{int t1=sx(r1);X[0x2f1b]=t1;}
L2765:;SPILL;return;
L2766:;{int t1=X[0x2f1a];a=0;fz=fe=0;fv=0;r1=(t1)&0xffffff;}
{int t1=X[0x2d90];b=(i64)(t1)<<32;}
{int t1=sx(m6);X[0x933]=t1;}
{int t1=lim(a);fz=fe=b;fv=0;X[0x3a]=t1;}
if(fz==0)goto L2765;
{int t1=lim(a);X[0x2d90]=t1;}
goto L27c1;
L2771:;{{u64 q=((i64)1024<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{int t1=sx(a>>32);b=0;fz=fe=0;fv=0;X[0x2d92]=t1;}
{int t1=sx(r3);X[0x2d90]=t1;}
{int t1=sx(a>>32);y1=t1;}
{int t1=lim(b);X[0x3a]=t1;}
{SPILL;S.flash(0x210,0);FILL;}
{r0=(7717)&0xffffff;}
{int t1=sx(r3);r4=(t1)&0xffffff;}
{x1=127;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+1)&0xffffff;a=(i64)(t2)<<32;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+1)&0xffffff;set1(a,(int)(a>>32)&(x1));fz=sx(a>>32);fv=0;b=(i64)(t2)<<32;}
lc2782=191;if(!lc2782)goto L2786;
L2784:;{int t1=lim(a);u32 t2=r4;u32 t3=r0;int t4=Y[aty(t3)];r4=(r4+1)&0xffffff;r0=(r0+1)&0xffffff;set1(b,(int)(b>>32)&(x1));fz=sx(b>>32);fv=0;X[tox(t2)]=t1;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r4;u32 t3=r0;int t4=Y[aty(t3)];r4=(r4+1)&0xffffff;r0=(r0+1)&0xffffff;set1(a,(int)(a>>32)&(x1));fz=sx(a>>32);fv=0;X[tox(t2)]=t1;b=(i64)(t4)<<32;} E2782:if(--lc2782>0)goto L2784;
L2786:;{int t1=X[0x6];set1(a,(int)(a>>32)&(x1));fz=sx(a>>32);fv=0;b=(i64)(t1)<<32;}
{x1=-1048576;}
{int t1=sx(a>>32);u32 t2=r4;r4=(r4+1)&0xffffff;set1(b,(int)(b>>32)|(x1));fz=sx(b>>32);fv=0;X[tox(t2)]=t1;}
{int t1=sx(b>>32);X[0x6]=t1;}
SPILL;return;
L27c1:;{int t1=X[0x2f1a];a=(i64)(t1)<<32;}
{int t1=X[0x2f1b];x1=t1;}
{int t1=sx(a>>32);{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;r1=(t1)&0xffffff;}
if(fz==0)goto L27d4;
{m1=(63)&0xffffff;}
{u32 t1=r1;int t2=X[atx(t1)];r1=modu(r1,sx(1),0x3f);a=0;fz=fe=0;fv=0;y0=t2;}
{u32 t1=r1;int t2=X[atx(t1)];r1=modu(r1,sx(1),0x3f);set1(a,t2);}
{int t1=sx(m6);m1=(t1)&0xffffff;}
{{i64 s=a;int n=10;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{set1(a,(int)(a>>32)&(1023));fz=sx(a>>32);fv=0;}
{int t1=sx(b>>32);r0=(t1)&0xffffff;}
{int t1=y0;r3=(t1)&0xffffff;}
{int t1=sx(r1);X[0x2f1a]=t1;}
goto L2751;
L27d4:;SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x1=x1;S.r0=r0;S.r3=r3;S.r4=r4;S.m0=m0;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x1=S.x1;r0=S.r0;r3=S.r3;r4=S.r4;m0=S.m0;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_277b(State& S){
i64 a=S.a;i64 b=S.b;int x1=S.x1;u32 r0=S.r0;u32 r3=S.r3;u32 r4=S.r4;u32 m0=S.m0;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc2782=0;
{r0=(7717)&0xffffff;}
{int t1=sx(r3);r4=(t1)&0xffffff;}
{x1=127;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+1)&0xffffff;a=(i64)(t2)<<32;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+1)&0xffffff;set1(a,(int)(a>>32)&(x1));fz=sx(a>>32);fv=0;b=(i64)(t2)<<32;}
lc2782=191;if(!lc2782)goto L2786;
L2784:;{int t1=lim(a);u32 t2=r4;u32 t3=r0;int t4=Y[aty(t3)];r4=(r4+1)&0xffffff;r0=(r0+1)&0xffffff;set1(b,(int)(b>>32)&(x1));fz=sx(b>>32);fv=0;X[tox(t2)]=t1;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r4;u32 t3=r0;int t4=Y[aty(t3)];r4=(r4+1)&0xffffff;r0=(r0+1)&0xffffff;set1(a,(int)(a>>32)&(x1));fz=sx(a>>32);fv=0;X[tox(t2)]=t1;b=(i64)(t4)<<32;} E2782:if(--lc2782>0)goto L2784;
L2786:;{int t1=X[0x6];set1(a,(int)(a>>32)&(x1));fz=sx(a>>32);fv=0;b=(i64)(t1)<<32;}
{x1=-1048576;}
{int t1=sx(a>>32);u32 t2=r4;r4=(r4+1)&0xffffff;set1(b,(int)(b>>32)|(x1));fz=sx(b>>32);fv=0;X[tox(t2)]=t1;}
{int t1=sx(b>>32);X[0x6]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.n3=n3;S.n5=n5;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;n3=S.n3;n5=S.n5;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_278b(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 n3=S.n3;u32 n5=S.n5;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc2782=0;
goto L278b;
Lc10:;{bool c=(X[0x7]>>23&1);if(c)goto Lc5c;}
{{u64 q=((i64)25<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz!=0&&(fz<0)==fv))goto Lc17;
{{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;}
{{u64 q=((i64)40<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
goto Lc21;
Lc17:;{{u64 q=((i64)100<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz!=0&&(fz<0)==fv))goto Lc1d;
{{u64 q=((i64)65<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
goto Lc21;
Lc1d:;{{i64 s=a;int n=2;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=335;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
Lc21:;{b=(i64)(992250)<<32;}
{int t1=sx(a>>32);x0=t1;}
{{i64 s=b;int n=16;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
for(int q=24;q>0;q--){{{int o=a<0;int c=o!=(x0<0);u64 q=((u64)a<<1)|((u64)fc<<8);u64 v=(u64)(i64)x0<<32;fv=((i64)q<0)!=o;a=(i64)(c?q+v:q-v);fc=a>=0;}}}
{b=0;fz=fe=0;fv=0;}
{int t1=sx(a>>8);X[0x1d]=t1;}
{int t1=lim(b);X[0x1e]=t1;}
goto L20de;
Lc5c:;SPILL;return;
L20de:;{int t1=X[0x9c6];a=(i64)(t1)<<32;}
{{u64 q=((i64)7<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0)goto L211d;
{r0=(2502)&0xffffff;}
{r5=(1328)&0xffffff;}
{r1=(1736)&0xffffff;}
{bool c=(X[0x7]>>23&1)==0;if(c)goto L20f0;}
{int t1=X[0x1d];a=(i64)(t1)<<32;}
{u32 t1=r5;{u32&r=t1;r=(r+0x7)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=12288;}
{{u64 q=mag(((i64)x0<<32)),p=mag(a);fc=q>p;fz=fe=(i64)(p-q);}fv=0;}
if((fz<0)!=fv)goto L211d;
L20f0:;{int v=X[0x6];fc=v>>11&1;X[0x6]=sx(v|0x800);}
{a=0;fz=fe=0;fv=0;x1=8891;}
{fz=fe=b;fv=0;r3=(7582)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0xc)&0xffffff;}int t2=X[atx(t1)];n3=(t2)&0xffffff;}
{int t1=X[0x1d];{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t1;}
{u32 t1=r3;{u32&r=t1;r=(r+n3)&0xffffff;}int t2=Y[aty(t1)];b=0;fz=fe=0;fv=0;y0=t2;}
{a=((i64)y0*x0<<9);fv=0;fz=fe=a;}
{int t1=x0;u32 t2=r5;{u32&r=t2;r=(r+0x7)&0xffffff;}X[tox(t2)]=t1;}
L20fb:;{{u64 q=((i64)24560<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz==0||(fz<0)!=fv))goto L2100;
{{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;n5=(2)&0xffffff;}
goto L20fb;
L2100:;{b=(i64)(65536)<<32;}
{bool c=(X[0x6]>>11&1)==0;if(c)goto L2106;}
{int t1=X[atx(r5)];b=(i64)(t1)<<32;}
{x1=8899;}
L2106:;{u32 t1=r0;{u32&r=t1;r=(r+0x7)&0xffffff;}int t2=X[atx(t1)];y0=t2;}
{int t1=lim(b);int t2=lim(a);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;X[tox(r5)]=t1;y1=t2;}
{int t1=sx(a>>32);u32 t2=r5;r5=(r5+1)&0xffffff;a=0;fz=fe=0;fv=0;Y[toy(t2)]=t1;}
{u32 t1=r5;i64 qt2=lim48(a,0);int t2=(int)(qt2>>24),t3=sx(qt2);r5=(r5+1)&0xffffff;b=((i64)y0*y0<<9);fv=0;fz=fe=b;X[tox(t1)]=t2;Y[tox(t1)]=t3;}
{{i64 s=b;int n=32;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{u32 t1=r0;{u32&r=t1;r=(r+0x6)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{int t1=lim(b);X[tox(r5)]=t1;}
{u32 t1=r0;{u32&r=t1;r=(r+0xa)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{{i64 s=a;int n=16;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{fz=fe=b;fv=0;}
if(fz!=0){i64 z=fz,e=fe;int v=fv,c=fc;fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
{int t1=lim(a);u32 t2=r5;r5=(r5+1)&0xffffff;b=0;fz=fe=0;fv=0;Y[toy(t2)]=t1;}
{int t1=x1;u32 t2=r1;{u32&r=t2;r=(r+0x4)&0xffffff;}X[tox(t2)]=t1;}
{set1(b,64);}
{u32 t1=r0;{u32&r=t1;r=(r+0xb)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=X[0x12];{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;a=(i64)(t1)<<32;}
{{i64 s=b;int n=17;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
if(fz>=0)goto L211a;
{fv=b==INT64_MIN;b=(i64)(0-(u64)b);fz=fe=b;}
{{u64 q=((i64)1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
L211a:;{int t1=lim(b);b=((i64)y1<<32);x0=t1;}
{int t1=sx(a>>32);b=((i64)x0*y1<<9);fv=0;fz=fe=b;X[tox(r5)]=t1;}
{int t1=sx(b>>32);Y[toy(r5)]=t1;}
L211d:;SPILL;return;
L25f8:;{SPILL;f_2718(S);FILL;}
{int t1=X[0x2f1b];y0=t1;}
{int t1=X[0x2d90];b=0;fz=fe=0;fv=0;a=(i64)(t1)<<32;}
{int t1=y0;X[0x2f1a]=t1;}
{{u64 q=((i64)428<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{int t1=sx(a>>32);r0=(t1)&0xffffff;}
{int t1=sx(a>>32);y0=t1;}
{int t1=lim(b);X[0x2d90]=t1;}
{{u64 q=((i64)8778<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
{u32 t1=r0;{u32&r=t1;r=(r+0x182)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
if((fz==0||(fz<0)!=fv))goto L274e;
{b=0;fz=fe=0;fv=0;x0=-1048576;}
{int t1=X[0x6];a=(i64)(t1)<<32;}
{int v=sx(a>>32);fc=v>>17&1;set1(a,sx(v&~0x20000));}
{set1(a,(int)(a>>32)|(x0));fz=sx(a>>32);fv=0;}
{int t1=sx(a>>32);X[0x6]=t1;}
{SPILL;f_44a(S);FILL;}
{SPILL;f_945(S);FILL;}
{int t1=X[0xe828];a=(i64)(t1)<<32;}
goto Lc10;
L274e:;{int t1=y0;r3=(t1)&0xffffff;}
{r0=(10123)&0xffffff;}
L2751:;{y0=6400;}
{int t1=X[0x2d90];b=(i64)(t1)<<32;}
{int t1=X[0x2f1b];fz=fe=b;fv=0;r1=(t1)&0xffffff;}
if(fz==0)goto L2771;
{bool c=(X[0x6]>>17&1);if(c)goto L2765;}
{m1=(63)&0xffffff;}
{int t1=sx(r3);u32 t2=r1;r1=modu(r1,sx(1),0x3f);X[tox(t2)]=t1;}
{int v=X[0x8];fc=v>>23&1;X[0x8]=sx(v&~0x800000);}
{{i64 s=a;int n=10;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{int t1=sx(r0);set1(a,t1);}
{{i64 s=a;int n=10;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{int t1=sx(a>>32);u32 t2=r1;r1=modu(r1,sx(1),0x3f);X[tox(t2)]=t1;}
{int t1=sx(m6);m1=(t1)&0xffffff;}
{int v=X[0x3a];fc=v>>0&1;X[0x3a]=sx(v|0x1);}
{int t1=sx(r1);X[0x2f1b]=t1;}
L2765:;SPILL;return;
L2771:;{{u64 q=((i64)1024<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{int t1=sx(a>>32);b=0;fz=fe=0;fv=0;X[0x2d92]=t1;}
{int t1=sx(r3);X[0x2d90]=t1;}
{int t1=sx(a>>32);y1=t1;}
{int t1=lim(b);X[0x3a]=t1;}
{SPILL;S.flash(0x210,0);FILL;}
{r0=(7717)&0xffffff;}
{int t1=sx(r3);r4=(t1)&0xffffff;}
{x1=127;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+1)&0xffffff;a=(i64)(t2)<<32;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+1)&0xffffff;set1(a,(int)(a>>32)&(x1));fz=sx(a>>32);fv=0;b=(i64)(t2)<<32;}
lc2782=191;if(!lc2782)goto L2786;
L2784:;{int t1=lim(a);u32 t2=r4;u32 t3=r0;int t4=Y[aty(t3)];r4=(r4+1)&0xffffff;r0=(r0+1)&0xffffff;set1(b,(int)(b>>32)&(x1));fz=sx(b>>32);fv=0;X[tox(t2)]=t1;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r4;u32 t3=r0;int t4=Y[aty(t3)];r4=(r4+1)&0xffffff;r0=(r0+1)&0xffffff;set1(a,(int)(a>>32)&(x1));fz=sx(a>>32);fv=0;X[tox(t2)]=t1;b=(i64)(t4)<<32;} E2782:if(--lc2782>0)goto L2784;
L2786:;{int t1=X[0x6];set1(a,(int)(a>>32)&(x1));fz=sx(a>>32);fv=0;b=(i64)(t1)<<32;}
{x1=-1048576;}
{int t1=sx(a>>32);u32 t2=r4;r4=(r4+1)&0xffffff;set1(b,(int)(b>>32)|(x1));fz=sx(b>>32);fv=0;X[tox(t2)]=t1;}
{int t1=sx(b>>32);X[0x6]=t1;}
L278a:;SPILL;return;
L278b:;{int t1=X[0x2d90];a=0;fz=fe=0;fv=0;b=(i64)(t1)<<32;}
{int t1=sx(m6);m2=(t1)&0xffffff;}
{int t1=lim(a);X[0x2c]=t1;}
{fz=fe=b;fv=0;r2=(10240)&0xffffff;}
if(fz==0)goto L278a;
{{u64 q=((i64)383<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{int t1=X[0x2d90];r1=(t1)&0xffffff;}
{int t1=sx(b>>32);y1=t1;}
goto L279f;
L2798:;{int t1=sx(r1);b=(i64)(t1)<<32;}
{int t1=sx(r2);{u64 q=((i64)y1<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;b=(i64)(t1)<<32;}
if((fz<0)==fv)goto L27ad;
{{u64 q=((i64)10768<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz<0)==fv)goto L27ad;
{int t1=sx(a>>32);u32 t2=r1;r1=(r1+1)&0xffffff;X[tox(t2)]=t1;}
L279f:;{int t1=sx(r2);X[0x2f18]=t1;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2+1)&0xffffff;set1(a,t2);}
{int v=sx(a>>32);fc=v>>7&1;set1(a,sx(v&~0x80));}
if(!fc)goto L2798;
{bool c=(sx(a>>32)>>6&1);if(c)goto L27b5;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2+1)&0xffffff;x1=t2;}
{{u32 s=(a>>32)&0xffffff;int n=8;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;}
{int t1=X[0x2d90];set1(a,(int)(a>>32)|(x1));fz=sx(a>>32);fv=0;x1=t1;}
{{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{int t1=sx(a>>32);r1=(t1)&0xffffff;}
goto L279f;
L27ad:;{int t1=X[0x2d90];b=0;fz=fe=0;fv=0;r3=(t1)&0xffffff;}
{SPILL;f_277b(S);FILL;}
{set1(b,33);}
{r2=(10767)&0xffffff;}
{int t1=sx(b>>32);u32 t2=r3;{u32&r=t2;r=(r+0x170)&0xffffff;}X[tox(t2)]=t1;}
L27b5:;{int t1=X[0x18];x1=t1;}
{int t1=X[0x6];set1(a,t1);}
{set1(a,(int)(a>>32)|(x1));fz=sx(a>>32);fv=0;x1=0;}
{int t1=X[0x2d90];r0=(t1)&0xffffff;}
{int t1=x1;X[0x18]=t1;}
{int t1=sx(a>>32);X[0x6]=t1;}
{bool c=(X[0x6]>>17&1);if(c)goto L25f8;}
{int t1=x1;X[0x2d90]=t1;}
{SPILL;f_2718(S);FILL;}
{int t1=X[0x2f1a];a=(i64)(t1)<<32;}
{int t1=X[0x2f1b];x1=t1;}
{int t1=sx(a>>32);{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;r1=(t1)&0xffffff;}
if(fz==0)goto L27d4;
{m1=(63)&0xffffff;}
{u32 t1=r1;int t2=X[atx(t1)];r1=modu(r1,sx(1),0x3f);a=0;fz=fe=0;fv=0;y0=t2;}
{u32 t1=r1;int t2=X[atx(t1)];r1=modu(r1,sx(1),0x3f);set1(a,t2);}
{int t1=sx(m6);m1=(t1)&0xffffff;}
{{i64 s=a;int n=10;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{set1(a,(int)(a>>32)&(1023));fz=sx(a>>32);fv=0;}
{int t1=sx(b>>32);r0=(t1)&0xffffff;}
{int t1=y0;r3=(t1)&0xffffff;}
{int t1=sx(r1);X[0x2f1a]=t1;}
goto L2751;
L27d4:;SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r3=r3;S.r4=r4;S.m0=m0;S.m1=m1;S.m4=m4;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r3=S.r3;r4=S.r4;m0=S.m0;m1=S.m1;m4=S.m4;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_27d5(State& S){
i64 a=S.a;i64 b=S.b;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r3=S.r3;u32 r4=S.r4;u32 m0=S.m0;u32 m1=S.m1;u32 m4=S.m4;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc2782=0;
goto L27d5;
L2753:;{int t1=X[0x2d90];b=(i64)(t1)<<32;}
{int t1=X[0x2f1b];fz=fe=b;fv=0;r1=(t1)&0xffffff;}
if(fz==0)goto L2771;
{bool c=(X[0x6]>>17&1);if(c)goto L2765;}
{m1=(63)&0xffffff;}
{int t1=sx(r3);u32 t2=r1;r1=modu(r1,sx(1),0x3f);X[tox(t2)]=t1;}
{int v=X[0x8];fc=v>>23&1;X[0x8]=sx(v&~0x800000);}
{{i64 s=a;int n=10;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{int t1=sx(r0);set1(a,t1);}
{{i64 s=a;int n=10;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{int t1=sx(a>>32);u32 t2=r1;r1=modu(r1,sx(1),0x3f);X[tox(t2)]=t1;}
{int t1=sx(m6);m1=(t1)&0xffffff;}
{int v=X[0x3a];fc=v>>0&1;X[0x3a]=sx(v|0x1);}
{int t1=sx(r1);X[0x2f1b]=t1;}
L2765:;SPILL;return;
L2771:;{{u64 q=((i64)1024<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{int t1=sx(a>>32);b=0;fz=fe=0;fv=0;X[0x2d92]=t1;}
{int t1=sx(r3);X[0x2d90]=t1;}
{int t1=sx(a>>32);y1=t1;}
{int t1=lim(b);X[0x3a]=t1;}
{SPILL;S.flash(0x210,0);FILL;}
{r0=(7717)&0xffffff;}
{int t1=sx(r3);r4=(t1)&0xffffff;}
{x1=127;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+1)&0xffffff;a=(i64)(t2)<<32;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+1)&0xffffff;set1(a,(int)(a>>32)&(x1));fz=sx(a>>32);fv=0;b=(i64)(t2)<<32;}
lc2782=191;if(!lc2782)goto L2786;
L2784:;{int t1=lim(a);u32 t2=r4;u32 t3=r0;int t4=Y[aty(t3)];r4=(r4+1)&0xffffff;r0=(r0+1)&0xffffff;set1(b,(int)(b>>32)&(x1));fz=sx(b>>32);fv=0;X[tox(t2)]=t1;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r4;u32 t3=r0;int t4=Y[aty(t3)];r4=(r4+1)&0xffffff;r0=(r0+1)&0xffffff;set1(a,(int)(a>>32)&(x1));fz=sx(a>>32);fv=0;X[tox(t2)]=t1;b=(i64)(t4)<<32;} E2782:if(--lc2782>0)goto L2784;
L2786:;{int t1=X[0x6];set1(a,(int)(a>>32)&(x1));fz=sx(a>>32);fv=0;b=(i64)(t1)<<32;}
{x1=-1048576;}
{int t1=sx(a>>32);u32 t2=r4;r4=(r4+1)&0xffffff;set1(b,(int)(b>>32)|(x1));fz=sx(b>>32);fv=0;X[tox(t2)]=t1;}
{int t1=sx(b>>32);X[0x6]=t1;}
SPILL;return;
L27d5:;{{i64 s=a;int n=2;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{u64 q=((i64)62720<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{int t1=sx(b>>32);r1=(t1)&0xffffff;}
{int t1=sx(m6);X[tox(r1)]=t1;}
{bool c=(X[0x6]>>15&1);if(c)goto L2854;}
{int v=X[0x6];fc=v>>15&1;X[0x6]=sx(v|0x8000);}
{int t1=y0;b=((i64)y0<<32);X[0x2d91]=t1;}
{fz=fe=b;fv=0;r3=(11672)&0xffffff;}
{r0=(10214)&0xffffff;}
{y0=6400;}
goto L2753;
L2854:;SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r6=r6;S.n3=n3;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r6=S.r6;n3=S.n3;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_27e6(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r6=S.r6;u32 n3=S.n3;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc2838=0;int lc284d=0;
goto L27e6;
L1853:;SPILL;S.flash(0x210,0);return;
L27e6:;{int t1=X[0x2d90];a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;}
if(fz==0)goto L2832;
{SPILL;f_278b(S);FILL;}
{int t1=X[0x2f18];r2=(t1)&0xffffff;}
{int v=X[0x2d90];fc=v>>0&1;X[0x2d90]=sx(v|0x1);}
{x0=10768;}
{int t1=sx(r2);X[0x2f17]=t1;}
{int t1=sx(r2);b=0;fz=fe=0;fv=0;a=(i64)(t1)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;set1(b,255);}
if((fz<0)==fv)goto L2855;
{int t1=X[atx(r2)];x1=t1;}
{{u64 q=((i64)x1<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if(fz!=0)goto L2855;
{b=0;fz=fe=0;fv=0;r0=(11672)&0xffffff;}
{int t1=X[0x2d91];r1=(t1)&0xffffff;}
L27fd:;{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;a=(i64)(t2)<<32;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;y1=t2;}
{{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;y0=383;}
if(fz!=0)goto L2808;
L2802:;{{u64 q=((i64)1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{int t1=sx(r2);{u64 q=((i64)y0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;a=(i64)(t1)<<32;}
if((fz<0)!=fv)goto L27fd;
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)==fv)goto L2855;
goto L2820;
L2808:;{int t1=sx(r2);a=(i64)(t1)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)==fv)goto L2855;
{{i64 s=b;int n=8;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{set1(a,(int)(a>>32)|(128));fz=sx(a>>32);fv=0;}
{int t1=sx(a>>32);u32 t2=r2;r2=(r2+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=sx(b>>32);u32 t2=r2;r2=(r2+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=y1;u32 t2=r2;r2=(r2+1)&0xffffff;X[tox(t2)]=t1;}
L2811:;{{u64 q=((i64)1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;a=(i64)(t2)<<32;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;y1=t2;}
{{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0)goto L281a;
{int t1=X[atx(r0)];a=(i64)(t1)<<32;}
{int t1=X[atx(r1)];x1=t1;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0)goto L2802;
L281a:;{int t1=sx(r2);{u64 q=((i64)y0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;a=(i64)(t1)<<32;}
if((fz<0)==fv)goto L2820;
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)==fv)goto L2855;
{int t1=y1;u32 t2=r2;r2=(r2+1)&0xffffff;X[tox(t2)]=t1;}
goto L2811;
L2820:;{int t1=X[0x2f17];a=(i64)(t1)<<32;}
{int t1=sx(r2);b=(i64)(t1)<<32;}
{{u64 q=a;fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=0;}
{int t1=x0;X[0x2d90]=t1;}
if(fz==0)goto L2832;
{int t1=sx(a>>32);r0=(t1)&0xffffff;}
{{u64 q=((i64)10240<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{int t1=X[0x2d92];y1=t1;}
{int t1=sx(b>>32);x0=t1;}
{int t1=sx(a>>32);x1=t1;}
{y0=512;}
{SPILL;S.flash(S.x0&0xffffff,S.x1&0xffffff);FILL;}
L2832:;{int v=X[0x6];fc=v>>15&1;X[0x6]=sx(v&~0x8000);}
{b=0;fz=fe=0;fv=0;r3=(2358)&0xffffff;}
{n3=(428)&0xffffff;}
{r6=(0)&0xffffff;}
lc2838=16;if(!lc2838)goto L2854;
L283a:;{int t1=X[0x2d92];a=(i64)(t1)<<32;}
{{u64 q=((i64)1024<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{u32 t1=r3;{u32&r=t1;r=(r+0x182)&0xffffff;}int t2=X[atx(t1)];y1=t2;}
{{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;b=(i64)(1048576)<<32;}
if(fz!=0)goto L2852;
{int t1=sx(r3);x0=t1;}
{int t1=X[0x2d91];a=(i64)(t1)<<32;}
{int t1=sx(r6);{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x0=t1;}
if(fz==0)goto L2852;
{{u32 s=(b>>32)&0xffffff;int n=(x0&63);fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{int t1=X[0x6];x1=t1;}
{int t1=sx(r3);set1(b,(int)(b>>32)|(x1));fz=sx(b>>32);fv=0;r1=(t1)&0xffffff;}
{int t1=X[0x2d91];r0=(t1)&0xffffff;}
{int t1=sx(b>>32);b=((i64)x0<<32);X[0x6]=t1;}
lc284d=383;if(!lc284d)goto L2851;
L284f:;{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;x0=t2;}
{int t1=x0;u32 t2=r1;r1=(r1+1)&0xffffff;X[tox(t2)]=t1;} E284d:if(--lc284d>0)goto L284f;
L2851:;{SPILL;f_a67(S);FILL;}
L2852:;{r3=(r3+n3)&0xffffff;}
{r6=(r6+1)&0xffffff;} E2838:if(--lc2838>0)goto L283a;
L2854:;SPILL;return;
L2855:;{int t1=X[0x6];a=(i64)(t1)<<32;}
{{u32 s=(a>>32)&0xffffff;int n=4;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;}
{{u32 s=(a>>32)&0xffffff;int n=4;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;}
{int v=sx(a>>32);fc=v>>9&1;set1(a,sx(v|0x200));}
{set1(b,664);}
{int t1=sx(a>>32);a=0;fz=fe=0;fv=0;X[0x6]=t1;}
{r4=(65536)&0xffffff;}
{int t1=lim(a);X[0x19]=t1;}
{int t1=X[0x2d92];a=(i64)(t1)<<32;}
{set1(a,(int)(a>>32)&(1048544));fz=sx(a>>32);fv=0;}
{int t1=sx(b>>32);X[0x6cc]=t1;}
{int t1=sx(a>>32);y1=t1;}
{int t1=y1;X[0x2d93]=t1;}
{y0=14592;}
{r0=(10350)&0xffffff;}
goto L1853;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r6=r6;S.n3=n3;S.m0=m0;S.m1=m1;S.m3=m3;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r6=S.r6;n3=S.n3;m0=S.m0;m1=S.m1;m3=S.m3;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2806(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r6=S.r6;u32 n3=S.n3;u32 m0=S.m0;u32 m1=S.m1;u32 m3=S.m3;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc2838=0;int lc284d=0;
goto L2806;
L1853:;SPILL;S.flash(0x210,0);return;
L2806:;if((fz<0)==fv)goto L2855;
goto L2820;
L2820:;{int t1=X[0x2f17];a=(i64)(t1)<<32;}
{int t1=sx(r2);b=(i64)(t1)<<32;}
{{u64 q=a;fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=0;}
{int t1=x0;X[0x2d90]=t1;}
if(fz==0)goto L2832;
{int t1=sx(a>>32);r0=(t1)&0xffffff;}
{{u64 q=((i64)10240<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{int t1=X[0x2d92];y1=t1;}
{int t1=sx(b>>32);x0=t1;}
{int t1=sx(a>>32);x1=t1;}
{y0=512;}
{SPILL;S.flash(S.x0&0xffffff,S.x1&0xffffff);FILL;}
L2832:;{int v=X[0x6];fc=v>>15&1;X[0x6]=sx(v&~0x8000);}
{b=0;fz=fe=0;fv=0;r3=(2358)&0xffffff;}
{n3=(428)&0xffffff;}
{r6=(0)&0xffffff;}
lc2838=16;if(!lc2838)goto L2854;
L283a:;{int t1=X[0x2d92];a=(i64)(t1)<<32;}
{{u64 q=((i64)1024<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{u32 t1=r3;{u32&r=t1;r=(r+0x182)&0xffffff;}int t2=X[atx(t1)];y1=t2;}
{{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;b=(i64)(1048576)<<32;}
if(fz!=0)goto L2852;
{int t1=sx(r3);x0=t1;}
{int t1=X[0x2d91];a=(i64)(t1)<<32;}
{int t1=sx(r6);{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x0=t1;}
if(fz==0)goto L2852;
{{u32 s=(b>>32)&0xffffff;int n=(x0&63);fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{int t1=X[0x6];x1=t1;}
{int t1=sx(r3);set1(b,(int)(b>>32)|(x1));fz=sx(b>>32);fv=0;r1=(t1)&0xffffff;}
{int t1=X[0x2d91];r0=(t1)&0xffffff;}
{int t1=sx(b>>32);b=((i64)x0<<32);X[0x6]=t1;}
lc284d=383;if(!lc284d)goto L2851;
L284f:;{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;x0=t2;}
{int t1=x0;u32 t2=r1;r1=(r1+1)&0xffffff;X[tox(t2)]=t1;} E284d:if(--lc284d>0)goto L284f;
L2851:;{SPILL;f_a67(S);FILL;}
L2852:;{r3=(r3+n3)&0xffffff;}
{r6=(r6+1)&0xffffff;} E2838:if(--lc2838>0)goto L283a;
L2854:;SPILL;return;
L2855:;{int t1=X[0x6];a=(i64)(t1)<<32;}
{{u32 s=(a>>32)&0xffffff;int n=4;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;}
{{u32 s=(a>>32)&0xffffff;int n=4;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;}
{int v=sx(a>>32);fc=v>>9&1;set1(a,sx(v|0x200));}
{set1(b,664);}
{int t1=sx(a>>32);a=0;fz=fe=0;fv=0;X[0x6]=t1;}
{r4=(65536)&0xffffff;}
{int t1=lim(a);X[0x19]=t1;}
{int t1=X[0x2d92];a=(i64)(t1)<<32;}
{set1(a,(int)(a>>32)&(1048544));fz=sx(a>>32);fv=0;}
{int t1=sx(b>>32);X[0x6cc]=t1;}
{int t1=sx(a>>32);y1=t1;}
{int t1=y1;X[0x2d93]=t1;}
{y0=14592;}
{r0=(10350)&0xffffff;}
goto L1853;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y1=y1;S.r1=r1;S.r4=r4;S.m1=m1;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y1=S.y1;r1=S.r1;r4=S.r4;m1=S.m1;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_286e(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y1=S.y1;u32 r1=S.r1;u32 r4=S.r4;u32 m1=S.m1;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc2873=0;int lc287a=0;
{a=0;fz=fe=0;fv=0;r4=(65536)&0xffffff;}
{int t1=X[0x2d93];set1(a,~(int)(a>>32));fz=sx(a>>32);fv=0;r1=(t1)&0xffffff;}
{int t1=sx(a>>32);x1=t1;}
lc2873=32;if(!lc2873)goto L2883;
L2875:;{int t1=sx(r1);y1=t1;}
{int t1=X[0x2d92];b=((i64)x1<<32);a=(i64)(t1)<<32;}
{r1=(r1+1)&0xffffff;{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
lc287a=176;if(!lc287a)goto L2882;
L287c:;{int t1=Y[aty(r4)];a=(i64)(t1)<<32;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{fz=fe=b;fv=0;}
if(fz==0){a=((i64)x1<<32);}
{int t1=sx(a>>32);u32 t2=r4;r4=(r4+1)&0xffffff;Y[toy(t2)]=t1;} E287a:if(--lc287a>0)goto L287c;
L2882:; E2873:if(--lc2873>0)goto L2875;
L2883:;{x0=10377;}
{int v=X[0x6];fc=v>>10&1;X[0x6]=sx(v|0x400);}
{int t1=x0;X[0x2a1a]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.y0=y0;S.y1=y1;S.r0=r0;S.r4=r4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;y0=S.y0;y1=S.y1;r0=S.r0;r4=S.r4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2889(State& S){
i64 a=S.a;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r4=S.r4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
goto L2889;
L1853:;SPILL;S.flash(0x210,0);return;
L2889:;{int t1=X[0x2d92];a=(i64)(t1)<<32;}
{set1(a,(int)(a>>32)&(1048544));fz=sx(a>>32);fv=0;}
{r4=(65536)&0xffffff;}
{int t1=sx(a>>32);y1=t1;}
{int t1=sx(a>>32);X[0x2d93]=t1;}
{int t1=sx(r4);X[0x2d94]=t1;}
{y0=7168;}
{r0=(10394)&0xffffff;}
goto L1853;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r3=r3;S.r4=r4;S.n0=n0;S.n1=n1;S.n7=n7;S.m0=m0;S.m1=m1;S.m4=m4;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r3=S.r3;r4=S.r4;n0=S.n0;n1=S.n1;n7=S.n7;m0=S.m0;m1=S.m1;m4=S.m4;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_289a(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r3=S.r3;u32 r4=S.r4;u32 n0=S.n0;u32 n1=S.n1;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m4=S.m4;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc1e90=0;int lc289f=0;int lc2782=0;int lc25bb=0;
goto L289a;
L1853:;SPILL;S.flash(0x210,0);return;
L1bf4:;{a=0;fz=fe=0;fv=0;r1=(6042)&0xffffff;}
{n1=(83)&0xffffff;}
{set1(a,2669);}
{x0=428;}
for(int q=16;q>0;q--){{int t1=sx(a>>32);u32 t2=r1;r1=(r1+n1)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}}
{a=(i64)(-7340032)<<32;}
{x0=65536;}
{r1=(6060)&0xffffff;}
for(int q=16;q>0;q--){{int t1=sx(a>>32);u32 t2=r1;r1=(r1+n1)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}}
goto L1e8c;
L1e8c:;{a=0;fz=fe=0;fv=0;r0=(5978)&0xffffff;}
{set1(a,~(int)(a>>32));fz=sx(a>>32);fv=0;n0=(83)&0xffffff;}
{n7=(0)&0xffffff;}
lc1e90=16;if(!lc1e90)goto L1e98;
L1e92:;{a=(i64)(8323072)<<32;}
{SPILL;f_1b12(S);FILL;}
{int t1=sx(n7);u32 t2=r0;{u32&r=t2;r=(r+0x41)&0xffffff;}Y[toy(t2)]=t1;}
{r0=(r0+n0)&0xffffff;a=0;fz=fe=0;fv=0;} E1e90:if(--lc1e90>0)goto L1e92;
L1e98:;{int t1=sx(a>>32);Y[0x1ce5]=t1;}
SPILL;return;
L25b0:;{a=0;fz=fe=0;fv=0;r0=(59414)&0xffffff;}
{r1=(10240)&0xffffff;}
{bool c=(X[0x7]>>22&1)==0;if(c)goto L25bf;}
{r4=(86016)&0xffffff;}
{int t1=sx(r1);r0=(t1)&0xffffff;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+1)&0xffffff;a=(i64)(t2)<<32;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+1)&0xffffff;b=(i64)(t2)<<32;}
lc25bb=264;if(!lc25bb)goto L25bf;
L25bd:;{int t1=lim(a);u32 t2=r1;u32 t3=r4;int t4=Y[aty(t3)];r1=(r1+1)&0xffffff;r4=(r4+1)&0xffffff;X[tox(t2)]=t1;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r1;u32 t3=r4;int t4=Y[aty(t3)];r1=(r1+1)&0xffffff;r4=(r4+1)&0xffffff;X[tox(t2)]=t1;b=(i64)(t4)<<32;} E25bb:if(--lc25bb>0)goto L25bd;
L25bf:;{int t1=X[0x2d92];a=0;fz=fe=0;fv=0;y1=t1;}
{x0=416;}
{int t1=lim(a);x1=t1;}
{y0=512;}
{SPILL;S.flash(S.x0&0xffffff,S.x1&0xffffff);FILL;}
{int v=X[0x6];fc=v>>15&1;X[0x6]=sx(v&~0x8000);}
{int v=X[0x6];fc=v>>16&1;X[0x6]=sx(v&~0x10000);}
{int v=X[0x6];fc=v>>20&1;X[0x6]=sx(v|0x100000);}
{int v=X[0x6];fc=v>>9&1;X[0x6]=sx(v&~0x200);}
{int v=X[0x7];fc=v>>22&1;X[0x7]=sx(v&~0x400000);}
if(!fc)goto L25d8;
{bool c=(X[0x6]>>18&1)==0;if(c)goto L25d8;}
{int t1=X[0x2d92];b=(i64)(t1)<<32;}
{{u64 q=((i64)4096<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{int t1=X[0x742];a=(i64)(t1)<<32;}
{{u64 q=b;fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0)goto L25d9;
L25d8:;SPILL;return;
L25d9:;{int t1=X[0x742];a=(i64)(t1)<<32;}
{{u64 q=((i64)4096<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{b=0;fz=fe=0;fv=0;y0=6400;}
{int t1=sx(a>>32);y1=t1;}
{r0=(9712)&0xffffff;}
{int t1=lim(b);X[0x6d2]=t1;}
{int t1=lim(b);X[0x758]=t1;}
{SPILL;S.flash(0x210,0);FILL;}
goto L1bf4;
L2753:;{int t1=X[0x2d90];b=(i64)(t1)<<32;}
{int t1=X[0x2f1b];fz=fe=b;fv=0;r1=(t1)&0xffffff;}
if(fz==0)goto L2771;
{bool c=(X[0x6]>>17&1);if(c)goto L2765;}
{m1=(63)&0xffffff;}
{int t1=sx(r3);u32 t2=r1;r1=modu(r1,sx(1),0x3f);X[tox(t2)]=t1;}
{int v=X[0x8];fc=v>>23&1;X[0x8]=sx(v&~0x800000);}
{{i64 s=a;int n=10;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{int t1=sx(r0);set1(a,t1);}
{{i64 s=a;int n=10;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{int t1=sx(a>>32);u32 t2=r1;r1=modu(r1,sx(1),0x3f);X[tox(t2)]=t1;}
{int t1=sx(m6);m1=(t1)&0xffffff;}
{int v=X[0x3a];fc=v>>0&1;X[0x3a]=sx(v|0x1);}
{int t1=sx(r1);X[0x2f1b]=t1;}
L2765:;SPILL;return;
L2771:;{{u64 q=((i64)1024<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{int t1=sx(a>>32);b=0;fz=fe=0;fv=0;X[0x2d92]=t1;}
{int t1=sx(r3);X[0x2d90]=t1;}
{int t1=sx(a>>32);y1=t1;}
{int t1=lim(b);X[0x3a]=t1;}
{SPILL;S.flash(0x210,0);FILL;}
{r0=(7717)&0xffffff;}
{int t1=sx(r3);r4=(t1)&0xffffff;}
{x1=127;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+1)&0xffffff;a=(i64)(t2)<<32;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+1)&0xffffff;set1(a,(int)(a>>32)&(x1));fz=sx(a>>32);fv=0;b=(i64)(t2)<<32;}
lc2782=191;if(!lc2782)goto L2786;
L2784:;{int t1=lim(a);u32 t2=r4;u32 t3=r0;int t4=Y[aty(t3)];r4=(r4+1)&0xffffff;r0=(r0+1)&0xffffff;set1(b,(int)(b>>32)&(x1));fz=sx(b>>32);fv=0;X[tox(t2)]=t1;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r4;u32 t3=r0;int t4=Y[aty(t3)];r4=(r4+1)&0xffffff;r0=(r0+1)&0xffffff;set1(a,(int)(a>>32)&(x1));fz=sx(a>>32);fv=0;X[tox(t2)]=t1;b=(i64)(t4)<<32;} E2782:if(--lc2782>0)goto L2784;
L2786:;{int t1=X[0x6];set1(a,(int)(a>>32)&(x1));fz=sx(a>>32);fv=0;b=(i64)(t1)<<32;}
{x1=-1048576;}
{int t1=sx(a>>32);u32 t2=r4;r4=(r4+1)&0xffffff;set1(b,(int)(b>>32)|(x1));fz=sx(b>>32);fv=0;X[tox(t2)]=t1;}
{int t1=sx(b>>32);X[0x6]=t1;}
SPILL;return;
L27dc:;{int v=X[0x6];fc=v>>15&1;X[0x6]=sx(v|0x8000);}
{int t1=y0;b=((i64)y0<<32);X[0x2d91]=t1;}
{fz=fe=b;fv=0;r3=(11672)&0xffffff;}
{r0=(10214)&0xffffff;}
{y0=6400;}
goto L2753;
L289a:;{int t1=X[0x2d94];a=0;fz=fe=0;fv=0;r4=(t1)&0xffffff;}
{r1=(10240)&0xffffff;}
{int t1=lim(a);x0=t1;}
lc289f=176;if(!lc289f)goto L28a8;
L28a1:;{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+1)&0xffffff;set1(a,t2);}
{{i64 s=a;int n=16;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{int t1=sx(a>>32);u32 t2=r1;r1=(r1+1)&0xffffff;set1(a,(int)(a>>32)&(x0));fz=sx(a>>32);fv=0;X[tox(t2)]=t1;}
{{i64 s=a;int n=8;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{int t1=sx(a>>32);u32 t2=r1;r1=(r1+1)&0xffffff;set1(a,(int)(a>>32)&(x0));fz=sx(a>>32);fv=0;X[tox(t2)]=t1;}
{{i64 s=a;int n=8;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{int t1=sx(a>>32);u32 t2=r1;r1=(r1+1)&0xffffff;a=0;fz=fe=0;fv=0;X[tox(t2)]=t1;} E289f:if(--lc289f>0)goto L28a1;
L28a8:;{int t1=X[0x2d93];y1=t1;}
{int t1=X[0x2d92];a=(i64)(t1)<<32;}
{int t1=sx(r4);{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;X[0x2d94]=t1;}
if(fz==0)goto L28b5;
{y0=6656;}
{r0=(10421)&0xffffff;}
goto L1853;
L28b5:;{int t1=X[0x2d93];a=(i64)(t1)<<32;}
{{u64 q=((i64)1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{int t1=sx(a>>32);X[0x2d93]=t1;}
{set1(a,(int)(a>>32)&(31));fz=sx(a>>32);fv=0;}
if(fz!=0)goto L289a;
{int t1=X[0x2d92];b=0;fz=fe=0;fv=0;a=(i64)(t1)<<32;}
{{u64 q=((i64)1024<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{int t1=X[0x2d91];y0=t1;}
{int t1=lim(b);X[0x2d90]=t1;}
{bool c=(X[0x6]>>16&1);if(c)goto L25b0;}
{int v=X[0x6];fc=v>>20&1;X[0x6]=sx(v|0x100000);}
{int v=X[0x6];fc=v>>9&1;X[0x6]=sx(v&~0x200);}
goto L27dc;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r3=r3;S.r4=r4;S.n0=n0;S.n1=n1;S.n7=n7;S.m0=m0;S.m1=m1;S.m4=m4;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r3=S.r3;r4=S.r4;n0=S.n0;n1=S.n1;n7=S.n7;m0=S.m0;m1=S.m1;m4=S.m4;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_28b5(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r3=S.r3;u32 r4=S.r4;u32 n0=S.n0;u32 n1=S.n1;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m4=S.m4;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc1e90=0;int lc289f=0;int lc2782=0;int lc25bb=0;
goto L28b5;
L1853:;SPILL;S.flash(0x210,0);return;
L1bf4:;{a=0;fz=fe=0;fv=0;r1=(6042)&0xffffff;}
{n1=(83)&0xffffff;}
{set1(a,2669);}
{x0=428;}
for(int q=16;q>0;q--){{int t1=sx(a>>32);u32 t2=r1;r1=(r1+n1)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}}
{a=(i64)(-7340032)<<32;}
{x0=65536;}
{r1=(6060)&0xffffff;}
for(int q=16;q>0;q--){{int t1=sx(a>>32);u32 t2=r1;r1=(r1+n1)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}}
goto L1e8c;
L1e8c:;{a=0;fz=fe=0;fv=0;r0=(5978)&0xffffff;}
{set1(a,~(int)(a>>32));fz=sx(a>>32);fv=0;n0=(83)&0xffffff;}
{n7=(0)&0xffffff;}
lc1e90=16;if(!lc1e90)goto L1e98;
L1e92:;{a=(i64)(8323072)<<32;}
{SPILL;f_1b12(S);FILL;}
{int t1=sx(n7);u32 t2=r0;{u32&r=t2;r=(r+0x41)&0xffffff;}Y[toy(t2)]=t1;}
{r0=(r0+n0)&0xffffff;a=0;fz=fe=0;fv=0;} E1e90:if(--lc1e90>0)goto L1e92;
L1e98:;{int t1=sx(a>>32);Y[0x1ce5]=t1;}
SPILL;return;
L25b0:;{a=0;fz=fe=0;fv=0;r0=(59414)&0xffffff;}
{r1=(10240)&0xffffff;}
{bool c=(X[0x7]>>22&1)==0;if(c)goto L25bf;}
{r4=(86016)&0xffffff;}
{int t1=sx(r1);r0=(t1)&0xffffff;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+1)&0xffffff;a=(i64)(t2)<<32;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+1)&0xffffff;b=(i64)(t2)<<32;}
lc25bb=264;if(!lc25bb)goto L25bf;
L25bd:;{int t1=lim(a);u32 t2=r1;u32 t3=r4;int t4=Y[aty(t3)];r1=(r1+1)&0xffffff;r4=(r4+1)&0xffffff;X[tox(t2)]=t1;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r1;u32 t3=r4;int t4=Y[aty(t3)];r1=(r1+1)&0xffffff;r4=(r4+1)&0xffffff;X[tox(t2)]=t1;b=(i64)(t4)<<32;} E25bb:if(--lc25bb>0)goto L25bd;
L25bf:;{int t1=X[0x2d92];a=0;fz=fe=0;fv=0;y1=t1;}
{x0=416;}
{int t1=lim(a);x1=t1;}
{y0=512;}
{SPILL;S.flash(S.x0&0xffffff,S.x1&0xffffff);FILL;}
{int v=X[0x6];fc=v>>15&1;X[0x6]=sx(v&~0x8000);}
{int v=X[0x6];fc=v>>16&1;X[0x6]=sx(v&~0x10000);}
{int v=X[0x6];fc=v>>20&1;X[0x6]=sx(v|0x100000);}
{int v=X[0x6];fc=v>>9&1;X[0x6]=sx(v&~0x200);}
{int v=X[0x7];fc=v>>22&1;X[0x7]=sx(v&~0x400000);}
if(!fc)goto L25d8;
{bool c=(X[0x6]>>18&1)==0;if(c)goto L25d8;}
{int t1=X[0x2d92];b=(i64)(t1)<<32;}
{{u64 q=((i64)4096<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{int t1=X[0x742];a=(i64)(t1)<<32;}
{{u64 q=b;fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0)goto L25d9;
L25d8:;SPILL;return;
L25d9:;{int t1=X[0x742];a=(i64)(t1)<<32;}
{{u64 q=((i64)4096<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{b=0;fz=fe=0;fv=0;y0=6400;}
{int t1=sx(a>>32);y1=t1;}
{r0=(9712)&0xffffff;}
{int t1=lim(b);X[0x6d2]=t1;}
{int t1=lim(b);X[0x758]=t1;}
{SPILL;S.flash(0x210,0);FILL;}
goto L1bf4;
L2753:;{int t1=X[0x2d90];b=(i64)(t1)<<32;}
{int t1=X[0x2f1b];fz=fe=b;fv=0;r1=(t1)&0xffffff;}
if(fz==0)goto L2771;
{bool c=(X[0x6]>>17&1);if(c)goto L2765;}
{m1=(63)&0xffffff;}
{int t1=sx(r3);u32 t2=r1;r1=modu(r1,sx(1),0x3f);X[tox(t2)]=t1;}
{int v=X[0x8];fc=v>>23&1;X[0x8]=sx(v&~0x800000);}
{{i64 s=a;int n=10;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{int t1=sx(r0);set1(a,t1);}
{{i64 s=a;int n=10;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{int t1=sx(a>>32);u32 t2=r1;r1=modu(r1,sx(1),0x3f);X[tox(t2)]=t1;}
{int t1=sx(m6);m1=(t1)&0xffffff;}
{int v=X[0x3a];fc=v>>0&1;X[0x3a]=sx(v|0x1);}
{int t1=sx(r1);X[0x2f1b]=t1;}
L2765:;SPILL;return;
L2771:;{{u64 q=((i64)1024<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{int t1=sx(a>>32);b=0;fz=fe=0;fv=0;X[0x2d92]=t1;}
{int t1=sx(r3);X[0x2d90]=t1;}
{int t1=sx(a>>32);y1=t1;}
{int t1=lim(b);X[0x3a]=t1;}
{SPILL;S.flash(0x210,0);FILL;}
{r0=(7717)&0xffffff;}
{int t1=sx(r3);r4=(t1)&0xffffff;}
{x1=127;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+1)&0xffffff;a=(i64)(t2)<<32;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+1)&0xffffff;set1(a,(int)(a>>32)&(x1));fz=sx(a>>32);fv=0;b=(i64)(t2)<<32;}
lc2782=191;if(!lc2782)goto L2786;
L2784:;{int t1=lim(a);u32 t2=r4;u32 t3=r0;int t4=Y[aty(t3)];r4=(r4+1)&0xffffff;r0=(r0+1)&0xffffff;set1(b,(int)(b>>32)&(x1));fz=sx(b>>32);fv=0;X[tox(t2)]=t1;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r4;u32 t3=r0;int t4=Y[aty(t3)];r4=(r4+1)&0xffffff;r0=(r0+1)&0xffffff;set1(a,(int)(a>>32)&(x1));fz=sx(a>>32);fv=0;X[tox(t2)]=t1;b=(i64)(t4)<<32;} E2782:if(--lc2782>0)goto L2784;
L2786:;{int t1=X[0x6];set1(a,(int)(a>>32)&(x1));fz=sx(a>>32);fv=0;b=(i64)(t1)<<32;}
{x1=-1048576;}
{int t1=sx(a>>32);u32 t2=r4;r4=(r4+1)&0xffffff;set1(b,(int)(b>>32)|(x1));fz=sx(b>>32);fv=0;X[tox(t2)]=t1;}
{int t1=sx(b>>32);X[0x6]=t1;}
SPILL;return;
L27dc:;{int v=X[0x6];fc=v>>15&1;X[0x6]=sx(v|0x8000);}
{int t1=y0;b=((i64)y0<<32);X[0x2d91]=t1;}
{fz=fe=b;fv=0;r3=(11672)&0xffffff;}
{r0=(10214)&0xffffff;}
{y0=6400;}
goto L2753;
L289a:;{int t1=X[0x2d94];a=0;fz=fe=0;fv=0;r4=(t1)&0xffffff;}
{r1=(10240)&0xffffff;}
{int t1=lim(a);x0=t1;}
lc289f=176;if(!lc289f)goto L28a8;
L28a1:;{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+1)&0xffffff;set1(a,t2);}
{{i64 s=a;int n=16;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{int t1=sx(a>>32);u32 t2=r1;r1=(r1+1)&0xffffff;set1(a,(int)(a>>32)&(x0));fz=sx(a>>32);fv=0;X[tox(t2)]=t1;}
{{i64 s=a;int n=8;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{int t1=sx(a>>32);u32 t2=r1;r1=(r1+1)&0xffffff;set1(a,(int)(a>>32)&(x0));fz=sx(a>>32);fv=0;X[tox(t2)]=t1;}
{{i64 s=a;int n=8;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{int t1=sx(a>>32);u32 t2=r1;r1=(r1+1)&0xffffff;a=0;fz=fe=0;fv=0;X[tox(t2)]=t1;} E289f:if(--lc289f>0)goto L28a1;
L28a8:;{int t1=X[0x2d93];y1=t1;}
{int t1=X[0x2d92];a=(i64)(t1)<<32;}
{int t1=sx(r4);{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;X[0x2d94]=t1;}
if(fz==0)goto L28b5;
{y0=6656;}
{r0=(10421)&0xffffff;}
goto L1853;
L28b5:;{int t1=X[0x2d93];a=(i64)(t1)<<32;}
{{u64 q=((i64)1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{int t1=sx(a>>32);X[0x2d93]=t1;}
{set1(a,(int)(a>>32)&(31));fz=sx(a>>32);fv=0;}
if(fz!=0)goto L289a;
{int t1=X[0x2d92];b=0;fz=fe=0;fv=0;a=(i64)(t1)<<32;}
{{u64 q=((i64)1024<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{int t1=X[0x2d91];y0=t1;}
{int t1=lim(b);X[0x2d90]=t1;}
{bool c=(X[0x6]>>16&1);if(c)goto L25b0;}
{int v=X[0x6];fc=v>>20&1;X[0x6]=sx(v|0x100000);}
{int v=X[0x6];fc=v>>9&1;X[0x6]=sx(v&~0x200);}
goto L27dc;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.m0=m0;S.m1=m1;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;m0=S.m0;m1=S.m1;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_28ca(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 m0=S.m0;u32 m1=S.m1;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc28dd=0;
goto L28ca;
L92c:;{int t1=X[0x748];a=(i64)(t1)<<32;}
{{u64 q=((i64)64<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{{i64 s=a;int n=17;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{x1=164038;}
{int t1=sx(a>>32);x0=t1;}
{int t1=X[0x749];a=((i64)x1*x0<<9);fv=0;fz=fe=a;b=(i64)(t1)<<32;}
{{u64 q=((i64)64<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{{i64 s=b;int n=16;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{{u64 q=a;b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{int t1=sx(b>>32);X[0x2a]=t1;}
SPILL;return;
L28ca:;{y0=6400;}
{x1=0;}
{x0=72;}
{r0=(10456)&0xffffff;}
{b=0;fz=fe=0;fv=0;y1=4576;}
{SPILL;S.flash(S.x0&0xffffff,S.x1&0xffffff);FILL;}
L28d5:;{bool c=(X[0x6]>>10&1)==0;if(c)goto L28d5;}
{int v=X[0x6];fc=v>>10&1;X[0x6]=sx(v&~0x400);}
{r0=(10240)&0xffffff;}
{a=0;fz=fe=0;fv=0;r1=(1824)&0xffffff;}
{set1(a,127);}
lc28dd=72;if(!lc28dd)goto L28e3;
L28df:;{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;b=(i64)(t2)<<32;}
{int t1=X[atx(r1)];{u64 q=a;fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;y0=t1;}
if((fz!=0&&(fz<0)==fv)){b=((i64)y0<<32);}
{int t1=sx(b>>32);u32 t2=r1;r1=(r1+1)&0xffffff;X[tox(t2)]=t1;} E28dd:if(--lc28dd>0)goto L28df;
L28e3:;{int t1=X[0x757];a=(i64)(t1)<<32;}
{{u32 s=(a>>32)&0xffffff;int n=16;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;}
{int t1=sx(a>>32);x0=t1;}
{int t1=X[0x720];a=((i64)x0*x0<<9);fv=0;fz=fe=a;b=(i64)(t1)<<32;}
{{u64 q=((i64)2<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
{int t1=sx(a>>32);X[0x17]=t1;}
if((fz<0)==fv)goto L28f1;
{set1(b,2);}
{int t1=sx(b>>32);{u32 s=(b>>32)&0xffffff;int n=1;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;X[0x720]=t1;}
{int t1=sx(b>>32);X[0x759]=t1;}
L28f1:;goto L92c;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.r0=r0;S.r1=r1;S.m0=m0;S.m1=m1;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;r0=S.r0;r1=S.r1;m0=S.m0;m1=S.m1;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_28d8(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;u32 r0=S.r0;u32 r1=S.r1;u32 m0=S.m0;u32 m1=S.m1;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc28dd=0;
goto L28d8;
L92c:;{int t1=X[0x748];a=(i64)(t1)<<32;}
{{u64 q=((i64)64<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{{i64 s=a;int n=17;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{x1=164038;}
{int t1=sx(a>>32);x0=t1;}
{int t1=X[0x749];a=((i64)x1*x0<<9);fv=0;fz=fe=a;b=(i64)(t1)<<32;}
{{u64 q=((i64)64<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{{i64 s=b;int n=16;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{{u64 q=a;b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{int t1=sx(b>>32);X[0x2a]=t1;}
SPILL;return;
L28d8:;{r0=(10240)&0xffffff;}
{a=0;fz=fe=0;fv=0;r1=(1824)&0xffffff;}
{set1(a,127);}
lc28dd=72;if(!lc28dd)goto L28e3;
L28df:;{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;b=(i64)(t2)<<32;}
{int t1=X[atx(r1)];{u64 q=a;fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;y0=t1;}
if((fz!=0&&(fz<0)==fv)){b=((i64)y0<<32);}
{int t1=sx(b>>32);u32 t2=r1;r1=(r1+1)&0xffffff;X[tox(t2)]=t1;} E28dd:if(--lc28dd>0)goto L28df;
L28e3:;{int t1=X[0x757];a=(i64)(t1)<<32;}
{{u32 s=(a>>32)&0xffffff;int n=16;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;}
{int t1=sx(a>>32);x0=t1;}
{int t1=X[0x720];a=((i64)x0*x0<<9);fv=0;fz=fe=a;b=(i64)(t1)<<32;}
{{u64 q=((i64)2<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
{int t1=sx(a>>32);X[0x17]=t1;}
if((fz<0)==fv)goto L28f1;
{set1(b,2);}
{int t1=sx(b>>32);{u32 s=(b>>32)&0xffffff;int n=1;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;X[0x720]=t1;}
{int t1=sx(b>>32);X[0x759]=t1;}
L28f1:;goto L92c;
}
#undef SPILL
#undef FILL
#define SPILL S.y0=y0;S.y1=y1;S.r0=r0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL y0=S.y0;y1=S.y1;r0=S.r0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_28f2(State& S){
int y0=S.y0;int y1=S.y1;u32 r0=S.r0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
goto L28f2;
L1853:;SPILL;S.flash(0x210,0);return;
L28f2:;{bool c=(X[0x6]>>9&1)==0;if(c)goto L28f6;}
{int v=X[0x19];fc=v>>12&1;X[0x19]=sx(v|0x1000);}
SPILL;return;
L28f6:;{y1=4576;}
{y0=7168;}
{r0=(10494)&0xffffff;}
goto L1853;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_28fe(State& S){
i64 a=S.a;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
goto L28fe;
L1856:;SPILL;S.flash(S.x0&0xffffff,S.x1&0xffffff);return;
L28fe:;{r0=(1824)&0xffffff;}
{a=0;fz=fe=0;fv=0;y1=4576;}
{y0=512;}
{x0=72;}
{x1=0;}
{int t1=lim(a);X[0x19]=t1;}
goto L1856;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.m0=m0;S.m3=m3;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;m0=S.m0;m3=S.m3;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_290a(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 m0=S.m0;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
goto L290a;
L1853:;SPILL;S.flash(0x210,0);return;
L290a:;{x1=10563;}
{x0=10874;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r-0x7)&0xffffff;}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r-0x6)&0xffffff;}X[tox(t2)]=t1;}
{int t1=x1;u32 t2=r3;{u32&r=t2;r=(r-0x2)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r5;{u32&r=t1;r=(r+0x10)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{u32 t1=r5;{u32&r=t1;r=(r+0x11)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=lim(b);a=((i64)x0<<32);x1=t1;}
{set1(b,(int)(b>>32)|(x0));fz=sx(b>>32);fv=0;y0=512;}
{set1(b,(int)(b>>32)^(x0));fz=sx(b>>32);fv=0;}
{bool c=(sx(b>>32)>>9&1)==0;if(c)goto L291c;}
{{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{{u64 q=((i64)y0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
goto L291f;
L291c:;{b=a;}
{{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{int t1=sx(b>>32);u32 t2=r5;{u32&r=t2;r=(r+0x11)&0xffffff;}X[tox(t2)]=t1;}
L291f:;{b=((i64)x1<<32);x0=786432;}
{int t1=sx(a>>32);{u64 q=((i64)y0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;r0=(t1)&0xffffff;}
{int t1=sx(a>>32);u32 t2=r4;{u32&r=t2;r=(r+0x3)&0xffffff;}X[tox(t2)]=t1;}
{int t1=sx(b>>32);u32 t2=r5;{u32&r=t2;r=(r+0x10)&0xffffff;}X[tox(t2)]=t1;}
{int t1=X[atx(r4)];y1=t1;}
{int t1=Y[0x3a];a=(i64)(t1)<<32;}
{int t1=Y[0x3b];b=(i64)(t1)<<32;}
{int v=sx(r7);fc=v>>3&1;}
if(fc){a=b;}
{{i64 s=a;int n=16;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)y1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(12288)<<32;}
{int t1=X[0x2fc4];if(a>=b){b=a;fc=0;}else fc=1;a=(i64)(t1)<<32;}
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{int t1=x0;{u64 q=a;fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;X[tox(r4)]=t1;}
if((fz!=0&&(fz<0)==fv)){b=a;}
{a=0;fz=fe=0;fv=0;y0=49408;}
{int t1=sx(b>>32);y1=t1;}
{x0=8257536;}
{int t1=sx(r4);u32 t2=r0;{u32&r=t2;r=(r+0x100)&0xffffff;}Y[toy(t2)]=t1;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r+0x5)&0xffffff;}X[tox(t2)]=t1;}
{x0=524288;}
{int t1=Y[aty(r7)];b=0;fz=fe=0;fv=0;a=(i64)(t1)<<32;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x1=65536;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=lim(b);u32 t2=r4;{u32&r=t2;r=(r+0x4)&0xffffff;}X[tox(t2)]=t1;}
{int t1=lim(a);a=(i64)(t1)<<32;}
{{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{{u32 s=(a>>32)&0xffffff;int n=16;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;}
{int t1=lim(b);u32 t2=r4;{u32&r=t2;r=(r+0x7)&0xffffff;}X[tox(t2)]=t1;}
{int t1=sx(a>>32);u32 t2=r0;{u32&r=t2;r=(r+0x18)&0xffffff;}Y[toy(t2)]=t1;}
goto L1853;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.m0=m0;S.m3=m3;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;m0=S.m0;m3=S.m3;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_290a_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 m0=S.m0;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
goto L290a;
L1853:;SPILL;S.flash(0x210,0);return;
L290a:;{x1=10563;}
{x0=10874;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=modu(r,-sx(0x7),0x17);}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=modu(r,-sx(0x6),0x17);}X[tox(t2)]=t1;}
{int t1=x1;u32 t2=r3;{u32&r=t2;r=wrap(r,-0x2,0xf);}X[tox(t2)]=t1;}
{u32 t1=r5;{u32&r=t1;r=(r+0x10)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{u32 t1=r5;{u32&r=t1;r=(r+0x11)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=lim(b);a=((i64)x0<<32);x1=t1;}
{set1(b,(int)(b>>32)|(x0));fz=sx(b>>32);fv=0;y0=512;}
{set1(b,(int)(b>>32)^(x0));fz=sx(b>>32);fv=0;}
{bool c=(sx(b>>32)>>9&1)==0;if(c)goto L291c;}
{{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{{u64 q=((i64)y0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
goto L291f;
L291c:;{b=a;}
{{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{int t1=sx(b>>32);u32 t2=r5;{u32&r=t2;r=(r+0x11)&0xffffff;}X[tox(t2)]=t1;}
L291f:;{b=((i64)x1<<32);x0=786432;}
{int t1=sx(a>>32);{u64 q=((i64)y0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;r0=(t1)&0xffffff;}
{int t1=sx(a>>32);u32 t2=r4;{u32&r=t2;r=modu(r,sx(0x3),0x17);}X[tox(t2)]=t1;}
{int t1=sx(b>>32);u32 t2=r5;{u32&r=t2;r=(r+0x10)&0xffffff;}X[tox(t2)]=t1;}
{int t1=X[atx(r4)];y1=t1;}
{int t1=Y[0x3a];a=(i64)(t1)<<32;}
{int t1=Y[0x3b];b=(i64)(t1)<<32;}
{int v=sx(r7);fc=v>>3&1;}
if(fc){a=b;}
{{i64 s=a;int n=16;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)y1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(12288)<<32;}
{int t1=X[0x2fc4];if(a>=b){b=a;fc=0;}else fc=1;a=(i64)(t1)<<32;}
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{int t1=x0;{u64 q=a;fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;X[tox(r4)]=t1;}
if((fz!=0&&(fz<0)==fv)){b=a;}
{a=0;fz=fe=0;fv=0;y0=49408;}
{int t1=sx(b>>32);y1=t1;}
{x0=8257536;}
{int t1=sx(r4);u32 t2=r0;{u32&r=t2;r=modu(r,sx(0x100),0x17);}Y[toy(t2)]=t1;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=modu(r,sx(0x5),0x17);}X[tox(t2)]=t1;}
{x0=524288;}
{int t1=Y[aty(r7)];b=0;fz=fe=0;fv=0;a=(i64)(t1)<<32;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x1=65536;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=lim(b);u32 t2=r4;{u32&r=t2;r=modu(r,sx(0x4),0x17);}X[tox(t2)]=t1;}
{int t1=lim(a);a=(i64)(t1)<<32;}
{{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{{u32 s=(a>>32)&0xffffff;int n=16;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;}
{int t1=lim(b);u32 t2=r4;{u32&r=t2;r=modu(r,sx(0x7),0x17);}X[tox(t2)]=t1;}
{int t1=sx(a>>32);u32 t2=r0;{u32&r=t2;r=modu(r,sx(0x18),0x17);}Y[toy(t2)]=t1;}
goto L1853;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.m0=m0;S.m3=m3;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;m0=S.m0;m3=S.m3;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_290a_3(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 m0=S.m0;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
goto L290a;
L1853:;SPILL;S.flash(0x210,0);return;
L290a:;{x1=10563;}
{x0=10874;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r-0x7)&0xffffff;}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r-0x6)&0xffffff;}X[tox(t2)]=t1;}
{int t1=x1;u32 t2=r3;{u32&r=t2;r=wrap(r,-0x2,0xf);}X[tox(t2)]=t1;}
{u32 t1=r5;{u32&r=t1;r=(r+0x10)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{u32 t1=r5;{u32&r=t1;r=(r+0x11)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=lim(b);a=((i64)x0<<32);x1=t1;}
{set1(b,(int)(b>>32)|(x0));fz=sx(b>>32);fv=0;y0=512;}
{set1(b,(int)(b>>32)^(x0));fz=sx(b>>32);fv=0;}
{bool c=(sx(b>>32)>>9&1)==0;if(c)goto L291c;}
{{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{{u64 q=((i64)y0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
goto L291f;
L291c:;{b=a;}
{{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{int t1=sx(b>>32);u32 t2=r5;{u32&r=t2;r=(r+0x11)&0xffffff;}X[tox(t2)]=t1;}
L291f:;{b=((i64)x1<<32);x0=786432;}
{int t1=sx(a>>32);{u64 q=((i64)y0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;r0=(t1)&0xffffff;}
{int t1=sx(a>>32);u32 t2=r4;{u32&r=t2;r=(r+0x3)&0xffffff;}X[tox(t2)]=t1;}
{int t1=sx(b>>32);u32 t2=r5;{u32&r=t2;r=(r+0x10)&0xffffff;}X[tox(t2)]=t1;}
{int t1=X[atx(r4)];y1=t1;}
{int t1=Y[0x3a];a=(i64)(t1)<<32;}
{int t1=Y[0x3b];b=(i64)(t1)<<32;}
{int v=sx(r7);fc=v>>3&1;}
if(fc){a=b;}
{{i64 s=a;int n=16;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)y1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(12288)<<32;}
{int t1=X[0x2fc4];if(a>=b){b=a;fc=0;}else fc=1;a=(i64)(t1)<<32;}
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{int t1=x0;{u64 q=a;fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;X[tox(r4)]=t1;}
if((fz!=0&&(fz<0)==fv)){b=a;}
{a=0;fz=fe=0;fv=0;y0=49408;}
{int t1=sx(b>>32);y1=t1;}
{x0=8257536;}
{int t1=sx(r4);u32 t2=r0;{u32&r=t2;r=(r+0x100)&0xffffff;}Y[toy(t2)]=t1;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r+0x5)&0xffffff;}X[tox(t2)]=t1;}
{x0=524288;}
{int t1=Y[aty(r7)];b=0;fz=fe=0;fv=0;a=(i64)(t1)<<32;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x1=65536;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=lim(b);u32 t2=r4;{u32&r=t2;r=(r+0x4)&0xffffff;}X[tox(t2)]=t1;}
{int t1=lim(a);a=(i64)(t1)<<32;}
{{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{{u32 s=(a>>32)&0xffffff;int n=16;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;}
{int t1=lim(b);u32 t2=r4;{u32&r=t2;r=(r+0x7)&0xffffff;}X[tox(t2)]=t1;}
{int t1=sx(a>>32);u32 t2=r0;{u32&r=t2;r=(r+0x18)&0xffffff;}Y[toy(t2)]=t1;}
goto L1853;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.m0=m0;S.m3=m3;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;m0=S.m0;m3=S.m3;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_290a_4(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 m0=S.m0;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
goto L290a;
L1853:;SPILL;S.flash(0x210,0);return;
L290a:;{x1=10563;}
{x0=10874;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=wrap(r,-0x7,0x1f);}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=wrap(r,-0x6,0x1f);}X[tox(t2)]=t1;}
{int t1=x1;u32 t2=r3;{u32&r=t2;r=modu(r,-sx(0x2),0x17);}X[tox(t2)]=t1;}
{u32 t1=r5;{u32&r=t1;r=(r+0x10)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{u32 t1=r5;{u32&r=t1;r=(r+0x11)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=lim(b);a=((i64)x0<<32);x1=t1;}
{set1(b,(int)(b>>32)|(x0));fz=sx(b>>32);fv=0;y0=512;}
{set1(b,(int)(b>>32)^(x0));fz=sx(b>>32);fv=0;}
{bool c=(sx(b>>32)>>9&1)==0;if(c)goto L291c;}
{{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{{u64 q=((i64)y0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
goto L291f;
L291c:;{b=a;}
{{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{int t1=sx(b>>32);u32 t2=r5;{u32&r=t2;r=(r+0x11)&0xffffff;}X[tox(t2)]=t1;}
L291f:;{b=((i64)x1<<32);x0=786432;}
{int t1=sx(a>>32);{u64 q=((i64)y0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;r0=(t1)&0xffffff;}
{int t1=sx(a>>32);u32 t2=r4;{u32&r=t2;r=wrap(r,0x3,0x1f);}X[tox(t2)]=t1;}
{int t1=sx(b>>32);u32 t2=r5;{u32&r=t2;r=(r+0x10)&0xffffff;}X[tox(t2)]=t1;}
{int t1=X[atx(r4)];y1=t1;}
{int t1=Y[0x3a];a=(i64)(t1)<<32;}
{int t1=Y[0x3b];b=(i64)(t1)<<32;}
{int v=sx(r7);fc=v>>3&1;}
if(fc){a=b;}
{{i64 s=a;int n=16;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)y1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(12288)<<32;}
{int t1=X[0x2fc4];if(a>=b){b=a;fc=0;}else fc=1;a=(i64)(t1)<<32;}
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{int t1=x0;{u64 q=a;fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;X[tox(r4)]=t1;}
if((fz!=0&&(fz<0)==fv)){b=a;}
{a=0;fz=fe=0;fv=0;y0=49408;}
{int t1=sx(b>>32);y1=t1;}
{x0=8257536;}
{int t1=sx(r4);u32 t2=r0;{u32&r=t2;r=wrap(r,0x100,0x1f);}Y[toy(t2)]=t1;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=wrap(r,0x5,0x1f);}X[tox(t2)]=t1;}
{x0=524288;}
{int t1=Y[aty(r7)];b=0;fz=fe=0;fv=0;a=(i64)(t1)<<32;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x1=65536;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=lim(b);u32 t2=r4;{u32&r=t2;r=wrap(r,0x4,0x1f);}X[tox(t2)]=t1;}
{int t1=lim(a);a=(i64)(t1)<<32;}
{{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{{u32 s=(a>>32)&0xffffff;int n=16;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;}
{int t1=lim(b);u32 t2=r4;{u32&r=t2;r=wrap(r,0x7,0x1f);}X[tox(t2)]=t1;}
{int t1=sx(a>>32);u32 t2=r0;{u32&r=t2;r=wrap(r,0x18,0x1f);}Y[toy(t2)]=t1;}
goto L1853;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.m0=m0;S.m3=m3;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;m0=S.m0;m3=S.m3;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_290a_5(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 m0=S.m0;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
goto L290a;
L1853:;SPILL;S.flash(0x210,0);return;
L290a:;{x1=10563;}
{x0=10874;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r-0x7)&0xffffff;}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r-0x6)&0xffffff;}X[tox(t2)]=t1;}
{int t1=x1;u32 t2=r3;{u32&r=t2;r=modu(r,-sx(0x2),0x17);}X[tox(t2)]=t1;}
{u32 t1=r5;{u32&r=t1;r=(r+0x10)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{u32 t1=r5;{u32&r=t1;r=(r+0x11)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=lim(b);a=((i64)x0<<32);x1=t1;}
{set1(b,(int)(b>>32)|(x0));fz=sx(b>>32);fv=0;y0=512;}
{set1(b,(int)(b>>32)^(x0));fz=sx(b>>32);fv=0;}
{bool c=(sx(b>>32)>>9&1)==0;if(c)goto L291c;}
{{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{{u64 q=((i64)y0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
goto L291f;
L291c:;{b=a;}
{{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{int t1=sx(b>>32);u32 t2=r5;{u32&r=t2;r=(r+0x11)&0xffffff;}X[tox(t2)]=t1;}
L291f:;{b=((i64)x1<<32);x0=786432;}
{int t1=sx(a>>32);{u64 q=((i64)y0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;r0=(t1)&0xffffff;}
{int t1=sx(a>>32);u32 t2=r4;{u32&r=t2;r=(r+0x3)&0xffffff;}X[tox(t2)]=t1;}
{int t1=sx(b>>32);u32 t2=r5;{u32&r=t2;r=(r+0x10)&0xffffff;}X[tox(t2)]=t1;}
{int t1=X[atx(r4)];y1=t1;}
{int t1=Y[0x3a];a=(i64)(t1)<<32;}
{int t1=Y[0x3b];b=(i64)(t1)<<32;}
{int v=sx(r7);fc=v>>3&1;}
if(fc){a=b;}
{{i64 s=a;int n=16;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)y1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(12288)<<32;}
{int t1=X[0x2fc4];if(a>=b){b=a;fc=0;}else fc=1;a=(i64)(t1)<<32;}
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{int t1=x0;{u64 q=a;fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;X[tox(r4)]=t1;}
if((fz!=0&&(fz<0)==fv)){b=a;}
{a=0;fz=fe=0;fv=0;y0=49408;}
{int t1=sx(b>>32);y1=t1;}
{x0=8257536;}
{int t1=sx(r4);u32 t2=r0;{u32&r=t2;r=(r+0x100)&0xffffff;}Y[toy(t2)]=t1;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r+0x5)&0xffffff;}X[tox(t2)]=t1;}
{x0=524288;}
{int t1=Y[aty(r7)];b=0;fz=fe=0;fv=0;a=(i64)(t1)<<32;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x1=65536;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=lim(b);u32 t2=r4;{u32&r=t2;r=(r+0x4)&0xffffff;}X[tox(t2)]=t1;}
{int t1=lim(a);a=(i64)(t1)<<32;}
{{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{{u32 s=(a>>32)&0xffffff;int n=16;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;}
{int t1=lim(b);u32 t2=r4;{u32&r=t2;r=(r+0x7)&0xffffff;}X[tox(t2)]=t1;}
{int t1=sx(a>>32);u32 t2=r0;{u32&r=t2;r=(r+0x18)&0xffffff;}Y[toy(t2)]=t1;}
goto L1853;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.m0=m0;S.m3=m3;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;m0=S.m0;m3=S.m3;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_290a_6(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 m0=S.m0;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
goto L290a;
L1853:;SPILL;S.flash(0x210,0);return;
L290a:;{x1=10563;}
{x0=10874;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=wrap(r,-0x7,0xf);}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=wrap(r,-0x6,0xf);}X[tox(t2)]=t1;}
{int t1=x1;u32 t2=r3;{u32&r=t2;r=wrap(r,-0x2,0x7);}X[tox(t2)]=t1;}
{u32 t1=r5;{u32&r=t1;r=(r+0x10)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{u32 t1=r5;{u32&r=t1;r=(r+0x11)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=lim(b);a=((i64)x0<<32);x1=t1;}
{set1(b,(int)(b>>32)|(x0));fz=sx(b>>32);fv=0;y0=512;}
{set1(b,(int)(b>>32)^(x0));fz=sx(b>>32);fv=0;}
{bool c=(sx(b>>32)>>9&1)==0;if(c)goto L291c;}
{{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{{u64 q=((i64)y0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
goto L291f;
L291c:;{b=a;}
{{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{int t1=sx(b>>32);u32 t2=r5;{u32&r=t2;r=(r+0x11)&0xffffff;}X[tox(t2)]=t1;}
L291f:;{b=((i64)x1<<32);x0=786432;}
{int t1=sx(a>>32);{u64 q=((i64)y0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;r0=(t1)&0xffffff;}
{int t1=sx(a>>32);u32 t2=r4;{u32&r=t2;r=wrap(r,0x3,0xf);}X[tox(t2)]=t1;}
{int t1=sx(b>>32);u32 t2=r5;{u32&r=t2;r=(r+0x10)&0xffffff;}X[tox(t2)]=t1;}
{int t1=X[atx(r4)];y1=t1;}
{int t1=Y[0x3a];a=(i64)(t1)<<32;}
{int t1=Y[0x3b];b=(i64)(t1)<<32;}
{int v=sx(r7);fc=v>>3&1;}
if(fc){a=b;}
{{i64 s=a;int n=16;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)y1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(12288)<<32;}
{int t1=X[0x2fc4];if(a>=b){b=a;fc=0;}else fc=1;a=(i64)(t1)<<32;}
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{int t1=x0;{u64 q=a;fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;X[tox(r4)]=t1;}
if((fz!=0&&(fz<0)==fv)){b=a;}
{a=0;fz=fe=0;fv=0;y0=49408;}
{int t1=sx(b>>32);y1=t1;}
{x0=8257536;}
{int t1=sx(r4);u32 t2=r0;{u32&r=t2;r=wrap(r,0x100,0xf);}Y[toy(t2)]=t1;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=wrap(r,0x5,0xf);}X[tox(t2)]=t1;}
{x0=524288;}
{int t1=Y[aty(r7)];b=0;fz=fe=0;fv=0;a=(i64)(t1)<<32;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x1=65536;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=lim(b);u32 t2=r4;{u32&r=t2;r=wrap(r,0x4,0xf);}X[tox(t2)]=t1;}
{int t1=lim(a);a=(i64)(t1)<<32;}
{{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{{u32 s=(a>>32)&0xffffff;int n=16;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;}
{int t1=lim(b);u32 t2=r4;{u32&r=t2;r=wrap(r,0x7,0xf);}X[tox(t2)]=t1;}
{int t1=sx(a>>32);u32 t2=r0;{u32&r=t2;r=wrap(r,0x18,0xf);}Y[toy(t2)]=t1;}
goto L1853;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r3=r3;S.r4=r4;S.r7=r7;S.m1=m1;S.m3=m3;S.m4=m4;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r3=S.r3;r4=S.r4;r7=S.r7;m1=S.m1;m3=S.m3;m4=S.m4;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2943(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r3=S.r3;u32 r4=S.r4;u32 r7=S.r7;u32 m1=S.m1;u32 m3=S.m3;u32 m4=S.m4;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
goto L2943;
L1856:;SPILL;S.flash(S.x0&0xffffff,S.x1&0xffffff);return;
L2943:;{bool c=(X[0x7]>>0&1)==0;if(c)goto L29bd;}
{u32 t1=r4;{u32&r=t1;r=(r+0x4)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{fz=fe=b;fv=0;x1=10581;}
if(fz==0)goto L29bd;
{u32 t1=r4;{u32&r=t1;r=(r+0x4)&0xffffff;}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)13312<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)!=fv)goto L29bd;
{{u64 q=((i64)131072<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz!=0&&(fz<0)==fv))goto L29bd;
{x0=10686;}
{int t1=x1;u32 t2=r3;{u32&r=t2;r=(r-0x2)&0xffffff;}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r-0x7)&0xffffff;}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r-0x6)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r4;{u32&r=t1;r=(r+0x4)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;a=(i64)(t2)<<32;}
{bool c=(sx(b>>32)>>23&1)==0;if(c)goto L295c;}
{a=0;fz=fe=0;fv=0;b=(i64)(65536)<<32;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;{u32 s=(b>>32)&0xffffff;int n=1;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;x0=t2;}
goto L296e;
L295c:;{{u64 q=((i64)49820<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{{u64 q=b;fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x1=1966080;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x0=2847;}
if((fz!=0&&(fz<0)==fv)){a=((i64)x1<<32);}
{{i64 s=a;int n=16;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x0=43;}
{int t1=lim(a);a=0;fz=fe=0;fv=0;y0=t1;}
{int t1=sx(b>>32);{u32 s=(b>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;r1=(t1)&0xffffff;}
{{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;set1(a,2);}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+1)&0xffffff;x1=t2;}
{int t1=sx(b>>8);b=((i64)x1<<32);y0=t1;}
{int t1=Y[aty(r1)];fv=__builtin_sub_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;x1=t1;}
{fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;}
L296e:;{int v=x0;fc=v>>23&1;x0=sx(v^0x800000);}
{int t1=lim(b);u32 t2=r4;r4=(r4+1)&0xffffff;b=0;fz=fe=0;fv=0;Y[toy(t2)]=t1;}
{set1(b,12);}
{{u64 q=a;fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz!=0&&(fz<0)==fv)){b=a;}
{a=((i64)(x0&0xffffff)*(i64)(x0&0xffffff)<<9);fv=0;fz=fe=a;}
{{i64 s=a;int n=2;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u32 s=(b>>32)&0xffffff;int n=2;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;}
{{u32 s=(b>>32)&0xffffff;int n=2;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{{u64 q=((i64)60806<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{int t1=lim(a);u32 t2=r4;r4=(r4-1)&0xffffff;Y[toy(t2)]=t1;}
{int t1=sx(b>>32);u32 t2=r4;{u32&r=t2;r=(r+0x3)&0xffffff;}Y[toy(t2)]=t1;}
{int t1=X[atx(r4)];a=(i64)(t1)<<32;}
{u32 t1=r4;{u32&r=t1;r=(r+0x5)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{{u64 q=b;fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=4325376;}
{{u32 s=(a>>32)&0xffffff;int n=1;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;}
{set2(a,0);}
{int t1=sx(b>>32);{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x1=t1;}
if((fz<0)!=fv)goto L29bd;
{{u32 s=(b>>32)&0xffffff;int n=15;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;}
{u32 t1=r4;{u32&r=t1;r=(r+0x3)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{u32 t1=r4;{u32&r=t1;r=(r+0x6)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{u32 t1=r4;{u32&r=t1;r=(r+0x4)&0xffffff;}int t2=Y[aty(t1)];y0=t2;}
{int t1=sx(a>>32);u32 t2=r4;{u32&r=t2;r=(r+0x6)&0xffffff;}X[tox(t2)]=t1;}
{int t1=sx(b>>32);{u64 q=((i64)y0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;r0=(t1)&0xffffff;}
if((fz<0)!=fv)goto L29ab;
{u32 t1=r4;{u32&r=t1;r=(r+0x5)&0xffffff;}int t2=Y[aty(t1)];y1=t2;}
{bool c=(y1>>9&1)==0;if(c)goto L29b5;}
{u32 t1=r4;{u32&r=t1;r=(r+0x5)&0xffffff;}int t2=Y[aty(t1)];x0=t2;}
{int t1=sx(a>>32);{u64 q=((i64)y0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;y1=t1;}
if(fz==0)goto L29a0;
{b=0;fz=fe=0;fv=0;a=(i64)(264)<<32;}
{u32 t1=r4;{u32&r=t1;r=(r+0x5)&0xffffff;}int t2=Y[aty(t1)];set1(b,t2);}
{{u32 s=(b>>32)&0xffffff;int n=15;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;}
{int t1=x1;{u64 q=b;fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t1;}
{{u32 s=(b>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;y0=33024;}
{u32 t1=r4;{u32&r=t1;r=(r+0x6)&0xffffff;}int t2=Y[aty(t1)];y1=t2;}
{int t1=lim(b);b=a;x1=t1;}
{{u32 s=(b>>32)&0xffffff;int n=15;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{int t1=sx(a>>32);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x0=t1;}
{int t1=y1;u32 t2=r4;{u32&r=t2;r=(r+0x6)&0xffffff;}X[tox(t2)]=t1;}
{int t1=sx(b>>32);u32 t2=r4;{u32&r=t2;r=(r+0x5)&0xffffff;}X[tox(t2)]=t1;}
goto L1856;
L29a0:;{u32 t1=r4;{u32&r=t1;r=(r+0x5)&0xffffff;}int t2=Y[aty(t1)];b=(i64)(t2)<<32;}
{set1(b,(int)(b>>32)&(511));fz=sx(b>>32);fv=0;}
{y0=33024;}
{int t1=sx(b>>32);a=((i64)x1<<32);x0=t1;}
{{u32 s=(b>>32)&0xffffff;int n=15;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x1=0;}
{int t1=sx(a>>32);u32 t2=r4;{u32&r=t2;r=(r+0x5)&0xffffff;}X[tox(t2)]=t1;}
goto L1856;
L29ab:;{x0=264;}
{int t1=sx(a>>32);a=((i64)x1<<32);y1=t1;}
{b=((i64)x0<<32);x1=0;}
{{u32 s=(b>>32)&0xffffff;int n=15;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;y0=33024;}
{int t1=sx(a>>32);u32 t2=r4;{u32&r=t2;r=(r+0x5)&0xffffff;}X[tox(t2)]=t1;}
goto L1856;
L29b5:;{a=0;fz=fe=0;fv=0;x0=10874;}
{x1=10685;}
{int t1=x1;u32 t2=r3;{u32&r=t2;r=(r-0x2)&0xffffff;}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r-0x7)&0xffffff;}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r-0x6)&0xffffff;}X[tox(t2)]=t1;}
{int t1=lim(a);u32 t2=r4;{u32&r=t2;r=(r+0x7)&0xffffff;}X[tox(t2)]=t1;}
L29bd:;SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r3=r3;S.r4=r4;S.r7=r7;S.m1=m1;S.m3=m3;S.m4=m4;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r3=S.r3;r4=S.r4;r7=S.r7;m1=S.m1;m3=S.m3;m4=S.m4;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2943_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r3=S.r3;u32 r4=S.r4;u32 r7=S.r7;u32 m1=S.m1;u32 m3=S.m3;u32 m4=S.m4;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
goto L2943;
L1856:;SPILL;S.flash(S.x0&0xffffff,S.x1&0xffffff);return;
L2943:;{bool c=(X[0x7]>>0&1)==0;if(c)goto L29bd;}
{u32 t1=r4;{u32&r=t1;r=modu(r,sx(0x4),0x17);}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{fz=fe=b;fv=0;x1=10581;}
if(fz==0)goto L29bd;
{u32 t1=r4;{u32&r=t1;r=modu(r,sx(0x4),0x17);}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)13312<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)!=fv)goto L29bd;
{{u64 q=((i64)131072<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz!=0&&(fz<0)==fv))goto L29bd;
{x0=10686;}
{int t1=x1;u32 t2=r3;{u32&r=t2;r=wrap(r,-0x2,0xf);}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=modu(r,-sx(0x7),0x17);}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=modu(r,-sx(0x6),0x17);}X[tox(t2)]=t1;}
{u32 t1=r4;{u32&r=t1;r=modu(r,sx(0x4),0x17);}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=wrap(r7,1,0x1f);a=(i64)(t2)<<32;}
{bool c=(sx(b>>32)>>23&1)==0;if(c)goto L295c;}
{a=0;fz=fe=0;fv=0;b=(i64)(65536)<<32;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=wrap(r7,1,0x1f);{u32 s=(b>>32)&0xffffff;int n=1;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;x0=t2;}
goto L296e;
L295c:;{{u64 q=((i64)49820<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{{u64 q=b;fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x1=1966080;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x0=2847;}
if((fz!=0&&(fz<0)==fv)){a=((i64)x1<<32);}
{{i64 s=a;int n=16;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x0=43;}
{int t1=lim(a);a=0;fz=fe=0;fv=0;y0=t1;}
{int t1=sx(b>>32);{u32 s=(b>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;r1=(t1)&0xffffff;}
{{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;set1(a,2);}
{u32 t1=r7;int t2=Y[aty(t1)];r7=wrap(r7,1,0x1f);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+1)&0xffffff;x1=t2;}
{int t1=sx(b>>8);b=((i64)x1<<32);y0=t1;}
{int t1=Y[aty(r1)];fv=__builtin_sub_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;x1=t1;}
{fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;}
L296e:;{int v=x0;fc=v>>23&1;x0=sx(v^0x800000);}
{int t1=lim(b);u32 t2=r4;r4=modu(r4,sx(1),0x17);b=0;fz=fe=0;fv=0;Y[toy(t2)]=t1;}
{set1(b,12);}
{{u64 q=a;fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz!=0&&(fz<0)==fv)){b=a;}
{a=((i64)(x0&0xffffff)*(i64)(x0&0xffffff)<<9);fv=0;fz=fe=a;}
{{i64 s=a;int n=2;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u32 s=(b>>32)&0xffffff;int n=2;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;}
{{u32 s=(b>>32)&0xffffff;int n=2;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{{u64 q=((i64)60806<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{int t1=lim(a);u32 t2=r4;r4=modu(r4,-sx(1),0x17);Y[toy(t2)]=t1;}
{int t1=sx(b>>32);u32 t2=r4;{u32&r=t2;r=modu(r,sx(0x3),0x17);}Y[toy(t2)]=t1;}
{int t1=X[atx(r4)];a=(i64)(t1)<<32;}
{u32 t1=r4;{u32&r=t1;r=modu(r,sx(0x5),0x17);}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{{u64 q=b;fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=4325376;}
{{u32 s=(a>>32)&0xffffff;int n=1;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;}
{set2(a,0);}
{int t1=sx(b>>32);{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x1=t1;}
if((fz<0)!=fv)goto L29bd;
{{u32 s=(b>>32)&0xffffff;int n=15;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;}
{u32 t1=r4;{u32&r=t1;r=modu(r,sx(0x3),0x17);}int t2=X[atx(t1)];x0=t2;}
{{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{u32 t1=r4;{u32&r=t1;r=modu(r,sx(0x6),0x17);}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{u32 t1=r4;{u32&r=t1;r=modu(r,sx(0x4),0x17);}int t2=Y[aty(t1)];y0=t2;}
{int t1=sx(a>>32);u32 t2=r4;{u32&r=t2;r=modu(r,sx(0x6),0x17);}X[tox(t2)]=t1;}
{int t1=sx(b>>32);{u64 q=((i64)y0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;r0=(t1)&0xffffff;}
if((fz<0)!=fv)goto L29ab;
{u32 t1=r4;{u32&r=t1;r=modu(r,sx(0x5),0x17);}int t2=Y[aty(t1)];y1=t2;}
{bool c=(y1>>9&1)==0;if(c)goto L29b5;}
{u32 t1=r4;{u32&r=t1;r=modu(r,sx(0x5),0x17);}int t2=Y[aty(t1)];x0=t2;}
{int t1=sx(a>>32);{u64 q=((i64)y0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;y1=t1;}
if(fz==0)goto L29a0;
{b=0;fz=fe=0;fv=0;a=(i64)(264)<<32;}
{u32 t1=r4;{u32&r=t1;r=modu(r,sx(0x5),0x17);}int t2=Y[aty(t1)];set1(b,t2);}
{{u32 s=(b>>32)&0xffffff;int n=15;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;}
{int t1=x1;{u64 q=b;fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t1;}
{{u32 s=(b>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;y0=33024;}
{u32 t1=r4;{u32&r=t1;r=modu(r,sx(0x6),0x17);}int t2=Y[aty(t1)];y1=t2;}
{int t1=lim(b);b=a;x1=t1;}
{{u32 s=(b>>32)&0xffffff;int n=15;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{int t1=sx(a>>32);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x0=t1;}
{int t1=y1;u32 t2=r4;{u32&r=t2;r=modu(r,sx(0x6),0x17);}X[tox(t2)]=t1;}
{int t1=sx(b>>32);u32 t2=r4;{u32&r=t2;r=modu(r,sx(0x5),0x17);}X[tox(t2)]=t1;}
goto L1856;
L29a0:;{u32 t1=r4;{u32&r=t1;r=modu(r,sx(0x5),0x17);}int t2=Y[aty(t1)];b=(i64)(t2)<<32;}
{set1(b,(int)(b>>32)&(511));fz=sx(b>>32);fv=0;}
{y0=33024;}
{int t1=sx(b>>32);a=((i64)x1<<32);x0=t1;}
{{u32 s=(b>>32)&0xffffff;int n=15;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x1=0;}
{int t1=sx(a>>32);u32 t2=r4;{u32&r=t2;r=modu(r,sx(0x5),0x17);}X[tox(t2)]=t1;}
goto L1856;
L29ab:;{x0=264;}
{int t1=sx(a>>32);a=((i64)x1<<32);y1=t1;}
{b=((i64)x0<<32);x1=0;}
{{u32 s=(b>>32)&0xffffff;int n=15;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;y0=33024;}
{int t1=sx(a>>32);u32 t2=r4;{u32&r=t2;r=modu(r,sx(0x5),0x17);}X[tox(t2)]=t1;}
goto L1856;
L29b5:;{a=0;fz=fe=0;fv=0;x0=10874;}
{x1=10685;}
{int t1=x1;u32 t2=r3;{u32&r=t2;r=wrap(r,-0x2,0xf);}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=modu(r,-sx(0x7),0x17);}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=modu(r,-sx(0x6),0x17);}X[tox(t2)]=t1;}
{int t1=lim(a);u32 t2=r4;{u32&r=t2;r=modu(r,sx(0x7),0x17);}X[tox(t2)]=t1;}
L29bd:;SPILL;return;
}
#undef SPILL
#undef FILL
}
