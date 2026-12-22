// SPDX-License-Identifier: GPL-3.0-or-later
// The Biofield's synthesis program, partly translated from an instrument's DSP code. Written by a tool, never edited by hand.
#include "vault_biofield_core.hpp"
namespace biofield {
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n2=n2;S.n3=n3;S.n4=n4;S.n5=n5;S.n7=n7;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n2=S.n2;n3=S.n3;n4=S.n4;n5=S.n5;n7=S.n7;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_658(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n2=S.n2;u32 n3=S.n3;u32 n4=S.n4;u32 n5=S.n5;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc66d=0;int lc66f=0;int lc68b=0;int lc6a9=0;
{n4=(5)&0xffffff;}
{m7=(32799)&0xffffff;}
{n2=(2)&0xffffff;}
{m2=(32775)&0xffffff;}
{r4=(r4+1)&0xffffff;}
{m0=(23)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+1)&0xffffff;r1=(t2)&0xffffff;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+1)&0xffffff;r5=(t2)&0xffffff;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+n4)&0xffffff;r3=(t2)&0xffffff;}
{n7=(16)&0xffffff;}
{n3=(8)&0xffffff;}
{m3=(32783)&0xffffff;}
{int t1=X[0x4];y1=t1;}
{a=((i64)y1<<32);r7=(1344)&0xffffff;}
{n0=(3)&0xffffff;}
{int t1=sx(r4);r0=(t1)&0xffffff;}
{int t1=sx(m0);m4=(t1)&0xffffff;}
lc66d=2;if(!lc66d)goto L67a;
L66f:;lc66f=8;if(!lc66f)goto L679;
L671:;{int t1=sx(r0);r4=(t1)&0xffffff;}
{SPILL;S.call(r1,2);FILL;}
{u32 t1=r7;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r7=wrap(r7,1,0x1f);r0=modu(r0,sx(1),0x17);x0=t2;a=(i64)(t4)<<32;}
{u32 t1=r0;int t2=X[atx(t1)];r0=modu(r0,sx(1),0x17);{u64 q=((i64)y1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r1=(t2)&0xffffff;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=modu(r0,sx(n0),0x17);r5=(t2)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];r0=modu(r0,sx(n0),0x17);r4=(t2)&0xffffff;}
{u32 t1=r3;int t2=Y[aty(t1)];r3=wrap(r3,1,0xf);y0=t2;}
{int t1=sx(a>>32);y1=t1;} E66f:if(--lc66f>0)goto L671;
L679:;{r3=wrap(r3,-(int)n3,0xf);} E66d:if(--lc66d>0)goto L66f;
L67a:;{int t1=sx(m1);m2=(t1)&0xffffff;}
{int t1=sx(m1);m3=(t1)&0xffffff;}
{int t1=sx(m1);m4=(t1)&0xffffff;}
{int t1=sx(m1);m7=(t1)&0xffffff;}
{int t1=X[0x14];r7=(t1)&0xffffff;}
{n7=(190)&0xffffff;}
{r4=(8)&0xffffff;}
{n4=(9)&0xffffff;}
{int t1=X[0x12];r0=(t1)&0xffffff;}
{m0=(32775)&0xffffff;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+1)&0xffffff;b=0;fz=fe=0;fv=0;a=(i64)(t2)<<32;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+n4)&0xffffff;if(a>=b){b=a;fc=0;}else fc=1;y0=t2;}
{r7=(r7+n7)&0xffffff;}
{int t1=lim(b);a=b;y1=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;x0=t2;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;y0=t2;}
lc68b=3;if(!lc68b)goto L693;
L68d:;{int t1=lim(b);u32 t2=r0;r0=wrap(r0,1,0x7);b=0;fz=fe=0;fv=0;Y[toy(t2)]=t1;}
{int t1=lim(a);u32 t2=r0;r0=wrap(r0,1,0x7);a=((i64)x0<<32);Y[toy(t2)]=t1;}
{if(a>=b){b=a;fc=0;}else fc=1;}
{int t1=lim(b);a=b;y1=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;x0=t2;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;y0=t2;} E68b:if(--lc68b>0)goto L68d;
L693:;{{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{int t1=lim(b);u32 t2=r0;r0=wrap(r0,1,0x7);Y[toy(t2)]=t1;}
{u32 t1=r7;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r0;r7=(r7+1)&0xffffff;r0=wrap(r0,1,0x7);{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t2;Y[toy(t4)]=t3;}
if(fz!=0){SPILL;f_7e5(S);FILL;}
{r7=(r7+1)&0xffffff;}
{r4=(1344)&0xffffff;}
{m4=(32799)&0xffffff;}
{n4=(16)&0xffffff;}
{u32 t1=r7;int t2=X[atx(t1)];r7=(r7+1)&0xffffff;r3=(t2)&0xffffff;}
{u32 t1=r7;int t2=X[atx(t1)];r7=(r7+1)&0xffffff;n3=(t2)&0xffffff;}
{r2=(1408)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=wrap(r4,(int)n4,0x1f);r0=wrap(r0,1,0x7);x0=t2;y0=t4;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=wrap(r0,1,0x7);a=((i64)y0*x0<<9);fv=0;fz=fe=a;y0=t2;}
{u32 t1=r7;int t2=X[atx(t1)];r7=(r7+1)&0xffffff;r5=(t2)&0xffffff;}
{int t1=X[atx(r7)];n5=(t1)&0xffffff;}
{r7=(1424)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=wrap(r4,(int)n4,0x1f);r0=wrap(r0,1,0x7);b=((i64)y0*x0<<9);fv=0;fz=fe=b;x1=t2;y0=t4;}
lc6a9=16;if(!lc6a9)goto L6b8;
L6ab:;{u32 t1=r0;int t2=Y[aty(t1)];r0=wrap(r0,1,0x7);fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;y0=t2;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=wrap(r0,1,0x7);fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;y0=t2;}
{int t1=lim(a);u32 t2=r0;int t3=Y[aty(t2)];r0=wrap(r0,1,0x7);a=((i64)x1*x0<<9);fv=0;fz=fe=a;x1=t1;y1=t3;}
{{i64 s=a;int n=3;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+n3)&0xffffff;x0=t2;}
{int t1=lim(a);a=((i64)x1<<32);x1=t1;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=wrap(r0,1,0x7);fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;y0=t2;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r5=(r5+n5)&0xffffff;r0=wrap(r0,1,0x7);fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=wrap(r4,1,0x1f);r0=wrap(r0,1,0x7);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,0);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r4;int t2=X[atx(t1)];r4=wrap(r4,(int)n4,0x1f);fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;b=rnd(b,0);fz=fe=b;x0=t2;}
{int t1=lim(a);u32 t2=r7;u32 t3=r0;int t4=Y[aty(t3)];r7=(r7+1)&0xffffff;r0=wrap(r0,1,0x7);a=((i64)y0*x0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(b);u32 t2=r2;r2=(r2+1)&0xffffff;b=((i64)y0*x0<<9);fv=0;fz=fe=b;X[tox(t2)]=t1;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=wrap(r4,(int)n4,0x1f);r0=wrap(r0,1,0x7);x1=t2;y0=t4;} E6a9:if(--lc6a9>0)goto L6ab;
L6b8:;{int t1=sx(m1);m0=(t1)&0xffffff;}
{int t1=sx(m1);m4=(t1)&0xffffff;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n2=n2;S.n3=n3;S.n4=n4;S.n5=n5;S.n7=n7;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n2=S.n2;n3=S.n3;n4=S.n4;n5=S.n5;n7=S.n7;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_659(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n2=S.n2;u32 n3=S.n3;u32 n4=S.n4;u32 n5=S.n5;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc66d=0;int lc66f=0;int lc68b=0;int lc6a9=0;
{m7=(32799)&0xffffff;}
{n2=(2)&0xffffff;}
{m2=(32775)&0xffffff;}
{r4=(r4+1)&0xffffff;}
{m0=(23)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+1)&0xffffff;r1=(t2)&0xffffff;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+1)&0xffffff;r5=(t2)&0xffffff;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+n4)&0xffffff;r3=(t2)&0xffffff;}
{n7=(16)&0xffffff;}
{n3=(8)&0xffffff;}
{m3=(32783)&0xffffff;}
{int t1=X[0x4];y1=t1;}
{a=((i64)y1<<32);r7=(1344)&0xffffff;}
{n0=(3)&0xffffff;}
{int t1=sx(r4);r0=(t1)&0xffffff;}
{int t1=sx(m0);m4=(t1)&0xffffff;}
lc66d=2;if(!lc66d)goto L67a;
L66f:;lc66f=8;if(!lc66f)goto L679;
L671:;{int t1=sx(r0);r4=(t1)&0xffffff;}
{SPILL;S.call(r1,2);FILL;}
{u32 t1=r7;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r7=wrap(r7,1,0x1f);r0=modu(r0,sx(1),0x17);x0=t2;a=(i64)(t4)<<32;}
{u32 t1=r0;int t2=X[atx(t1)];r0=modu(r0,sx(1),0x17);{u64 q=((i64)y1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r1=(t2)&0xffffff;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=modu(r0,sx(n0),0x17);r5=(t2)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];r0=modu(r0,sx(n0),0x17);r4=(t2)&0xffffff;}
{u32 t1=r3;int t2=Y[aty(t1)];r3=wrap(r3,1,0xf);y0=t2;}
{int t1=sx(a>>32);y1=t1;} E66f:if(--lc66f>0)goto L671;
L679:;{r3=wrap(r3,-(int)n3,0xf);} E66d:if(--lc66d>0)goto L66f;
L67a:;{int t1=sx(m1);m2=(t1)&0xffffff;}
{int t1=sx(m1);m3=(t1)&0xffffff;}
{int t1=sx(m1);m4=(t1)&0xffffff;}
{int t1=sx(m1);m7=(t1)&0xffffff;}
{int t1=X[0x14];r7=(t1)&0xffffff;}
{n7=(190)&0xffffff;}
{r4=(8)&0xffffff;}
{n4=(9)&0xffffff;}
{int t1=X[0x12];r0=(t1)&0xffffff;}
{m0=(32775)&0xffffff;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+1)&0xffffff;b=0;fz=fe=0;fv=0;a=(i64)(t2)<<32;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+n4)&0xffffff;if(a>=b){b=a;fc=0;}else fc=1;y0=t2;}
{r7=(r7+n7)&0xffffff;}
{int t1=lim(b);a=b;y1=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;x0=t2;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;y0=t2;}
lc68b=3;if(!lc68b)goto L693;
L68d:;{int t1=lim(b);u32 t2=r0;r0=wrap(r0,1,0x7);b=0;fz=fe=0;fv=0;Y[toy(t2)]=t1;}
{int t1=lim(a);u32 t2=r0;r0=wrap(r0,1,0x7);a=((i64)x0<<32);Y[toy(t2)]=t1;}
{if(a>=b){b=a;fc=0;}else fc=1;}
{int t1=lim(b);a=b;y1=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;x0=t2;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;y0=t2;} E68b:if(--lc68b>0)goto L68d;
L693:;{{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{int t1=lim(b);u32 t2=r0;r0=wrap(r0,1,0x7);Y[toy(t2)]=t1;}
{u32 t1=r7;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r0;r7=(r7+1)&0xffffff;r0=wrap(r0,1,0x7);{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t2;Y[toy(t4)]=t3;}
if(fz!=0){SPILL;f_7e5(S);FILL;}
{r7=(r7+1)&0xffffff;}
{r4=(1344)&0xffffff;}
{m4=(32799)&0xffffff;}
{n4=(16)&0xffffff;}
{u32 t1=r7;int t2=X[atx(t1)];r7=(r7+1)&0xffffff;r3=(t2)&0xffffff;}
{u32 t1=r7;int t2=X[atx(t1)];r7=(r7+1)&0xffffff;n3=(t2)&0xffffff;}
{r2=(1408)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=wrap(r4,(int)n4,0x1f);r0=wrap(r0,1,0x7);x0=t2;y0=t4;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=wrap(r0,1,0x7);a=((i64)y0*x0<<9);fv=0;fz=fe=a;y0=t2;}
{u32 t1=r7;int t2=X[atx(t1)];r7=(r7+1)&0xffffff;r5=(t2)&0xffffff;}
{int t1=X[atx(r7)];n5=(t1)&0xffffff;}
{r7=(1424)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=wrap(r4,(int)n4,0x1f);r0=wrap(r0,1,0x7);b=((i64)y0*x0<<9);fv=0;fz=fe=b;x1=t2;y0=t4;}
lc6a9=16;if(!lc6a9)goto L6b8;
L6ab:;{u32 t1=r0;int t2=Y[aty(t1)];r0=wrap(r0,1,0x7);fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;y0=t2;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=wrap(r0,1,0x7);fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;y0=t2;}
{int t1=lim(a);u32 t2=r0;int t3=Y[aty(t2)];r0=wrap(r0,1,0x7);a=((i64)x1*x0<<9);fv=0;fz=fe=a;x1=t1;y1=t3;}
{{i64 s=a;int n=3;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+n3)&0xffffff;x0=t2;}
{int t1=lim(a);a=((i64)x1<<32);x1=t1;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=wrap(r0,1,0x7);fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;y0=t2;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r5=(r5+n5)&0xffffff;r0=wrap(r0,1,0x7);fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=wrap(r4,1,0x1f);r0=wrap(r0,1,0x7);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,0);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r4;int t2=X[atx(t1)];r4=wrap(r4,(int)n4,0x1f);fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;b=rnd(b,0);fz=fe=b;x0=t2;}
{int t1=lim(a);u32 t2=r7;u32 t3=r0;int t4=Y[aty(t3)];r7=(r7+1)&0xffffff;r0=wrap(r0,1,0x7);a=((i64)y0*x0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(b);u32 t2=r2;r2=(r2+1)&0xffffff;b=((i64)y0*x0<<9);fv=0;fz=fe=b;X[tox(t2)]=t1;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=wrap(r4,(int)n4,0x1f);r0=wrap(r0,1,0x7);x1=t2;y0=t4;} E6a9:if(--lc6a9>0)goto L6ab;
L6b8:;{int t1=sx(m1);m0=(t1)&0xffffff;}
{int t1=sx(m1);m4=(t1)&0xffffff;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n3=n3;S.n4=n4;S.n5=n5;S.n7=n7;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n3=S.n3;n4=S.n4;n5=S.n5;n7=S.n7;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_660(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n3=S.n3;u32 n4=S.n4;u32 n5=S.n5;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc66d=0;int lc66f=0;int lc68b=0;int lc6a9=0;
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+1)&0xffffff;r1=(t2)&0xffffff;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+1)&0xffffff;r5=(t2)&0xffffff;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+n4)&0xffffff;r3=(t2)&0xffffff;}
{n7=(16)&0xffffff;}
{n3=(8)&0xffffff;}
{m3=(32783)&0xffffff;}
{int t1=X[0x4];y1=t1;}
{a=((i64)y1<<32);r7=(1344)&0xffffff;}
{n0=(3)&0xffffff;}
{int t1=sx(r4);r0=(t1)&0xffffff;}
{int t1=sx(m0);m4=(t1)&0xffffff;}
lc66d=2;if(!lc66d)goto L67a;
L66f:;lc66f=8;if(!lc66f)goto L679;
L671:;{int t1=sx(r0);r4=(t1)&0xffffff;}
{SPILL;S.call(r1,3);FILL;}
{u32 t1=r7;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r7=(r7+1)&0xffffff;r0=(r0+1)&0xffffff;x0=t2;a=(i64)(t4)<<32;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;{u64 q=((i64)y1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r1=(t2)&0xffffff;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+n0)&0xffffff;r5=(t2)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+n0)&0xffffff;r4=(t2)&0xffffff;}
{u32 t1=r3;int t2=Y[aty(t1)];r3=wrap(r3,1,0xf);y0=t2;}
{int t1=sx(a>>32);y1=t1;} E66f:if(--lc66f>0)goto L671;
L679:;{r3=wrap(r3,-(int)n3,0xf);} E66d:if(--lc66d>0)goto L66f;
L67a:;{int t1=sx(m1);m2=(t1)&0xffffff;}
{int t1=sx(m1);m3=(t1)&0xffffff;}
{int t1=sx(m1);m4=(t1)&0xffffff;}
{int t1=sx(m1);m7=(t1)&0xffffff;}
{int t1=X[0x14];r7=(t1)&0xffffff;}
{n7=(190)&0xffffff;}
{r4=(8)&0xffffff;}
{n4=(9)&0xffffff;}
{int t1=X[0x12];r0=(t1)&0xffffff;}
{m0=(32775)&0xffffff;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+1)&0xffffff;b=0;fz=fe=0;fv=0;a=(i64)(t2)<<32;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+n4)&0xffffff;if(a>=b){b=a;fc=0;}else fc=1;y0=t2;}
{r7=(r7+n7)&0xffffff;}
{int t1=lim(b);a=b;y1=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;x0=t2;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;y0=t2;}
lc68b=3;if(!lc68b)goto L693;
L68d:;{int t1=lim(b);u32 t2=r0;r0=wrap(r0,1,0x7);b=0;fz=fe=0;fv=0;Y[toy(t2)]=t1;}
{int t1=lim(a);u32 t2=r0;r0=wrap(r0,1,0x7);a=((i64)x0<<32);Y[toy(t2)]=t1;}
{if(a>=b){b=a;fc=0;}else fc=1;}
{int t1=lim(b);a=b;y1=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;x0=t2;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;y0=t2;} E68b:if(--lc68b>0)goto L68d;
L693:;{{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{int t1=lim(b);u32 t2=r0;r0=wrap(r0,1,0x7);Y[toy(t2)]=t1;}
{u32 t1=r7;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r0;r7=(r7+1)&0xffffff;r0=wrap(r0,1,0x7);{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t2;Y[toy(t4)]=t3;}
if(fz!=0){SPILL;f_7e5(S);FILL;}
{r7=(r7+1)&0xffffff;}
{r4=(1344)&0xffffff;}
{m4=(32799)&0xffffff;}
{n4=(16)&0xffffff;}
{u32 t1=r7;int t2=X[atx(t1)];r7=(r7+1)&0xffffff;r3=(t2)&0xffffff;}
{u32 t1=r7;int t2=X[atx(t1)];r7=(r7+1)&0xffffff;n3=(t2)&0xffffff;}
{r2=(1408)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=wrap(r4,(int)n4,0x1f);r0=wrap(r0,1,0x7);x0=t2;y0=t4;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=wrap(r0,1,0x7);a=((i64)y0*x0<<9);fv=0;fz=fe=a;y0=t2;}
{u32 t1=r7;int t2=X[atx(t1)];r7=(r7+1)&0xffffff;r5=(t2)&0xffffff;}
{int t1=X[atx(r7)];n5=(t1)&0xffffff;}
{r7=(1424)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=wrap(r4,(int)n4,0x1f);r0=wrap(r0,1,0x7);b=((i64)y0*x0<<9);fv=0;fz=fe=b;x1=t2;y0=t4;}
lc6a9=16;if(!lc6a9)goto L6b8;
L6ab:;{u32 t1=r0;int t2=Y[aty(t1)];r0=wrap(r0,1,0x7);fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;y0=t2;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=wrap(r0,1,0x7);fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;y0=t2;}
{int t1=lim(a);u32 t2=r0;int t3=Y[aty(t2)];r0=wrap(r0,1,0x7);a=((i64)x1*x0<<9);fv=0;fz=fe=a;x1=t1;y1=t3;}
{{i64 s=a;int n=3;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+n3)&0xffffff;x0=t2;}
{int t1=lim(a);a=((i64)x1<<32);x1=t1;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=wrap(r0,1,0x7);fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;y0=t2;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r5=(r5+n5)&0xffffff;r0=wrap(r0,1,0x7);fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=wrap(r4,1,0x1f);r0=wrap(r0,1,0x7);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,0);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r4;int t2=X[atx(t1)];r4=wrap(r4,(int)n4,0x1f);fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;b=rnd(b,0);fz=fe=b;x0=t2;}
{int t1=lim(a);u32 t2=r7;u32 t3=r0;int t4=Y[aty(t3)];r7=(r7+1)&0xffffff;r0=wrap(r0,1,0x7);a=((i64)y0*x0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(b);u32 t2=r2;r2=(r2+1)&0xffffff;b=((i64)y0*x0<<9);fv=0;fz=fe=b;X[tox(t2)]=t1;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=wrap(r4,(int)n4,0x1f);r0=wrap(r0,1,0x7);x1=t2;y0=t4;} E6a9:if(--lc6a9>0)goto L6ab;
L6b8:;{int t1=sx(m1);m0=(t1)&0xffffff;}
{int t1=sx(m1);m4=(t1)&0xffffff;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n3=n3;S.n4=n4;S.n5=n5;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n3=S.n3;n4=S.n4;n5=S.n5;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_6a0(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n3=S.n3;u32 n4=S.n4;u32 n5=S.n5;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc6a9=0;
{r2=(1408)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=(r4+n4)&0xffffff;r0=(r0+1)&0xffffff;x0=t2;y0=t4;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+1)&0xffffff;a=((i64)y0*x0<<9);fv=0;fz=fe=a;y0=t2;}
{u32 t1=r7;int t2=X[atx(t1)];r7=(r7+1)&0xffffff;r5=(t2)&0xffffff;}
{int t1=X[atx(r7)];n5=(t1)&0xffffff;}
{r7=(1424)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=(r4+n4)&0xffffff;r0=(r0+1)&0xffffff;b=((i64)y0*x0<<9);fv=0;fz=fe=b;x1=t2;y0=t4;}
lc6a9=16;if(!lc6a9)goto L6b8;
L6ab:;{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;y0=t2;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;y0=t2;}
{int t1=lim(a);u32 t2=r0;int t3=Y[aty(t2)];r0=(r0+1)&0xffffff;a=((i64)x1*x0<<9);fv=0;fz=fe=a;x1=t1;y1=t3;}
{{i64 s=a;int n=3;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+n3)&0xffffff;x0=t2;}
{int t1=lim(a);a=((i64)x1<<32);x1=t1;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;y0=t2;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r5=(r5+n5)&0xffffff;r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=(r4+1)&0xffffff;r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,0);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+n4)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;b=rnd(b,0);fz=fe=b;x0=t2;}
{int t1=lim(a);u32 t2=r7;u32 t3=r0;int t4=Y[aty(t3)];r7=(r7+1)&0xffffff;r0=(r0+1)&0xffffff;a=((i64)y0*x0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(b);u32 t2=r2;r2=(r2+1)&0xffffff;b=((i64)y0*x0<<9);fv=0;fz=fe=b;X[tox(t2)]=t1;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=(r4+n4)&0xffffff;r0=(r0+1)&0xffffff;x1=t2;y0=t4;} E6a9:if(--lc6a9>0)goto L6ab;
L6b8:;{int t1=sx(m1);m0=(t1)&0xffffff;}
{int t1=sx(m1);m4=(t1)&0xffffff;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r2=r2;S.r4=r4;S.r7=r7;S.n4=n4;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r2=S.r2;r4=S.r4;r7=S.r7;n4=S.n4;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_6b4(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r2=S.r2;u32 r4=S.r4;u32 r7=S.r7;u32 n4=S.n4;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+n4)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;b=rnd(b,0);fz=fe=b;x0=t2;}
{int t1=lim(a);u32 t2=r7;u32 t3=r0;int t4=Y[aty(t3)];r7=(r7+1)&0xffffff;r0=(r0+1)&0xffffff;a=((i64)y0*x0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(b);u32 t2=r2;r2=(r2+1)&0xffffff;b=((i64)y0*x0<<9);fv=0;fz=fe=b;X[tox(t2)]=t1;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=(r4+n4)&0xffffff;r0=(r0+1)&0xffffff;x1=t2;y0=t4;}
{int t1=sx(m1);m0=(t1)&0xffffff;}
{int t1=sx(m1);m4=(t1)&0xffffff;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n2=n2;S.n3=n3;S.n4=n4;S.n5=n5;S.n7=n7;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n2=S.n2;n3=S.n3;n4=S.n4;n5=S.n5;n7=S.n7;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_6bb(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n2=S.n2;u32 n3=S.n3;u32 n4=S.n4;u32 n5=S.n5;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc6dc=0;int lc6de=0;int lc6f9=0;int lc716=0;
{x0=1762;}
{x1=1736;}
{u32 t1=r4;{u32&r=t1;r=(r+0x8)&0xffffff;}r0=((int)t1)&0xffffff;}
{y0=256;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r+0x19)&0xffffff;}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r+0x1a)&0xffffff;}X[tox(t2)]=t1;}
{int t1=x1;u32 t2=r3;{u32&r=t2;r=(r-1)&0xffffff;}r3=t2;X[tox(t2)]=t1;}
{int t1=y0;Y[toy(r4)]=t1;}
{int t1=sx(r0);u32 t2=r4;{u32&r=t2;r=(r+0x5)&0xffffff;}X[tox(t2)]=t1;}
{n4=(5)&0xffffff;}
{m7=(47)&0xffffff;}
{n2=(2)&0xffffff;}
{m2=(32775)&0xffffff;}
{r4=(r4+1)&0xffffff;}
{m0=(32799)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+1)&0xffffff;r1=(t2)&0xffffff;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+1)&0xffffff;r5=(t2)&0xffffff;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+n4)&0xffffff;r3=(t2)&0xffffff;}
{n7=(16)&0xffffff;}
{n3=(8)&0xffffff;}
{m3=(23)&0xffffff;}
{int t1=X[0x4];y1=t1;}
{a=((i64)y1<<32);r7=(1344)&0xffffff;}
{n0=(3)&0xffffff;}
{int t1=sx(r4);r0=(t1)&0xffffff;}
{int t1=sx(m0);m4=(t1)&0xffffff;}
lc6dc=2;if(!lc6dc)goto L6e9;
L6de:;lc6de=8;if(!lc6de)goto L6e8;
L6e0:;{int t1=sx(r0);r4=(t1)&0xffffff;}
{SPILL;S.call(r1,4);FILL;}
{u32 t1=r7;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r7=modu(r7,sx(1),0x2f);r0=wrap(r0,1,0x1f);x0=t2;a=(i64)(t4)<<32;}
{u32 t1=r0;int t2=X[atx(t1)];r0=wrap(r0,1,0x1f);{u64 q=((i64)y1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r1=(t2)&0xffffff;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=wrap(r0,(int)n0,0x1f);r5=(t2)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];r0=wrap(r0,(int)n0,0x1f);r4=(t2)&0xffffff;}
{u32 t1=r3;int t2=Y[aty(t1)];r3=modu(r3,sx(1),0x17);y0=t2;}
{int t1=sx(a>>32);y1=t1;} E6de:if(--lc6de>0)goto L6e0;
L6e8:;{r3=modu(r3,-sx(n3),0x17);} E6dc:if(--lc6dc>0)goto L6de;
L6e9:;{int t1=sx(m1);m2=(t1)&0xffffff;}
{int t1=sx(m1);m3=(t1)&0xffffff;}
{int t1=sx(m1);m4=(t1)&0xffffff;}
{int t1=sx(m1);m7=(t1)&0xffffff;}
{int t1=X[0x14];r7=(t1)&0xffffff;}
{n7=(190)&0xffffff;}
{r4=(8)&0xffffff;}
{n4=(4)&0xffffff;}
{int t1=X[0x12];r0=(t1)&0xffffff;}
{m0=(9)&0xffffff;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+1)&0xffffff;b=0;fz=fe=0;fv=0;a=(i64)(t2)<<32;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+n4)&0xffffff;if(a>=b){b=a;fc=0;}else fc=1;y0=t2;}
{r7=(r7+n7)&0xffffff;}
{int t1=lim(b);a=b;y1=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;x0=t2;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+n4)&0xffffff;fv=__builtin_sub_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;y0=t2;}
lc6f9=4;if(!lc6f9)goto L701;
L6fb:;{int t1=lim(b);u32 t2=r0;r0=modu(r0,sx(1),0x9);b=0;fz=fe=0;fv=0;Y[toy(t2)]=t1;}
{int t1=lim(a);u32 t2=r0;r0=modu(r0,sx(1),0x9);a=((i64)x0<<32);Y[toy(t2)]=t1;}
{if(a>=b){b=a;fc=0;}else fc=1;}
{int t1=lim(b);a=b;y1=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;x0=t2;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;y0=t2;} E6f9:if(--lc6f9>0)goto L6fb;
L701:;{{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{int t1=lim(b);u32 t2=r0;r0=modu(r0,sx(1),0x9);Y[toy(t2)]=t1;}
{u32 t1=r7;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r0;r7=(r7+1)&0xffffff;r0=modu(r0,sx(1),0x9);{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t2;Y[toy(t4)]=t3;}
if(fz!=0){SPILL;f_7e5(S);FILL;}
{r7=(r7+1)&0xffffff;}
{r4=(1344)&0xffffff;}
{m4=(47)&0xffffff;}
{n4=(16)&0xffffff;}
{u32 t1=r7;int t2=X[atx(t1)];r7=(r7+1)&0xffffff;r3=(t2)&0xffffff;}
{u32 t1=r7;int t2=X[atx(t1)];r7=(r7+1)&0xffffff;n3=(t2)&0xffffff;}
{r2=(1408)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=modu(r4,sx(n4),0x2f);r0=modu(r0,sx(1),0x9);x0=t2;y0=t4;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=modu(r0,sx(1),0x9);a=((i64)y0*x0<<9);fv=0;fz=fe=a;y0=t2;}
{u32 t1=r7;int t2=X[atx(t1)];r7=(r7+1)&0xffffff;r5=(t2)&0xffffff;}
{int t1=X[atx(r7)];n5=(t1)&0xffffff;}
{r7=(1424)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=modu(r4,sx(n4),0x2f);r0=modu(r0,sx(1),0x9);b=((i64)y0*x0<<9);fv=0;fz=fe=b;x1=t2;y0=t4;}
lc716=16;if(!lc716)goto L727;
L718:;{u32 t1=r0;int t2=Y[aty(t1)];r0=modu(r0,sx(1),0x9);fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=modu(r4,sx(n4),0x2f);r0=modu(r0,sx(1),0x9);fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;x1=t2;y0=t4;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=modu(r0,sx(1),0x9);fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;y0=t2;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=modu(r0,sx(1),0x9);fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;y0=t2;}
{int t1=lim(a);u32 t2=r0;int t3=Y[aty(t2)];r0=modu(r0,sx(1),0x9);a=((i64)x1*x0<<9);fv=0;fz=fe=a;x1=t1;y1=t3;}
{{i64 s=a;int n=3;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+n3)&0xffffff;x0=t2;}
{int t1=lim(a);a=((i64)x1<<32);x1=t1;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=modu(r0,sx(1),0x9);fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;y0=t2;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r5=(r5+n5)&0xffffff;r0=modu(r0,sx(1),0x9);fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=modu(r4,sx(1),0x2f);r0=modu(r0,sx(1),0x9);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,0);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r4;int t2=X[atx(t1)];r4=modu(r4,sx(n4),0x2f);fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;b=rnd(b,0);fz=fe=b;x0=t2;}
{int t1=lim(a);u32 t2=r7;u32 t3=r0;int t4=Y[aty(t3)];r7=(r7+1)&0xffffff;r0=modu(r0,sx(1),0x9);a=((i64)y0*x0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(b);u32 t2=r2;r2=(r2+1)&0xffffff;b=((i64)y0*x0<<9);fv=0;fz=fe=b;X[tox(t2)]=t1;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=modu(r4,sx(n4),0x2f);r0=modu(r0,sx(1),0x9);x1=t2;y0=t4;} E716:if(--lc716>0)goto L718;
L727:;{int t1=sx(m1);m0=(t1)&0xffffff;}
{int t1=sx(m1);m4=(t1)&0xffffff;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n2=n2;S.n3=n3;S.n4=n4;S.n5=n5;S.n7=n7;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n2=S.n2;n3=S.n3;n4=S.n4;n5=S.n5;n7=S.n7;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_6c8(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n2=S.n2;u32 n3=S.n3;u32 n4=S.n4;u32 n5=S.n5;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc6dc=0;int lc6de=0;int lc6f9=0;int lc716=0;
{n4=(5)&0xffffff;}
{m7=(47)&0xffffff;}
{n2=(2)&0xffffff;}
{m2=(32775)&0xffffff;}
{r4=(r4+1)&0xffffff;}
{m0=(32799)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+1)&0xffffff;r1=(t2)&0xffffff;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+1)&0xffffff;r5=(t2)&0xffffff;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+n4)&0xffffff;r3=(t2)&0xffffff;}
{n7=(16)&0xffffff;}
{n3=(8)&0xffffff;}
{m3=(23)&0xffffff;}
{int t1=X[0x4];y1=t1;}
{a=((i64)y1<<32);r7=(1344)&0xffffff;}
{n0=(3)&0xffffff;}
{int t1=sx(r4);r0=(t1)&0xffffff;}
{int t1=sx(m0);m4=(t1)&0xffffff;}
lc6dc=2;if(!lc6dc)goto L6e9;
L6de:;lc6de=8;if(!lc6de)goto L6e8;
L6e0:;{int t1=sx(r0);r4=(t1)&0xffffff;}
{SPILL;S.call(r1,4);FILL;}
{u32 t1=r7;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r7=modu(r7,sx(1),0x2f);r0=wrap(r0,1,0x1f);x0=t2;a=(i64)(t4)<<32;}
{u32 t1=r0;int t2=X[atx(t1)];r0=wrap(r0,1,0x1f);{u64 q=((i64)y1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r1=(t2)&0xffffff;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=wrap(r0,(int)n0,0x1f);r5=(t2)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];r0=wrap(r0,(int)n0,0x1f);r4=(t2)&0xffffff;}
{u32 t1=r3;int t2=Y[aty(t1)];r3=modu(r3,sx(1),0x17);y0=t2;}
{int t1=sx(a>>32);y1=t1;} E6de:if(--lc6de>0)goto L6e0;
L6e8:;{r3=modu(r3,-sx(n3),0x17);} E6dc:if(--lc6dc>0)goto L6de;
L6e9:;{int t1=sx(m1);m2=(t1)&0xffffff;}
{int t1=sx(m1);m3=(t1)&0xffffff;}
{int t1=sx(m1);m4=(t1)&0xffffff;}
{int t1=sx(m1);m7=(t1)&0xffffff;}
{int t1=X[0x14];r7=(t1)&0xffffff;}
{n7=(190)&0xffffff;}
{r4=(8)&0xffffff;}
{n4=(4)&0xffffff;}
{int t1=X[0x12];r0=(t1)&0xffffff;}
{m0=(9)&0xffffff;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+1)&0xffffff;b=0;fz=fe=0;fv=0;a=(i64)(t2)<<32;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+n4)&0xffffff;if(a>=b){b=a;fc=0;}else fc=1;y0=t2;}
{r7=(r7+n7)&0xffffff;}
{int t1=lim(b);a=b;y1=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;x0=t2;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+n4)&0xffffff;fv=__builtin_sub_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;y0=t2;}
lc6f9=4;if(!lc6f9)goto L701;
L6fb:;{int t1=lim(b);u32 t2=r0;r0=modu(r0,sx(1),0x9);b=0;fz=fe=0;fv=0;Y[toy(t2)]=t1;}
{int t1=lim(a);u32 t2=r0;r0=modu(r0,sx(1),0x9);a=((i64)x0<<32);Y[toy(t2)]=t1;}
{if(a>=b){b=a;fc=0;}else fc=1;}
{int t1=lim(b);a=b;y1=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;x0=t2;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;y0=t2;} E6f9:if(--lc6f9>0)goto L6fb;
L701:;{{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{int t1=lim(b);u32 t2=r0;r0=modu(r0,sx(1),0x9);Y[toy(t2)]=t1;}
{u32 t1=r7;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r0;r7=(r7+1)&0xffffff;r0=modu(r0,sx(1),0x9);{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t2;Y[toy(t4)]=t3;}
if(fz!=0){SPILL;f_7e5(S);FILL;}
{r7=(r7+1)&0xffffff;}
{r4=(1344)&0xffffff;}
{m4=(47)&0xffffff;}
{n4=(16)&0xffffff;}
{u32 t1=r7;int t2=X[atx(t1)];r7=(r7+1)&0xffffff;r3=(t2)&0xffffff;}
{u32 t1=r7;int t2=X[atx(t1)];r7=(r7+1)&0xffffff;n3=(t2)&0xffffff;}
{r2=(1408)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=modu(r4,sx(n4),0x2f);r0=modu(r0,sx(1),0x9);x0=t2;y0=t4;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=modu(r0,sx(1),0x9);a=((i64)y0*x0<<9);fv=0;fz=fe=a;y0=t2;}
{u32 t1=r7;int t2=X[atx(t1)];r7=(r7+1)&0xffffff;r5=(t2)&0xffffff;}
{int t1=X[atx(r7)];n5=(t1)&0xffffff;}
{r7=(1424)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=modu(r4,sx(n4),0x2f);r0=modu(r0,sx(1),0x9);b=((i64)y0*x0<<9);fv=0;fz=fe=b;x1=t2;y0=t4;}
lc716=16;if(!lc716)goto L727;
L718:;{u32 t1=r0;int t2=Y[aty(t1)];r0=modu(r0,sx(1),0x9);fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=modu(r4,sx(n4),0x2f);r0=modu(r0,sx(1),0x9);fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;x1=t2;y0=t4;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=modu(r0,sx(1),0x9);fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;y0=t2;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=modu(r0,sx(1),0x9);fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;y0=t2;}
{int t1=lim(a);u32 t2=r0;int t3=Y[aty(t2)];r0=modu(r0,sx(1),0x9);a=((i64)x1*x0<<9);fv=0;fz=fe=a;x1=t1;y1=t3;}
{{i64 s=a;int n=3;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+n3)&0xffffff;x0=t2;}
{int t1=lim(a);a=((i64)x1<<32);x1=t1;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=modu(r0,sx(1),0x9);fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;y0=t2;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r5=(r5+n5)&0xffffff;r0=modu(r0,sx(1),0x9);fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=modu(r4,sx(1),0x2f);r0=modu(r0,sx(1),0x9);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,0);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r4;int t2=X[atx(t1)];r4=modu(r4,sx(n4),0x2f);fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;b=rnd(b,0);fz=fe=b;x0=t2;}
{int t1=lim(a);u32 t2=r7;u32 t3=r0;int t4=Y[aty(t3)];r7=(r7+1)&0xffffff;r0=modu(r0,sx(1),0x9);a=((i64)y0*x0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(b);u32 t2=r2;r2=(r2+1)&0xffffff;b=((i64)y0*x0<<9);fv=0;fz=fe=b;X[tox(t2)]=t1;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=modu(r4,sx(n4),0x2f);r0=modu(r0,sx(1),0x9);x1=t2;y0=t4;} E716:if(--lc716>0)goto L718;
L727:;{int t1=sx(m1);m0=(t1)&0xffffff;}
{int t1=sx(m1);m4=(t1)&0xffffff;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n3=n3;S.n4=n4;S.n5=n5;S.n7=n7;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n3=S.n3;n4=S.n4;n5=S.n5;n7=S.n7;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_6d2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n3=S.n3;u32 n4=S.n4;u32 n5=S.n5;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc6dc=0;int lc6de=0;int lc6f9=0;int lc716=0;
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+n4)&0xffffff;r3=(t2)&0xffffff;}
{n7=(16)&0xffffff;}
{n3=(8)&0xffffff;}
{m3=(23)&0xffffff;}
{int t1=X[0x4];y1=t1;}
{a=((i64)y1<<32);r7=(1344)&0xffffff;}
{n0=(3)&0xffffff;}
{int t1=sx(r4);r0=(t1)&0xffffff;}
{int t1=sx(m0);m4=(t1)&0xffffff;}
lc6dc=2;if(!lc6dc)goto L6e9;
L6de:;lc6de=8;if(!lc6de)goto L6e8;
L6e0:;{int t1=sx(r0);r4=(t1)&0xffffff;}
{SPILL;S.call(r1,5);FILL;}
{u32 t1=r7;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r7=(r7+1)&0xffffff;r0=(r0+1)&0xffffff;x0=t2;a=(i64)(t4)<<32;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;{u64 q=((i64)y1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r1=(t2)&0xffffff;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+n0)&0xffffff;r5=(t2)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+n0)&0xffffff;r4=(t2)&0xffffff;}
{u32 t1=r3;int t2=Y[aty(t1)];r3=modu(r3,sx(1),0x17);y0=t2;}
{int t1=sx(a>>32);y1=t1;} E6de:if(--lc6de>0)goto L6e0;
L6e8:;{r3=modu(r3,-sx(n3),0x17);} E6dc:if(--lc6dc>0)goto L6de;
L6e9:;{int t1=sx(m1);m2=(t1)&0xffffff;}
{int t1=sx(m1);m3=(t1)&0xffffff;}
{int t1=sx(m1);m4=(t1)&0xffffff;}
{int t1=sx(m1);m7=(t1)&0xffffff;}
{int t1=X[0x14];r7=(t1)&0xffffff;}
{n7=(190)&0xffffff;}
{r4=(8)&0xffffff;}
{n4=(4)&0xffffff;}
{int t1=X[0x12];r0=(t1)&0xffffff;}
{m0=(9)&0xffffff;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+1)&0xffffff;b=0;fz=fe=0;fv=0;a=(i64)(t2)<<32;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+n4)&0xffffff;if(a>=b){b=a;fc=0;}else fc=1;y0=t2;}
{r7=(r7+n7)&0xffffff;}
{int t1=lim(b);a=b;y1=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;x0=t2;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+n4)&0xffffff;fv=__builtin_sub_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;y0=t2;}
lc6f9=4;if(!lc6f9)goto L701;
L6fb:;{int t1=lim(b);u32 t2=r0;r0=modu(r0,sx(1),0x9);b=0;fz=fe=0;fv=0;Y[toy(t2)]=t1;}
{int t1=lim(a);u32 t2=r0;r0=modu(r0,sx(1),0x9);a=((i64)x0<<32);Y[toy(t2)]=t1;}
{if(a>=b){b=a;fc=0;}else fc=1;}
{int t1=lim(b);a=b;y1=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;x0=t2;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;y0=t2;} E6f9:if(--lc6f9>0)goto L6fb;
L701:;{{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{int t1=lim(b);u32 t2=r0;r0=modu(r0,sx(1),0x9);Y[toy(t2)]=t1;}
{u32 t1=r7;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r0;r7=(r7+1)&0xffffff;r0=modu(r0,sx(1),0x9);{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t2;Y[toy(t4)]=t3;}
if(fz!=0){SPILL;f_7e5(S);FILL;}
{r7=(r7+1)&0xffffff;}
{r4=(1344)&0xffffff;}
{m4=(47)&0xffffff;}
{n4=(16)&0xffffff;}
{u32 t1=r7;int t2=X[atx(t1)];r7=(r7+1)&0xffffff;r3=(t2)&0xffffff;}
{u32 t1=r7;int t2=X[atx(t1)];r7=(r7+1)&0xffffff;n3=(t2)&0xffffff;}
{r2=(1408)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=modu(r4,sx(n4),0x2f);r0=modu(r0,sx(1),0x9);x0=t2;y0=t4;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=modu(r0,sx(1),0x9);a=((i64)y0*x0<<9);fv=0;fz=fe=a;y0=t2;}
{u32 t1=r7;int t2=X[atx(t1)];r7=(r7+1)&0xffffff;r5=(t2)&0xffffff;}
{int t1=X[atx(r7)];n5=(t1)&0xffffff;}
{r7=(1424)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=modu(r4,sx(n4),0x2f);r0=modu(r0,sx(1),0x9);b=((i64)y0*x0<<9);fv=0;fz=fe=b;x1=t2;y0=t4;}
lc716=16;if(!lc716)goto L727;
L718:;{u32 t1=r0;int t2=Y[aty(t1)];r0=modu(r0,sx(1),0x9);fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=modu(r4,sx(n4),0x2f);r0=modu(r0,sx(1),0x9);fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;x1=t2;y0=t4;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=modu(r0,sx(1),0x9);fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;y0=t2;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=modu(r0,sx(1),0x9);fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;y0=t2;}
{int t1=lim(a);u32 t2=r0;int t3=Y[aty(t2)];r0=modu(r0,sx(1),0x9);a=((i64)x1*x0<<9);fv=0;fz=fe=a;x1=t1;y1=t3;}
{{i64 s=a;int n=3;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+n3)&0xffffff;x0=t2;}
{int t1=lim(a);a=((i64)x1<<32);x1=t1;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=modu(r0,sx(1),0x9);fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;y0=t2;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r5=(r5+n5)&0xffffff;r0=modu(r0,sx(1),0x9);fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=modu(r4,sx(1),0x2f);r0=modu(r0,sx(1),0x9);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,0);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r4;int t2=X[atx(t1)];r4=modu(r4,sx(n4),0x2f);fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;b=rnd(b,0);fz=fe=b;x0=t2;}
{int t1=lim(a);u32 t2=r7;u32 t3=r0;int t4=Y[aty(t3)];r7=(r7+1)&0xffffff;r0=modu(r0,sx(1),0x9);a=((i64)y0*x0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(b);u32 t2=r2;r2=(r2+1)&0xffffff;b=((i64)y0*x0<<9);fv=0;fz=fe=b;X[tox(t2)]=t1;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=modu(r4,sx(n4),0x2f);r0=modu(r0,sx(1),0x9);x1=t2;y0=t4;} E716:if(--lc716>0)goto L718;
L727:;{int t1=sx(m1);m0=(t1)&0xffffff;}
{int t1=sx(m1);m4=(t1)&0xffffff;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n3=n3;S.n4=n4;S.n5=n5;S.n7=n7;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n3=S.n3;n4=S.n4;n5=S.n5;n7=S.n7;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_6eb(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n3=S.n3;u32 n4=S.n4;u32 n5=S.n5;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc716=0;int lc6f9=0;
{int t1=sx(m1);m4=(t1)&0xffffff;}
{int t1=sx(m1);m7=(t1)&0xffffff;}
{int t1=X[0x14];r7=(t1)&0xffffff;}
{n7=(190)&0xffffff;}
{r4=(8)&0xffffff;}
{n4=(4)&0xffffff;}
{int t1=X[0x12];r0=(t1)&0xffffff;}
{m0=(9)&0xffffff;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+1)&0xffffff;b=0;fz=fe=0;fv=0;a=(i64)(t2)<<32;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+n4)&0xffffff;if(a>=b){b=a;fc=0;}else fc=1;y0=t2;}
{r7=(r7+n7)&0xffffff;}
{int t1=lim(b);a=b;y1=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;x0=t2;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+n4)&0xffffff;fv=__builtin_sub_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;y0=t2;}
lc6f9=4;if(!lc6f9)goto L701;
L6fb:;{int t1=lim(b);u32 t2=r0;r0=modu(r0,sx(1),0x9);b=0;fz=fe=0;fv=0;Y[toy(t2)]=t1;}
{int t1=lim(a);u32 t2=r0;r0=modu(r0,sx(1),0x9);a=((i64)x0<<32);Y[toy(t2)]=t1;}
{if(a>=b){b=a;fc=0;}else fc=1;}
{int t1=lim(b);a=b;y1=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;x0=t2;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;y0=t2;} E6f9:if(--lc6f9>0)goto L6fb;
L701:;{{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{int t1=lim(b);u32 t2=r0;r0=modu(r0,sx(1),0x9);Y[toy(t2)]=t1;}
{u32 t1=r7;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r0;r7=(r7+1)&0xffffff;r0=modu(r0,sx(1),0x9);{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t2;Y[toy(t4)]=t3;}
if(fz!=0){SPILL;f_7e5(S);FILL;}
{r7=(r7+1)&0xffffff;}
{r4=(1344)&0xffffff;}
{m4=(47)&0xffffff;}
{n4=(16)&0xffffff;}
{u32 t1=r7;int t2=X[atx(t1)];r7=(r7+1)&0xffffff;r3=(t2)&0xffffff;}
{u32 t1=r7;int t2=X[atx(t1)];r7=(r7+1)&0xffffff;n3=(t2)&0xffffff;}
{r2=(1408)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=modu(r4,sx(n4),0x2f);r0=modu(r0,sx(1),0x9);x0=t2;y0=t4;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=modu(r0,sx(1),0x9);a=((i64)y0*x0<<9);fv=0;fz=fe=a;y0=t2;}
{u32 t1=r7;int t2=X[atx(t1)];r7=(r7+1)&0xffffff;r5=(t2)&0xffffff;}
{int t1=X[atx(r7)];n5=(t1)&0xffffff;}
{r7=(1424)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=modu(r4,sx(n4),0x2f);r0=modu(r0,sx(1),0x9);b=((i64)y0*x0<<9);fv=0;fz=fe=b;x1=t2;y0=t4;}
lc716=16;if(!lc716)goto L727;
L718:;{u32 t1=r0;int t2=Y[aty(t1)];r0=modu(r0,sx(1),0x9);fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=modu(r4,sx(n4),0x2f);r0=modu(r0,sx(1),0x9);fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;x1=t2;y0=t4;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=modu(r0,sx(1),0x9);fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;y0=t2;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=modu(r0,sx(1),0x9);fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;y0=t2;}
{int t1=lim(a);u32 t2=r0;int t3=Y[aty(t2)];r0=modu(r0,sx(1),0x9);a=((i64)x1*x0<<9);fv=0;fz=fe=a;x1=t1;y1=t3;}
{{i64 s=a;int n=3;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+n3)&0xffffff;x0=t2;}
{int t1=lim(a);a=((i64)x1<<32);x1=t1;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=modu(r0,sx(1),0x9);fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;y0=t2;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r5=(r5+n5)&0xffffff;r0=modu(r0,sx(1),0x9);fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=modu(r4,sx(1),0x2f);r0=modu(r0,sx(1),0x9);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,0);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r4;int t2=X[atx(t1)];r4=modu(r4,sx(n4),0x2f);fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;b=rnd(b,0);fz=fe=b;x0=t2;}
{int t1=lim(a);u32 t2=r7;u32 t3=r0;int t4=Y[aty(t3)];r7=(r7+1)&0xffffff;r0=modu(r0,sx(1),0x9);a=((i64)y0*x0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(b);u32 t2=r2;r2=(r2+1)&0xffffff;b=((i64)y0*x0<<9);fv=0;fz=fe=b;X[tox(t2)]=t1;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=modu(r4,sx(n4),0x2f);r0=modu(r0,sx(1),0x9);x1=t2;y0=t4;} E716:if(--lc716>0)goto L718;
L727:;{int t1=sx(m1);m0=(t1)&0xffffff;}
{int t1=sx(m1);m4=(t1)&0xffffff;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n3=n3;S.n4=n4;S.n5=n5;S.n7=n7;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n3=S.n3;n4=S.n4;n5=S.n5;n7=S.n7;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_6ec(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n3=S.n3;u32 n4=S.n4;u32 n5=S.n5;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc716=0;int lc6f9=0;
{int t1=sx(m1);m7=(t1)&0xffffff;}
{int t1=X[0x14];r7=(t1)&0xffffff;}
{n7=(190)&0xffffff;}
{r4=(8)&0xffffff;}
{n4=(4)&0xffffff;}
{int t1=X[0x12];r0=(t1)&0xffffff;}
{m0=(9)&0xffffff;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+1)&0xffffff;b=0;fz=fe=0;fv=0;a=(i64)(t2)<<32;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+n4)&0xffffff;if(a>=b){b=a;fc=0;}else fc=1;y0=t2;}
{r7=(r7+n7)&0xffffff;}
{int t1=lim(b);a=b;y1=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;x0=t2;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+n4)&0xffffff;fv=__builtin_sub_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;y0=t2;}
lc6f9=4;if(!lc6f9)goto L701;
L6fb:;{int t1=lim(b);u32 t2=r0;r0=modu(r0,sx(1),0x9);b=0;fz=fe=0;fv=0;Y[toy(t2)]=t1;}
{int t1=lim(a);u32 t2=r0;r0=modu(r0,sx(1),0x9);a=((i64)x0<<32);Y[toy(t2)]=t1;}
{if(a>=b){b=a;fc=0;}else fc=1;}
{int t1=lim(b);a=b;y1=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;x0=t2;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;y0=t2;} E6f9:if(--lc6f9>0)goto L6fb;
L701:;{{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{int t1=lim(b);u32 t2=r0;r0=modu(r0,sx(1),0x9);Y[toy(t2)]=t1;}
{u32 t1=r7;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r0;r7=(r7+1)&0xffffff;r0=modu(r0,sx(1),0x9);{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t2;Y[toy(t4)]=t3;}
if(fz!=0){SPILL;f_7e5(S);FILL;}
{r7=(r7+1)&0xffffff;}
{r4=(1344)&0xffffff;}
{m4=(47)&0xffffff;}
{n4=(16)&0xffffff;}
{u32 t1=r7;int t2=X[atx(t1)];r7=(r7+1)&0xffffff;r3=(t2)&0xffffff;}
{u32 t1=r7;int t2=X[atx(t1)];r7=(r7+1)&0xffffff;n3=(t2)&0xffffff;}
{r2=(1408)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=modu(r4,sx(n4),0x2f);r0=modu(r0,sx(1),0x9);x0=t2;y0=t4;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=modu(r0,sx(1),0x9);a=((i64)y0*x0<<9);fv=0;fz=fe=a;y0=t2;}
{u32 t1=r7;int t2=X[atx(t1)];r7=(r7+1)&0xffffff;r5=(t2)&0xffffff;}
{int t1=X[atx(r7)];n5=(t1)&0xffffff;}
{r7=(1424)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=modu(r4,sx(n4),0x2f);r0=modu(r0,sx(1),0x9);b=((i64)y0*x0<<9);fv=0;fz=fe=b;x1=t2;y0=t4;}
lc716=16;if(!lc716)goto L727;
L718:;{u32 t1=r0;int t2=Y[aty(t1)];r0=modu(r0,sx(1),0x9);fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=modu(r4,sx(n4),0x2f);r0=modu(r0,sx(1),0x9);fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;x1=t2;y0=t4;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=modu(r0,sx(1),0x9);fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;y0=t2;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=modu(r0,sx(1),0x9);fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;y0=t2;}
{int t1=lim(a);u32 t2=r0;int t3=Y[aty(t2)];r0=modu(r0,sx(1),0x9);a=((i64)x1*x0<<9);fv=0;fz=fe=a;x1=t1;y1=t3;}
{{i64 s=a;int n=3;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+n3)&0xffffff;x0=t2;}
{int t1=lim(a);a=((i64)x1<<32);x1=t1;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=modu(r0,sx(1),0x9);fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;y0=t2;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r5=(r5+n5)&0xffffff;r0=modu(r0,sx(1),0x9);fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=modu(r4,sx(1),0x2f);r0=modu(r0,sx(1),0x9);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,0);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r4;int t2=X[atx(t1)];r4=modu(r4,sx(n4),0x2f);fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;b=rnd(b,0);fz=fe=b;x0=t2;}
{int t1=lim(a);u32 t2=r7;u32 t3=r0;int t4=Y[aty(t3)];r7=(r7+1)&0xffffff;r0=modu(r0,sx(1),0x9);a=((i64)y0*x0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(b);u32 t2=r2;r2=(r2+1)&0xffffff;b=((i64)y0*x0<<9);fv=0;fz=fe=b;X[tox(t2)]=t1;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=modu(r4,sx(n4),0x2f);r0=modu(r0,sx(1),0x9);x1=t2;y0=t4;} E716:if(--lc716>0)goto L718;
L727:;{int t1=sx(m1);m0=(t1)&0xffffff;}
{int t1=sx(m1);m4=(t1)&0xffffff;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n3=n3;S.n4=n4;S.n5=n5;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n3=S.n3;n4=S.n4;n5=S.n5;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_6f9(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n3=S.n3;u32 n4=S.n4;u32 n5=S.n5;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc716=0;int lc6f9=0;
lc6f9=4;if(!lc6f9)goto L701;
L6fb:;{int t1=lim(b);u32 t2=r0;r0=(r0+1)&0xffffff;b=0;fz=fe=0;fv=0;Y[toy(t2)]=t1;}
{int t1=lim(a);u32 t2=r0;r0=(r0+1)&0xffffff;a=((i64)x0<<32);Y[toy(t2)]=t1;}
{if(a>=b){b=a;fc=0;}else fc=1;}
{int t1=lim(b);a=b;y1=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;x0=t2;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;y0=t2;} E6f9:if(--lc6f9>0)goto L6fb;
L701:;{{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{int t1=lim(b);u32 t2=r0;r0=(r0+1)&0xffffff;Y[toy(t2)]=t1;}
{u32 t1=r7;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r0;r7=(r7+1)&0xffffff;r0=(r0+1)&0xffffff;{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t2;Y[toy(t4)]=t3;}
if(fz!=0){SPILL;f_7e5(S);FILL;}
{r7=(r7+1)&0xffffff;}
{r4=(1344)&0xffffff;}
{m4=(47)&0xffffff;}
{n4=(16)&0xffffff;}
{u32 t1=r7;int t2=X[atx(t1)];r7=(r7+1)&0xffffff;r3=(t2)&0xffffff;}
{u32 t1=r7;int t2=X[atx(t1)];r7=(r7+1)&0xffffff;n3=(t2)&0xffffff;}
{r2=(1408)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=modu(r4,sx(n4),0x2f);r0=(r0+1)&0xffffff;x0=t2;y0=t4;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+1)&0xffffff;a=((i64)y0*x0<<9);fv=0;fz=fe=a;y0=t2;}
{u32 t1=r7;int t2=X[atx(t1)];r7=(r7+1)&0xffffff;r5=(t2)&0xffffff;}
{int t1=X[atx(r7)];n5=(t1)&0xffffff;}
{r7=(1424)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=modu(r4,sx(n4),0x2f);r0=(r0+1)&0xffffff;b=((i64)y0*x0<<9);fv=0;fz=fe=b;x1=t2;y0=t4;}
lc716=16;if(!lc716)goto L727;
L718:;{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=modu(r4,sx(n4),0x2f);r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;x1=t2;y0=t4;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;y0=t2;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;y0=t2;}
{int t1=lim(a);u32 t2=r0;int t3=Y[aty(t2)];r0=(r0+1)&0xffffff;a=((i64)x1*x0<<9);fv=0;fz=fe=a;x1=t1;y1=t3;}
{{i64 s=a;int n=3;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+n3)&0xffffff;x0=t2;}
{int t1=lim(a);a=((i64)x1<<32);x1=t1;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;y0=t2;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r5=(r5+n5)&0xffffff;r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=modu(r4,sx(1),0x2f);r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,0);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r4;int t2=X[atx(t1)];r4=modu(r4,sx(n4),0x2f);fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;b=rnd(b,0);fz=fe=b;x0=t2;}
{int t1=lim(a);u32 t2=r7;u32 t3=r0;int t4=Y[aty(t3)];r7=(r7+1)&0xffffff;r0=(r0+1)&0xffffff;a=((i64)y0*x0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(b);u32 t2=r2;r2=(r2+1)&0xffffff;b=((i64)y0*x0<<9);fv=0;fz=fe=b;X[tox(t2)]=t1;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=modu(r4,sx(n4),0x2f);r0=(r0+1)&0xffffff;x1=t2;y0=t4;} E716:if(--lc716>0)goto L718;
L727:;{int t1=sx(m1);m0=(t1)&0xffffff;}
{int t1=sx(m1);m4=(t1)&0xffffff;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n3=n3;S.n4=n4;S.n5=n5;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n3=S.n3;n4=S.n4;n5=S.n5;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_700(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n3=S.n3;u32 n4=S.n4;u32 n5=S.n5;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc716=0;
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;y0=t2;}
{{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{int t1=lim(b);u32 t2=r0;r0=(r0+1)&0xffffff;Y[toy(t2)]=t1;}
{u32 t1=r7;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r0;r7=(r7+1)&0xffffff;r0=(r0+1)&0xffffff;{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t2;Y[toy(t4)]=t3;}
if(fz!=0){SPILL;f_7e5(S);FILL;}
{r7=(r7+1)&0xffffff;}
{r4=(1344)&0xffffff;}
{m4=(47)&0xffffff;}
{n4=(16)&0xffffff;}
{u32 t1=r7;int t2=X[atx(t1)];r7=(r7+1)&0xffffff;r3=(t2)&0xffffff;}
{u32 t1=r7;int t2=X[atx(t1)];r7=(r7+1)&0xffffff;n3=(t2)&0xffffff;}
{r2=(1408)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=modu(r4,sx(n4),0x2f);r0=(r0+1)&0xffffff;x0=t2;y0=t4;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+1)&0xffffff;a=((i64)y0*x0<<9);fv=0;fz=fe=a;y0=t2;}
{u32 t1=r7;int t2=X[atx(t1)];r7=(r7+1)&0xffffff;r5=(t2)&0xffffff;}
{int t1=X[atx(r7)];n5=(t1)&0xffffff;}
{r7=(1424)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=modu(r4,sx(n4),0x2f);r0=(r0+1)&0xffffff;b=((i64)y0*x0<<9);fv=0;fz=fe=b;x1=t2;y0=t4;}
lc716=16;if(!lc716)goto L727;
L718:;{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=modu(r4,sx(n4),0x2f);r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;x1=t2;y0=t4;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;y0=t2;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;y0=t2;}
{int t1=lim(a);u32 t2=r0;int t3=Y[aty(t2)];r0=(r0+1)&0xffffff;a=((i64)x1*x0<<9);fv=0;fz=fe=a;x1=t1;y1=t3;}
{{i64 s=a;int n=3;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+n3)&0xffffff;x0=t2;}
{int t1=lim(a);a=((i64)x1<<32);x1=t1;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;y0=t2;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r5=(r5+n5)&0xffffff;r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=modu(r4,sx(1),0x2f);r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,0);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r4;int t2=X[atx(t1)];r4=modu(r4,sx(n4),0x2f);fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;b=rnd(b,0);fz=fe=b;x0=t2;}
{int t1=lim(a);u32 t2=r7;u32 t3=r0;int t4=Y[aty(t3)];r7=(r7+1)&0xffffff;r0=(r0+1)&0xffffff;a=((i64)y0*x0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(b);u32 t2=r2;r2=(r2+1)&0xffffff;b=((i64)y0*x0<<9);fv=0;fz=fe=b;X[tox(t2)]=t1;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=modu(r4,sx(n4),0x2f);r0=(r0+1)&0xffffff;x1=t2;y0=t4;} E716:if(--lc716>0)goto L718;
L727:;{int t1=sx(m1);m0=(t1)&0xffffff;}
{int t1=sx(m1);m4=(t1)&0xffffff;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n3=n3;S.n4=n4;S.n5=n5;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n3=S.n3;n4=S.n4;n5=S.n5;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_709(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n3=S.n3;u32 n4=S.n4;u32 n5=S.n5;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc716=0;
{m4=(47)&0xffffff;}
{n4=(16)&0xffffff;}
{u32 t1=r7;int t2=X[atx(t1)];r7=(r7+1)&0xffffff;r3=(t2)&0xffffff;}
{u32 t1=r7;int t2=X[atx(t1)];r7=(r7+1)&0xffffff;n3=(t2)&0xffffff;}
{r2=(1408)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=modu(r4,sx(n4),0x2f);r0=(r0+1)&0xffffff;x0=t2;y0=t4;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+1)&0xffffff;a=((i64)y0*x0<<9);fv=0;fz=fe=a;y0=t2;}
{u32 t1=r7;int t2=X[atx(t1)];r7=(r7+1)&0xffffff;r5=(t2)&0xffffff;}
{int t1=X[atx(r7)];n5=(t1)&0xffffff;}
{r7=(1424)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=modu(r4,sx(n4),0x2f);r0=(r0+1)&0xffffff;b=((i64)y0*x0<<9);fv=0;fz=fe=b;x1=t2;y0=t4;}
lc716=16;if(!lc716)goto L727;
L718:;{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=modu(r4,sx(n4),0x2f);r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;x1=t2;y0=t4;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;y0=t2;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;y0=t2;}
{int t1=lim(a);u32 t2=r0;int t3=Y[aty(t2)];r0=(r0+1)&0xffffff;a=((i64)x1*x0<<9);fv=0;fz=fe=a;x1=t1;y1=t3;}
{{i64 s=a;int n=3;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+n3)&0xffffff;x0=t2;}
{int t1=lim(a);a=((i64)x1<<32);x1=t1;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;y0=t2;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r5=(r5+n5)&0xffffff;r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=modu(r4,sx(1),0x2f);r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,0);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r4;int t2=X[atx(t1)];r4=modu(r4,sx(n4),0x2f);fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;b=rnd(b,0);fz=fe=b;x0=t2;}
{int t1=lim(a);u32 t2=r7;u32 t3=r0;int t4=Y[aty(t3)];r7=(r7+1)&0xffffff;r0=(r0+1)&0xffffff;a=((i64)y0*x0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(b);u32 t2=r2;r2=(r2+1)&0xffffff;b=((i64)y0*x0<<9);fv=0;fz=fe=b;X[tox(t2)]=t1;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=modu(r4,sx(n4),0x2f);r0=(r0+1)&0xffffff;x1=t2;y0=t4;} E716:if(--lc716>0)goto L718;
L727:;{int t1=sx(m1);m0=(t1)&0xffffff;}
{int t1=sx(m1);m4=(t1)&0xffffff;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r2=r2;S.r4=r4;S.r5=r5;S.r7=r7;S.n4=n4;S.n5=n5;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r2=S.r2;r4=S.r4;r5=S.r5;r7=S.r7;n4=S.n4;n5=S.n5;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_720(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n4=S.n4;u32 n5=S.n5;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;y0=t2;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r5=(r5+n5)&0xffffff;r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x1=t2;y1=t4;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=(r4+1)&0xffffff;r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,0);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+n4)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;b=rnd(b,0);fz=fe=b;x0=t2;}
{int t1=lim(a);u32 t2=r7;u32 t3=r0;int t4=Y[aty(t3)];r7=(r7+1)&0xffffff;r0=(r0+1)&0xffffff;a=((i64)y0*x0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(b);u32 t2=r2;r2=(r2+1)&0xffffff;b=((i64)y0*x0<<9);fv=0;fz=fe=b;X[tox(t2)]=t1;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=(r4+n4)&0xffffff;r0=(r0+1)&0xffffff;x1=t2;y0=t4;}
{int t1=sx(m1);m0=(t1)&0xffffff;}
{int t1=sx(m1);m4=(t1)&0xffffff;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r2=r2;S.r4=r4;S.r7=r7;S.n4=n4;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r2=S.r2;r4=S.r4;r7=S.r7;n4=S.n4;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_722(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r2=S.r2;u32 r4=S.r4;u32 r7=S.r7;u32 n4=S.n4;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=(r4+1)&0xffffff;r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,0);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+n4)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;b=rnd(b,0);fz=fe=b;x0=t2;}
{int t1=lim(a);u32 t2=r7;u32 t3=r0;int t4=Y[aty(t3)];r7=(r7+1)&0xffffff;r0=(r0+1)&0xffffff;a=((i64)y0*x0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(b);u32 t2=r2;r2=(r2+1)&0xffffff;b=((i64)y0*x0<<9);fv=0;fz=fe=b;X[tox(t2)]=t1;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=(r4+n4)&0xffffff;r0=(r0+1)&0xffffff;x1=t2;y0=t4;}
{int t1=sx(m1);m0=(t1)&0xffffff;}
{int t1=sx(m1);m4=(t1)&0xffffff;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n2=n2;S.n3=n3;S.n4=n4;S.n5=n5;S.n7=n7;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n2=S.n2;n3=S.n3;n4=S.n4;n5=S.n5;n7=S.n7;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_72a(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n2=S.n2;u32 n3=S.n3;u32 n4=S.n4;u32 n5=S.n5;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc74b=0;int lc77d=0;
{x0=1871;}
{x1=1847;}
{u32 t1=r4;{u32&r=t1;r=(r+0x8)&0xffffff;}r0=((int)t1)&0xffffff;}
{y0=256;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r+0x9)&0xffffff;}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r+0xa)&0xffffff;}X[tox(t2)]=t1;}
{int t1=x1;u32 t2=r3;{u32&r=t2;r=(r-1)&0xffffff;}r3=t2;X[tox(t2)]=t1;}
{int t1=y0;Y[toy(r4)]=t1;}
{int t1=sx(r0);u32 t2=r4;{u32&r=t2;r=(r+0x5)&0xffffff;}X[tox(t2)]=t1;}
{n4=(5)&0xffffff;}
{n2=(2)&0xffffff;}
{m2=(32775)&0xffffff;}
{r4=(r4+1)&0xffffff;}
{m0=(32783)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+1)&0xffffff;r1=(t2)&0xffffff;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+1)&0xffffff;r5=(t2)&0xffffff;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+n4)&0xffffff;r3=(t2)&0xffffff;}
{n7=(1)&0xffffff;}
{n3=(1)&0xffffff;}
{m3=(32775)&0xffffff;}
{int t1=X[0x4];y1=t1;}
{a=((i64)y1<<32);r7=(1344)&0xffffff;}
{n0=(3)&0xffffff;}
{int t1=sx(r4);r0=(t1)&0xffffff;}
{int t1=sx(m0);m4=(t1)&0xffffff;}
lc74b=16;if(!lc74b)goto L754;
L74d:;{int t1=sx(r0);r4=(t1)&0xffffff;}
{SPILL;S.call(r1,6);FILL;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=wrap(r0,1,0xf);a=(i64)(t2)<<32;}
{u32 t1=r0;int t2=X[atx(t1)];r0=wrap(r0,1,0xf);{u64 q=((i64)y1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r1=(t2)&0xffffff;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=wrap(r0,(int)n0,0xf);r5=(t2)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];r0=wrap(r0,(int)n0,0xf);r4=(t2)&0xffffff;}
{int t1=sx(a>>32);y1=t1;} E74b:if(--lc74b>0)goto L74d;
L754:;{int t1=sx(m1);m2=(t1)&0xffffff;}
{int t1=sx(m1);m3=(t1)&0xffffff;}
{int t1=sx(m1);m4=(t1)&0xffffff;}
{int t1=X[0x14];r7=(t1)&0xffffff;}
{n7=(190)&0xffffff;}
{r4=(8)&0xffffff;}
{n4=(13)&0xffffff;}
{int t1=X[0x12];r0=(t1)&0xffffff;}
{m0=(32771)&0xffffff;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+1)&0xffffff;b=0;fz=fe=0;fv=0;a=(i64)(t2)<<32;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+n4)&0xffffff;if(a>=b){b=a;fc=0;}else fc=1;y0=t2;}
{r7=(r7+n7)&0xffffff;}
{int t1=lim(b);a=b;y1=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;x0=t2;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;y0=t2;}
{int t1=lim(b);u32 t2=r0;r0=wrap(r0,1,0x3);b=0;fz=fe=0;fv=0;Y[toy(t2)]=t1;}
{int t1=lim(a);u32 t2=r0;r0=wrap(r0,1,0x3);a=((i64)x0<<32);Y[toy(t2)]=t1;}
{if(a>=b){b=a;fc=0;}else fc=1;}
{int t1=lim(b);a=b;y1=t1;}
{fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;}
{fv=__builtin_sub_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;}
{{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{int t1=lim(b);u32 t2=r0;r0=wrap(r0,1,0x3);Y[toy(t2)]=t1;}
{u32 t1=r7;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r0;r7=(r7+1)&0xffffff;r0=wrap(r0,1,0x3);{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t2;Y[toy(t4)]=t3;}
if(fz!=0){SPILL;f_7e5(S);FILL;}
{r7=(r7+1)&0xffffff;}
{r4=(1344)&0xffffff;}
{u32 t1=r7;int t2=X[atx(t1)];r7=(r7+1)&0xffffff;r3=(t2)&0xffffff;}
{u32 t1=r7;int t2=X[atx(t1)];r7=(r7+1)&0xffffff;n3=(t2)&0xffffff;}
{u32 t1=r7;int t2=X[atx(t1)];r7=(r7+1)&0xffffff;r5=(t2)&0xffffff;}
{int t1=X[atx(r7)];n5=(t1)&0xffffff;}
{r7=(1408)&0xffffff;}
{r2=(1424)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=(r4+1)&0xffffff;r0=wrap(r0,1,0x3);x0=t2;y0=t4;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=wrap(r0,1,0x3);a=((i64)y0*x0<<9);fv=0;fz=fe=a;y0=t2;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=wrap(r0,1,0x3);b=((i64)y0*x0<<9);fv=0;fz=fe=b;y0=t2;}
lc77d=16;if(!lc77d)goto L785;
L77f:;{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+n3)&0xffffff;x0=t2;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r5=(r5+n5)&0xffffff;r0=wrap(r0,1,0x3);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=(r4+1)&0xffffff;r0=wrap(r0,1,0x3);fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x0=t2;y0=t4;}
{int t1=lim(a);u32 t2=r2;r2=(r2+1)&0xffffff;a=((i64)y0*x0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=wrap(r0,1,0x3);y0=t2;}
{int t1=lim(b);u32 t2=r7;u32 t3=r0;int t4=Y[aty(t3)];r7=(r7+1)&0xffffff;r0=wrap(r0,1,0x3);b=((i64)y0*x0<<9);fv=0;fz=fe=b;X[tox(t2)]=t1;y0=t4;} E77d:if(--lc77d>0)goto L77f;
L785:;{int t1=sx(m1);m0=(t1)&0xffffff;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n2=n2;S.n3=n3;S.n4=n4;S.n5=n5;S.n7=n7;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n2=S.n2;n3=S.n3;n4=S.n4;n5=S.n5;n7=S.n7;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_737(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n2=S.n2;u32 n3=S.n3;u32 n4=S.n4;u32 n5=S.n5;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc74b=0;int lc77d=0;
{n4=(5)&0xffffff;}
{n2=(2)&0xffffff;}
{m2=(32775)&0xffffff;}
{r4=(r4+1)&0xffffff;}
{m0=(32783)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+1)&0xffffff;r1=(t2)&0xffffff;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+1)&0xffffff;r5=(t2)&0xffffff;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+n4)&0xffffff;r3=(t2)&0xffffff;}
{n7=(1)&0xffffff;}
{n3=(1)&0xffffff;}
{m3=(32775)&0xffffff;}
{int t1=X[0x4];y1=t1;}
{a=((i64)y1<<32);r7=(1344)&0xffffff;}
{n0=(3)&0xffffff;}
{int t1=sx(r4);r0=(t1)&0xffffff;}
{int t1=sx(m0);m4=(t1)&0xffffff;}
lc74b=16;if(!lc74b)goto L754;
L74d:;{int t1=sx(r0);r4=(t1)&0xffffff;}
{SPILL;S.call(r1,6);FILL;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=wrap(r0,1,0xf);a=(i64)(t2)<<32;}
{u32 t1=r0;int t2=X[atx(t1)];r0=wrap(r0,1,0xf);{u64 q=((i64)y1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r1=(t2)&0xffffff;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=wrap(r0,(int)n0,0xf);r5=(t2)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];r0=wrap(r0,(int)n0,0xf);r4=(t2)&0xffffff;}
{int t1=sx(a>>32);y1=t1;} E74b:if(--lc74b>0)goto L74d;
L754:;{int t1=sx(m1);m2=(t1)&0xffffff;}
{int t1=sx(m1);m3=(t1)&0xffffff;}
{int t1=sx(m1);m4=(t1)&0xffffff;}
{int t1=X[0x14];r7=(t1)&0xffffff;}
{n7=(190)&0xffffff;}
{r4=(8)&0xffffff;}
{n4=(13)&0xffffff;}
{int t1=X[0x12];r0=(t1)&0xffffff;}
{m0=(32771)&0xffffff;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+1)&0xffffff;b=0;fz=fe=0;fv=0;a=(i64)(t2)<<32;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+n4)&0xffffff;if(a>=b){b=a;fc=0;}else fc=1;y0=t2;}
{r7=(r7+n7)&0xffffff;}
{int t1=lim(b);a=b;y1=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;x0=t2;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;y0=t2;}
{int t1=lim(b);u32 t2=r0;r0=wrap(r0,1,0x3);b=0;fz=fe=0;fv=0;Y[toy(t2)]=t1;}
{int t1=lim(a);u32 t2=r0;r0=wrap(r0,1,0x3);a=((i64)x0<<32);Y[toy(t2)]=t1;}
{if(a>=b){b=a;fc=0;}else fc=1;}
{int t1=lim(b);a=b;y1=t1;}
{fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;}
{fv=__builtin_sub_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;}
{{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{int t1=lim(b);u32 t2=r0;r0=wrap(r0,1,0x3);Y[toy(t2)]=t1;}
{u32 t1=r7;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r0;r7=(r7+1)&0xffffff;r0=wrap(r0,1,0x3);{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t2;Y[toy(t4)]=t3;}
if(fz!=0){SPILL;f_7e5(S);FILL;}
{r7=(r7+1)&0xffffff;}
{r4=(1344)&0xffffff;}
{u32 t1=r7;int t2=X[atx(t1)];r7=(r7+1)&0xffffff;r3=(t2)&0xffffff;}
{u32 t1=r7;int t2=X[atx(t1)];r7=(r7+1)&0xffffff;n3=(t2)&0xffffff;}
{u32 t1=r7;int t2=X[atx(t1)];r7=(r7+1)&0xffffff;r5=(t2)&0xffffff;}
{int t1=X[atx(r7)];n5=(t1)&0xffffff;}
{r7=(1408)&0xffffff;}
{r2=(1424)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=(r4+1)&0xffffff;r0=wrap(r0,1,0x3);x0=t2;y0=t4;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=wrap(r0,1,0x3);a=((i64)y0*x0<<9);fv=0;fz=fe=a;y0=t2;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=wrap(r0,1,0x3);b=((i64)y0*x0<<9);fv=0;fz=fe=b;y0=t2;}
lc77d=16;if(!lc77d)goto L785;
L77f:;{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+n3)&0xffffff;x0=t2;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r5=(r5+n5)&0xffffff;r0=wrap(r0,1,0x3);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=(r4+1)&0xffffff;r0=wrap(r0,1,0x3);fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x0=t2;y0=t4;}
{int t1=lim(a);u32 t2=r2;r2=(r2+1)&0xffffff;a=((i64)y0*x0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=wrap(r0,1,0x3);y0=t2;}
{int t1=lim(b);u32 t2=r7;u32 t3=r0;int t4=Y[aty(t3)];r7=(r7+1)&0xffffff;r0=wrap(r0,1,0x3);b=((i64)y0*x0<<9);fv=0;fz=fe=b;X[tox(t2)]=t1;y0=t4;} E77d:if(--lc77d>0)goto L77f;
L785:;{int t1=sx(m1);m0=(t1)&0xffffff;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n3=n3;S.n4=n4;S.n5=n5;S.n7=n7;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n3=S.n3;n4=S.n4;n5=S.n5;n7=S.n7;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_750(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n3=S.n3;u32 n4=S.n4;u32 n5=S.n5;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc77d=0;
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;{u64 q=((i64)y1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r1=(t2)&0xffffff;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+n0)&0xffffff;r5=(t2)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+n0)&0xffffff;r4=(t2)&0xffffff;}
{int t1=sx(a>>32);y1=t1;}
{int t1=sx(m1);m2=(t1)&0xffffff;}
{int t1=sx(m1);m3=(t1)&0xffffff;}
{int t1=sx(m1);m4=(t1)&0xffffff;}
{int t1=X[0x14];r7=(t1)&0xffffff;}
{n7=(190)&0xffffff;}
{r4=(8)&0xffffff;}
{n4=(13)&0xffffff;}
{int t1=X[0x12];r0=(t1)&0xffffff;}
{m0=(32771)&0xffffff;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+1)&0xffffff;b=0;fz=fe=0;fv=0;a=(i64)(t2)<<32;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+n4)&0xffffff;if(a>=b){b=a;fc=0;}else fc=1;y0=t2;}
{r7=(r7+n7)&0xffffff;}
{int t1=lim(b);a=b;y1=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;x0=t2;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;y0=t2;}
{int t1=lim(b);u32 t2=r0;r0=wrap(r0,1,0x3);b=0;fz=fe=0;fv=0;Y[toy(t2)]=t1;}
{int t1=lim(a);u32 t2=r0;r0=wrap(r0,1,0x3);a=((i64)x0<<32);Y[toy(t2)]=t1;}
{if(a>=b){b=a;fc=0;}else fc=1;}
{int t1=lim(b);a=b;y1=t1;}
{fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;}
{fv=__builtin_sub_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;}
{{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{int t1=lim(b);u32 t2=r0;r0=wrap(r0,1,0x3);Y[toy(t2)]=t1;}
{u32 t1=r7;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r0;r7=(r7+1)&0xffffff;r0=wrap(r0,1,0x3);{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t2;Y[toy(t4)]=t3;}
if(fz!=0){SPILL;f_7e5(S);FILL;}
{r7=(r7+1)&0xffffff;}
{r4=(1344)&0xffffff;}
{u32 t1=r7;int t2=X[atx(t1)];r7=(r7+1)&0xffffff;r3=(t2)&0xffffff;}
{u32 t1=r7;int t2=X[atx(t1)];r7=(r7+1)&0xffffff;n3=(t2)&0xffffff;}
{u32 t1=r7;int t2=X[atx(t1)];r7=(r7+1)&0xffffff;r5=(t2)&0xffffff;}
{int t1=X[atx(r7)];n5=(t1)&0xffffff;}
{r7=(1408)&0xffffff;}
{r2=(1424)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=(r4+1)&0xffffff;r0=wrap(r0,1,0x3);x0=t2;y0=t4;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=wrap(r0,1,0x3);a=((i64)y0*x0<<9);fv=0;fz=fe=a;y0=t2;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=wrap(r0,1,0x3);b=((i64)y0*x0<<9);fv=0;fz=fe=b;y0=t2;}
lc77d=16;if(!lc77d)goto L785;
L77f:;{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+n3)&0xffffff;x0=t2;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r5=(r5+n5)&0xffffff;r0=wrap(r0,1,0x3);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=(r4+1)&0xffffff;r0=wrap(r0,1,0x3);fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x0=t2;y0=t4;}
{int t1=lim(a);u32 t2=r2;r2=(r2+1)&0xffffff;a=((i64)y0*x0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=wrap(r0,1,0x3);y0=t2;}
{int t1=lim(b);u32 t2=r7;u32 t3=r0;int t4=Y[aty(t3)];r7=(r7+1)&0xffffff;r0=wrap(r0,1,0x3);b=((i64)y0*x0<<9);fv=0;fz=fe=b;X[tox(t2)]=t1;y0=t4;} E77d:if(--lc77d>0)goto L77f;
L785:;{int t1=sx(m1);m0=(t1)&0xffffff;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.y0=y0;S.y1=y1;S.r0=r0;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n3=n3;S.n4=n4;S.n5=n5;S.n7=n7;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;y0=S.y0;y1=S.y1;r0=S.r0;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n3=S.n3;n4=S.n4;n5=S.n5;n7=S.n7;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_753(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n3=S.n3;u32 n4=S.n4;u32 n5=S.n5;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc77d=0;
{int t1=sx(a>>32);y1=t1;}
{int t1=sx(m1);m2=(t1)&0xffffff;}
{int t1=sx(m1);m3=(t1)&0xffffff;}
{int t1=sx(m1);m4=(t1)&0xffffff;}
{int t1=X[0x14];r7=(t1)&0xffffff;}
{n7=(190)&0xffffff;}
{r4=(8)&0xffffff;}
{n4=(13)&0xffffff;}
{int t1=X[0x12];r0=(t1)&0xffffff;}
{m0=(32771)&0xffffff;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+1)&0xffffff;b=0;fz=fe=0;fv=0;a=(i64)(t2)<<32;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+n4)&0xffffff;if(a>=b){b=a;fc=0;}else fc=1;y0=t2;}
{r7=(r7+n7)&0xffffff;}
{int t1=lim(b);a=b;y1=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;x0=t2;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;y0=t2;}
{int t1=lim(b);u32 t2=r0;r0=wrap(r0,1,0x3);b=0;fz=fe=0;fv=0;Y[toy(t2)]=t1;}
{int t1=lim(a);u32 t2=r0;r0=wrap(r0,1,0x3);a=((i64)x0<<32);Y[toy(t2)]=t1;}
{if(a>=b){b=a;fc=0;}else fc=1;}
{int t1=lim(b);a=b;y1=t1;}
{fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;}
{fv=__builtin_sub_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;}
{{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{int t1=lim(b);u32 t2=r0;r0=wrap(r0,1,0x3);Y[toy(t2)]=t1;}
{u32 t1=r7;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r0;r7=(r7+1)&0xffffff;r0=wrap(r0,1,0x3);{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t2;Y[toy(t4)]=t3;}
if(fz!=0){SPILL;f_7e5(S);FILL;}
{r7=(r7+1)&0xffffff;}
{r4=(1344)&0xffffff;}
{u32 t1=r7;int t2=X[atx(t1)];r7=(r7+1)&0xffffff;r3=(t2)&0xffffff;}
{u32 t1=r7;int t2=X[atx(t1)];r7=(r7+1)&0xffffff;n3=(t2)&0xffffff;}
{u32 t1=r7;int t2=X[atx(t1)];r7=(r7+1)&0xffffff;r5=(t2)&0xffffff;}
{int t1=X[atx(r7)];n5=(t1)&0xffffff;}
{r7=(1408)&0xffffff;}
{r2=(1424)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=(r4+1)&0xffffff;r0=wrap(r0,1,0x3);x0=t2;y0=t4;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=wrap(r0,1,0x3);a=((i64)y0*x0<<9);fv=0;fz=fe=a;y0=t2;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=wrap(r0,1,0x3);b=((i64)y0*x0<<9);fv=0;fz=fe=b;y0=t2;}
lc77d=16;if(!lc77d)goto L785;
L77f:;{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+n3)&0xffffff;x0=t2;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r5=(r5+n5)&0xffffff;r0=wrap(r0,1,0x3);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=(r4+1)&0xffffff;r0=wrap(r0,1,0x3);fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x0=t2;y0=t4;}
{int t1=lim(a);u32 t2=r2;r2=(r2+1)&0xffffff;a=((i64)y0*x0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=wrap(r0,1,0x3);y0=t2;}
{int t1=lim(b);u32 t2=r7;u32 t3=r0;int t4=Y[aty(t3)];r7=(r7+1)&0xffffff;r0=wrap(r0,1,0x3);b=((i64)y0*x0<<9);fv=0;fz=fe=b;X[tox(t2)]=t1;y0=t4;} E77d:if(--lc77d>0)goto L77f;
L785:;{int t1=sx(m1);m0=(t1)&0xffffff;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.y0=y0;S.y1=y1;S.r0=r0;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n3=n3;S.n5=n5;S.n7=n7;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;y0=S.y0;y1=S.y1;r0=S.r0;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n3=S.n3;n5=S.n5;n7=S.n7;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_760(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n3=S.n3;u32 n5=S.n5;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc77d=0;
{r7=(r7+n7)&0xffffff;}
{int t1=lim(b);a=b;y1=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;x0=t2;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;y0=t2;}
{int t1=lim(b);u32 t2=r0;r0=(r0+1)&0xffffff;b=0;fz=fe=0;fv=0;Y[toy(t2)]=t1;}
{int t1=lim(a);u32 t2=r0;r0=(r0+1)&0xffffff;a=((i64)x0<<32);Y[toy(t2)]=t1;}
{if(a>=b){b=a;fc=0;}else fc=1;}
{int t1=lim(b);a=b;y1=t1;}
{fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;}
{fv=__builtin_sub_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;}
{{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{int t1=lim(b);u32 t2=r0;r0=(r0+1)&0xffffff;Y[toy(t2)]=t1;}
{u32 t1=r7;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r0;r7=(r7+1)&0xffffff;r0=(r0+1)&0xffffff;{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t2;Y[toy(t4)]=t3;}
if(fz!=0){SPILL;f_7e5(S);FILL;}
{r7=(r7+1)&0xffffff;}
{r4=(1344)&0xffffff;}
{u32 t1=r7;int t2=X[atx(t1)];r7=(r7+1)&0xffffff;r3=(t2)&0xffffff;}
{u32 t1=r7;int t2=X[atx(t1)];r7=(r7+1)&0xffffff;n3=(t2)&0xffffff;}
{u32 t1=r7;int t2=X[atx(t1)];r7=(r7+1)&0xffffff;r5=(t2)&0xffffff;}
{int t1=X[atx(r7)];n5=(t1)&0xffffff;}
{r7=(1408)&0xffffff;}
{r2=(1424)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=(r4+1)&0xffffff;r0=(r0+1)&0xffffff;x0=t2;y0=t4;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+1)&0xffffff;a=((i64)y0*x0<<9);fv=0;fz=fe=a;y0=t2;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+1)&0xffffff;b=((i64)y0*x0<<9);fv=0;fz=fe=b;y0=t2;}
lc77d=16;if(!lc77d)goto L785;
L77f:;{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+n3)&0xffffff;x0=t2;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r5=(r5+n5)&0xffffff;r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=(r4+1)&0xffffff;r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x0=t2;y0=t4;}
{int t1=lim(a);u32 t2=r2;r2=(r2+1)&0xffffff;a=((i64)y0*x0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+1)&0xffffff;y0=t2;}
{int t1=lim(b);u32 t2=r7;u32 t3=r0;int t4=Y[aty(t3)];r7=(r7+1)&0xffffff;r0=(r0+1)&0xffffff;b=((i64)y0*x0<<9);fv=0;fz=fe=b;X[tox(t2)]=t1;y0=t4;} E77d:if(--lc77d>0)goto L77f;
L785:;{int t1=sx(m1);m0=(t1)&0xffffff;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.y0=y0;S.r0=r0;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n3=n3;S.n5=n5;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;y0=S.y0;r0=S.r0;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n3=S.n3;n5=S.n5;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_76c(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int y0=S.y0;u32 r0=S.r0;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n3=S.n3;u32 n5=S.n5;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc77d=0;
{int t1=lim(b);u32 t2=r0;r0=(r0+1)&0xffffff;Y[toy(t2)]=t1;}
{u32 t1=r7;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r0;r7=(r7+1)&0xffffff;r0=(r0+1)&0xffffff;{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t2;Y[toy(t4)]=t3;}
if(fz!=0){SPILL;f_7e5(S);FILL;}
{r7=(r7+1)&0xffffff;}
{r4=(1344)&0xffffff;}
{u32 t1=r7;int t2=X[atx(t1)];r7=(r7+1)&0xffffff;r3=(t2)&0xffffff;}
{u32 t1=r7;int t2=X[atx(t1)];r7=(r7+1)&0xffffff;n3=(t2)&0xffffff;}
{u32 t1=r7;int t2=X[atx(t1)];r7=(r7+1)&0xffffff;r5=(t2)&0xffffff;}
{int t1=X[atx(r7)];n5=(t1)&0xffffff;}
{r7=(1408)&0xffffff;}
{r2=(1424)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=(r4+1)&0xffffff;r0=(r0+1)&0xffffff;x0=t2;y0=t4;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+1)&0xffffff;a=((i64)y0*x0<<9);fv=0;fz=fe=a;y0=t2;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+1)&0xffffff;b=((i64)y0*x0<<9);fv=0;fz=fe=b;y0=t2;}
lc77d=16;if(!lc77d)goto L785;
L77f:;{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+n3)&0xffffff;x0=t2;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r5=(r5+n5)&0xffffff;r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=(r4+1)&0xffffff;r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x0=t2;y0=t4;}
{int t1=lim(a);u32 t2=r2;r2=(r2+1)&0xffffff;a=((i64)y0*x0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+1)&0xffffff;y0=t2;}
{int t1=lim(b);u32 t2=r7;u32 t3=r0;int t4=Y[aty(t3)];r7=(r7+1)&0xffffff;r0=(r0+1)&0xffffff;b=((i64)y0*x0<<9);fv=0;fz=fe=b;X[tox(t2)]=t1;y0=t4;} E77d:if(--lc77d>0)goto L77f;
L785:;{int t1=sx(m1);m0=(t1)&0xffffff;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.y0=y0;S.r0=r0;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n3=n3;S.n5=n5;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;y0=S.y0;r0=S.r0;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n3=S.n3;n5=S.n5;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_778(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int y0=S.y0;u32 r0=S.r0;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n3=S.n3;u32 n5=S.n5;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc77d=0;
{r2=(1424)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=(r4+1)&0xffffff;r0=(r0+1)&0xffffff;x0=t2;y0=t4;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+1)&0xffffff;a=((i64)y0*x0<<9);fv=0;fz=fe=a;y0=t2;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+1)&0xffffff;b=((i64)y0*x0<<9);fv=0;fz=fe=b;y0=t2;}
lc77d=16;if(!lc77d)goto L785;
L77f:;{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+n3)&0xffffff;x0=t2;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r5=(r5+n5)&0xffffff;r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=(r4+1)&0xffffff;r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x0=t2;y0=t4;}
{int t1=lim(a);u32 t2=r2;r2=(r2+1)&0xffffff;a=((i64)y0*x0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+1)&0xffffff;y0=t2;}
{int t1=lim(b);u32 t2=r7;u32 t3=r0;int t4=Y[aty(t3)];r7=(r7+1)&0xffffff;r0=(r0+1)&0xffffff;b=((i64)y0*x0<<9);fv=0;fz=fe=b;X[tox(t2)]=t1;y0=t4;} E77d:if(--lc77d>0)goto L77f;
L785:;{int t1=sx(m1);m0=(t1)&0xffffff;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.y0=y0;S.r0=r0;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n3=n3;S.n5=n5;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;y0=S.y0;r0=S.r0;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n3=S.n3;n5=S.n5;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_77c(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int y0=S.y0;u32 r0=S.r0;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n3=S.n3;u32 n5=S.n5;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc77d=0;
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+1)&0xffffff;b=((i64)y0*x0<<9);fv=0;fz=fe=b;y0=t2;}
lc77d=16;if(!lc77d)goto L785;
L77f:;{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+n3)&0xffffff;x0=t2;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r5=(r5+n5)&0xffffff;r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=(r4+1)&0xffffff;r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x0=t2;y0=t4;}
{int t1=lim(a);u32 t2=r2;r2=(r2+1)&0xffffff;a=((i64)y0*x0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+1)&0xffffff;y0=t2;}
{int t1=lim(b);u32 t2=r7;u32 t3=r0;int t4=Y[aty(t3)];r7=(r7+1)&0xffffff;r0=(r0+1)&0xffffff;b=((i64)y0*x0<<9);fv=0;fz=fe=b;X[tox(t2)]=t1;y0=t4;} E77d:if(--lc77d>0)goto L77f;
L785:;{int t1=sx(m1);m0=(t1)&0xffffff;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r3=r3;S.r4=r4;S.r5=r5;S.r6=r6;S.r7=r7;S.n0=n0;S.n1=n1;S.n4=n4;S.m0=m0;S.m1=m1;S.m3=m3;S.m4=m4;S.m5=m5;S.m6=m6;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r3=S.r3;r4=S.r4;r5=S.r5;r6=S.r6;r7=S.r7;n0=S.n0;n1=S.n1;n4=S.n4;m0=S.m0;m1=S.m1;m3=S.m3;m4=S.m4;m5=S.m5;m6=S.m6;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_78d(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r6=S.r6;u32 r7=S.r7;u32 n0=S.n0;u32 n1=S.n1;u32 n4=S.n4;u32 m0=S.m0;u32 m1=S.m1;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m6=S.m6;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc78e=0;
{int t1=lim(b);u32 t2=r1;int t3=Y[aty(t2)];r1=(r1+1)&0xffffff;x1=t1;y0=t3;}
lc78e=16;if(!lc78e)goto L795;
L790:;{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(a);r5=(r5+1)&0xffffff;a=(i64)(t2)<<32;y1=t3;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r1;int t4=Y[aty(t3)];r5=(r5-1)&0xffffff;r1=(r1+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;b=(i64)(t2)<<32;y0=t4;}
{fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;}
{int t1=lim(a);u32 t2=r5;r5=(r5+1)&0xffffff;a=((i64)y1<<32);X[tox(t2)]=t1;}
{int t1=lim(b);u32 t2=r5;u32 t3=r1;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r1=(r1+1)&0xffffff;{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;} E78e:if(--lc78e>0)goto L790;
L795:;{int t1=X[0x14];r5=(t1)&0xffffff;}
{u32 t1=r5;{u32&r=t1;r=(r+0x8)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];r5=(r5+1)&0xffffff;r0=(t2)&0xffffff;}
{r6=(35)&0xffffff;}
{{u64 q=((i64)160<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{n0=(2)&0xffffff;}
{n4=(10)&0xffffff;}
{n1=(12)&0xffffff;}
{int t1=sx(r0);r4=(t1)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;r7=(t2)&0xffffff;}
{int t1=sx(a>>32);r1=(t1)&0xffffff;}
{int t1=X[0x1c];y1=t1;}
{r4=(r4+n4)&0xffffff;}
{SPILL;S.call(r7,0);FILL;}
{int t1=sx(r4);r0=(t1)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+n4)&0xffffff;r7=(t2)&0xffffff;}
{r1=(r1+n1)&0xffffff;}
{r0=(r0+1)&0xffffff;}
{SPILL;S.call(r7,0);FILL;}
{int t1=sx(r4);r0=(t1)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+n4)&0xffffff;r7=(t2)&0xffffff;}
{r1=(r1+n1)&0xffffff;}
{r0=(r0+1)&0xffffff;}
{n1=(10)&0xffffff;}
{SPILL;S.call(r7,0);FILL;}
{u32 t1=r4;{u32&r=t1;r=(r-0x18)&0xffffff;}r1=((int)t1)&0xffffff;}
{int t1=sx(r4);r3=(t1)&0xffffff;}
{int t1=X[0x13];r6=(t1)&0xffffff;}
{u32 t1=r4;{u32&r=t1;r=(r-0x1b)&0xffffff;}r4=((int)t1)&0xffffff;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;x0=t2;}
{int t1=X[atx(r4)];a=((i64)x0<<32);x1=t1;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1-1)&0xffffff;b=((i64)x1*x0<<9);fv=0;fz=fe=b;x0=t2;}
{int t1=lim(b);u32 t2=r4;int t3=lim(b);r4=(r4+n4)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t3;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r6;{u32&r=t1;r=(r+0x17f)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=lim(a);u32 t2=r1;r1=(r1+n1)&0xffffff;a=((i64)y0*x0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;x0=t2;}
{int t1=lim(a);u32 t2=r3;r3=(r3+1)&0xffffff;a=((i64)x0<<32);X[tox(t2)]=t1;}
{int t1=X[atx(r4)];x1=t1;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1-1)&0xffffff;b=((i64)x1*x0<<9);fv=0;fz=fe=b;x0=t2;}
{int t1=lim(b);u32 t2=r4;int t3=lim(b);r4=(r4+n4)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t3;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r6;{u32&r=t1;r=(r+0x181)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=lim(a);u32 t2=r1;r1=(r1+n1)&0xffffff;a=((i64)y0*x0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;x0=t2;}
{int t1=lim(a);u32 t2=r3;r3=(r3+1)&0xffffff;a=((i64)x0<<32);X[tox(t2)]=t1;}
{int t1=X[atx(r4)];x1=t1;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1-1)&0xffffff;b=((i64)x1*x0<<9);fv=0;fz=fe=b;x0=t2;}
{int t1=lim(b);u32 t2=r4;int t3=lim(b);r4=(r4+n4)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t3;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=lim(a);X[tox(r1)]=t1;}
{int t1=X[atx(r5)];r0=(t1)&0xffffff;}
{n0=(3)&0xffffff;}
{u32 t1=r5;int t2=X[atx(t1)];r5=(r5+1)&0xffffff;r4=(t2)&0xffffff;}
{n4=(6)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+n4)&0xffffff;r7=(t2)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r5;int t4=Y[aty(t3)];r0=(r0+1)&0xffffff;r5=(r5+1)&0xffffff;x0=t2;y0=t4;}
{x1=5832;}
{a=((i64)x1<<32);r6=(38)&0xffffff;}
{SPILL;S.call(r7,0);FILL;}
{int t1=sx(r4);r0=(t1)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+n4)&0xffffff;r7=(t2)&0xffffff;}
{r0=(r0+1)&0xffffff;}
{r6=(42)&0xffffff;}
{SPILL;S.call(r7,0);FILL;}
{int t1=sx(r4);r0=(t1)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+n4)&0xffffff;r7=(t2)&0xffffff;}
{r0=(r0+1)&0xffffff;}
{r6=(46)&0xffffff;}
{SPILL;S.call(r7,0);FILL;}
{int t1=sx(r4);r0=(t1)&0xffffff;}
{int t1=X[atx(r4)];r7=(t1)&0xffffff;}
{r0=(r0+1)&0xffffff;}
{int t1=X[0x14];r5=(t1)&0xffffff;}
{r6=(50)&0xffffff;}
SPILL;S.call(r7,0);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r3=r3;S.r4=r4;S.r5=r5;S.r6=r6;S.r7=r7;S.n0=n0;S.n1=n1;S.n4=n4;S.m0=m0;S.m1=m1;S.m3=m3;S.m4=m4;S.m5=m5;S.m6=m6;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r3=S.r3;r4=S.r4;r5=S.r5;r6=S.r6;r7=S.r7;n0=S.n0;n1=S.n1;n4=S.n4;m0=S.m0;m1=S.m1;m3=S.m3;m4=S.m4;m5=S.m5;m6=S.m6;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_796(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r6=S.r6;u32 r7=S.r7;u32 n0=S.n0;u32 n1=S.n1;u32 n4=S.n4;u32 m0=S.m0;u32 m1=S.m1;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m6=S.m6;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{u32 t1=r5;{u32&r=t1;r=(r+0x8)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];r5=(r5+1)&0xffffff;r0=(t2)&0xffffff;}
{r6=(35)&0xffffff;}
{{u64 q=((i64)160<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{n0=(2)&0xffffff;}
{n4=(10)&0xffffff;}
{n1=(12)&0xffffff;}
{int t1=sx(r0);r4=(t1)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;r7=(t2)&0xffffff;}
{int t1=sx(a>>32);r1=(t1)&0xffffff;}
{int t1=X[0x1c];y1=t1;}
{r4=(r4+n4)&0xffffff;}
{SPILL;S.call(r7,0);FILL;}
{int t1=sx(r4);r0=(t1)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+n4)&0xffffff;r7=(t2)&0xffffff;}
{r1=(r1+n1)&0xffffff;}
{r0=(r0+1)&0xffffff;}
{SPILL;S.call(r7,0);FILL;}
{int t1=sx(r4);r0=(t1)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+n4)&0xffffff;r7=(t2)&0xffffff;}
{r1=(r1+n1)&0xffffff;}
{r0=(r0+1)&0xffffff;}
{n1=(10)&0xffffff;}
{SPILL;S.call(r7,0);FILL;}
{u32 t1=r4;{u32&r=t1;r=(r-0x18)&0xffffff;}r1=((int)t1)&0xffffff;}
{int t1=sx(r4);r3=(t1)&0xffffff;}
{int t1=X[0x13];r6=(t1)&0xffffff;}
{u32 t1=r4;{u32&r=t1;r=(r-0x1b)&0xffffff;}r4=((int)t1)&0xffffff;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;x0=t2;}
{int t1=X[atx(r4)];a=((i64)x0<<32);x1=t1;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1-1)&0xffffff;b=((i64)x1*x0<<9);fv=0;fz=fe=b;x0=t2;}
{int t1=lim(b);u32 t2=r4;int t3=lim(b);r4=(r4+n4)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t3;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r6;{u32&r=t1;r=(r+0x17f)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=lim(a);u32 t2=r1;r1=(r1+n1)&0xffffff;a=((i64)y0*x0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;x0=t2;}
{int t1=lim(a);u32 t2=r3;r3=(r3+1)&0xffffff;a=((i64)x0<<32);X[tox(t2)]=t1;}
{int t1=X[atx(r4)];x1=t1;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1-1)&0xffffff;b=((i64)x1*x0<<9);fv=0;fz=fe=b;x0=t2;}
{int t1=lim(b);u32 t2=r4;int t3=lim(b);r4=(r4+n4)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t3;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r6;{u32&r=t1;r=(r+0x181)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=lim(a);u32 t2=r1;r1=(r1+n1)&0xffffff;a=((i64)y0*x0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;x0=t2;}
{int t1=lim(a);u32 t2=r3;r3=(r3+1)&0xffffff;a=((i64)x0<<32);X[tox(t2)]=t1;}
{int t1=X[atx(r4)];x1=t1;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1-1)&0xffffff;b=((i64)x1*x0<<9);fv=0;fz=fe=b;x0=t2;}
{int t1=lim(b);u32 t2=r4;int t3=lim(b);r4=(r4+n4)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t3;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=lim(a);X[tox(r1)]=t1;}
{int t1=X[atx(r5)];r0=(t1)&0xffffff;}
{n0=(3)&0xffffff;}
{u32 t1=r5;int t2=X[atx(t1)];r5=(r5+1)&0xffffff;r4=(t2)&0xffffff;}
{n4=(6)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+n4)&0xffffff;r7=(t2)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r5;int t4=Y[aty(t3)];r0=(r0+1)&0xffffff;r5=(r5+1)&0xffffff;x0=t2;y0=t4;}
{x1=5832;}
{a=((i64)x1<<32);r6=(38)&0xffffff;}
{SPILL;S.call(r7,0);FILL;}
{int t1=sx(r4);r0=(t1)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+n4)&0xffffff;r7=(t2)&0xffffff;}
{r0=(r0+1)&0xffffff;}
{r6=(42)&0xffffff;}
{SPILL;S.call(r7,0);FILL;}
{int t1=sx(r4);r0=(t1)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+n4)&0xffffff;r7=(t2)&0xffffff;}
{r0=(r0+1)&0xffffff;}
{r6=(46)&0xffffff;}
{SPILL;S.call(r7,0);FILL;}
{int t1=sx(r4);r0=(t1)&0xffffff;}
{int t1=X[atx(r4)];r7=(t1)&0xffffff;}
{r0=(r0+1)&0xffffff;}
{int t1=X[0x14];r5=(t1)&0xffffff;}
{r6=(50)&0xffffff;}
SPILL;S.call(r7,0);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r1=r1;S.r7=r7;S.m1=m1;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r1=S.r1;r7=S.r7;m1=S.m1;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_7e5(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r1=S.r1;u32 r7=S.r7;u32 m1=S.m1;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc7ef=0;int lc7fe=0;
{a=((i64)x0<<32);b=(i64)(-8388608)<<32;}
{{i64 q=(i64)((u64)a<<1);fv=(q^a)<0;fc=((u64)q+(u64)b)<(u64)q;fv|=__builtin_add_overflow(q,b,&a);}fz=fe=a;r1=(1392)&0xffffff;}
if(fz>=0)goto L7f9;
{{u64 q=a;fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;y1=-8126464;}
{int t1=lim(a);fv=b==INT64_MIN;b=mag(b);fz=fe=b;x0=t1;}
{a=(i64)(1048576)<<32;}
{int t1=X[atx(r7)];if(a>=b){b=a;fc=0;}else fc=1;y0=t1;}
{int t1=lim(b);a=0;fz=fe=0;fv=0;x1=t1;}
{int t1=X[0x11];set1(a,t1);}
lc7ef=16;if(!lc7ef)goto L7f6;
L7f1:;{int t1=x1;{u32 s=(a>>32)&0xffffff;int n=1;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;b=(i64)(t1)<<32;}
if(fc){i64 z=fz,e=fe;int v=fv,c=fc;fv=b==INT64_MIN;b=(i64)(0-(u64)b);fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
if(fz>=0){i64 z=fz,e=fe;int v=fv,c=fc;fv=__builtin_sub_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
if(fc){i64 z=fz,e=fe;int v=fv,c=fc;set1(a,(int)(a>>32)^(y1));fz=sx(a>>32);fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=lim(b);u32 t2=r1;int t3=lim(b);r1=(r1+1)&0xffffff;X[tox(t2)]=t1;y0=t3;} E7ef:if(--lc7ef>0)goto L7f1;
L7f6:;{int t1=lim(b);X[tox(r7)]=t1;}
{int t1=sx(a>>32);X[0x11]=t1;}
SPILL;return;
L7f9:;{y1=-8126464;}
{int t1=X[atx(r7)];y0=t1;}
{int t1=lim(a);x0=t1;}
{int t1=lim(b);a=0;fz=fe=0;fv=0;x1=t1;}
{int t1=X[0x11];set1(a,t1);}
lc7fe=16;if(!lc7fe)goto L805;
L800:;{int t1=x1;{u32 s=(a>>32)&0xffffff;int n=1;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;b=(i64)(t1)<<32;}
if(fc){i64 z=fz,e=fe;int v=fv,c=fc;fv=b==INT64_MIN;b=(i64)(0-(u64)b);fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
if(fc){i64 z=fz,e=fe;int v=fv,c=fc;set1(a,(int)(a>>32)^(y1));fz=sx(a>>32);fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=lim(b);fv=__builtin_sub_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;y0=t1;}
{int t1=lim(b);u32 t2=r1;r1=(r1+1)&0xffffff;X[tox(t2)]=t1;} E7fe:if(--lc7fe>0)goto L800;
L805:;{int t1=y0;X[tox(r7)]=t1;}
{int t1=sx(a>>32);X[0x11]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r1=r1;S.r7=r7;S.m1=m1;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r1=S.r1;r7=S.r7;m1=S.m1;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_7e8(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r1=S.r1;u32 r7=S.r7;u32 m1=S.m1;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc7ef=0;int lc7fe=0;
if(fz>=0)goto L7f9;
{{u64 q=a;fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;y1=-8126464;}
{int t1=lim(a);fv=b==INT64_MIN;b=mag(b);fz=fe=b;x0=t1;}
{a=(i64)(1048576)<<32;}
{int t1=X[atx(r7)];if(a>=b){b=a;fc=0;}else fc=1;y0=t1;}
{int t1=lim(b);a=0;fz=fe=0;fv=0;x1=t1;}
{int t1=X[0x11];set1(a,t1);}
lc7ef=16;if(!lc7ef)goto L7f6;
L7f1:;{int t1=x1;{u32 s=(a>>32)&0xffffff;int n=1;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;b=(i64)(t1)<<32;}
if(fc){i64 z=fz,e=fe;int v=fv,c=fc;fv=b==INT64_MIN;b=(i64)(0-(u64)b);fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
if(fz>=0){i64 z=fz,e=fe;int v=fv,c=fc;fv=__builtin_sub_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
if(fc){i64 z=fz,e=fe;int v=fv,c=fc;set1(a,(int)(a>>32)^(y1));fz=sx(a>>32);fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=lim(b);u32 t2=r1;int t3=lim(b);r1=(r1+1)&0xffffff;X[tox(t2)]=t1;y0=t3;} E7ef:if(--lc7ef>0)goto L7f1;
L7f6:;{int t1=lim(b);X[tox(r7)]=t1;}
{int t1=sx(a>>32);X[0x11]=t1;}
SPILL;return;
L7f9:;{y1=-8126464;}
{int t1=X[atx(r7)];y0=t1;}
{int t1=lim(a);x0=t1;}
{int t1=lim(b);a=0;fz=fe=0;fv=0;x1=t1;}
{int t1=X[0x11];set1(a,t1);}
lc7fe=16;if(!lc7fe)goto L805;
L800:;{int t1=x1;{u32 s=(a>>32)&0xffffff;int n=1;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;b=(i64)(t1)<<32;}
if(fc){i64 z=fz,e=fe;int v=fv,c=fc;fv=b==INT64_MIN;b=(i64)(0-(u64)b);fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
if(fc){i64 z=fz,e=fe;int v=fv,c=fc;set1(a,(int)(a>>32)^(y1));fz=sx(a>>32);fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=lim(b);fv=__builtin_sub_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;y0=t1;}
{int t1=lim(b);u32 t2=r1;r1=(r1+1)&0xffffff;X[tox(t2)]=t1;} E7fe:if(--lc7fe>0)goto L800;
L805:;{int t1=y0;X[tox(r7)]=t1;}
{int t1=sx(a>>32);X[0x11]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.n3=n3;S.n5=n5;S.m0=m0;S.m1=m1;S.m3=m3;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;n3=S.n3;n5=S.n5;m0=S.m0;m1=S.m1;m3=S.m3;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_808(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 n3=S.n3;u32 n5=S.n5;u32 m0=S.m0;u32 m1=S.m1;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lcc70=0;
{x1=3259;}
goto Lbdd;
Lbdd:;{x0=3044;}
{int t1=x1;X[0x23]=t1;}
{int t1=x0;X[0x22]=t1;}
goto Lc53;
Lc2c:;{x0=-196608;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)!=fv)goto Lc53;
{int t1=X[0x750];a=0;fz=fe=0;fv=0;x1=t1;}
{bool c=(x1>>0&1);if(c)goto Lc53;}
{int v=X[0x7];fc=v>>19&1;X[0x7]=sx(v|0x80000);}
goto Lc53;
Lc35:;{int t1=X[0x750];a=(i64)(t1)<<32;}
{int t1=X[0x20];x0=t1;}
{bool c=(sx(a>>32)>>0&1);if(c)goto Lc53;}
{int t1=X[0x1f];b=0;fz=fe=0;fv=0;a=(i64)(t1)<<32;}
{int t1=X[0x1d];y0=t1;}
{int t1=sx(a>>32);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;X[0x20]=t1;}
{{u32 s=(a>>32)&0xffffff;int n=1;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;x1=262144;}
{int v=X[0x1c];fc=v>>23&1;X[0x1c]=sx(v|0x800000);}
{int t1=sx(a>>32);a=(i64)(t1)<<32;}
{int t1=y0;{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;b=(i64)(t1)<<32;}
if((fz!=0&&(fz<0)==fv))goto Lc45;
{fv=b==INT64_MIN;b=(i64)(0-(u64)b);fz=fe=b;}
{int t1=lim(b);X[0x1e]=t1;}
goto Lc53;
Lc45:;{x1=524288;}
{int t1=sx(a>>32);fv=__builtin_sub_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;x0=t1;}
{fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;b=rnd(b,0);fz=fe=b;x0=-2097152;}
{int v=X[0x7];fc=v>>23&1;X[0x7]=sx(v|0x800000);}
{int t1=x0;a=0;fz=fe=0;fv=0;X[0x1e]=t1;}
{bool c=(X[0x7]>>19&1);if(c)goto Lc4f;}
{int t1=lim(b);b=0;fz=fe=0;fv=0;X[0x1d]=t1;}
goto L20de;
Lc4f:;{int v=X[0x7];fc=v>>19&1;X[0x7]=sx(v&~0x80000);}
{int t1=lim(a);Y[0x1ce6]=t1;}
SPILL;return;
Lc53:;{bool c=(X[0x6]>>4&1);if(c)goto Lc65;}
{int t1=X[0x3c];r1=(t1)&0xffffff;}
{int t1=X[0x3c];x0=t1;}
{int t1=X[0x3b];b=(i64)(t1)<<32;}
{x1=1912;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=t2;}
if(fz!=0)goto Lc85;
SPILL;return;
Lc65:;{int t1=X[0x33];r1=(t1)&0xffffff;}
{int t1=X[0x33];x0=t1;}
{int t1=X[0x32];b=(i64)(t1)<<32;}
{x1=1912;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=t2;}
if(fz!=0)goto Lc75;
{r4=(5366)&0xffffff;}
{r0=(34)&0xffffff;}
{int v=X[0x6];fc=v>>4&1;X[0x6]=sx(v&~0x10);}
lcc70=5;if(!lcc70)goto Lc74;
Lc72:;{int t1=X[atx(r0)];int t2=Y[aty(r4)];a=(i64)(t1)<<32;b=(i64)(t2)<<32;}
{int t1=lim(b);u32 t2=r0;int t3=lim(a);u32 t4=r4;r0=(r0+1)&0xffffff;r4=(r4+1)&0xffffff;X[tox(t2)]=t1;Y[toy(t4)]=t3;} Ec70:if(--lcc70>0)goto Lc72;
Lc74:;SPILL;return;
Lc75:;{bool c=(X[0x6]>>12&1)==0;if(c)goto Lc7a;}
{a=(i64)(-589824)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0)goto Lc74;
Lc7a:;{int v=sx(r1);fc=v>>7&1;r1=(sx(v&~0x80))&0xffffff;}
{int t1=X[0x22];a=((i64)x1<<32);r0=(t1)&0xffffff;}
{fv=__builtin_add_overflow(a,((i64)x0*8<<9),&a);fz=fe=a;}
{int t1=X[0x23];r2=(t1)&0xffffff;}
{int t1=sx(r1);X[0x33]=t1;}
goto Lc8a;
Lc85:;{int v=sx(r1);fc=v>>6&1;r1=(sx(v&~0x40))&0xffffff;}
{int t1=X[0x22];a=((i64)x1<<32);r0=(t1)&0xffffff;}
{fv=__builtin_add_overflow(a,((i64)x0*8<<9),&a);fz=fe=a;}
{int t1=X[0x23];r2=(t1)&0xffffff;}
{int t1=sx(r1);X[0x3c]=t1;}
Lc8a:;{int t1=sx(a>>32);{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;r1=(t1)&0xffffff;}
if((fz<0)==fv){SPILL;S.call(r0,0);return;}
{a=((i64)x0<<32);x1=-524288;}
{int t1=X[atx(r1)];{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;r1=(t1)&0xffffff;}
if(fz==0)goto Lc35;
if((fz!=0&&(fz<0)==fv))goto Lc2c;
{int t1=x0;X[0x24]=t1;}
SPILL;S.call(r1,0);return;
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
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.n3=n3;S.n5=n5;S.m0=m0;S.m1=m1;S.m3=m3;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;n3=S.n3;n5=S.n5;m0=S.m0;m1=S.m1;m3=S.m3;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_80c(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 n3=S.n3;u32 n5=S.n5;u32 m0=S.m0;u32 m1=S.m1;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lcc70=0;
{x1=3164;}
{x0=-917504;}
{int t1=x1;X[0x23]=t1;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x0=-720896;}
if(fz==0)goto Lc2f;
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x0=-1048576;}
if(fz==0)goto L816;
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0)goto L81d;
L816:;{int t1=sx(a>>32);X[0x28]=t1;}
{b=0;fz=fe=0;fv=0;x0=3042;}
{x1=3247;}
{int t1=lim(b);X[0x29]=t1;}
goto Lbdf;
L81d:;{SPILL;f_81f(S);FILL;}
goto Lc53;
Lbdf:;{int t1=x1;X[0x23]=t1;}
{int t1=x0;X[0x22]=t1;}
goto Lc53;
Lc2c:;{x0=-196608;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)!=fv)goto Lc53;
Lc2f:;{int t1=X[0x750];a=0;fz=fe=0;fv=0;x1=t1;}
{bool c=(x1>>0&1);if(c)goto Lc53;}
{int v=X[0x7];fc=v>>19&1;X[0x7]=sx(v|0x80000);}
goto Lc53;
Lc35:;{int t1=X[0x750];a=(i64)(t1)<<32;}
{int t1=X[0x20];x0=t1;}
{bool c=(sx(a>>32)>>0&1);if(c)goto Lc53;}
{int t1=X[0x1f];b=0;fz=fe=0;fv=0;a=(i64)(t1)<<32;}
{int t1=X[0x1d];y0=t1;}
{int t1=sx(a>>32);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;X[0x20]=t1;}
{{u32 s=(a>>32)&0xffffff;int n=1;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;x1=262144;}
{int v=X[0x1c];fc=v>>23&1;X[0x1c]=sx(v|0x800000);}
{int t1=sx(a>>32);a=(i64)(t1)<<32;}
{int t1=y0;{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;b=(i64)(t1)<<32;}
if((fz!=0&&(fz<0)==fv))goto Lc45;
{fv=b==INT64_MIN;b=(i64)(0-(u64)b);fz=fe=b;}
{int t1=lim(b);X[0x1e]=t1;}
goto Lc53;
Lc45:;{x1=524288;}
{int t1=sx(a>>32);fv=__builtin_sub_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;x0=t1;}
{fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;b=rnd(b,0);fz=fe=b;x0=-2097152;}
{int v=X[0x7];fc=v>>23&1;X[0x7]=sx(v|0x800000);}
{int t1=x0;a=0;fz=fe=0;fv=0;X[0x1e]=t1;}
{bool c=(X[0x7]>>19&1);if(c)goto Lc4f;}
{int t1=lim(b);b=0;fz=fe=0;fv=0;X[0x1d]=t1;}
goto L20de;
Lc4f:;{int v=X[0x7];fc=v>>19&1;X[0x7]=sx(v&~0x80000);}
{int t1=lim(a);Y[0x1ce6]=t1;}
SPILL;return;
Lc53:;{bool c=(X[0x6]>>4&1);if(c)goto Lc65;}
{int t1=X[0x3c];r1=(t1)&0xffffff;}
{int t1=X[0x3c];x0=t1;}
{int t1=X[0x3b];b=(i64)(t1)<<32;}
{x1=1912;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=t2;}
if(fz!=0)goto Lc85;
SPILL;return;
Lc65:;{int t1=X[0x33];r1=(t1)&0xffffff;}
{int t1=X[0x33];x0=t1;}
{int t1=X[0x32];b=(i64)(t1)<<32;}
{x1=1912;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=t2;}
if(fz!=0)goto Lc75;
{r4=(5366)&0xffffff;}
{r0=(34)&0xffffff;}
{int v=X[0x6];fc=v>>4&1;X[0x6]=sx(v&~0x10);}
lcc70=5;if(!lcc70)goto Lc74;
Lc72:;{int t1=X[atx(r0)];int t2=Y[aty(r4)];a=(i64)(t1)<<32;b=(i64)(t2)<<32;}
{int t1=lim(b);u32 t2=r0;int t3=lim(a);u32 t4=r4;r0=(r0+1)&0xffffff;r4=(r4+1)&0xffffff;X[tox(t2)]=t1;Y[toy(t4)]=t3;} Ec70:if(--lcc70>0)goto Lc72;
Lc74:;SPILL;return;
Lc75:;{bool c=(X[0x6]>>12&1)==0;if(c)goto Lc7a;}
{a=(i64)(-589824)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0)goto Lc74;
Lc7a:;{int v=sx(r1);fc=v>>7&1;r1=(sx(v&~0x80))&0xffffff;}
{int t1=X[0x22];a=((i64)x1<<32);r0=(t1)&0xffffff;}
{fv=__builtin_add_overflow(a,((i64)x0*8<<9),&a);fz=fe=a;}
{int t1=X[0x23];r2=(t1)&0xffffff;}
{int t1=sx(r1);X[0x33]=t1;}
goto Lc8a;
Lc85:;{int v=sx(r1);fc=v>>6&1;r1=(sx(v&~0x40))&0xffffff;}
{int t1=X[0x22];a=((i64)x1<<32);r0=(t1)&0xffffff;}
{fv=__builtin_add_overflow(a,((i64)x0*8<<9),&a);fz=fe=a;}
{int t1=X[0x23];r2=(t1)&0xffffff;}
{int t1=sx(r1);X[0x3c]=t1;}
Lc8a:;{int t1=sx(a>>32);{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;r1=(t1)&0xffffff;}
if((fz<0)==fv){SPILL;S.call(r0,0);return;}
{a=((i64)x0<<32);x1=-524288;}
{int t1=X[atx(r1)];{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;r1=(t1)&0xffffff;}
if(fz==0)goto Lc35;
if((fz!=0&&(fz<0)==fv))goto Lc2c;
{int t1=x0;X[0x24]=t1;}
SPILL;S.call(r1,0);return;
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
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r6=r6;S.r7=r7;S.n0=n0;S.n1=n1;S.n2=n2;S.n3=n3;S.n4=n4;S.n5=n5;S.n7=n7;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m6=m6;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r6=S.r6;r7=S.r7;n0=S.n0;n1=S.n1;n2=S.n2;n3=S.n3;n4=S.n4;n5=S.n5;n7=S.n7;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m6=S.m6;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_81f(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r6=S.r6;u32 r7=S.r7;u32 n0=S.n0;u32 n1=S.n1;u32 n2=S.n2;u32 n3=S.n3;u32 n4=S.n4;u32 n5=S.n5;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m6=S.m6;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc2007=0;int lcb66=0;int lcb80=0;int lca33=0;int lca6b=0;int lcae1=0;int lcb04=0;int lcb26=0;int lcb40=0;int lcba4=0;int lc452=0;int lc2d9d=0;int lc2daa=0;int lc2dae=0;int lc2dc4=0;int lc2de2=0;int lc1e90=0;int lc2782=0;
goto L81f;
L44a:;{r0=(50494)&0xffffff;}
{a=0;fz=fe=0;fv=0;n0=(261)&0xffffff;}
{x0=5646;}
{r1=(1746)&0xffffff;}
lc452=25;if(!lc452)goto L457;
L454:;{int t1=x0;u32 t2=r0;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r0;r0=(r0+n0)&0xffffff;X[tox(t2)]=t1;}
{int t1=lim(a);u32 t2=r1;r1=(r1+1)&0xffffff;X[tox(t2)]=t1;} E452:if(--lc452>0)goto L454;
L457:;SPILL;return;
L494:;{a=0;fz=fe=0;fv=0;r1=(1746)&0xffffff;}
{n4=(10)&0xffffff;}
{int t1=lim(a);X[0x6eb]=t1;}
{int t1=sx(b>>32);y0=t1;}
goto L4a0;
L49b:;{u32 t1=r4;{u32&r=t1;r=(r+n4)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{int t1=sx(r1);{u64 q=((i64)y0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;X[0x10]=t1;}
if(fz!=0)goto L4a0;
{SPILL;f_47c(S);FILL;}
{r1=(r1-1)&0xffffff;}
L4a0:;{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;b=0;fz=fe=0;fv=0;x1=t2;}
{int t1=x1;{u64 q=((i64)x1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r4=(t1)&0xffffff;}
if(fz!=0)goto L49b;
SPILL;return;
L81f:;{int t1=X[0x28];a=(i64)(t1)<<32;}
{b=0;fz=fe=0;fv=0;x0=-720896;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;r0=(1912)&0xffffff;}
if(fz!=0)goto Labe;
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;set1(b,t2);}
{bool c=(sx(b>>32)>>22&1);if(c)goto L94e;}
{{i64 s=b;int n=18;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{set1(a,(int)(a>>32)&(15));fz=sx(a>>32);fv=0;}
{{u32 s=(b>>32)&0xffffff;int n=16;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;}
{int t1=sx(a>>32);x0=t1;}
{set1(b,(int)(b>>32)&(3));fz=sx(b>>32);fv=0;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;set1(a,t2);}
{{u32 s=(a>>32)&0xffffff;int n=16;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;}
{{u32 s=(b>>32)&0xffffff;int n=7;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;{u64 q=a;b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;a=(i64)(t2)<<32;}
{int t1=sx(b>>32);n0=(t1)&0xffffff;}
{set0(b,2358);}
{fv=__builtin_add_overflow(b,((i64)x0*214<<9),&b);fz=fe=b;}
{int t1=sx(b>>8);r0=(t1)&0xffffff;}
{{u32 s=(a>>32)&0xffffff;int n=16;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;}
{int t1=sx(n0);b=(i64)(t1)<<32;}
{SPILL;f_2728(S);FILL;}
if(fz!=0)goto L860;
{int t1=sx(a>>32);u32 t2=r0;{u32&r=t2;r=(r+n0)&0xffffff;}X[tox(t2)]=t1;}
{{u64 q=((i64)3<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)!=fv)goto L843;
{{u64 q=((i64)311<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if(fz==0){b=((i64)x0<<32);r3=r0;}
if(fz==0)goto La67;
L843:;{{u64 q=((i64)128<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz<0)!=fv)goto L11c3;
if(fz==0)goto L858;
{{u64 q=((i64)129<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if(fz==0)goto L884;
{{u64 q=((i64)144<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz<0)!=fv)goto L86a;
if(fz==0)goto L861;
{{u64 q=((i64)145<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if(fz==0)goto L879;
{{u64 q=((i64)159<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz==0||(fz<0)!=fv))goto L873;
goto L11c3;
L858:;{a=((i64)x0<<32);b=(i64)(7554)<<32;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{{u64 q=a;b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{{u64 q=((i64)8<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
{int t1=sx(b>>32);r6=(t1)&0xffffff;}
if((fz<0)!=fv)goto L1fe1;
L860:;SPILL;return;
L861:;{a=((i64)x0<<32);r0=(2502)&0xffffff;}
{fz=fe=a;fv=0;r1=(1736)&0xffffff;}
if(fz!=0)goto L872;
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;b=0;fz=fe=0;fv=0;a=(i64)(t2)<<32;}
{set1(b,8);}
goto L1fe5;
L86a:;{a=((i64)x0<<32);b=(i64)(7554)<<32;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{{u64 q=a;b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{{u64 q=((i64)8<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
{int t1=sx(b>>32);r6=(t1)&0xffffff;}
if((fz<0)!=fv)goto L2031;
L872:;SPILL;return;
L873:;{a=((i64)x0<<32);r0=(2502)&0xffffff;}
{fz=fe=a;fv=0;r1=(1736)&0xffffff;}
if(fz==0)goto L2033;
L879:;{b=((i64)x0<<32);x0=1697;}
{{u64 q=((i64)3<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz==0||(fz<0)!=fv))goto L888;
{{u32 s=(a>>32)&0xffffff;int n=16;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;}
{int t1=sx(r0);b=(i64)(t1)<<32;}
{int t1=sx(a>>32);a=(i64)(t1)<<32;}
{{u64 q=((i64)405<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
goto Ld80;
L884:;{b=((i64)x0<<32);x0=1696;}
{{u64 q=((i64)3<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz!=0&&(fz<0)==fv))goto L872;
L888:;{int t1=sx(a>>32);x1=t1;}
{{i64 s=b;int n=2;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{int t1=x1;{u64 q=a;b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;a=(i64)(t1)<<32;}
{{u32 s=(b>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{{i64 s=a;int n=16;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
goto Ld80;
L88f:;{{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;x0=983040;}
if(fz!=0)goto L8df;
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;set1(a,(int)(a>>32)&(x0));fz=sx(a>>32);fv=0;x1=t2;}
{int t1=x1;set0(a,t1);}
{{i64 s=a;int n=16;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{set0(b,2358);}
{int t1=sx(a>>32);x1=t1;}
{fv=__builtin_add_overflow(b,((i64)x1*214<<9),&b);fz=fe=b;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;x0=t2;}
{int v=sx(a>>8);fc=v>>6&1;set0(a,sx(v&~0x40));}
if(fc)goto L8d5;
{int t1=sx(b>>8);r0=(t1)&0xffffff;}
{set0(b,59446);}
{fv=__builtin_add_overflow(b,((i64)x1*12<<9),&b);fz=fe=b;}
{int t1=sx(b>>8);r2=(t1)&0xffffff;}
{int t1=sx(a>>8);b=0;fz=fe=0;fv=0;n2=(t1)&0xffffff;}
{int t1=sx(a>>8);a=((i64)x0<<32);y0=t1;}
{{u32 s=(a>>32)&0xffffff;int n=16;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;}
{int t1=sx(a>>32);u32 t2=r2;{u32&r=t2;r=(r+n2)&0xffffff;}{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;X[tox(t2)]=t1;}
if(fz!=0)goto L8b5;
{int t1=sx(a>>32);u32 t2=r0;{u32&r=t2;r=(r+0x183)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r0;{u32&r=t1;r=(r+0x182)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{{i64 s=b;int n=7;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{int t1=sx(a>>32);set1(b,t1);}
{{i64 s=b;int n=7;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
L8ae:;{int t1=sx(a>>32);u32 t2=r0;{u32&r=t2;r=(r+0x182)&0xffffff;}X[tox(t2)]=t1;}
{int t1=sx(r0);b=((i64)x1<<32);y0=t1;}
{{u32 s=(b>>32)&0xffffff;int n=16;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{int t1=sx(r0);r3=(t1)&0xffffff;}
{int t1=sx(b>>32);x0=t1;}
goto La55;
L8b5:;{{u64 q=((i64)1<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if(fz!=0)goto L8bc;
{u32 t1=r0;{u32&r=t1;r=(r+0x183)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{{u32 s=(b>>32)&0xffffff;int n=7;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
goto L8ae;
L8bc:;{{u64 q=((i64)2<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if(fz!=0)goto L8c2;
{int t1=sx(r0);a=((i64)x0*x0<<9);fv=0;fz=fe=a;b=(i64)(t1)<<32;}
{{u64 q=((i64)404<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
goto Ld80;
L8c2:;{{u64 q=((i64)3<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if(fz!=0)goto L8cf;
{a=((i64)x0<<32);b=(i64)(-8388608)<<32;}
{{i64 q=(i64)((u64)a<<1);fv=(q^a)<0;fc=((u64)q+(u64)b)<(u64)q;fv|=__builtin_add_overflow(q,b,&a);}fz=fe=a;}
{int t1=lim(a);u32 t2=r0;{u32&r=t2;r=(r+0x1a9)&0xffffff;}X[tox(t2)]=t1;}
goto Ld8b;
L8c9:;{{u64 q=((i64)64<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{{u32 s=(a>>32)&0xffffff;int n=9;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;}
{int t1=sx(a>>32);u32 t2=r0;{u32&r=t2;r=(r+0x1aa)&0xffffff;}X[tox(t2)]=t1;}
goto Ld8b;
L8cf:;{{u64 q=((i64)6<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if(fz==0)goto L8c9;
{{u64 q=((i64)9<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz!=0&&(fz<0)==fv))goto L8df;
{b=((i64)x1<<32);}
goto L494;
L8d5:;{int t1=sx(a>>8);r2=(t1)&0xffffff;}
{int t1=sx(a>>8);b=(i64)(t1)<<32;}
{a=((i64)x0*128<<9);fv=0;fz=fe=a;}
{{u64 q=((i64)18<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
{int t1=sx(a>>32);u32 t2=r2;{u32&r=t2;r=(r+0xe816)&0xffffff;}X[tox(t2)]=t1;}
if(fz==0)goto Lc10;
{{u64 q=((i64)17<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if(fz==0)goto L945;
L8df:;SPILL;return;
L8e0:;{{u64 q=((i64)x1<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;x0=4194304;}
if(fz!=0)goto L88f;
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;a=(i64)(t2)<<32;}
{{u32 s=(a>>32)&0xffffff;int n=16;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;}
{b=a;x1=1824;}
{int t1=X[atx(r0)];{u64 q=((i64)x1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x0=t1;}
{{u64 q=((i64)75<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz!=0&&(fz<0)==fv))goto L92c;
{int t1=sx(b>>32);b=((i64)x0<<32);r1=(t1)&0xffffff;}
{{u32 s=(b>>32)&0xffffff;int n=16;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;}
{int t1=X[atx(r1)];x1=t1;}
{int t1=sx(b>>32);{u64 q=((i64)x1<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;X[tox(r1)]=t1;}
if(fz==0)goto L93b;
{{u64 q=((i64)55<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0)goto L940;
{{u64 q=((i64)60<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz!=0&&(fz<0)==fv))goto L92c;
{int v=X[0x19];fc=v>>12&1;X[0x19]=sx(v|0x1000);}
{{u64 q=((i64)57<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0)goto L44a;
{{u64 q=((i64)48<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0)goto L8fe;
{fz=fe=b;fv=0;}
if(fz!=0)goto L93b;
{int v=X[0x7];fc=v>>23&1;X[0x7]=sx(v&~0x800000);}
goto Lc0a;
L8fe:;{{u64 q=((i64)1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0)goto L916;
{x0=-1048576;}
{int t1=X[0x6];a=(i64)(t1)<<32;}
{int t1=lim(b);set1(a,(int)(a>>32)|(x0));fz=sx(a>>32);fv=0;X[0x0]=t1;}
{int t1=sx(a>>32);b=0;fz=fe=0;fv=0;X[0x6]=t1;}
{int t1=lim(b);X[0x758]=t1;}
{SPILL;f_44a(S);FILL;}
{SPILL;f_1bf4(S);FILL;}
{bool c=(X[0x0]>>0&1);if(c)goto L913;}
{int v=X[0x6];fc=v>>18&1;X[0x6]=sx(v&~0x40000);}
{SPILL;f_93c(S);FILL;}
{SPILL;f_d14(S);FILL;}
{a=0;fz=fe=0;fv=0;r1=(1826)&0xffffff;}
goto L91f;
L913:;{int v=X[0x6];fc=v>>18&1;X[0x6]=sx(v|0x40000);}
L914:;goto L25d9;
L916:;{bool c=(X[0x6]>>18&1)==0;if(c)goto L91a;}
{{u64 q=((i64)34<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0)goto L914;
L91a:;{{u64 q=((i64)2<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
if(fz<0)goto L92c;
{int v=sx(r1);fc=v>>0&1;r1=(sx(v&~0x1))&0xffffff;}
{{u64 q=((i64)32<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)==fv)goto L92c;
L91f:;{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;b=a;a=(i64)(t2)<<32;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;{u32 s=(b>>32)&0xffffff;int n=1;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;x0=t2;}
{{u32 s=(b>>32)&0xffffff;int n=16;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{{u32 s=(a>>32)&0xffffff;int n=7;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;}
{set1(a,(int)(a>>32)|(x0));fz=sx(a>>32);fv=0;x0=2358;}
{int t1=sx(b>>32);b=((i64)x0<<32);x0=t1;}
{fv=__builtin_add_overflow(b,((i64)x0*54784<<9),&b);fz=fe=b;}
{int t1=sx(b>>32);y0=t1;}
{int t1=sx(b>>32);r3=(t1)&0xffffff;}
goto La55;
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
L93b:;SPILL;return;
L940:;{int v=X[0x19];fc=v>>12&1;X[0x19]=sx(v|0x1000);}
{a=((i64)x0*x0<<9);fv=0;fz=fe=a;b=(i64)(23)<<32;}
{bool c=(X[0x6]>>18&1)==0;if(c)goto Ld80;}
L945:;{int t1=X[0x757];b=0;fz=fe=0;fv=0;x0=t1;}
{int t1=X[0xe827];x1=t1;}
{a=((i64)x1*x0<<9);fv=0;fz=fe=a;set1(b,23);}
{{i64 s=a;int n=32;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{int t1=lim(a);x0=t1;}
{a=((i64)x0*x0<<9);fv=0;fz=fe=a;}
goto Ld80;
L94e:;{a=b;x0=-1048576;}
{set1(b,(int)(b>>32)&(x0));fz=sx(b>>32);fv=0;x0=5242880;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;x1=6291456;}
if(fz!=0)goto L8e0;
{int t1=X[atx(r0)];b=(i64)(t1)<<32;}
{set1(a,(int)(a>>32)^(x0));fz=sx(a>>32);fv=0;x0=2358;}
{{i64 s=b;int n=19;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{set1(b,(int)(b>>32)&(15));fz=sx(b>>32);fv=0;}
{{u64 q=((i64)2337<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{int t1=sx(a>>32);a=((i64)x0<<32);x0=t1;}
{int t1=sx(b>>32);r1=(t1)&0xffffff;}
{fv=__builtin_add_overflow(a,((i64)x0*54784<<9),&a);fz=fe=a;}
{int t1=X[atx(r1)];r1=(t1)&0xffffff;}
{int t1=sx(a>>32);r3=(t1)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;a=(i64)(t2)<<32;}
{{i64 s=a;int n=9;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{int t1=X[atx(r0)];b=(i64)(t1)<<32;}
{{i64 s=b;int n=16;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{int t1=sx(r3);{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;y0=t1;}
{set1(a,(int)(a>>32)&(1023));fz=sx(a>>32);fv=0;}
SPILL;S.call(r1,0);return;
La2d:;{r0=(2744)&0xffffff;}
{n0=(428)&0xffffff;}
{r2=(1826)&0xffffff;}
lca33=16;if(!lca33)goto La3b;
La35:;{set1(b,127);}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+n0)&0xffffff;x0=t2;}
{int t1=x0;set1(b,(int)(b>>32)&(x0));fz=sx(b>>32);fv=0;a=(i64)(t1)<<32;}
{{u32 s=(a>>32)&0xffffff;int n=7;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;}
{int t1=sx(a>>32);u32 t2=r2;r2=(r2+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=sx(b>>32);u32 t2=r2;r2=(r2+1)&0xffffff;X[tox(t2)]=t1;} Ea33:if(--lca33>0)goto La35;
La3b:;SPILL;return;
La55:;{b=((i64)x0<<32);x0=1048576;}
{{u32 s=(b>>32)&0xffffff;int n=16;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;}
{{i64 s=a;int n=7;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{int t1=lim(b);b=((i64)x0<<32);x0=t1;}
{{u32 s=(b>>32)&0xffffff;int n=(x0&63);fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{int t1=sx(r3);r0=(t1)&0xffffff;}
{int t1=sx(a>>32);u32 t2=r3;{u32&r=t2;r=(r+0x183)&0xffffff;}X[tox(t2)]=t1;}
{{i64 s=a;int n=7;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{int t1=sx(b>>32);X[0x18]=t1;}
{int t1=sx(a>>32);u32 t2=r0;{u32&r=t2;r=(r+0x182)&0xffffff;}X[tox(t2)]=t1;}
{int t1=x0;n7=(t1)&0xffffff;}
{SPILL;f_274e(S);FILL;}
{int t1=sx(n7);a=0;fz=fe=0;fv=0;b=(i64)(t1)<<32;}
{SPILL;f_a67(S);FILL;}
goto La2d;
La67:;{int t1=sx(r3);a=0;fz=fe=0;fv=0;r4=(t1)&0xffffff;}
{n4=(406)&0xffffff;}
{r4=(r4+n4)&0xffffff;}
lca6b=8;if(!lca6b)goto La6f;
La6d:;{int t1=lim(a);u32 t2=r4;r4=(r4+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=lim(a);u32 t2=r4;r4=(r4+1)&0xffffff;X[tox(t2)]=t1;} Ea6b:if(--lca6b>0)goto La6d;
La6f:;{SPILL;f_1acd(S);FILL;}
goto L494;
Laa5:;{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;x0=t2;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;a=(i64)(t2)<<32;}
{{u32 s=(a>>32)&0xffffff;int n=8;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;{u64 q=a;b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;a=(i64)(t2)<<32;}
{{u32 s=(a>>32)&0xffffff;int n=16;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;}
{{u64 q=a;b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r1=(1900)&0xffffff;}
{{u64 q=((i64)8259073<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if(fz!=0)goto Laf1;
{int t1=X[0x745];b=((i64)x0<<32);a=(i64)(t1)<<32;}
{{u32 s=(b>>32)&0xffffff;int n=16;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;}
{{u64 q=a;fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;n2=(15)&0xffffff;}
if(fz==0)goto Laba;
{{u64 q=((i64)127<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0)goto Laba;
{{u64 q=((i64)127<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if(fz!=0)goto Laf1;
Laba:;{int t1=sx(n2);u32 t2=r1;r1=(r1+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=sx(b>>32);u32 t2=r1;r1=(r1+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=sx(a>>32);X[tox(r1)]=t1;}
goto Lae6;
Labe:;{int t1=X[0x29];a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;x1=4063232;}
if(fz==0)goto Laf1;
{{u64 q=((i64)1912<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;b=(i64)(t2)<<32;}
{int t1=sx(a>>32);a=0;fz=fe=0;fv=0;r1=(t1)&0xffffff;}
{{u64 q=((i64)x1<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;x1=1245184;}
if(fz!=0)goto Laa5;
{int t1=sx(m4);X[tox(r1)]=t1;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;b=(i64)(t2)<<32;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;{u64 q=((i64)x1<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;b=(i64)(t2)<<32;}
if(fz!=0)goto Laf1;
{int t1=X[0x745];a=(i64)(t1)<<32;}
{{u32 s=(b>>32)&0xffffff;int n=16;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;}
{{u64 q=((i64)127<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if(fz==0){a=b;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;{u64 q=a;fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;b=(i64)(t2)<<32;}
if(fz!=0)goto Laf1;
{x1=7340032;}
{{u64 q=((i64)x1<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;x1=7274496;}
if((fz<0)==fv)goto L2361;
{{u64 q=((i64)x1<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;x1=2097152;}
if(fz==0)goto L2e33;
{{u64 q=((i64)x1<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;x1=1310720;}
if(fz==0)goto Lb92;
if((fz!=0&&(fz<0)==fv))goto Laf1;
{bool c=(sx(b>>32)>>20&1);if(c)goto Laf2;}
{r1=(1900)&0xffffff;}
lcae1=3;if(!lcae1)goto Lae6;
Lae3:;{{u32 s=(b>>32)&0xffffff;int n=16;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;x1=t2;}
{int t1=sx(b>>32);u32 t2=r1;r1=(r1+1)&0xffffff;b=((i64)x1<<32);X[tox(t2)]=t1;} Eae1:if(--lcae1>0)goto Lae3;
Lae6:;{bool c=(X[0x6]>>12&1);if(c)goto Laf1;}
;
for(int q=2;q>0;q--){}
;
Laf1:;SPILL;return;
Laf2:;{{u64 q=((i64)x1<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;x1=1114112;}
if(fz==0)goto Laff;
{r2=(1918)&0xffffff;}
{a=(i64)(383)<<32;}
{x0=401;}
{{u64 q=((i64)x1<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;x1=416;}
if((fz!=0&&(fz<0)==fv)){a=((i64)x0<<32);}
if(fz==0){a=((i64)x1<<32);}
goto Lb03;
Laff:;{int t1=X[0x29];a=(i64)(t1)<<32;}
{{u64 q=((i64)5<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{r2=(1916)&0xffffff;}
Lb03:;{u32 t1=r2;int t2=X[atx(t1)];int t3=lim(a);r2=(r2+1)&0xffffff;a=0;fz=fe=0;fv=0;x0=t2;y0=t3;}
lcb04=y0&0xffffff;if(!lcb04)goto Lb07;
Lb06:;{u32 t1=r2;int t2=X[atx(t1)];r2=(r2+1)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t2;} Eb04:if(--lcb04>0)goto Lb06;
Lb07:;{int v=sx(a>>32);fc=v>>23&1;set1(a,sx(v&~0x800000));}
{x1=1179648;}
{set1(a,(int)(a>>32)^(x0));fz=sx(a>>32);fv=0;y1=8323072;}
if(fz==0)goto Lb0e;
{a=((i64)x0<<32);}
{{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0)goto Laf1;
Lb0e:;{set1(a,18);}
{int t1=sx(a>>32);X[0x76c]=t1;}
{{u64 q=((i64)x1<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;x1=1310720;}
if(fz==0)goto L2d73;
{SPILL;f_ae6(S);FILL;}
{{u64 q=((i64)x1<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;x1=1048576;}
if(fz==0)goto Lba2;
{{u64 q=((i64)x1<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;x1=8323072;}
if(fz==0)goto Lb47;
{a=0;fz=fe=0;fv=0;x0=1114112;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;b=(i64)(t2)<<32;}
if(fz!=0)goto Laf1;
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;{u64 q=((i64)x1<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;x1=t2;}
if(fz==0)goto Lb3c;
{bool c=(X[0x6]>>15&1);if(c)goto Lb4c;}
{r1=(86016)&0xffffff;}
{r4=(59830)&0xffffff;}
{r3=(59862)&0xffffff;}
lcb26=416;if(!lcb26)goto Lb38;
Lb28:;{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+1)&0xffffff;a=(i64)(t2)<<32;}
{{i64 s=a;int n=8;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{int t1=(int)(a>>56);x0=t1;}
{{i64 s=a;int n=8;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{int t1=(int)(a>>56);y1=t1;}
{{i64 s=a;int n=8;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;b=(i64)(t2)<<32;}
{{u32 s=(b>>32)&0xffffff;int n=16;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;}
{int t1=(int)(a>>56);{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;x0=t1;}
if((fz<0)!=fv){b=((i64)x0<<32);}
{int t1=sx(r4);{u64 q=((i64)y1<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;a=(i64)(t1)<<32;}
if((fz!=0&&(fz<0)==fv)){b=((i64)x0<<32);}
{{u64 q=((i64)59886<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)==fv){r4=r3;}
{int t1=sx(b>>32);u32 t2=r1;r1=(r1+1)&0xffffff;a=((i64)x1<<32);Y[toy(t2)]=t1;} Eb26:if(--lcb26>0)goto Lb28;
Lb38:;{{u32 s=(a>>32)&0xffffff;int n=16;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;}
{int v=X[0x7];fc=v>>22&1;X[0x7]=sx(v|0x400000);}
goto L25a7;
Lb3c:;{bool c=(X[0x6]>>18&1)==0;if(c)goto Laf1;}
{r1=(10240)&0xffffff;}
lcb40=416;if(!lcb40)goto Lb45;
Lb42:;{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;a=(i64)(t2)<<32;}
{{u32 s=(a>>32)&0xffffff;int n=16;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;}
{int t1=sx(a>>32);u32 t2=r1;r1=(r1+1)&0xffffff;X[tox(t2)]=t1;} Eb40:if(--lcb40>0)goto Lb42;
Lb45:;goto L25f0;
Lb47:;{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;b=(i64)(t2)<<32;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;{u64 q=((i64)x1<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;a=(i64)(t2)<<32;}
if(fz==0)goto Lb73;
{bool c=(X[0x6]>>15&1)==0;if(c)goto Lb5e;}
Lb4c:;{bool c=(X[0x6]>>4&1);if(c)goto Lb56;}
{int t1=X[0x3c];a=(i64)(t1)<<32;}
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{set1(a,(int)(a>>32)&(63));fz=sx(a>>32);fv=0;}
{{u64 q=((i64)12160<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{int t1=sx(a>>32);X[0x3c]=t1;}
SPILL;return;
Lb56:;{int t1=X[0x33];a=(i64)(t1)<<32;}
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{set1(a,(int)(a>>32)&(127));fz=sx(a>>32);fv=0;}
{{u64 q=((i64)11520<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{int t1=sx(a>>32);X[0x33]=t1;}
SPILL;return;
Lb5e:;{{u32 s=(b>>32)&0xffffff;int n=9;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;}
{{u32 s=(a>>32)&0xffffff;int n=16;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;}
{{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{set1(a,(int)(a>>32)&(1023));fz=sx(a>>32);fv=0;}
{y0=59030;}
{int t1=y0;r3=(t1)&0xffffff;}
lcb66=383;if(!lcb66)goto Lb6b;
Lb68:;{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;b=(i64)(t2)<<32;}
{{u32 s=(b>>32)&0xffffff;int n=16;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;}
{int t1=sx(b>>32);u32 t2=r3;r3=(r3+1)&0xffffff;X[tox(t2)]=t1;} Eb66:if(--lcb66>0)goto Lb68;
Lb6b:;{int t1=y0;r0=(t1)&0xffffff;}
{int t1=lim(a);n0=(t1)&0xffffff;}
{SPILL;f_2718(S);FILL;}
{int t1=y0;r3=(t1)&0xffffff;}
{int t1=sx(n0);a=(i64)(t1)<<32;}
goto L27d5;
Lb73:;{{u32 s=(a>>32)&0xffffff;int n=16;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;}
{set1(a,(int)(a>>32)&(15));fz=sx(a>>32);fv=0;}
{set0(b,2358);}
{int t1=sx(a>>32);x0=t1;}
{{u64 q=((i64)192<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{fv=__builtin_add_overflow(b,((i64)x0*214<<9),&b);fz=fe=b;}
{int t1=sx(a>>32);X[0x76c]=t1;}
{int t1=sx(b>>8);r2=(t1)&0xffffff;}
{int t1=sx(b>>8);n2=(t1)&0xffffff;}
lcb80=383;if(!lcb80)goto Lb85;
Lb82:;{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;b=(i64)(t2)<<32;}
{{u32 s=(b>>32)&0xffffff;int n=16;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;}
{int t1=sx(b>>32);u32 t2=r2;r2=(r2+1)&0xffffff;X[tox(t2)]=t1;} Eb80:if(--lcb80>0)goto Lb82;
Lb85:;{b=(i64)(1048576)<<32;}
{{u32 s=(b>>32)&0xffffff;int n=(x0&63);fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{int t1=X[0x6];x1=t1;}
{set1(b,(int)(b>>32)|(x1));fz=sx(b>>32);fv=0;}
{int t1=sx(b>>32);b=((i64)x0<<32);X[0x6]=t1;}
{int t1=x0;n0=(t1)&0xffffff;}
{int t1=sx(n2);r0=(t1)&0xffffff;}
{SPILL;f_2718(S);FILL;}
{int t1=sx(n0);b=(i64)(t1)<<32;}
{int t1=sx(n2);r3=(t1)&0xffffff;}
goto La67;
Lb92:;{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;a=(i64)(t2)<<32;}
{{u32 s=(a>>32)&0xffffff;int n=16;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;}
{set1(a,(int)(a>>32)&(15));fz=sx(a>>32);fv=0;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;x0=t2;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;b=(i64)(t2)<<32;}
{{u32 s=(b>>32)&0xffffff;int n=7;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;}
{int t1=sx(a>>32);set1(b,(int)(b>>32)|(x0));fz=sx(b>>32);fv=0;x0=t1;}
{{u64 q=((i64)192<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{{u32 s=(b>>32)&0xffffff;int n=9;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;}
{int t1=sx(a>>32);X[0x76c]=t1;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;a=(i64)(t2)<<32;}
{SPILL;f_831(S);FILL;}
goto Lae6;
Lba2:;{r2=(1824)&0xffffff;}
lcba4=72;if(!lcba4)goto Lba9;
Lba6:;{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;a=(i64)(t2)<<32;}
{{u32 s=(a>>32)&0xffffff;int n=16;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;}
{int t1=sx(a>>32);u32 t2=r2;r2=(r2+1)&0xffffff;X[tox(t2)]=t1;} Eba4:if(--lcba4>0)goto Lba6;
Lba9:;{set1(b,192);}
{int v=X[0x19];fc=v>>12&1;X[0x19]=sx(v|0x1000);}
{int t1=sx(b>>32);X[0x76c]=t1;}
{SPILL;f_ae6(S);FILL;}
goto L92c;
Lc0a:;{int t1=X[0xa7c];a=(i64)(t1)<<32;}
{bool c=(X[0x6]>>18&1)==0;if(c)goto Lc10;}
{int t1=X[0xe828];a=(i64)(t1)<<32;}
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
Ld8b:;{r5=(1746)&0xffffff;}
{n2=(8)&0xffffff;}
goto Ld94;
Ld8f:;{int t1=sx(r0);a=(i64)(t1)<<32;}
{u32 t1=r2;{u32&r=t1;r=(r+n2)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0){SPILL;f_1096(S);FILL;}
Ld94:;{u32 t1=r5;int t2=X[atx(t1)];r5=(r5+1)&0xffffff;a=0;fz=fe=0;fv=0;x0=t2;}
{int t1=x0;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r2=(t1)&0xffffff;}
if(fz!=0)goto Ld8f;
SPILL;return;
L11c3:;{{u64 q=((i64)326<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if(fz==0)goto L11f0;
{int t1=sx(b>>32);n0=(t1)&0xffffff;}
{{u64 q=((i64)9224<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{{u64 q=((i64)9466<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz<0)==fv)goto L1255;
{int t1=sx(b>>32);a=0;fz=fe=0;fv=0;r1=(t1)&0xffffff;}
{r4=(9466)&0xffffff;}
{set1(a,15);}
{int t1=X[atx(r1)];x0=t1;}
{bool c=(x0>>7&1);if(c)goto L1255;}
{int t1=x0;set1(a,(int)(a>>32)&(x0));fz=sx(a>>32);fv=0;b=(i64)(t1)<<32;}
{int t1=sx(a>>32);fz=fe=b;fv=0;n4=(t1)&0xffffff;}
if(fz==0)goto L11ef;
{u32 t1=r4;{u32&r=t1;r=(r+n4)&0xffffff;}int t2=X[atx(t1)];r4=(t2)&0xffffff;}
{{u32 s=(b>>32)&0xffffff;int n=8;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;}
{{u64 q=((i64)196<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{r3=(1746)&0xffffff;}
{int t1=sx(b>>32);y1=t1;}
{n2=(8)&0xffffff;}
{int t1=sx(r0);x1=t1;}
goto L11ec;
L11e0:;{u32 t1=r2;{u32&r=t1;r=(r+n2)&0xffffff;}int t2=X[atx(t1)];{u64 q=((i64)y1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t2)<<32;}
{u32 t1=r0;{u32&r=t1;r=(r+n0)&0xffffff;}int t2=X[atx(t1)];{u64 q=((i64)x1<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;y0=t2;}
if(fz!=0)goto L11ec;
{u32 t1=r2;{u32&r=t1;r=(r+0x12)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{int t1=sx(a>>32);u32 t2=r2;{u32&r=t2;r=(r+0x12)&0xffffff;}X[tox(t2)]=t1;}
{int t1=y0;{u64 q=a;fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;a=(i64)(t1)<<32;}
if(fz==0)goto L11ea;
{int t1=sx(b>>32);r1=(t1)&0xffffff;}
{u32 t1=r2;{u32&r=t1;r=(r+0x11)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=x0;X[tox(r1)]=t1;}
L11ea:;{SPILL;S.call(r4,0);FILL;}
{int t1=lim(a);u32 t2=r2;{u32&r=t2;r=(r+0x11)&0xffffff;}X[tox(t2)]=t1;}
L11ec:;{int t1=X[atx(r3)];a=(i64)(t1)<<32;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+1)&0xffffff;fz=fe=a;fv=0;r2=(t2)&0xffffff;}
if(fz!=0)goto L11e0;
L11ef:;SPILL;return;
L11f0:;{int t1=sx(r0);a=(i64)(t1)<<32;}
{{u64 q=((i64)2358<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0)goto Lc0a;
SPILL;return;
L1255:;{r4=(1746)&0xffffff;}
goto L125e;
L1258:;{u32 t1=r2;{u32&r=t1;r=(r+0x8)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{int t1=sx(r0);x0=t1;}
{int t1=sx(r4);{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;X[0x10]=t1;}
{int t1=sx(r2);X[0x14]=t1;}
if(fz==0){SPILL;f_f66(S);FILL;}
{int t1=X[0x10];r4=(t1)&0xffffff;}
L125e:;{int t1=X[atx(r4)];a=(i64)(t1)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+1)&0xffffff;fz=fe=a;fv=0;r2=(t2)&0xffffff;}
if(fz!=0)goto L1258;
SPILL;return;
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
L1fe1:;{u32 t1=r6;int t2=Y[aty(t1)];r6=(r6+1)&0xffffff;r0=(t2)&0xffffff;}
{int t1=Y[aty(r6)];r1=(t1)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;b=0;fz=fe=0;fv=0;a=(i64)(t2)<<32;}
{set1(b,5);}
L1fe5:;{u32 t1=r0;int t2=X[atx(t1)];r0=(r0-1)&0xffffff;{u64 q=b;fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;b=(i64)(t2)<<32;}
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
L2031:;{u32 t1=r6;int t2=Y[aty(t1)];r6=(r6+1)&0xffffff;r0=(t2)&0xffffff;}
{int t1=Y[aty(r6)];r1=(t1)&0xffffff;}
L2033:;{a=0;fz=fe=0;fv=0;r2=(7562)&0xffffff;}
{int t1=X[atx(r0)];n2=(t1)&0xffffff;}
{int v=X[0x6];fc=v>>11&1;X[0x6]=sx(v|0x800);}
{u32 t1=r2;{u32&r=t1;r=(r+n2)&0xffffff;}int t2=Y[aty(t1)];r2=(t2)&0xffffff;}
{u32 t1=r1;{u32&r=t1;r=(r+0x5)&0xffffff;}int t2=X[atx(t1)];r5=(t2)&0xffffff;}
SPILL;S.call(r2,0);return;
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
L2361:;{r0=(1912)&0xffffff;}
{x0=4063232;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;a=(i64)(t2)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x0=1245184;}
if(fz!=0)goto L2374;
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;a=(i64)(t2)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x0=8323072;}
if(fz!=0)goto L2374;
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;a=(i64)(t2)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x0=7536640;}
if(fz!=0)goto L2374;
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;a=(i64)(t2)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=65536;}
if(fz==0)goto L2375;
SPILL;return;
L2374:;SPILL;return;
L2375:;{a=0;fz=fe=0;fv=0;r1=(11309)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;b=0;fz=fe=0;fv=0;set1(a,t2);}
{{u32 s=(a>>32)&0xffffff;int n=16;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;}
{set1(a,(int)(a>>32)&(3));fz=sx(a>>32);fv=0;}
{int t1=lim(b);X[0x31]=t1;}
{set1(b,12);}
{int t1=sx(a>>32);n1=(t1)&0xffffff;}
{x1=2240000;}
{u32 t1=r1;{u32&r=t1;r=(r+n1)&0xffffff;}int t2=X[atx(t1)];fz=fe=a;fv=0;x0=t2;}
if(fz==0){b=((i64)x1<<32);}
{}
{}
{SPILL;f_238f(S);FILL;}
{int t1=sx(a>>32);X[0x2e]=t1;}
{SPILL;f_238f(S);FILL;}
{int t1=sx(a>>32);X[0x2d]=t1;}
{int t1=X[0x2e];x0=t1;}
{b=a;x1=2796203;}
{int t1=sx(a>>32);fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;X[0x30]=t1;}
{int t1=sx(b>>32);X[0x2f]=t1;}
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
L25f0:;{SPILL;f_2564(S);FILL;}
{int v=X[0x6];fc=v>>17&1;X[0x6]=sx(v|0x20000);}
{int t1=X[0xab8];a=(i64)(t1)<<32;}
{y0=2358;}
goto L274e;
L274e:;{int t1=y0;r3=(t1)&0xffffff;}
{r0=(10123)&0xffffff;}
{y0=6400;}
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
L2d73:;{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;y1=t2;}
{a=((i64)y1<<32);x0=5242880;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x0=7733248;}
if((fz<0)!=fv)goto L2e30;
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;a=(i64)(t2)<<32;}
if((fz!=0&&(fz<0)==fv))goto L2e30;
{int t1=X[0x2fc0];fz=fe=a;fv=0;b=(i64)(t1)<<32;}
if(fz!=0)goto L2d8d;
{int t1=X[0x6];a=(i64)(t1)<<32;}
{{u32 s=(a>>32)&0xffffff;int n=4;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;}
{{u32 s=(a>>32)&0xffffff;int n=4;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;}
{int v=sx(a>>32);fc=v>>9&1;set1(a,sx(v|0x200));}
{int v=X[0x7];fc=v>>21&1;X[0x7]=sx(v|0x200000);}
{set1(b,664);}
{x0=65536;}
{int t1=sx(a>>32);a=0;fz=fe=0;fv=0;X[0x6]=t1;}
{int t1=sx(b>>32);b=0;fz=fe=0;fv=0;X[0x6cc]=t1;}
{int t1=x0;X[0x2fc1]=t1;}
{int t1=y1;X[0x2fc2]=t1;}
{int t1=lim(a);X[0x2fc0]=t1;}
L2d8d:;{{u32 s=(a>>32)&0xffffff;int n=16;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;{u64 q=a;fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;a=(i64)(t2)<<32;}
if(fz!=0)goto L2e30;
{int t1=X[0x2fc1];fz=fe=a;fv=0;r5=(t1)&0xffffff;}
if(fz!=0)goto L2e30;
{bool c=(X[0x7]>>21&1)==0;if(c)goto L2e30;}
{r4=(10240)&0xffffff;}
{y0=131072;}
{y1=1024;}
{int t1=y0;X[0x2fc3]=t1;}
{int t1=sx(r4);r3=(t1)&0xffffff;}
lc2d9d=128;if(!lc2d9d)goto L2da4;
L2d9f:;{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;a=(i64)(t2)<<32;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x0=t2;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;}
{fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;}
{int t1=sx(a>>32);u32 t2=r4;r4=(r4+1)&0xffffff;X[tox(t2)]=t1;} E2d9d:if(--lc2d9d>0)goto L2d9f;
L2da4:;{m3=(32895)&0xffffff;}
{b=0;fz=fe=0;fv=0;n3=(3)&0xffffff;}
{r7=(8100)&0xffffff;}
{set1(b,64);}
lc2daa=6;if(!lc2daa)goto L2dbe;
L2dac:;{int t1=sx(r4);n4=(t1)&0xffffff;}
{r3=wrap(r3,-(int)n3,0x7f);}
lc2dae=sx(b>>32)&0xffffff;if(!lc2dae)goto L2db9;
L2db0:;{u32 t1=r3;int t2=X[atx(t1)];u32 t3=r7;int t4=Y[aty(t3)];r3=wrap(r3,1,0x7f);r7=(r7+1)&0xffffff;x0=t2;y0=t4;}
{u32 t1=r3;int t2=X[atx(t1)];u32 t3=r7;int t4=Y[aty(t3)];r3=wrap(r3,1,0x7f);r7=(r7+1)&0xffffff;a=((i64)y0*x0<<9);fv=0;fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r3;int t2=X[atx(t1)];u32 t3=r7;int t4=Y[aty(t3)];r3=wrap(r3,1,0x7f);r7=(r7+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r3;int t2=X[atx(t1)];u32 t3=r7;int t4=Y[aty(t3)];r3=wrap(r3,1,0x7f);r7=(r7-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r3;int t2=X[atx(t1)];u32 t3=r7;int t4=Y[aty(t3)];r3=wrap(r3,1,0x7f);r7=(r7-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r3;int t2=X[atx(t1)];u32 t3=r7;int t4=Y[aty(t3)];r3=wrap(r3,1,0x7f);r7=(r7-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r3;int t2=X[atx(t1)];int t3=Y[aty(r7)];r3=wrap(r3,-1,0x7f);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{r3=wrap(r3,-(int)n3,0x7f);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,0);fz=fe=a;}
{int t1=lim(a);u32 t2=r4;r4=(r4+1)&0xffffff;X[tox(t2)]=t1;} E2dae:if(--lc2dae>0)goto L2db0;
L2db9:;{a=(i64)(32767)<<32;}
{int t1=sx(n4);{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r3=(t1)&0xffffff;}
{int t1=sx(a>>32);m3=(t1)&0xffffff;}
{{u32 s=(b>>32)&0xffffff;int n=1;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;} E2daa:if(--lc2daa>0)goto L2dac;
L2dbe:;{a=0;fz=fe=0;fv=0;r1=(10240)&0xffffff;}
{int t1=sx(m0);m3=(t1)&0xffffff;}
{int t1=lim(a);X[tox(r4)]=t1;}
{x1=-256;}
lc2dc4=85;if(!lc2dc4)goto L2dcf;
L2dc6:;{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;a=(i64)(t2)<<32;}
{{i64 s=a;int n=8;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;set0(a,t2);}
{{i64 s=a;int n=8;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{int t1=sx(a>>32);u32 t2=r5;r5=(r5+1)&0xffffff;Y[toy(t2)]=t1;}
{{i64 s=a;int n=8;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;set0(a,t2);}
{{i64 s=a;int n=16;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{int t1=sx(a>>32);u32 t2=r5;r5=(r5+1)&0xffffff;Y[toy(t2)]=t1;} E2dc4:if(--lc2dc4>0)goto L2dc6;
L2dcf:;{b=0;fz=fe=0;fv=0;x0=-65536;}
{int t1=X[0x2fc0];set1(a,(int)(a>>32)&(x0));fz=sx(a>>32);fv=0;x0=t1;}
{int t1=lim(b);u32 t2=r0;{u32&r=t2;r=(r+0xe)&0xffffff;}X[tox(t2)]=t1;}
{r5=(r5-1)&0xffffff;b=((i64)x0<<32);}
{{u32 s=(b>>32)&0xffffff;int n=8;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{int t1=x0;set1(b,(int)(b>>32)|(x0));fz=sx(b>>32);fv=0;r4=(t1)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t2;}
{{u32 s=(b>>32)&0xffffff;int n=8;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{int t1=sx(a>>32);u32 t2=r5;r5=(r5+1)&0xffffff;a=((i64)x0<<32);Y[toy(t2)]=t1;}
{{u32 s=(a>>32)&0xffffff;int n=16;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r0=(r0+1)&0xffffff;r4=(r4+1)&0xffffff;{u64 q=a;b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;a=(i64)(t2)<<32;y0=t4;}
{y0=32768;}
{int t1=sx(b>>32);u32 t2=r5;r5=(r5+1)&0xffffff;Y[toy(t2)]=t1;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;x0=t2;}
{fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;y1=128;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;x0=t2;}
lc2de2=5;if(!lc2de2)goto L2de7;
L2de4:;{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;x0=t2;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r5;r0=(r0+1)&0xffffff;r5=(r5+1)&0xffffff;a=((i64)x0<<32);x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;} E2de2:if(--lc2de2>0)goto L2de4;
L2de7:;{int t1=sx(r4);b=(i64)(t1)<<32;}
{int t1=sx(r4);X[0x2fc0]=t1;}
{int t1=sx(r5);X[0x2fc1]=t1;}
{{u64 q=((i64)64<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if(fz!=0)goto L2e29;
{int t1=X[0x2fc2];a=(i64)(t1)<<32;}
{{u32 s=(a>>32)&0xffffff;int n=10;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;}
{{u64 q=((i64)4672<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{y0=65536;}
{r0=(11776)&0xffffff;}
{int t1=y0;X[0x2fc1]=t1;}
{int t1=lim(a);X[0x2fc2]=t1;}
{y0=7168;}
{int t1=sx(a>>32);y1=t1;}
goto L1853;
L2e26:;{int v=X[0x6];fc=v>>9&1;X[0x6]=sx(v&~0x200);}
{int v=X[0x6];fc=v>>20&1;X[0x6]=sx(v|0x100000);}
{int v=X[0x7];fc=v>>21&1;X[0x7]=sx(v&~0x200000);}
L2e29:;SPILL;return;
L2e30:;{bool c=(X[0x7]>>21&1);if(c)goto L2e26;}
SPILL;return;
L2e33:;{int t1=X[0x6];a=(i64)(t1)<<32;}
{{u32 s=(a>>32)&0xffffff;int n=4;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;}
{{u32 s=(a>>32)&0xffffff;int n=4;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;}
{int v=sx(a>>32);fc=v>>9&1;set1(a,sx(v|0x200));}
{set1(b,664);}
{y1=12256;}
{int t1=sx(a>>32);a=0;fz=fe=0;fv=0;X[0x6]=t1;}
{int t1=y1;X[0x2d92]=t1;}
{int t1=sx(b>>32);X[0x6cc]=t1;}
{int t1=X[0x2d92];a=(i64)(t1)<<32;}
{{u64 q=((i64)32<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{b=(i64)(131072)<<32;}
{int t1=sx(a>>32);{u64 q=a;fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;y1=t1;}
if(fz==0)goto L2e86;
{r4=(65536)&0xffffff;}
{y0=14592;}
{r0=(11856)&0xffffff;}
{int t1=sx(a>>32);X[0x2d92]=t1;}
goto L1853;
L2e86:;{int v=X[0x6];fc=v>>9&1;X[0x6]=sx(v&~0x200);}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r6=r6;S.n0=n0;S.n2=n2;S.n3=n3;S.n4=n4;S.n5=n5;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r6=S.r6;n0=S.n0;n2=S.n2;n3=S.n3;n4=S.n4;n5=S.n5;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_831(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r6=S.r6;u32 n0=S.n0;u32 n2=S.n2;u32 n3=S.n3;u32 n4=S.n4;u32 n5=S.n5;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc2007=0;int lca6b=0;
goto L831;
L494:;{a=0;fz=fe=0;fv=0;r1=(1746)&0xffffff;}
{n4=(10)&0xffffff;}
{int t1=lim(a);X[0x6eb]=t1;}
{int t1=sx(b>>32);y0=t1;}
goto L4a0;
L49b:;{u32 t1=r4;{u32&r=t1;r=(r+n4)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{int t1=sx(r1);{u64 q=((i64)y0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;X[0x10]=t1;}
if(fz!=0)goto L4a0;
{SPILL;f_47c(S);FILL;}
{r1=(r1-1)&0xffffff;}
L4a0:;{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;b=0;fz=fe=0;fv=0;x1=t2;}
{int t1=x1;{u64 q=((i64)x1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r4=(t1)&0xffffff;}
if(fz!=0)goto L49b;
SPILL;return;
L831:;{int t1=sx(b>>32);n0=(t1)&0xffffff;}
{set0(b,2358);}
{fv=__builtin_add_overflow(b,((i64)x0*214<<9),&b);fz=fe=b;}
{int t1=sx(b>>8);r0=(t1)&0xffffff;}
{{u32 s=(a>>32)&0xffffff;int n=16;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;}
{int t1=sx(n0);b=(i64)(t1)<<32;}
{SPILL;f_2728(S);FILL;}
if(fz!=0)goto L860;
{int t1=sx(a>>32);u32 t2=r0;{u32&r=t2;r=(r+n0)&0xffffff;}X[tox(t2)]=t1;}
{{u64 q=((i64)3<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)!=fv)goto L843;
{{u64 q=((i64)311<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if(fz==0){b=((i64)x0<<32);r3=r0;}
if(fz==0)goto La67;
L843:;{{u64 q=((i64)128<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz<0)!=fv)goto L11c3;
if(fz==0)goto L858;
{{u64 q=((i64)129<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if(fz==0)goto L884;
{{u64 q=((i64)144<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz<0)!=fv)goto L86a;
if(fz==0)goto L861;
{{u64 q=((i64)145<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if(fz==0)goto L879;
{{u64 q=((i64)159<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz==0||(fz<0)!=fv))goto L873;
goto L11c3;
L858:;{a=((i64)x0<<32);b=(i64)(7554)<<32;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{{u64 q=a;b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{{u64 q=((i64)8<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
{int t1=sx(b>>32);r6=(t1)&0xffffff;}
if((fz<0)!=fv)goto L1fe1;
L860:;SPILL;return;
L861:;{a=((i64)x0<<32);r0=(2502)&0xffffff;}
{fz=fe=a;fv=0;r1=(1736)&0xffffff;}
if(fz!=0)goto L872;
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;b=0;fz=fe=0;fv=0;a=(i64)(t2)<<32;}
{set1(b,8);}
goto L1fe5;
L86a:;{a=((i64)x0<<32);b=(i64)(7554)<<32;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{{u64 q=a;b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{{u64 q=((i64)8<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
{int t1=sx(b>>32);r6=(t1)&0xffffff;}
if((fz<0)!=fv)goto L2031;
L872:;SPILL;return;
L873:;{a=((i64)x0<<32);r0=(2502)&0xffffff;}
{fz=fe=a;fv=0;r1=(1736)&0xffffff;}
if(fz==0)goto L2033;
L879:;{b=((i64)x0<<32);x0=1697;}
{{u64 q=((i64)3<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz==0||(fz<0)!=fv))goto L888;
{{u32 s=(a>>32)&0xffffff;int n=16;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;}
{int t1=sx(r0);b=(i64)(t1)<<32;}
{int t1=sx(a>>32);a=(i64)(t1)<<32;}
{{u64 q=((i64)405<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
goto Ld80;
L884:;{b=((i64)x0<<32);x0=1696;}
{{u64 q=((i64)3<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz!=0&&(fz<0)==fv))goto L872;
L888:;{int t1=sx(a>>32);x1=t1;}
{{i64 s=b;int n=2;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{int t1=x1;{u64 q=a;b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;a=(i64)(t1)<<32;}
{{u32 s=(b>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{{i64 s=a;int n=16;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
goto Ld80;
La67:;{int t1=sx(r3);a=0;fz=fe=0;fv=0;r4=(t1)&0xffffff;}
{n4=(406)&0xffffff;}
{r4=(r4+n4)&0xffffff;}
lca6b=8;if(!lca6b)goto La6f;
La6d:;{int t1=lim(a);u32 t2=r4;r4=(r4+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=lim(a);u32 t2=r4;r4=(r4+1)&0xffffff;X[tox(t2)]=t1;} Ea6b:if(--lca6b>0)goto La6d;
La6f:;{SPILL;f_1acd(S);FILL;}
goto L494;
Lc0a:;{int t1=X[0xa7c];a=(i64)(t1)<<32;}
{bool c=(X[0x6]>>18&1)==0;if(c)goto Lc10;}
{int t1=X[0xe828];a=(i64)(t1)<<32;}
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
L11c3:;{{u64 q=((i64)326<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if(fz==0)goto L11f0;
{int t1=sx(b>>32);n0=(t1)&0xffffff;}
{{u64 q=((i64)9224<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{{u64 q=((i64)9466<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz<0)==fv)goto L1255;
{int t1=sx(b>>32);a=0;fz=fe=0;fv=0;r1=(t1)&0xffffff;}
{r4=(9466)&0xffffff;}
{set1(a,15);}
{int t1=X[atx(r1)];x0=t1;}
{bool c=(x0>>7&1);if(c)goto L1255;}
{int t1=x0;set1(a,(int)(a>>32)&(x0));fz=sx(a>>32);fv=0;b=(i64)(t1)<<32;}
{int t1=sx(a>>32);fz=fe=b;fv=0;n4=(t1)&0xffffff;}
if(fz==0)goto L11ef;
{u32 t1=r4;{u32&r=t1;r=(r+n4)&0xffffff;}int t2=X[atx(t1)];r4=(t2)&0xffffff;}
{{u32 s=(b>>32)&0xffffff;int n=8;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;}
{{u64 q=((i64)196<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{r3=(1746)&0xffffff;}
{int t1=sx(b>>32);y1=t1;}
{n2=(8)&0xffffff;}
{int t1=sx(r0);x1=t1;}
goto L11ec;
L11e0:;{u32 t1=r2;{u32&r=t1;r=(r+n2)&0xffffff;}int t2=X[atx(t1)];{u64 q=((i64)y1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t2)<<32;}
{u32 t1=r0;{u32&r=t1;r=(r+n0)&0xffffff;}int t2=X[atx(t1)];{u64 q=((i64)x1<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;y0=t2;}
if(fz!=0)goto L11ec;
{u32 t1=r2;{u32&r=t1;r=(r+0x12)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{int t1=sx(a>>32);u32 t2=r2;{u32&r=t2;r=(r+0x12)&0xffffff;}X[tox(t2)]=t1;}
{int t1=y0;{u64 q=a;fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;a=(i64)(t1)<<32;}
if(fz==0)goto L11ea;
{int t1=sx(b>>32);r1=(t1)&0xffffff;}
{u32 t1=r2;{u32&r=t1;r=(r+0x11)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=x0;X[tox(r1)]=t1;}
L11ea:;{SPILL;S.call(r4,0);FILL;}
{int t1=lim(a);u32 t2=r2;{u32&r=t2;r=(r+0x11)&0xffffff;}X[tox(t2)]=t1;}
L11ec:;{int t1=X[atx(r3)];a=(i64)(t1)<<32;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+1)&0xffffff;fz=fe=a;fv=0;r2=(t2)&0xffffff;}
if(fz!=0)goto L11e0;
L11ef:;SPILL;return;
L11f0:;{int t1=sx(r0);a=(i64)(t1)<<32;}
{{u64 q=((i64)2358<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0)goto Lc0a;
SPILL;return;
L1255:;{r4=(1746)&0xffffff;}
goto L125e;
L1258:;{u32 t1=r2;{u32&r=t1;r=(r+0x8)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{int t1=sx(r0);x0=t1;}
{int t1=sx(r4);{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;X[0x10]=t1;}
{int t1=sx(r2);X[0x14]=t1;}
if(fz==0){SPILL;f_f66(S);FILL;}
{int t1=X[0x10];r4=(t1)&0xffffff;}
L125e:;{int t1=X[atx(r4)];a=(i64)(t1)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+1)&0xffffff;fz=fe=a;fv=0;r2=(t2)&0xffffff;}
if(fz!=0)goto L1258;
SPILL;return;
L1fe1:;{u32 t1=r6;int t2=Y[aty(t1)];r6=(r6+1)&0xffffff;r0=(t2)&0xffffff;}
{int t1=Y[aty(r6)];r1=(t1)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;b=0;fz=fe=0;fv=0;a=(i64)(t2)<<32;}
{set1(b,5);}
L1fe5:;{u32 t1=r0;int t2=X[atx(t1)];r0=(r0-1)&0xffffff;{u64 q=b;fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;b=(i64)(t2)<<32;}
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
L2031:;{u32 t1=r6;int t2=Y[aty(t1)];r6=(r6+1)&0xffffff;r0=(t2)&0xffffff;}
{int t1=Y[aty(r6)];r1=(t1)&0xffffff;}
L2033:;{a=0;fz=fe=0;fv=0;r2=(7562)&0xffffff;}
{int t1=X[atx(r0)];n2=(t1)&0xffffff;}
{int v=X[0x6];fc=v>>11&1;X[0x6]=sx(v|0x800);}
{u32 t1=r2;{u32&r=t1;r=(r+n2)&0xffffff;}int t2=Y[aty(t1)];r2=(t2)&0xffffff;}
{u32 t1=r1;{u32&r=t1;r=(r+0x5)&0xffffff;}int t2=X[atx(t1)];r5=(t2)&0xffffff;}
SPILL;S.call(r2,0);return;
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
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r6=r6;S.n0=n0;S.n2=n2;S.n3=n3;S.n4=n4;S.n5=n5;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r6=S.r6;n0=S.n0;n2=S.n2;n3=S.n3;n4=S.n4;n5=S.n5;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_838(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r6=S.r6;u32 n0=S.n0;u32 n2=S.n2;u32 n3=S.n3;u32 n4=S.n4;u32 n5=S.n5;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc2007=0;int lca6b=0;
goto L838;
L494:;{a=0;fz=fe=0;fv=0;r1=(1746)&0xffffff;}
{n4=(10)&0xffffff;}
{int t1=lim(a);X[0x6eb]=t1;}
{int t1=sx(b>>32);y0=t1;}
goto L4a0;
L49b:;{u32 t1=r4;{u32&r=t1;r=(r+n4)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{int t1=sx(r1);{u64 q=((i64)y0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;X[0x10]=t1;}
if(fz!=0)goto L4a0;
{SPILL;f_47c(S);FILL;}
{r1=(r1-1)&0xffffff;}
L4a0:;{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;b=0;fz=fe=0;fv=0;x1=t2;}
{int t1=x1;{u64 q=((i64)x1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r4=(t1)&0xffffff;}
if(fz!=0)goto L49b;
SPILL;return;
L838:;{int t1=sx(n0);b=(i64)(t1)<<32;}
{SPILL;f_2728(S);FILL;}
if(fz!=0)goto L860;
{int t1=sx(a>>32);u32 t2=r0;{u32&r=t2;r=(r+n0)&0xffffff;}X[tox(t2)]=t1;}
{{u64 q=((i64)3<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)!=fv)goto L843;
{{u64 q=((i64)311<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if(fz==0){b=((i64)x0<<32);r3=r0;}
if(fz==0)goto La67;
L843:;{{u64 q=((i64)128<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz<0)!=fv)goto L11c3;
if(fz==0)goto L858;
{{u64 q=((i64)129<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if(fz==0)goto L884;
{{u64 q=((i64)144<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz<0)!=fv)goto L86a;
if(fz==0)goto L861;
{{u64 q=((i64)145<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if(fz==0)goto L879;
{{u64 q=((i64)159<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz==0||(fz<0)!=fv))goto L873;
goto L11c3;
L858:;{a=((i64)x0<<32);b=(i64)(7554)<<32;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{{u64 q=a;b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{{u64 q=((i64)8<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
{int t1=sx(b>>32);r6=(t1)&0xffffff;}
if((fz<0)!=fv)goto L1fe1;
L860:;SPILL;return;
L861:;{a=((i64)x0<<32);r0=(2502)&0xffffff;}
{fz=fe=a;fv=0;r1=(1736)&0xffffff;}
if(fz!=0)goto L872;
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;b=0;fz=fe=0;fv=0;a=(i64)(t2)<<32;}
{set1(b,8);}
goto L1fe5;
L86a:;{a=((i64)x0<<32);b=(i64)(7554)<<32;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{{u64 q=a;b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{{u64 q=((i64)8<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
{int t1=sx(b>>32);r6=(t1)&0xffffff;}
if((fz<0)!=fv)goto L2031;
L872:;SPILL;return;
L873:;{a=((i64)x0<<32);r0=(2502)&0xffffff;}
{fz=fe=a;fv=0;r1=(1736)&0xffffff;}
if(fz==0)goto L2033;
L879:;{b=((i64)x0<<32);x0=1697;}
{{u64 q=((i64)3<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz==0||(fz<0)!=fv))goto L888;
{{u32 s=(a>>32)&0xffffff;int n=16;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;}
{int t1=sx(r0);b=(i64)(t1)<<32;}
{int t1=sx(a>>32);a=(i64)(t1)<<32;}
{{u64 q=((i64)405<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
goto Ld80;
L884:;{b=((i64)x0<<32);x0=1696;}
{{u64 q=((i64)3<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz!=0&&(fz<0)==fv))goto L872;
L888:;{int t1=sx(a>>32);x1=t1;}
{{i64 s=b;int n=2;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{int t1=x1;{u64 q=a;b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;a=(i64)(t1)<<32;}
{{u32 s=(b>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{{i64 s=a;int n=16;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
goto Ld80;
La67:;{int t1=sx(r3);a=0;fz=fe=0;fv=0;r4=(t1)&0xffffff;}
{n4=(406)&0xffffff;}
{r4=(r4+n4)&0xffffff;}
lca6b=8;if(!lca6b)goto La6f;
La6d:;{int t1=lim(a);u32 t2=r4;r4=(r4+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=lim(a);u32 t2=r4;r4=(r4+1)&0xffffff;X[tox(t2)]=t1;} Ea6b:if(--lca6b>0)goto La6d;
La6f:;{SPILL;f_1acd(S);FILL;}
goto L494;
Lc0a:;{int t1=X[0xa7c];a=(i64)(t1)<<32;}
{bool c=(X[0x6]>>18&1)==0;if(c)goto Lc10;}
{int t1=X[0xe828];a=(i64)(t1)<<32;}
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
L11c3:;{{u64 q=((i64)326<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if(fz==0)goto L11f0;
{int t1=sx(b>>32);n0=(t1)&0xffffff;}
{{u64 q=((i64)9224<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{{u64 q=((i64)9466<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz<0)==fv)goto L1255;
{int t1=sx(b>>32);a=0;fz=fe=0;fv=0;r1=(t1)&0xffffff;}
{r4=(9466)&0xffffff;}
{set1(a,15);}
{int t1=X[atx(r1)];x0=t1;}
{bool c=(x0>>7&1);if(c)goto L1255;}
{int t1=x0;set1(a,(int)(a>>32)&(x0));fz=sx(a>>32);fv=0;b=(i64)(t1)<<32;}
{int t1=sx(a>>32);fz=fe=b;fv=0;n4=(t1)&0xffffff;}
if(fz==0)goto L11ef;
{u32 t1=r4;{u32&r=t1;r=(r+n4)&0xffffff;}int t2=X[atx(t1)];r4=(t2)&0xffffff;}
{{u32 s=(b>>32)&0xffffff;int n=8;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;}
{{u64 q=((i64)196<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{r3=(1746)&0xffffff;}
{int t1=sx(b>>32);y1=t1;}
{n2=(8)&0xffffff;}
{int t1=sx(r0);x1=t1;}
goto L11ec;
L11e0:;{u32 t1=r2;{u32&r=t1;r=(r+n2)&0xffffff;}int t2=X[atx(t1)];{u64 q=((i64)y1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t2)<<32;}
{u32 t1=r0;{u32&r=t1;r=(r+n0)&0xffffff;}int t2=X[atx(t1)];{u64 q=((i64)x1<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;y0=t2;}
if(fz!=0)goto L11ec;
{u32 t1=r2;{u32&r=t1;r=(r+0x12)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{int t1=sx(a>>32);u32 t2=r2;{u32&r=t2;r=(r+0x12)&0xffffff;}X[tox(t2)]=t1;}
{int t1=y0;{u64 q=a;fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;a=(i64)(t1)<<32;}
if(fz==0)goto L11ea;
{int t1=sx(b>>32);r1=(t1)&0xffffff;}
{u32 t1=r2;{u32&r=t1;r=(r+0x11)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=x0;X[tox(r1)]=t1;}
L11ea:;{SPILL;S.call(r4,0);FILL;}
{int t1=lim(a);u32 t2=r2;{u32&r=t2;r=(r+0x11)&0xffffff;}X[tox(t2)]=t1;}
L11ec:;{int t1=X[atx(r3)];a=(i64)(t1)<<32;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+1)&0xffffff;fz=fe=a;fv=0;r2=(t2)&0xffffff;}
if(fz!=0)goto L11e0;
L11ef:;SPILL;return;
L11f0:;{int t1=sx(r0);a=(i64)(t1)<<32;}
{{u64 q=((i64)2358<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0)goto Lc0a;
SPILL;return;
L1255:;{r4=(1746)&0xffffff;}
goto L125e;
L1258:;{u32 t1=r2;{u32&r=t1;r=(r+0x8)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{int t1=sx(r0);x0=t1;}
{int t1=sx(r4);{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;X[0x10]=t1;}
{int t1=sx(r2);X[0x14]=t1;}
if(fz==0){SPILL;f_f66(S);FILL;}
{int t1=X[0x10];r4=(t1)&0xffffff;}
L125e:;{int t1=X[atx(r4)];a=(i64)(t1)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+1)&0xffffff;fz=fe=a;fv=0;r2=(t2)&0xffffff;}
if(fz!=0)goto L1258;
SPILL;return;
L1fe1:;{u32 t1=r6;int t2=Y[aty(t1)];r6=(r6+1)&0xffffff;r0=(t2)&0xffffff;}
{int t1=Y[aty(r6)];r1=(t1)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;b=0;fz=fe=0;fv=0;a=(i64)(t2)<<32;}
{set1(b,5);}
L1fe5:;{u32 t1=r0;int t2=X[atx(t1)];r0=(r0-1)&0xffffff;{u64 q=b;fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;b=(i64)(t2)<<32;}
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
L2031:;{u32 t1=r6;int t2=Y[aty(t1)];r6=(r6+1)&0xffffff;r0=(t2)&0xffffff;}
{int t1=Y[aty(r6)];r1=(t1)&0xffffff;}
L2033:;{a=0;fz=fe=0;fv=0;r2=(7562)&0xffffff;}
{int t1=X[atx(r0)];n2=(t1)&0xffffff;}
{int v=X[0x6];fc=v>>11&1;X[0x6]=sx(v|0x800);}
{u32 t1=r2;{u32&r=t1;r=(r+n2)&0xffffff;}int t2=Y[aty(t1)];r2=(t2)&0xffffff;}
{u32 t1=r1;{u32&r=t1;r=(r+0x5)&0xffffff;}int t2=X[atx(t1)];r5=(t2)&0xffffff;}
SPILL;S.call(r2,0);return;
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
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r6=r6;S.n0=n0;S.n2=n2;S.n3=n3;S.n4=n4;S.n5=n5;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r6=S.r6;n0=S.n0;n2=S.n2;n3=S.n3;n4=S.n4;n5=S.n5;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_83b(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r6=S.r6;u32 n0=S.n0;u32 n2=S.n2;u32 n3=S.n3;u32 n4=S.n4;u32 n5=S.n5;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc2007=0;int lca6b=0;
goto L83b;
L494:;{a=0;fz=fe=0;fv=0;r1=(1746)&0xffffff;}
{n4=(10)&0xffffff;}
{int t1=lim(a);X[0x6eb]=t1;}
{int t1=sx(b>>32);y0=t1;}
goto L4a0;
L49b:;{u32 t1=r4;{u32&r=t1;r=(r+n4)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{int t1=sx(r1);{u64 q=((i64)y0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;X[0x10]=t1;}
if(fz!=0)goto L4a0;
{SPILL;f_47c(S);FILL;}
{r1=(r1-1)&0xffffff;}
L4a0:;{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;b=0;fz=fe=0;fv=0;x1=t2;}
{int t1=x1;{u64 q=((i64)x1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r4=(t1)&0xffffff;}
if(fz!=0)goto L49b;
SPILL;return;
L83b:;if(fz!=0)goto L860;
{int t1=sx(a>>32);u32 t2=r0;{u32&r=t2;r=(r+n0)&0xffffff;}X[tox(t2)]=t1;}
{{u64 q=((i64)3<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)!=fv)goto L843;
{{u64 q=((i64)311<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if(fz==0){b=((i64)x0<<32);r3=r0;}
if(fz==0)goto La67;
L843:;{{u64 q=((i64)128<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz<0)!=fv)goto L11c3;
if(fz==0)goto L858;
{{u64 q=((i64)129<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if(fz==0)goto L884;
{{u64 q=((i64)144<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz<0)!=fv)goto L86a;
if(fz==0)goto L861;
{{u64 q=((i64)145<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if(fz==0)goto L879;
{{u64 q=((i64)159<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz==0||(fz<0)!=fv))goto L873;
goto L11c3;
L858:;{a=((i64)x0<<32);b=(i64)(7554)<<32;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{{u64 q=a;b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{{u64 q=((i64)8<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
{int t1=sx(b>>32);r6=(t1)&0xffffff;}
if((fz<0)!=fv)goto L1fe1;
L860:;SPILL;return;
L861:;{a=((i64)x0<<32);r0=(2502)&0xffffff;}
{fz=fe=a;fv=0;r1=(1736)&0xffffff;}
if(fz!=0)goto L872;
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;b=0;fz=fe=0;fv=0;a=(i64)(t2)<<32;}
{set1(b,8);}
goto L1fe5;
L86a:;{a=((i64)x0<<32);b=(i64)(7554)<<32;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{{u64 q=a;b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{{u64 q=((i64)8<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
{int t1=sx(b>>32);r6=(t1)&0xffffff;}
if((fz<0)!=fv)goto L2031;
L872:;SPILL;return;
L873:;{a=((i64)x0<<32);r0=(2502)&0xffffff;}
{fz=fe=a;fv=0;r1=(1736)&0xffffff;}
if(fz==0)goto L2033;
L879:;{b=((i64)x0<<32);x0=1697;}
{{u64 q=((i64)3<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz==0||(fz<0)!=fv))goto L888;
{{u32 s=(a>>32)&0xffffff;int n=16;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;}
{int t1=sx(r0);b=(i64)(t1)<<32;}
{int t1=sx(a>>32);a=(i64)(t1)<<32;}
{{u64 q=((i64)405<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
goto Ld80;
L884:;{b=((i64)x0<<32);x0=1696;}
{{u64 q=((i64)3<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz!=0&&(fz<0)==fv))goto L872;
L888:;{int t1=sx(a>>32);x1=t1;}
{{i64 s=b;int n=2;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{int t1=x1;{u64 q=a;b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;a=(i64)(t1)<<32;}
{{u32 s=(b>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{{i64 s=a;int n=16;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
goto Ld80;
La67:;{int t1=sx(r3);a=0;fz=fe=0;fv=0;r4=(t1)&0xffffff;}
{n4=(406)&0xffffff;}
{r4=(r4+n4)&0xffffff;}
lca6b=8;if(!lca6b)goto La6f;
La6d:;{int t1=lim(a);u32 t2=r4;r4=(r4+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=lim(a);u32 t2=r4;r4=(r4+1)&0xffffff;X[tox(t2)]=t1;} Ea6b:if(--lca6b>0)goto La6d;
La6f:;{SPILL;f_1acd(S);FILL;}
goto L494;
Lc0a:;{int t1=X[0xa7c];a=(i64)(t1)<<32;}
{bool c=(X[0x6]>>18&1)==0;if(c)goto Lc10;}
{int t1=X[0xe828];a=(i64)(t1)<<32;}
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
L11c3:;{{u64 q=((i64)326<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if(fz==0)goto L11f0;
{int t1=sx(b>>32);n0=(t1)&0xffffff;}
{{u64 q=((i64)9224<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{{u64 q=((i64)9466<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz<0)==fv)goto L1255;
{int t1=sx(b>>32);a=0;fz=fe=0;fv=0;r1=(t1)&0xffffff;}
{r4=(9466)&0xffffff;}
{set1(a,15);}
{int t1=X[atx(r1)];x0=t1;}
{bool c=(x0>>7&1);if(c)goto L1255;}
{int t1=x0;set1(a,(int)(a>>32)&(x0));fz=sx(a>>32);fv=0;b=(i64)(t1)<<32;}
{int t1=sx(a>>32);fz=fe=b;fv=0;n4=(t1)&0xffffff;}
if(fz==0)goto L11ef;
{u32 t1=r4;{u32&r=t1;r=(r+n4)&0xffffff;}int t2=X[atx(t1)];r4=(t2)&0xffffff;}
{{u32 s=(b>>32)&0xffffff;int n=8;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;}
{{u64 q=((i64)196<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{r3=(1746)&0xffffff;}
{int t1=sx(b>>32);y1=t1;}
{n2=(8)&0xffffff;}
{int t1=sx(r0);x1=t1;}
goto L11ec;
L11e0:;{u32 t1=r2;{u32&r=t1;r=(r+n2)&0xffffff;}int t2=X[atx(t1)];{u64 q=((i64)y1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t2)<<32;}
{u32 t1=r0;{u32&r=t1;r=(r+n0)&0xffffff;}int t2=X[atx(t1)];{u64 q=((i64)x1<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;y0=t2;}
if(fz!=0)goto L11ec;
{u32 t1=r2;{u32&r=t1;r=(r+0x12)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{int t1=sx(a>>32);u32 t2=r2;{u32&r=t2;r=(r+0x12)&0xffffff;}X[tox(t2)]=t1;}
{int t1=y0;{u64 q=a;fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;a=(i64)(t1)<<32;}
if(fz==0)goto L11ea;
{int t1=sx(b>>32);r1=(t1)&0xffffff;}
{u32 t1=r2;{u32&r=t1;r=(r+0x11)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=x0;X[tox(r1)]=t1;}
L11ea:;{SPILL;S.call(r4,0);FILL;}
{int t1=lim(a);u32 t2=r2;{u32&r=t2;r=(r+0x11)&0xffffff;}X[tox(t2)]=t1;}
L11ec:;{int t1=X[atx(r3)];a=(i64)(t1)<<32;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+1)&0xffffff;fz=fe=a;fv=0;r2=(t2)&0xffffff;}
if(fz!=0)goto L11e0;
L11ef:;SPILL;return;
L11f0:;{int t1=sx(r0);a=(i64)(t1)<<32;}
{{u64 q=((i64)2358<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0)goto Lc0a;
SPILL;return;
L1255:;{r4=(1746)&0xffffff;}
goto L125e;
L1258:;{u32 t1=r2;{u32&r=t1;r=(r+0x8)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{int t1=sx(r0);x0=t1;}
{int t1=sx(r4);{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;X[0x10]=t1;}
{int t1=sx(r2);X[0x14]=t1;}
if(fz==0){SPILL;f_f66(S);FILL;}
{int t1=X[0x10];r4=(t1)&0xffffff;}
L125e:;{int t1=X[atx(r4)];a=(i64)(t1)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+1)&0xffffff;fz=fe=a;fv=0;r2=(t2)&0xffffff;}
if(fz!=0)goto L1258;
SPILL;return;
L1fe1:;{u32 t1=r6;int t2=Y[aty(t1)];r6=(r6+1)&0xffffff;r0=(t2)&0xffffff;}
{int t1=Y[aty(r6)];r1=(t1)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;b=0;fz=fe=0;fv=0;a=(i64)(t2)<<32;}
{set1(b,5);}
L1fe5:;{u32 t1=r0;int t2=X[atx(t1)];r0=(r0-1)&0xffffff;{u64 q=b;fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;b=(i64)(t2)<<32;}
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
L2031:;{u32 t1=r6;int t2=Y[aty(t1)];r6=(r6+1)&0xffffff;r0=(t2)&0xffffff;}
{int t1=Y[aty(r6)];r1=(t1)&0xffffff;}
L2033:;{a=0;fz=fe=0;fv=0;r2=(7562)&0xffffff;}
{int t1=X[atx(r0)];n2=(t1)&0xffffff;}
{int v=X[0x6];fc=v>>11&1;X[0x6]=sx(v|0x800);}
{u32 t1=r2;{u32&r=t1;r=(r+n2)&0xffffff;}int t2=Y[aty(t1)];r2=(t2)&0xffffff;}
{u32 t1=r1;{u32&r=t1;r=(r+0x5)&0xffffff;}int t2=X[atx(t1)];r5=(t2)&0xffffff;}
SPILL;S.call(r2,0);return;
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
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.n3=n3;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;n3=S.n3;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_861(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 n3=S.n3;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc2007=0;
{a=((i64)x0<<32);r0=(2502)&0xffffff;}
{fz=fe=a;fv=0;r1=(1736)&0xffffff;}
if(fz!=0)goto L872;
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;b=0;fz=fe=0;fv=0;a=(i64)(t2)<<32;}
{set1(b,8);}
goto L1fe5;
L872:;SPILL;return;
L1fe5:;{u32 t1=r0;int t2=X[atx(t1)];r0=(r0-1)&0xffffff;{u64 q=b;fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;b=(i64)(t2)<<32;}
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
#define SPILL S.a=a;S.b=b;S.x1=x1;S.r2=r2;S.m2=m2;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x1=S.x1;r2=S.r2;m2=S.m2;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_880(State& S){
i64 a=S.a;i64 b=S.b;int x1=S.x1;u32 r2=S.r2;u32 m2=S.m2;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{int t1=sx(a>>32);a=(i64)(t1)<<32;}
{{u64 q=((i64)405<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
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
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.n2=n2;S.n4=n4;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;n2=S.n2;n4=S.n4;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_8d0(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 n2=S.n2;u32 n4=S.n4;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
goto L8d0;
L494:;{a=0;fz=fe=0;fv=0;r1=(1746)&0xffffff;}
{n4=(10)&0xffffff;}
{int t1=lim(a);X[0x6eb]=t1;}
{int t1=sx(b>>32);y0=t1;}
goto L4a0;
L49b:;{u32 t1=r4;{u32&r=t1;r=(r+n4)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{int t1=sx(r1);{u64 q=((i64)y0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;X[0x10]=t1;}
if(fz!=0)goto L4a0;
{SPILL;f_47c(S);FILL;}
{r1=(r1-1)&0xffffff;}
L4a0:;{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;b=0;fz=fe=0;fv=0;x1=t2;}
{int t1=x1;{u64 q=((i64)x1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r4=(t1)&0xffffff;}
if(fz!=0)goto L49b;
SPILL;return;
L8c9:;{{u64 q=((i64)64<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{{u32 s=(a>>32)&0xffffff;int n=9;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;}
{int t1=sx(a>>32);u32 t2=r0;{u32&r=t2;r=(r+0x1aa)&0xffffff;}X[tox(t2)]=t1;}
goto Ld8b;
L8d0:;if(fz==0)goto L8c9;
{{u64 q=((i64)9<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz!=0&&(fz<0)==fv))goto L8df;
{b=((i64)x1<<32);}
goto L494;
L8df:;SPILL;return;
Ld8b:;{r5=(1746)&0xffffff;}
{n2=(8)&0xffffff;}
goto Ld94;
Ld8f:;{int t1=sx(r0);a=(i64)(t1)<<32;}
{u32 t1=r2;{u32&r=t1;r=(r+n2)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0){SPILL;f_1096(S);FILL;}
Ld94:;{u32 t1=r5;int t2=X[atx(t1)];r5=(r5+1)&0xffffff;a=0;fz=fe=0;fv=0;x0=t2;}
{int t1=x0;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r2=(t1)&0xffffff;}
if(fz!=0)goto Ld8f;
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.n0=n0;S.n1=n1;S.n7=n7;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;n0=S.n0;n1=S.n1;n7=S.n7;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_900(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 n0=S.n0;u32 n1=S.n1;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lca33=0;int lc1e90=0;
{x0=-1048576;}
{int t1=X[0x6];a=(i64)(t1)<<32;}
{int t1=lim(b);set1(a,(int)(a>>32)|(x0));fz=sx(a>>32);fv=0;X[0x0]=t1;}
{int t1=sx(a>>32);b=0;fz=fe=0;fv=0;X[0x6]=t1;}
{int t1=lim(b);X[0x758]=t1;}
{SPILL;f_44a(S);FILL;}
{SPILL;f_1bf4(S);FILL;}
{bool c=(X[0x0]>>0&1);if(c)goto L913;}
{int v=X[0x6];fc=v>>18&1;X[0x6]=sx(v&~0x40000);}
{SPILL;f_93c(S);FILL;}
{SPILL;f_d14(S);FILL;}
{a=0;fz=fe=0;fv=0;r1=(1826)&0xffffff;}
goto L91f;
L913:;{int v=X[0x6];fc=v>>18&1;X[0x6]=sx(v|0x40000);}
goto L25d9;
L91f:;{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;b=a;a=(i64)(t2)<<32;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;{u32 s=(b>>32)&0xffffff;int n=1;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;x0=t2;}
{{u32 s=(b>>32)&0xffffff;int n=16;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{{u32 s=(a>>32)&0xffffff;int n=7;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;}
{set1(a,(int)(a>>32)|(x0));fz=sx(a>>32);fv=0;x0=2358;}
{int t1=sx(b>>32);b=((i64)x0<<32);x0=t1;}
{fv=__builtin_add_overflow(b,((i64)x0*54784<<9),&b);fz=fe=b;}
{int t1=sx(b>>32);y0=t1;}
{int t1=sx(b>>32);r3=(t1)&0xffffff;}
goto La55;
La2d:;{r0=(2744)&0xffffff;}
{n0=(428)&0xffffff;}
{r2=(1826)&0xffffff;}
lca33=16;if(!lca33)goto La3b;
La35:;{set1(b,127);}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+n0)&0xffffff;x0=t2;}
{int t1=x0;set1(b,(int)(b>>32)&(x0));fz=sx(b>>32);fv=0;a=(i64)(t1)<<32;}
{{u32 s=(a>>32)&0xffffff;int n=7;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;}
{int t1=sx(a>>32);u32 t2=r2;r2=(r2+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=sx(b>>32);u32 t2=r2;r2=(r2+1)&0xffffff;X[tox(t2)]=t1;} Ea33:if(--lca33>0)goto La35;
La3b:;SPILL;return;
La55:;{b=((i64)x0<<32);x0=1048576;}
{{u32 s=(b>>32)&0xffffff;int n=16;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;}
{{i64 s=a;int n=7;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{int t1=lim(b);b=((i64)x0<<32);x0=t1;}
{{u32 s=(b>>32)&0xffffff;int n=(x0&63);fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{int t1=sx(r3);r0=(t1)&0xffffff;}
{int t1=sx(a>>32);u32 t2=r3;{u32&r=t2;r=(r+0x183)&0xffffff;}X[tox(t2)]=t1;}
{{i64 s=a;int n=7;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{int t1=sx(b>>32);X[0x18]=t1;}
{int t1=sx(a>>32);u32 t2=r0;{u32&r=t2;r=(r+0x182)&0xffffff;}X[tox(t2)]=t1;}
{int t1=x0;n7=(t1)&0xffffff;}
{SPILL;f_274e(S);FILL;}
{int t1=sx(n7);a=0;fz=fe=0;fv=0;b=(i64)(t1)<<32;}
{SPILL;f_a67(S);FILL;}
goto La2d;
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
#define SPILL S.a=a;S.b=b;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_936(State& S){
i64 a=S.a;i64 b=S.b;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{{u64 q=((i64)64<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{{i64 s=b;int n=16;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{{u64 q=a;b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{int t1=sx(b>>32);X[0x2a]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.r2=r2;S.m2=m2;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;r2=S.r2;m2=S.m2;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_93c(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;u32 r2=S.r2;u32 m2=S.m2;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{int t1=X[0x757];a=(i64)(t1)<<32;}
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
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.r2=r2;S.m2=m2;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;r2=S.r2;m2=S.m2;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_945(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;u32 r2=S.r2;u32 m2=S.m2;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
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
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_967(State& S){
i64 a=S.a;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{{u64 q=((i64)127<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz!=0&&(fz<0)==fv))goto L975;
{{u64 q=((i64)4<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz!=0&&(fz<0)==fv))goto L96f;
{{u64 q=((i64)4609<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
goto L972;
L96f:;{{u32 s=(a>>32)&0xffffff;int n=6;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;}
{{u64 q=((i64)4288<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
L972:;{x1=512;}
goto L978;
L975:;{{u64 q=((i64)12160<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{x1=0;}
L978:;{r0=(2433)&0xffffff;}
{x0=16;}
{y0=6400;}
{int t1=sx(a>>32);y1=t1;}
goto L1856;
L1856:;SPILL;S.flash(S.x0&0xffffff,S.x1&0xffffff);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x1=x1;S.r1=r1;S.m1=m1;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x1=S.x1;r1=S.r1;m1=S.m1;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_981(State& S){
i64 a=S.a;i64 b=S.b;int x1=S.x1;u32 r1=S.r1;u32 m1=S.m1;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{b=0;fz=fe=0;fv=0;r1=(10240)&0xffffff;}
{a=0;fz=fe=0;fv=0;x1=16;}
{set1(b,45);}
{bool c=(X[atx(r1)]>>7&1)==0;if(c)goto L98a;}
{int t1=lim(b);u32 t2=r1;r1=(r1+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=lim(a);u32 t2=r1;r1=(r1-1)&0xffffff;X[tox(t2)]=t1;}
L98a:;goto L26db;
L26db:;{r1=(10240)&0xffffff;}
{int t1=sx(r1);b=0;fz=fe=0;fv=0;X[0x1a]=t1;}
{int v=X[0x6];fc=v>>12&1;X[0x6]=sx(v|0x1000);}
{int t1=lim(b);X[0x35]=t1;}
{int t1=x1;X[0x1b]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r6=r6;S.n0=n0;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r6=S.r6;n0=S.n0;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_98c(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r6=S.r6;u32 n0=S.n0;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lca06=0;int lca33=0;int lc2782=0;
{bool c=(X[0x6]>>15&1);if(c)goto L9a8;}
{bool c=(X[0x6]>>9&1);if(c)goto L9a8;}
{int t1=X[0x933];y1=t1;}
{bool c=(y1>>23&1)==0;if(c)goto L9a8;}
{u32 t1=r3;{u32&r=t1;r=(r+0x182)&0xffffff;}int t2=X[atx(t1)];x1=t2;}
{int t1=x1;set1(a,(int)(a>>32)|(x0));fz=sx(a>>32);fv=0;X[0x931]=t1;}
{int t1=sx(a>>32);b=0;fz=fe=0;fv=0;X[0x933]=t1;}
{int t1=sx(r3);X[0x932]=t1;}
{r3=(59030)&0xffffff;}
{int t1=sx(a>>32);a=((i64)x1<<32);x0=t1;}
{set1(b,1);}
{bool c=(y1>>23&1);if(c)goto L9e1;}
{x0=2497;}
{int t1=X[0x2a1a];b=(i64)(t1)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;set1(b,1);}
if(fz!=0)goto L9e1;
L9a8:;SPILL;return;
L9de:;{int t1=X[0x931];{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;a=(i64)(t1)<<32;}
if(fz==0)goto La04;
L9e1:;{int v=x0;fc=v>>7&1;}
if(fc){i64 z=fz,e=fe;int v=fv,c=fc;fv=b==INT64_MIN;b=(i64)(0-(u64)b);fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
{{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r0=(2497)&0xffffff;}
if(fz<0)goto La3c;
{{u64 q=((i64)1024<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)==fv)goto La3c;
{int t1=sx(a>>32);X[0x931]=t1;}
{{i64 s=a;int n=2;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{u64 q=((i64)62720<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{x1=0;}
{int t1=sx(b>>32);set1(b,(int)(b>>32)&(x1));fz=sx(b>>32);fv=0;r5=(t1)&0xffffff;}
{{i64 s=b;int n=3;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{int t1=sx(b>>32);b=0;fz=fe=0;fv=0;x1=t1;}
{int t1=X[atx(r5)];set1(b,t1);}
{{u32 s=(b>>32)&0xffffff;int n=(x1&63);fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;}
{{u32 s=(b>>32)&0xffffff;int n=(x1&63);fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;}
{{u32 s=(b>>32)&0xffffff;int n=(x1&63);fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;}
{set1(b,(int)(b>>32)&(63));fz=sx(b>>32);fv=0;}
{{u64 q=((i64)63<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if(fz==0)goto L2751;
{set1(b,(int)(b>>32)^(x0));fz=sx(b>>32);fv=0;}
{set1(b,(int)(b>>32)&(63));fz=sx(b>>32);fv=0;}
if(fz==0)goto L2751;
{set1(a,63);}
{int t1=sx(r5);b=0;fz=fe=0;fv=0;x1=t1;}
{set1(a,(int)(a>>32)&(x0));fz=sx(a>>32);fv=0;set1(b,1);}
goto L9de;
La04:;{int t1=X[0x932];r5=(t1)&0xffffff;}
lca06=383;if(!lca06)goto La0a;
La08:;{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+1)&0xffffff;x1=t2;}
{int t1=x1;u32 t2=r5;r5=(r5+1)&0xffffff;X[tox(t2)]=t1;} Ea06:if(--lca06>0)goto La08;
La0a:;{int t1=X[0x932];r3=(t1)&0xffffff;}
{b=((i64)x0<<32);x0=1048576;}
{{u32 s=(b>>32)&0xffffff;int n=16;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;}
{int t1=sx(a>>32);u32 t2=r3;{u32&r=t2;r=(r+0x182)&0xffffff;}X[tox(t2)]=t1;}
{{i64 s=a;int n=7;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{int t1=lim(b);b=((i64)x0<<32);x0=t1;}
{{u32 s=(b>>32)&0xffffff;int n=(x0&63);fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{int t1=X[0x6];x1=t1;}
{int t1=sx(a>>32);u32 t2=r3;{u32&r=t2;r=(r+0x183)&0xffffff;}X[tox(t2)]=t1;}
{set1(b,(int)(b>>32)|(x1));fz=sx(b>>32);fv=0;x1=80;}
{int t1=sx(b>>32);b=((i64)x1<<32);X[0x6]=t1;}
{bool c=(X[0x6]>>18&1)==0;if(c)goto La25;}
{b=((i64)x0<<32);}
{{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{{u32 s=(b>>32)&0xffffff;int n=3;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{{u64 q=((i64)59446<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{int t1=sx(b>>32);b=((i64)x1<<32);r6=(t1)&0xffffff;}
{int t1=sx(a>>32);u32 t2=r6;r6=(r6+1)&0xffffff;set1(a,(int)(a>>32)&(x1));fz=sx(a>>32);fv=0;X[tox(t2)]=t1;}
{{i64 s=a;int n=7;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{int t1=sx(a>>32);X[tox(r6)]=t1;}
La25:;{set1(b,(int)(b>>32)|(x0));fz=sx(b>>32);fv=0;a=(i64)(0)<<32;}
{int t1=sx(b>>32);b=((i64)x0<<32);X[0x76c]=t1;}
{int t1=sx(m6);X[0x933]=t1;}
{SPILL;f_a67(S);FILL;}
{SPILL;f_ae6(S);FILL;}
{r0=(2744)&0xffffff;}
{n0=(428)&0xffffff;}
{r2=(1826)&0xffffff;}
lca33=16;if(!lca33)goto La3b;
La35:;{set1(b,127);}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+n0)&0xffffff;x0=t2;}
{int t1=x0;set1(b,(int)(b>>32)&(x0));fz=sx(b>>32);fv=0;a=(i64)(t1)<<32;}
{{u32 s=(a>>32)&0xffffff;int n=7;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;}
{int t1=sx(a>>32);u32 t2=r2;r2=(r2+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=sx(b>>32);u32 t2=r2;r2=(r2+1)&0xffffff;X[tox(t2)]=t1;} Ea33:if(--lca33>0)goto La35;
La3b:;SPILL;return;
La3c:;{int t1=sx(m6);X[0x933]=t1;}
SPILL;return;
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
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.r3=r3;S.m3=m3;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;r3=S.r3;m3=S.m3;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_9a9(State& S){
i64 a=S.a;i64 b=S.b;u32 r3=S.r3;u32 m3=S.m3;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{SPILL;f_277b(S);FILL;}
{b=0;fz=fe=0;fv=0;set1(a,2);}
{int t1=sx(a>>32);u32 t2=r3;{u32&r=t2;r=(r+0x8)&0xffffff;}X[tox(t2)]=t1;}
{int t1=lim(b);u32 t2=r3;{u32&r=t2;r=(r+0x18)&0xffffff;}X[tox(t2)]=t1;}
{int t1=lim(b);u32 t2=r3;{u32&r=t2;r=(r+0x28)&0xffffff;}X[tox(t2)]=t1;}
{int t1=lim(b);u32 t2=r3;{u32&r=t2;r=(r+0x61)&0xffffff;}X[tox(t2)]=t1;}
{int t1=lim(b);u32 t2=r3;{u32&r=t2;r=(r+0x138)&0xffffff;}X[tox(t2)]=t1;}
{int t1=lim(b);u32 t2=r3;{u32&r=t2;r=(r+0x142)&0xffffff;}X[tox(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.r0=r0;S.r1=r1;S.n0=n0;S.n1=n1;S.n7=n7;S.m0=m0;S.m1=m1;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;r0=S.r0;r1=S.r1;n0=S.n0;n1=S.n1;n7=S.n7;m0=S.m0;m1=S.m1;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_9b9(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;u32 r0=S.r0;u32 r1=S.r1;u32 n0=S.n0;u32 n1=S.n1;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc1e90=0;
{SPILL;f_44a(S);FILL;}
{b=0;fz=fe=0;fv=0;x0=-1048576;}
{int t1=X[0x6];a=(i64)(t1)<<32;}
{int t1=lim(b);set1(a,(int)(a>>32)|(x0));fz=sx(a>>32);fv=0;X[0x2f1c]=t1;}
{int t1=sx(a>>32);X[0x6]=t1;}
goto L1bf4;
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
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r6=r6;S.n0=n0;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r6=S.r6;n0=S.n0;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_9c1(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r6=S.r6;u32 n0=S.n0;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lca06=0;int lca33=0;int lc2782=0;
{SPILL;f_278b(S);FILL;}
{a=0;fz=fe=0;fv=0;r3=(59030)&0xffffff;}
{b=0;fz=fe=0;fv=0;set1(a,63);}
{int t1=X[0x933];x0=t1;}
{set1(a,(int)(a>>32)&(x0));fz=sx(a>>32);fv=0;set1(b,1);}
{int t1=X[0xe811];x1=t1;}
{int t1=X[0x931];b=(i64)(t1)<<32;}
{{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;y0=0;}
{{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;y1=62720;}
{{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{int t1=sx(b>>32);set1(b,(int)(b>>32)&(y0));fz=sx(b>>32);fv=0;r1=(t1)&0xffffff;}
{{i64 s=b;int n=3;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{int t1=sx(b>>32);b=0;fz=fe=0;fv=0;y1=t1;}
{set1(b,63);}
{int t1=x1;set0(b,t1);}
{{i64 s=b;int n=(y1&63);fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{{i64 s=b;int n=(y1&63);fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{{i64 s=b;int n=(y1&63);fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{int t1=X[atx(r1)];set1(b,~(int)(b>>32));fz=sx(b>>32);fv=0;y1=t1;}
{int t1=sx(b>>8);set1(b,(int)(b>>32)&(y1));fz=sx(b>>32);fv=0;y0=t1;}
{set1(b,(int)(b>>32)|(y0));fz=sx(b>>32);fv=0;}
{int t1=sx(b>>32);b=0;fz=fe=0;fv=0;X[tox(r1)]=t1;}
{set1(b,1);}
L9de:;{int t1=X[0x931];{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;a=(i64)(t1)<<32;}
if(fz==0)goto La04;
{int v=x0;fc=v>>7&1;}
if(fc){i64 z=fz,e=fe;int v=fv,c=fc;fv=b==INT64_MIN;b=(i64)(0-(u64)b);fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
{{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r0=(2497)&0xffffff;}
if(fz<0)goto La3c;
{{u64 q=((i64)1024<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)==fv)goto La3c;
{int t1=sx(a>>32);X[0x931]=t1;}
{{i64 s=a;int n=2;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{u64 q=((i64)62720<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{x1=0;}
{int t1=sx(b>>32);set1(b,(int)(b>>32)&(x1));fz=sx(b>>32);fv=0;r5=(t1)&0xffffff;}
{{i64 s=b;int n=3;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{int t1=sx(b>>32);b=0;fz=fe=0;fv=0;x1=t1;}
{int t1=X[atx(r5)];set1(b,t1);}
{{u32 s=(b>>32)&0xffffff;int n=(x1&63);fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;}
{{u32 s=(b>>32)&0xffffff;int n=(x1&63);fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;}
{{u32 s=(b>>32)&0xffffff;int n=(x1&63);fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;}
{set1(b,(int)(b>>32)&(63));fz=sx(b>>32);fv=0;}
{{u64 q=((i64)63<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if(fz==0)goto L2751;
{set1(b,(int)(b>>32)^(x0));fz=sx(b>>32);fv=0;}
{set1(b,(int)(b>>32)&(63));fz=sx(b>>32);fv=0;}
if(fz==0)goto L2751;
{set1(a,63);}
{int t1=sx(r5);b=0;fz=fe=0;fv=0;x1=t1;}
{set1(a,(int)(a>>32)&(x0));fz=sx(a>>32);fv=0;set1(b,1);}
goto L9de;
La04:;{int t1=X[0x932];r5=(t1)&0xffffff;}
lca06=383;if(!lca06)goto La0a;
La08:;{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+1)&0xffffff;x1=t2;}
{int t1=x1;u32 t2=r5;r5=(r5+1)&0xffffff;X[tox(t2)]=t1;} Ea06:if(--lca06>0)goto La08;
La0a:;{int t1=X[0x932];r3=(t1)&0xffffff;}
{b=((i64)x0<<32);x0=1048576;}
{{u32 s=(b>>32)&0xffffff;int n=16;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;}
{int t1=sx(a>>32);u32 t2=r3;{u32&r=t2;r=(r+0x182)&0xffffff;}X[tox(t2)]=t1;}
{{i64 s=a;int n=7;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{int t1=lim(b);b=((i64)x0<<32);x0=t1;}
{{u32 s=(b>>32)&0xffffff;int n=(x0&63);fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{int t1=X[0x6];x1=t1;}
{int t1=sx(a>>32);u32 t2=r3;{u32&r=t2;r=(r+0x183)&0xffffff;}X[tox(t2)]=t1;}
{set1(b,(int)(b>>32)|(x1));fz=sx(b>>32);fv=0;x1=80;}
{int t1=sx(b>>32);b=((i64)x1<<32);X[0x6]=t1;}
{bool c=(X[0x6]>>18&1)==0;if(c)goto La25;}
{b=((i64)x0<<32);}
{{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{{u32 s=(b>>32)&0xffffff;int n=3;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{{u64 q=((i64)59446<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{int t1=sx(b>>32);b=((i64)x1<<32);r6=(t1)&0xffffff;}
{int t1=sx(a>>32);u32 t2=r6;r6=(r6+1)&0xffffff;set1(a,(int)(a>>32)&(x1));fz=sx(a>>32);fv=0;X[tox(t2)]=t1;}
{{i64 s=a;int n=7;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{int t1=sx(a>>32);X[tox(r6)]=t1;}
La25:;{set1(b,(int)(b>>32)|(x0));fz=sx(b>>32);fv=0;a=(i64)(0)<<32;}
{int t1=sx(b>>32);b=((i64)x0<<32);X[0x76c]=t1;}
{int t1=sx(m6);X[0x933]=t1;}
{SPILL;f_a67(S);FILL;}
{SPILL;f_ae6(S);FILL;}
{r0=(2744)&0xffffff;}
{n0=(428)&0xffffff;}
{r2=(1826)&0xffffff;}
lca33=16;if(!lca33)goto La3b;
La35:;{set1(b,127);}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+n0)&0xffffff;x0=t2;}
{int t1=x0;set1(b,(int)(b>>32)&(x0));fz=sx(b>>32);fv=0;a=(i64)(t1)<<32;}
{{u32 s=(a>>32)&0xffffff;int n=7;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;}
{int t1=sx(a>>32);u32 t2=r2;r2=(r2+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=sx(b>>32);u32 t2=r2;r2=(r2+1)&0xffffff;X[tox(t2)]=t1;} Ea33:if(--lca33>0)goto La35;
La3b:;SPILL;return;
La3c:;{int t1=sx(m6);X[0x933]=t1;}
SPILL;return;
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
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r6=r6;S.n0=n0;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r6=S.r6;n0=S.n0;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_9c6(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r6=S.r6;u32 n0=S.n0;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lca06=0;int lca33=0;int lc2782=0;
{int t1=X[0x933];x0=t1;}
{set1(a,(int)(a>>32)&(x0));fz=sx(a>>32);fv=0;set1(b,1);}
{int t1=X[0xe811];x1=t1;}
{int t1=X[0x931];b=(i64)(t1)<<32;}
{{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;y0=0;}
{{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;y1=62720;}
{{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{int t1=sx(b>>32);set1(b,(int)(b>>32)&(y0));fz=sx(b>>32);fv=0;r1=(t1)&0xffffff;}
{{i64 s=b;int n=3;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{int t1=sx(b>>32);b=0;fz=fe=0;fv=0;y1=t1;}
{set1(b,63);}
{int t1=x1;set0(b,t1);}
{{i64 s=b;int n=(y1&63);fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{{i64 s=b;int n=(y1&63);fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{{i64 s=b;int n=(y1&63);fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{int t1=X[atx(r1)];set1(b,~(int)(b>>32));fz=sx(b>>32);fv=0;y1=t1;}
{int t1=sx(b>>8);set1(b,(int)(b>>32)&(y1));fz=sx(b>>32);fv=0;y0=t1;}
{set1(b,(int)(b>>32)|(y0));fz=sx(b>>32);fv=0;}
{int t1=sx(b>>32);b=0;fz=fe=0;fv=0;X[tox(r1)]=t1;}
{set1(b,1);}
L9de:;{int t1=X[0x931];{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;a=(i64)(t1)<<32;}
if(fz==0)goto La04;
{int v=x0;fc=v>>7&1;}
if(fc){i64 z=fz,e=fe;int v=fv,c=fc;fv=b==INT64_MIN;b=(i64)(0-(u64)b);fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
{{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r0=(2497)&0xffffff;}
if(fz<0)goto La3c;
{{u64 q=((i64)1024<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)==fv)goto La3c;
{int t1=sx(a>>32);X[0x931]=t1;}
{{i64 s=a;int n=2;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{u64 q=((i64)62720<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{x1=0;}
{int t1=sx(b>>32);set1(b,(int)(b>>32)&(x1));fz=sx(b>>32);fv=0;r5=(t1)&0xffffff;}
{{i64 s=b;int n=3;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{int t1=sx(b>>32);b=0;fz=fe=0;fv=0;x1=t1;}
{int t1=X[atx(r5)];set1(b,t1);}
{{u32 s=(b>>32)&0xffffff;int n=(x1&63);fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;}
{{u32 s=(b>>32)&0xffffff;int n=(x1&63);fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;}
{{u32 s=(b>>32)&0xffffff;int n=(x1&63);fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;}
{set1(b,(int)(b>>32)&(63));fz=sx(b>>32);fv=0;}
{{u64 q=((i64)63<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if(fz==0)goto L2751;
{set1(b,(int)(b>>32)^(x0));fz=sx(b>>32);fv=0;}
{set1(b,(int)(b>>32)&(63));fz=sx(b>>32);fv=0;}
if(fz==0)goto L2751;
{set1(a,63);}
{int t1=sx(r5);b=0;fz=fe=0;fv=0;x1=t1;}
{set1(a,(int)(a>>32)&(x0));fz=sx(a>>32);fv=0;set1(b,1);}
goto L9de;
La04:;{int t1=X[0x932];r5=(t1)&0xffffff;}
lca06=383;if(!lca06)goto La0a;
La08:;{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+1)&0xffffff;x1=t2;}
{int t1=x1;u32 t2=r5;r5=(r5+1)&0xffffff;X[tox(t2)]=t1;} Ea06:if(--lca06>0)goto La08;
La0a:;{int t1=X[0x932];r3=(t1)&0xffffff;}
{b=((i64)x0<<32);x0=1048576;}
{{u32 s=(b>>32)&0xffffff;int n=16;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;}
{int t1=sx(a>>32);u32 t2=r3;{u32&r=t2;r=(r+0x182)&0xffffff;}X[tox(t2)]=t1;}
{{i64 s=a;int n=7;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{int t1=lim(b);b=((i64)x0<<32);x0=t1;}
{{u32 s=(b>>32)&0xffffff;int n=(x0&63);fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{int t1=X[0x6];x1=t1;}
{int t1=sx(a>>32);u32 t2=r3;{u32&r=t2;r=(r+0x183)&0xffffff;}X[tox(t2)]=t1;}
{set1(b,(int)(b>>32)|(x1));fz=sx(b>>32);fv=0;x1=80;}
{int t1=sx(b>>32);b=((i64)x1<<32);X[0x6]=t1;}
{bool c=(X[0x6]>>18&1)==0;if(c)goto La25;}
{b=((i64)x0<<32);}
{{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{{u32 s=(b>>32)&0xffffff;int n=3;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{{u64 q=((i64)59446<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{int t1=sx(b>>32);b=((i64)x1<<32);r6=(t1)&0xffffff;}
{int t1=sx(a>>32);u32 t2=r6;r6=(r6+1)&0xffffff;set1(a,(int)(a>>32)&(x1));fz=sx(a>>32);fv=0;X[tox(t2)]=t1;}
{{i64 s=a;int n=7;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{int t1=sx(a>>32);X[tox(r6)]=t1;}
La25:;{set1(b,(int)(b>>32)|(x0));fz=sx(b>>32);fv=0;a=(i64)(0)<<32;}
{int t1=sx(b>>32);b=((i64)x0<<32);X[0x76c]=t1;}
{int t1=sx(m6);X[0x933]=t1;}
{SPILL;f_a67(S);FILL;}
{SPILL;f_ae6(S);FILL;}
{r0=(2744)&0xffffff;}
{n0=(428)&0xffffff;}
{r2=(1826)&0xffffff;}
lca33=16;if(!lca33)goto La3b;
La35:;{set1(b,127);}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+n0)&0xffffff;x0=t2;}
{int t1=x0;set1(b,(int)(b>>32)&(x0));fz=sx(b>>32);fv=0;a=(i64)(t1)<<32;}
{{u32 s=(a>>32)&0xffffff;int n=7;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;}
{int t1=sx(a>>32);u32 t2=r2;r2=(r2+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=sx(b>>32);u32 t2=r2;r2=(r2+1)&0xffffff;X[tox(t2)]=t1;} Ea33:if(--lca33>0)goto La35;
La3b:;SPILL;return;
La3c:;{int t1=sx(m6);X[0x933]=t1;}
SPILL;return;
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
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r6=r6;S.n0=n0;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r6=S.r6;n0=S.n0;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_9f5(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r6=S.r6;u32 n0=S.n0;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lca06=0;int lca33=0;int lc2782=0;
goto L9f5;
L9de:;{int t1=X[0x931];{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;a=(i64)(t1)<<32;}
if(fz==0)goto La04;
{int v=x0;fc=v>>7&1;}
if(fc){i64 z=fz,e=fe;int v=fv,c=fc;fv=b==INT64_MIN;b=(i64)(0-(u64)b);fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
{{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r0=(2497)&0xffffff;}
if(fz<0)goto La3c;
{{u64 q=((i64)1024<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)==fv)goto La3c;
{int t1=sx(a>>32);X[0x931]=t1;}
{{i64 s=a;int n=2;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{u64 q=((i64)62720<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{x1=0;}
{int t1=sx(b>>32);set1(b,(int)(b>>32)&(x1));fz=sx(b>>32);fv=0;r5=(t1)&0xffffff;}
{{i64 s=b;int n=3;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{int t1=sx(b>>32);b=0;fz=fe=0;fv=0;x1=t1;}
{int t1=X[atx(r5)];set1(b,t1);}
{{u32 s=(b>>32)&0xffffff;int n=(x1&63);fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;}
{{u32 s=(b>>32)&0xffffff;int n=(x1&63);fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;}
L9f5:;{{u32 s=(b>>32)&0xffffff;int n=(x1&63);fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;}
{set1(b,(int)(b>>32)&(63));fz=sx(b>>32);fv=0;}
{{u64 q=((i64)63<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if(fz==0)goto L2751;
{set1(b,(int)(b>>32)^(x0));fz=sx(b>>32);fv=0;}
{set1(b,(int)(b>>32)&(63));fz=sx(b>>32);fv=0;}
if(fz==0)goto L2751;
{set1(a,63);}
{int t1=sx(r5);b=0;fz=fe=0;fv=0;x1=t1;}
{set1(a,(int)(a>>32)&(x0));fz=sx(a>>32);fv=0;set1(b,1);}
goto L9de;
La04:;{int t1=X[0x932];r5=(t1)&0xffffff;}
lca06=383;if(!lca06)goto La0a;
La08:;{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+1)&0xffffff;x1=t2;}
{int t1=x1;u32 t2=r5;r5=(r5+1)&0xffffff;X[tox(t2)]=t1;} Ea06:if(--lca06>0)goto La08;
La0a:;{int t1=X[0x932];r3=(t1)&0xffffff;}
{b=((i64)x0<<32);x0=1048576;}
{{u32 s=(b>>32)&0xffffff;int n=16;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;}
{int t1=sx(a>>32);u32 t2=r3;{u32&r=t2;r=(r+0x182)&0xffffff;}X[tox(t2)]=t1;}
{{i64 s=a;int n=7;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{int t1=lim(b);b=((i64)x0<<32);x0=t1;}
{{u32 s=(b>>32)&0xffffff;int n=(x0&63);fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{int t1=X[0x6];x1=t1;}
{int t1=sx(a>>32);u32 t2=r3;{u32&r=t2;r=(r+0x183)&0xffffff;}X[tox(t2)]=t1;}
{set1(b,(int)(b>>32)|(x1));fz=sx(b>>32);fv=0;x1=80;}
{int t1=sx(b>>32);b=((i64)x1<<32);X[0x6]=t1;}
{bool c=(X[0x6]>>18&1)==0;if(c)goto La25;}
{b=((i64)x0<<32);}
{{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{{u32 s=(b>>32)&0xffffff;int n=3;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{{u64 q=((i64)59446<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{int t1=sx(b>>32);b=((i64)x1<<32);r6=(t1)&0xffffff;}
{int t1=sx(a>>32);u32 t2=r6;r6=(r6+1)&0xffffff;set1(a,(int)(a>>32)&(x1));fz=sx(a>>32);fv=0;X[tox(t2)]=t1;}
{{i64 s=a;int n=7;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{int t1=sx(a>>32);X[tox(r6)]=t1;}
La25:;{set1(b,(int)(b>>32)|(x0));fz=sx(b>>32);fv=0;a=(i64)(0)<<32;}
{int t1=sx(b>>32);b=((i64)x0<<32);X[0x76c]=t1;}
{int t1=sx(m6);X[0x933]=t1;}
{SPILL;f_a67(S);FILL;}
{SPILL;f_ae6(S);FILL;}
{r0=(2744)&0xffffff;}
{n0=(428)&0xffffff;}
{r2=(1826)&0xffffff;}
lca33=16;if(!lca33)goto La3b;
La35:;{set1(b,127);}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+n0)&0xffffff;x0=t2;}
{int t1=x0;set1(b,(int)(b>>32)&(x0));fz=sx(b>>32);fv=0;a=(i64)(t1)<<32;}
{{u32 s=(a>>32)&0xffffff;int n=7;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;}
{int t1=sx(a>>32);u32 t2=r2;r2=(r2+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=sx(b>>32);u32 t2=r2;r2=(r2+1)&0xffffff;X[tox(t2)]=t1;} Ea33:if(--lca33>0)goto La35;
La3b:;SPILL;return;
La3c:;{int t1=sx(m6);X[0x933]=t1;}
SPILL;return;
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
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.r1=r1;S.r3=r3;S.m1=m1;S.m3=m3;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;r1=S.r1;r3=S.r3;m1=S.m1;m3=S.m3;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_a3f(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;u32 r1=S.r1;u32 r3=S.r3;u32 m1=S.m1;u32 m3=S.m3;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lca41=0;
{b=((i64)x0<<32);r1=(61585)&0xffffff;}
lca41=383;if(!lca41)goto La45;
La43:;{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;x1=t2;}
{int t1=x1;u32 t2=r3;r3=(r3+1)&0xffffff;X[tox(t2)]=t1;} Ea41:if(--lca41>0)goto La43;
La45:;{{u32 s=(b>>32)&0xffffff;int n=16;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;}
{a=(i64)(1048576)<<32;}
{{u32 s=(a>>32)&0xffffff;int n=(sx(b>>32)&63);fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;}
{int t1=X[0x6];x0=t1;}
{set1(a,(int)(a>>32)|(x0));fz=sx(a>>32);fv=0;}
{int t1=sx(a>>32);X[0x6]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.n0=n0;S.n7=n7;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;n0=S.n0;n7=S.n7;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_a4c(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 n0=S.n0;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lca33=0;int lca4f=0;
goto La4c;
La2d:;{r0=(2744)&0xffffff;}
{n0=(428)&0xffffff;}
{r2=(1826)&0xffffff;}
lca33=16;if(!lca33)goto La3b;
La35:;{set1(b,127);}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+n0)&0xffffff;x0=t2;}
{int t1=x0;set1(b,(int)(b>>32)&(x0));fz=sx(b>>32);fv=0;a=(i64)(t1)<<32;}
{{u32 s=(a>>32)&0xffffff;int n=7;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;}
{int t1=sx(a>>32);u32 t2=r2;r2=(r2+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=sx(b>>32);u32 t2=r2;r2=(r2+1)&0xffffff;X[tox(t2)]=t1;} Ea33:if(--lca33>0)goto La35;
La3b:;SPILL;return;
La4c:;{b=((i64)x0<<32);r1=(61585)&0xffffff;}
{int t1=sx(r3);r0=(t1)&0xffffff;}
lca4f=383;if(!lca4f)goto La53;
La51:;{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;x1=t2;}
{int t1=x1;u32 t2=r1;r1=(r1+1)&0xffffff;X[tox(t2)]=t1;} Ea4f:if(--lca4f>0)goto La51;
La53:;{u32 t1=r3;{u32&r=t1;r=(r+0x182)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{b=((i64)x0<<32);x0=1048576;}
{{u32 s=(b>>32)&0xffffff;int n=16;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;}
{{i64 s=a;int n=7;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{int t1=lim(b);b=((i64)x0<<32);x0=t1;}
{{u32 s=(b>>32)&0xffffff;int n=(x0&63);fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{int t1=sx(r3);r0=(t1)&0xffffff;}
{int t1=sx(a>>32);u32 t2=r3;{u32&r=t2;r=(r+0x183)&0xffffff;}X[tox(t2)]=t1;}
{{i64 s=a;int n=7;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{int t1=sx(b>>32);X[0x18]=t1;}
{int t1=sx(a>>32);u32 t2=r0;{u32&r=t2;r=(r+0x182)&0xffffff;}X[tox(t2)]=t1;}
{int t1=x0;n7=(t1)&0xffffff;}
{SPILL;f_274e(S);FILL;}
{int t1=sx(n7);a=0;fz=fe=0;fv=0;b=(i64)(t1)<<32;}
{SPILL;f_a67(S);FILL;}
goto La2d;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.r0=r0;S.r2=r2;S.r3=r3;S.n0=n0;S.n7=n7;S.m0=m0;S.m2=m2;S.m3=m3;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;r0=S.r0;r2=S.r2;r3=S.r3;n0=S.n0;n7=S.n7;m0=S.m0;m2=S.m2;m3=S.m3;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_a53(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;u32 r0=S.r0;u32 r2=S.r2;u32 r3=S.r3;u32 n0=S.n0;u32 n7=S.n7;u32 m0=S.m0;u32 m2=S.m2;u32 m3=S.m3;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lca33=0;
goto La53;
La2d:;{r0=(2744)&0xffffff;}
{n0=(428)&0xffffff;}
{r2=(1826)&0xffffff;}
lca33=16;if(!lca33)goto La3b;
La35:;{set1(b,127);}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+n0)&0xffffff;x0=t2;}
{int t1=x0;set1(b,(int)(b>>32)&(x0));fz=sx(b>>32);fv=0;a=(i64)(t1)<<32;}
{{u32 s=(a>>32)&0xffffff;int n=7;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;}
{int t1=sx(a>>32);u32 t2=r2;r2=(r2+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=sx(b>>32);u32 t2=r2;r2=(r2+1)&0xffffff;X[tox(t2)]=t1;} Ea33:if(--lca33>0)goto La35;
La3b:;SPILL;return;
La53:;{u32 t1=r3;{u32&r=t1;r=(r+0x182)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{b=((i64)x0<<32);x0=1048576;}
{{u32 s=(b>>32)&0xffffff;int n=16;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;}
{{i64 s=a;int n=7;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{int t1=lim(b);b=((i64)x0<<32);x0=t1;}
{{u32 s=(b>>32)&0xffffff;int n=(x0&63);fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{int t1=sx(r3);r0=(t1)&0xffffff;}
{int t1=sx(a>>32);u32 t2=r3;{u32&r=t2;r=(r+0x183)&0xffffff;}X[tox(t2)]=t1;}
{{i64 s=a;int n=7;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{int t1=sx(b>>32);X[0x18]=t1;}
{int t1=sx(a>>32);u32 t2=r0;{u32&r=t2;r=(r+0x182)&0xffffff;}X[tox(t2)]=t1;}
{int t1=x0;n7=(t1)&0xffffff;}
{SPILL;f_274e(S);FILL;}
{int t1=sx(n7);a=0;fz=fe=0;fv=0;b=(i64)(t1)<<32;}
{SPILL;f_a67(S);FILL;}
goto La2d;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.r0=r0;S.r2=r2;S.r3=r3;S.n0=n0;S.n7=n7;S.m0=m0;S.m2=m2;S.m3=m3;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;r0=S.r0;r2=S.r2;r3=S.r3;n0=S.n0;n7=S.n7;m0=S.m0;m2=S.m2;m3=S.m3;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_a55(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;u32 r0=S.r0;u32 r2=S.r2;u32 r3=S.r3;u32 n0=S.n0;u32 n7=S.n7;u32 m0=S.m0;u32 m2=S.m2;u32 m3=S.m3;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lca33=0;
goto La55;
La2d:;{r0=(2744)&0xffffff;}
{n0=(428)&0xffffff;}
{r2=(1826)&0xffffff;}
lca33=16;if(!lca33)goto La3b;
La35:;{set1(b,127);}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+n0)&0xffffff;x0=t2;}
{int t1=x0;set1(b,(int)(b>>32)&(x0));fz=sx(b>>32);fv=0;a=(i64)(t1)<<32;}
{{u32 s=(a>>32)&0xffffff;int n=7;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;}
{int t1=sx(a>>32);u32 t2=r2;r2=(r2+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=sx(b>>32);u32 t2=r2;r2=(r2+1)&0xffffff;X[tox(t2)]=t1;} Ea33:if(--lca33>0)goto La35;
La3b:;SPILL;return;
La55:;{b=((i64)x0<<32);x0=1048576;}
{{u32 s=(b>>32)&0xffffff;int n=16;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;}
{{i64 s=a;int n=7;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{int t1=lim(b);b=((i64)x0<<32);x0=t1;}
{{u32 s=(b>>32)&0xffffff;int n=(x0&63);fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{int t1=sx(r3);r0=(t1)&0xffffff;}
{int t1=sx(a>>32);u32 t2=r3;{u32&r=t2;r=(r+0x183)&0xffffff;}X[tox(t2)]=t1;}
{{i64 s=a;int n=7;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{int t1=sx(b>>32);X[0x18]=t1;}
{int t1=sx(a>>32);u32 t2=r0;{u32&r=t2;r=(r+0x182)&0xffffff;}X[tox(t2)]=t1;}
{int t1=x0;n7=(t1)&0xffffff;}
{SPILL;f_274e(S);FILL;}
{int t1=sx(n7);a=0;fz=fe=0;fv=0;b=(i64)(t1)<<32;}
{SPILL;f_a67(S);FILL;}
goto La2d;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.r0=r0;S.r2=r2;S.n0=n0;S.n7=n7;S.m0=m0;S.m2=m2;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;r0=S.r0;r2=S.r2;n0=S.n0;n7=S.n7;m0=S.m0;m2=S.m2;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_a5d(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;u32 r0=S.r0;u32 r2=S.r2;u32 n0=S.n0;u32 n7=S.n7;u32 m0=S.m0;u32 m2=S.m2;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lca33=0;
goto La5d;
La2d:;{r0=(2744)&0xffffff;}
{n0=(428)&0xffffff;}
{r2=(1826)&0xffffff;}
lca33=16;if(!lca33)goto La3b;
La35:;{set1(b,127);}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+n0)&0xffffff;x0=t2;}
{int t1=x0;set1(b,(int)(b>>32)&(x0));fz=sx(b>>32);fv=0;a=(i64)(t1)<<32;}
{{u32 s=(a>>32)&0xffffff;int n=7;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;}
{int t1=sx(a>>32);u32 t2=r2;r2=(r2+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=sx(b>>32);u32 t2=r2;r2=(r2+1)&0xffffff;X[tox(t2)]=t1;} Ea33:if(--lca33>0)goto La35;
La3b:;SPILL;return;
La5d:;{{i64 s=a;int n=7;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{int t1=sx(b>>32);X[0x18]=t1;}
{int t1=sx(a>>32);u32 t2=r0;{u32&r=t2;r=(r+0x182)&0xffffff;}X[tox(t2)]=t1;}
{int t1=x0;n7=(t1)&0xffffff;}
{SPILL;f_274e(S);FILL;}
{int t1=sx(n7);a=0;fz=fe=0;fv=0;b=(i64)(t1)<<32;}
{SPILL;f_a67(S);FILL;}
goto La2d;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x1=x1;S.y0=y0;S.r1=r1;S.r3=r3;S.r4=r4;S.n4=n4;S.m1=m1;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x1=S.x1;y0=S.y0;r1=S.r1;r3=S.r3;r4=S.r4;n4=S.n4;m1=S.m1;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_a67(State& S){
i64 a=S.a;i64 b=S.b;int x1=S.x1;int y0=S.y0;u32 r1=S.r1;u32 r3=S.r3;u32 r4=S.r4;u32 n4=S.n4;u32 m1=S.m1;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lca6b=0;
goto La67;
L494:;{a=0;fz=fe=0;fv=0;r1=(1746)&0xffffff;}
{n4=(10)&0xffffff;}
{int t1=lim(a);X[0x6eb]=t1;}
{int t1=sx(b>>32);y0=t1;}
goto L4a0;
L49b:;{u32 t1=r4;{u32&r=t1;r=(r+n4)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{int t1=sx(r1);{u64 q=((i64)y0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;X[0x10]=t1;}
if(fz!=0)goto L4a0;
{SPILL;f_47c(S);FILL;}
{r1=(r1-1)&0xffffff;}
L4a0:;{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;b=0;fz=fe=0;fv=0;x1=t2;}
{int t1=x1;{u64 q=((i64)x1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r4=(t1)&0xffffff;}
if(fz!=0)goto L49b;
SPILL;return;
La67:;{int t1=sx(r3);a=0;fz=fe=0;fv=0;r4=(t1)&0xffffff;}
{n4=(406)&0xffffff;}
{r4=(r4+n4)&0xffffff;}
lca6b=8;if(!lca6b)goto La6f;
La6d:;{int t1=lim(a);u32 t2=r4;r4=(r4+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=lim(a);u32 t2=r4;r4=(r4+1)&0xffffff;X[tox(t2)]=t1;} Ea6b:if(--lca6b>0)goto La6d;
La6f:;{SPILL;f_1acd(S);FILL;}
goto L494;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x1=x1;S.y0=y0;S.r1=r1;S.r4=r4;S.n4=n4;S.m1=m1;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x1=S.x1;y0=S.y0;r1=S.r1;r4=S.r4;n4=S.n4;m1=S.m1;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_a6d(State& S){
i64 a=S.a;i64 b=S.b;int x1=S.x1;int y0=S.y0;u32 r1=S.r1;u32 r4=S.r4;u32 n4=S.n4;u32 m1=S.m1;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
goto La6d;
L494:;{a=0;fz=fe=0;fv=0;r1=(1746)&0xffffff;}
{n4=(10)&0xffffff;}
{int t1=lim(a);X[0x6eb]=t1;}
{int t1=sx(b>>32);y0=t1;}
goto L4a0;
L49b:;{u32 t1=r4;{u32&r=t1;r=(r+n4)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{int t1=sx(r1);{u64 q=((i64)y0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;X[0x10]=t1;}
if(fz!=0)goto L4a0;
{SPILL;f_47c(S);FILL;}
{r1=(r1-1)&0xffffff;}
L4a0:;{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;b=0;fz=fe=0;fv=0;x1=t2;}
{int t1=x1;{u64 q=((i64)x1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r4=(t1)&0xffffff;}
if(fz!=0)goto L49b;
SPILL;return;
La6d:;{int t1=lim(a);u32 t2=r4;r4=(r4+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=lim(a);u32 t2=r4;r4=(r4+1)&0xffffff;X[tox(t2)]=t1;}
{SPILL;f_1acd(S);FILL;}
goto L494;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.r0=r0;S.r3=r3;S.n4=n4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;r0=S.r0;r3=S.r3;n4=S.n4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_a72(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;u32 r0=S.r0;u32 r3=S.r3;u32 n4=S.n4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{int t1=sx(r3);a=((i64)x0<<32);r0=(t1)&0xffffff;}
{{u32 s=(a>>32)&0xffffff;int n=16;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;}
{x0=-1048576;}
{int t1=X[0x6];b=(i64)(t1)<<32;}
{int t1=sx(a>>32);set1(b,(int)(b>>32)|(x0));fz=sx(b>>32);fv=0;n4=(t1)&0xffffff;}
{{u64 q=((i64)192<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{int t1=sx(b>>32);X[0x6]=t1;}
{int t1=sx(a>>32);X[0x76c]=t1;}
{SPILL;f_17ba(S);FILL;}
{int t1=sx(n4);b=(i64)(t1)<<32;}
{SPILL;f_a67(S);FILL;}
goto Lae6;
Lae6:;{bool c=(X[0x6]>>12&1);if(c)goto Laf1;}
;
for(int q=2;q>0;q--){}
;
Laf1:;SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.n4=n4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;n4=S.n4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_a74(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;u32 n4=S.n4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{x0=-1048576;}
{int t1=X[0x6];b=(i64)(t1)<<32;}
{int t1=sx(a>>32);set1(b,(int)(b>>32)|(x0));fz=sx(b>>32);fv=0;n4=(t1)&0xffffff;}
{{u64 q=((i64)192<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{int t1=sx(b>>32);X[0x6]=t1;}
{int t1=sx(a>>32);X[0x76c]=t1;}
{SPILL;f_17ba(S);FILL;}
{int t1=sx(n4);b=(i64)(t1)<<32;}
{SPILL;f_a67(S);FILL;}
goto Lae6;
Lae6:;{bool c=(X[0x6]>>12&1);if(c)goto Laf1;}
;
for(int q=2;q>0;q--){}
;
Laf1:;SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r3=r3;S.r4=r4;S.m0=m0;S.m1=m1;S.m4=m4;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r3=S.r3;r4=S.r4;m0=S.m0;m1=S.m1;m4=S.m4;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_a82(State& S){
i64 a=S.a;i64 b=S.b;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r3=S.r3;u32 r4=S.r4;u32 m0=S.m0;u32 m1=S.m1;u32 m4=S.m4;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc2782=0;
{r0=(2699)&0xffffff;}
goto La87;
La87:;{r3=(11672)&0xffffff;}
goto L2751;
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
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r3=r3;S.r4=r4;S.m0=m0;S.m1=m1;S.m4=m4;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r3=S.r3;r4=S.r4;m0=S.m0;m1=S.m1;m4=S.m4;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_a85(State& S){
i64 a=S.a;i64 b=S.b;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r3=S.r3;u32 r4=S.r4;u32 m0=S.m0;u32 m1=S.m1;u32 m4=S.m4;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc2782=0;
{r0=(2707)&0xffffff;}
{r3=(11672)&0xffffff;}
goto L2751;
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
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.b=b;S.x1=x1;S.r1=r1;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL b=S.b;x1=S.x1;r1=S.r1;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_a8b(State& S){
i64 b=S.b;int x1=S.x1;u32 r1=S.r1;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{SPILL;f_278b(S);FILL;}
{r1=(12035)&0xffffff;}
{x1=16;}
goto L26dd;
L26dd:;{int t1=sx(r1);b=0;fz=fe=0;fv=0;X[0x1a]=t1;}
{int v=X[0x6];fc=v>>12&1;X[0x6]=sx(v|0x1000);}
{int t1=lim(b);X[0x35]=t1;}
{int t1=x1;X[0x1b]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.r0=r0;S.r1=r1;S.r3=r3;S.m0=m0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;r0=S.r0;r1=S.r1;r3=S.r3;m0=S.m0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_a93(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;u32 r0=S.r0;u32 r1=S.r1;u32 r3=S.r3;u32 m0=S.m0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lca99=0;
{SPILL;f_278b(S);FILL;}
{r3=(11672)&0xffffff;}
{int t1=sx(r3);a=0;fz=fe=0;fv=0;r0=(t1)&0xffffff;}
{x0=0;}
lca99=383;if(!lca99)goto La9c;
La9b:;{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t2;} Ea99:if(--lca99>0)goto La9b;
La9c:;{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{set1(a,(int)(a>>32)&(127));fz=sx(a>>32);fv=0;}
{int t1=sx(a>>32);X[tox(r0)]=t1;}
{x1=384;}
{int t1=sx(r3);r1=(t1)&0xffffff;}
goto L26dd;
L26dd:;{int t1=sx(r1);b=0;fz=fe=0;fv=0;X[0x1a]=t1;}
{int v=X[0x6];fc=v>>12&1;X[0x6]=sx(v|0x1000);}
{int t1=lim(b);X[0x35]=t1;}
{int t1=x1;X[0x1b]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.r0=r0;S.r1=r1;S.r3=r3;S.m0=m0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;r0=S.r0;r1=S.r1;r3=S.r3;m0=S.m0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_a97(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;u32 r0=S.r0;u32 r1=S.r1;u32 r3=S.r3;u32 m0=S.m0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lca99=0;
{int t1=sx(r3);a=0;fz=fe=0;fv=0;r0=(t1)&0xffffff;}
{x0=0;}
lca99=383;if(!lca99)goto La9c;
La9b:;{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t2;} Ea99:if(--lca99>0)goto La9b;
La9c:;{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{set1(a,(int)(a>>32)&(127));fz=sx(a>>32);fv=0;}
{int t1=sx(a>>32);X[tox(r0)]=t1;}
{x1=384;}
{int t1=sx(r3);r1=(t1)&0xffffff;}
goto L26dd;
L26dd:;{int t1=sx(r1);b=0;fz=fe=0;fv=0;X[0x1a]=t1;}
{int v=X[0x6];fc=v>>12&1;X[0x6]=sx(v|0x1000);}
{int t1=lim(b);X[0x35]=t1;}
{int t1=x1;X[0x1b]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_ae6(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{bool c=(X[0x6]>>12&1);if(c)goto Laf1;}
;
for(int q=2;q>0;q--){}
;
Laf1:;SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.n0=n0;S.n2=n2;S.n4=n4;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;n0=S.n0;n2=S.n2;n4=S.n4;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_b78(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 n0=S.n0;u32 n2=S.n2;u32 n4=S.n4;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lcb80=0;int lca6b=0;
goto Lb78;
L494:;{a=0;fz=fe=0;fv=0;r1=(1746)&0xffffff;}
{n4=(10)&0xffffff;}
{int t1=lim(a);X[0x6eb]=t1;}
{int t1=sx(b>>32);y0=t1;}
goto L4a0;
L49b:;{u32 t1=r4;{u32&r=t1;r=(r+n4)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{int t1=sx(r1);{u64 q=((i64)y0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;X[0x10]=t1;}
if(fz!=0)goto L4a0;
{SPILL;f_47c(S);FILL;}
{r1=(r1-1)&0xffffff;}
L4a0:;{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;b=0;fz=fe=0;fv=0;x1=t2;}
{int t1=x1;{u64 q=((i64)x1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r4=(t1)&0xffffff;}
if(fz!=0)goto L49b;
SPILL;return;
La67:;{int t1=sx(r3);a=0;fz=fe=0;fv=0;r4=(t1)&0xffffff;}
{n4=(406)&0xffffff;}
{r4=(r4+n4)&0xffffff;}
lca6b=8;if(!lca6b)goto La6f;
La6d:;{int t1=lim(a);u32 t2=r4;r4=(r4+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=lim(a);u32 t2=r4;r4=(r4+1)&0xffffff;X[tox(t2)]=t1;} Ea6b:if(--lca6b>0)goto La6d;
La6f:;{SPILL;f_1acd(S);FILL;}
goto L494;
Lb78:;{{u64 q=((i64)192<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{fv=__builtin_add_overflow(b,((i64)x0*214<<9),&b);fz=fe=b;}
{int t1=sx(a>>32);X[0x76c]=t1;}
{int t1=sx(b>>8);r2=(t1)&0xffffff;}
{int t1=sx(b>>8);n2=(t1)&0xffffff;}
lcb80=383;if(!lcb80)goto Lb85;
Lb82:;{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;b=(i64)(t2)<<32;}
{{u32 s=(b>>32)&0xffffff;int n=16;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;}
{int t1=sx(b>>32);u32 t2=r2;r2=(r2+1)&0xffffff;X[tox(t2)]=t1;} Eb80:if(--lcb80>0)goto Lb82;
Lb85:;{b=(i64)(1048576)<<32;}
{{u32 s=(b>>32)&0xffffff;int n=(x0&63);fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{int t1=X[0x6];x1=t1;}
{set1(b,(int)(b>>32)|(x1));fz=sx(b>>32);fv=0;}
{int t1=sx(b>>32);b=((i64)x0<<32);X[0x6]=t1;}
{int t1=x0;n0=(t1)&0xffffff;}
{int t1=sx(n2);r0=(t1)&0xffffff;}
{SPILL;f_2718(S);FILL;}
{int t1=sx(n0);b=(i64)(t1)<<32;}
{int t1=sx(n2);r3=(t1)&0xffffff;}
goto La67;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.n3=n3;S.n5=n5;S.m0=m0;S.m1=m1;S.m3=m3;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;n3=S.n3;n5=S.n5;m0=S.m0;m1=S.m1;m3=S.m3;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_bb0(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 n3=S.n3;u32 n5=S.n5;u32 m0=S.m0;u32 m1=S.m1;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lcc70=0;
{x1=2995;}
goto Lbdd;
Lbdd:;{x0=3044;}
{int t1=x1;X[0x23]=t1;}
{int t1=x0;X[0x22]=t1;}
goto Lc53;
Lc2c:;{x0=-196608;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)!=fv)goto Lc53;
{int t1=X[0x750];a=0;fz=fe=0;fv=0;x1=t1;}
{bool c=(x1>>0&1);if(c)goto Lc53;}
{int v=X[0x7];fc=v>>19&1;X[0x7]=sx(v|0x80000);}
goto Lc53;
Lc35:;{int t1=X[0x750];a=(i64)(t1)<<32;}
{int t1=X[0x20];x0=t1;}
{bool c=(sx(a>>32)>>0&1);if(c)goto Lc53;}
{int t1=X[0x1f];b=0;fz=fe=0;fv=0;a=(i64)(t1)<<32;}
{int t1=X[0x1d];y0=t1;}
{int t1=sx(a>>32);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;X[0x20]=t1;}
{{u32 s=(a>>32)&0xffffff;int n=1;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;x1=262144;}
{int v=X[0x1c];fc=v>>23&1;X[0x1c]=sx(v|0x800000);}
{int t1=sx(a>>32);a=(i64)(t1)<<32;}
{int t1=y0;{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;b=(i64)(t1)<<32;}
if((fz!=0&&(fz<0)==fv))goto Lc45;
{fv=b==INT64_MIN;b=(i64)(0-(u64)b);fz=fe=b;}
{int t1=lim(b);X[0x1e]=t1;}
goto Lc53;
Lc45:;{x1=524288;}
{int t1=sx(a>>32);fv=__builtin_sub_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;x0=t1;}
{fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;b=rnd(b,0);fz=fe=b;x0=-2097152;}
{int v=X[0x7];fc=v>>23&1;X[0x7]=sx(v|0x800000);}
{int t1=x0;a=0;fz=fe=0;fv=0;X[0x1e]=t1;}
{bool c=(X[0x7]>>19&1);if(c)goto Lc4f;}
{int t1=lim(b);b=0;fz=fe=0;fv=0;X[0x1d]=t1;}
goto L20de;
Lc4f:;{int v=X[0x7];fc=v>>19&1;X[0x7]=sx(v&~0x80000);}
{int t1=lim(a);Y[0x1ce6]=t1;}
SPILL;return;
Lc53:;{bool c=(X[0x6]>>4&1);if(c)goto Lc65;}
{int t1=X[0x3c];r1=(t1)&0xffffff;}
{int t1=X[0x3c];x0=t1;}
{int t1=X[0x3b];b=(i64)(t1)<<32;}
{x1=1912;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=t2;}
if(fz!=0)goto Lc85;
SPILL;return;
Lc65:;{int t1=X[0x33];r1=(t1)&0xffffff;}
{int t1=X[0x33];x0=t1;}
{int t1=X[0x32];b=(i64)(t1)<<32;}
{x1=1912;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=t2;}
if(fz!=0)goto Lc75;
{r4=(5366)&0xffffff;}
{r0=(34)&0xffffff;}
{int v=X[0x6];fc=v>>4&1;X[0x6]=sx(v&~0x10);}
lcc70=5;if(!lcc70)goto Lc74;
Lc72:;{int t1=X[atx(r0)];int t2=Y[aty(r4)];a=(i64)(t1)<<32;b=(i64)(t2)<<32;}
{int t1=lim(b);u32 t2=r0;int t3=lim(a);u32 t4=r4;r0=(r0+1)&0xffffff;r4=(r4+1)&0xffffff;X[tox(t2)]=t1;Y[toy(t4)]=t3;} Ec70:if(--lcc70>0)goto Lc72;
Lc74:;SPILL;return;
Lc75:;{bool c=(X[0x6]>>12&1)==0;if(c)goto Lc7a;}
{a=(i64)(-589824)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0)goto Lc74;
Lc7a:;{int v=sx(r1);fc=v>>7&1;r1=(sx(v&~0x80))&0xffffff;}
{int t1=X[0x22];a=((i64)x1<<32);r0=(t1)&0xffffff;}
{fv=__builtin_add_overflow(a,((i64)x0*8<<9),&a);fz=fe=a;}
{int t1=X[0x23];r2=(t1)&0xffffff;}
{int t1=sx(r1);X[0x33]=t1;}
goto Lc8a;
Lc85:;{int v=sx(r1);fc=v>>6&1;r1=(sx(v&~0x40))&0xffffff;}
{int t1=X[0x22];a=((i64)x1<<32);r0=(t1)&0xffffff;}
{fv=__builtin_add_overflow(a,((i64)x0*8<<9),&a);fz=fe=a;}
{int t1=X[0x23];r2=(t1)&0xffffff;}
{int t1=sx(r1);X[0x3c]=t1;}
Lc8a:;{int t1=sx(a>>32);{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;r1=(t1)&0xffffff;}
if((fz<0)==fv){SPILL;S.call(r0,0);return;}
{a=((i64)x0<<32);x1=-524288;}
{int t1=X[atx(r1)];{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;r1=(t1)&0xffffff;}
if(fz==0)goto Lc35;
if((fz!=0&&(fz<0)==fv))goto Lc2c;
{int t1=x0;X[0x24]=t1;}
SPILL;S.call(r1,0);return;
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
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r2=r2;S.r4=r4;S.r5=r5;S.n5=n5;S.m2=m2;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r2=S.r2;r4=S.r4;r5=S.r5;n5=S.n5;m2=S.m2;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_bb3(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 n5=S.n5;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{r4=(1746)&0xffffff;}
{int t1=X[0x26];x1=t1;}
{int t1=X[0x25];y1=t1;}
{int t1=sx(r0);x0=t1;}
{n5=(9)&0xffffff;}
goto Lbc7;
Lbba:;{u32 t1=r5;{u32&r=t1;r=(r+0x8)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{u32 t1=r5;{u32&r=t1;r=(r+n5)&0xffffff;}int t2=X[atx(t1)];{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;a=(i64)(t2)<<32;}
if(fz==0){{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0)goto Lbc7;
{u32 t1=r5;{u32&r=t1;r=(r+0x12)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)171<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{int t1=sx(a>>32);{u64 q=a;fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;r2=(t1)&0xffffff;}
if(fz==0)goto Lbc6;
{u32 t1=r5;{u32&r=t1;r=(r+0x11)&0xffffff;}int t2=X[atx(t1)];y0=t2;}
{int t1=sx(b>>32);u32 t2=r5;{u32&r=t2;r=(r+0x12)&0xffffff;}X[tox(t2)]=t1;}
{int t1=y0;X[tox(r2)]=t1;}
Lbc6:;{int t1=x1;u32 t2=r5;{u32&r=t2;r=(r+0x11)&0xffffff;}X[tox(t2)]=t1;}
Lbc7:;{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+1)&0xffffff;b=(i64)(t2)<<32;}
{int t1=sx(b>>32);fz=fe=b;fv=0;r5=(t1)&0xffffff;}
if(fz!=0)goto Lbba;
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r2=r2;S.r4=r4;S.r5=r5;S.n5=n5;S.m2=m2;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r2=S.r2;r4=S.r4;r5=S.r5;n5=S.n5;m2=S.m2;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_bb8(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 n5=S.n5;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{n5=(9)&0xffffff;}
goto Lbc7;
Lbba:;{u32 t1=r5;{u32&r=t1;r=(r+0x8)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{u32 t1=r5;{u32&r=t1;r=(r+n5)&0xffffff;}int t2=X[atx(t1)];{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;a=(i64)(t2)<<32;}
if(fz==0){{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0)goto Lbc7;
{u32 t1=r5;{u32&r=t1;r=(r+0x12)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)171<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{int t1=sx(a>>32);{u64 q=a;fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;r2=(t1)&0xffffff;}
if(fz==0)goto Lbc6;
{u32 t1=r5;{u32&r=t1;r=(r+0x11)&0xffffff;}int t2=X[atx(t1)];y0=t2;}
{int t1=sx(b>>32);u32 t2=r5;{u32&r=t2;r=(r+0x12)&0xffffff;}X[tox(t2)]=t1;}
{int t1=y0;X[tox(r2)]=t1;}
Lbc6:;{int t1=x1;u32 t2=r5;{u32&r=t2;r=(r+0x11)&0xffffff;}X[tox(t2)]=t1;}
Lbc7:;{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+1)&0xffffff;b=(i64)(t2)<<32;}
{int t1=sx(b>>32);fz=fe=b;fv=0;r5=(t1)&0xffffff;}
if(fz!=0)goto Lbba;
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.n3=n3;S.n5=n5;S.m0=m0;S.m1=m1;S.m3=m3;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;n3=S.n3;n5=S.n5;m0=S.m0;m1=S.m1;m3=S.m3;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_bce(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 n3=S.n3;u32 n5=S.n5;u32 m0=S.m0;u32 m1=S.m1;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lcc70=0;
{x0=3042;}
{x1=3268;}
goto Lbdf;
Lbdf:;{int t1=x1;X[0x23]=t1;}
{int t1=x0;X[0x22]=t1;}
goto Lc53;
Lc2c:;{x0=-196608;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)!=fv)goto Lc53;
{int t1=X[0x750];a=0;fz=fe=0;fv=0;x1=t1;}
{bool c=(x1>>0&1);if(c)goto Lc53;}
{int v=X[0x7];fc=v>>19&1;X[0x7]=sx(v|0x80000);}
goto Lc53;
Lc35:;{int t1=X[0x750];a=(i64)(t1)<<32;}
{int t1=X[0x20];x0=t1;}
{bool c=(sx(a>>32)>>0&1);if(c)goto Lc53;}
{int t1=X[0x1f];b=0;fz=fe=0;fv=0;a=(i64)(t1)<<32;}
{int t1=X[0x1d];y0=t1;}
{int t1=sx(a>>32);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;X[0x20]=t1;}
{{u32 s=(a>>32)&0xffffff;int n=1;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;x1=262144;}
{int v=X[0x1c];fc=v>>23&1;X[0x1c]=sx(v|0x800000);}
{int t1=sx(a>>32);a=(i64)(t1)<<32;}
{int t1=y0;{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;b=(i64)(t1)<<32;}
if((fz!=0&&(fz<0)==fv))goto Lc45;
{fv=b==INT64_MIN;b=(i64)(0-(u64)b);fz=fe=b;}
{int t1=lim(b);X[0x1e]=t1;}
goto Lc53;
Lc45:;{x1=524288;}
{int t1=sx(a>>32);fv=__builtin_sub_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;x0=t1;}
{fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;b=rnd(b,0);fz=fe=b;x0=-2097152;}
{int v=X[0x7];fc=v>>23&1;X[0x7]=sx(v|0x800000);}
{int t1=x0;a=0;fz=fe=0;fv=0;X[0x1e]=t1;}
{bool c=(X[0x7]>>19&1);if(c)goto Lc4f;}
{int t1=lim(b);b=0;fz=fe=0;fv=0;X[0x1d]=t1;}
goto L20de;
Lc4f:;{int v=X[0x7];fc=v>>19&1;X[0x7]=sx(v&~0x80000);}
{int t1=lim(a);Y[0x1ce6]=t1;}
SPILL;return;
Lc53:;{bool c=(X[0x6]>>4&1);if(c)goto Lc65;}
{int t1=X[0x3c];r1=(t1)&0xffffff;}
{int t1=X[0x3c];x0=t1;}
{int t1=X[0x3b];b=(i64)(t1)<<32;}
{x1=1912;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=t2;}
if(fz!=0)goto Lc85;
SPILL;return;
Lc65:;{int t1=X[0x33];r1=(t1)&0xffffff;}
{int t1=X[0x33];x0=t1;}
{int t1=X[0x32];b=(i64)(t1)<<32;}
{x1=1912;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=t2;}
if(fz!=0)goto Lc75;
{r4=(5366)&0xffffff;}
{r0=(34)&0xffffff;}
{int v=X[0x6];fc=v>>4&1;X[0x6]=sx(v&~0x10);}
lcc70=5;if(!lcc70)goto Lc74;
Lc72:;{int t1=X[atx(r0)];int t2=Y[aty(r4)];a=(i64)(t1)<<32;b=(i64)(t2)<<32;}
{int t1=lim(b);u32 t2=r0;int t3=lim(a);u32 t4=r4;r0=(r0+1)&0xffffff;r4=(r4+1)&0xffffff;X[tox(t2)]=t1;Y[toy(t4)]=t3;} Ec70:if(--lcc70>0)goto Lc72;
Lc74:;SPILL;return;
Lc75:;{bool c=(X[0x6]>>12&1)==0;if(c)goto Lc7a;}
{a=(i64)(-589824)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0)goto Lc74;
Lc7a:;{int v=sx(r1);fc=v>>7&1;r1=(sx(v&~0x80))&0xffffff;}
{int t1=X[0x22];a=((i64)x1<<32);r0=(t1)&0xffffff;}
{fv=__builtin_add_overflow(a,((i64)x0*8<<9),&a);fz=fe=a;}
{int t1=X[0x23];r2=(t1)&0xffffff;}
{int t1=sx(r1);X[0x33]=t1;}
goto Lc8a;
Lc85:;{int v=sx(r1);fc=v>>6&1;r1=(sx(v&~0x40))&0xffffff;}
{int t1=X[0x22];a=((i64)x1<<32);r0=(t1)&0xffffff;}
{fv=__builtin_add_overflow(a,((i64)x0*8<<9),&a);fz=fe=a;}
{int t1=X[0x23];r2=(t1)&0xffffff;}
{int t1=sx(r1);X[0x3c]=t1;}
Lc8a:;{int t1=sx(a>>32);{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;r1=(t1)&0xffffff;}
if((fz<0)==fv){SPILL;S.call(r0,0);return;}
{a=((i64)x0<<32);x1=-524288;}
{int t1=X[atx(r1)];{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;r1=(t1)&0xffffff;}
if(fz==0)goto Lc35;
if((fz!=0&&(fz<0)==fv))goto Lc2c;
{int t1=x0;X[0x24]=t1;}
SPILL;S.call(r1,0);return;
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
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.n3=n3;S.n5=n5;S.m0=m0;S.m1=m1;S.m3=m3;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;n3=S.n3;n5=S.n5;m0=S.m0;m1=S.m1;m3=S.m3;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_bd3(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 n3=S.n3;u32 n5=S.n5;u32 m0=S.m0;u32 m1=S.m1;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lcc70=0;
{x0=3042;}
{x1=3218;}
goto Lbdf;
Lbdf:;{int t1=x1;X[0x23]=t1;}
{int t1=x0;X[0x22]=t1;}
goto Lc53;
Lc2c:;{x0=-196608;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)!=fv)goto Lc53;
{int t1=X[0x750];a=0;fz=fe=0;fv=0;x1=t1;}
{bool c=(x1>>0&1);if(c)goto Lc53;}
{int v=X[0x7];fc=v>>19&1;X[0x7]=sx(v|0x80000);}
goto Lc53;
Lc35:;{int t1=X[0x750];a=(i64)(t1)<<32;}
{int t1=X[0x20];x0=t1;}
{bool c=(sx(a>>32)>>0&1);if(c)goto Lc53;}
{int t1=X[0x1f];b=0;fz=fe=0;fv=0;a=(i64)(t1)<<32;}
{int t1=X[0x1d];y0=t1;}
{int t1=sx(a>>32);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;X[0x20]=t1;}
{{u32 s=(a>>32)&0xffffff;int n=1;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;x1=262144;}
{int v=X[0x1c];fc=v>>23&1;X[0x1c]=sx(v|0x800000);}
{int t1=sx(a>>32);a=(i64)(t1)<<32;}
{int t1=y0;{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;b=(i64)(t1)<<32;}
if((fz!=0&&(fz<0)==fv))goto Lc45;
{fv=b==INT64_MIN;b=(i64)(0-(u64)b);fz=fe=b;}
{int t1=lim(b);X[0x1e]=t1;}
goto Lc53;
Lc45:;{x1=524288;}
{int t1=sx(a>>32);fv=__builtin_sub_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;x0=t1;}
{fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;b=rnd(b,0);fz=fe=b;x0=-2097152;}
{int v=X[0x7];fc=v>>23&1;X[0x7]=sx(v|0x800000);}
{int t1=x0;a=0;fz=fe=0;fv=0;X[0x1e]=t1;}
{bool c=(X[0x7]>>19&1);if(c)goto Lc4f;}
{int t1=lim(b);b=0;fz=fe=0;fv=0;X[0x1d]=t1;}
goto L20de;
Lc4f:;{int v=X[0x7];fc=v>>19&1;X[0x7]=sx(v&~0x80000);}
{int t1=lim(a);Y[0x1ce6]=t1;}
SPILL;return;
Lc53:;{bool c=(X[0x6]>>4&1);if(c)goto Lc65;}
{int t1=X[0x3c];r1=(t1)&0xffffff;}
{int t1=X[0x3c];x0=t1;}
{int t1=X[0x3b];b=(i64)(t1)<<32;}
{x1=1912;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=t2;}
if(fz!=0)goto Lc85;
SPILL;return;
Lc65:;{int t1=X[0x33];r1=(t1)&0xffffff;}
{int t1=X[0x33];x0=t1;}
{int t1=X[0x32];b=(i64)(t1)<<32;}
{x1=1912;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=t2;}
if(fz!=0)goto Lc75;
{r4=(5366)&0xffffff;}
{r0=(34)&0xffffff;}
{int v=X[0x6];fc=v>>4&1;X[0x6]=sx(v&~0x10);}
lcc70=5;if(!lcc70)goto Lc74;
Lc72:;{int t1=X[atx(r0)];int t2=Y[aty(r4)];a=(i64)(t1)<<32;b=(i64)(t2)<<32;}
{int t1=lim(b);u32 t2=r0;int t3=lim(a);u32 t4=r4;r0=(r0+1)&0xffffff;r4=(r4+1)&0xffffff;X[tox(t2)]=t1;Y[toy(t4)]=t3;} Ec70:if(--lcc70>0)goto Lc72;
Lc74:;SPILL;return;
Lc75:;{bool c=(X[0x6]>>12&1)==0;if(c)goto Lc7a;}
{a=(i64)(-589824)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0)goto Lc74;
Lc7a:;{int v=sx(r1);fc=v>>7&1;r1=(sx(v&~0x80))&0xffffff;}
{int t1=X[0x22];a=((i64)x1<<32);r0=(t1)&0xffffff;}
{fv=__builtin_add_overflow(a,((i64)x0*8<<9),&a);fz=fe=a;}
{int t1=X[0x23];r2=(t1)&0xffffff;}
{int t1=sx(r1);X[0x33]=t1;}
goto Lc8a;
Lc85:;{int v=sx(r1);fc=v>>6&1;r1=(sx(v&~0x40))&0xffffff;}
{int t1=X[0x22];a=((i64)x1<<32);r0=(t1)&0xffffff;}
{fv=__builtin_add_overflow(a,((i64)x0*8<<9),&a);fz=fe=a;}
{int t1=X[0x23];r2=(t1)&0xffffff;}
{int t1=sx(r1);X[0x3c]=t1;}
Lc8a:;{int t1=sx(a>>32);{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;r1=(t1)&0xffffff;}
if((fz<0)==fv){SPILL;S.call(r0,0);return;}
{a=((i64)x0<<32);x1=-524288;}
{int t1=X[atx(r1)];{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;r1=(t1)&0xffffff;}
if(fz==0)goto Lc35;
if((fz!=0&&(fz<0)==fv))goto Lc2c;
{int t1=x0;X[0x24]=t1;}
SPILL;S.call(r1,0);return;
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
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.n3=n3;S.n5=n5;S.m0=m0;S.m1=m1;S.m3=m3;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;n3=S.n3;n5=S.n5;m0=S.m0;m1=S.m1;m3=S.m3;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_bd8(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 n3=S.n3;u32 n5=S.n5;u32 m0=S.m0;u32 m1=S.m1;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lcc70=0;
{x1=3278;}
goto Lbdd;
Lbdd:;{x0=3044;}
{int t1=x1;X[0x23]=t1;}
{int t1=x0;X[0x22]=t1;}
goto Lc53;
Lc2c:;{x0=-196608;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)!=fv)goto Lc53;
{int t1=X[0x750];a=0;fz=fe=0;fv=0;x1=t1;}
{bool c=(x1>>0&1);if(c)goto Lc53;}
{int v=X[0x7];fc=v>>19&1;X[0x7]=sx(v|0x80000);}
goto Lc53;
Lc35:;{int t1=X[0x750];a=(i64)(t1)<<32;}
{int t1=X[0x20];x0=t1;}
{bool c=(sx(a>>32)>>0&1);if(c)goto Lc53;}
{int t1=X[0x1f];b=0;fz=fe=0;fv=0;a=(i64)(t1)<<32;}
{int t1=X[0x1d];y0=t1;}
{int t1=sx(a>>32);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;X[0x20]=t1;}
{{u32 s=(a>>32)&0xffffff;int n=1;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;x1=262144;}
{int v=X[0x1c];fc=v>>23&1;X[0x1c]=sx(v|0x800000);}
{int t1=sx(a>>32);a=(i64)(t1)<<32;}
{int t1=y0;{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;b=(i64)(t1)<<32;}
if((fz!=0&&(fz<0)==fv))goto Lc45;
{fv=b==INT64_MIN;b=(i64)(0-(u64)b);fz=fe=b;}
{int t1=lim(b);X[0x1e]=t1;}
goto Lc53;
Lc45:;{x1=524288;}
{int t1=sx(a>>32);fv=__builtin_sub_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;x0=t1;}
{fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;b=rnd(b,0);fz=fe=b;x0=-2097152;}
{int v=X[0x7];fc=v>>23&1;X[0x7]=sx(v|0x800000);}
{int t1=x0;a=0;fz=fe=0;fv=0;X[0x1e]=t1;}
{bool c=(X[0x7]>>19&1);if(c)goto Lc4f;}
{int t1=lim(b);b=0;fz=fe=0;fv=0;X[0x1d]=t1;}
goto L20de;
Lc4f:;{int v=X[0x7];fc=v>>19&1;X[0x7]=sx(v&~0x80000);}
{int t1=lim(a);Y[0x1ce6]=t1;}
SPILL;return;
Lc53:;{bool c=(X[0x6]>>4&1);if(c)goto Lc65;}
{int t1=X[0x3c];r1=(t1)&0xffffff;}
{int t1=X[0x3c];x0=t1;}
{int t1=X[0x3b];b=(i64)(t1)<<32;}
{x1=1912;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=t2;}
if(fz!=0)goto Lc85;
SPILL;return;
Lc65:;{int t1=X[0x33];r1=(t1)&0xffffff;}
{int t1=X[0x33];x0=t1;}
{int t1=X[0x32];b=(i64)(t1)<<32;}
{x1=1912;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=t2;}
if(fz!=0)goto Lc75;
{r4=(5366)&0xffffff;}
{r0=(34)&0xffffff;}
{int v=X[0x6];fc=v>>4&1;X[0x6]=sx(v&~0x10);}
lcc70=5;if(!lcc70)goto Lc74;
Lc72:;{int t1=X[atx(r0)];int t2=Y[aty(r4)];a=(i64)(t1)<<32;b=(i64)(t2)<<32;}
{int t1=lim(b);u32 t2=r0;int t3=lim(a);u32 t4=r4;r0=(r0+1)&0xffffff;r4=(r4+1)&0xffffff;X[tox(t2)]=t1;Y[toy(t4)]=t3;} Ec70:if(--lcc70>0)goto Lc72;
Lc74:;SPILL;return;
Lc75:;{bool c=(X[0x6]>>12&1)==0;if(c)goto Lc7a;}
{a=(i64)(-589824)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0)goto Lc74;
Lc7a:;{int v=sx(r1);fc=v>>7&1;r1=(sx(v&~0x80))&0xffffff;}
{int t1=X[0x22];a=((i64)x1<<32);r0=(t1)&0xffffff;}
{fv=__builtin_add_overflow(a,((i64)x0*8<<9),&a);fz=fe=a;}
{int t1=X[0x23];r2=(t1)&0xffffff;}
{int t1=sx(r1);X[0x33]=t1;}
goto Lc8a;
Lc85:;{int v=sx(r1);fc=v>>6&1;r1=(sx(v&~0x40))&0xffffff;}
{int t1=X[0x22];a=((i64)x1<<32);r0=(t1)&0xffffff;}
{fv=__builtin_add_overflow(a,((i64)x0*8<<9),&a);fz=fe=a;}
{int t1=X[0x23];r2=(t1)&0xffffff;}
{int t1=sx(r1);X[0x3c]=t1;}
Lc8a:;{int t1=sx(a>>32);{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;r1=(t1)&0xffffff;}
if((fz<0)==fv){SPILL;S.call(r0,0);return;}
{a=((i64)x0<<32);x1=-524288;}
{int t1=X[atx(r1)];{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;r1=(t1)&0xffffff;}
if(fz==0)goto Lc35;
if((fz!=0&&(fz<0)==fv))goto Lc2c;
{int t1=x0;X[0x24]=t1;}
SPILL;S.call(r1,0);return;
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
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.n3=n3;S.n5=n5;S.m0=m0;S.m1=m1;S.m3=m3;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;n3=S.n3;n5=S.n5;m0=S.m0;m1=S.m1;m3=S.m3;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_bdb(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 n3=S.n3;u32 n5=S.n5;u32 m0=S.m0;u32 m1=S.m1;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lcc70=0;
{x1=3424;}
{x0=3044;}
{int t1=x1;X[0x23]=t1;}
{int t1=x0;X[0x22]=t1;}
goto Lc53;
Lc2c:;{x0=-196608;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)!=fv)goto Lc53;
{int t1=X[0x750];a=0;fz=fe=0;fv=0;x1=t1;}
{bool c=(x1>>0&1);if(c)goto Lc53;}
{int v=X[0x7];fc=v>>19&1;X[0x7]=sx(v|0x80000);}
goto Lc53;
Lc35:;{int t1=X[0x750];a=(i64)(t1)<<32;}
{int t1=X[0x20];x0=t1;}
{bool c=(sx(a>>32)>>0&1);if(c)goto Lc53;}
{int t1=X[0x1f];b=0;fz=fe=0;fv=0;a=(i64)(t1)<<32;}
{int t1=X[0x1d];y0=t1;}
{int t1=sx(a>>32);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;X[0x20]=t1;}
{{u32 s=(a>>32)&0xffffff;int n=1;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;x1=262144;}
{int v=X[0x1c];fc=v>>23&1;X[0x1c]=sx(v|0x800000);}
{int t1=sx(a>>32);a=(i64)(t1)<<32;}
{int t1=y0;{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;b=(i64)(t1)<<32;}
if((fz!=0&&(fz<0)==fv))goto Lc45;
{fv=b==INT64_MIN;b=(i64)(0-(u64)b);fz=fe=b;}
{int t1=lim(b);X[0x1e]=t1;}
goto Lc53;
Lc45:;{x1=524288;}
{int t1=sx(a>>32);fv=__builtin_sub_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;x0=t1;}
{fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;b=rnd(b,0);fz=fe=b;x0=-2097152;}
{int v=X[0x7];fc=v>>23&1;X[0x7]=sx(v|0x800000);}
{int t1=x0;a=0;fz=fe=0;fv=0;X[0x1e]=t1;}
{bool c=(X[0x7]>>19&1);if(c)goto Lc4f;}
{int t1=lim(b);b=0;fz=fe=0;fv=0;X[0x1d]=t1;}
goto L20de;
Lc4f:;{int v=X[0x7];fc=v>>19&1;X[0x7]=sx(v&~0x80000);}
{int t1=lim(a);Y[0x1ce6]=t1;}
SPILL;return;
Lc53:;{bool c=(X[0x6]>>4&1);if(c)goto Lc65;}
{int t1=X[0x3c];r1=(t1)&0xffffff;}
{int t1=X[0x3c];x0=t1;}
{int t1=X[0x3b];b=(i64)(t1)<<32;}
{x1=1912;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=t2;}
if(fz!=0)goto Lc85;
SPILL;return;
Lc65:;{int t1=X[0x33];r1=(t1)&0xffffff;}
{int t1=X[0x33];x0=t1;}
{int t1=X[0x32];b=(i64)(t1)<<32;}
{x1=1912;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=t2;}
if(fz!=0)goto Lc75;
{r4=(5366)&0xffffff;}
{r0=(34)&0xffffff;}
{int v=X[0x6];fc=v>>4&1;X[0x6]=sx(v&~0x10);}
lcc70=5;if(!lcc70)goto Lc74;
Lc72:;{int t1=X[atx(r0)];int t2=Y[aty(r4)];a=(i64)(t1)<<32;b=(i64)(t2)<<32;}
{int t1=lim(b);u32 t2=r0;int t3=lim(a);u32 t4=r4;r0=(r0+1)&0xffffff;r4=(r4+1)&0xffffff;X[tox(t2)]=t1;Y[toy(t4)]=t3;} Ec70:if(--lcc70>0)goto Lc72;
Lc74:;SPILL;return;
Lc75:;{bool c=(X[0x6]>>12&1)==0;if(c)goto Lc7a;}
{a=(i64)(-589824)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0)goto Lc74;
Lc7a:;{int v=sx(r1);fc=v>>7&1;r1=(sx(v&~0x80))&0xffffff;}
{int t1=X[0x22];a=((i64)x1<<32);r0=(t1)&0xffffff;}
{fv=__builtin_add_overflow(a,((i64)x0*8<<9),&a);fz=fe=a;}
{int t1=X[0x23];r2=(t1)&0xffffff;}
{int t1=sx(r1);X[0x33]=t1;}
goto Lc8a;
Lc85:;{int v=sx(r1);fc=v>>6&1;r1=(sx(v&~0x40))&0xffffff;}
{int t1=X[0x22];a=((i64)x1<<32);r0=(t1)&0xffffff;}
{fv=__builtin_add_overflow(a,((i64)x0*8<<9),&a);fz=fe=a;}
{int t1=X[0x23];r2=(t1)&0xffffff;}
{int t1=sx(r1);X[0x3c]=t1;}
Lc8a:;{int t1=sx(a>>32);{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;r1=(t1)&0xffffff;}
if((fz<0)==fv){SPILL;S.call(r0,0);return;}
{a=((i64)x0<<32);x1=-524288;}
{int t1=X[atx(r1)];{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;r1=(t1)&0xffffff;}
if(fz==0)goto Lc35;
if((fz!=0&&(fz<0)==fv))goto Lc2c;
{int t1=x0;X[0x24]=t1;}
SPILL;S.call(r1,0);return;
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
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.n3=n3;S.n5=n5;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;n3=S.n3;n5=S.n5;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_be2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 n3=S.n3;u32 n5=S.n5;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lcc70=0;
{int t1=x0;a=0;fz=fe=0;fv=0;X[0x25]=t1;}
goto Lbed;
Lbed:;{x1=-1048576;}
{int t1=X[0x24];b=0;fz=fe=0;fv=0;a=(i64)(t1)<<32;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;set2(a,0);}
if((fz<0)==fv)goto Lc08;
{{u32 s=(a>>32)&0xffffff;int n=16;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;}
{set1(a,(int)(a>>32)&(15));fz=sx(a>>32);fv=0;}
{bool c=(X[0x6]>>18&1)==0;if(c)goto Lbf8;}
{SPILL;f_24ba(S);FILL;}
goto Lc53;
Lbf8:;{int t1=X[0x744];b=(i64)(t1)<<32;}
{{u64 q=((i64)1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
if(fz<0)goto Lbfe;
{{u64 q=b;fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0)goto Lc53;
Lbfe:;{int t1=X[0x24];b=(i64)(t1)<<32;}
{int t1=X[0x26];a=(i64)(t1)<<32;}
{int t1=sx(b>>32);set1(b,(int)(b>>32)&(x1));fz=sx(b>>32);fv=0;X[0x3]=t1;}
{r0=(2358)&0xffffff;}
{int t1=sx(b>>32);fz=fe=a;fv=0;X[0x24]=t1;}
{SPILL;S.call(r2,0);FILL;}
{int t1=X[0x3];x0=t1;}
{int t1=x0;X[0x24]=t1;}
goto Lc53;
Lc08:;{SPILL;S.call(r2,0);FILL;}
goto Lc53;
Lc2c:;{x0=-196608;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)!=fv)goto Lc53;
{int t1=X[0x750];a=0;fz=fe=0;fv=0;x1=t1;}
{bool c=(x1>>0&1);if(c)goto Lc53;}
{int v=X[0x7];fc=v>>19&1;X[0x7]=sx(v|0x80000);}
goto Lc53;
Lc35:;{int t1=X[0x750];a=(i64)(t1)<<32;}
{int t1=X[0x20];x0=t1;}
{bool c=(sx(a>>32)>>0&1);if(c)goto Lc53;}
{int t1=X[0x1f];b=0;fz=fe=0;fv=0;a=(i64)(t1)<<32;}
{int t1=X[0x1d];y0=t1;}
{int t1=sx(a>>32);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;X[0x20]=t1;}
{{u32 s=(a>>32)&0xffffff;int n=1;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;x1=262144;}
{int v=X[0x1c];fc=v>>23&1;X[0x1c]=sx(v|0x800000);}
{int t1=sx(a>>32);a=(i64)(t1)<<32;}
{int t1=y0;{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;b=(i64)(t1)<<32;}
if((fz!=0&&(fz<0)==fv))goto Lc45;
{fv=b==INT64_MIN;b=(i64)(0-(u64)b);fz=fe=b;}
{int t1=lim(b);X[0x1e]=t1;}
goto Lc53;
Lc45:;{x1=524288;}
{int t1=sx(a>>32);fv=__builtin_sub_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;x0=t1;}
{fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;b=rnd(b,0);fz=fe=b;x0=-2097152;}
{int v=X[0x7];fc=v>>23&1;X[0x7]=sx(v|0x800000);}
{int t1=x0;a=0;fz=fe=0;fv=0;X[0x1e]=t1;}
{bool c=(X[0x7]>>19&1);if(c)goto Lc4f;}
{int t1=lim(b);b=0;fz=fe=0;fv=0;X[0x1d]=t1;}
goto L20de;
Lc4f:;{int v=X[0x7];fc=v>>19&1;X[0x7]=sx(v&~0x80000);}
{int t1=lim(a);Y[0x1ce6]=t1;}
SPILL;return;
Lc53:;{bool c=(X[0x6]>>4&1);if(c)goto Lc65;}
{int t1=X[0x3c];r1=(t1)&0xffffff;}
{int t1=X[0x3c];x0=t1;}
{int t1=X[0x3b];b=(i64)(t1)<<32;}
{x1=1912;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=t2;}
if(fz!=0)goto Lc85;
SPILL;return;
Lc65:;{int t1=X[0x33];r1=(t1)&0xffffff;}
{int t1=X[0x33];x0=t1;}
{int t1=X[0x32];b=(i64)(t1)<<32;}
{x1=1912;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=t2;}
if(fz!=0)goto Lc75;
{r4=(5366)&0xffffff;}
{r0=(34)&0xffffff;}
{int v=X[0x6];fc=v>>4&1;X[0x6]=sx(v&~0x10);}
lcc70=5;if(!lcc70)goto Lc74;
Lc72:;{int t1=X[atx(r0)];int t2=Y[aty(r4)];a=(i64)(t1)<<32;b=(i64)(t2)<<32;}
{int t1=lim(b);u32 t2=r0;int t3=lim(a);u32 t4=r4;r0=(r0+1)&0xffffff;r4=(r4+1)&0xffffff;X[tox(t2)]=t1;Y[toy(t4)]=t3;} Ec70:if(--lcc70>0)goto Lc72;
Lc74:;SPILL;return;
Lc75:;{bool c=(X[0x6]>>12&1)==0;if(c)goto Lc7a;}
{a=(i64)(-589824)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0)goto Lc74;
Lc7a:;{int v=sx(r1);fc=v>>7&1;r1=(sx(v&~0x80))&0xffffff;}
{int t1=X[0x22];a=((i64)x1<<32);r0=(t1)&0xffffff;}
{fv=__builtin_add_overflow(a,((i64)x0*8<<9),&a);fz=fe=a;}
{int t1=X[0x23];r2=(t1)&0xffffff;}
{int t1=sx(r1);X[0x33]=t1;}
goto Lc8a;
Lc85:;{int v=sx(r1);fc=v>>6&1;r1=(sx(v&~0x40))&0xffffff;}
{int t1=X[0x22];a=((i64)x1<<32);r0=(t1)&0xffffff;}
{fv=__builtin_add_overflow(a,((i64)x0*8<<9),&a);fz=fe=a;}
{int t1=X[0x23];r2=(t1)&0xffffff;}
{int t1=sx(r1);X[0x3c]=t1;}
Lc8a:;{int t1=sx(a>>32);{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;r1=(t1)&0xffffff;}
if((fz<0)==fv){SPILL;S.call(r0,0);return;}
{a=((i64)x0<<32);x1=-524288;}
{int t1=X[atx(r1)];{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;r1=(t1)&0xffffff;}
if(fz==0)goto Lc35;
if((fz!=0&&(fz<0)==fv))goto Lc2c;
{int t1=x0;X[0x24]=t1;}
SPILL;S.call(r1,0);return;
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
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.n3=n3;S.n5=n5;S.m0=m0;S.m1=m1;S.m3=m3;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;n3=S.n3;n5=S.n5;m0=S.m0;m1=S.m1;m3=S.m3;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_be4(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 n3=S.n3;u32 n5=S.n5;u32 m0=S.m0;u32 m1=S.m1;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lcc70=0;
{x1=3049;}
{int t1=x0;X[0x25]=t1;}
{int t1=x1;X[0x22]=t1;}
goto Lc53;
Lc2c:;{x0=-196608;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)!=fv)goto Lc53;
{int t1=X[0x750];a=0;fz=fe=0;fv=0;x1=t1;}
{bool c=(x1>>0&1);if(c)goto Lc53;}
{int v=X[0x7];fc=v>>19&1;X[0x7]=sx(v|0x80000);}
goto Lc53;
Lc35:;{int t1=X[0x750];a=(i64)(t1)<<32;}
{int t1=X[0x20];x0=t1;}
{bool c=(sx(a>>32)>>0&1);if(c)goto Lc53;}
{int t1=X[0x1f];b=0;fz=fe=0;fv=0;a=(i64)(t1)<<32;}
{int t1=X[0x1d];y0=t1;}
{int t1=sx(a>>32);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;X[0x20]=t1;}
{{u32 s=(a>>32)&0xffffff;int n=1;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;x1=262144;}
{int v=X[0x1c];fc=v>>23&1;X[0x1c]=sx(v|0x800000);}
{int t1=sx(a>>32);a=(i64)(t1)<<32;}
{int t1=y0;{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;b=(i64)(t1)<<32;}
if((fz!=0&&(fz<0)==fv))goto Lc45;
{fv=b==INT64_MIN;b=(i64)(0-(u64)b);fz=fe=b;}
{int t1=lim(b);X[0x1e]=t1;}
goto Lc53;
Lc45:;{x1=524288;}
{int t1=sx(a>>32);fv=__builtin_sub_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;x0=t1;}
{fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;b=rnd(b,0);fz=fe=b;x0=-2097152;}
{int v=X[0x7];fc=v>>23&1;X[0x7]=sx(v|0x800000);}
{int t1=x0;a=0;fz=fe=0;fv=0;X[0x1e]=t1;}
{bool c=(X[0x7]>>19&1);if(c)goto Lc4f;}
{int t1=lim(b);b=0;fz=fe=0;fv=0;X[0x1d]=t1;}
goto L20de;
Lc4f:;{int v=X[0x7];fc=v>>19&1;X[0x7]=sx(v&~0x80000);}
{int t1=lim(a);Y[0x1ce6]=t1;}
SPILL;return;
Lc53:;{bool c=(X[0x6]>>4&1);if(c)goto Lc65;}
{int t1=X[0x3c];r1=(t1)&0xffffff;}
{int t1=X[0x3c];x0=t1;}
{int t1=X[0x3b];b=(i64)(t1)<<32;}
{x1=1912;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=t2;}
if(fz!=0)goto Lc85;
SPILL;return;
Lc65:;{int t1=X[0x33];r1=(t1)&0xffffff;}
{int t1=X[0x33];x0=t1;}
{int t1=X[0x32];b=(i64)(t1)<<32;}
{x1=1912;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=t2;}
if(fz!=0)goto Lc75;
{r4=(5366)&0xffffff;}
{r0=(34)&0xffffff;}
{int v=X[0x6];fc=v>>4&1;X[0x6]=sx(v&~0x10);}
lcc70=5;if(!lcc70)goto Lc74;
Lc72:;{int t1=X[atx(r0)];int t2=Y[aty(r4)];a=(i64)(t1)<<32;b=(i64)(t2)<<32;}
{int t1=lim(b);u32 t2=r0;int t3=lim(a);u32 t4=r4;r0=(r0+1)&0xffffff;r4=(r4+1)&0xffffff;X[tox(t2)]=t1;Y[toy(t4)]=t3;} Ec70:if(--lcc70>0)goto Lc72;
Lc74:;SPILL;return;
Lc75:;{bool c=(X[0x6]>>12&1)==0;if(c)goto Lc7a;}
{a=(i64)(-589824)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0)goto Lc74;
Lc7a:;{int v=sx(r1);fc=v>>7&1;r1=(sx(v&~0x80))&0xffffff;}
{int t1=X[0x22];a=((i64)x1<<32);r0=(t1)&0xffffff;}
{fv=__builtin_add_overflow(a,((i64)x0*8<<9),&a);fz=fe=a;}
{int t1=X[0x23];r2=(t1)&0xffffff;}
{int t1=sx(r1);X[0x33]=t1;}
goto Lc8a;
Lc85:;{int v=sx(r1);fc=v>>6&1;r1=(sx(v&~0x40))&0xffffff;}
{int t1=X[0x22];a=((i64)x1<<32);r0=(t1)&0xffffff;}
{fv=__builtin_add_overflow(a,((i64)x0*8<<9),&a);fz=fe=a;}
{int t1=X[0x23];r2=(t1)&0xffffff;}
{int t1=sx(r1);X[0x3c]=t1;}
Lc8a:;{int t1=sx(a>>32);{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;r1=(t1)&0xffffff;}
if((fz<0)==fv){SPILL;S.call(r0,0);return;}
{a=((i64)x0<<32);x1=-524288;}
{int t1=X[atx(r1)];{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;r1=(t1)&0xffffff;}
if(fz==0)goto Lc35;
if((fz!=0&&(fz<0)==fv))goto Lc2c;
{int t1=x0;X[0x24]=t1;}
SPILL;S.call(r1,0);return;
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
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.n3=n3;S.n5=n5;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;n3=S.n3;n5=S.n5;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_be9(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 n3=S.n3;u32 n5=S.n5;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lcc70=0;
{a=0;fz=fe=0;fv=0;x1=3044;}
{int t1=x0;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;X[0x26]=t1;}
{int t1=x1;X[0x22]=t1;}
{x1=-1048576;}
{int t1=X[0x24];b=0;fz=fe=0;fv=0;a=(i64)(t1)<<32;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;set2(a,0);}
if((fz<0)==fv)goto Lc08;
{{u32 s=(a>>32)&0xffffff;int n=16;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;}
{set1(a,(int)(a>>32)&(15));fz=sx(a>>32);fv=0;}
{bool c=(X[0x6]>>18&1)==0;if(c)goto Lbf8;}
{SPILL;f_24ba(S);FILL;}
goto Lc53;
Lbf8:;{int t1=X[0x744];b=(i64)(t1)<<32;}
{{u64 q=((i64)1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
if(fz<0)goto Lbfe;
{{u64 q=b;fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0)goto Lc53;
Lbfe:;{int t1=X[0x24];b=(i64)(t1)<<32;}
{int t1=X[0x26];a=(i64)(t1)<<32;}
{int t1=sx(b>>32);set1(b,(int)(b>>32)&(x1));fz=sx(b>>32);fv=0;X[0x3]=t1;}
{r0=(2358)&0xffffff;}
{int t1=sx(b>>32);fz=fe=a;fv=0;X[0x24]=t1;}
{SPILL;S.call(r2,0);FILL;}
{int t1=X[0x3];x0=t1;}
{int t1=x0;X[0x24]=t1;}
goto Lc53;
Lc08:;{SPILL;S.call(r2,0);FILL;}
goto Lc53;
Lc2c:;{x0=-196608;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)!=fv)goto Lc53;
{int t1=X[0x750];a=0;fz=fe=0;fv=0;x1=t1;}
{bool c=(x1>>0&1);if(c)goto Lc53;}
{int v=X[0x7];fc=v>>19&1;X[0x7]=sx(v|0x80000);}
goto Lc53;
Lc35:;{int t1=X[0x750];a=(i64)(t1)<<32;}
{int t1=X[0x20];x0=t1;}
{bool c=(sx(a>>32)>>0&1);if(c)goto Lc53;}
{int t1=X[0x1f];b=0;fz=fe=0;fv=0;a=(i64)(t1)<<32;}
{int t1=X[0x1d];y0=t1;}
{int t1=sx(a>>32);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;X[0x20]=t1;}
{{u32 s=(a>>32)&0xffffff;int n=1;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;x1=262144;}
{int v=X[0x1c];fc=v>>23&1;X[0x1c]=sx(v|0x800000);}
{int t1=sx(a>>32);a=(i64)(t1)<<32;}
{int t1=y0;{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;b=(i64)(t1)<<32;}
if((fz!=0&&(fz<0)==fv))goto Lc45;
{fv=b==INT64_MIN;b=(i64)(0-(u64)b);fz=fe=b;}
{int t1=lim(b);X[0x1e]=t1;}
goto Lc53;
Lc45:;{x1=524288;}
{int t1=sx(a>>32);fv=__builtin_sub_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;x0=t1;}
{fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;b=rnd(b,0);fz=fe=b;x0=-2097152;}
{int v=X[0x7];fc=v>>23&1;X[0x7]=sx(v|0x800000);}
{int t1=x0;a=0;fz=fe=0;fv=0;X[0x1e]=t1;}
{bool c=(X[0x7]>>19&1);if(c)goto Lc4f;}
{int t1=lim(b);b=0;fz=fe=0;fv=0;X[0x1d]=t1;}
goto L20de;
Lc4f:;{int v=X[0x7];fc=v>>19&1;X[0x7]=sx(v&~0x80000);}
{int t1=lim(a);Y[0x1ce6]=t1;}
SPILL;return;
Lc53:;{bool c=(X[0x6]>>4&1);if(c)goto Lc65;}
{int t1=X[0x3c];r1=(t1)&0xffffff;}
{int t1=X[0x3c];x0=t1;}
{int t1=X[0x3b];b=(i64)(t1)<<32;}
{x1=1912;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=t2;}
if(fz!=0)goto Lc85;
SPILL;return;
Lc65:;{int t1=X[0x33];r1=(t1)&0xffffff;}
{int t1=X[0x33];x0=t1;}
{int t1=X[0x32];b=(i64)(t1)<<32;}
{x1=1912;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=t2;}
if(fz!=0)goto Lc75;
{r4=(5366)&0xffffff;}
{r0=(34)&0xffffff;}
{int v=X[0x6];fc=v>>4&1;X[0x6]=sx(v&~0x10);}
lcc70=5;if(!lcc70)goto Lc74;
Lc72:;{int t1=X[atx(r0)];int t2=Y[aty(r4)];a=(i64)(t1)<<32;b=(i64)(t2)<<32;}
{int t1=lim(b);u32 t2=r0;int t3=lim(a);u32 t4=r4;r0=(r0+1)&0xffffff;r4=(r4+1)&0xffffff;X[tox(t2)]=t1;Y[toy(t4)]=t3;} Ec70:if(--lcc70>0)goto Lc72;
Lc74:;SPILL;return;
Lc75:;{bool c=(X[0x6]>>12&1)==0;if(c)goto Lc7a;}
{a=(i64)(-589824)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0)goto Lc74;
Lc7a:;{int v=sx(r1);fc=v>>7&1;r1=(sx(v&~0x80))&0xffffff;}
{int t1=X[0x22];a=((i64)x1<<32);r0=(t1)&0xffffff;}
{fv=__builtin_add_overflow(a,((i64)x0*8<<9),&a);fz=fe=a;}
{int t1=X[0x23];r2=(t1)&0xffffff;}
{int t1=sx(r1);X[0x33]=t1;}
goto Lc8a;
Lc85:;{int v=sx(r1);fc=v>>6&1;r1=(sx(v&~0x40))&0xffffff;}
{int t1=X[0x22];a=((i64)x1<<32);r0=(t1)&0xffffff;}
{fv=__builtin_add_overflow(a,((i64)x0*8<<9),&a);fz=fe=a;}
{int t1=X[0x23];r2=(t1)&0xffffff;}
{int t1=sx(r1);X[0x3c]=t1;}
Lc8a:;{int t1=sx(a>>32);{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;r1=(t1)&0xffffff;}
if((fz<0)==fv){SPILL;S.call(r0,0);return;}
{a=((i64)x0<<32);x1=-524288;}
{int t1=X[atx(r1)];{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;r1=(t1)&0xffffff;}
if(fz==0)goto Lc35;
if((fz!=0&&(fz<0)==fv))goto Lc2c;
{int t1=x0;X[0x24]=t1;}
SPILL;S.call(r1,0);return;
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
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.n3=n3;S.n5=n5;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;n3=S.n3;n5=S.n5;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_c00(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 n3=S.n3;u32 n5=S.n5;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lcc70=0;
{int t1=sx(b>>32);set1(b,(int)(b>>32)&(x1));fz=sx(b>>32);fv=0;X[0x3]=t1;}
{r0=(2358)&0xffffff;}
{int t1=sx(b>>32);fz=fe=a;fv=0;X[0x24]=t1;}
{SPILL;S.call(r2,0);FILL;}
{int t1=X[0x3];x0=t1;}
{int t1=x0;X[0x24]=t1;}
goto Lc53;
Lc2c:;{x0=-196608;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)!=fv)goto Lc53;
{int t1=X[0x750];a=0;fz=fe=0;fv=0;x1=t1;}
{bool c=(x1>>0&1);if(c)goto Lc53;}
{int v=X[0x7];fc=v>>19&1;X[0x7]=sx(v|0x80000);}
goto Lc53;
Lc35:;{int t1=X[0x750];a=(i64)(t1)<<32;}
{int t1=X[0x20];x0=t1;}
{bool c=(sx(a>>32)>>0&1);if(c)goto Lc53;}
{int t1=X[0x1f];b=0;fz=fe=0;fv=0;a=(i64)(t1)<<32;}
{int t1=X[0x1d];y0=t1;}
{int t1=sx(a>>32);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;X[0x20]=t1;}
{{u32 s=(a>>32)&0xffffff;int n=1;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;x1=262144;}
{int v=X[0x1c];fc=v>>23&1;X[0x1c]=sx(v|0x800000);}
{int t1=sx(a>>32);a=(i64)(t1)<<32;}
{int t1=y0;{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;b=(i64)(t1)<<32;}
if((fz!=0&&(fz<0)==fv))goto Lc45;
{fv=b==INT64_MIN;b=(i64)(0-(u64)b);fz=fe=b;}
{int t1=lim(b);X[0x1e]=t1;}
goto Lc53;
Lc45:;{x1=524288;}
{int t1=sx(a>>32);fv=__builtin_sub_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;x0=t1;}
{fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;b=rnd(b,0);fz=fe=b;x0=-2097152;}
{int v=X[0x7];fc=v>>23&1;X[0x7]=sx(v|0x800000);}
{int t1=x0;a=0;fz=fe=0;fv=0;X[0x1e]=t1;}
{bool c=(X[0x7]>>19&1);if(c)goto Lc4f;}
{int t1=lim(b);b=0;fz=fe=0;fv=0;X[0x1d]=t1;}
goto L20de;
Lc4f:;{int v=X[0x7];fc=v>>19&1;X[0x7]=sx(v&~0x80000);}
{int t1=lim(a);Y[0x1ce6]=t1;}
SPILL;return;
Lc53:;{bool c=(X[0x6]>>4&1);if(c)goto Lc65;}
{int t1=X[0x3c];r1=(t1)&0xffffff;}
{int t1=X[0x3c];x0=t1;}
{int t1=X[0x3b];b=(i64)(t1)<<32;}
{x1=1912;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=t2;}
if(fz!=0)goto Lc85;
SPILL;return;
Lc65:;{int t1=X[0x33];r1=(t1)&0xffffff;}
{int t1=X[0x33];x0=t1;}
{int t1=X[0x32];b=(i64)(t1)<<32;}
{x1=1912;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=t2;}
if(fz!=0)goto Lc75;
{r4=(5366)&0xffffff;}
{r0=(34)&0xffffff;}
{int v=X[0x6];fc=v>>4&1;X[0x6]=sx(v&~0x10);}
lcc70=5;if(!lcc70)goto Lc74;
Lc72:;{int t1=X[atx(r0)];int t2=Y[aty(r4)];a=(i64)(t1)<<32;b=(i64)(t2)<<32;}
{int t1=lim(b);u32 t2=r0;int t3=lim(a);u32 t4=r4;r0=(r0+1)&0xffffff;r4=(r4+1)&0xffffff;X[tox(t2)]=t1;Y[toy(t4)]=t3;} Ec70:if(--lcc70>0)goto Lc72;
Lc74:;SPILL;return;
Lc75:;{bool c=(X[0x6]>>12&1)==0;if(c)goto Lc7a;}
{a=(i64)(-589824)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0)goto Lc74;
Lc7a:;{int v=sx(r1);fc=v>>7&1;r1=(sx(v&~0x80))&0xffffff;}
{int t1=X[0x22];a=((i64)x1<<32);r0=(t1)&0xffffff;}
{fv=__builtin_add_overflow(a,((i64)x0*8<<9),&a);fz=fe=a;}
{int t1=X[0x23];r2=(t1)&0xffffff;}
{int t1=sx(r1);X[0x33]=t1;}
goto Lc8a;
Lc85:;{int v=sx(r1);fc=v>>6&1;r1=(sx(v&~0x40))&0xffffff;}
{int t1=X[0x22];a=((i64)x1<<32);r0=(t1)&0xffffff;}
{fv=__builtin_add_overflow(a,((i64)x0*8<<9),&a);fz=fe=a;}
{int t1=X[0x23];r2=(t1)&0xffffff;}
{int t1=sx(r1);X[0x3c]=t1;}
Lc8a:;{int t1=sx(a>>32);{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;r1=(t1)&0xffffff;}
if((fz<0)==fv){SPILL;S.call(r0,0);return;}
{a=((i64)x0<<32);x1=-524288;}
{int t1=X[atx(r1)];{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;r1=(t1)&0xffffff;}
if(fz==0)goto Lc35;
if((fz!=0&&(fz<0)==fv))goto Lc2c;
{int t1=x0;X[0x24]=t1;}
SPILL;S.call(r1,0);return;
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
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r3=r3;S.r5=r5;S.n3=n3;S.n5=n5;S.m0=m0;S.m1=m1;S.m3=m3;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r3=S.r3;r5=S.r5;n3=S.n3;n5=S.n5;m0=S.m0;m1=S.m1;m3=S.m3;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_c0a(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r3=S.r3;u32 r5=S.r5;u32 n3=S.n3;u32 n5=S.n5;u32 m0=S.m0;u32 m1=S.m1;u32 m3=S.m3;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{int t1=X[0xa7c];a=(i64)(t1)<<32;}
{bool c=(X[0x6]>>18&1)==0;if(c)goto Lc10;}
{int t1=X[0xe828];a=(i64)(t1)<<32;}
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
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.n3=n3;S.n5=n5;S.m0=m0;S.m1=m1;S.m3=m3;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;n3=S.n3;n5=S.n5;m0=S.m0;m1=S.m1;m3=S.m3;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_c53(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 n3=S.n3;u32 n5=S.n5;u32 m0=S.m0;u32 m1=S.m1;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lcc70=0;
goto Lc53;
Lc2c:;{x0=-196608;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)!=fv)goto Lc53;
{int t1=X[0x750];a=0;fz=fe=0;fv=0;x1=t1;}
{bool c=(x1>>0&1);if(c)goto Lc53;}
{int v=X[0x7];fc=v>>19&1;X[0x7]=sx(v|0x80000);}
goto Lc53;
Lc35:;{int t1=X[0x750];a=(i64)(t1)<<32;}
{int t1=X[0x20];x0=t1;}
{bool c=(sx(a>>32)>>0&1);if(c)goto Lc53;}
{int t1=X[0x1f];b=0;fz=fe=0;fv=0;a=(i64)(t1)<<32;}
{int t1=X[0x1d];y0=t1;}
{int t1=sx(a>>32);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;X[0x20]=t1;}
{{u32 s=(a>>32)&0xffffff;int n=1;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;x1=262144;}
{int v=X[0x1c];fc=v>>23&1;X[0x1c]=sx(v|0x800000);}
{int t1=sx(a>>32);a=(i64)(t1)<<32;}
{int t1=y0;{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;b=(i64)(t1)<<32;}
if((fz!=0&&(fz<0)==fv))goto Lc45;
{fv=b==INT64_MIN;b=(i64)(0-(u64)b);fz=fe=b;}
{int t1=lim(b);X[0x1e]=t1;}
goto Lc53;
Lc45:;{x1=524288;}
{int t1=sx(a>>32);fv=__builtin_sub_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;x0=t1;}
{fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;b=rnd(b,0);fz=fe=b;x0=-2097152;}
{int v=X[0x7];fc=v>>23&1;X[0x7]=sx(v|0x800000);}
{int t1=x0;a=0;fz=fe=0;fv=0;X[0x1e]=t1;}
{bool c=(X[0x7]>>19&1);if(c)goto Lc4f;}
{int t1=lim(b);b=0;fz=fe=0;fv=0;X[0x1d]=t1;}
goto L20de;
Lc4f:;{int v=X[0x7];fc=v>>19&1;X[0x7]=sx(v&~0x80000);}
{int t1=lim(a);Y[0x1ce6]=t1;}
SPILL;return;
Lc53:;{bool c=(X[0x6]>>4&1);if(c)goto Lc65;}
{int t1=X[0x3c];r1=(t1)&0xffffff;}
{int t1=X[0x3c];x0=t1;}
{int t1=X[0x3b];b=(i64)(t1)<<32;}
{x1=1912;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=t2;}
if(fz!=0)goto Lc85;
SPILL;return;
Lc65:;{int t1=X[0x33];r1=(t1)&0xffffff;}
{int t1=X[0x33];x0=t1;}
{int t1=X[0x32];b=(i64)(t1)<<32;}
{x1=1912;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=t2;}
if(fz!=0)goto Lc75;
{r4=(5366)&0xffffff;}
{r0=(34)&0xffffff;}
{int v=X[0x6];fc=v>>4&1;X[0x6]=sx(v&~0x10);}
lcc70=5;if(!lcc70)goto Lc74;
Lc72:;{int t1=X[atx(r0)];int t2=Y[aty(r4)];a=(i64)(t1)<<32;b=(i64)(t2)<<32;}
{int t1=lim(b);u32 t2=r0;int t3=lim(a);u32 t4=r4;r0=(r0+1)&0xffffff;r4=(r4+1)&0xffffff;X[tox(t2)]=t1;Y[toy(t4)]=t3;} Ec70:if(--lcc70>0)goto Lc72;
Lc74:;SPILL;return;
Lc75:;{bool c=(X[0x6]>>12&1)==0;if(c)goto Lc7a;}
{a=(i64)(-589824)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0)goto Lc74;
Lc7a:;{int v=sx(r1);fc=v>>7&1;r1=(sx(v&~0x80))&0xffffff;}
{int t1=X[0x22];a=((i64)x1<<32);r0=(t1)&0xffffff;}
{fv=__builtin_add_overflow(a,((i64)x0*8<<9),&a);fz=fe=a;}
{int t1=X[0x23];r2=(t1)&0xffffff;}
{int t1=sx(r1);X[0x33]=t1;}
goto Lc8a;
Lc85:;{int v=sx(r1);fc=v>>6&1;r1=(sx(v&~0x40))&0xffffff;}
{int t1=X[0x22];a=((i64)x1<<32);r0=(t1)&0xffffff;}
{fv=__builtin_add_overflow(a,((i64)x0*8<<9),&a);fz=fe=a;}
{int t1=X[0x23];r2=(t1)&0xffffff;}
{int t1=sx(r1);X[0x3c]=t1;}
Lc8a:;{int t1=sx(a>>32);{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;r1=(t1)&0xffffff;}
if((fz<0)==fv){SPILL;S.call(r0,0);return;}
{a=((i64)x0<<32);x1=-524288;}
{int t1=X[atx(r1)];{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;r1=(t1)&0xffffff;}
if(fz==0)goto Lc35;
if((fz!=0&&(fz<0)==fv))goto Lc2c;
{int t1=x0;X[0x24]=t1;}
SPILL;S.call(r1,0);return;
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
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_c5c(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.n3=n3;S.n5=n5;S.m0=m0;S.m1=m1;S.m3=m3;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;n3=S.n3;n5=S.n5;m0=S.m0;m1=S.m1;m3=S.m3;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_c5d(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 n3=S.n3;u32 n5=S.n5;u32 m0=S.m0;u32 m1=S.m1;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lcc61=0;int lcc70=0;
goto Lc5d;
Lc2c:;{x0=-196608;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)!=fv)goto Lc53;
{int t1=X[0x750];a=0;fz=fe=0;fv=0;x1=t1;}
{bool c=(x1>>0&1);if(c)goto Lc53;}
{int v=X[0x7];fc=v>>19&1;X[0x7]=sx(v|0x80000);}
goto Lc53;
Lc35:;{int t1=X[0x750];a=(i64)(t1)<<32;}
{int t1=X[0x20];x0=t1;}
{bool c=(sx(a>>32)>>0&1);if(c)goto Lc53;}
{int t1=X[0x1f];b=0;fz=fe=0;fv=0;a=(i64)(t1)<<32;}
{int t1=X[0x1d];y0=t1;}
{int t1=sx(a>>32);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;X[0x20]=t1;}
{{u32 s=(a>>32)&0xffffff;int n=1;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;x1=262144;}
{int v=X[0x1c];fc=v>>23&1;X[0x1c]=sx(v|0x800000);}
{int t1=sx(a>>32);a=(i64)(t1)<<32;}
{int t1=y0;{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;b=(i64)(t1)<<32;}
if((fz!=0&&(fz<0)==fv))goto Lc45;
{fv=b==INT64_MIN;b=(i64)(0-(u64)b);fz=fe=b;}
{int t1=lim(b);X[0x1e]=t1;}
goto Lc53;
Lc45:;{x1=524288;}
{int t1=sx(a>>32);fv=__builtin_sub_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;x0=t1;}
{fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;b=rnd(b,0);fz=fe=b;x0=-2097152;}
{int v=X[0x7];fc=v>>23&1;X[0x7]=sx(v|0x800000);}
{int t1=x0;a=0;fz=fe=0;fv=0;X[0x1e]=t1;}
{bool c=(X[0x7]>>19&1);if(c)goto Lc4f;}
{int t1=lim(b);b=0;fz=fe=0;fv=0;X[0x1d]=t1;}
goto L20de;
Lc4f:;{int v=X[0x7];fc=v>>19&1;X[0x7]=sx(v&~0x80000);}
{int t1=lim(a);Y[0x1ce6]=t1;}
SPILL;return;
Lc53:;{bool c=(X[0x6]>>4&1);if(c)goto Lc65;}
{int t1=X[0x3c];r1=(t1)&0xffffff;}
{int t1=X[0x3c];x0=t1;}
{int t1=X[0x3b];b=(i64)(t1)<<32;}
{x1=1912;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=t2;}
if(fz!=0)goto Lc85;
SPILL;return;
Lc5d:;{r4=(5366)&0xffffff;}
{r0=(34)&0xffffff;}
{int v=X[0x6];fc=v>>4&1;X[0x6]=sx(v|0x10);}
lcc61=5;if(!lcc61)goto Lc65;
Lc63:;{int t1=X[atx(r0)];int t2=Y[aty(r4)];a=(i64)(t1)<<32;b=(i64)(t2)<<32;}
{int t1=lim(b);u32 t2=r0;int t3=lim(a);u32 t4=r4;r0=(r0+1)&0xffffff;r4=(r4+1)&0xffffff;X[tox(t2)]=t1;Y[toy(t4)]=t3;} Ec61:if(--lcc61>0)goto Lc63;
Lc65:;{int t1=X[0x33];r1=(t1)&0xffffff;}
{int t1=X[0x33];x0=t1;}
{int t1=X[0x32];b=(i64)(t1)<<32;}
{x1=1912;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=t2;}
if(fz!=0)goto Lc75;
{r4=(5366)&0xffffff;}
{r0=(34)&0xffffff;}
{int v=X[0x6];fc=v>>4&1;X[0x6]=sx(v&~0x10);}
lcc70=5;if(!lcc70)goto Lc74;
Lc72:;{int t1=X[atx(r0)];int t2=Y[aty(r4)];a=(i64)(t1)<<32;b=(i64)(t2)<<32;}
{int t1=lim(b);u32 t2=r0;int t3=lim(a);u32 t4=r4;r0=(r0+1)&0xffffff;r4=(r4+1)&0xffffff;X[tox(t2)]=t1;Y[toy(t4)]=t3;} Ec70:if(--lcc70>0)goto Lc72;
Lc74:;SPILL;return;
Lc75:;{bool c=(X[0x6]>>12&1)==0;if(c)goto Lc7a;}
{a=(i64)(-589824)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0)goto Lc74;
Lc7a:;{int v=sx(r1);fc=v>>7&1;r1=(sx(v&~0x80))&0xffffff;}
{int t1=X[0x22];a=((i64)x1<<32);r0=(t1)&0xffffff;}
{fv=__builtin_add_overflow(a,((i64)x0*8<<9),&a);fz=fe=a;}
{int t1=X[0x23];r2=(t1)&0xffffff;}
{int t1=sx(r1);X[0x33]=t1;}
goto Lc8a;
Lc85:;{int v=sx(r1);fc=v>>6&1;r1=(sx(v&~0x40))&0xffffff;}
{int t1=X[0x22];a=((i64)x1<<32);r0=(t1)&0xffffff;}
{fv=__builtin_add_overflow(a,((i64)x0*8<<9),&a);fz=fe=a;}
{int t1=X[0x23];r2=(t1)&0xffffff;}
{int t1=sx(r1);X[0x3c]=t1;}
Lc8a:;{int t1=sx(a>>32);{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;r1=(t1)&0xffffff;}
if((fz<0)==fv){SPILL;S.call(r0,0);return;}
{a=((i64)x0<<32);x1=-524288;}
{int t1=X[atx(r1)];{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;r1=(t1)&0xffffff;}
if(fz==0)goto Lc35;
if((fz!=0&&(fz<0)==fv))goto Lc2c;
{int t1=x0;X[0x24]=t1;}
SPILL;S.call(r1,0);return;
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
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.y0=y0;S.y1=y1;S.r0=r0;S.r3=r3;S.n0=n0;S.m0=m0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;y0=S.y0;y1=S.y1;r0=S.r0;r3=S.r3;n0=S.n0;m0=S.m0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_c92(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r3=S.r3;u32 n0=S.n0;u32 m0=S.m0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
goto Lc92;
Lae6:;{bool c=(X[0x6]>>12&1);if(c)goto Laf1;}
;
for(int q=2;q>0;q--){}
;
Laf1:;SPILL;return;
Lc92:;{int t1=X[0x25];x0=t1;}
{u32 t1=r0;{u32&r=t1;r=(r+0x183)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{a=((i64)x0<<32);n0=(386)&0xffffff;}
{{u32 s=(a>>32)&0xffffff;int n=16;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;}
{{u32 s=(b>>32)&0xffffff;int n=7;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=1024;}
{int t1=sx(r0);b=0;fz=fe=0;fv=0;y0=t1;}
{int t1=sx(a>>32);{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;y1=t1;}
{int t1=lim(b);X[0x27]=t1;}
{u32 t1=r0;{u32&r=t1;r=(r+n0)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
if((fz<0)==fv)goto Lcae;
{int t1=y1;u32 t2=r0;{u32&r=t2;r=(r+n0)&0xffffff;}{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;X[tox(t2)]=t1;}
if(fz==0)goto Lca8;
{b=(i64)(983040)<<32;}
{int t1=X[0x24];x0=t1;}
{int t1=sx(r0);set1(b,(int)(b>>32)&(x0));fz=sx(b>>32);fv=0;r3=(t1)&0xffffff;}
{int t1=sx(b>>32);x0=t1;}
{SPILL;f_a55(S);FILL;}
Lca8:;{int t1=X[0x24];b=(i64)(t1)<<32;}
{{u32 s=(b>>32)&0xffffff;int n=16;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;}
{int t1=sx(b>>32);X[0x76c]=t1;}
goto Lae6;
Lcae:;SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.b=b;S.x0=x0;S.r0=r0;S.n0=n0;S.m0=m0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL b=S.b;x0=S.x0;r0=S.r0;n0=S.n0;m0=S.m0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_caf(State& S){
i64 b=S.b;int x0=S.x0;u32 r0=S.r0;u32 n0=S.n0;u32 m0=S.m0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{int t1=X[0x29];n0=(t1)&0xffffff;}
{r0=(1912)&0xffffff;}
{int t1=X[0x29];b=(i64)(t1)<<32;}
{{u64 q=((i64)1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+n0)&0xffffff;}X[tox(t2)]=t1;}
{{u64 q=((i64)424<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz!=0&&(fz<0)==fv))goto Lcb9;
{int t1=lim(b);X[0x29]=t1;}
Lcb9:;SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_cb9(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.r0=r0;S.n0=n0;S.m0=m0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;r0=S.r0;n0=S.n0;m0=S.m0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_cbb(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;u32 r0=S.r0;u32 n0=S.n0;u32 m0=S.m0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{int t1=X[0x26];a=(i64)(t1)<<32;}
{int t1=X[0x25];b=(i64)(t1)<<32;}
{{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;n0=(384)&0xffffff;}
{{u32 s=(b>>32)&0xffffff;int n=6;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;}
{{u64 q=a;b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x0=-8388608;}
{{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{int t1=sx(b>>32);u32 t2=r0;{u32&r=t2;r=(r+n0)&0xffffff;}X[tox(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.r0=r0;S.n0=n0;S.m0=m0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;r0=S.r0;n0=S.n0;m0=S.m0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_cc0(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;u32 r0=S.r0;u32 n0=S.n0;u32 m0=S.m0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{{u64 q=a;b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x0=-8388608;}
{{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{int t1=sx(b>>32);u32 t2=r0;{u32&r=t2;r=(r+n0)&0xffffff;}X[tox(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_cc3(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x1=x1;S.r0=r0;S.r2=r2;S.m2=m2;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x1=S.x1;r0=S.r0;r2=S.r2;m2=S.m2;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_cc4(State& S){
i64 a=S.a;i64 b=S.b;int x1=S.x1;u32 r0=S.r0;u32 r2=S.r2;u32 m2=S.m2;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{x1=3267;}
{bool c=(X[0x6]>>4&1)==0;if(c)goto Lcc9;}
{int t1=x1;X[0x23]=t1;}
Lcc9:;{int t1=X[0x25];b=0;fz=fe=0;fv=0;a=(i64)(t1)<<32;}
{int t1=sx(r0);b=(i64)(t1)<<32;}
{{u64 q=((i64)385<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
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
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.r0=r0;S.r1=r1;S.r2=r2;S.n0=n0;S.m1=m1;S.m2=m2;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;r0=S.r0;r1=S.r1;r2=S.r2;n0=S.n0;m1=S.m1;m2=S.m2;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_cce(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 n0=S.n0;u32 m1=S.m1;u32 m2=S.m2;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lccd9=0;
goto Lcce;
Lae6:;{bool c=(X[0x6]>>12&1);if(c)goto Laf1;}
;
for(int q=2;q>0;q--){}
;
Laf1:;SPILL;return;
Lcc3:;SPILL;return;
Lcce:;{int t1=X[0x25];b=(i64)(t1)<<32;}
{{u32 s=(b>>32)&0xffffff;int n=16;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;}
{set1(b,(int)(b>>32)&(127));fz=sx(b>>32);fv=0;}
{r1=(1875)&0xffffff;}
{int t1=lim(b);x0=t1;}
{r2=(0)&0xffffff;}
{int t1=sx(r0);b=(i64)(t1)<<32;}
{{u64 q=((i64)390<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
lccd9=4;if(!lccd9)goto Lcdf;
Lcdb:;{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;a=(i64)(t2)<<32;}
{int t1=X[0x26];{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;a=(i64)(t1)<<32;}
if(fz==0){SPILL;f_d80(S);FILL;}
{{u64 q=((i64)1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;} Ecd9:if(--lccd9>0)goto Lcdb;
Lcdf:;{fz=fe=b;fv=0;b=(i64)(5371)<<32;}
{int t1=lim(a);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x0=t1;}
{{u32 s=(a>>32)&0xffffff;int n=16;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;}
{int t1=sx(b>>32);r1=(t1)&0xffffff;}
{int t1=Y[aty(r1)];b=(i64)(t1)<<32;}
{int v=sx(b>>32);fc=v>>22&1;set1(b,sx(v&~0x400000));}
{int t1=sx(b>>32);r1=(t1)&0xffffff;}
if(fc){SPILL;S.call(r1,0);return;}
{int v=sx(b>>32);fc=v>>23&1;set1(b,sx(v&~0x800000));}
if(!fc)goto Ld10;
{int t1=X[0x74d];x0=t1;}
{bool c=(x0>>0&1)==0;if(c)goto Ld32;}
{int t1=sx(a>>32);x0=t1;}
{int t1=X[0x24];a=(i64)(t1)<<32;}
{{u32 s=(a>>32)&0xffffff;int n=16;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;}
{set1(a,(int)(a>>32)&(15));fz=sx(a>>32);fv=0;}
{int t1=sx(b>>32);n0=(t1)&0xffffff;}
{int t1=sx(a>>32);x1=t1;}
{{u64 q=((i64)192<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{int t1=sx(r2);b=(i64)(t1)<<32;}
{int t1=sx(a>>32);a=((i64)x0<<32);X[0x76c]=t1;}
{int t1=x1;fz=fe=b;fv=0;x0=t1;}
if(fz!=0)goto Lcc3;
{r1=(1900)&0xffffff;}
{set1(b,17);}
{int t1=sx(b>>32);u32 t2=r1;r1=(r1+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=X[0x24];b=(i64)(t1)<<32;}
{{i64 s=b;int n=8;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{int t1=sx(n0);set1(b,t1);}
{{u32 s=(b>>32)&0xffffff;int n=15;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{{i64 s=b;int n=2;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{int t1=(int)(b>>56);b=(i64)(t1)<<32;}
{set1(b,(int)(b>>32)&(63));fz=sx(b>>32);fv=0;}
{int t1=sx(b>>32);u32 t2=r1;r1=(r1+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=sx(n0);b=(i64)(t1)<<32;}
{set1(b,(int)(b>>32)&(127));fz=sx(b>>32);fv=0;}
{int t1=sx(b>>32);X[tox(r1)]=t1;}
{SPILL;f_838(S);FILL;}
goto Lae6;
Ld10:;{int t1=sx(r0);a=((i64)x0<<32);x0=t1;}
{{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{int t1=sx(b>>32);b=(i64)(t1)<<32;}
goto Ld80;
Ld32:;SPILL;return;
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
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.r0=r0;S.r1=r1;S.r2=r2;S.n0=n0;S.m1=m1;S.m2=m2;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;r0=S.r0;r1=S.r1;r2=S.r2;n0=S.n0;m1=S.m1;m2=S.m2;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_ce6(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 n0=S.n0;u32 m1=S.m1;u32 m2=S.m2;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
goto Lce6;
Lae6:;{bool c=(X[0x6]>>12&1);if(c)goto Laf1;}
;
for(int q=2;q>0;q--){}
;
Laf1:;SPILL;return;
Lcc3:;SPILL;return;
Lce6:;{int t1=sx(b>>32);r1=(t1)&0xffffff;}
if(fc){SPILL;S.call(r1,0);return;}
{int v=sx(b>>32);fc=v>>23&1;set1(b,sx(v&~0x800000));}
if(!fc)goto Ld10;
{int t1=X[0x74d];x0=t1;}
{bool c=(x0>>0&1)==0;if(c)goto Ld32;}
{int t1=sx(a>>32);x0=t1;}
{int t1=X[0x24];a=(i64)(t1)<<32;}
{{u32 s=(a>>32)&0xffffff;int n=16;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;}
{set1(a,(int)(a>>32)&(15));fz=sx(a>>32);fv=0;}
{int t1=sx(b>>32);n0=(t1)&0xffffff;}
{int t1=sx(a>>32);x1=t1;}
{{u64 q=((i64)192<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{int t1=sx(r2);b=(i64)(t1)<<32;}
{int t1=sx(a>>32);a=((i64)x0<<32);X[0x76c]=t1;}
{int t1=x1;fz=fe=b;fv=0;x0=t1;}
if(fz!=0)goto Lcc3;
{r1=(1900)&0xffffff;}
{set1(b,17);}
{int t1=sx(b>>32);u32 t2=r1;r1=(r1+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=X[0x24];b=(i64)(t1)<<32;}
{{i64 s=b;int n=8;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{int t1=sx(n0);set1(b,t1);}
{{u32 s=(b>>32)&0xffffff;int n=15;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{{i64 s=b;int n=2;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{int t1=(int)(b>>56);b=(i64)(t1)<<32;}
{set1(b,(int)(b>>32)&(63));fz=sx(b>>32);fv=0;}
{int t1=sx(b>>32);u32 t2=r1;r1=(r1+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=sx(n0);b=(i64)(t1)<<32;}
{set1(b,(int)(b>>32)&(127));fz=sx(b>>32);fv=0;}
{int t1=sx(b>>32);X[tox(r1)]=t1;}
{SPILL;f_838(S);FILL;}
goto Lae6;
Ld10:;{int t1=sx(r0);a=((i64)x0<<32);x0=t1;}
{{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{int t1=sx(b>>32);b=(i64)(t1)<<32;}
goto Ld80;
Ld32:;SPILL;return;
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
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.r0=r0;S.r1=r1;S.r2=r2;S.n0=n0;S.m1=m1;S.m2=m2;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;r0=S.r0;r1=S.r1;r2=S.r2;n0=S.n0;m1=S.m1;m2=S.m2;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_ce7(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 n0=S.n0;u32 m1=S.m1;u32 m2=S.m2;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
goto Lce7;
Lae6:;{bool c=(X[0x6]>>12&1);if(c)goto Laf1;}
;
for(int q=2;q>0;q--){}
;
Laf1:;SPILL;return;
Lcc3:;SPILL;return;
Lce7:;if(fc){SPILL;S.call(r1,0);return;}
{int v=sx(b>>32);fc=v>>23&1;set1(b,sx(v&~0x800000));}
if(!fc)goto Ld10;
{int t1=X[0x74d];x0=t1;}
{bool c=(x0>>0&1)==0;if(c)goto Ld32;}
{int t1=sx(a>>32);x0=t1;}
{int t1=X[0x24];a=(i64)(t1)<<32;}
{{u32 s=(a>>32)&0xffffff;int n=16;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;}
{set1(a,(int)(a>>32)&(15));fz=sx(a>>32);fv=0;}
{int t1=sx(b>>32);n0=(t1)&0xffffff;}
{int t1=sx(a>>32);x1=t1;}
{{u64 q=((i64)192<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{int t1=sx(r2);b=(i64)(t1)<<32;}
{int t1=sx(a>>32);a=((i64)x0<<32);X[0x76c]=t1;}
{int t1=x1;fz=fe=b;fv=0;x0=t1;}
if(fz!=0)goto Lcc3;
{r1=(1900)&0xffffff;}
{set1(b,17);}
{int t1=sx(b>>32);u32 t2=r1;r1=(r1+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=X[0x24];b=(i64)(t1)<<32;}
{{i64 s=b;int n=8;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{int t1=sx(n0);set1(b,t1);}
{{u32 s=(b>>32)&0xffffff;int n=15;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{{i64 s=b;int n=2;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{int t1=(int)(b>>56);b=(i64)(t1)<<32;}
{set1(b,(int)(b>>32)&(63));fz=sx(b>>32);fv=0;}
{int t1=sx(b>>32);u32 t2=r1;r1=(r1+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=sx(n0);b=(i64)(t1)<<32;}
{set1(b,(int)(b>>32)&(127));fz=sx(b>>32);fv=0;}
{int t1=sx(b>>32);X[tox(r1)]=t1;}
{SPILL;f_838(S);FILL;}
goto Lae6;
Ld10:;{int t1=sx(r0);a=((i64)x0<<32);x0=t1;}
{{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{int t1=sx(b>>32);b=(i64)(t1)<<32;}
goto Ld80;
Ld32:;SPILL;return;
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
}
#undef SPILL
#undef FILL
#define SPILL S.r0=r0;S.r3=r3;S.n3=n3;S.m3=m3;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL r0=S.r0;r3=S.r3;n3=S.n3;m3=S.m3;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_d14(State& S){
u32 r0=S.r0;u32 r3=S.r3;u32 n3=S.n3;u32 m3=S.m3;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lcd18=0;
{r3=(2358)&0xffffff;}
{n3=(428)&0xffffff;}
lcd18=16;if(!lcd18)goto Ld1d;
Ld1a:;{int t1=sx(r3);r0=(t1)&0xffffff;}
{SPILL;f_d1e(S);FILL;}
{r3=(r3+n3)&0xffffff;} Ed18:if(--lcd18>0)goto Ld1a;
Ld1d:;SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.r0=r0;S.r1=r1;S.n0=n0;S.n1=n1;S.m0=m0;S.m1=m1;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;r0=S.r0;r1=S.r1;n0=S.n0;n1=S.n1;m0=S.m0;m1=S.m1;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_d1e(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;u32 r0=S.r0;u32 r1=S.r1;u32 n0=S.n0;u32 n1=S.n1;u32 m0=S.m0;u32 m1=S.m1;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{int t1=sx(r0);r1=(t1)&0xffffff;}
{x0=8323072;}
{a=0;fz=fe=0;fv=0;n1=(383)&0xffffff;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x194)&0xffffff;}X[tox(t2)]=t1;}
{r1=(r1+n1)&0xffffff;}
{n1=(3)&0xffffff;}
{int t1=lim(a);X[0x26]=t1;}
{int t1=lim(a);u32 t2=r1;r1=(r1+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=lim(a);u32 t2=r1;r1=(r1+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=lim(a);u32 t2=r1;r1=(r1+n1)&0xffffff;X[tox(t2)]=t1;}
for(int q=6;q>0;q--){{int t1=lim(a);u32 t2=r1;r1=(r1+1)&0xffffff;X[tox(t2)]=t1;}}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x18a)&0xffffff;}X[tox(t2)]=t1;}
{fz=fe=a;fv=0;n0=(395)&0xffffff;}
if(fz==0)goto Ld33;
{u32 t1=r0;{u32&r=t1;r=(r+n0)&0xffffff;}int v=X[atx(t1)];fc=v>>0&1;X[tox(t1)]=sx(v|0x1);}
SPILL;return;
Ld33:;{int t1=sx(r0);X[0x13]=t1;}
{r0=(r0+n0)&0xffffff;b=0;fz=fe=0;fv=0;}
{u32 t1=r0;int v=X[atx(t1)];fc=v>>0&1;X[tox(t1)]=sx(v&~0x1);r0=(r0+1)&0xffffff;}
{int v=X[0x24];fc=v>>21&1;X[0x24]=sx(v&~0x200000);}
{int v=X[0x24];fc=v>>20&1;X[0x24]=sx(v&~0x100000);}
Ld38:;{int t1=sx(b>>32);a=0;fz=fe=0;fv=0;X[0x3]=t1;}
{int t1=X[atx(r0)];x0=t1;}
{int t1=lim(a);u32 t2=r0;r0=(r0+1)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;X[tox(t2)]=t1;}
if(fz==0)goto Ld49;
{int t1=sx(r0);X[0x2]=t1;}
Ld3d:;{{u32 s=(a>>32)&0xffffff;int n=1;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;x1=65536;}
if(!fc)goto Ld46;
{int t1=sx(b>>32);X[0x25]=t1;}
{int t1=lim(a),t2=lim(b);X[0x0]=t1;Y[0x0]=t2;}
{int t1=X[0x13];r0=(t1)&0xffffff;}
{SPILL;f_1ea8(S);FILL;}
{x1=65536;}
{int t1=X[0x0],t2=Y[0x0];a=(i64)(t1)<<32;b=(i64)(t2)<<32;}
Ld46:;{int t1=X[0x2];{u64 q=((i64)x1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r0=(t1)&0xffffff;}
{fz=fe=a;fv=0;}
if(fz!=0)goto Ld3d;
Ld49:;{a=0;fz=fe=0;fv=0;x0=1048576;}
{int t1=X[0x3];b=(i64)(t1)<<32;}
{{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
if(!((fe>>55)!=(fe>>63)))goto Ld38;
{int v=X[0x24];fc=v>>21&1;X[0x24]=sx(v|0x200000);}
{int v=X[0x24];fc=v>>20&1;X[0x24]=sx(v|0x100000);}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.r0=r0;S.r1=r1;S.m1=m1;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;r0=S.r0;r1=S.r1;m1=S.m1;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_d50(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;u32 r0=S.r0;u32 r1=S.r1;u32 m1=S.m1;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{int t1=X[0x25];a=(i64)(t1)<<32;}
{{i64 s=a;int n=20;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)396<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{int t1=sx(r0);x0=t1;}
{int t1=sx(a>>8);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t1)<<32;}
{{u32 s=(b>>32)&0xffffff;int n=20;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;}
{int t1=sx(a>>32);a=0;fz=fe=0;fv=0;r1=(t1)&0xffffff;}
{set1(a,1);}
{{u32 s=(a>>32)&0xffffff;int n=(sx(b>>32)&63);fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;}
{int t1=X[atx(r1)];set1(a,~(int)(a>>32));fz=sx(a>>32);fv=0;x0=t1;}
{set1(a,(int)(a>>32)&(x0));fz=sx(a>>32);fv=0;}
{int t1=sx(a>>32);X[tox(r1)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r6=r6;S.r7=r7;S.n0=n0;S.n1=n1;S.n2=n2;S.n4=n4;S.n5=n5;S.n6=n6;S.n7=n7;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m6=m6;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r6=S.r6;r7=S.r7;n0=S.n0;n1=S.n1;n2=S.n2;n4=S.n4;n5=S.n5;n6=S.n6;n7=S.n7;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m6=S.m6;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_d60(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r6=S.r6;u32 r7=S.r7;u32 n0=S.n0;u32 n1=S.n1;u32 n2=S.n2;u32 n4=S.n4;u32 n5=S.n5;u32 n6=S.n6;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m6=S.m6;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc1177=0;int lc119a=0;int lc11a9=0;int lc1b1f=0;int lc1bc7=0;int lc1bd4=0;int lce00=0;int lc1f0c=0;
{int t1=X[0x26];a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;}
if(fz==0)goto Ld68;
{bool c=(X[0x24]>>20&1)==0;if(c)goto Ld68;}
{SPILL;f_d50(S);FILL;}
goto L1ea8;
Ld68:;{u32 t1=r0;{u32&r=t1;r=(r+0x18b)&0xffffff;}int t2=X[atx(t1)];x1=t2;}
{if((x1>>0&1)==0){SPILL;f_1ea8(S);FILL;}}
{int t1=X[0x25];a=(i64)(t1)<<32;}
{{i64 s=a;int n=20;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)396<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{int t1=sx(r0);x0=t1;}
{int t1=sx(a>>8);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t1)<<32;}
{{u32 s=(b>>32)&0xffffff;int n=20;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;}
{int t1=sx(a>>32);a=0;fz=fe=0;fv=0;r1=(t1)&0xffffff;}
{set1(a,1);}
{{u32 s=(a>>32)&0xffffff;int n=(sx(b>>32)&63);fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;}
{int t1=X[atx(r1)];x0=t1;}
{set1(a,(int)(a>>32)|(x0));fz=sx(a>>32);fv=0;}
{int t1=sx(a>>32);X[tox(r1)]=t1;}
SPILL;return;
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
#define SPILL S.a=a;S.b=b;S.x1=x1;S.r2=r2;S.m2=m2;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x1=S.x1;r2=S.r2;m2=S.m2;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_d80(State& S){
i64 a=S.a;i64 b=S.b;int x1=S.x1;u32 r2=S.r2;u32 m2=S.m2;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{bool c=(X[0x6]>>7&1)==0;if(c)goto Ld87;}
{int t1=X[0x15];x1=t1;}
{int t1=X[0x15];{u64 q=((i64)x1<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;r2=(t1)&0xffffff;}
if(fz==0)goto Ld88;
{int t1=X[0x16];x1=t1;}
{int t1=x1;X[tox(r2)]=t1;}
Ld87:;{int t1=sx(b>>32);X[0x15]=t1;}
Ld88:;{int t1=lim(a);X[0x16]=t1;}
{int v=X[0x6];fc=v>>7&1;X[0x6]=sx(v|0x80);}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r6=r6;S.r7=r7;S.n0=n0;S.n1=n1;S.n2=n2;S.n3=n3;S.n4=n4;S.n5=n5;S.n6=n6;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m6=m6;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r6=S.r6;r7=S.r7;n0=S.n0;n1=S.n1;n2=S.n2;n3=S.n3;n4=S.n4;n5=S.n5;n6=S.n6;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m6=S.m6;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_e06(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r6=S.r6;u32 r7=S.r7;u32 n0=S.n0;u32 n1=S.n1;u32 n2=S.n2;u32 n3=S.n3;u32 n4=S.n4;u32 n5=S.n5;u32 n6=S.n6;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m6=S.m6;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lceb0=0;int lcf79=0;int lcf98=0;int lcfc8=0;
{SPILL;f_4c7(S);FILL;}
{b=0;fz=fe=0;fv=0;x1=5;}
{u32 t1=r0;{u32&r=t1;r=(r+0xf)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{{u32 s=(a>>32)&0xffffff;int n=7;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;}
{u32 t1=r0;{u32&r=t1;r=(r+0x8)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=512;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)==fv){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r0;{u32&r=t1;r=(r+0x1f)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{{u32 s=(a>>32)&0xffffff;int n=7;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;}
{u32 t1=r0;{u32&r=t1;r=(r+0x18)&0xffffff;}int t2=X[atx(t1)];y0=t2;}
{{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)==fv){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r0;{u32&r=t1;r=(r+0x4d)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{{u32 s=(a>>32)&0xffffff;int n=1;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;x0=1024;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;n5=(16)&0xffffff;}
if(fz==0){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r0;{u32&r=t1;r=(r+0x61)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{{u32 s=(a>>32)&0xffffff;int n=1;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;x0=1024;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
{int t1=sx(b>>32);u32 t2=r5;{u32&r=t2;r=(r+n5)&0xffffff;}fz=fe=b;fv=0;X[tox(t2)]=t1;}
if(fz!=0){SPILL;f_2b56(S);FILL;}
{int t1=sx(b>>32);u32 t2=r5;{u32&r=t2;r=(r+0x11)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r6;int t2=Y[aty(t1)];r6=(r6+1)&0xffffff;y0=t2;}
{int t1=sx(r5);r2=(t1)&0xffffff;}
{int t1=sx(r5);x0=t1;}
{int t1=sx(r6);X[0x2]=t1;}
{int t1=y0;u32 t2=r2;{u32&r=t2;r=(r+0xf)&0xffffff;}X[tox(t2)]=t1;}
{SPILL;f_4a4(S);FILL;}
{int t1=X[0x24];a=(i64)(t1)<<32;}
{{u32 s=(a>>32)&0xffffff;int n=16;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;}
{set1(a,(int)(a>>32)&(15));fz=sx(a>>32);fv=0;}
{int t1=sx(a>>32);X[0x1]=t1;}
{u32 t1=r2;{u32&r=t1;r=(r+0x8)&0xffffff;}r3=((int)t1)&0xffffff;}
{int t1=X[0x25];x0=t1;}
{int t1=X[0x26];x1=t1;}
{b=(i64)(-4194304)<<32;}
{int t1=sx(r0);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;X[0x13]=t1;}
{int t1=sx(r2);X[0x14]=t1;}
{int t1=sx(r0);u32 t2=r3;r3=(r3+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r3;r3=(r3+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=sx(a>>32);u32 t2=r3;r3=(r3+1)&0xffffff;a=0;fz=fe=0;fv=0;X[tox(t2)]=t1;}
{int t1=x1;u32 t2=r3;r3=(r3+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=sx(b>>32);u32 t2=r3;r3=(r3+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=lim(a);u32 t2=r2;{u32&r=t2;r=(r+0x13)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r0;{u32&r=t1;r=(r+0x35)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{int t1=sx(r0);fz=fe=a;fv=0;x0=t1;}
if(fz!=0)goto Le43;
{bool c=(X[0x6]>>5&1)==0;if(c)goto Le56;}
Le43:;{r5=(1746)&0xffffff;}
{n4=(8)&0xffffff;}
{int t1=sx(r2);x1=t1;}
Le47:;{int t1=X[atx(r5)];a=(i64)(t1)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];r5=(r5+1)&0xffffff;fz=fe=a;fv=0;r4=(t2)&0xffffff;}
if(fz==0)goto Le51;
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0)goto Le47;
{u32 t1=r4;{u32&r=t1;r=(r+n4)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0)goto Le47;
{u32 t1=r4;{u32&r=t1;r=(r+0xd)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
goto Le56;
Le51:;{u32 t1=r0;{u32&r=t1;r=(r+0x38)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{bool c=(sx(a>>32)>>0&1);if(c)goto Le56;}
{u32 t1=r0;{u32&r=t1;r=(r+0x1a7)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
Le56:;{int t1=sx(b>>32);u32 t2=r3;r3=(r3+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=sx(b>>32);X[tox(r3)]=t1;}
{int t1=X[atx(r2)];r1=(t1)&0xffffff;}
{n1=(10)&0xffffff;}
{x0=5789;}
for(int q=3;q>0;q--){{int t1=x0;u32 t2=r1;r1=(r1+n1)&0xffffff;X[tox(t2)]=t1;}}
{int v=X[atx(r2)];fc=v>>23&1;X[tox(r2)]=sx(v|0x800000);}
{int t1=X[0x13];r0=(t1)&0xffffff;}
{u32 t1=r2;{u32&r=t1;r=(r+0x7)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{{u32 s=(a>>32)&0xffffff;int n=5;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;}
{{u64 q=((i64)72<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{u32 t1=r0;{u32&r=t1;r=(r+0x28)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{int t1=sx(a>>32);Y[0x1]=t1;}
{{u64 q=((i64)8<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{fz=fe=b;fv=0;}
if(fz==0)goto Le6e;
{int t1=sx(a>>32);Y[0x3]=t1;}
{{u64 q=((i64)8<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{set1(b,3);}
{int t1=sx(a>>32);Y[0x2]=t1;}
goto Le76;
Le6e:;{int t1=sx(a>>32);Y[0x2]=t1;}
{u32 t1=r0;{u32&r=t1;r=(r+0x18)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{u32 t1=r0;{u32&r=t1;r=(r+0x1f)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{{u64 q=((i64)8<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{fz=fe=b;fv=0;set1(b,1);}
if(fz!=0){i64 z=fz,e=fe;int v=fv,c=fc;{u32 s=(b>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=sx(a>>32);Y[0x3]=t1;}
Le76:;{int t1=sx(b>>32);Y[0x0]=t1;}
{u32 t1=r0;{u32&r=t1;r=(r+0x6)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=Y[0x1];r2=(t1)&0xffffff;}
{n2=(16777210)&0xffffff;}
{SPILL;f_1035(S);FILL;}
{u32 t1=r0;{u32&r=t1;r=(r+0x10)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{{u32 s=(a>>32)&0xffffff;int n=15;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;}
{u32 t1=r2;{u32&r=t1;r=(r+n2)&0xffffff;}int t2=lim(a),t3=lim(b);X[tox(t1)]=t2;Y[tox(t1)]=t3;}
{u32 t1=r0;{u32&r=t1;r=(r+0x16)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=Y[0x2];r2=(t1)&0xffffff;}
{SPILL;f_1035(S);FILL;}
{u32 t1=r0;{u32&r=t1;r=(r+0x20)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{{u32 s=(a>>32)&0xffffff;int n=15;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;}
{u32 t1=r2;{u32&r=t1;r=(r+n2)&0xffffff;}int t2=lim(a),t3=lim(b);X[tox(t1)]=t2;Y[tox(t1)]=t3;}
{u32 t1=r0;{u32&r=t1;r=(r+0x26)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=Y[0x3];r2=(t1)&0xffffff;}
{SPILL;f_1035(S);FILL;}
{u32 t1=r0;{u32&r=t1;r=(r+0x30)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{{u32 s=(a>>32)&0xffffff;int n=15;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;}
{u32 t1=r2;{u32&r=t1;r=(r+n2)&0xffffff;}int t2=lim(a),t3=lim(b);X[tox(t1)]=t2;Y[tox(t1)]=t3;}
{int t1=X[0x14];a=0;fz=fe=0;fv=0;r2=(t1)&0xffffff;}
{int t1=X[0x13];r0=(t1)&0xffffff;}
{u32 t1=r2;{u32&r=t1;r=(r+0x6)&0xffffff;}int t2=X[atx(t1)];r4=(t2)&0xffffff;}
{a=0;fz=fe=0;fv=0;n4=(4)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x5b)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{SPILL;f_1024(S);FILL;}
{u32 t1=r4;i64 qt2=lim48(a,0);int t2=(int)(qt2>>24),t3=sx(qt2);r4=(r4+1)&0xffffff;X[tox(t1)]=t2;Y[tox(t1)]=t3;}
{u32 t1=r4;i64 qt2=lim48(b,0);int t2=(int)(qt2>>24),t3=sx(qt2);r4=(r4+1)&0xffffff;X[tox(t1)]=t2;Y[tox(t1)]=t3;}
{u32 t1=r4;i64 qt2=lim48(a,0);int t2=(int)(qt2>>24),t3=sx(qt2);r4=(r4+1)&0xffffff;X[tox(t1)]=t2;Y[tox(t1)]=t3;}
{u32 t1=r4;i64 qt2=lim48(a,0);int t2=(int)(qt2>>24),t3=sx(qt2);r4=(r4+1)&0xffffff;X[tox(t1)]=t2;Y[tox(t1)]=t3;}
{u32 t1=r4;i64 qt2=lim48(b,0);int t2=(int)(qt2>>24),t3=sx(qt2);r4=(r4+n4)&0xffffff;X[tox(t1)]=t2;Y[tox(t1)]=t3;}
{u32 t1=r0;{u32&r=t1;r=(r+0x6f)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{SPILL;f_1024(S);FILL;}
{u32 t1=r4;i64 qt2=lim48(a,0);int t2=(int)(qt2>>24),t3=sx(qt2);r4=(r4+1)&0xffffff;X[tox(t1)]=t2;Y[tox(t1)]=t3;}
{u32 t1=r4;i64 qt2=lim48(b,0);int t2=(int)(qt2>>24),t3=sx(qt2);r4=(r4+1)&0xffffff;X[tox(t1)]=t2;Y[tox(t1)]=t3;}
{u32 t1=r4;i64 qt2=lim48(a,0);int t2=(int)(qt2>>24),t3=sx(qt2);r4=(r4+1)&0xffffff;X[tox(t1)]=t2;Y[tox(t1)]=t3;}
{u32 t1=r4;i64 qt2=lim48(a,0);int t2=(int)(qt2>>24),t3=sx(qt2);r4=(r4+1)&0xffffff;X[tox(t1)]=t2;Y[tox(t1)]=t3;}
{i64 qt1=lim48(b,0);int t1=(int)(qt1>>24),t2=sx(qt1);X[tox(r4)]=t1;Y[tox(r4)]=t2;}
{n4=(4)&0xffffff;}
{u32 t1=r2;{u32&r=t1;r=(r+0x1)&0xffffff;}int t2=X[atx(t1)];r4=(t2)&0xffffff;}
{int t1=sx(r0);b=(i64)(t1)<<32;}
{{u64 q=((i64)196<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{y1=12;}
{a=0;fz=fe=0;fv=0;x0=5755;}
{int t1=sx(r4);r3=(t1)&0xffffff;}
lceb0=4;if(!lceb0)goto Leb5;
Leb2:;{int t1=x0;u32 t2=r4;r4=(r4+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=lim(a);u32 t2=r4;r4=(r4+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=sx(b>>32);u32 t2=r4;r4=(r4+n4)&0xffffff;{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;X[tox(t2)]=t1;} Eeb0:if(--lceb0>0)goto Leb2;
Leb5:;{SPILL;f_1687(S);FILL;}
{n4=(172)&0xffffff;}
{int t1=sx(r2);r4=(t1)&0xffffff;}
{n5=(6)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x8)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{r3=(50432)&0xffffff;}
{int t1=sx(a>>32);n3=(t1)&0xffffff;}
{int t1=Y[0x1];b=0;fz=fe=0;fv=0;r5=(t1)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0xf)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{{u32 s=(b>>32)&0xffffff;int n=7;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
if(fz==0)goto Lec7;
{{u64 q=a;b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;n3=(6)&0xffffff;}
{{u64 q=((i64)12160<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{int t1=sx(b>>32);b=0;fz=fe=0;fv=0;X[tox(r5)]=t1;}
goto Led6;
Lec7:;{{u64 q=((i64)5<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
if((fz<0)!=fv)goto Led6;
{set1(b,63);}
{u32 t1=r0;{u32&r=t1;r=(r+0xe)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{bool c=(x0>>0&1);if(c)goto Lece;}
{set1(b,60);}
Lece:;{n3=(5)&0xffffff;}
{{u32 s=(a>>32)&0xffffff;int n=6;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;}
{{u64 q=((i64)4608<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{u32 t1=r0;{u32&r=t1;r=(r+0x10)&0xffffff;}int t2=X[atx(t1)];y0=t2;}
{u32 t1=r5;{u32&r=t1;r=(r+n5)&0xffffff;}int t2=lim(a),t3=lim(b);b=((i64)y0*y0<<9);fv=0;fz=fe=b;X[tox(t1)]=t2;Y[tox(t1)]=t3;}
{{i64 s=b;int n=4;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{int t1=sx(b>>8);u32 t2=r5;{u32&r=t2;r=(r+0x7)&0xffffff;}X[tox(t2)]=t1;}
Led6:;{r4=(r4+n4)&0xffffff;}
{u32 t1=r3;{u32&r=t1;r=(r+n3)&0xffffff;}int t2=Y[aty(t1)];y0=t2;}
{u32 t1=r0;{u32&r=t1;r=(r+0x28)&0xffffff;}int t2=X[atx(t1)];n3=(t2)&0xffffff;}
{int t1=y0;u32 t2=r4;r4=(r4+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=sx(r5);u32 t2=r4;r4=(r4+1)&0xffffff;X[tox(t2)]=t1;}
{u32 t1=r3;{u32&r=t1;r=(r+n3)&0xffffff;}int t2=Y[aty(t1)];y0=t2;}
{u32 t1=r0;{u32&r=t1;r=(r+0x18)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{u32 t1=r0;{u32&r=t1;r=(r+0x31)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{r5=(50439)&0xffffff;}
{int t1=Y[0x3];fz=fe=b;fv=0;y1=t1;}
if(fz!=0){r3=r5;}
{int t1=sx(a>>32);n3=(t1)&0xffffff;}
{int t1=y0;u32 t2=r4;r4=(r4+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=y1;u32 t2=r4;r4=(r4+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=Y[0x2];b=0;fz=fe=0;fv=0;r5=(t1)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x1f)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{{u32 s=(b>>32)&0xffffff;int n=7;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
if(fz==0)goto Leef;
{{u64 q=a;b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;n3=(6)&0xffffff;}
{{u64 q=((i64)12160<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{int t1=sx(b>>32);b=0;fz=fe=0;fv=0;X[tox(r5)]=t1;}
goto Lefe;
Leef:;{{u64 q=((i64)5<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
if((fz<0)!=fv)goto Lefe;
{set1(b,63);}
{u32 t1=r0;{u32&r=t1;r=(r+0x1e)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{bool c=(x0>>0&1);if(c)goto Lef6;}
{set1(b,60);}
Lef6:;{n3=(5)&0xffffff;}
{{u32 s=(a>>32)&0xffffff;int n=6;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;}
{{u64 q=((i64)4608<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{u32 t1=r0;{u32&r=t1;r=(r+0x20)&0xffffff;}int t2=X[atx(t1)];y0=t2;}
{u32 t1=r5;{u32&r=t1;r=(r+n5)&0xffffff;}int t2=lim(a),t3=lim(b);b=((i64)y0*y0<<9);fv=0;fz=fe=b;X[tox(t1)]=t2;Y[tox(t1)]=t3;}
{{i64 s=b;int n=4;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{int t1=sx(b>>8);u32 t2=r5;{u32&r=t2;r=(r+0x7)&0xffffff;}X[tox(t2)]=t1;}
Lefe:;{u32 t1=r3;{u32&r=t1;r=(r+n3)&0xffffff;}int t2=Y[aty(t1)];y0=t2;}
{r3=(50478)&0xffffff;}
{int t1=Y[0x0];n3=(t1)&0xffffff;}
{int t1=y0;u32 t2=r4;r4=(r4+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=sx(r5);u32 t2=r4;r4=(r4+1)&0xffffff;X[tox(t2)]=t1;}
{u32 t1=r3;{u32&r=t1;r=(r+n3)&0xffffff;}int t2=Y[aty(t1)];y0=t2;}
{int t1=y0;u32 t2=r4;r4=(r4+1)&0xffffff;X[tox(t2)]=t1;}
{r3=(50446)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x4d)&0xffffff;}int t2=X[atx(t1)];n3=(t2)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x5c)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{u32 t1=r0;{u32&r=t1;r=(r+0x5b)&0xffffff;}int t2=X[atx(t1)];x1=t2;}
{a=((i64)x1*x0<<9);fv=0;fz=fe=a;r5=(50459)&0xffffff;}
if(fz!=0){r3=r5;}
{x0=864;}
{u32 t1=r2;{u32&r=t1;r=(r+0x7)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{{i64 s=b;int n=4;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{u32 t1=r3;{u32&r=t1;r=(r+n3)&0xffffff;}int t2=Y[aty(t1)];{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;y0=t2;}
{int t1=y0;u32 t2=r4;r4=(r4+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=sx(b>>32);u32 t2=r4;r4=(r4+1)&0xffffff;X[tox(t2)]=t1;}
{u32 t1=r0;{u32&r=t1;r=(r+0x52)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{set1(a,(int)(a>>32)&(15));fz=sx(a>>32);fv=0;}
{{u64 q=((i64)12086<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{int t1=sx(a>>32);r3=(t1)&0xffffff;}
{int t1=X[atx(r3)];set1(a,t1);}
{int t1=sx(a>>32);u32 t2=r4;r4=(r4+1)&0xffffff;X[tox(t2)]=t1;}
{r3=(50446)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x61)&0xffffff;}int t2=X[atx(t1)];n3=(t2)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x70)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{u32 t1=r0;{u32&r=t1;r=(r+0x6f)&0xffffff;}int t2=X[atx(t1)];x1=t2;}
{a=((i64)x1*x0<<9);fv=0;fz=fe=a;r5=(50459)&0xffffff;}
if(fz!=0){r3=r5;}
{{u64 q=((i64)8<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{a=(i64)(1408)<<32;}
{u32 t1=r3;{u32&r=t1;r=(r+n3)&0xffffff;}int t2=Y[aty(t1)];y0=t2;}
{int t1=y0;u32 t2=r4;r4=(r4+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=sx(b>>32);u32 t2=r4;r4=(r4+1)&0xffffff;X[tox(t2)]=t1;}
{u32 t1=r0;{u32&r=t1;r=(r+0x75)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{fz=fe=b;fv=0;set1(b,16);}
if(fz==0){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r0;{u32&r=t1;r=(r+0xd3)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{int t1=sx(a>>32);u32 t2=r4;r4=(r4+1)&0xffffff;a=0;fz=fe=0;fv=0;X[tox(t2)]=t1;}
{u32 t1=r0;{u32&r=t1;r=(r+0x66)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{set1(a,(int)(a>>32)&(15));fz=sx(a>>32);fv=0;}
{{u64 q=((i64)12086<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{int t1=sx(a>>32);r3=(t1)&0xffffff;}
{int t1=X[atx(r3)];set1(a,t1);}
{int t1=sx(a>>32);u32 t2=r4;r4=(r4+1)&0xffffff;a=0;fz=fe=0;fv=0;X[tox(t2)]=t1;}
{fz=fe=b;fv=0;x0=1933;}
{int t1=X[0x1];b=(i64)(t1)<<32;}
{int t1=lim(a);u32 t2=r4;r4=(r4+1)&0xffffff;X[tox(t2)]=t1;}
{a=(i64)(1933)<<32;}
{{u64 q=((i64)3<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz!=0&&(fz<0)==fv))goto Lf4c;
{{u32 s=(b>>32)&0xffffff;int n=5;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{{u64 q=((i64)1440<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
goto Lf50;
Lf4c:;{a=(i64)(1582)<<32;}
{set1(b,1568);}
Lf50:;{int t1=sx(a>>32);u32 t2=r4;r4=(r4+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=sx(b>>32);u32 t2=r4;r4=(r4+1)&0xffffff;b=0;fz=fe=0;fv=0;X[tox(t2)]=t1;}
{u32 t1=r0;{u32&r=t1;r=(r+0x91)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{{i64 s=a;int n=16;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{u32 t1=r0;{u32&r=t1;r=(r+0x45)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{{i64 s=b;int n=16;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{int t1=sx(a>>32);u32 t2=r0;{u32&r=t2;r=(r+0x195)&0xffffff;}X[tox(t2)]=t1;}
{int t1=sx(a>>32);u32 t2=r4;r4=(r4+1)&0xffffff;a=0;fz=fe=0;fv=0;X[tox(t2)]=t1;}
{int t1=lim(b);u32 t2=r4;r4=(r4+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=lim(a);u32 t2=r4;r4=(r4+1)&0xffffff;a=((i64)x1<<32);X[tox(t2)]=t1;}
{x0=1392;}
{set1(b,1);}
{int t1=x0;u32 t2=r4;r4=(r4+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=sx(b>>32);u32 t2=r4;r4=(r4+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r4;r4=(r4+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=sx(b>>32);u32 t2=r4;r4=(r4+1)&0xffffff;X[tox(t2)]=t1;}
{SPILL;f_1096(S);FILL;}
{int t1=sx(r0);n0=(t1)&0xffffff;}
{int t1=sx(r2);n1=(t1)&0xffffff;}
{u32 t1=r2;{u32&r=t1;r=(r+0x3)&0xffffff;}int t2=X[atx(t1)];r1=(t2)&0xffffff;}
{r0=(261)&0xffffff;}
{n5=(50482)&0xffffff;}
{int t1=sx(r1);r2=(t1)&0xffffff;}
{r3=(50610)&0xffffff;}
{r0=(r0+n0)&0xffffff;}
{r7=(0)&0xffffff;}
{r1=(r1+1)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;a=0;fz=fe=0;fv=0;x1=t2;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;b=((i64)x1<<32);n6=(t2)&0xffffff;}
{int t1=lim(a);X[0x9]=t1;}
{r6=(50641)&0xffffff;}
lcf79=16;if(!lcf79)goto Lf94;
Lf7b:;{int t1=x1;n3=(t1)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;fz=fe=b;fv=0;a=(i64)(t2)<<32;}
{u32 t1=r6;{u32&r=t1;r=(r+n6)&0xffffff;}int t2=Y[aty(t1)];b=(i64)(t2)<<32;}
if(fz==0)goto Lf92;
{int t1=sx(a>>32);r5=(t1)&0xffffff;}
{{u64 q=((i64)64<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0)goto Lf92;
{u32 t1=r3;{u32&r=t1;r=(r+n3)&0xffffff;}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{int v=sx(a>>32);fc=v>>23&1;set1(a,sx(v&~0x800000));}
{int t1=X[0x14];x0=t1;}
if(fc){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
{int t1=sx(n0);x0=t1;}
{int v=sx(a>>32);fc=v>>22&1;set1(a,sx(v&~0x400000));}
if(fc){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r5;{u32&r=t1;r=(r+n5)&0xffffff;}int t2=Y[aty(t1)];x0=t2;}
{int t1=sx(a>>32);u32 t2=r1;r1=(r1+1)&0xffffff;a=b;X[tox(t2)]=t1;}
{set1(b,(int)(b>>32)&(127));fz=sx(b>>32);fv=0;}
{int t1=X[0x9];y0=t1;}
{int t1=sx(b>>32);u32 t2=r1;r1=(r1+1)&0xffffff;set1(a,(int)(a>>32)|(y0));fz=sx(a>>32);fv=0;X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r1;u32 t3=r7;int t4=Y[aty(t3)];r1=(r1+1)&0xffffff;r7=(r7+1)&0xffffff;X[tox(t2)]=t1;y0=t4;}
{int t1=sx(a>>32);X[0x9]=t1;}
Lf92:;{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;x1=t2;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;b=((i64)x1<<32);n6=(t2)&0xffffff;} Ef79:if(--lcf79>0)goto Lf7b;
Lf94:;{r4=(9206)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+1)&0xffffff;r0=(t2)&0xffffff;}
{r0=(r0+n0)&0xffffff;}
lcf98=9;if(!lcf98)goto Lfb0;
Lf9a:;{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;x1=t2;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+1)&0xffffff;b=((i64)x1<<32);x0=t2;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;fz=fe=b;fv=0;a=(i64)(t2)<<32;}
if(fz==0)goto Lfae;
{int t1=x1;n3=(t1)&0xffffff;}
{int t1=sx(a>>32);b=((i64)x0<<32);r5=(t1)&0xffffff;}
{{u64 q=((i64)64<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0)goto Lfae;
{u32 t1=r3;{u32&r=t1;r=(r+n3)&0xffffff;}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{int v=sx(a>>32);fc=v>>23&1;set1(a,sx(v&~0x800000));}
{int t1=X[0x14];x0=t1;}
if(fc){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
{int t1=sx(n0);x0=t1;}
{int v=sx(a>>32);fc=v>>22&1;set1(a,sx(v&~0x400000));}
if(fc){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r5;{u32&r=t1;r=(r+n5)&0xffffff;}int t2=Y[aty(t1)];x0=t2;}
{int t1=sx(a>>32);u32 t2=r1;r1=(r1+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=sx(b>>32);u32 t2=r1;r1=(r1+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r1;u32 t3=r7;int t4=Y[aty(t3)];r1=(r1+1)&0xffffff;r7=(r7+1)&0xffffff;X[tox(t2)]=t1;y0=t4;}
Lfae:;{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+1)&0xffffff;b=0;fz=fe=0;fv=0;r0=(t2)&0xffffff;}
{r0=(r0+n0)&0xffffff;} Ef98:if(--lcf98>0)goto Lf9a;
Lfb0:;{int t1=X[0x14];r6=(t1)&0xffffff;}
{r0=(88)&0xffffff;}
{int t1=X[0x14];y0=t1;}
{n3=(24)&0xffffff;}
{u32 t1=r6;{u32&r=t1;r=(r+0xb)&0xffffff;}int t2=X[atx(t1)];x1=t2;}
{SPILL;f_1012(S);FILL;}
{r0=(108)&0xffffff;}
{n3=(29)&0xffffff;}
{SPILL;f_1012(S);FILL;}
{int t1=sx(r7);X[tox(r2)]=t1;}
{int t1=X[0x14];r3=(t1)&0xffffff;}
{n3=(246)&0xffffff;}
{r0=(245)&0xffffff;}
{n2=(50610)&0xffffff;}
{n5=(5627)&0xffffff;}
{r3=(r3+n3)&0xffffff;}
{r0=(r0+n0)&0xffffff;}
{int t1=X[0x14];x0=t1;}
{int t1=sx(n2);n4=(t1)&0xffffff;}
{n3=(2)&0xffffff;}
lcfc8=4;if(!lcfc8)goto Lfee;
Lfca:;{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;r2=(t2)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;r4=(t2)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;b=0;fz=fe=0;fv=0;r5=(t2)&0xffffff;}
{u32 t1=r2;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r2=(r2+n2)&0xffffff;r4=(r4+n4)&0xffffff;b=0;fz=fe=0;fv=0;x1=t2;a=(i64)(t4)<<32;}
{int t1=sx(n0);b=0;fz=fe=0;fv=0;x1=t1;}
{u32 t1=r5;{u32&r=t1;r=(r+n5)&0xffffff;}int t2=Y[aty(t1)];r5=(t2)&0xffffff;}
{int t1=Y[aty(r2)];a=0;fz=fe=0;fv=0;y0=t1;}
{int v=y0;fc=v>>23&1;y0=sx(v&~0x800000);}
if(fc){b=((i64)x0<<32);}
{int v=y0;fc=v>>22&1;y0=sx(v&~0x400000);}
if(fc){b=((i64)x1<<32);}
{int t1=Y[aty(r4)];{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;y0=t1;}
{int v=y0;fc=v>>23&1;y0=sx(v&~0x800000);}
if(fc){a=((i64)x0<<32);}
{int t1=sx(b>>32);u32 t2=r3;r3=(r3+n3)&0xffffff;X[tox(t2)]=t1;}
{int t1=sx(r5);u32 t2=r3;r3=(r3+1)&0xffffff;X[tox(t2)]=t1;}
{int v=y0;fc=v>>22&1;y0=sx(v&~0x400000);}
if(fc){a=((i64)x1<<32);}
{int t1=sx(r3);{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;y0=t1;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;b=(i64)(t2)<<32;}
if(fz==0){a=((i64)y0<<32);}
{{u64 q=((i64)64<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{int t1=sx(a>>32);a=0;fz=fe=0;fv=0;y0=t1;}
{bool c=(sx(b>>32)>>0&1)==0;if(c)goto Lfea;}
{int t1=sx(r5);a=(i64)(t1)<<32;}
{{u64 q=((i64)4756<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)!=fv)goto Lfea;
{{u64 q=((i64)1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{fc=(u64)b<256;fv=0;b-=256;fz=fe=b;}
Lfea:;{{i64 s=b;int n=17;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{int t1=sx(b>>32);u32 t2=r3;r3=(r3-n3)&0xffffff;X[tox(t2)]=t1;}
{int t1=y0;u32 t2=r3;r3=(r3+n3)&0xffffff;X[tox(t2)]=t1;}
{r3=(r3+1)&0xffffff;} Efc8:if(--lcfc8>0)goto Lfca;
Lfee:;{int t1=sx(n0);r0=(t1)&0xffffff;}
{r1=(162)&0xffffff;}
{int t1=sx(n0);r4=(t1)&0xffffff;}
{n4=(261)&0xffffff;}
{int t1=X[0x9];a=(i64)(t1)<<32;}
{r1=(r1+n1)&0xffffff;}
{r7=(0)&0xffffff;}
{{u32 s=(a>>32)&0xffffff;int n=8;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;}
{r4=(r4+n4)&0xffffff;fz=fe=a;fv=0;}
{int t1=sx(r1);r5=(t1)&0xffffff;}
if(fz==0)goto L1010;
{b=a;n4=(2)&0xffffff;}
{r6=(50641)&0xffffff;}
{int t1=sx(n1);x0=t1;}
{int t1=sx(n0);x1=t1;}
{r3=(50610)&0xffffff;}
{r1=(r1+1)&0xffffff;}
L1002:;{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+1)&0xffffff;n3=(t2)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+n4)&0xffffff;n6=(t2)&0xffffff;}
{u32 t1=r3;{u32&r=t1;r=(r+n3)&0xffffff;}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{int v=sx(a>>32);fc=v>>23&1;set1(a,sx(v&~0x800000));}
if(fc){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
{int v=sx(a>>32);fc=v>>22&1;set1(a,sx(v&~0x400000));}
if(fc){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r6;{u32&r=t1;r=(r+n6)&0xffffff;}int t2=Y[aty(t1)];y1=t2;}
{int t1=sx(a>>32);a=((i64)y1<<32);y1=t1;}
{set1(a,(int)(a>>32)&(127));fz=sx(a>>32);fv=0;}
{int t1=lim(a);u32 t2=r1;u32 t3=r7;int t4=Y[aty(t3)];r1=(r1+1)&0xffffff;r7=(r7+1)&0xffffff;{u32 s=(b>>32)&0xffffff;int n=1;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;X[tox(t2)]=t1;a=(i64)(t4)<<32;}
{int t1=y1;u32 t2=r1;r1=(r1+1)&0xffffff;X[tox(t2)]=t1;}
if(fz!=0)goto L1002;
L1010:;{int t1=sx(r7);X[tox(r5)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r6=r6;S.r7=r7;S.n0=n0;S.n1=n1;S.n2=n2;S.n3=n3;S.n4=n4;S.n5=n5;S.n6=n6;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m6=m6;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r6=S.r6;r7=S.r7;n0=S.n0;n1=S.n1;n2=S.n2;n3=S.n3;n4=S.n4;n5=S.n5;n6=S.n6;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m6=S.m6;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_eba(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r6=S.r6;u32 r7=S.r7;u32 n0=S.n0;u32 n1=S.n1;u32 n2=S.n2;u32 n3=S.n3;u32 n4=S.n4;u32 n5=S.n5;u32 n6=S.n6;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m6=S.m6;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lcf79=0;int lcf98=0;int lcfc8=0;
{u32 t1=r0;{u32&r=t1;r=(r+0x8)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{r3=(50432)&0xffffff;}
{int t1=sx(a>>32);n3=(t1)&0xffffff;}
{int t1=Y[0x1];b=0;fz=fe=0;fv=0;r5=(t1)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0xf)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{{u32 s=(b>>32)&0xffffff;int n=7;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
if(fz==0)goto Lec7;
{{u64 q=a;b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;n3=(6)&0xffffff;}
{{u64 q=((i64)12160<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{int t1=sx(b>>32);b=0;fz=fe=0;fv=0;X[tox(r5)]=t1;}
goto Led6;
Lec7:;{{u64 q=((i64)5<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
if((fz<0)!=fv)goto Led6;
{set1(b,63);}
{u32 t1=r0;{u32&r=t1;r=(r+0xe)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{bool c=(x0>>0&1);if(c)goto Lece;}
{set1(b,60);}
Lece:;{n3=(5)&0xffffff;}
{{u32 s=(a>>32)&0xffffff;int n=6;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;}
{{u64 q=((i64)4608<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{u32 t1=r0;{u32&r=t1;r=(r+0x10)&0xffffff;}int t2=X[atx(t1)];y0=t2;}
{u32 t1=r5;{u32&r=t1;r=(r+n5)&0xffffff;}int t2=lim(a),t3=lim(b);b=((i64)y0*y0<<9);fv=0;fz=fe=b;X[tox(t1)]=t2;Y[tox(t1)]=t3;}
{{i64 s=b;int n=4;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{int t1=sx(b>>8);u32 t2=r5;{u32&r=t2;r=(r+0x7)&0xffffff;}X[tox(t2)]=t1;}
Led6:;{r4=(r4+n4)&0xffffff;}
{u32 t1=r3;{u32&r=t1;r=(r+n3)&0xffffff;}int t2=Y[aty(t1)];y0=t2;}
{u32 t1=r0;{u32&r=t1;r=(r+0x28)&0xffffff;}int t2=X[atx(t1)];n3=(t2)&0xffffff;}
{int t1=y0;u32 t2=r4;r4=(r4+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=sx(r5);u32 t2=r4;r4=(r4+1)&0xffffff;X[tox(t2)]=t1;}
{u32 t1=r3;{u32&r=t1;r=(r+n3)&0xffffff;}int t2=Y[aty(t1)];y0=t2;}
{u32 t1=r0;{u32&r=t1;r=(r+0x18)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{u32 t1=r0;{u32&r=t1;r=(r+0x31)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{r5=(50439)&0xffffff;}
{int t1=Y[0x3];fz=fe=b;fv=0;y1=t1;}
if(fz!=0){r3=r5;}
{int t1=sx(a>>32);n3=(t1)&0xffffff;}
{int t1=y0;u32 t2=r4;r4=(r4+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=y1;u32 t2=r4;r4=(r4+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=Y[0x2];b=0;fz=fe=0;fv=0;r5=(t1)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x1f)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{{u32 s=(b>>32)&0xffffff;int n=7;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
if(fz==0)goto Leef;
{{u64 q=a;b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;n3=(6)&0xffffff;}
{{u64 q=((i64)12160<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{int t1=sx(b>>32);b=0;fz=fe=0;fv=0;X[tox(r5)]=t1;}
goto Lefe;
Leef:;{{u64 q=((i64)5<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
if((fz<0)!=fv)goto Lefe;
{set1(b,63);}
{u32 t1=r0;{u32&r=t1;r=(r+0x1e)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{bool c=(x0>>0&1);if(c)goto Lef6;}
{set1(b,60);}
Lef6:;{n3=(5)&0xffffff;}
{{u32 s=(a>>32)&0xffffff;int n=6;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;}
{{u64 q=((i64)4608<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{u32 t1=r0;{u32&r=t1;r=(r+0x20)&0xffffff;}int t2=X[atx(t1)];y0=t2;}
{u32 t1=r5;{u32&r=t1;r=(r+n5)&0xffffff;}int t2=lim(a),t3=lim(b);b=((i64)y0*y0<<9);fv=0;fz=fe=b;X[tox(t1)]=t2;Y[tox(t1)]=t3;}
{{i64 s=b;int n=4;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{int t1=sx(b>>8);u32 t2=r5;{u32&r=t2;r=(r+0x7)&0xffffff;}X[tox(t2)]=t1;}
Lefe:;{u32 t1=r3;{u32&r=t1;r=(r+n3)&0xffffff;}int t2=Y[aty(t1)];y0=t2;}
{r3=(50478)&0xffffff;}
{int t1=Y[0x0];n3=(t1)&0xffffff;}
{int t1=y0;u32 t2=r4;r4=(r4+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=sx(r5);u32 t2=r4;r4=(r4+1)&0xffffff;X[tox(t2)]=t1;}
{u32 t1=r3;{u32&r=t1;r=(r+n3)&0xffffff;}int t2=Y[aty(t1)];y0=t2;}
{int t1=y0;u32 t2=r4;r4=(r4+1)&0xffffff;X[tox(t2)]=t1;}
{r3=(50446)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x4d)&0xffffff;}int t2=X[atx(t1)];n3=(t2)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x5c)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{u32 t1=r0;{u32&r=t1;r=(r+0x5b)&0xffffff;}int t2=X[atx(t1)];x1=t2;}
{a=((i64)x1*x0<<9);fv=0;fz=fe=a;r5=(50459)&0xffffff;}
if(fz!=0){r3=r5;}
{x0=864;}
{u32 t1=r2;{u32&r=t1;r=(r+0x7)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{{i64 s=b;int n=4;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{u32 t1=r3;{u32&r=t1;r=(r+n3)&0xffffff;}int t2=Y[aty(t1)];{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;y0=t2;}
{int t1=y0;u32 t2=r4;r4=(r4+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=sx(b>>32);u32 t2=r4;r4=(r4+1)&0xffffff;X[tox(t2)]=t1;}
{u32 t1=r0;{u32&r=t1;r=(r+0x52)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{set1(a,(int)(a>>32)&(15));fz=sx(a>>32);fv=0;}
{{u64 q=((i64)12086<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{int t1=sx(a>>32);r3=(t1)&0xffffff;}
{int t1=X[atx(r3)];set1(a,t1);}
{int t1=sx(a>>32);u32 t2=r4;r4=(r4+1)&0xffffff;X[tox(t2)]=t1;}
{r3=(50446)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x61)&0xffffff;}int t2=X[atx(t1)];n3=(t2)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x70)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{u32 t1=r0;{u32&r=t1;r=(r+0x6f)&0xffffff;}int t2=X[atx(t1)];x1=t2;}
{a=((i64)x1*x0<<9);fv=0;fz=fe=a;r5=(50459)&0xffffff;}
if(fz!=0){r3=r5;}
{{u64 q=((i64)8<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{a=(i64)(1408)<<32;}
{u32 t1=r3;{u32&r=t1;r=(r+n3)&0xffffff;}int t2=Y[aty(t1)];y0=t2;}
{int t1=y0;u32 t2=r4;r4=(r4+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=sx(b>>32);u32 t2=r4;r4=(r4+1)&0xffffff;X[tox(t2)]=t1;}
{u32 t1=r0;{u32&r=t1;r=(r+0x75)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{fz=fe=b;fv=0;set1(b,16);}
if(fz==0){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r0;{u32&r=t1;r=(r+0xd3)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{int t1=sx(a>>32);u32 t2=r4;r4=(r4+1)&0xffffff;a=0;fz=fe=0;fv=0;X[tox(t2)]=t1;}
{u32 t1=r0;{u32&r=t1;r=(r+0x66)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{set1(a,(int)(a>>32)&(15));fz=sx(a>>32);fv=0;}
{{u64 q=((i64)12086<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{int t1=sx(a>>32);r3=(t1)&0xffffff;}
{int t1=X[atx(r3)];set1(a,t1);}
{int t1=sx(a>>32);u32 t2=r4;r4=(r4+1)&0xffffff;a=0;fz=fe=0;fv=0;X[tox(t2)]=t1;}
{fz=fe=b;fv=0;x0=1933;}
{int t1=X[0x1];b=(i64)(t1)<<32;}
{int t1=lim(a);u32 t2=r4;r4=(r4+1)&0xffffff;X[tox(t2)]=t1;}
{a=(i64)(1933)<<32;}
{{u64 q=((i64)3<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz!=0&&(fz<0)==fv))goto Lf4c;
{{u32 s=(b>>32)&0xffffff;int n=5;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{{u64 q=((i64)1440<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
goto Lf50;
Lf4c:;{a=(i64)(1582)<<32;}
{set1(b,1568);}
Lf50:;{int t1=sx(a>>32);u32 t2=r4;r4=(r4+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=sx(b>>32);u32 t2=r4;r4=(r4+1)&0xffffff;b=0;fz=fe=0;fv=0;X[tox(t2)]=t1;}
{u32 t1=r0;{u32&r=t1;r=(r+0x91)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{{i64 s=a;int n=16;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{u32 t1=r0;{u32&r=t1;r=(r+0x45)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{{i64 s=b;int n=16;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{int t1=sx(a>>32);u32 t2=r0;{u32&r=t2;r=(r+0x195)&0xffffff;}X[tox(t2)]=t1;}
{int t1=sx(a>>32);u32 t2=r4;r4=(r4+1)&0xffffff;a=0;fz=fe=0;fv=0;X[tox(t2)]=t1;}
{int t1=lim(b);u32 t2=r4;r4=(r4+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=lim(a);u32 t2=r4;r4=(r4+1)&0xffffff;a=((i64)x1<<32);X[tox(t2)]=t1;}
{x0=1392;}
{set1(b,1);}
{int t1=x0;u32 t2=r4;r4=(r4+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=sx(b>>32);u32 t2=r4;r4=(r4+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r4;r4=(r4+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=sx(b>>32);u32 t2=r4;r4=(r4+1)&0xffffff;X[tox(t2)]=t1;}
{SPILL;f_1096(S);FILL;}
{int t1=sx(r0);n0=(t1)&0xffffff;}
{int t1=sx(r2);n1=(t1)&0xffffff;}
{u32 t1=r2;{u32&r=t1;r=(r+0x3)&0xffffff;}int t2=X[atx(t1)];r1=(t2)&0xffffff;}
{r0=(261)&0xffffff;}
{n5=(50482)&0xffffff;}
{int t1=sx(r1);r2=(t1)&0xffffff;}
{r3=(50610)&0xffffff;}
{r0=(r0+n0)&0xffffff;}
{r7=(0)&0xffffff;}
{r1=(r1+1)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;a=0;fz=fe=0;fv=0;x1=t2;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;b=((i64)x1<<32);n6=(t2)&0xffffff;}
{int t1=lim(a);X[0x9]=t1;}
{r6=(50641)&0xffffff;}
lcf79=16;if(!lcf79)goto Lf94;
Lf7b:;{int t1=x1;n3=(t1)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;fz=fe=b;fv=0;a=(i64)(t2)<<32;}
{u32 t1=r6;{u32&r=t1;r=(r+n6)&0xffffff;}int t2=Y[aty(t1)];b=(i64)(t2)<<32;}
if(fz==0)goto Lf92;
{int t1=sx(a>>32);r5=(t1)&0xffffff;}
{{u64 q=((i64)64<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0)goto Lf92;
{u32 t1=r3;{u32&r=t1;r=(r+n3)&0xffffff;}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{int v=sx(a>>32);fc=v>>23&1;set1(a,sx(v&~0x800000));}
{int t1=X[0x14];x0=t1;}
if(fc){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
{int t1=sx(n0);x0=t1;}
{int v=sx(a>>32);fc=v>>22&1;set1(a,sx(v&~0x400000));}
if(fc){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r5;{u32&r=t1;r=(r+n5)&0xffffff;}int t2=Y[aty(t1)];x0=t2;}
{int t1=sx(a>>32);u32 t2=r1;r1=(r1+1)&0xffffff;a=b;X[tox(t2)]=t1;}
{set1(b,(int)(b>>32)&(127));fz=sx(b>>32);fv=0;}
{int t1=X[0x9];y0=t1;}
{int t1=sx(b>>32);u32 t2=r1;r1=(r1+1)&0xffffff;set1(a,(int)(a>>32)|(y0));fz=sx(a>>32);fv=0;X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r1;u32 t3=r7;int t4=Y[aty(t3)];r1=(r1+1)&0xffffff;r7=(r7+1)&0xffffff;X[tox(t2)]=t1;y0=t4;}
{int t1=sx(a>>32);X[0x9]=t1;}
Lf92:;{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;x1=t2;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;b=((i64)x1<<32);n6=(t2)&0xffffff;} Ef79:if(--lcf79>0)goto Lf7b;
Lf94:;{r4=(9206)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+1)&0xffffff;r0=(t2)&0xffffff;}
{r0=(r0+n0)&0xffffff;}
lcf98=9;if(!lcf98)goto Lfb0;
Lf9a:;{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;x1=t2;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+1)&0xffffff;b=((i64)x1<<32);x0=t2;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;fz=fe=b;fv=0;a=(i64)(t2)<<32;}
if(fz==0)goto Lfae;
{int t1=x1;n3=(t1)&0xffffff;}
{int t1=sx(a>>32);b=((i64)x0<<32);r5=(t1)&0xffffff;}
{{u64 q=((i64)64<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0)goto Lfae;
{u32 t1=r3;{u32&r=t1;r=(r+n3)&0xffffff;}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{int v=sx(a>>32);fc=v>>23&1;set1(a,sx(v&~0x800000));}
{int t1=X[0x14];x0=t1;}
if(fc){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
{int t1=sx(n0);x0=t1;}
{int v=sx(a>>32);fc=v>>22&1;set1(a,sx(v&~0x400000));}
if(fc){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r5;{u32&r=t1;r=(r+n5)&0xffffff;}int t2=Y[aty(t1)];x0=t2;}
{int t1=sx(a>>32);u32 t2=r1;r1=(r1+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=sx(b>>32);u32 t2=r1;r1=(r1+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r1;u32 t3=r7;int t4=Y[aty(t3)];r1=(r1+1)&0xffffff;r7=(r7+1)&0xffffff;X[tox(t2)]=t1;y0=t4;}
Lfae:;{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+1)&0xffffff;b=0;fz=fe=0;fv=0;r0=(t2)&0xffffff;}
{r0=(r0+n0)&0xffffff;} Ef98:if(--lcf98>0)goto Lf9a;
Lfb0:;{int t1=X[0x14];r6=(t1)&0xffffff;}
{r0=(88)&0xffffff;}
{int t1=X[0x14];y0=t1;}
{n3=(24)&0xffffff;}
{u32 t1=r6;{u32&r=t1;r=(r+0xb)&0xffffff;}int t2=X[atx(t1)];x1=t2;}
{SPILL;f_1012(S);FILL;}
{r0=(108)&0xffffff;}
{n3=(29)&0xffffff;}
{SPILL;f_1012(S);FILL;}
{int t1=sx(r7);X[tox(r2)]=t1;}
{int t1=X[0x14];r3=(t1)&0xffffff;}
{n3=(246)&0xffffff;}
{r0=(245)&0xffffff;}
{n2=(50610)&0xffffff;}
{n5=(5627)&0xffffff;}
{r3=(r3+n3)&0xffffff;}
{r0=(r0+n0)&0xffffff;}
{int t1=X[0x14];x0=t1;}
{int t1=sx(n2);n4=(t1)&0xffffff;}
{n3=(2)&0xffffff;}
lcfc8=4;if(!lcfc8)goto Lfee;
Lfca:;{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;r2=(t2)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;r4=(t2)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;b=0;fz=fe=0;fv=0;r5=(t2)&0xffffff;}
{u32 t1=r2;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r2=(r2+n2)&0xffffff;r4=(r4+n4)&0xffffff;b=0;fz=fe=0;fv=0;x1=t2;a=(i64)(t4)<<32;}
{int t1=sx(n0);b=0;fz=fe=0;fv=0;x1=t1;}
{u32 t1=r5;{u32&r=t1;r=(r+n5)&0xffffff;}int t2=Y[aty(t1)];r5=(t2)&0xffffff;}
{int t1=Y[aty(r2)];a=0;fz=fe=0;fv=0;y0=t1;}
{int v=y0;fc=v>>23&1;y0=sx(v&~0x800000);}
if(fc){b=((i64)x0<<32);}
{int v=y0;fc=v>>22&1;y0=sx(v&~0x400000);}
if(fc){b=((i64)x1<<32);}
{int t1=Y[aty(r4)];{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;y0=t1;}
{int v=y0;fc=v>>23&1;y0=sx(v&~0x800000);}
if(fc){a=((i64)x0<<32);}
{int t1=sx(b>>32);u32 t2=r3;r3=(r3+n3)&0xffffff;X[tox(t2)]=t1;}
{int t1=sx(r5);u32 t2=r3;r3=(r3+1)&0xffffff;X[tox(t2)]=t1;}
{int v=y0;fc=v>>22&1;y0=sx(v&~0x400000);}
if(fc){a=((i64)x1<<32);}
{int t1=sx(r3);{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;y0=t1;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;b=(i64)(t2)<<32;}
if(fz==0){a=((i64)y0<<32);}
{{u64 q=((i64)64<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{int t1=sx(a>>32);a=0;fz=fe=0;fv=0;y0=t1;}
{bool c=(sx(b>>32)>>0&1)==0;if(c)goto Lfea;}
{int t1=sx(r5);a=(i64)(t1)<<32;}
{{u64 q=((i64)4756<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)!=fv)goto Lfea;
{{u64 q=((i64)1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{fc=(u64)b<256;fv=0;b-=256;fz=fe=b;}
Lfea:;{{i64 s=b;int n=17;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{int t1=sx(b>>32);u32 t2=r3;r3=(r3-n3)&0xffffff;X[tox(t2)]=t1;}
{int t1=y0;u32 t2=r3;r3=(r3+n3)&0xffffff;X[tox(t2)]=t1;}
{r3=(r3+1)&0xffffff;} Efc8:if(--lcfc8>0)goto Lfca;
Lfee:;{int t1=sx(n0);r0=(t1)&0xffffff;}
{r1=(162)&0xffffff;}
{int t1=sx(n0);r4=(t1)&0xffffff;}
{n4=(261)&0xffffff;}
{int t1=X[0x9];a=(i64)(t1)<<32;}
{r1=(r1+n1)&0xffffff;}
{r7=(0)&0xffffff;}
{{u32 s=(a>>32)&0xffffff;int n=8;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;}
{r4=(r4+n4)&0xffffff;fz=fe=a;fv=0;}
{int t1=sx(r1);r5=(t1)&0xffffff;}
if(fz==0)goto L1010;
{b=a;n4=(2)&0xffffff;}
{r6=(50641)&0xffffff;}
{int t1=sx(n1);x0=t1;}
{int t1=sx(n0);x1=t1;}
{r3=(50610)&0xffffff;}
{r1=(r1+1)&0xffffff;}
L1002:;{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+1)&0xffffff;n3=(t2)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+n4)&0xffffff;n6=(t2)&0xffffff;}
{u32 t1=r3;{u32&r=t1;r=(r+n3)&0xffffff;}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{int v=sx(a>>32);fc=v>>23&1;set1(a,sx(v&~0x800000));}
if(fc){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
{int v=sx(a>>32);fc=v>>22&1;set1(a,sx(v&~0x400000));}
if(fc){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r6;{u32&r=t1;r=(r+n6)&0xffffff;}int t2=Y[aty(t1)];y1=t2;}
{int t1=sx(a>>32);a=((i64)y1<<32);y1=t1;}
{set1(a,(int)(a>>32)&(127));fz=sx(a>>32);fv=0;}
{int t1=lim(a);u32 t2=r1;u32 t3=r7;int t4=Y[aty(t3)];r1=(r1+1)&0xffffff;r7=(r7+1)&0xffffff;{u32 s=(b>>32)&0xffffff;int n=1;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;X[tox(t2)]=t1;a=(i64)(t4)<<32;}
{int t1=y1;u32 t2=r1;r1=(r1+1)&0xffffff;X[tox(t2)]=t1;}
if(fz!=0)goto L1002;
L1010:;{int t1=sx(r7);X[tox(r5)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r6=r6;S.r7=r7;S.n0=n0;S.n1=n1;S.n2=n2;S.n3=n3;S.n4=n4;S.n5=n5;S.n6=n6;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m6=m6;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r6=S.r6;r7=S.r7;n0=S.n0;n1=S.n1;n2=S.n2;n3=S.n3;n4=S.n4;n5=S.n5;n6=S.n6;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m6=S.m6;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_f66(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r6=S.r6;u32 r7=S.r7;u32 n0=S.n0;u32 n1=S.n1;u32 n2=S.n2;u32 n3=S.n3;u32 n4=S.n4;u32 n5=S.n5;u32 n6=S.n6;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m6=S.m6;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lcf79=0;int lcf98=0;int lcfc8=0;
{int t1=sx(r0);n0=(t1)&0xffffff;}
{int t1=sx(r2);n1=(t1)&0xffffff;}
{u32 t1=r2;{u32&r=t1;r=(r+0x3)&0xffffff;}int t2=X[atx(t1)];r1=(t2)&0xffffff;}
{r0=(261)&0xffffff;}
{n5=(50482)&0xffffff;}
{int t1=sx(r1);r2=(t1)&0xffffff;}
{r3=(50610)&0xffffff;}
{r0=(r0+n0)&0xffffff;}
{r7=(0)&0xffffff;}
{r1=(r1+1)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;a=0;fz=fe=0;fv=0;x1=t2;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;b=((i64)x1<<32);n6=(t2)&0xffffff;}
{int t1=lim(a);X[0x9]=t1;}
{r6=(50641)&0xffffff;}
lcf79=16;if(!lcf79)goto Lf94;
Lf7b:;{int t1=x1;n3=(t1)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;fz=fe=b;fv=0;a=(i64)(t2)<<32;}
{u32 t1=r6;{u32&r=t1;r=(r+n6)&0xffffff;}int t2=Y[aty(t1)];b=(i64)(t2)<<32;}
if(fz==0)goto Lf92;
{int t1=sx(a>>32);r5=(t1)&0xffffff;}
{{u64 q=((i64)64<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0)goto Lf92;
{u32 t1=r3;{u32&r=t1;r=(r+n3)&0xffffff;}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{int v=sx(a>>32);fc=v>>23&1;set1(a,sx(v&~0x800000));}
{int t1=X[0x14];x0=t1;}
if(fc){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
{int t1=sx(n0);x0=t1;}
{int v=sx(a>>32);fc=v>>22&1;set1(a,sx(v&~0x400000));}
if(fc){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r5;{u32&r=t1;r=(r+n5)&0xffffff;}int t2=Y[aty(t1)];x0=t2;}
{int t1=sx(a>>32);u32 t2=r1;r1=(r1+1)&0xffffff;a=b;X[tox(t2)]=t1;}
{set1(b,(int)(b>>32)&(127));fz=sx(b>>32);fv=0;}
{int t1=X[0x9];y0=t1;}
{int t1=sx(b>>32);u32 t2=r1;r1=(r1+1)&0xffffff;set1(a,(int)(a>>32)|(y0));fz=sx(a>>32);fv=0;X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r1;u32 t3=r7;int t4=Y[aty(t3)];r1=(r1+1)&0xffffff;r7=(r7+1)&0xffffff;X[tox(t2)]=t1;y0=t4;}
{int t1=sx(a>>32);X[0x9]=t1;}
Lf92:;{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;x1=t2;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;b=((i64)x1<<32);n6=(t2)&0xffffff;} Ef79:if(--lcf79>0)goto Lf7b;
Lf94:;{r4=(9206)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+1)&0xffffff;r0=(t2)&0xffffff;}
{r0=(r0+n0)&0xffffff;}
lcf98=9;if(!lcf98)goto Lfb0;
Lf9a:;{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;x1=t2;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+1)&0xffffff;b=((i64)x1<<32);x0=t2;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;fz=fe=b;fv=0;a=(i64)(t2)<<32;}
if(fz==0)goto Lfae;
{int t1=x1;n3=(t1)&0xffffff;}
{int t1=sx(a>>32);b=((i64)x0<<32);r5=(t1)&0xffffff;}
{{u64 q=((i64)64<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0)goto Lfae;
{u32 t1=r3;{u32&r=t1;r=(r+n3)&0xffffff;}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{int v=sx(a>>32);fc=v>>23&1;set1(a,sx(v&~0x800000));}
{int t1=X[0x14];x0=t1;}
if(fc){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
{int t1=sx(n0);x0=t1;}
{int v=sx(a>>32);fc=v>>22&1;set1(a,sx(v&~0x400000));}
if(fc){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r5;{u32&r=t1;r=(r+n5)&0xffffff;}int t2=Y[aty(t1)];x0=t2;}
{int t1=sx(a>>32);u32 t2=r1;r1=(r1+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=sx(b>>32);u32 t2=r1;r1=(r1+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r1;u32 t3=r7;int t4=Y[aty(t3)];r1=(r1+1)&0xffffff;r7=(r7+1)&0xffffff;X[tox(t2)]=t1;y0=t4;}
Lfae:;{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+1)&0xffffff;b=0;fz=fe=0;fv=0;r0=(t2)&0xffffff;}
{r0=(r0+n0)&0xffffff;} Ef98:if(--lcf98>0)goto Lf9a;
Lfb0:;{int t1=X[0x14];r6=(t1)&0xffffff;}
{r0=(88)&0xffffff;}
{int t1=X[0x14];y0=t1;}
{n3=(24)&0xffffff;}
{u32 t1=r6;{u32&r=t1;r=(r+0xb)&0xffffff;}int t2=X[atx(t1)];x1=t2;}
{SPILL;f_1012(S);FILL;}
{r0=(108)&0xffffff;}
{n3=(29)&0xffffff;}
{SPILL;f_1012(S);FILL;}
{int t1=sx(r7);X[tox(r2)]=t1;}
{int t1=X[0x14];r3=(t1)&0xffffff;}
{n3=(246)&0xffffff;}
{r0=(245)&0xffffff;}
{n2=(50610)&0xffffff;}
{n5=(5627)&0xffffff;}
{r3=(r3+n3)&0xffffff;}
{r0=(r0+n0)&0xffffff;}
{int t1=X[0x14];x0=t1;}
{int t1=sx(n2);n4=(t1)&0xffffff;}
{n3=(2)&0xffffff;}
lcfc8=4;if(!lcfc8)goto Lfee;
Lfca:;{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;r2=(t2)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;r4=(t2)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;b=0;fz=fe=0;fv=0;r5=(t2)&0xffffff;}
{u32 t1=r2;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r2=(r2+n2)&0xffffff;r4=(r4+n4)&0xffffff;b=0;fz=fe=0;fv=0;x1=t2;a=(i64)(t4)<<32;}
{int t1=sx(n0);b=0;fz=fe=0;fv=0;x1=t1;}
{u32 t1=r5;{u32&r=t1;r=(r+n5)&0xffffff;}int t2=Y[aty(t1)];r5=(t2)&0xffffff;}
{int t1=Y[aty(r2)];a=0;fz=fe=0;fv=0;y0=t1;}
{int v=y0;fc=v>>23&1;y0=sx(v&~0x800000);}
if(fc){b=((i64)x0<<32);}
{int v=y0;fc=v>>22&1;y0=sx(v&~0x400000);}
if(fc){b=((i64)x1<<32);}
{int t1=Y[aty(r4)];{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;y0=t1;}
{int v=y0;fc=v>>23&1;y0=sx(v&~0x800000);}
if(fc){a=((i64)x0<<32);}
{int t1=sx(b>>32);u32 t2=r3;r3=(r3+n3)&0xffffff;X[tox(t2)]=t1;}
{int t1=sx(r5);u32 t2=r3;r3=(r3+1)&0xffffff;X[tox(t2)]=t1;}
{int v=y0;fc=v>>22&1;y0=sx(v&~0x400000);}
if(fc){a=((i64)x1<<32);}
{int t1=sx(r3);{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;y0=t1;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;b=(i64)(t2)<<32;}
if(fz==0){a=((i64)y0<<32);}
{{u64 q=((i64)64<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{int t1=sx(a>>32);a=0;fz=fe=0;fv=0;y0=t1;}
{bool c=(sx(b>>32)>>0&1)==0;if(c)goto Lfea;}
{int t1=sx(r5);a=(i64)(t1)<<32;}
{{u64 q=((i64)4756<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)!=fv)goto Lfea;
{{u64 q=((i64)1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{fc=(u64)b<256;fv=0;b-=256;fz=fe=b;}
Lfea:;{{i64 s=b;int n=17;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{int t1=sx(b>>32);u32 t2=r3;r3=(r3-n3)&0xffffff;X[tox(t2)]=t1;}
{int t1=y0;u32 t2=r3;r3=(r3+n3)&0xffffff;X[tox(t2)]=t1;}
{r3=(r3+1)&0xffffff;} Efc8:if(--lcfc8>0)goto Lfca;
Lfee:;{int t1=sx(n0);r0=(t1)&0xffffff;}
{r1=(162)&0xffffff;}
{int t1=sx(n0);r4=(t1)&0xffffff;}
{n4=(261)&0xffffff;}
{int t1=X[0x9];a=(i64)(t1)<<32;}
{r1=(r1+n1)&0xffffff;}
{r7=(0)&0xffffff;}
{{u32 s=(a>>32)&0xffffff;int n=8;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;}
{r4=(r4+n4)&0xffffff;fz=fe=a;fv=0;}
{int t1=sx(r1);r5=(t1)&0xffffff;}
if(fz==0)goto L1010;
{b=a;n4=(2)&0xffffff;}
{r6=(50641)&0xffffff;}
{int t1=sx(n1);x0=t1;}
{int t1=sx(n0);x1=t1;}
{r3=(50610)&0xffffff;}
{r1=(r1+1)&0xffffff;}
L1002:;{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+1)&0xffffff;n3=(t2)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+n4)&0xffffff;n6=(t2)&0xffffff;}
{u32 t1=r3;{u32&r=t1;r=(r+n3)&0xffffff;}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{int v=sx(a>>32);fc=v>>23&1;set1(a,sx(v&~0x800000));}
if(fc){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
{int v=sx(a>>32);fc=v>>22&1;set1(a,sx(v&~0x400000));}
if(fc){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r6;{u32&r=t1;r=(r+n6)&0xffffff;}int t2=Y[aty(t1)];y1=t2;}
{int t1=sx(a>>32);a=((i64)y1<<32);y1=t1;}
{set1(a,(int)(a>>32)&(127));fz=sx(a>>32);fv=0;}
{int t1=lim(a);u32 t2=r1;u32 t3=r7;int t4=Y[aty(t3)];r1=(r1+1)&0xffffff;r7=(r7+1)&0xffffff;{u32 s=(b>>32)&0xffffff;int n=1;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;X[tox(t2)]=t1;a=(i64)(t4)<<32;}
{int t1=y1;u32 t2=r1;r1=(r1+1)&0xffffff;X[tox(t2)]=t1;}
if(fz!=0)goto L1002;
L1010:;{int t1=sx(r7);X[tox(r5)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y1=y1;S.r1=r1;S.r3=r3;S.r4=r4;S.r5=r5;S.r6=r6;S.r7=r7;S.n3=n3;S.n4=n4;S.n6=n6;S.m1=m1;S.m3=m3;S.m4=m4;S.m5=m5;S.m6=m6;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y1=S.y1;r1=S.r1;r3=S.r3;r4=S.r4;r5=S.r5;r6=S.r6;r7=S.r7;n3=S.n3;n4=S.n4;n6=S.n6;m1=S.m1;m3=S.m3;m4=S.m4;m5=S.m5;m6=S.m6;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_fff(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y1=S.y1;u32 r1=S.r1;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r6=S.r6;u32 r7=S.r7;u32 n3=S.n3;u32 n4=S.n4;u32 n6=S.n6;u32 m1=S.m1;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m6=S.m6;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{r3=(50610)&0xffffff;}
{r1=(r1+1)&0xffffff;}
L1002:;{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+1)&0xffffff;n3=(t2)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+n4)&0xffffff;n6=(t2)&0xffffff;}
{u32 t1=r3;{u32&r=t1;r=(r+n3)&0xffffff;}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{int v=sx(a>>32);fc=v>>23&1;set1(a,sx(v&~0x800000));}
if(fc){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
{int v=sx(a>>32);fc=v>>22&1;set1(a,sx(v&~0x400000));}
if(fc){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r6;{u32&r=t1;r=(r+n6)&0xffffff;}int t2=Y[aty(t1)];y1=t2;}
{int t1=sx(a>>32);a=((i64)y1<<32);y1=t1;}
{set1(a,(int)(a>>32)&(127));fz=sx(a>>32);fv=0;}
{int t1=lim(a);u32 t2=r1;u32 t3=r7;int t4=Y[aty(t3)];r1=(r1+1)&0xffffff;r7=(r7+1)&0xffffff;{u32 s=(b>>32)&0xffffff;int n=1;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;X[tox(t2)]=t1;a=(i64)(t4)<<32;}
{int t1=y1;u32 t2=r1;r1=(r1+1)&0xffffff;X[tox(t2)]=t1;}
if(fz!=0)goto L1002;
{int t1=sx(r7);X[tox(r5)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.r0=r0;S.r1=r1;S.r7=r7;S.n0=n0;S.n3=n3;S.m0=m0;S.m1=m1;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;r0=S.r0;r1=S.r1;r7=S.r7;n0=S.n0;n3=S.n3;m0=S.m0;m1=S.m1;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_1012(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;u32 r0=S.r0;u32 r1=S.r1;u32 r7=S.r7;u32 n0=S.n0;u32 n3=S.n3;u32 m0=S.m0;u32 m1=S.m1;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{r0=(r0+n0)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0-1)&0xffffff;b=(i64)(t2)<<32;}
{{u64 q=((i64)64<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{{i64 s=b;int n=17;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{int t1=X[atx(r0)];a=(i64)(t1)<<32;}
{int t1=sx(b>>32);x0=t1;}
{{u64 q=((i64)64<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{{i64 s=a;int n=17;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{fv=__builtin_add_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;set1(b,57);}
{fv=__builtin_add_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;}
if(fz==0)goto L1023;
{{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{int t1=sx(b>>32);u32 t2=r1;r1=(r1+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=sx(n3);u32 t2=r1;r1=(r1+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=lim(a);u32 t2=r1;u32 t3=r7;int t4=Y[aty(t3)];r1=(r1+1)&0xffffff;r7=(r7+1)&0xffffff;X[tox(t2)]=t1;b=(i64)(t4)<<32;}
L1023:;SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.r3=r3;S.n3=n3;S.m3=m3;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;r3=S.r3;n3=S.n3;m3=S.m3;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_1024(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;u32 r3=S.r3;u32 n3=S.n3;u32 m3=S.m3;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{int t1=Y[0x0];b=0;fz=fe=0;fv=0;a=(i64)(t1)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x1=1328;}
{{u32 s=(a>>32)&0xffffff;int n=4;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;}
{{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r3=(5635)&0xffffff;}
{int t1=x0;n3=(t1)&0xffffff;}
{int t1=sx(a>>32);a=0;fz=fe=0;fv=0;Y[0x1605]=t1;}
{set1(a,31);}
{{u32 s=(a>>32)&0xffffff;int n=(x0&63);fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;}
{int t1=X[0x14];x1=t1;}
{u32 t1=r3;{u32&r=t1;r=(r+n3)&0xffffff;}int t2=Y[aty(t1)];b=(i64)(t2)<<32;}
{set1(a,(int)(a>>32)&(1));fz=sx(a>>32);fv=0;}
if(fz==0){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)x1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
{int t1=sx(a>>32);a=0;fz=fe=0;fv=0;set0(b,t1);}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.y1=y1;S.r3=r3;S.r5=r5;S.r6=r6;S.n3=n3;S.m3=m3;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;y1=S.y1;r3=S.r3;r5=S.r5;r6=S.r6;n3=S.n3;m3=S.m3;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_1035(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int y1=S.y1;u32 r3=S.r3;u32 r5=S.r5;u32 r6=S.r6;u32 n3=S.n3;u32 m3=S.m3;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{b=0;fz=fe=0;fv=0;set1(a,15);}
{int t1=X[0x14];set1(a,(int)(a>>32)&(x0));fz=sx(a>>32);fv=0;b=(i64)(t1)<<32;}
{{u64 q=((i64)5647<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{n3=(11)&0xffffff;}
{int t1=sx(a>>32);r3=(t1)&0xffffff;}
{r6=(5670)&0xffffff;}
{u32 t1=r3;int t2=Y[aty(t1)];r3=(r3+n3)&0xffffff;r5=(t2)&0xffffff;}
{int t1=Y[aty(r3)];a=0;fz=fe=0;fv=0;y1=t1;}
{x0=5;}
SPILL;S.call(r5,0);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.y1=y1;S.r0=r0;S.n0=n0;S.m0=m0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;y1=S.y1;r0=S.r0;n0=S.n0;m0=S.m0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_1042(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int y1=S.y1;u32 r0=S.r0;u32 n0=S.n0;u32 m0=S.m0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{u32 t1=r0;{u32&r=t1;r=(r+0x8)&0xffffff;}int t2=X[atx(t1)];y1=t2;}
{n0=(15)&0xffffff;}
{int t1=Y[0x1];{u64 q=((i64)y1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t1)<<32;}
goto L104d;
L104d:;if(fz==0)goto L105c;
{{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;set1(a,1);}
if((fz!=0&&(fz<0)==fv))goto L1058;
{int t1=sx(a>>32);x0=t1;}
{{u32 s=(a>>32)&0xffffff;int n=(y1&63);fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;}
{set1(a,(int)(a>>32)&(28));fz=sx(a>>32);fv=0;}
if(fz!=0){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
SPILL;return;
L1058:;{u32 t1=r0;{u32&r=t1;r=(r+n0)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{fz=fe=a;fv=0;set1(a,2);}
if(fz!=0){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=a;b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
SPILL;return;
L105c:;{set1(b,2357);}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.y1=y1;S.r0=r0;S.n0=n0;S.m0=m0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;y1=S.y1;r0=S.r0;n0=S.n0;m0=S.m0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_1046(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int y1=S.y1;u32 r0=S.r0;u32 n0=S.n0;u32 m0=S.m0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{u32 t1=r0;{u32&r=t1;r=(r+0x18)&0xffffff;}int t2=X[atx(t1)];y1=t2;}
{n0=(31)&0xffffff;}
{int t1=Y[0x2];{u64 q=((i64)y1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t1)<<32;}
goto L104d;
L104d:;if(fz==0)goto L105c;
{{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;set1(a,1);}
if((fz!=0&&(fz<0)==fv))goto L1058;
{int t1=sx(a>>32);x0=t1;}
{{u32 s=(a>>32)&0xffffff;int n=(y1&63);fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;}
{set1(a,(int)(a>>32)&(28));fz=sx(a>>32);fv=0;}
if(fz!=0){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
SPILL;return;
L1058:;{u32 t1=r0;{u32&r=t1;r=(r+n0)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{fz=fe=a;fv=0;set1(a,2);}
if(fz!=0){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=a;b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
SPILL;return;
L105c:;{set1(b,2357);}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.y1=y1;S.r0=r0;S.n0=n0;S.m0=m0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;y1=S.y1;r0=S.r0;n0=S.n0;m0=S.m0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_104a(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int y1=S.y1;u32 r0=S.r0;u32 n0=S.n0;u32 m0=S.m0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{u32 t1=r0;{u32&r=t1;r=(r+0x28)&0xffffff;}int t2=X[atx(t1)];y1=t2;}
{n0=(40)&0xffffff;}
{int t1=Y[0x3];{u64 q=((i64)y1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t1)<<32;}
if(fz==0)goto L105c;
{{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;set1(a,1);}
if((fz!=0&&(fz<0)==fv))goto L1058;
{int t1=sx(a>>32);x0=t1;}
{{u32 s=(a>>32)&0xffffff;int n=(y1&63);fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;}
{set1(a,(int)(a>>32)&(28));fz=sx(a>>32);fv=0;}
if(fz!=0){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
SPILL;return;
L1058:;{u32 t1=r0;{u32&r=t1;r=(r+n0)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{fz=fe=a;fv=0;set1(a,2);}
if(fz!=0){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=a;b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
SPILL;return;
L105c:;{set1(b,2357);}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.b=b;S.y1=y1;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL b=S.b;y1=S.y1;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_1056(State& S){
i64 b=S.b;int y1=S.y1;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.b=b;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL b=S.b;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_105c(State& S){
i64 b=S.b;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{set1(b,2357);}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.b=b;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL b=S.b;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_105f(State& S){
i64 b=S.b;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{b=(i64)(17)<<32;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r7=r7;S.n0=n0;S.n1=n1;S.n4=n4;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r7=S.r7;n0=S.n0;n1=S.n1;n4=S.n4;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_1062(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r7=S.r7;u32 n0=S.n0;u32 n1=S.n1;u32 n4=S.n4;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc1075=0;int lc1167=0;
{u32 t1=r2;{u32&r=t1;r=(r+0x9)&0xffffff;}r1=((int)t1)&0xffffff;}
{int t1=sx(r0);r4=(t1)&0xffffff;}
{n4=(196)&0xffffff;}
{int t1=X[0x25];x0=t1;}
{int t1=X[0x26];x1=t1;}
{b=(i64)(-4194304)<<32;}
{int t1=x0;u32 t2=r1;u32 t3=r4;int t4=Y[aty(t3)];r1=(r1+1)&0xffffff;r4=(r4+n4)&0xffffff;{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;X[tox(t2)]=t1;y0=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r7;int t4=Y[aty(t3)];r1=(r1+1)&0xffffff;r7=(r7+1)&0xffffff;a=(i64)(t2)<<32;y0=t4;}
{int t1=x1;u32 t2=r1;r1=(r1+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=sx(b>>32);X[tox(r1)]=t1;}
{x0=5755;}
{x1=5673;}
{u32 t1=r2;{u32&r=t1;r=(r+0x3e)&0xffffff;}int t2=X[atx(t1)];y0=t2;}
{b=((i64)x0<<32);n4=(12)&0xffffff;}
{u32 t1=r2;{u32&r=t1;r=(r+0x1)&0xffffff;}int t2=X[atx(t1)];r1=(t2)&0xffffff;}
{a=((i64)x0<<32);n1=(6)&0xffffff;}
lc1075=4;if(!lc1075)goto L1081;
L1077:;{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+n4)&0xffffff;b=(i64)(t2)<<32;}
{bool c=(sx(b>>32)>>5&1)==0;if(c)goto L1080;}
{set1(b,(int)(b>>32)&(7));fz=sx(b>>32);fv=0;}
{int t1=X[atx(r1)];a=(i64)(t1)<<32;}
{{u64 q=((i64)2<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if(fz==0)goto L1080;
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)!=fv){a=((i64)x0<<32);}
L1080:;{int t1=lim(a);u32 t2=r1;r1=(r1+n1)&0xffffff;a=((i64)x0<<32);X[tox(t2)]=t1;} E1075:if(--lc1075>0)goto L1077;
L1081:;{u32 t1=r2;{u32&r=t1;r=(r+0x9)&0xffffff;}r3=((int)t1)&0xffffff;}
{int t1=X[0x25];x0=t1;}
{int t1=X[0x26];x1=t1;}
{b=(i64)(-4194304)<<32;}
{int t1=x0;u32 t2=r3;r3=(r3+1)&0xffffff;{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;X[tox(t2)]=t1;}
{r3=(r3+1)&0xffffff;a=0;fz=fe=0;fv=0;}
{int t1=x1;u32 t2=r3;r3=(r3+1)&0xffffff;X[tox(t2)]=t1;}
{u32 t1=r0;{u32&r=t1;r=(r+0x35)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{int t1=sx(b>>32);u32 t2=r3;r3=(r3+1)&0xffffff;fz=fe=a;fv=0;X[tox(t2)]=t1;}
if(fz==0)goto L1092;
{u32 t1=r0;{u32&r=t1;r=(r+0x38)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{bool c=(sx(a>>32)>>0&1)==0;if(c)goto L1096;}
{a=((i64)y0<<32);}
{{u64 q=((i64)5660<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz!=0&&(fz<0)==fv))goto L1096;
L1092:;{bool c=(X[0x6]>>5&1);if(c)goto L1096;}
{int t1=sx(b>>32);u32 t2=r3;r3=(r3+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=sx(b>>32);u32 t2=r3;r3=(r3+1)&0xffffff;X[tox(t2)]=t1;}
L1096:;{u32 t1=r2;{u32&r=t1;r=(r+0x2)&0xffffff;}int t2=X[atx(t1)];r1=(t2)&0xffffff;}
{b=0;fz=fe=0;fv=0;n0=(0)&0xffffff;}
{bool c=(X[0x6]>>18&1)==0;if(c)goto L109d;}
{u32 t1=r0;{u32&r=t1;r=(r+0x1aa)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
L109d:;{x1=-8388608;}
{y1=8257536;}
{u32 t1=r0;{u32&r=t1;r=(r+0x3d)&0xffffff;}r4=((int)t1)&0xffffff;}
{int t1=lim(b);u32 t2=r2;{u32&r=t2;r=(r+0x12)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r0;{u32&r=t1;r=(r+0x9)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{{i64 s=a;int n=17;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{int t1=lim(b);u32 t2=r1;r1=(r1+1)&0xffffff;{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;X[tox(t2)]=t1;}
{u32 t1=r0;{u32&r=t1;r=(r+0x7)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;n4=(3)&0xffffff;}
if((fz<0)==fv){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)y1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
{{i64 s=b;int n=17;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{int t1=sx(n0);u32 t2=r1;r1=(r1+1)&0xffffff;{u64 q=((i64)x1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;X[tox(t2)]=t1;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+1)&0xffffff;y0=t2;}
{int t1=sx(b>>32);u32 t2=r1;r1=(r1+1)&0xffffff;b=((i64)y0<<32);X[tox(t2)]=t1;}
{{u32 s=(b>>32)&0xffffff;int n=16;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{int t1=lim(a);u32 t2=r1;r1=(r1+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=sx(b>>32);y0=t1;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+n4)&0xffffff;b=((i64)y0*y0<<9);fv=0;fz=fe=b;a=(i64)(t2)<<32;}
{{i64 s=b;int n=2;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{i64 s=a;int n=17;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=8257536;}
{int t1=lim(b);u32 t2=r1;r1=(r1+1)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;X[tox(t2)]=t1;}
if(fz==0){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
{int t1=lim(a);u32 t2=r1;r1=(r1+1)&0xffffff;X[tox(t2)]=t1;}
{u32 t1=r0;{u32&r=t1;r=(r+0x29)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{u32 t1=r0;{u32&r=t1;r=(r+0x27)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{{i64 s=b;int n=17;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{int t1=sx(n0);u32 t2=r1;r1=(r1+1)&0xffffff;{u64 q=((i64)x1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;X[tox(t2)]=t1;}
{{i64 s=a;int n=17;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{int t1=lim(b);u32 t2=r1;r1=(r1+1)&0xffffff;{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;X[tox(t2)]=t1;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+1)&0xffffff;{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;b=(i64)(t2)<<32;}
if((fz<0)==fv){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)y1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
{{u32 s=(b>>32)&0xffffff;int n=16;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4-n4)&0xffffff;x0=t2;}
{int t1=sx(b>>32);y0=t1;}
{b=((i64)y0*y0<<9);fv=0;fz=fe=b;}
{{i64 s=b;int n=2;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{int t1=lim(a);u32 t2=r1;r1=(r1+1)&0xffffff;a=((i64)x0<<32);X[tox(t2)]=t1;}
{{i64 s=a;int n=17;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{int t1=lim(b);u32 t2=r1;r1=(r1+1)&0xffffff;{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;X[tox(t2)]=t1;}
if(fz==0){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)y1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
{int t1=lim(a);u32 t2=r1;r1=(r1+1)&0xffffff;X[tox(t2)]=t1;}
{u32 t1=r0;{u32&r=t1;r=(r+0x19)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{u32 t1=r0;{u32&r=t1;r=(r+0x17)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{{i64 s=b;int n=17;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{int t1=sx(n0);u32 t2=r1;r1=(r1+1)&0xffffff;{u64 q=((i64)x1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;X[tox(t2)]=t1;}
{{i64 s=a;int n=17;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{int t1=lim(b);u32 t2=r1;r1=(r1+1)&0xffffff;{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;X[tox(t2)]=t1;}
{{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;n1=(3)&0xffffff;}
if((fz<0)==fv){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)y1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+1)&0xffffff;b=(i64)(t2)<<32;}
{{u32 s=(b>>32)&0xffffff;int n=16;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+n4)&0xffffff;x0=t2;}
{int t1=sx(b>>32);y0=t1;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+1)&0xffffff;b=((i64)y0*y0<<9);fv=0;fz=fe=b;y0=t2;}
{{i64 s=b;int n=2;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{int t1=lim(a);u32 t2=r1;r1=(r1+1)&0xffffff;a=((i64)x0<<32);X[tox(t2)]=t1;}
{{i64 s=a;int n=17;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{int t1=lim(b);u32 t2=r1;r1=(r1+1)&0xffffff;{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;X[tox(t2)]=t1;}
{int t1=y0;{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;b=(i64)(t1)<<32;}
if(fz==0){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)y1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
{{u32 s=(b>>32)&0xffffff;int n=16;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{int t1=lim(a);u32 t2=r1;r1=(r1+n1)&0xffffff;X[tox(t2)]=t1;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);r4=(r4+n4)&0xffffff;a=(i64)(t2)<<32;y0=t3;}
{b=((i64)y0*y0<<9);fv=0;fz=fe=b;}
{{i64 s=b;int n=2;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{i64 s=a;int n=17;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{int t1=lim(b);u32 t2=r1;r1=(r1+1)&0xffffff;{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;X[tox(t2)]=t1;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+1)&0xffffff;{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;b=(i64)(t2)<<32;}
if(fz==0){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)y1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
{{u32 s=(b>>32)&0xffffff;int n=16;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{int t1=sx(b>>32);y0=t1;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+1)&0xffffff;b=((i64)y0*y0<<9);fv=0;fz=fe=b;y0=t2;}
{{i64 s=b;int n=2;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{int t1=lim(a);u32 t2=r1;r1=(r1-n1)&0xffffff;a=((i64)y0<<32);X[tox(t2)]=t1;}
{{i64 s=a;int n=17;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{int t1=lim(b);u32 t2=r1;r1=(r1+1)&0xffffff;{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;X[tox(t2)]=t1;}
{{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)y1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
{int t1=lim(a);u32 t2=r1;r1=(r1+n1)&0xffffff;X[tox(t2)]=t1;}
{u32 t1=r0;{u32&r=t1;r=(r+0x56)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{{i64 s=a;int n=17;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{u32 t1=r2;{u32&r=t1;r=(r+0xc)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=lim(a);y0=t1;}
{u32 t1=r0;{u32&r=t1;r=(r+0x4e)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{{i64 s=a;int n=15;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;}
{{i64 s=a;int n=2;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r4=(5499)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x50)&0xffffff;}int t2=X[atx(t1)];n4=(t2)&0xffffff;}
{int t1=lim(a);u32 t2=r1;r1=(r1+1)&0xffffff;X[tox(t2)]=t1;}
{u32 t1=r0;{u32&r=t1;r=(r+0x5c)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{{i64 s=a;int n=16;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{u32 t1=r4;{u32&r=t1;r=(r+n4)&0xffffff;}int t2=Y[aty(t1)];y0=t2;}
{int t1=lim(a);x0=t1;}
{int t1=y0;u32 t2=r1;r1=(r1+1)&0xffffff;a=((i64)x0*x0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;}
{u32 t1=r0;{u32&r=t1;r=(r+0x51)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{{i64 s=b;int n=16;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{int t1=lim(a);u32 t2=r1;r1=(r1+1)&0xffffff;X[tox(t2)]=t1;}
{u32 t1=r0;{u32&r=t1;r=(r+0x5d)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{{i64 s=a;int n=17;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{int t1=lim(b);u32 t2=r1;r1=(r1+1)&0xffffff;{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;X[tox(t2)]=t1;}
{u32 t1=r0;{u32&r=t1;r=(r+0x1a9)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{int v=X[0x6];fc=v>>18&1;}
if(fc){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
{{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)y1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
{int t1=lim(a);u32 t2=r1;r1=(r1+1)&0xffffff;X[tox(t2)]=t1;}
{u32 t1=r0;{u32&r=t1;r=(r+0x6a)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{{i64 s=a;int n=17;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{u32 t1=r2;{u32&r=t1;r=(r+0xc)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=lim(a);y0=t1;}
{u32 t1=r0;{u32&r=t1;r=(r+0x62)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{{i64 s=a;int n=15;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;}
{{i64 s=a;int n=2;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{u32 t1=r0;{u32&r=t1;r=(r+0x64)&0xffffff;}int t2=X[atx(t1)];n4=(t2)&0xffffff;}
{int t1=lim(a);u32 t2=r1;r1=(r1+1)&0xffffff;X[tox(t2)]=t1;}
{u32 t1=r0;{u32&r=t1;r=(r+0x70)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{{i64 s=a;int n=16;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{u32 t1=r4;{u32&r=t1;r=(r+n4)&0xffffff;}int t2=Y[aty(t1)];y0=t2;}
{int t1=lim(a);x0=t1;}
{int t1=y0;u32 t2=r1;r1=(r1+1)&0xffffff;a=((i64)x0*x0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;}
{u32 t1=r0;{u32&r=t1;r=(r+0x65)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{{i64 s=b;int n=16;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{int t1=lim(a);u32 t2=r1;r1=(r1+1)&0xffffff;X[tox(t2)]=t1;}
{u32 t1=r0;{u32&r=t1;r=(r+0x71)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{{i64 s=a;int n=17;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{int t1=lim(b);u32 t2=r1;r1=(r1+1)&0xffffff;{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;X[tox(t2)]=t1;}
{u32 t1=r0;{u32&r=t1;r=(r+0x1a9)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{int v=X[0x6];fc=v>>18&1;}
if(fc){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
{{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x0=32768;}
if(fz==0){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)y1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r0;{u32&r=t1;r=(r+0x79)&0xffffff;}int t2=X[atx(t1)];y0=t2;}
{int t1=lim(a);u32 t2=r1;r1=(r1+1)&0xffffff;a=((i64)y0*x0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;}
{u32 t1=r0;{u32&r=t1;r=(r+0x7a)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{{i64 s=b;int n=17;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{{u64 q=((i64)x1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{u32 t1=r2;{u32&r=t1;r=(r+0xb)&0xffffff;}int t2=X[atx(t1)];y1=t2;}
{int t1=lim(b);y0=t1;}
{int t1=sx(a>>8);b=((i64)y1*y0<<9);fv=0;fz=fe=b;y1=t1;}
{int t1=lim(b);a=((i64)y1<<32);x1=t1;}
{fv=__builtin_add_overflow(a,((i64)y1*x1<<9),&a);fz=fe=a;x1=-8388608;}
{fz=fe=b;fv=0;r4=(5670)&0xffffff;}
if(fz>=0){fv=__builtin_sub_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;}
{fz=fe=a;fv=0;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r0;{u32&r=t1;r=(r+0xaa)&0xffffff;}int t2=X[atx(t1)];y0=t2;}
{int t1=lim(a);u32 t2=r1;r1=(r1+1)&0xffffff;a=((i64)y0<<32);X[tox(t2)]=t1;}
{{i64 s=a;int n=17;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+1)&0xffffff;{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;n0=(t2)&0xffffff;}
{u32 t1=r2;{u32&r=t1;r=(r+0xc)&0xffffff;}int t2=X[atx(t1)];y1=t2;}
{int t1=lim(a);y0=t1;}
{u32 t1=r0;{u32&r=t1;r=(r+n0)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{{i64 s=b;int n=15;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;n0=(t2)&0xffffff;}
{{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{{u64 q=((i64)x1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{u32 t1=r0;{u32&r=t1;r=(r+0xb6)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{{i64 s=a;int n=17;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{u32 t1=r0;{u32&r=t1;r=(r+n0)&0xffffff;}int t2=X[atx(t1)];{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;y0=t2;}
{int t1=lim(a);a=((i64)y0<<32);y0=t1;}
{{i64 s=a;int n=15;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;n0=(t2)&0xffffff;}
{int t1=lim(b);u32 t2=r1;r1=(r1+1)&0xffffff;{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;X[tox(t2)]=t1;}
{{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{u32 t1=r0;{u32&r=t1;r=(r+0xc2)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{{i64 s=b;int n=17;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{u32 t1=r0;{u32&r=t1;r=(r+n0)&0xffffff;}int t2=X[atx(t1)];{u64 q=((i64)x1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;y0=t2;}
{int t1=lim(b);b=((i64)y0<<32);y0=t1;}
{{i64 s=b;int n=15;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;n0=(t2)&0xffffff;}
{{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{int t1=lim(a);u32 t2=r1;r1=(r1+1)&0xffffff;{u64 q=((i64)x1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;X[tox(t2)]=t1;}
{int t1=lim(b);set0(a,t1);}
lc1167=16;if(!lc1167)goto L116c;
L1169:;{u32 t1=r0;{u32&r=t1;r=(r+n0)&0xffffff;}int t2=X[atx(t1)];b=0;fz=fe=0;fv=0;y0=t2;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+1)&0xffffff;n0=(t2)&0xffffff;}
{int t1=sx(a>>8);u32 t2=r1;r1=(r1+1)&0xffffff;a=((i64)y0*x0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;} E1167:if(--lc1167>0)goto L1169;
L116c:;{int t1=sx(a>>8);u32 t2=r1;r1=(r1+1)&0xffffff;X[tox(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.n0=n0;S.n1=n1;S.n4=n4;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;n0=S.n0;n1=S.n1;n4=S.n4;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_1096(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 n0=S.n0;u32 n1=S.n1;u32 n4=S.n4;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc1167=0;
{u32 t1=r2;{u32&r=t1;r=(r+0x2)&0xffffff;}int t2=X[atx(t1)];r1=(t2)&0xffffff;}
{b=0;fz=fe=0;fv=0;n0=(0)&0xffffff;}
{bool c=(X[0x6]>>18&1)==0;if(c)goto L109d;}
{u32 t1=r0;{u32&r=t1;r=(r+0x1aa)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
L109d:;{x1=-8388608;}
{y1=8257536;}
{u32 t1=r0;{u32&r=t1;r=(r+0x3d)&0xffffff;}r4=((int)t1)&0xffffff;}
{int t1=lim(b);u32 t2=r2;{u32&r=t2;r=(r+0x12)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r0;{u32&r=t1;r=(r+0x9)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{{i64 s=a;int n=17;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{int t1=lim(b);u32 t2=r1;r1=(r1+1)&0xffffff;{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;X[tox(t2)]=t1;}
{u32 t1=r0;{u32&r=t1;r=(r+0x7)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;n4=(3)&0xffffff;}
if((fz<0)==fv){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)y1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
{{i64 s=b;int n=17;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{int t1=sx(n0);u32 t2=r1;r1=(r1+1)&0xffffff;{u64 q=((i64)x1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;X[tox(t2)]=t1;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+1)&0xffffff;y0=t2;}
{int t1=sx(b>>32);u32 t2=r1;r1=(r1+1)&0xffffff;b=((i64)y0<<32);X[tox(t2)]=t1;}
{{u32 s=(b>>32)&0xffffff;int n=16;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{int t1=lim(a);u32 t2=r1;r1=(r1+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=sx(b>>32);y0=t1;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+n4)&0xffffff;b=((i64)y0*y0<<9);fv=0;fz=fe=b;a=(i64)(t2)<<32;}
{{i64 s=b;int n=2;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{i64 s=a;int n=17;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=8257536;}
{int t1=lim(b);u32 t2=r1;r1=(r1+1)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;X[tox(t2)]=t1;}
if(fz==0){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
{int t1=lim(a);u32 t2=r1;r1=(r1+1)&0xffffff;X[tox(t2)]=t1;}
{u32 t1=r0;{u32&r=t1;r=(r+0x29)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{u32 t1=r0;{u32&r=t1;r=(r+0x27)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{{i64 s=b;int n=17;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{int t1=sx(n0);u32 t2=r1;r1=(r1+1)&0xffffff;{u64 q=((i64)x1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;X[tox(t2)]=t1;}
{{i64 s=a;int n=17;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{int t1=lim(b);u32 t2=r1;r1=(r1+1)&0xffffff;{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;X[tox(t2)]=t1;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+1)&0xffffff;{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;b=(i64)(t2)<<32;}
if((fz<0)==fv){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)y1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
{{u32 s=(b>>32)&0xffffff;int n=16;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4-n4)&0xffffff;x0=t2;}
{int t1=sx(b>>32);y0=t1;}
{b=((i64)y0*y0<<9);fv=0;fz=fe=b;}
{{i64 s=b;int n=2;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{int t1=lim(a);u32 t2=r1;r1=(r1+1)&0xffffff;a=((i64)x0<<32);X[tox(t2)]=t1;}
{{i64 s=a;int n=17;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{int t1=lim(b);u32 t2=r1;r1=(r1+1)&0xffffff;{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;X[tox(t2)]=t1;}
if(fz==0){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)y1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
{int t1=lim(a);u32 t2=r1;r1=(r1+1)&0xffffff;X[tox(t2)]=t1;}
{u32 t1=r0;{u32&r=t1;r=(r+0x19)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{u32 t1=r0;{u32&r=t1;r=(r+0x17)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{{i64 s=b;int n=17;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{int t1=sx(n0);u32 t2=r1;r1=(r1+1)&0xffffff;{u64 q=((i64)x1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;X[tox(t2)]=t1;}
{{i64 s=a;int n=17;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{int t1=lim(b);u32 t2=r1;r1=(r1+1)&0xffffff;{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;X[tox(t2)]=t1;}
{{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;n1=(3)&0xffffff;}
if((fz<0)==fv){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)y1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+1)&0xffffff;b=(i64)(t2)<<32;}
{{u32 s=(b>>32)&0xffffff;int n=16;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+n4)&0xffffff;x0=t2;}
{int t1=sx(b>>32);y0=t1;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+1)&0xffffff;b=((i64)y0*y0<<9);fv=0;fz=fe=b;y0=t2;}
{{i64 s=b;int n=2;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{int t1=lim(a);u32 t2=r1;r1=(r1+1)&0xffffff;a=((i64)x0<<32);X[tox(t2)]=t1;}
{{i64 s=a;int n=17;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{int t1=lim(b);u32 t2=r1;r1=(r1+1)&0xffffff;{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;X[tox(t2)]=t1;}
{int t1=y0;{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;b=(i64)(t1)<<32;}
if(fz==0){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)y1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
{{u32 s=(b>>32)&0xffffff;int n=16;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{int t1=lim(a);u32 t2=r1;r1=(r1+n1)&0xffffff;X[tox(t2)]=t1;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);r4=(r4+n4)&0xffffff;a=(i64)(t2)<<32;y0=t3;}
{b=((i64)y0*y0<<9);fv=0;fz=fe=b;}
{{i64 s=b;int n=2;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{i64 s=a;int n=17;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{int t1=lim(b);u32 t2=r1;r1=(r1+1)&0xffffff;{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;X[tox(t2)]=t1;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+1)&0xffffff;{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;b=(i64)(t2)<<32;}
if(fz==0){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)y1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
{{u32 s=(b>>32)&0xffffff;int n=16;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{int t1=sx(b>>32);y0=t1;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+1)&0xffffff;b=((i64)y0*y0<<9);fv=0;fz=fe=b;y0=t2;}
{{i64 s=b;int n=2;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{int t1=lim(a);u32 t2=r1;r1=(r1-n1)&0xffffff;a=((i64)y0<<32);X[tox(t2)]=t1;}
{{i64 s=a;int n=17;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{int t1=lim(b);u32 t2=r1;r1=(r1+1)&0xffffff;{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;X[tox(t2)]=t1;}
{{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)y1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
{int t1=lim(a);u32 t2=r1;r1=(r1+n1)&0xffffff;X[tox(t2)]=t1;}
{u32 t1=r0;{u32&r=t1;r=(r+0x56)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{{i64 s=a;int n=17;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{u32 t1=r2;{u32&r=t1;r=(r+0xc)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=lim(a);y0=t1;}
{u32 t1=r0;{u32&r=t1;r=(r+0x4e)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{{i64 s=a;int n=15;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;}
{{i64 s=a;int n=2;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r4=(5499)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x50)&0xffffff;}int t2=X[atx(t1)];n4=(t2)&0xffffff;}
{int t1=lim(a);u32 t2=r1;r1=(r1+1)&0xffffff;X[tox(t2)]=t1;}
{u32 t1=r0;{u32&r=t1;r=(r+0x5c)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{{i64 s=a;int n=16;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{u32 t1=r4;{u32&r=t1;r=(r+n4)&0xffffff;}int t2=Y[aty(t1)];y0=t2;}
{int t1=lim(a);x0=t1;}
{int t1=y0;u32 t2=r1;r1=(r1+1)&0xffffff;a=((i64)x0*x0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;}
{u32 t1=r0;{u32&r=t1;r=(r+0x51)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{{i64 s=b;int n=16;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{int t1=lim(a);u32 t2=r1;r1=(r1+1)&0xffffff;X[tox(t2)]=t1;}
{u32 t1=r0;{u32&r=t1;r=(r+0x5d)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{{i64 s=a;int n=17;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{int t1=lim(b);u32 t2=r1;r1=(r1+1)&0xffffff;{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;X[tox(t2)]=t1;}
{u32 t1=r0;{u32&r=t1;r=(r+0x1a9)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{int v=X[0x6];fc=v>>18&1;}
if(fc){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
{{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)y1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
{int t1=lim(a);u32 t2=r1;r1=(r1+1)&0xffffff;X[tox(t2)]=t1;}
{u32 t1=r0;{u32&r=t1;r=(r+0x6a)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{{i64 s=a;int n=17;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{u32 t1=r2;{u32&r=t1;r=(r+0xc)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=lim(a);y0=t1;}
{u32 t1=r0;{u32&r=t1;r=(r+0x62)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{{i64 s=a;int n=15;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;}
{{i64 s=a;int n=2;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{u32 t1=r0;{u32&r=t1;r=(r+0x64)&0xffffff;}int t2=X[atx(t1)];n4=(t2)&0xffffff;}
{int t1=lim(a);u32 t2=r1;r1=(r1+1)&0xffffff;X[tox(t2)]=t1;}
{u32 t1=r0;{u32&r=t1;r=(r+0x70)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{{i64 s=a;int n=16;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{u32 t1=r4;{u32&r=t1;r=(r+n4)&0xffffff;}int t2=Y[aty(t1)];y0=t2;}
{int t1=lim(a);x0=t1;}
{int t1=y0;u32 t2=r1;r1=(r1+1)&0xffffff;a=((i64)x0*x0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;}
{u32 t1=r0;{u32&r=t1;r=(r+0x65)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{{i64 s=b;int n=16;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{int t1=lim(a);u32 t2=r1;r1=(r1+1)&0xffffff;X[tox(t2)]=t1;}
{u32 t1=r0;{u32&r=t1;r=(r+0x71)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{{i64 s=a;int n=17;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{int t1=lim(b);u32 t2=r1;r1=(r1+1)&0xffffff;{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;X[tox(t2)]=t1;}
{u32 t1=r0;{u32&r=t1;r=(r+0x1a9)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{int v=X[0x6];fc=v>>18&1;}
if(fc){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
{{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x0=32768;}
if(fz==0){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)y1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r0;{u32&r=t1;r=(r+0x79)&0xffffff;}int t2=X[atx(t1)];y0=t2;}
{int t1=lim(a);u32 t2=r1;r1=(r1+1)&0xffffff;a=((i64)y0*x0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;}
{u32 t1=r0;{u32&r=t1;r=(r+0x7a)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{{i64 s=b;int n=17;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{{u64 q=((i64)x1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{u32 t1=r2;{u32&r=t1;r=(r+0xb)&0xffffff;}int t2=X[atx(t1)];y1=t2;}
{int t1=lim(b);y0=t1;}
{int t1=sx(a>>8);b=((i64)y1*y0<<9);fv=0;fz=fe=b;y1=t1;}
{int t1=lim(b);a=((i64)y1<<32);x1=t1;}
{fv=__builtin_add_overflow(a,((i64)y1*x1<<9),&a);fz=fe=a;x1=-8388608;}
{fz=fe=b;fv=0;r4=(5670)&0xffffff;}
if(fz>=0){fv=__builtin_sub_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;}
{fz=fe=a;fv=0;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r0;{u32&r=t1;r=(r+0xaa)&0xffffff;}int t2=X[atx(t1)];y0=t2;}
{int t1=lim(a);u32 t2=r1;r1=(r1+1)&0xffffff;a=((i64)y0<<32);X[tox(t2)]=t1;}
{{i64 s=a;int n=17;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+1)&0xffffff;{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;n0=(t2)&0xffffff;}
{u32 t1=r2;{u32&r=t1;r=(r+0xc)&0xffffff;}int t2=X[atx(t1)];y1=t2;}
{int t1=lim(a);y0=t1;}
{u32 t1=r0;{u32&r=t1;r=(r+n0)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{{i64 s=b;int n=15;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;n0=(t2)&0xffffff;}
{{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{{u64 q=((i64)x1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{u32 t1=r0;{u32&r=t1;r=(r+0xb6)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{{i64 s=a;int n=17;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{u32 t1=r0;{u32&r=t1;r=(r+n0)&0xffffff;}int t2=X[atx(t1)];{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;y0=t2;}
{int t1=lim(a);a=((i64)y0<<32);y0=t1;}
{{i64 s=a;int n=15;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;n0=(t2)&0xffffff;}
{int t1=lim(b);u32 t2=r1;r1=(r1+1)&0xffffff;{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;X[tox(t2)]=t1;}
{{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{u32 t1=r0;{u32&r=t1;r=(r+0xc2)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{{i64 s=b;int n=17;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{u32 t1=r0;{u32&r=t1;r=(r+n0)&0xffffff;}int t2=X[atx(t1)];{u64 q=((i64)x1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;y0=t2;}
{int t1=lim(b);b=((i64)y0<<32);y0=t1;}
{{i64 s=b;int n=15;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;n0=(t2)&0xffffff;}
{{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{int t1=lim(a);u32 t2=r1;r1=(r1+1)&0xffffff;{u64 q=((i64)x1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;X[tox(t2)]=t1;}
{int t1=lim(b);set0(a,t1);}
lc1167=16;if(!lc1167)goto L116c;
L1169:;{u32 t1=r0;{u32&r=t1;r=(r+n0)&0xffffff;}int t2=X[atx(t1)];b=0;fz=fe=0;fv=0;y0=t2;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+1)&0xffffff;n0=(t2)&0xffffff;}
{int t1=sx(a>>8);u32 t2=r1;r1=(r1+1)&0xffffff;a=((i64)y0*x0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;} E1167:if(--lc1167>0)goto L1169;
L116c:;{int t1=sx(a>>8);u32 t2=r1;r1=(r1+1)&0xffffff;X[tox(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r6=r6;S.r7=r7;S.n1=n1;S.n2=n2;S.n7=n7;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r6=S.r6;r7=S.r7;n1=S.n1;n2=S.n2;n7=S.n7;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_116f(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r6=S.r6;u32 r7=S.r7;u32 n1=S.n1;u32 n2=S.n2;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lce00=0;int lc1177=0;int lc119a=0;int lc11a9=0;
goto L116f;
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
L116f:;{int t1=X[0x26];b=(i64)(t1)<<32;}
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
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.n0=n0;S.n2=n2;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;n0=S.n0;n2=S.n2;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_11e0(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 n0=S.n0;u32 n2=S.n2;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
L11e0:;{u32 t1=r2;{u32&r=t1;r=(r+n2)&0xffffff;}int t2=X[atx(t1)];{u64 q=((i64)y1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t2)<<32;}
{u32 t1=r0;{u32&r=t1;r=(r+n0)&0xffffff;}int t2=X[atx(t1)];{u64 q=((i64)x1<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;y0=t2;}
if(fz!=0)goto L11ec;
{u32 t1=r2;{u32&r=t1;r=(r+0x12)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{int t1=sx(a>>32);u32 t2=r2;{u32&r=t2;r=(r+0x12)&0xffffff;}X[tox(t2)]=t1;}
{int t1=y0;{u64 q=a;fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;a=(i64)(t1)<<32;}
if(fz==0)goto L11ea;
{int t1=sx(b>>32);r1=(t1)&0xffffff;}
{u32 t1=r2;{u32&r=t1;r=(r+0x11)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=x0;X[tox(r1)]=t1;}
L11ea:;{SPILL;S.call(r4,0);FILL;}
{int t1=lim(a);u32 t2=r2;{u32&r=t2;r=(r+0x11)&0xffffff;}X[tox(t2)]=t1;}
L11ec:;{int t1=X[atx(r3)];a=(i64)(t1)<<32;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+1)&0xffffff;fz=fe=a;fv=0;r2=(t2)&0xffffff;}
if(fz!=0)goto L11e0;
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.r2=r2;S.m2=m2;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;r2=S.r2;m2=S.m2;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_11f5(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;u32 r2=S.r2;u32 m2=S.m2;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{set1(b,190);}
{int t1=sx(r2);x0=t1;}
{{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{{u32 s=(a>>32)&0xffffff;int n=16;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;}
{int t1=sx(b>>32);u32 t2=r2;{u32&r=t2;r=(r+0x12)&0xffffff;}X[tox(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_11fb(State& S){
i64 a=S.a;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{{u64 q=((i64)127<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0)goto L1205;
{{u32 s=(a>>32)&0xffffff;int n=16;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;}
SPILL;return;
L1205:;{{i64 s=a;int n=17;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_11fe(State& S){
i64 a=S.a;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{{u32 s=(a>>32)&0xffffff;int n=16;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_1200(State& S){
i64 a=S.a;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{{u64 q=((i64)127<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0)goto L1205;
{{u64 q=((i64)64<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
L1205:;{{i64 s=a;int n=17;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_1203(State& S){
i64 a=S.a;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{{u64 q=((i64)64<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{{i64 s=a;int n=17;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.y0=y0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;y0=S.y0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_1207(State& S){
i64 a=S.a;int y0=S.y0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{{u32 s=(a>>32)&0xffffff;int n=16;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;}
{int t1=sx(a>>32);y0=t1;}
{a=((i64)y0*y0<<9);fv=0;fz=fe=a;}
{{i64 s=a;int n=2;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.y0=y0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;y0=S.y0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_120c(State& S){
i64 a=S.a;int y0=S.y0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{{u32 s=(a>>32)&0xffffff;int n=16;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;}
{int t1=sx(a>>32);y0=t1;}
{a=((i64)y0*y0<<9);fv=0;fz=fe=a;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.r5=r5;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;r5=S.r5;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_1210(State& S){
i64 a=S.a;u32 r5=S.r5;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{{u64 q=((i64)5499<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{int t1=sx(a>>32);r5=(t1)&0xffffff;}
{int t1=Y[aty(r5)];a=(i64)(t1)<<32;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.y0=y0;S.r0=r0;S.r2=r2;S.m0=m0;S.m2=m2;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;y0=S.y0;r0=S.r0;r2=S.r2;m0=S.m0;m2=S.m2;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_1215(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int y0=S.y0;u32 r0=S.r0;u32 r2=S.r2;u32 m0=S.m0;u32 m2=S.m2;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{u32 t1=r0;{u32&r=t1;r=(r+0x6a)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{u32 t1=r0;{u32&r=t1;r=(r+0x62)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
goto L121e;
L121e:;{u32 t1=r2;{u32&r=t1;r=(r+0xc)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{{u64 q=((i64)64<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{{u64 q=((i64)64<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{{i64 s=b;int n=17;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{{i64 s=a;int n=15;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{int t1=lim(b);y0=t1;}
{fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;}
{{i64 s=a;int n=2;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.y0=y0;S.r0=r0;S.r2=r2;S.m0=m0;S.m2=m2;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;y0=S.y0;r0=S.r0;r2=S.r2;m0=S.m0;m2=S.m2;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_121a(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int y0=S.y0;u32 r0=S.r0;u32 r2=S.r2;u32 m0=S.m0;u32 m2=S.m2;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{u32 t1=r0;{u32&r=t1;r=(r+0x56)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{u32 t1=r0;{u32&r=t1;r=(r+0x4e)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{u32 t1=r2;{u32&r=t1;r=(r+0xc)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{{u64 q=((i64)64<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{{u64 q=((i64)64<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{{i64 s=b;int n=17;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{{i64 s=a;int n=15;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{int t1=lim(b);y0=t1;}
{fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;}
{{i64 s=a;int n=2;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.y0=y0;S.r0=r0;S.r2=r2;S.m0=m0;S.m2=m2;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;y0=S.y0;r0=S.r0;r2=S.r2;m0=S.m0;m2=S.m2;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_1229(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int y0=S.y0;u32 r0=S.r0;u32 r2=S.r2;u32 m0=S.m0;u32 m2=S.m2;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{u32 t1=r0;{u32&r=t1;r=(r+0x79)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{{u32 s=(a>>32)&0xffffff;int n=16;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;}
{u32 t1=r0;{u32&r=t1;r=(r+0x7a)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{{u64 q=((i64)64<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{{i64 s=b;int n=17;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{u32 t1=r2;{u32&r=t1;r=(r+0xb)&0xffffff;}int t2=X[atx(t1)];y0=t2;}
{int t1=lim(b);x0=t1;}
{int t1=lim(b);b=((i64)y0*x0<<9);fv=0;fz=fe=b;X[0x3]=t1;}
{int t1=sx(a>>32);y0=t1;}
{int t1=lim(b);x0=t1;}
{int t1=X[0x3];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t1;}
{fz=fe=b;fv=0;}
if(fz>=0){fv=__builtin_sub_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;}
{fz=fe=a;fv=0;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.y0=y0;S.r0=r0;S.r2=r2;S.m0=m0;S.m2=m2;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;y0=S.y0;r0=S.r0;r2=S.r2;m0=S.m0;m2=S.m2;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_123c(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int y0=S.y0;u32 r0=S.r0;u32 r2=S.r2;u32 m0=S.m0;u32 m2=S.m2;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{u32 t1=r0;{u32&r=t1;r=(r+0xaa)&0xffffff;}int t2=X[atx(t1)];y0=t2;}
{u32 t1=r0;{u32&r=t1;r=(r+0xa1)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{a=((i64)y0<<32);}
{{u64 q=((i64)64<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{{i64 s=a;int n=17;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{{i64 s=b;int n=15;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{u32 t1=r2;{u32&r=t1;r=(r+0xc)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=lim(a);a=b;y0=t1;}
{fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=-8388608;}
{{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.y0=y0;S.r0=r0;S.r2=r2;S.m0=m0;S.m2=m2;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;y0=S.y0;r0=S.r0;r2=S.r2;m0=S.m0;m2=S.m2;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_124b(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int y0=S.y0;u32 r0=S.r0;u32 r2=S.r2;u32 m0=S.m0;u32 m2=S.m2;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
goto L124b;
L1240:;{a=((i64)y0<<32);}
{{u64 q=((i64)64<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{{i64 s=a;int n=17;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{{i64 s=b;int n=15;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{u32 t1=r2;{u32&r=t1;r=(r+0xc)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=lim(a);a=b;y0=t1;}
{fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=-8388608;}
{{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
SPILL;return;
L124b:;{u32 t1=r0;{u32&r=t1;r=(r+0xb6)&0xffffff;}int t2=X[atx(t1)];y0=t2;}
{u32 t1=r0;{u32&r=t1;r=(r+0xad)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
goto L1240;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.y0=y0;S.r0=r0;S.r2=r2;S.m0=m0;S.m2=m2;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;y0=S.y0;r0=S.r0;r2=S.r2;m0=S.m0;m2=S.m2;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_1250(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int y0=S.y0;u32 r0=S.r0;u32 r2=S.r2;u32 m0=S.m0;u32 m2=S.m2;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
goto L1250;
L1240:;{a=((i64)y0<<32);}
{{u64 q=((i64)64<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{{i64 s=a;int n=17;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{{i64 s=b;int n=15;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{u32 t1=r2;{u32&r=t1;r=(r+0xc)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=lim(a);a=b;y0=t1;}
{fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=-8388608;}
{{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
SPILL;return;
L1250:;{u32 t1=r0;{u32&r=t1;r=(r+0xc2)&0xffffff;}int t2=X[atx(t1)];y0=t2;}
{u32 t1=r0;{u32&r=t1;r=(r+0xb9)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
goto L1240;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.r0=r0;S.r2=r2;S.r4=r4;S.m2=m2;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;r0=S.r0;r2=S.r2;r4=S.r4;m2=S.m2;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_1255(State& S){
i64 a=S.a;int x0=S.x0;u32 r0=S.r0;u32 r2=S.r2;u32 r4=S.r4;u32 m2=S.m2;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{r4=(1746)&0xffffff;}
goto L125e;
L1258:;{u32 t1=r2;{u32&r=t1;r=(r+0x8)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{int t1=sx(r0);x0=t1;}
{int t1=sx(r4);{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;X[0x10]=t1;}
{int t1=sx(r2);X[0x14]=t1;}
if(fz==0){SPILL;f_f66(S);FILL;}
{int t1=X[0x10];r4=(t1)&0xffffff;}
L125e:;{int t1=X[atx(r4)];a=(i64)(t1)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+1)&0xffffff;fz=fe=a;fv=0;r2=(t2)&0xffffff;}
if(fz!=0)goto L1258;
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.r2=r2;S.r3=r3;S.r6=r6;S.r7=r7;S.m2=m2;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL r2=S.r2;r3=S.r3;r6=S.r6;r7=S.r7;m2=S.m2;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_1262(State& S){
u32 r2=S.r2;u32 r3=S.r3;u32 r6=S.r6;u32 r7=S.r7;u32 m2=S.m2;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{int t1=sx(r2);r6=(t1)&0xffffff;}
{int t1=sx(r3);r7=(t1)&0xffffff;}
{u32 t1=r2;{u32&r=t1;r=(r+0x1)&0xffffff;}int t2=X[atx(t1)];r3=(t2)&0xffffff;}
{SPILL;f_1687(S);FILL;}
{int t1=sx(r7);r3=(t1)&0xffffff;}
{int t1=sx(r6);r2=(t1)&0xffffff;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.r1=r1;S.n1=n1;S.m1=m1;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;r1=S.r1;n1=S.n1;m1=S.m1;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_126b(State& S){
i64 a=S.a;int x0=S.x0;u32 r1=S.r1;u32 n1=S.n1;u32 m1=S.m1;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{a=0;fz=fe=0;fv=0;r1=(9481)&0xffffff;}
{int t1=X[0x752];set1(a,t1);}
{int t1=X[0x26];x0=t1;}
{int t1=sx(a>>32);n1=(t1)&0xffffff;}
{{u64 q=((i64)4<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
{u32 t1=r1;{u32&r=t1;r=(r+n1)&0xffffff;}int t2=X[atx(t1)];r1=(t2)&0xffffff;}
if((fz!=0&&(fz<0)==fv))goto L1277;
{SPILL;S.call(r1,0);FILL;}
{int t1=lim(a);X[0x26]=t1;}
SPILL;return;
L1277:;{{u64 q=((i64)8<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz!=0&&(fz<0)==fv))goto L127d;
{int t1=sx(r1);X[0x26]=t1;}
{int t1=sx(r1);a=(i64)(t1)<<32;}
SPILL;return;
L127d:;{a=((i64)x0<<32);}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_127d(State& S){
i64 a=S.a;int x0=S.x0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{a=((i64)x0<<32);}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_127f(State& S){
i64 a=S.a;int x0=S.x0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{a=((i64)x0*x0<<9);fv=0;fz=fe=a;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.y0=y0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;y0=S.y0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_1281(State& S){
i64 a=S.a;int x0=S.x0;int y0=S.y0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{a=((i64)x0*x0<<9);fv=0;fz=fe=a;y0=65536;}
{int t1=lim(a);a=((i64)y0<<32);y0=t1;}
{a=((i64)y0*x0<<9);fv=0;fz=fe=a;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.b=b;S.x0=x0;S.r1=r1;S.r6=r6;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL b=S.b;x0=S.x0;r1=S.r1;r6=S.r6;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_1285(State& S){
i64 b=S.b;int x0=S.x0;u32 r1=S.r1;u32 r6=S.r6;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{u32 t1=r6;int t2=X[atx(t1)];r6=(r6+1)&0xffffff;{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r1=(t2)&0xffffff;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.b=b;S.x0=x0;S.r1=r1;S.r6=r6;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL b=S.b;x0=S.x0;r1=S.r1;r6=S.r6;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_1287(State& S){
i64 b=S.b;int x0=S.x0;u32 r1=S.r1;u32 r6=S.r6;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{u32 t1=r6;int t2=X[atx(t1)];r6=(r6+1)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;r1=(t2)&0xffffff;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.b=b;S.x0=x0;S.x1=x1;S.r1=r1;S.r6=r6;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL b=S.b;x0=S.x0;x1=S.x1;r1=S.r1;r6=S.r6;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_1289(State& S){
i64 b=S.b;int x0=S.x0;int x1=S.x1;u32 r1=S.r1;u32 r6=S.r6;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{u32 t1=r6;int t2=X[atx(t1)];r6=(r6+1)&0xffffff;b=((i64)x1*x0<<9);fv=0;fz=fe=b;r1=(t2)&0xffffff;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.b=b;S.x0=x0;S.r1=r1;S.r6=r6;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL b=S.b;x0=S.x0;r1=S.r1;r6=S.r6;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_128b(State& S){
i64 b=S.b;int x0=S.x0;u32 r1=S.r1;u32 r6=S.r6;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{u32 t1=r6;int t2=X[atx(t1)];r6=(r6+1)&0xffffff;set1(b,(int)(b>>32)&(x0));fz=sx(b>>32);fv=0;r1=(t2)&0xffffff;}
{int t1=sx(b>>32);b=(i64)(t1)<<32;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.r1=r1;S.r6=r6;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;r1=S.r1;r6=S.r6;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_128e(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;u32 r1=S.r1;u32 r6=S.r6;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{u32 t1=r6;int t2=X[atx(t1)];r6=(r6+1)&0xffffff;a=((i64)x0<<32);r1=(t2)&0xffffff;}
{if(a>=b){b=a;fc=0;}else fc=1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.b=b;S.x0=x0;S.r1=r1;S.r6=r6;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL b=S.b;x0=S.x0;r1=S.r1;r6=S.r6;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_1291(State& S){
i64 b=S.b;int x0=S.x0;u32 r1=S.r1;u32 r6=S.r6;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{u32 t1=r6;int t2=X[atx(t1)];r6=(r6+1)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;r1=(t2)&0xffffff;}
if((fz!=0&&(fz<0)==fv)){b=((i64)x0<<32);}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.b=b;S.x0=x0;S.r1=r1;S.r6=r6;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL b=S.b;x0=S.x0;r1=S.r1;r6=S.r6;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_1294(State& S){
i64 b=S.b;int x0=S.x0;u32 r1=S.r1;u32 r6=S.r6;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{u32 t1=r6;int t2=X[atx(t1)];r6=(r6+1)&0xffffff;set1(b,(int)(b>>32)|(x0));fz=sx(b>>32);fv=0;r1=(t2)&0xffffff;}
{int t1=sx(b>>32);b=(i64)(t1)<<32;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.b=b;S.x0=x0;S.r1=r1;S.r6=r6;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL b=S.b;x0=S.x0;r1=S.r1;r6=S.r6;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_1297(State& S){
i64 b=S.b;int x0=S.x0;u32 r1=S.r1;u32 r6=S.r6;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{u32 t1=r6;int t2=X[atx(t1)];r6=(r6+1)&0xffffff;set1(b,(int)(b>>32)^(x0));fz=sx(b>>32);fv=0;r1=(t2)&0xffffff;}
{int t1=sx(b>>32);b=(i64)(t1)<<32;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_129a(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{a=((i64)x0<<32);b=(i64)(0)<<32;}
{{i64 s=a;int n=20;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{set1(b,15);}
{{u64 q=a;b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;set1(a,1);}
{{i64 s=a;int n=(sx(b>>32)&63);fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_12a0(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{b=(i64)(-8388608)<<32;}
{{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;a=(i64)(-8388608)<<32;}
{int t1=lim(b);fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a;x0=t1;}
{fv=__builtin_sub_overflow(a,((i64)x0*x0<<9),&a);fz=fe=a;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n3=n3;S.n4=n4;S.n7=n7;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n3=S.n3;n4=S.n4;n7=S.n7;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_12a5(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n3=S.n3;u32 n4=S.n4;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{int t1=X[0xf];set1(b,t1);}
{{i64 s=b;int n=16;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+1)&0xffffff;{u32 s=(b>>32)&0xffffff;int n=1;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;y0=t2;}
{int t1=sx(b>>32);b=((i64)y0<<32);x0=t1;}
{fv=__builtin_sub_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;}
{int t1=sx(b>>32);u32 t2=r4;r4=(r4-1)&0xffffff;Y[toy(t2)]=t1;}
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
{u32 t1=r3;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r3=(r3+n3)&0xffffff;r4=(r4+n4)&0xffffff;x0=t2;y0=t4;}
{int t1=lim(b);u32 t2=r7;int t3=lim(b);u32 t4=r0;r7=(r7+n7)&0xffffff;r0=(r0+n0)&0xffffff;fz=fe=a;fv=0;X[tox(t2)]=t1;Y[toy(t4)]=t3;}
if(!((fe>>55)!=(fe>>63))){SPILL;S.call(r2,0);return;}
if(fz<0){SPILL;S.call(r2,0);return;}
{r4=(r4-n4)&0xffffff;{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4-1)&0xffffff;{u32 s=(a>>32)&0xffffff;int n=1;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;y0=t2;}
{int t1=sx(a>>32);x0=t1;}
{int t1=X[0xd];b=-((i64)y0*x0<<9);fv=0;fz=fe=b;x0=t1;}
{int t1=X[atx(r4)];set1(b,(int)(b>>32)&(x0));fz=sx(b>>32);fv=0;r1=(t1)&0xffffff;}
{int t1=sx(r0);{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r4=(t1)&0xffffff;}
{int t1=sx(b>>32);X[0xf]=t1;}
SPILL;S.call(r1,0);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n3=n3;S.n4=n4;S.n7=n7;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n3=S.n3;n4=S.n4;n7=S.n7;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_12a5_1(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n3=S.n3;u32 n4=S.n4;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{int t1=X[0xf];set1(b,t1);}
{{i64 s=b;int n=16;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+1)&0xffffff;{u32 s=(b>>32)&0xffffff;int n=1;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;y0=t2;}
{int t1=sx(b>>32);b=((i64)y0<<32);x0=t1;}
{fv=__builtin_sub_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;}
{int t1=sx(b>>32);u32 t2=r4;r4=(r4-1)&0xffffff;Y[toy(t2)]=t1;}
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
{u32 t1=r3;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r3=(r3+n3)&0xffffff;r4=(r4+n4)&0xffffff;x0=t2;y0=t4;}
{int t1=lim(b);u32 t2=r7;int t3=lim(b);u32 t4=r0;r7=(r7+n7)&0xffffff;r0=(r0+n0)&0xffffff;fz=fe=a;fv=0;X[tox(t2)]=t1;Y[toy(t4)]=t3;}
if(!((fe>>55)!=(fe>>63))){SPILL;S.call(r2,1);return;}
if(fz<0){SPILL;S.call(r2,1);return;}
{r4=(r4-n4)&0xffffff;{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4-1)&0xffffff;{u32 s=(a>>32)&0xffffff;int n=1;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;y0=t2;}
{int t1=sx(a>>32);x0=t1;}
{int t1=X[0xd];b=-((i64)y0*x0<<9);fv=0;fz=fe=b;x0=t1;}
{int t1=X[atx(r4)];set1(b,(int)(b>>32)&(x0));fz=sx(b>>32);fv=0;r1=(t1)&0xffffff;}
{int t1=sx(r0);{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r4=(t1)&0xffffff;}
{int t1=sx(b>>32);X[0xf]=t1;}
SPILL;S.call(r1,1);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n3=n3;S.n4=n4;S.n7=n7;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n3=S.n3;n4=S.n4;n7=S.n7;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_12a5_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n3=S.n3;u32 n4=S.n4;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{int t1=X[0xf];set1(b,t1);}
{{i64 s=b;int n=16;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=modu(r4,sx(1),0x17);{u32 s=(b>>32)&0xffffff;int n=1;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;y0=t2;}
{int t1=sx(b>>32);b=((i64)y0<<32);x0=t1;}
{fv=__builtin_sub_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;}
{int t1=sx(b>>32);u32 t2=r4;r4=modu(r4,-sx(1),0x17);Y[toy(t2)]=t1;}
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
if(!((fe>>55)!=(fe>>63))){SPILL;S.call(r2,2);return;}
if(fz<0){SPILL;S.call(r2,2);return;}
{r4=modu(r4,-sx(n4),0x17);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=modu(r4,-sx(1),0x17);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;y0=t2;}
{int t1=sx(a>>32);x0=t1;}
{int t1=X[0xd];b=-((i64)y0*x0<<9);fv=0;fz=fe=b;x0=t1;}
{int t1=X[atx(r4)];set1(b,(int)(b>>32)&(x0));fz=sx(b>>32);fv=0;r1=(t1)&0xffffff;}
{int t1=sx(r0);{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r4=(t1)&0xffffff;}
{int t1=sx(b>>32);X[0xf]=t1;}
SPILL;S.call(r1,2);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n3=n3;S.n4=n4;S.n7=n7;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n3=S.n3;n4=S.n4;n7=S.n7;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_12a5_3(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n3=S.n3;u32 n4=S.n4;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{int t1=X[0xf];set1(b,t1);}
{{i64 s=b;int n=16;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+1)&0xffffff;{u32 s=(b>>32)&0xffffff;int n=1;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;y0=t2;}
{int t1=sx(b>>32);b=((i64)y0<<32);x0=t1;}
{fv=__builtin_sub_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;}
{int t1=sx(b>>32);u32 t2=r4;r4=(r4-1)&0xffffff;Y[toy(t2)]=t1;}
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
if(!((fe>>55)!=(fe>>63))){SPILL;S.call(r2,3);return;}
if(fz<0){SPILL;S.call(r2,3);return;}
{r4=(r4-n4)&0xffffff;{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4-1)&0xffffff;{u32 s=(a>>32)&0xffffff;int n=1;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;y0=t2;}
{int t1=sx(a>>32);x0=t1;}
{int t1=X[0xd];b=-((i64)y0*x0<<9);fv=0;fz=fe=b;x0=t1;}
{int t1=X[atx(r4)];set1(b,(int)(b>>32)&(x0));fz=sx(b>>32);fv=0;r1=(t1)&0xffffff;}
{int t1=sx(r0);{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r4=(t1)&0xffffff;}
{int t1=sx(b>>32);X[0xf]=t1;}
SPILL;S.call(r1,3);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n3=n3;S.n4=n4;S.n7=n7;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n3=S.n3;n4=S.n4;n7=S.n7;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_12a5_4(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n3=S.n3;u32 n4=S.n4;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{int t1=X[0xf];set1(b,t1);}
{{i64 s=b;int n=16;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=wrap(r4,1,0x1f);{u32 s=(b>>32)&0xffffff;int n=1;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;y0=t2;}
{int t1=sx(b>>32);b=((i64)y0<<32);x0=t1;}
{fv=__builtin_sub_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;}
{int t1=sx(b>>32);u32 t2=r4;r4=wrap(r4,-1,0x1f);Y[toy(t2)]=t1;}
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
if(!((fe>>55)!=(fe>>63))){SPILL;S.call(r2,4);return;}
if(fz<0){SPILL;S.call(r2,4);return;}
{r4=wrap(r4,-(int)n4,0x1f);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=wrap(r4,-1,0x1f);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;y0=t2;}
{int t1=sx(a>>32);x0=t1;}
{int t1=X[0xd];b=-((i64)y0*x0<<9);fv=0;fz=fe=b;x0=t1;}
{int t1=X[atx(r4)];set1(b,(int)(b>>32)&(x0));fz=sx(b>>32);fv=0;r1=(t1)&0xffffff;}
{int t1=sx(r0);{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r4=(t1)&0xffffff;}
{int t1=sx(b>>32);X[0xf]=t1;}
SPILL;S.call(r1,4);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n3=n3;S.n4=n4;S.n7=n7;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n3=S.n3;n4=S.n4;n7=S.n7;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_12a5_5(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n3=S.n3;u32 n4=S.n4;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{int t1=X[0xf];set1(b,t1);}
{{i64 s=b;int n=16;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+1)&0xffffff;{u32 s=(b>>32)&0xffffff;int n=1;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;y0=t2;}
{int t1=sx(b>>32);b=((i64)y0<<32);x0=t1;}
{fv=__builtin_sub_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;}
{int t1=sx(b>>32);u32 t2=r4;r4=(r4-1)&0xffffff;Y[toy(t2)]=t1;}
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
void f_12a5_6(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n3=S.n3;u32 n4=S.n4;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{int t1=X[0xf];set1(b,t1);}
{{i64 s=b;int n=16;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=wrap(r4,1,0xf);{u32 s=(b>>32)&0xffffff;int n=1;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;y0=t2;}
{int t1=sx(b>>32);b=((i64)y0<<32);x0=t1;}
{fv=__builtin_sub_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;}
{int t1=sx(b>>32);u32 t2=r4;r4=wrap(r4,-1,0xf);Y[toy(t2)]=t1;}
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
void f_12a5_9(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n3=S.n3;u32 n4=S.n4;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{int t1=X[0xf];set1(b,t1);}
{{i64 s=b;int n=16;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+1)&0xffffff;{u32 s=(b>>32)&0xffffff;int n=1;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;y0=t2;}
{int t1=sx(b>>32);b=((i64)y0<<32);x0=t1;}
{fv=__builtin_sub_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;}
{int t1=sx(b>>32);u32 t2=r4;r4=(r4-1)&0xffffff;Y[toy(t2)]=t1;}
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
void f_12a5_10(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n3=S.n3;u32 n4=S.n4;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{int t1=X[0xf];set1(b,t1);}
{{i64 s=b;int n=16;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+1)&0xffffff;{u32 s=(b>>32)&0xffffff;int n=1;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;y0=t2;}
{int t1=sx(b>>32);b=((i64)y0<<32);x0=t1;}
{fv=__builtin_sub_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;}
{int t1=sx(b>>32);u32 t2=r4;r4=(r4-1)&0xffffff;Y[toy(t2)]=t1;}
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
void f_12a5_11(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n3=S.n3;u32 n4=S.n4;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{int t1=X[0xf];set1(b,t1);}
{{i64 s=b;int n=16;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=modu(r4,sx(1),0x17);{u32 s=(b>>32)&0xffffff;int n=1;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;y0=t2;}
{int t1=sx(b>>32);b=((i64)y0<<32);x0=t1;}
{fv=__builtin_sub_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;}
{int t1=sx(b>>32);u32 t2=r4;r4=modu(r4,-sx(1),0x17);Y[toy(t2)]=t1;}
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
void f_12a5_12(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n3=S.n3;u32 n4=S.n4;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{int t1=X[0xf];set1(b,t1);}
{{i64 s=b;int n=16;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=wrap(r4,1,0xf);{u32 s=(b>>32)&0xffffff;int n=1;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;y0=t2;}
{int t1=sx(b>>32);b=((i64)y0<<32);x0=t1;}
{fv=__builtin_sub_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;}
{int t1=sx(b>>32);u32 t2=r4;r4=wrap(r4,-1,0xf);Y[toy(t2)]=t1;}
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
void f_12a5_13(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n3=S.n3;u32 n4=S.n4;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{int t1=X[0xf];set1(b,t1);}
{{i64 s=b;int n=16;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=wrap(r4,1,0x1f);{u32 s=(b>>32)&0xffffff;int n=1;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;y0=t2;}
{int t1=sx(b>>32);b=((i64)y0<<32);x0=t1;}
{fv=__builtin_sub_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;}
{int t1=sx(b>>32);u32 t2=r4;r4=wrap(r4,-1,0x1f);Y[toy(t2)]=t1;}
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
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n3=n3;S.n4=n4;S.n7=n7;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n3=S.n3;n4=S.n4;n7=S.n7;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_12ab(State& S){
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
{u32 t1=r3;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r3=(r3+n3)&0xffffff;r4=(r4+n4)&0xffffff;x0=t2;y0=t4;}
{int t1=lim(b);u32 t2=r7;int t3=lim(b);u32 t4=r0;r7=(r7+n7)&0xffffff;r0=(r0+n0)&0xffffff;fz=fe=a;fv=0;X[tox(t2)]=t1;Y[toy(t4)]=t3;}
if(!((fe>>55)!=(fe>>63))){SPILL;S.call(r2,0);return;}
if(fz<0){SPILL;S.call(r2,0);return;}
{r4=(r4-n4)&0xffffff;{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4-1)&0xffffff;{u32 s=(a>>32)&0xffffff;int n=1;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;y0=t2;}
{int t1=sx(a>>32);x0=t1;}
{int t1=X[0xd];b=-((i64)y0*x0<<9);fv=0;fz=fe=b;x0=t1;}
{int t1=X[atx(r4)];set1(b,(int)(b>>32)&(x0));fz=sx(b>>32);fv=0;r1=(t1)&0xffffff;}
{int t1=sx(r0);{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r4=(t1)&0xffffff;}
{int t1=sx(b>>32);X[0xf]=t1;}
SPILL;S.call(r1,0);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n3=n3;S.n4=n4;S.n7=n7;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n3=S.n3;n4=S.n4;n7=S.n7;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_12ab_1(State& S){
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
{u32 t1=r3;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r3=(r3+n3)&0xffffff;r4=(r4+n4)&0xffffff;x0=t2;y0=t4;}
{int t1=lim(b);u32 t2=r7;int t3=lim(b);u32 t4=r0;r7=(r7+n7)&0xffffff;r0=(r0+n0)&0xffffff;fz=fe=a;fv=0;X[tox(t2)]=t1;Y[toy(t4)]=t3;}
if(!((fe>>55)!=(fe>>63))){SPILL;S.call(r2,1);return;}
if(fz<0){SPILL;S.call(r2,1);return;}
{r4=(r4-n4)&0xffffff;{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4-1)&0xffffff;{u32 s=(a>>32)&0xffffff;int n=1;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;y0=t2;}
{int t1=sx(a>>32);x0=t1;}
{int t1=X[0xd];b=-((i64)y0*x0<<9);fv=0;fz=fe=b;x0=t1;}
{int t1=X[atx(r4)];set1(b,(int)(b>>32)&(x0));fz=sx(b>>32);fv=0;r1=(t1)&0xffffff;}
{int t1=sx(r0);{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r4=(t1)&0xffffff;}
{int t1=sx(b>>32);X[0xf]=t1;}
SPILL;S.call(r1,1);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n3=n3;S.n4=n4;S.n7=n7;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n3=S.n3;n4=S.n4;n7=S.n7;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_12ab_2(State& S){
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
if(!((fe>>55)!=(fe>>63))){SPILL;S.call(r2,2);return;}
if(fz<0){SPILL;S.call(r2,2);return;}
{r4=modu(r4,-sx(n4),0x17);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=modu(r4,-sx(1),0x17);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;y0=t2;}
{int t1=sx(a>>32);x0=t1;}
{int t1=X[0xd];b=-((i64)y0*x0<<9);fv=0;fz=fe=b;x0=t1;}
{int t1=X[atx(r4)];set1(b,(int)(b>>32)&(x0));fz=sx(b>>32);fv=0;r1=(t1)&0xffffff;}
{int t1=sx(r0);{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r4=(t1)&0xffffff;}
{int t1=sx(b>>32);X[0xf]=t1;}
SPILL;S.call(r1,2);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n3=n3;S.n4=n4;S.n7=n7;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n3=S.n3;n4=S.n4;n7=S.n7;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_12ab_3(State& S){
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
if(!((fe>>55)!=(fe>>63))){SPILL;S.call(r2,3);return;}
if(fz<0){SPILL;S.call(r2,3);return;}
{r4=(r4-n4)&0xffffff;{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4-1)&0xffffff;{u32 s=(a>>32)&0xffffff;int n=1;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;y0=t2;}
{int t1=sx(a>>32);x0=t1;}
{int t1=X[0xd];b=-((i64)y0*x0<<9);fv=0;fz=fe=b;x0=t1;}
{int t1=X[atx(r4)];set1(b,(int)(b>>32)&(x0));fz=sx(b>>32);fv=0;r1=(t1)&0xffffff;}
{int t1=sx(r0);{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r4=(t1)&0xffffff;}
{int t1=sx(b>>32);X[0xf]=t1;}
SPILL;S.call(r1,3);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n3=n3;S.n4=n4;S.n7=n7;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n3=S.n3;n4=S.n4;n7=S.n7;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_12ab_4(State& S){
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
if(!((fe>>55)!=(fe>>63))){SPILL;S.call(r2,4);return;}
if(fz<0){SPILL;S.call(r2,4);return;}
{r4=wrap(r4,-(int)n4,0x1f);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=wrap(r4,-1,0x1f);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;y0=t2;}
{int t1=sx(a>>32);x0=t1;}
{int t1=X[0xd];b=-((i64)y0*x0<<9);fv=0;fz=fe=b;x0=t1;}
{int t1=X[atx(r4)];set1(b,(int)(b>>32)&(x0));fz=sx(b>>32);fv=0;r1=(t1)&0xffffff;}
{int t1=sx(r0);{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r4=(t1)&0xffffff;}
{int t1=sx(b>>32);X[0xf]=t1;}
SPILL;S.call(r1,4);return;
}
#undef SPILL
#undef FILL
}
