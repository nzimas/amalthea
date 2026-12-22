// SPDX-License-Identifier: GPL-3.0-or-later
// The Biofield's synthesis program, partly translated from an instrument's DSP code. Written by a tool, never edited by hand.
#include "vault_biofield_core.hpp"
namespace biofield {
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r3=r3;S.r4=r4;S.r7=r7;S.m1=m1;S.m3=m3;S.m4=m4;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r3=S.r3;r4=S.r4;r7=S.r7;m1=S.m1;m3=S.m3;m4=S.m4;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2943_3(State& S){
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
{int t1=x1;u32 t2=r3;{u32&r=t2;r=wrap(r,-0x2,0xf);}X[tox(t2)]=t1;}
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
{int t1=x1;u32 t2=r3;{u32&r=t2;r=wrap(r,-0x2,0xf);}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r-0x7)&0xffffff;}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r-0x6)&0xffffff;}X[tox(t2)]=t1;}
{int t1=lim(a);u32 t2=r4;{u32&r=t2;r=(r+0x7)&0xffffff;}X[tox(t2)]=t1;}
L29bd:;SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r3=r3;S.r4=r4;S.r7=r7;S.m1=m1;S.m3=m3;S.m4=m4;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r3=S.r3;r4=S.r4;r7=S.r7;m1=S.m1;m3=S.m3;m4=S.m4;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2943_4(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r3=S.r3;u32 r4=S.r4;u32 r7=S.r7;u32 m1=S.m1;u32 m3=S.m3;u32 m4=S.m4;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
goto L2943;
L1856:;SPILL;S.flash(S.x0&0xffffff,S.x1&0xffffff);return;
L2943:;{bool c=(X[0x7]>>0&1)==0;if(c)goto L29bd;}
{u32 t1=r4;{u32&r=t1;r=wrap(r,0x4,0x1f);}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{fz=fe=b;fv=0;x1=10581;}
if(fz==0)goto L29bd;
{u32 t1=r4;{u32&r=t1;r=wrap(r,0x4,0x1f);}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)13312<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)!=fv)goto L29bd;
{{u64 q=((i64)131072<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz!=0&&(fz<0)==fv))goto L29bd;
{x0=10686;}
{int t1=x1;u32 t2=r3;{u32&r=t2;r=modu(r,-sx(0x2),0x17);}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=wrap(r,-0x7,0x1f);}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=wrap(r,-0x6,0x1f);}X[tox(t2)]=t1;}
{u32 t1=r4;{u32&r=t1;r=wrap(r,0x4,0x1f);}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=modu(r7,sx(1),0x2f);a=(i64)(t2)<<32;}
{bool c=(sx(b>>32)>>23&1)==0;if(c)goto L295c;}
{a=0;fz=fe=0;fv=0;b=(i64)(65536)<<32;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=modu(r7,sx(1),0x2f);{u32 s=(b>>32)&0xffffff;int n=1;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;x0=t2;}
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
{u32 t1=r7;int t2=Y[aty(t1)];r7=modu(r7,sx(1),0x2f);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+1)&0xffffff;x1=t2;}
{int t1=sx(b>>8);b=((i64)x1<<32);y0=t1;}
{int t1=Y[aty(r1)];fv=__builtin_sub_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;x1=t1;}
{fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;}
L296e:;{int v=x0;fc=v>>23&1;x0=sx(v^0x800000);}
{int t1=lim(b);u32 t2=r4;r4=wrap(r4,1,0x1f);b=0;fz=fe=0;fv=0;Y[toy(t2)]=t1;}
{set1(b,12);}
{{u64 q=a;fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz!=0&&(fz<0)==fv)){b=a;}
{a=((i64)(x0&0xffffff)*(i64)(x0&0xffffff)<<9);fv=0;fz=fe=a;}
{{i64 s=a;int n=2;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u32 s=(b>>32)&0xffffff;int n=2;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;}
{{u32 s=(b>>32)&0xffffff;int n=2;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{{u64 q=((i64)60806<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{int t1=lim(a);u32 t2=r4;r4=wrap(r4,-1,0x1f);Y[toy(t2)]=t1;}
{int t1=sx(b>>32);u32 t2=r4;{u32&r=t2;r=wrap(r,0x3,0x1f);}Y[toy(t2)]=t1;}
{int t1=X[atx(r4)];a=(i64)(t1)<<32;}
{u32 t1=r4;{u32&r=t1;r=wrap(r,0x5,0x1f);}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{{u64 q=b;fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=4325376;}
{{u32 s=(a>>32)&0xffffff;int n=1;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;}
{set2(a,0);}
{int t1=sx(b>>32);{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x1=t1;}
if((fz<0)!=fv)goto L29bd;
{{u32 s=(b>>32)&0xffffff;int n=15;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;}
{u32 t1=r4;{u32&r=t1;r=wrap(r,0x3,0x1f);}int t2=X[atx(t1)];x0=t2;}
{{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{u32 t1=r4;{u32&r=t1;r=wrap(r,0x6,0x1f);}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{u32 t1=r4;{u32&r=t1;r=wrap(r,0x4,0x1f);}int t2=Y[aty(t1)];y0=t2;}
{int t1=sx(a>>32);u32 t2=r4;{u32&r=t2;r=wrap(r,0x6,0x1f);}X[tox(t2)]=t1;}
{int t1=sx(b>>32);{u64 q=((i64)y0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;r0=(t1)&0xffffff;}
if((fz<0)!=fv)goto L29ab;
{u32 t1=r4;{u32&r=t1;r=wrap(r,0x5,0x1f);}int t2=Y[aty(t1)];y1=t2;}
{bool c=(y1>>9&1)==0;if(c)goto L29b5;}
{u32 t1=r4;{u32&r=t1;r=wrap(r,0x5,0x1f);}int t2=Y[aty(t1)];x0=t2;}
{int t1=sx(a>>32);{u64 q=((i64)y0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;y1=t1;}
if(fz==0)goto L29a0;
{b=0;fz=fe=0;fv=0;a=(i64)(264)<<32;}
{u32 t1=r4;{u32&r=t1;r=wrap(r,0x5,0x1f);}int t2=Y[aty(t1)];set1(b,t2);}
{{u32 s=(b>>32)&0xffffff;int n=15;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;}
{int t1=x1;{u64 q=b;fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t1;}
{{u32 s=(b>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;y0=33024;}
{u32 t1=r4;{u32&r=t1;r=wrap(r,0x6,0x1f);}int t2=Y[aty(t1)];y1=t2;}
{int t1=lim(b);b=a;x1=t1;}
{{u32 s=(b>>32)&0xffffff;int n=15;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{int t1=sx(a>>32);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x0=t1;}
{int t1=y1;u32 t2=r4;{u32&r=t2;r=wrap(r,0x6,0x1f);}X[tox(t2)]=t1;}
{int t1=sx(b>>32);u32 t2=r4;{u32&r=t2;r=wrap(r,0x5,0x1f);}X[tox(t2)]=t1;}
goto L1856;
L29a0:;{u32 t1=r4;{u32&r=t1;r=wrap(r,0x5,0x1f);}int t2=Y[aty(t1)];b=(i64)(t2)<<32;}
{set1(b,(int)(b>>32)&(511));fz=sx(b>>32);fv=0;}
{y0=33024;}
{int t1=sx(b>>32);a=((i64)x1<<32);x0=t1;}
{{u32 s=(b>>32)&0xffffff;int n=15;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x1=0;}
{int t1=sx(a>>32);u32 t2=r4;{u32&r=t2;r=wrap(r,0x5,0x1f);}X[tox(t2)]=t1;}
goto L1856;
L29ab:;{x0=264;}
{int t1=sx(a>>32);a=((i64)x1<<32);y1=t1;}
{b=((i64)x0<<32);x1=0;}
{{u32 s=(b>>32)&0xffffff;int n=15;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;y0=33024;}
{int t1=sx(a>>32);u32 t2=r4;{u32&r=t2;r=wrap(r,0x5,0x1f);}X[tox(t2)]=t1;}
goto L1856;
L29b5:;{a=0;fz=fe=0;fv=0;x0=10874;}
{x1=10685;}
{int t1=x1;u32 t2=r3;{u32&r=t2;r=modu(r,-sx(0x2),0x17);}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=wrap(r,-0x7,0x1f);}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=wrap(r,-0x6,0x1f);}X[tox(t2)]=t1;}
{int t1=lim(a);u32 t2=r4;{u32&r=t2;r=wrap(r,0x7,0x1f);}X[tox(t2)]=t1;}
L29bd:;SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r3=r3;S.r4=r4;S.r7=r7;S.m1=m1;S.m3=m3;S.m4=m4;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r3=S.r3;r4=S.r4;r7=S.r7;m1=S.m1;m3=S.m3;m4=S.m4;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2943_5(State& S){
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
{int t1=x1;u32 t2=r3;{u32&r=t2;r=modu(r,-sx(0x2),0x17);}X[tox(t2)]=t1;}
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
{int t1=x1;u32 t2=r3;{u32&r=t2;r=modu(r,-sx(0x2),0x17);}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r-0x7)&0xffffff;}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r-0x6)&0xffffff;}X[tox(t2)]=t1;}
{int t1=lim(a);u32 t2=r4;{u32&r=t2;r=(r+0x7)&0xffffff;}X[tox(t2)]=t1;}
L29bd:;SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r3=r3;S.r4=r4;S.r7=r7;S.m1=m1;S.m3=m3;S.m4=m4;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r3=S.r3;r4=S.r4;r7=S.r7;m1=S.m1;m3=S.m3;m4=S.m4;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2943_6(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r3=S.r3;u32 r4=S.r4;u32 r7=S.r7;u32 m1=S.m1;u32 m3=S.m3;u32 m4=S.m4;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
goto L2943;
L1856:;SPILL;S.flash(S.x0&0xffffff,S.x1&0xffffff);return;
L2943:;{bool c=(X[0x7]>>0&1)==0;if(c)goto L29bd;}
{u32 t1=r4;{u32&r=t1;r=wrap(r,0x4,0xf);}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{fz=fe=b;fv=0;x1=10581;}
if(fz==0)goto L29bd;
{u32 t1=r4;{u32&r=t1;r=wrap(r,0x4,0xf);}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)13312<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)!=fv)goto L29bd;
{{u64 q=((i64)131072<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz!=0&&(fz<0)==fv))goto L29bd;
{x0=10686;}
{int t1=x1;u32 t2=r3;{u32&r=t2;r=wrap(r,-0x2,0x7);}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=wrap(r,-0x7,0xf);}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=wrap(r,-0x6,0xf);}X[tox(t2)]=t1;}
{u32 t1=r4;{u32&r=t1;r=wrap(r,0x4,0xf);}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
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
{int t1=lim(b);u32 t2=r4;r4=wrap(r4,1,0xf);b=0;fz=fe=0;fv=0;Y[toy(t2)]=t1;}
{set1(b,12);}
{{u64 q=a;fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz!=0&&(fz<0)==fv)){b=a;}
{a=((i64)(x0&0xffffff)*(i64)(x0&0xffffff)<<9);fv=0;fz=fe=a;}
{{i64 s=a;int n=2;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u32 s=(b>>32)&0xffffff;int n=2;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;}
{{u32 s=(b>>32)&0xffffff;int n=2;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{{u64 q=((i64)60806<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{int t1=lim(a);u32 t2=r4;r4=wrap(r4,-1,0xf);Y[toy(t2)]=t1;}
{int t1=sx(b>>32);u32 t2=r4;{u32&r=t2;r=wrap(r,0x3,0xf);}Y[toy(t2)]=t1;}
{int t1=X[atx(r4)];a=(i64)(t1)<<32;}
{u32 t1=r4;{u32&r=t1;r=wrap(r,0x5,0xf);}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{{u64 q=b;fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=4325376;}
{{u32 s=(a>>32)&0xffffff;int n=1;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;}
{set2(a,0);}
{int t1=sx(b>>32);{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x1=t1;}
if((fz<0)!=fv)goto L29bd;
{{u32 s=(b>>32)&0xffffff;int n=15;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;}
{u32 t1=r4;{u32&r=t1;r=wrap(r,0x3,0xf);}int t2=X[atx(t1)];x0=t2;}
{{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{u32 t1=r4;{u32&r=t1;r=wrap(r,0x6,0xf);}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{u32 t1=r4;{u32&r=t1;r=wrap(r,0x4,0xf);}int t2=Y[aty(t1)];y0=t2;}
{int t1=sx(a>>32);u32 t2=r4;{u32&r=t2;r=wrap(r,0x6,0xf);}X[tox(t2)]=t1;}
{int t1=sx(b>>32);{u64 q=((i64)y0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;r0=(t1)&0xffffff;}
if((fz<0)!=fv)goto L29ab;
{u32 t1=r4;{u32&r=t1;r=wrap(r,0x5,0xf);}int t2=Y[aty(t1)];y1=t2;}
{bool c=(y1>>9&1)==0;if(c)goto L29b5;}
{u32 t1=r4;{u32&r=t1;r=wrap(r,0x5,0xf);}int t2=Y[aty(t1)];x0=t2;}
{int t1=sx(a>>32);{u64 q=((i64)y0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;y1=t1;}
if(fz==0)goto L29a0;
{b=0;fz=fe=0;fv=0;a=(i64)(264)<<32;}
{u32 t1=r4;{u32&r=t1;r=wrap(r,0x5,0xf);}int t2=Y[aty(t1)];set1(b,t2);}
{{u32 s=(b>>32)&0xffffff;int n=15;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;}
{int t1=x1;{u64 q=b;fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t1;}
{{u32 s=(b>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;y0=33024;}
{u32 t1=r4;{u32&r=t1;r=wrap(r,0x6,0xf);}int t2=Y[aty(t1)];y1=t2;}
{int t1=lim(b);b=a;x1=t1;}
{{u32 s=(b>>32)&0xffffff;int n=15;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{int t1=sx(a>>32);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x0=t1;}
{int t1=y1;u32 t2=r4;{u32&r=t2;r=wrap(r,0x6,0xf);}X[tox(t2)]=t1;}
{int t1=sx(b>>32);u32 t2=r4;{u32&r=t2;r=wrap(r,0x5,0xf);}X[tox(t2)]=t1;}
goto L1856;
L29a0:;{u32 t1=r4;{u32&r=t1;r=wrap(r,0x5,0xf);}int t2=Y[aty(t1)];b=(i64)(t2)<<32;}
{set1(b,(int)(b>>32)&(511));fz=sx(b>>32);fv=0;}
{y0=33024;}
{int t1=sx(b>>32);a=((i64)x1<<32);x0=t1;}
{{u32 s=(b>>32)&0xffffff;int n=15;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x1=0;}
{int t1=sx(a>>32);u32 t2=r4;{u32&r=t2;r=wrap(r,0x5,0xf);}X[tox(t2)]=t1;}
goto L1856;
L29ab:;{x0=264;}
{int t1=sx(a>>32);a=((i64)x1<<32);y1=t1;}
{b=((i64)x0<<32);x1=0;}
{{u32 s=(b>>32)&0xffffff;int n=15;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;y0=33024;}
{int t1=sx(a>>32);u32 t2=r4;{u32&r=t2;r=wrap(r,0x5,0xf);}X[tox(t2)]=t1;}
goto L1856;
L29b5:;{a=0;fz=fe=0;fv=0;x0=10874;}
{x1=10685;}
{int t1=x1;u32 t2=r3;{u32&r=t2;r=wrap(r,-0x2,0x7);}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=wrap(r,-0x7,0xf);}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=wrap(r,-0x6,0xf);}X[tox(t2)]=t1;}
{int t1=lim(a);u32 t2=r4;{u32&r=t2;r=wrap(r,0x7,0xf);}X[tox(t2)]=t1;}
L29bd:;SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r3=r3;S.r4=r4;S.r7=r7;S.m1=m1;S.m3=m3;S.m4=m4;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r3=S.r3;r4=S.r4;r7=S.r7;m1=S.m1;m3=S.m3;m4=S.m4;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2955(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r3=S.r3;u32 r4=S.r4;u32 r7=S.r7;u32 m1=S.m1;u32 m3=S.m3;u32 m4=S.m4;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
goto L2955;
L1856:;SPILL;S.flash(S.x0&0xffffff,S.x1&0xffffff);return;
L2955:;{u32 t1=r4;{u32&r=t1;r=(r+0x4)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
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
void f_2955_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r3=S.r3;u32 r4=S.r4;u32 r7=S.r7;u32 m1=S.m1;u32 m3=S.m3;u32 m4=S.m4;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
goto L2955;
L1856:;SPILL;S.flash(S.x0&0xffffff,S.x1&0xffffff);return;
L2955:;{u32 t1=r4;{u32&r=t1;r=modu(r,sx(0x4),0x17);}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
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
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r3=r3;S.r4=r4;S.r7=r7;S.m1=m1;S.m3=m3;S.m4=m4;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r3=S.r3;r4=S.r4;r7=S.r7;m1=S.m1;m3=S.m3;m4=S.m4;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2955_3(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r3=S.r3;u32 r4=S.r4;u32 r7=S.r7;u32 m1=S.m1;u32 m3=S.m3;u32 m4=S.m4;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
goto L2955;
L1856:;SPILL;S.flash(S.x0&0xffffff,S.x1&0xffffff);return;
L2955:;{u32 t1=r4;{u32&r=t1;r=(r+0x4)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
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
{int t1=x1;u32 t2=r3;{u32&r=t2;r=wrap(r,-0x2,0xf);}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r-0x7)&0xffffff;}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r-0x6)&0xffffff;}X[tox(t2)]=t1;}
{int t1=lim(a);u32 t2=r4;{u32&r=t2;r=(r+0x7)&0xffffff;}X[tox(t2)]=t1;}
L29bd:;SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r3=r3;S.r4=r4;S.r7=r7;S.m1=m1;S.m3=m3;S.m4=m4;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r3=S.r3;r4=S.r4;r7=S.r7;m1=S.m1;m3=S.m3;m4=S.m4;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2955_4(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r3=S.r3;u32 r4=S.r4;u32 r7=S.r7;u32 m1=S.m1;u32 m3=S.m3;u32 m4=S.m4;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
goto L2955;
L1856:;SPILL;S.flash(S.x0&0xffffff,S.x1&0xffffff);return;
L2955:;{u32 t1=r4;{u32&r=t1;r=wrap(r,0x4,0x1f);}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=modu(r7,sx(1),0x2f);a=(i64)(t2)<<32;}
{bool c=(sx(b>>32)>>23&1)==0;if(c)goto L295c;}
{a=0;fz=fe=0;fv=0;b=(i64)(65536)<<32;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=modu(r7,sx(1),0x2f);{u32 s=(b>>32)&0xffffff;int n=1;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;x0=t2;}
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
{u32 t1=r7;int t2=Y[aty(t1)];r7=modu(r7,sx(1),0x2f);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+1)&0xffffff;x1=t2;}
{int t1=sx(b>>8);b=((i64)x1<<32);y0=t1;}
{int t1=Y[aty(r1)];fv=__builtin_sub_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;x1=t1;}
{fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;}
L296e:;{int v=x0;fc=v>>23&1;x0=sx(v^0x800000);}
{int t1=lim(b);u32 t2=r4;r4=wrap(r4,1,0x1f);b=0;fz=fe=0;fv=0;Y[toy(t2)]=t1;}
{set1(b,12);}
{{u64 q=a;fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz!=0&&(fz<0)==fv)){b=a;}
{a=((i64)(x0&0xffffff)*(i64)(x0&0xffffff)<<9);fv=0;fz=fe=a;}
{{i64 s=a;int n=2;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u32 s=(b>>32)&0xffffff;int n=2;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;}
{{u32 s=(b>>32)&0xffffff;int n=2;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{{u64 q=((i64)60806<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{int t1=lim(a);u32 t2=r4;r4=wrap(r4,-1,0x1f);Y[toy(t2)]=t1;}
{int t1=sx(b>>32);u32 t2=r4;{u32&r=t2;r=wrap(r,0x3,0x1f);}Y[toy(t2)]=t1;}
{int t1=X[atx(r4)];a=(i64)(t1)<<32;}
{u32 t1=r4;{u32&r=t1;r=wrap(r,0x5,0x1f);}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{{u64 q=b;fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=4325376;}
{{u32 s=(a>>32)&0xffffff;int n=1;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;}
{set2(a,0);}
{int t1=sx(b>>32);{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x1=t1;}
if((fz<0)!=fv)goto L29bd;
{{u32 s=(b>>32)&0xffffff;int n=15;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;}
{u32 t1=r4;{u32&r=t1;r=wrap(r,0x3,0x1f);}int t2=X[atx(t1)];x0=t2;}
{{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{u32 t1=r4;{u32&r=t1;r=wrap(r,0x6,0x1f);}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{u32 t1=r4;{u32&r=t1;r=wrap(r,0x4,0x1f);}int t2=Y[aty(t1)];y0=t2;}
{int t1=sx(a>>32);u32 t2=r4;{u32&r=t2;r=wrap(r,0x6,0x1f);}X[tox(t2)]=t1;}
{int t1=sx(b>>32);{u64 q=((i64)y0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;r0=(t1)&0xffffff;}
if((fz<0)!=fv)goto L29ab;
{u32 t1=r4;{u32&r=t1;r=wrap(r,0x5,0x1f);}int t2=Y[aty(t1)];y1=t2;}
{bool c=(y1>>9&1)==0;if(c)goto L29b5;}
{u32 t1=r4;{u32&r=t1;r=wrap(r,0x5,0x1f);}int t2=Y[aty(t1)];x0=t2;}
{int t1=sx(a>>32);{u64 q=((i64)y0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;y1=t1;}
if(fz==0)goto L29a0;
{b=0;fz=fe=0;fv=0;a=(i64)(264)<<32;}
{u32 t1=r4;{u32&r=t1;r=wrap(r,0x5,0x1f);}int t2=Y[aty(t1)];set1(b,t2);}
{{u32 s=(b>>32)&0xffffff;int n=15;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;}
{int t1=x1;{u64 q=b;fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t1;}
{{u32 s=(b>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;y0=33024;}
{u32 t1=r4;{u32&r=t1;r=wrap(r,0x6,0x1f);}int t2=Y[aty(t1)];y1=t2;}
{int t1=lim(b);b=a;x1=t1;}
{{u32 s=(b>>32)&0xffffff;int n=15;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{int t1=sx(a>>32);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x0=t1;}
{int t1=y1;u32 t2=r4;{u32&r=t2;r=wrap(r,0x6,0x1f);}X[tox(t2)]=t1;}
{int t1=sx(b>>32);u32 t2=r4;{u32&r=t2;r=wrap(r,0x5,0x1f);}X[tox(t2)]=t1;}
goto L1856;
L29a0:;{u32 t1=r4;{u32&r=t1;r=wrap(r,0x5,0x1f);}int t2=Y[aty(t1)];b=(i64)(t2)<<32;}
{set1(b,(int)(b>>32)&(511));fz=sx(b>>32);fv=0;}
{y0=33024;}
{int t1=sx(b>>32);a=((i64)x1<<32);x0=t1;}
{{u32 s=(b>>32)&0xffffff;int n=15;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x1=0;}
{int t1=sx(a>>32);u32 t2=r4;{u32&r=t2;r=wrap(r,0x5,0x1f);}X[tox(t2)]=t1;}
goto L1856;
L29ab:;{x0=264;}
{int t1=sx(a>>32);a=((i64)x1<<32);y1=t1;}
{b=((i64)x0<<32);x1=0;}
{{u32 s=(b>>32)&0xffffff;int n=15;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;y0=33024;}
{int t1=sx(a>>32);u32 t2=r4;{u32&r=t2;r=wrap(r,0x5,0x1f);}X[tox(t2)]=t1;}
goto L1856;
L29b5:;{a=0;fz=fe=0;fv=0;x0=10874;}
{x1=10685;}
{int t1=x1;u32 t2=r3;{u32&r=t2;r=modu(r,-sx(0x2),0x17);}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=wrap(r,-0x7,0x1f);}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=wrap(r,-0x6,0x1f);}X[tox(t2)]=t1;}
{int t1=lim(a);u32 t2=r4;{u32&r=t2;r=wrap(r,0x7,0x1f);}X[tox(t2)]=t1;}
L29bd:;SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r3=r3;S.r4=r4;S.r7=r7;S.m1=m1;S.m3=m3;S.m4=m4;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r3=S.r3;r4=S.r4;r7=S.r7;m1=S.m1;m3=S.m3;m4=S.m4;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2955_5(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r3=S.r3;u32 r4=S.r4;u32 r7=S.r7;u32 m1=S.m1;u32 m3=S.m3;u32 m4=S.m4;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
goto L2955;
L1856:;SPILL;S.flash(S.x0&0xffffff,S.x1&0xffffff);return;
L2955:;{u32 t1=r4;{u32&r=t1;r=(r+0x4)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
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
{int t1=x1;u32 t2=r3;{u32&r=t2;r=modu(r,-sx(0x2),0x17);}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r-0x7)&0xffffff;}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r-0x6)&0xffffff;}X[tox(t2)]=t1;}
{int t1=lim(a);u32 t2=r4;{u32&r=t2;r=(r+0x7)&0xffffff;}X[tox(t2)]=t1;}
L29bd:;SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r3=r3;S.r4=r4;S.r7=r7;S.m1=m1;S.m3=m3;S.m4=m4;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r3=S.r3;r4=S.r4;r7=S.r7;m1=S.m1;m3=S.m3;m4=S.m4;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2955_6(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r3=S.r3;u32 r4=S.r4;u32 r7=S.r7;u32 m1=S.m1;u32 m3=S.m3;u32 m4=S.m4;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
goto L2955;
L1856:;SPILL;S.flash(S.x0&0xffffff,S.x1&0xffffff);return;
L2955:;{u32 t1=r4;{u32&r=t1;r=wrap(r,0x4,0xf);}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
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
{int t1=lim(b);u32 t2=r4;r4=wrap(r4,1,0xf);b=0;fz=fe=0;fv=0;Y[toy(t2)]=t1;}
{set1(b,12);}
{{u64 q=a;fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz!=0&&(fz<0)==fv)){b=a;}
{a=((i64)(x0&0xffffff)*(i64)(x0&0xffffff)<<9);fv=0;fz=fe=a;}
{{i64 s=a;int n=2;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u32 s=(b>>32)&0xffffff;int n=2;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;}
{{u32 s=(b>>32)&0xffffff;int n=2;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{{u64 q=((i64)60806<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{int t1=lim(a);u32 t2=r4;r4=wrap(r4,-1,0xf);Y[toy(t2)]=t1;}
{int t1=sx(b>>32);u32 t2=r4;{u32&r=t2;r=wrap(r,0x3,0xf);}Y[toy(t2)]=t1;}
{int t1=X[atx(r4)];a=(i64)(t1)<<32;}
{u32 t1=r4;{u32&r=t1;r=wrap(r,0x5,0xf);}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{{u64 q=b;fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=4325376;}
{{u32 s=(a>>32)&0xffffff;int n=1;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;}
{set2(a,0);}
{int t1=sx(b>>32);{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x1=t1;}
if((fz<0)!=fv)goto L29bd;
{{u32 s=(b>>32)&0xffffff;int n=15;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;}
{u32 t1=r4;{u32&r=t1;r=wrap(r,0x3,0xf);}int t2=X[atx(t1)];x0=t2;}
{{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{u32 t1=r4;{u32&r=t1;r=wrap(r,0x6,0xf);}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{u32 t1=r4;{u32&r=t1;r=wrap(r,0x4,0xf);}int t2=Y[aty(t1)];y0=t2;}
{int t1=sx(a>>32);u32 t2=r4;{u32&r=t2;r=wrap(r,0x6,0xf);}X[tox(t2)]=t1;}
{int t1=sx(b>>32);{u64 q=((i64)y0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;r0=(t1)&0xffffff;}
if((fz<0)!=fv)goto L29ab;
{u32 t1=r4;{u32&r=t1;r=wrap(r,0x5,0xf);}int t2=Y[aty(t1)];y1=t2;}
{bool c=(y1>>9&1)==0;if(c)goto L29b5;}
{u32 t1=r4;{u32&r=t1;r=wrap(r,0x5,0xf);}int t2=Y[aty(t1)];x0=t2;}
{int t1=sx(a>>32);{u64 q=((i64)y0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;y1=t1;}
if(fz==0)goto L29a0;
{b=0;fz=fe=0;fv=0;a=(i64)(264)<<32;}
{u32 t1=r4;{u32&r=t1;r=wrap(r,0x5,0xf);}int t2=Y[aty(t1)];set1(b,t2);}
{{u32 s=(b>>32)&0xffffff;int n=15;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;}
{int t1=x1;{u64 q=b;fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t1;}
{{u32 s=(b>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;y0=33024;}
{u32 t1=r4;{u32&r=t1;r=wrap(r,0x6,0xf);}int t2=Y[aty(t1)];y1=t2;}
{int t1=lim(b);b=a;x1=t1;}
{{u32 s=(b>>32)&0xffffff;int n=15;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{int t1=sx(a>>32);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x0=t1;}
{int t1=y1;u32 t2=r4;{u32&r=t2;r=wrap(r,0x6,0xf);}X[tox(t2)]=t1;}
{int t1=sx(b>>32);u32 t2=r4;{u32&r=t2;r=wrap(r,0x5,0xf);}X[tox(t2)]=t1;}
goto L1856;
L29a0:;{u32 t1=r4;{u32&r=t1;r=wrap(r,0x5,0xf);}int t2=Y[aty(t1)];b=(i64)(t2)<<32;}
{set1(b,(int)(b>>32)&(511));fz=sx(b>>32);fv=0;}
{y0=33024;}
{int t1=sx(b>>32);a=((i64)x1<<32);x0=t1;}
{{u32 s=(b>>32)&0xffffff;int n=15;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x1=0;}
{int t1=sx(a>>32);u32 t2=r4;{u32&r=t2;r=wrap(r,0x5,0xf);}X[tox(t2)]=t1;}
goto L1856;
L29ab:;{x0=264;}
{int t1=sx(a>>32);a=((i64)x1<<32);y1=t1;}
{b=((i64)x0<<32);x1=0;}
{{u32 s=(b>>32)&0xffffff;int n=15;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;y0=33024;}
{int t1=sx(a>>32);u32 t2=r4;{u32&r=t2;r=wrap(r,0x5,0xf);}X[tox(t2)]=t1;}
goto L1856;
L29b5:;{a=0;fz=fe=0;fv=0;x0=10874;}
{x1=10685;}
{int t1=x1;u32 t2=r3;{u32&r=t2;r=wrap(r,-0x2,0x7);}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=wrap(r,-0x7,0xf);}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=wrap(r,-0x6,0xf);}X[tox(t2)]=t1;}
{int t1=lim(a);u32 t2=r4;{u32&r=t2;r=wrap(r,0x7,0xf);}X[tox(t2)]=t1;}
L29bd:;SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r3=r3;S.r4=r4;S.m3=m3;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r3=S.r3;r4=S.r4;m3=S.m3;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2980(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r3=S.r3;u32 r4=S.r4;u32 m3=S.m3;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
goto L2980;
L1856:;SPILL;S.flash(S.x0&0xffffff,S.x1&0xffffff);return;
L2980:;{int t1=sx(b>>32);{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x1=t1;}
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
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r3=r3;S.r4=r4;S.m3=m3;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r3=S.r3;r4=S.r4;m3=S.m3;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2980_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r3=S.r3;u32 r4=S.r4;u32 m3=S.m3;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
goto L2980;
L1856:;SPILL;S.flash(S.x0&0xffffff,S.x1&0xffffff);return;
L2980:;{int t1=sx(b>>32);{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x1=t1;}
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
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r3=r3;S.r4=r4;S.m3=m3;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r3=S.r3;r4=S.r4;m3=S.m3;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2980_3(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r3=S.r3;u32 r4=S.r4;u32 m3=S.m3;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
goto L2980;
L1856:;SPILL;S.flash(S.x0&0xffffff,S.x1&0xffffff);return;
L2980:;{int t1=sx(b>>32);{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x1=t1;}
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
{int t1=x1;u32 t2=r3;{u32&r=t2;r=wrap(r,-0x2,0xf);}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r-0x7)&0xffffff;}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r-0x6)&0xffffff;}X[tox(t2)]=t1;}
{int t1=lim(a);u32 t2=r4;{u32&r=t2;r=(r+0x7)&0xffffff;}X[tox(t2)]=t1;}
L29bd:;SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r3=r3;S.r4=r4;S.m3=m3;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r3=S.r3;r4=S.r4;m3=S.m3;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2980_4(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r3=S.r3;u32 r4=S.r4;u32 m3=S.m3;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
goto L2980;
L1856:;SPILL;S.flash(S.x0&0xffffff,S.x1&0xffffff);return;
L2980:;{int t1=sx(b>>32);{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x1=t1;}
if((fz<0)!=fv)goto L29bd;
{{u32 s=(b>>32)&0xffffff;int n=15;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;}
{u32 t1=r4;{u32&r=t1;r=wrap(r,0x3,0x1f);}int t2=X[atx(t1)];x0=t2;}
{{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{u32 t1=r4;{u32&r=t1;r=wrap(r,0x6,0x1f);}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{u32 t1=r4;{u32&r=t1;r=wrap(r,0x4,0x1f);}int t2=Y[aty(t1)];y0=t2;}
{int t1=sx(a>>32);u32 t2=r4;{u32&r=t2;r=wrap(r,0x6,0x1f);}X[tox(t2)]=t1;}
{int t1=sx(b>>32);{u64 q=((i64)y0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;r0=(t1)&0xffffff;}
if((fz<0)!=fv)goto L29ab;
{u32 t1=r4;{u32&r=t1;r=wrap(r,0x5,0x1f);}int t2=Y[aty(t1)];y1=t2;}
{bool c=(y1>>9&1)==0;if(c)goto L29b5;}
{u32 t1=r4;{u32&r=t1;r=wrap(r,0x5,0x1f);}int t2=Y[aty(t1)];x0=t2;}
{int t1=sx(a>>32);{u64 q=((i64)y0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;y1=t1;}
if(fz==0)goto L29a0;
{b=0;fz=fe=0;fv=0;a=(i64)(264)<<32;}
{u32 t1=r4;{u32&r=t1;r=wrap(r,0x5,0x1f);}int t2=Y[aty(t1)];set1(b,t2);}
{{u32 s=(b>>32)&0xffffff;int n=15;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;}
{int t1=x1;{u64 q=b;fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t1;}
{{u32 s=(b>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;y0=33024;}
{u32 t1=r4;{u32&r=t1;r=wrap(r,0x6,0x1f);}int t2=Y[aty(t1)];y1=t2;}
{int t1=lim(b);b=a;x1=t1;}
{{u32 s=(b>>32)&0xffffff;int n=15;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{int t1=sx(a>>32);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x0=t1;}
{int t1=y1;u32 t2=r4;{u32&r=t2;r=wrap(r,0x6,0x1f);}X[tox(t2)]=t1;}
{int t1=sx(b>>32);u32 t2=r4;{u32&r=t2;r=wrap(r,0x5,0x1f);}X[tox(t2)]=t1;}
goto L1856;
L29a0:;{u32 t1=r4;{u32&r=t1;r=wrap(r,0x5,0x1f);}int t2=Y[aty(t1)];b=(i64)(t2)<<32;}
{set1(b,(int)(b>>32)&(511));fz=sx(b>>32);fv=0;}
{y0=33024;}
{int t1=sx(b>>32);a=((i64)x1<<32);x0=t1;}
{{u32 s=(b>>32)&0xffffff;int n=15;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x1=0;}
{int t1=sx(a>>32);u32 t2=r4;{u32&r=t2;r=wrap(r,0x5,0x1f);}X[tox(t2)]=t1;}
goto L1856;
L29ab:;{x0=264;}
{int t1=sx(a>>32);a=((i64)x1<<32);y1=t1;}
{b=((i64)x0<<32);x1=0;}
{{u32 s=(b>>32)&0xffffff;int n=15;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;y0=33024;}
{int t1=sx(a>>32);u32 t2=r4;{u32&r=t2;r=wrap(r,0x5,0x1f);}X[tox(t2)]=t1;}
goto L1856;
L29b5:;{a=0;fz=fe=0;fv=0;x0=10874;}
{x1=10685;}
{int t1=x1;u32 t2=r3;{u32&r=t2;r=modu(r,-sx(0x2),0x17);}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=wrap(r,-0x7,0x1f);}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=wrap(r,-0x6,0x1f);}X[tox(t2)]=t1;}
{int t1=lim(a);u32 t2=r4;{u32&r=t2;r=wrap(r,0x7,0x1f);}X[tox(t2)]=t1;}
L29bd:;SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r3=r3;S.r4=r4;S.m3=m3;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r3=S.r3;r4=S.r4;m3=S.m3;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2980_5(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r3=S.r3;u32 r4=S.r4;u32 m3=S.m3;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
goto L2980;
L1856:;SPILL;S.flash(S.x0&0xffffff,S.x1&0xffffff);return;
L2980:;{int t1=sx(b>>32);{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x1=t1;}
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
{int t1=x1;u32 t2=r3;{u32&r=t2;r=modu(r,-sx(0x2),0x17);}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r-0x7)&0xffffff;}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r-0x6)&0xffffff;}X[tox(t2)]=t1;}
{int t1=lim(a);u32 t2=r4;{u32&r=t2;r=(r+0x7)&0xffffff;}X[tox(t2)]=t1;}
L29bd:;SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r3=r3;S.r4=r4;S.m3=m3;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r3=S.r3;r4=S.r4;m3=S.m3;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2980_6(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r3=S.r3;u32 r4=S.r4;u32 m3=S.m3;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
goto L2980;
L1856:;SPILL;S.flash(S.x0&0xffffff,S.x1&0xffffff);return;
L2980:;{int t1=sx(b>>32);{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x1=t1;}
if((fz<0)!=fv)goto L29bd;
{{u32 s=(b>>32)&0xffffff;int n=15;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;}
{u32 t1=r4;{u32&r=t1;r=wrap(r,0x3,0xf);}int t2=X[atx(t1)];x0=t2;}
{{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{u32 t1=r4;{u32&r=t1;r=wrap(r,0x6,0xf);}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{u32 t1=r4;{u32&r=t1;r=wrap(r,0x4,0xf);}int t2=Y[aty(t1)];y0=t2;}
{int t1=sx(a>>32);u32 t2=r4;{u32&r=t2;r=wrap(r,0x6,0xf);}X[tox(t2)]=t1;}
{int t1=sx(b>>32);{u64 q=((i64)y0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;r0=(t1)&0xffffff;}
if((fz<0)!=fv)goto L29ab;
{u32 t1=r4;{u32&r=t1;r=wrap(r,0x5,0xf);}int t2=Y[aty(t1)];y1=t2;}
{bool c=(y1>>9&1)==0;if(c)goto L29b5;}
{u32 t1=r4;{u32&r=t1;r=wrap(r,0x5,0xf);}int t2=Y[aty(t1)];x0=t2;}
{int t1=sx(a>>32);{u64 q=((i64)y0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;y1=t1;}
if(fz==0)goto L29a0;
{b=0;fz=fe=0;fv=0;a=(i64)(264)<<32;}
{u32 t1=r4;{u32&r=t1;r=wrap(r,0x5,0xf);}int t2=Y[aty(t1)];set1(b,t2);}
{{u32 s=(b>>32)&0xffffff;int n=15;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;}
{int t1=x1;{u64 q=b;fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t1;}
{{u32 s=(b>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;y0=33024;}
{u32 t1=r4;{u32&r=t1;r=wrap(r,0x6,0xf);}int t2=Y[aty(t1)];y1=t2;}
{int t1=lim(b);b=a;x1=t1;}
{{u32 s=(b>>32)&0xffffff;int n=15;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{int t1=sx(a>>32);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x0=t1;}
{int t1=y1;u32 t2=r4;{u32&r=t2;r=wrap(r,0x6,0xf);}X[tox(t2)]=t1;}
{int t1=sx(b>>32);u32 t2=r4;{u32&r=t2;r=wrap(r,0x5,0xf);}X[tox(t2)]=t1;}
goto L1856;
L29a0:;{u32 t1=r4;{u32&r=t1;r=wrap(r,0x5,0xf);}int t2=Y[aty(t1)];b=(i64)(t2)<<32;}
{set1(b,(int)(b>>32)&(511));fz=sx(b>>32);fv=0;}
{y0=33024;}
{int t1=sx(b>>32);a=((i64)x1<<32);x0=t1;}
{{u32 s=(b>>32)&0xffffff;int n=15;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x1=0;}
{int t1=sx(a>>32);u32 t2=r4;{u32&r=t2;r=wrap(r,0x5,0xf);}X[tox(t2)]=t1;}
goto L1856;
L29ab:;{x0=264;}
{int t1=sx(a>>32);a=((i64)x1<<32);y1=t1;}
{b=((i64)x0<<32);x1=0;}
{{u32 s=(b>>32)&0xffffff;int n=15;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;y0=33024;}
{int t1=sx(a>>32);u32 t2=r4;{u32&r=t2;r=wrap(r,0x5,0xf);}X[tox(t2)]=t1;}
goto L1856;
L29b5:;{a=0;fz=fe=0;fv=0;x0=10874;}
{x1=10685;}
{int t1=x1;u32 t2=r3;{u32&r=t2;r=wrap(r,-0x2,0x7);}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=wrap(r,-0x7,0xf);}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=wrap(r,-0x6,0xf);}X[tox(t2)]=t1;}
{int t1=lim(a);u32 t2=r4;{u32&r=t2;r=wrap(r,0x7,0xf);}X[tox(t2)]=t1;}
L29bd:;SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_29bd(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r6=r6;S.r7=r7;S.n0=n0;S.n3=n3;S.n4=n4;S.n6=n6;S.n7=n7;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m6=m6;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r6=S.r6;r7=S.r7;n0=S.n0;n3=S.n3;n4=S.n4;n6=S.n6;n7=S.n7;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m6=S.m6;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_29be(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r6=S.r6;u32 r7=S.r7;u32 n0=S.n0;u32 n3=S.n3;u32 n4=S.n4;u32 n6=S.n6;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m6=S.m6;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{u32 t1=r0;int t2=X[atx(t1)],t3=Y[atx(t1)];r0=(r0+1)&0xffffff;x1=t2;x0=t3;}
{int t1=X[atx(r5)];a=((i64)x1<<32);y0=t1;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+1)&0xffffff;b=((i64)y0*x0<<9);fv=0;fz=fe=b;y0=t2;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+1)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r5=(t2)&0xffffff;}
{int t1=lim(b);b=0;fz=fe=0;fv=0;x0=t1;}
{int t1=X[atx(r0)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t1;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+n0)&0xffffff;set1(b,(int)(b>>32)|(x1));fz=sx(b>>32);fv=0;r6=(t2)&0xffffff;}
{{i64 s=b;int n=15;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{int t1=sx(a>>32);u32 t2=r4;r4=(r4+1)&0xffffff;{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;X[tox(t2)]=t1;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+n4)&0xffffff;a=0;fz=fe=0;fv=0;r2=(t2)&0xffffff;}
{int t1=sx(b>>32);set1(a,~(int)(a>>32));fz=sx(a>>32);fv=0;r1=(t1)&0xffffff;}
{int t1=sx(b>>8);x0=t1;}
{u32 t1=r6;int t2=X[atx(t1)];u32 t3=r3;int t4=Y[aty(t3)];r6=(r6+1)&0xffffff;r3=(r3+n3)&0xffffff;x1=t2;y0=t4;}
{u32 t1=r6;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r6=(r6+1)&0xffffff;r0=(r0+1)&0xffffff;b=((i64)x1*x0<<9);fv=0;fz=fe=b;x1=t2;y0=t4;}
{{u32 s=(b>>32)&0xffffff;int n=3;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
if(fz>=0){i64 z=fz,e=fe;int v=fv,c=fc;fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;set1(b,~(int)(b>>32));fz=sx(b>>32);fv=0; fz=z;fe=e;fv=v;fc=c;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)x1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
{int t1=X[atx(r6)];u32 t2=r0;int t3=Y[aty(t2)];r0=(r0+1)&0xffffff;x1=t1;y0=t3;}
{int t1=sx(a>>32);{u64 q=((i64)x1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;n6=(t1)&0xffffff;}
{m1=(33279)&0xffffff;}
{int t1=sx(b>>32);a=0;fz=fe=0;fv=0;r6=(t1)&0xffffff;}
{r4=(r4+1)&0xffffff;}
{u32 t1=r6;int t2=X[atx(t1)];u32 t3=r1;int t4=Y[aty(t3)];r6=(r6+n6)&0xffffff;r1=wrap(r1,1,0x1ff);x0=t2;y0=t4;}
{u32 t1=r6;int t2=X[atx(t1)];u32 t3=r1;int t4=Y[aty(t3)];r6=(r6+n6)&0xffffff;r1=wrap(r1,1,0x1ff);a=((i64)y0*x0<<9);fv=0;fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r6;int t2=X[atx(t1)];u32 t3=r1;int t4=Y[aty(t3)];r6=(r6+n6)&0xffffff;r1=wrap(r1,1,0x1ff);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r6;int t2=X[atx(t1)];u32 t3=r1;int t4=Y[aty(t3)];r6=(r6+n6)&0xffffff;r1=wrap(r1,1,0x1ff);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r6;int t2=X[atx(t1)];u32 t3=r1;int t4=Y[aty(t3)];r6=(r6+n6)&0xffffff;r1=wrap(r1,1,0x1ff);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r6;int t2=X[atx(t1)];u32 t3=r1;int t4=Y[aty(t3)];r6=(r6+n6)&0xffffff;r1=wrap(r1,1,0x1ff);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r6;int t2=X[atx(t1)];u32 t3=r1;int t4=Y[aty(t3)];r6=(r6+n6)&0xffffff;r1=wrap(r1,1,0x1ff);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{int t1=X[atx(r6)];int t2=Y[aty(r1)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t1;y0=t2;}
{fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;}
{int t1=sx(m5);m1=(t1)&0xffffff;}
{int t1=lim(a);u32 t2=r7;r7=(r7+n7)&0xffffff;X[tox(t2)]=t1;}
{int t1=lim(a);u32 t2=r4;r4=(r4+1)&0xffffff;X[tox(t2)]=t1;}
SPILL;S.call(r2,0);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r6=r6;S.r7=r7;S.n0=n0;S.n3=n3;S.n4=n4;S.n6=n6;S.n7=n7;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m6=m6;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r6=S.r6;r7=S.r7;n0=S.n0;n3=S.n3;n4=S.n4;n6=S.n6;n7=S.n7;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m6=S.m6;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_29be_1(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r6=S.r6;u32 r7=S.r7;u32 n0=S.n0;u32 n3=S.n3;u32 n4=S.n4;u32 n6=S.n6;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m6=S.m6;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{u32 t1=r0;int t2=X[atx(t1)],t3=Y[atx(t1)];r0=(r0+1)&0xffffff;x1=t2;x0=t3;}
{int t1=X[atx(r5)];a=((i64)x1<<32);y0=t1;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+1)&0xffffff;b=((i64)y0*x0<<9);fv=0;fz=fe=b;y0=t2;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+1)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r5=(t2)&0xffffff;}
{int t1=lim(b);b=0;fz=fe=0;fv=0;x0=t1;}
{int t1=X[atx(r0)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t1;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+n0)&0xffffff;set1(b,(int)(b>>32)|(x1));fz=sx(b>>32);fv=0;r6=(t2)&0xffffff;}
{{i64 s=b;int n=15;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{int t1=sx(a>>32);u32 t2=r4;r4=(r4+1)&0xffffff;{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;X[tox(t2)]=t1;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+n4)&0xffffff;a=0;fz=fe=0;fv=0;r2=(t2)&0xffffff;}
{int t1=sx(b>>32);set1(a,~(int)(a>>32));fz=sx(a>>32);fv=0;r1=(t1)&0xffffff;}
{int t1=sx(b>>8);x0=t1;}
{u32 t1=r6;int t2=X[atx(t1)];u32 t3=r3;int t4=Y[aty(t3)];r6=(r6+1)&0xffffff;r3=(r3+n3)&0xffffff;x1=t2;y0=t4;}
{u32 t1=r6;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r6=(r6+1)&0xffffff;r0=(r0+1)&0xffffff;b=((i64)x1*x0<<9);fv=0;fz=fe=b;x1=t2;y0=t4;}
{{u32 s=(b>>32)&0xffffff;int n=3;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
if(fz>=0){i64 z=fz,e=fe;int v=fv,c=fc;fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;set1(b,~(int)(b>>32));fz=sx(b>>32);fv=0; fz=z;fe=e;fv=v;fc=c;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)x1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
{int t1=X[atx(r6)];u32 t2=r0;int t3=Y[aty(t2)];r0=(r0+1)&0xffffff;x1=t1;y0=t3;}
{int t1=sx(a>>32);{u64 q=((i64)x1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;n6=(t1)&0xffffff;}
{m1=(33279)&0xffffff;}
{int t1=sx(b>>32);a=0;fz=fe=0;fv=0;r6=(t1)&0xffffff;}
{r4=(r4+1)&0xffffff;}
{u32 t1=r6;int t2=X[atx(t1)];u32 t3=r1;int t4=Y[aty(t3)];r6=(r6+n6)&0xffffff;r1=wrap(r1,1,0x1ff);x0=t2;y0=t4;}
{u32 t1=r6;int t2=X[atx(t1)];u32 t3=r1;int t4=Y[aty(t3)];r6=(r6+n6)&0xffffff;r1=wrap(r1,1,0x1ff);a=((i64)y0*x0<<9);fv=0;fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r6;int t2=X[atx(t1)];u32 t3=r1;int t4=Y[aty(t3)];r6=(r6+n6)&0xffffff;r1=wrap(r1,1,0x1ff);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r6;int t2=X[atx(t1)];u32 t3=r1;int t4=Y[aty(t3)];r6=(r6+n6)&0xffffff;r1=wrap(r1,1,0x1ff);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r6;int t2=X[atx(t1)];u32 t3=r1;int t4=Y[aty(t3)];r6=(r6+n6)&0xffffff;r1=wrap(r1,1,0x1ff);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r6;int t2=X[atx(t1)];u32 t3=r1;int t4=Y[aty(t3)];r6=(r6+n6)&0xffffff;r1=wrap(r1,1,0x1ff);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r6;int t2=X[atx(t1)];u32 t3=r1;int t4=Y[aty(t3)];r6=(r6+n6)&0xffffff;r1=wrap(r1,1,0x1ff);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{int t1=X[atx(r6)];int t2=Y[aty(r1)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t1;y0=t2;}
{fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;}
{int t1=sx(m5);m1=(t1)&0xffffff;}
{int t1=lim(a);u32 t2=r7;r7=(r7+n7)&0xffffff;X[tox(t2)]=t1;}
{int t1=lim(a);u32 t2=r4;r4=(r4+1)&0xffffff;X[tox(t2)]=t1;}
SPILL;S.call(r2,1);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r6=r6;S.r7=r7;S.n0=n0;S.n3=n3;S.n4=n4;S.n6=n6;S.n7=n7;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m6=m6;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r6=S.r6;r7=S.r7;n0=S.n0;n3=S.n3;n4=S.n4;n6=S.n6;n7=S.n7;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m6=S.m6;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_29be_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r6=S.r6;u32 r7=S.r7;u32 n0=S.n0;u32 n3=S.n3;u32 n4=S.n4;u32 n6=S.n6;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m6=S.m6;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{u32 t1=r0;int t2=X[atx(t1)],t3=Y[atx(t1)];r0=modu(r0,sx(1),0x17);x1=t2;x0=t3;}
{int t1=X[atx(r5)];a=((i64)x1<<32);y0=t1;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=modu(r0,sx(1),0x17);b=((i64)y0*x0<<9);fv=0;fz=fe=b;y0=t2;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=modu(r0,sx(1),0x17);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r5=(t2)&0xffffff;}
{int t1=lim(b);b=0;fz=fe=0;fv=0;x0=t1;}
{int t1=X[atx(r0)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t1;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=modu(r0,sx(n0),0x17);set1(b,(int)(b>>32)|(x1));fz=sx(b>>32);fv=0;r6=(t2)&0xffffff;}
{{i64 s=b;int n=15;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{int t1=sx(a>>32);u32 t2=r4;r4=modu(r4,sx(1),0x17);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;X[tox(t2)]=t1;}
{u32 t1=r4;int t2=X[atx(t1)];r4=modu(r4,sx(n4),0x17);a=0;fz=fe=0;fv=0;r2=(t2)&0xffffff;}
{int t1=sx(b>>32);set1(a,~(int)(a>>32));fz=sx(a>>32);fv=0;r1=(t1)&0xffffff;}
{int t1=sx(b>>8);x0=t1;}
{u32 t1=r6;int t2=X[atx(t1)];u32 t3=r3;int t4=Y[aty(t3)];r6=(r6+1)&0xffffff;r3=wrap(r3,(int)n3,0xf);x1=t2;y0=t4;}
{u32 t1=r6;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r6=(r6+1)&0xffffff;r0=modu(r0,sx(1),0x17);b=((i64)x1*x0<<9);fv=0;fz=fe=b;x1=t2;y0=t4;}
{{u32 s=(b>>32)&0xffffff;int n=3;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
if(fz>=0){i64 z=fz,e=fe;int v=fv,c=fc;fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;set1(b,~(int)(b>>32));fz=sx(b>>32);fv=0; fz=z;fe=e;fv=v;fc=c;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)x1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
{int t1=X[atx(r6)];u32 t2=r0;int t3=Y[aty(t2)];r0=modu(r0,sx(1),0x17);x1=t1;y0=t3;}
{int t1=sx(a>>32);{u64 q=((i64)x1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;n6=(t1)&0xffffff;}
{m1=(33279)&0xffffff;}
{int t1=sx(b>>32);a=0;fz=fe=0;fv=0;r6=(t1)&0xffffff;}
{r4=modu(r4,sx(1),0x17);}
{u32 t1=r6;int t2=X[atx(t1)];u32 t3=r1;int t4=Y[aty(t3)];r6=(r6+n6)&0xffffff;r1=wrap(r1,1,0x1ff);x0=t2;y0=t4;}
{u32 t1=r6;int t2=X[atx(t1)];u32 t3=r1;int t4=Y[aty(t3)];r6=(r6+n6)&0xffffff;r1=wrap(r1,1,0x1ff);a=((i64)y0*x0<<9);fv=0;fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r6;int t2=X[atx(t1)];u32 t3=r1;int t4=Y[aty(t3)];r6=(r6+n6)&0xffffff;r1=wrap(r1,1,0x1ff);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r6;int t2=X[atx(t1)];u32 t3=r1;int t4=Y[aty(t3)];r6=(r6+n6)&0xffffff;r1=wrap(r1,1,0x1ff);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r6;int t2=X[atx(t1)];u32 t3=r1;int t4=Y[aty(t3)];r6=(r6+n6)&0xffffff;r1=wrap(r1,1,0x1ff);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r6;int t2=X[atx(t1)];u32 t3=r1;int t4=Y[aty(t3)];r6=(r6+n6)&0xffffff;r1=wrap(r1,1,0x1ff);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r6;int t2=X[atx(t1)];u32 t3=r1;int t4=Y[aty(t3)];r6=(r6+n6)&0xffffff;r1=wrap(r1,1,0x1ff);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{int t1=X[atx(r6)];int t2=Y[aty(r1)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t1;y0=t2;}
{fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;}
{int t1=sx(m5);m1=(t1)&0xffffff;}
{int t1=lim(a);u32 t2=r7;r7=wrap(r7,(int)n7,0x1f);X[tox(t2)]=t1;}
{int t1=lim(a);u32 t2=r4;r4=modu(r4,sx(1),0x17);X[tox(t2)]=t1;}
SPILL;S.call(r2,2);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r6=r6;S.r7=r7;S.n0=n0;S.n3=n3;S.n4=n4;S.n6=n6;S.n7=n7;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m6=m6;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r6=S.r6;r7=S.r7;n0=S.n0;n3=S.n3;n4=S.n4;n6=S.n6;n7=S.n7;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m6=S.m6;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_29be_3(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r6=S.r6;u32 r7=S.r7;u32 n0=S.n0;u32 n3=S.n3;u32 n4=S.n4;u32 n6=S.n6;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m6=S.m6;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{u32 t1=r0;int t2=X[atx(t1)],t3=Y[atx(t1)];r0=(r0+1)&0xffffff;x1=t2;x0=t3;}
{int t1=X[atx(r5)];a=((i64)x1<<32);y0=t1;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+1)&0xffffff;b=((i64)y0*x0<<9);fv=0;fz=fe=b;y0=t2;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+1)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r5=(t2)&0xffffff;}
{int t1=lim(b);b=0;fz=fe=0;fv=0;x0=t1;}
{int t1=X[atx(r0)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t1;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+n0)&0xffffff;set1(b,(int)(b>>32)|(x1));fz=sx(b>>32);fv=0;r6=(t2)&0xffffff;}
{{i64 s=b;int n=15;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{int t1=sx(a>>32);u32 t2=r4;r4=(r4+1)&0xffffff;{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;X[tox(t2)]=t1;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+n4)&0xffffff;a=0;fz=fe=0;fv=0;r2=(t2)&0xffffff;}
{int t1=sx(b>>32);set1(a,~(int)(a>>32));fz=sx(a>>32);fv=0;r1=(t1)&0xffffff;}
{int t1=sx(b>>8);x0=t1;}
{u32 t1=r6;int t2=X[atx(t1)];u32 t3=r3;int t4=Y[aty(t3)];r6=(r6+1)&0xffffff;r3=wrap(r3,(int)n3,0xf);x1=t2;y0=t4;}
{u32 t1=r6;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r6=(r6+1)&0xffffff;r0=(r0+1)&0xffffff;b=((i64)x1*x0<<9);fv=0;fz=fe=b;x1=t2;y0=t4;}
{{u32 s=(b>>32)&0xffffff;int n=3;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
if(fz>=0){i64 z=fz,e=fe;int v=fv,c=fc;fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;set1(b,~(int)(b>>32));fz=sx(b>>32);fv=0; fz=z;fe=e;fv=v;fc=c;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)x1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
{int t1=X[atx(r6)];u32 t2=r0;int t3=Y[aty(t2)];r0=(r0+1)&0xffffff;x1=t1;y0=t3;}
{int t1=sx(a>>32);{u64 q=((i64)x1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;n6=(t1)&0xffffff;}
{m1=(33279)&0xffffff;}
{int t1=sx(b>>32);a=0;fz=fe=0;fv=0;r6=(t1)&0xffffff;}
{r4=(r4+1)&0xffffff;}
{u32 t1=r6;int t2=X[atx(t1)];u32 t3=r1;int t4=Y[aty(t3)];r6=(r6+n6)&0xffffff;r1=wrap(r1,1,0x1ff);x0=t2;y0=t4;}
{u32 t1=r6;int t2=X[atx(t1)];u32 t3=r1;int t4=Y[aty(t3)];r6=(r6+n6)&0xffffff;r1=wrap(r1,1,0x1ff);a=((i64)y0*x0<<9);fv=0;fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r6;int t2=X[atx(t1)];u32 t3=r1;int t4=Y[aty(t3)];r6=(r6+n6)&0xffffff;r1=wrap(r1,1,0x1ff);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r6;int t2=X[atx(t1)];u32 t3=r1;int t4=Y[aty(t3)];r6=(r6+n6)&0xffffff;r1=wrap(r1,1,0x1ff);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r6;int t2=X[atx(t1)];u32 t3=r1;int t4=Y[aty(t3)];r6=(r6+n6)&0xffffff;r1=wrap(r1,1,0x1ff);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r6;int t2=X[atx(t1)];u32 t3=r1;int t4=Y[aty(t3)];r6=(r6+n6)&0xffffff;r1=wrap(r1,1,0x1ff);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r6;int t2=X[atx(t1)];u32 t3=r1;int t4=Y[aty(t3)];r6=(r6+n6)&0xffffff;r1=wrap(r1,1,0x1ff);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{int t1=X[atx(r6)];int t2=Y[aty(r1)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t1;y0=t2;}
{fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;}
{int t1=sx(m5);m1=(t1)&0xffffff;}
{int t1=lim(a);u32 t2=r7;r7=(r7+n7)&0xffffff;X[tox(t2)]=t1;}
{int t1=lim(a);u32 t2=r4;r4=(r4+1)&0xffffff;X[tox(t2)]=t1;}
SPILL;S.call(r2,3);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r6=r6;S.r7=r7;S.n0=n0;S.n3=n3;S.n4=n4;S.n6=n6;S.n7=n7;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m6=m6;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r6=S.r6;r7=S.r7;n0=S.n0;n3=S.n3;n4=S.n4;n6=S.n6;n7=S.n7;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m6=S.m6;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_29be_4(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r6=S.r6;u32 r7=S.r7;u32 n0=S.n0;u32 n3=S.n3;u32 n4=S.n4;u32 n6=S.n6;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m6=S.m6;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{u32 t1=r0;int t2=X[atx(t1)],t3=Y[atx(t1)];r0=wrap(r0,1,0x1f);x1=t2;x0=t3;}
{int t1=X[atx(r5)];a=((i64)x1<<32);y0=t1;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=wrap(r0,1,0x1f);b=((i64)y0*x0<<9);fv=0;fz=fe=b;y0=t2;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=wrap(r0,1,0x1f);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r5=(t2)&0xffffff;}
{int t1=lim(b);b=0;fz=fe=0;fv=0;x0=t1;}
{int t1=X[atx(r0)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t1;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=wrap(r0,(int)n0,0x1f);set1(b,(int)(b>>32)|(x1));fz=sx(b>>32);fv=0;r6=(t2)&0xffffff;}
{{i64 s=b;int n=15;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{int t1=sx(a>>32);u32 t2=r4;r4=wrap(r4,1,0x1f);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;X[tox(t2)]=t1;}
{u32 t1=r4;int t2=X[atx(t1)];r4=wrap(r4,(int)n4,0x1f);a=0;fz=fe=0;fv=0;r2=(t2)&0xffffff;}
{int t1=sx(b>>32);set1(a,~(int)(a>>32));fz=sx(a>>32);fv=0;r1=(t1)&0xffffff;}
{int t1=sx(b>>8);x0=t1;}
{u32 t1=r6;int t2=X[atx(t1)];u32 t3=r3;int t4=Y[aty(t3)];r6=(r6+1)&0xffffff;r3=modu(r3,sx(n3),0x17);x1=t2;y0=t4;}
{u32 t1=r6;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r6=(r6+1)&0xffffff;r0=wrap(r0,1,0x1f);b=((i64)x1*x0<<9);fv=0;fz=fe=b;x1=t2;y0=t4;}
{{u32 s=(b>>32)&0xffffff;int n=3;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
if(fz>=0){i64 z=fz,e=fe;int v=fv,c=fc;fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;set1(b,~(int)(b>>32));fz=sx(b>>32);fv=0; fz=z;fe=e;fv=v;fc=c;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)x1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
{int t1=X[atx(r6)];u32 t2=r0;int t3=Y[aty(t2)];r0=wrap(r0,1,0x1f);x1=t1;y0=t3;}
{int t1=sx(a>>32);{u64 q=((i64)x1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;n6=(t1)&0xffffff;}
{m1=(33279)&0xffffff;}
{int t1=sx(b>>32);a=0;fz=fe=0;fv=0;r6=(t1)&0xffffff;}
{r4=wrap(r4,1,0x1f);}
{u32 t1=r6;int t2=X[atx(t1)];u32 t3=r1;int t4=Y[aty(t3)];r6=(r6+n6)&0xffffff;r1=wrap(r1,1,0x1ff);x0=t2;y0=t4;}
{u32 t1=r6;int t2=X[atx(t1)];u32 t3=r1;int t4=Y[aty(t3)];r6=(r6+n6)&0xffffff;r1=wrap(r1,1,0x1ff);a=((i64)y0*x0<<9);fv=0;fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r6;int t2=X[atx(t1)];u32 t3=r1;int t4=Y[aty(t3)];r6=(r6+n6)&0xffffff;r1=wrap(r1,1,0x1ff);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r6;int t2=X[atx(t1)];u32 t3=r1;int t4=Y[aty(t3)];r6=(r6+n6)&0xffffff;r1=wrap(r1,1,0x1ff);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r6;int t2=X[atx(t1)];u32 t3=r1;int t4=Y[aty(t3)];r6=(r6+n6)&0xffffff;r1=wrap(r1,1,0x1ff);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r6;int t2=X[atx(t1)];u32 t3=r1;int t4=Y[aty(t3)];r6=(r6+n6)&0xffffff;r1=wrap(r1,1,0x1ff);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r6;int t2=X[atx(t1)];u32 t3=r1;int t4=Y[aty(t3)];r6=(r6+n6)&0xffffff;r1=wrap(r1,1,0x1ff);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{int t1=X[atx(r6)];int t2=Y[aty(r1)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t1;y0=t2;}
{fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;}
{int t1=sx(m5);m1=(t1)&0xffffff;}
{int t1=lim(a);u32 t2=r7;r7=modu(r7,sx(n7),0x2f);X[tox(t2)]=t1;}
{int t1=lim(a);u32 t2=r4;r4=wrap(r4,1,0x1f);X[tox(t2)]=t1;}
SPILL;S.call(r2,4);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r6=r6;S.r7=r7;S.n0=n0;S.n3=n3;S.n4=n4;S.n6=n6;S.n7=n7;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m6=m6;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r6=S.r6;r7=S.r7;n0=S.n0;n3=S.n3;n4=S.n4;n6=S.n6;n7=S.n7;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m6=S.m6;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_29be_5(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r6=S.r6;u32 r7=S.r7;u32 n0=S.n0;u32 n3=S.n3;u32 n4=S.n4;u32 n6=S.n6;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m6=S.m6;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{u32 t1=r0;int t2=X[atx(t1)],t3=Y[atx(t1)];r0=(r0+1)&0xffffff;x1=t2;x0=t3;}
{int t1=X[atx(r5)];a=((i64)x1<<32);y0=t1;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+1)&0xffffff;b=((i64)y0*x0<<9);fv=0;fz=fe=b;y0=t2;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+1)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r5=(t2)&0xffffff;}
{int t1=lim(b);b=0;fz=fe=0;fv=0;x0=t1;}
{int t1=X[atx(r0)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t1;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+n0)&0xffffff;set1(b,(int)(b>>32)|(x1));fz=sx(b>>32);fv=0;r6=(t2)&0xffffff;}
{{i64 s=b;int n=15;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{int t1=sx(a>>32);u32 t2=r4;r4=(r4+1)&0xffffff;{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;X[tox(t2)]=t1;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+n4)&0xffffff;a=0;fz=fe=0;fv=0;r2=(t2)&0xffffff;}
{int t1=sx(b>>32);set1(a,~(int)(a>>32));fz=sx(a>>32);fv=0;r1=(t1)&0xffffff;}
{int t1=sx(b>>8);x0=t1;}
{u32 t1=r6;int t2=X[atx(t1)];u32 t3=r3;int t4=Y[aty(t3)];r6=(r6+1)&0xffffff;r3=modu(r3,sx(n3),0x17);x1=t2;y0=t4;}
{u32 t1=r6;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r6=(r6+1)&0xffffff;r0=(r0+1)&0xffffff;b=((i64)x1*x0<<9);fv=0;fz=fe=b;x1=t2;y0=t4;}
{{u32 s=(b>>32)&0xffffff;int n=3;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
if(fz>=0){i64 z=fz,e=fe;int v=fv,c=fc;fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;set1(b,~(int)(b>>32));fz=sx(b>>32);fv=0; fz=z;fe=e;fv=v;fc=c;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)x1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
{int t1=X[atx(r6)];u32 t2=r0;int t3=Y[aty(t2)];r0=(r0+1)&0xffffff;x1=t1;y0=t3;}
{int t1=sx(a>>32);{u64 q=((i64)x1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;n6=(t1)&0xffffff;}
{m1=(33279)&0xffffff;}
{int t1=sx(b>>32);a=0;fz=fe=0;fv=0;r6=(t1)&0xffffff;}
{r4=(r4+1)&0xffffff;}
{u32 t1=r6;int t2=X[atx(t1)];u32 t3=r1;int t4=Y[aty(t3)];r6=(r6+n6)&0xffffff;r1=wrap(r1,1,0x1ff);x0=t2;y0=t4;}
{u32 t1=r6;int t2=X[atx(t1)];u32 t3=r1;int t4=Y[aty(t3)];r6=(r6+n6)&0xffffff;r1=wrap(r1,1,0x1ff);a=((i64)y0*x0<<9);fv=0;fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r6;int t2=X[atx(t1)];u32 t3=r1;int t4=Y[aty(t3)];r6=(r6+n6)&0xffffff;r1=wrap(r1,1,0x1ff);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r6;int t2=X[atx(t1)];u32 t3=r1;int t4=Y[aty(t3)];r6=(r6+n6)&0xffffff;r1=wrap(r1,1,0x1ff);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r6;int t2=X[atx(t1)];u32 t3=r1;int t4=Y[aty(t3)];r6=(r6+n6)&0xffffff;r1=wrap(r1,1,0x1ff);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r6;int t2=X[atx(t1)];u32 t3=r1;int t4=Y[aty(t3)];r6=(r6+n6)&0xffffff;r1=wrap(r1,1,0x1ff);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r6;int t2=X[atx(t1)];u32 t3=r1;int t4=Y[aty(t3)];r6=(r6+n6)&0xffffff;r1=wrap(r1,1,0x1ff);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{int t1=X[atx(r6)];int t2=Y[aty(r1)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t1;y0=t2;}
{fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;}
{int t1=sx(m5);m1=(t1)&0xffffff;}
{int t1=lim(a);u32 t2=r7;r7=(r7+n7)&0xffffff;X[tox(t2)]=t1;}
{int t1=lim(a);u32 t2=r4;r4=(r4+1)&0xffffff;X[tox(t2)]=t1;}
SPILL;S.call(r2,5);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r6=r6;S.r7=r7;S.n0=n0;S.n3=n3;S.n4=n4;S.n6=n6;S.n7=n7;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m6=m6;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r6=S.r6;r7=S.r7;n0=S.n0;n3=S.n3;n4=S.n4;n6=S.n6;n7=S.n7;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m6=S.m6;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_29be_6(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r6=S.r6;u32 r7=S.r7;u32 n0=S.n0;u32 n3=S.n3;u32 n4=S.n4;u32 n6=S.n6;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m6=S.m6;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{u32 t1=r0;int t2=X[atx(t1)],t3=Y[atx(t1)];r0=wrap(r0,1,0xf);x1=t2;x0=t3;}
{int t1=X[atx(r5)];a=((i64)x1<<32);y0=t1;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=wrap(r0,1,0xf);b=((i64)y0*x0<<9);fv=0;fz=fe=b;y0=t2;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=wrap(r0,1,0xf);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r5=(t2)&0xffffff;}
{int t1=lim(b);b=0;fz=fe=0;fv=0;x0=t1;}
{int t1=X[atx(r0)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t1;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=wrap(r0,(int)n0,0xf);set1(b,(int)(b>>32)|(x1));fz=sx(b>>32);fv=0;r6=(t2)&0xffffff;}
{{i64 s=b;int n=15;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{int t1=sx(a>>32);u32 t2=r4;r4=wrap(r4,1,0xf);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;X[tox(t2)]=t1;}
{u32 t1=r4;int t2=X[atx(t1)];r4=wrap(r4,(int)n4,0xf);a=0;fz=fe=0;fv=0;r2=(t2)&0xffffff;}
{int t1=sx(b>>32);set1(a,~(int)(a>>32));fz=sx(a>>32);fv=0;r1=(t1)&0xffffff;}
{int t1=sx(b>>8);x0=t1;}
{u32 t1=r6;int t2=X[atx(t1)];u32 t3=r3;int t4=Y[aty(t3)];r6=(r6+1)&0xffffff;r3=wrap(r3,(int)n3,0x7);x1=t2;y0=t4;}
{u32 t1=r6;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r6=(r6+1)&0xffffff;r0=wrap(r0,1,0xf);b=((i64)x1*x0<<9);fv=0;fz=fe=b;x1=t2;y0=t4;}
{{u32 s=(b>>32)&0xffffff;int n=3;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
if(fz>=0){i64 z=fz,e=fe;int v=fv,c=fc;fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;set1(b,~(int)(b>>32));fz=sx(b>>32);fv=0; fz=z;fe=e;fv=v;fc=c;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)x1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
{int t1=X[atx(r6)];u32 t2=r0;int t3=Y[aty(t2)];r0=wrap(r0,1,0xf);x1=t1;y0=t3;}
{int t1=sx(a>>32);{u64 q=((i64)x1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;n6=(t1)&0xffffff;}
{m1=(33279)&0xffffff;}
{int t1=sx(b>>32);a=0;fz=fe=0;fv=0;r6=(t1)&0xffffff;}
{r4=wrap(r4,1,0xf);}
{u32 t1=r6;int t2=X[atx(t1)];u32 t3=r1;int t4=Y[aty(t3)];r6=(r6+n6)&0xffffff;r1=wrap(r1,1,0x1ff);x0=t2;y0=t4;}
{u32 t1=r6;int t2=X[atx(t1)];u32 t3=r1;int t4=Y[aty(t3)];r6=(r6+n6)&0xffffff;r1=wrap(r1,1,0x1ff);a=((i64)y0*x0<<9);fv=0;fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r6;int t2=X[atx(t1)];u32 t3=r1;int t4=Y[aty(t3)];r6=(r6+n6)&0xffffff;r1=wrap(r1,1,0x1ff);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r6;int t2=X[atx(t1)];u32 t3=r1;int t4=Y[aty(t3)];r6=(r6+n6)&0xffffff;r1=wrap(r1,1,0x1ff);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r6;int t2=X[atx(t1)];u32 t3=r1;int t4=Y[aty(t3)];r6=(r6+n6)&0xffffff;r1=wrap(r1,1,0x1ff);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r6;int t2=X[atx(t1)];u32 t3=r1;int t4=Y[aty(t3)];r6=(r6+n6)&0xffffff;r1=wrap(r1,1,0x1ff);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r6;int t2=X[atx(t1)];u32 t3=r1;int t4=Y[aty(t3)];r6=(r6+n6)&0xffffff;r1=wrap(r1,1,0x1ff);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{int t1=X[atx(r6)];int t2=Y[aty(r1)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t1;y0=t2;}
{fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;}
{int t1=sx(m5);m1=(t1)&0xffffff;}
{int t1=lim(a);u32 t2=r7;r7=(r7+n7)&0xffffff;X[tox(t2)]=t1;}
{int t1=lim(a);u32 t2=r4;r4=wrap(r4,1,0xf);X[tox(t2)]=t1;}
SPILL;S.call(r2,6);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r6=r6;S.r7=r7;S.n0=n0;S.n3=n3;S.n4=n4;S.n6=n6;S.n7=n7;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m6=m6;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r6=S.r6;r7=S.r7;n0=S.n0;n3=S.n3;n4=S.n4;n6=S.n6;n7=S.n7;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m6=S.m6;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_29be_9(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r6=S.r6;u32 r7=S.r7;u32 n0=S.n0;u32 n3=S.n3;u32 n4=S.n4;u32 n6=S.n6;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m6=S.m6;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{u32 t1=r0;int t2=X[atx(t1)],t3=Y[atx(t1)];r0=(r0+1)&0xffffff;x1=t2;x0=t3;}
{int t1=X[atx(r5)];a=((i64)x1<<32);y0=t1;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+1)&0xffffff;b=((i64)y0*x0<<9);fv=0;fz=fe=b;y0=t2;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+1)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r5=(t2)&0xffffff;}
{int t1=lim(b);b=0;fz=fe=0;fv=0;x0=t1;}
{int t1=X[atx(r0)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t1;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+n0)&0xffffff;set1(b,(int)(b>>32)|(x1));fz=sx(b>>32);fv=0;r6=(t2)&0xffffff;}
{{i64 s=b;int n=15;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{int t1=sx(a>>32);u32 t2=r4;r4=(r4+1)&0xffffff;{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;X[tox(t2)]=t1;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+n4)&0xffffff;a=0;fz=fe=0;fv=0;r2=(t2)&0xffffff;}
{int t1=sx(b>>32);set1(a,~(int)(a>>32));fz=sx(a>>32);fv=0;r1=(t1)&0xffffff;}
{int t1=sx(b>>8);x0=t1;}
{u32 t1=r6;int t2=X[atx(t1)];u32 t3=r3;int t4=Y[aty(t3)];r6=(r6+1)&0xffffff;r3=modu(r3,sx(n3),0x17);x1=t2;y0=t4;}
{u32 t1=r6;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r6=(r6+1)&0xffffff;r0=(r0+1)&0xffffff;b=((i64)x1*x0<<9);fv=0;fz=fe=b;x1=t2;y0=t4;}
{{u32 s=(b>>32)&0xffffff;int n=3;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
if(fz>=0){i64 z=fz,e=fe;int v=fv,c=fc;fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;set1(b,~(int)(b>>32));fz=sx(b>>32);fv=0; fz=z;fe=e;fv=v;fc=c;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)x1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
{int t1=X[atx(r6)];u32 t2=r0;int t3=Y[aty(t2)];r0=(r0+1)&0xffffff;x1=t1;y0=t3;}
{int t1=sx(a>>32);{u64 q=((i64)x1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;n6=(t1)&0xffffff;}
{m1=(33279)&0xffffff;}
{int t1=sx(b>>32);a=0;fz=fe=0;fv=0;r6=(t1)&0xffffff;}
{r4=(r4+1)&0xffffff;}
{u32 t1=r6;int t2=X[atx(t1)];u32 t3=r1;int t4=Y[aty(t3)];r6=(r6+n6)&0xffffff;r1=wrap(r1,1,0x1ff);x0=t2;y0=t4;}
{u32 t1=r6;int t2=X[atx(t1)];u32 t3=r1;int t4=Y[aty(t3)];r6=(r6+n6)&0xffffff;r1=wrap(r1,1,0x1ff);a=((i64)y0*x0<<9);fv=0;fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r6;int t2=X[atx(t1)];u32 t3=r1;int t4=Y[aty(t3)];r6=(r6+n6)&0xffffff;r1=wrap(r1,1,0x1ff);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r6;int t2=X[atx(t1)];u32 t3=r1;int t4=Y[aty(t3)];r6=(r6+n6)&0xffffff;r1=wrap(r1,1,0x1ff);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r6;int t2=X[atx(t1)];u32 t3=r1;int t4=Y[aty(t3)];r6=(r6+n6)&0xffffff;r1=wrap(r1,1,0x1ff);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r6;int t2=X[atx(t1)];u32 t3=r1;int t4=Y[aty(t3)];r6=(r6+n6)&0xffffff;r1=wrap(r1,1,0x1ff);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r6;int t2=X[atx(t1)];u32 t3=r1;int t4=Y[aty(t3)];r6=(r6+n6)&0xffffff;r1=wrap(r1,1,0x1ff);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{int t1=X[atx(r6)];int t2=Y[aty(r1)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t1;y0=t2;}
{fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;}
{int t1=sx(m5);m1=(t1)&0xffffff;}
{int t1=lim(a);u32 t2=r7;r7=(r7+n7)&0xffffff;X[tox(t2)]=t1;}
{int t1=lim(a);u32 t2=r4;r4=(r4+1)&0xffffff;X[tox(t2)]=t1;}
SPILL;S.call(r2,9);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r6=r6;S.r7=r7;S.n0=n0;S.n3=n3;S.n4=n4;S.n6=n6;S.n7=n7;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m6=m6;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r6=S.r6;r7=S.r7;n0=S.n0;n3=S.n3;n4=S.n4;n6=S.n6;n7=S.n7;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m6=S.m6;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_29be_10(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r6=S.r6;u32 r7=S.r7;u32 n0=S.n0;u32 n3=S.n3;u32 n4=S.n4;u32 n6=S.n6;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m6=S.m6;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{u32 t1=r0;int t2=X[atx(t1)],t3=Y[atx(t1)];r0=(r0+1)&0xffffff;x1=t2;x0=t3;}
{int t1=X[atx(r5)];a=((i64)x1<<32);y0=t1;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+1)&0xffffff;b=((i64)y0*x0<<9);fv=0;fz=fe=b;y0=t2;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+1)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r5=(t2)&0xffffff;}
{int t1=lim(b);b=0;fz=fe=0;fv=0;x0=t1;}
{int t1=X[atx(r0)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t1;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+n0)&0xffffff;set1(b,(int)(b>>32)|(x1));fz=sx(b>>32);fv=0;r6=(t2)&0xffffff;}
{{i64 s=b;int n=15;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{int t1=sx(a>>32);u32 t2=r4;r4=(r4+1)&0xffffff;{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;X[tox(t2)]=t1;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+n4)&0xffffff;a=0;fz=fe=0;fv=0;r2=(t2)&0xffffff;}
{int t1=sx(b>>32);set1(a,~(int)(a>>32));fz=sx(a>>32);fv=0;r1=(t1)&0xffffff;}
{int t1=sx(b>>8);x0=t1;}
{u32 t1=r6;int t2=X[atx(t1)];u32 t3=r3;int t4=Y[aty(t3)];r6=(r6+1)&0xffffff;r3=wrap(r3,(int)n3,0xf);x1=t2;y0=t4;}
{u32 t1=r6;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r6=(r6+1)&0xffffff;r0=(r0+1)&0xffffff;b=((i64)x1*x0<<9);fv=0;fz=fe=b;x1=t2;y0=t4;}
{{u32 s=(b>>32)&0xffffff;int n=3;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
if(fz>=0){i64 z=fz,e=fe;int v=fv,c=fc;fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;set1(b,~(int)(b>>32));fz=sx(b>>32);fv=0; fz=z;fe=e;fv=v;fc=c;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)x1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
{int t1=X[atx(r6)];u32 t2=r0;int t3=Y[aty(t2)];r0=(r0+1)&0xffffff;x1=t1;y0=t3;}
{int t1=sx(a>>32);{u64 q=((i64)x1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;n6=(t1)&0xffffff;}
{m1=(33279)&0xffffff;}
{int t1=sx(b>>32);a=0;fz=fe=0;fv=0;r6=(t1)&0xffffff;}
{r4=(r4+1)&0xffffff;}
{u32 t1=r6;int t2=X[atx(t1)];u32 t3=r1;int t4=Y[aty(t3)];r6=(r6+n6)&0xffffff;r1=wrap(r1,1,0x1ff);x0=t2;y0=t4;}
{u32 t1=r6;int t2=X[atx(t1)];u32 t3=r1;int t4=Y[aty(t3)];r6=(r6+n6)&0xffffff;r1=wrap(r1,1,0x1ff);a=((i64)y0*x0<<9);fv=0;fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r6;int t2=X[atx(t1)];u32 t3=r1;int t4=Y[aty(t3)];r6=(r6+n6)&0xffffff;r1=wrap(r1,1,0x1ff);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r6;int t2=X[atx(t1)];u32 t3=r1;int t4=Y[aty(t3)];r6=(r6+n6)&0xffffff;r1=wrap(r1,1,0x1ff);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r6;int t2=X[atx(t1)];u32 t3=r1;int t4=Y[aty(t3)];r6=(r6+n6)&0xffffff;r1=wrap(r1,1,0x1ff);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r6;int t2=X[atx(t1)];u32 t3=r1;int t4=Y[aty(t3)];r6=(r6+n6)&0xffffff;r1=wrap(r1,1,0x1ff);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r6;int t2=X[atx(t1)];u32 t3=r1;int t4=Y[aty(t3)];r6=(r6+n6)&0xffffff;r1=wrap(r1,1,0x1ff);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{int t1=X[atx(r6)];int t2=Y[aty(r1)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t1;y0=t2;}
{fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;}
{int t1=sx(m5);m1=(t1)&0xffffff;}
{int t1=lim(a);u32 t2=r7;r7=(r7+n7)&0xffffff;X[tox(t2)]=t1;}
{int t1=lim(a);u32 t2=r4;r4=(r4+1)&0xffffff;X[tox(t2)]=t1;}
SPILL;S.call(r2,10);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r6=r6;S.r7=r7;S.n0=n0;S.n3=n3;S.n4=n4;S.n6=n6;S.n7=n7;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m6=m6;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r6=S.r6;r7=S.r7;n0=S.n0;n3=S.n3;n4=S.n4;n6=S.n6;n7=S.n7;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m6=S.m6;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_29be_11(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r6=S.r6;u32 r7=S.r7;u32 n0=S.n0;u32 n3=S.n3;u32 n4=S.n4;u32 n6=S.n6;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m6=S.m6;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{u32 t1=r0;int t2=X[atx(t1)],t3=Y[atx(t1)];r0=modu(r0,sx(1),0x17);x1=t2;x0=t3;}
{int t1=X[atx(r5)];a=((i64)x1<<32);y0=t1;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=modu(r0,sx(1),0x17);b=((i64)y0*x0<<9);fv=0;fz=fe=b;y0=t2;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=modu(r0,sx(1),0x17);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r5=(t2)&0xffffff;}
{int t1=lim(b);b=0;fz=fe=0;fv=0;x0=t1;}
{int t1=X[atx(r0)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t1;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=modu(r0,sx(n0),0x17);set1(b,(int)(b>>32)|(x1));fz=sx(b>>32);fv=0;r6=(t2)&0xffffff;}
{{i64 s=b;int n=15;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{int t1=sx(a>>32);u32 t2=r4;r4=modu(r4,sx(1),0x17);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;X[tox(t2)]=t1;}
{u32 t1=r4;int t2=X[atx(t1)];r4=modu(r4,sx(n4),0x17);a=0;fz=fe=0;fv=0;r2=(t2)&0xffffff;}
{int t1=sx(b>>32);set1(a,~(int)(a>>32));fz=sx(a>>32);fv=0;r1=(t1)&0xffffff;}
{int t1=sx(b>>8);x0=t1;}
{u32 t1=r6;int t2=X[atx(t1)];u32 t3=r3;int t4=Y[aty(t3)];r6=(r6+1)&0xffffff;r3=wrap(r3,(int)n3,0xf);x1=t2;y0=t4;}
{u32 t1=r6;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r6=(r6+1)&0xffffff;r0=modu(r0,sx(1),0x17);b=((i64)x1*x0<<9);fv=0;fz=fe=b;x1=t2;y0=t4;}
{{u32 s=(b>>32)&0xffffff;int n=3;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
if(fz>=0){i64 z=fz,e=fe;int v=fv,c=fc;fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;set1(b,~(int)(b>>32));fz=sx(b>>32);fv=0; fz=z;fe=e;fv=v;fc=c;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)x1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
{int t1=X[atx(r6)];u32 t2=r0;int t3=Y[aty(t2)];r0=modu(r0,sx(1),0x17);x1=t1;y0=t3;}
{int t1=sx(a>>32);{u64 q=((i64)x1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;n6=(t1)&0xffffff;}
{m1=(33279)&0xffffff;}
{int t1=sx(b>>32);a=0;fz=fe=0;fv=0;r6=(t1)&0xffffff;}
{r4=modu(r4,sx(1),0x17);}
{u32 t1=r6;int t2=X[atx(t1)];u32 t3=r1;int t4=Y[aty(t3)];r6=(r6+n6)&0xffffff;r1=wrap(r1,1,0x1ff);x0=t2;y0=t4;}
{u32 t1=r6;int t2=X[atx(t1)];u32 t3=r1;int t4=Y[aty(t3)];r6=(r6+n6)&0xffffff;r1=wrap(r1,1,0x1ff);a=((i64)y0*x0<<9);fv=0;fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r6;int t2=X[atx(t1)];u32 t3=r1;int t4=Y[aty(t3)];r6=(r6+n6)&0xffffff;r1=wrap(r1,1,0x1ff);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r6;int t2=X[atx(t1)];u32 t3=r1;int t4=Y[aty(t3)];r6=(r6+n6)&0xffffff;r1=wrap(r1,1,0x1ff);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r6;int t2=X[atx(t1)];u32 t3=r1;int t4=Y[aty(t3)];r6=(r6+n6)&0xffffff;r1=wrap(r1,1,0x1ff);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r6;int t2=X[atx(t1)];u32 t3=r1;int t4=Y[aty(t3)];r6=(r6+n6)&0xffffff;r1=wrap(r1,1,0x1ff);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r6;int t2=X[atx(t1)];u32 t3=r1;int t4=Y[aty(t3)];r6=(r6+n6)&0xffffff;r1=wrap(r1,1,0x1ff);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{int t1=X[atx(r6)];int t2=Y[aty(r1)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t1;y0=t2;}
{fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;}
{int t1=sx(m5);m1=(t1)&0xffffff;}
{int t1=lim(a);u32 t2=r7;r7=wrap(r7,(int)n7,0x1f);X[tox(t2)]=t1;}
{int t1=lim(a);u32 t2=r4;r4=modu(r4,sx(1),0x17);X[tox(t2)]=t1;}
SPILL;S.call(r2,11);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r6=r6;S.r7=r7;S.n0=n0;S.n3=n3;S.n4=n4;S.n6=n6;S.n7=n7;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m6=m6;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r6=S.r6;r7=S.r7;n0=S.n0;n3=S.n3;n4=S.n4;n6=S.n6;n7=S.n7;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m6=S.m6;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_29be_12(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r6=S.r6;u32 r7=S.r7;u32 n0=S.n0;u32 n3=S.n3;u32 n4=S.n4;u32 n6=S.n6;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m6=S.m6;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{u32 t1=r0;int t2=X[atx(t1)],t3=Y[atx(t1)];r0=wrap(r0,1,0xf);x1=t2;x0=t3;}
{int t1=X[atx(r5)];a=((i64)x1<<32);y0=t1;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=wrap(r0,1,0xf);b=((i64)y0*x0<<9);fv=0;fz=fe=b;y0=t2;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=wrap(r0,1,0xf);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r5=(t2)&0xffffff;}
{int t1=lim(b);b=0;fz=fe=0;fv=0;x0=t1;}
{int t1=X[atx(r0)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t1;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=wrap(r0,(int)n0,0xf);set1(b,(int)(b>>32)|(x1));fz=sx(b>>32);fv=0;r6=(t2)&0xffffff;}
{{i64 s=b;int n=15;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{int t1=sx(a>>32);u32 t2=r4;r4=wrap(r4,1,0xf);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;X[tox(t2)]=t1;}
{u32 t1=r4;int t2=X[atx(t1)];r4=wrap(r4,(int)n4,0xf);a=0;fz=fe=0;fv=0;r2=(t2)&0xffffff;}
{int t1=sx(b>>32);set1(a,~(int)(a>>32));fz=sx(a>>32);fv=0;r1=(t1)&0xffffff;}
{int t1=sx(b>>8);x0=t1;}
{u32 t1=r6;int t2=X[atx(t1)];u32 t3=r3;int t4=Y[aty(t3)];r6=(r6+1)&0xffffff;r3=wrap(r3,(int)n3,0x7);x1=t2;y0=t4;}
{u32 t1=r6;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r6=(r6+1)&0xffffff;r0=wrap(r0,1,0xf);b=((i64)x1*x0<<9);fv=0;fz=fe=b;x1=t2;y0=t4;}
{{u32 s=(b>>32)&0xffffff;int n=3;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
if(fz>=0){i64 z=fz,e=fe;int v=fv,c=fc;fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;set1(b,~(int)(b>>32));fz=sx(b>>32);fv=0; fz=z;fe=e;fv=v;fc=c;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)x1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
{int t1=X[atx(r6)];u32 t2=r0;int t3=Y[aty(t2)];r0=wrap(r0,1,0xf);x1=t1;y0=t3;}
{int t1=sx(a>>32);{u64 q=((i64)x1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;n6=(t1)&0xffffff;}
{m1=(33279)&0xffffff;}
{int t1=sx(b>>32);a=0;fz=fe=0;fv=0;r6=(t1)&0xffffff;}
{r4=wrap(r4,1,0xf);}
{u32 t1=r6;int t2=X[atx(t1)];u32 t3=r1;int t4=Y[aty(t3)];r6=(r6+n6)&0xffffff;r1=wrap(r1,1,0x1ff);x0=t2;y0=t4;}
{u32 t1=r6;int t2=X[atx(t1)];u32 t3=r1;int t4=Y[aty(t3)];r6=(r6+n6)&0xffffff;r1=wrap(r1,1,0x1ff);a=((i64)y0*x0<<9);fv=0;fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r6;int t2=X[atx(t1)];u32 t3=r1;int t4=Y[aty(t3)];r6=(r6+n6)&0xffffff;r1=wrap(r1,1,0x1ff);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r6;int t2=X[atx(t1)];u32 t3=r1;int t4=Y[aty(t3)];r6=(r6+n6)&0xffffff;r1=wrap(r1,1,0x1ff);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r6;int t2=X[atx(t1)];u32 t3=r1;int t4=Y[aty(t3)];r6=(r6+n6)&0xffffff;r1=wrap(r1,1,0x1ff);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r6;int t2=X[atx(t1)];u32 t3=r1;int t4=Y[aty(t3)];r6=(r6+n6)&0xffffff;r1=wrap(r1,1,0x1ff);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r6;int t2=X[atx(t1)];u32 t3=r1;int t4=Y[aty(t3)];r6=(r6+n6)&0xffffff;r1=wrap(r1,1,0x1ff);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{int t1=X[atx(r6)];int t2=Y[aty(r1)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t1;y0=t2;}
{fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;}
{int t1=sx(m5);m1=(t1)&0xffffff;}
{int t1=lim(a);u32 t2=r7;r7=(r7+n7)&0xffffff;X[tox(t2)]=t1;}
{int t1=lim(a);u32 t2=r4;r4=wrap(r4,1,0xf);X[tox(t2)]=t1;}
SPILL;S.call(r2,12);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r6=r6;S.r7=r7;S.n0=n0;S.n3=n3;S.n4=n4;S.n6=n6;S.n7=n7;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m6=m6;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r6=S.r6;r7=S.r7;n0=S.n0;n3=S.n3;n4=S.n4;n6=S.n6;n7=S.n7;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m6=S.m6;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_29be_13(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r6=S.r6;u32 r7=S.r7;u32 n0=S.n0;u32 n3=S.n3;u32 n4=S.n4;u32 n6=S.n6;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m6=S.m6;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{u32 t1=r0;int t2=X[atx(t1)],t3=Y[atx(t1)];r0=wrap(r0,1,0x1f);x1=t2;x0=t3;}
{int t1=X[atx(r5)];a=((i64)x1<<32);y0=t1;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=wrap(r0,1,0x1f);b=((i64)y0*x0<<9);fv=0;fz=fe=b;y0=t2;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=wrap(r0,1,0x1f);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r5=(t2)&0xffffff;}
{int t1=lim(b);b=0;fz=fe=0;fv=0;x0=t1;}
{int t1=X[atx(r0)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t1;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=wrap(r0,(int)n0,0x1f);set1(b,(int)(b>>32)|(x1));fz=sx(b>>32);fv=0;r6=(t2)&0xffffff;}
{{i64 s=b;int n=15;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{int t1=sx(a>>32);u32 t2=r4;r4=wrap(r4,1,0x1f);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;X[tox(t2)]=t1;}
{u32 t1=r4;int t2=X[atx(t1)];r4=wrap(r4,(int)n4,0x1f);a=0;fz=fe=0;fv=0;r2=(t2)&0xffffff;}
{int t1=sx(b>>32);set1(a,~(int)(a>>32));fz=sx(a>>32);fv=0;r1=(t1)&0xffffff;}
{int t1=sx(b>>8);x0=t1;}
{u32 t1=r6;int t2=X[atx(t1)];u32 t3=r3;int t4=Y[aty(t3)];r6=(r6+1)&0xffffff;r3=modu(r3,sx(n3),0x17);x1=t2;y0=t4;}
{u32 t1=r6;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r6=(r6+1)&0xffffff;r0=wrap(r0,1,0x1f);b=((i64)x1*x0<<9);fv=0;fz=fe=b;x1=t2;y0=t4;}
{{u32 s=(b>>32)&0xffffff;int n=3;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
if(fz>=0){i64 z=fz,e=fe;int v=fv,c=fc;fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;set1(b,~(int)(b>>32));fz=sx(b>>32);fv=0; fz=z;fe=e;fv=v;fc=c;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)x1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
{int t1=X[atx(r6)];u32 t2=r0;int t3=Y[aty(t2)];r0=wrap(r0,1,0x1f);x1=t1;y0=t3;}
{int t1=sx(a>>32);{u64 q=((i64)x1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;n6=(t1)&0xffffff;}
{m1=(33279)&0xffffff;}
{int t1=sx(b>>32);a=0;fz=fe=0;fv=0;r6=(t1)&0xffffff;}
{r4=wrap(r4,1,0x1f);}
{u32 t1=r6;int t2=X[atx(t1)];u32 t3=r1;int t4=Y[aty(t3)];r6=(r6+n6)&0xffffff;r1=wrap(r1,1,0x1ff);x0=t2;y0=t4;}
{u32 t1=r6;int t2=X[atx(t1)];u32 t3=r1;int t4=Y[aty(t3)];r6=(r6+n6)&0xffffff;r1=wrap(r1,1,0x1ff);a=((i64)y0*x0<<9);fv=0;fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r6;int t2=X[atx(t1)];u32 t3=r1;int t4=Y[aty(t3)];r6=(r6+n6)&0xffffff;r1=wrap(r1,1,0x1ff);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r6;int t2=X[atx(t1)];u32 t3=r1;int t4=Y[aty(t3)];r6=(r6+n6)&0xffffff;r1=wrap(r1,1,0x1ff);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r6;int t2=X[atx(t1)];u32 t3=r1;int t4=Y[aty(t3)];r6=(r6+n6)&0xffffff;r1=wrap(r1,1,0x1ff);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r6;int t2=X[atx(t1)];u32 t3=r1;int t4=Y[aty(t3)];r6=(r6+n6)&0xffffff;r1=wrap(r1,1,0x1ff);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r6;int t2=X[atx(t1)];u32 t3=r1;int t4=Y[aty(t3)];r6=(r6+n6)&0xffffff;r1=wrap(r1,1,0x1ff);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{int t1=X[atx(r6)];int t2=Y[aty(r1)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t1;y0=t2;}
{fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;}
{int t1=sx(m5);m1=(t1)&0xffffff;}
{int t1=lim(a);u32 t2=r7;r7=modu(r7,sx(n7),0x2f);X[tox(t2)]=t1;}
{int t1=lim(a);u32 t2=r4;r4=wrap(r4,1,0x1f);X[tox(t2)]=t1;}
SPILL;S.call(r2,13);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.r1=r1;S.r4=r4;S.m0=m0;S.m1=m1;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;r1=S.r1;r4=S.r4;m0=S.m0;m1=S.m1;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_29e3(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;u32 r1=S.r1;u32 r4=S.r4;u32 m0=S.m0;u32 m1=S.m1;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc2a08=0;int lc2a1a=0;
{b=0;fz=fe=0;fv=0;r1=(1785)&0xffffff;}
{int t1=X[0x24];a=0;fz=fe=0;fv=0;set1(b,t1);}
{{u32 s=(b>>32)&0xffffff;int n=16;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;}
{int t1=X[0x25];set1(a,t1);}
{{u32 s=(a>>32)&0xffffff;int n=16;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;}
{int t1=sx(b>>32);u32 t2=r1;r1=(r1+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=sx(a>>32);u32 t2=r1;r1=(r1+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=X[0x26];set1(a,t1);}
{{u32 s=(a>>32)&0xffffff;int n=16;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;}
{set1(b,(int)(b>>32)&(224));fz=sx(b>>32);fv=0;}
{int t1=sx(a>>32);u32 t2=r1;r1=(r1-1)&0xffffff;X[tox(t2)]=t1;}
{set1(a,3);}
{{u64 q=((i64)192<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
{set1(b,2);}
if(fz==0){a=b;}
{r1=(r1-1)&0xffffff;}
{int t1=X[0xed96];x0=t1;}
{int t1=X[0xed97];b=(i64)(t1)<<32;}
{int t1=x0;{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;r4=(t1)&0xffffff;}
{x0=512;}
if((fz==0||(fz<0)!=fv)){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
{{u64 q=((i64)1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{{u64 q=b;fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz!=0&&(fz<0)==fv))goto L2a10;
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;x0=t2;}
{int t1=sx(r4);X[0xed99]=t1;}
{int t1=x0;X[0xed98]=t1;}
{m4=(511)&0xffffff;}
lc2a08=sx(a>>32)&0xffffff;if(!lc2a08)goto L2a0c;
L2a0a:;{int t1=x0;u32 t2=r4;r4=modu(r4,sx(1),0x1ff);X[tox(t2)]=t1;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;x0=t2;} E2a08:if(--lc2a08>0)goto L2a0a;
L2a0c:;{int t1=sx(r4);a=0;fz=fe=0;fv=0;X[0xed96]=t1;}
{int t1=sx(m0);m4=(t1)&0xffffff;}
SPILL;return;
L2a10:;{int t1=X[0xed98];b=(i64)(t1)<<32;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;x0=t2;}
{int t1=X[0xed99];{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;r4=(t1)&0xffffff;}
if(fz!=0)goto L2a1f;
{{u64 q=((i64)3<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz!=0&&(fz<0)==fv))goto L2a1f;
{m4=(511)&0xffffff;}
lc2a1a=sx(a>>32)&0xffffff;if(!lc2a1a)goto L2a1e;
L2a1c:;{int t1=x0;u32 t2=r4;r4=modu(r4,sx(1),0x1ff);X[tox(t2)]=t1;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;x0=t2;} E2a1a:if(--lc2a1a>0)goto L2a1c;
L2a1e:;{int t1=sx(m0);m4=(t1)&0xffffff;}
L2a1f:;SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.r1=r1;S.r4=r4;S.m0=m0;S.m1=m1;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;r1=S.r1;r4=S.r4;m0=S.m0;m1=S.m1;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_29f6(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;u32 r1=S.r1;u32 r4=S.r4;u32 m0=S.m0;u32 m1=S.m1;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc2a08=0;int lc2a1a=0;
{int t1=X[0xed96];x0=t1;}
{int t1=X[0xed97];b=(i64)(t1)<<32;}
{int t1=x0;{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;r4=(t1)&0xffffff;}
{x0=512;}
if((fz==0||(fz<0)!=fv)){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
{{u64 q=((i64)1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{{u64 q=b;fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz!=0&&(fz<0)==fv))goto L2a10;
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;x0=t2;}
{int t1=sx(r4);X[0xed99]=t1;}
{int t1=x0;X[0xed98]=t1;}
{m4=(511)&0xffffff;}
lc2a08=sx(a>>32)&0xffffff;if(!lc2a08)goto L2a0c;
L2a0a:;{int t1=x0;u32 t2=r4;r4=modu(r4,sx(1),0x1ff);X[tox(t2)]=t1;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;x0=t2;} E2a08:if(--lc2a08>0)goto L2a0a;
L2a0c:;{int t1=sx(r4);a=0;fz=fe=0;fv=0;X[0xed96]=t1;}
{int t1=sx(m0);m4=(t1)&0xffffff;}
SPILL;return;
L2a10:;{int t1=X[0xed98];b=(i64)(t1)<<32;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;x0=t2;}
{int t1=X[0xed99];{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;r4=(t1)&0xffffff;}
if(fz!=0)goto L2a1f;
{{u64 q=((i64)3<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz!=0&&(fz<0)==fv))goto L2a1f;
{m4=(511)&0xffffff;}
lc2a1a=sx(a>>32)&0xffffff;if(!lc2a1a)goto L2a1e;
L2a1c:;{int t1=x0;u32 t2=r4;r4=modu(r4,sx(1),0x1ff);X[tox(t2)]=t1;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;x0=t2;} E2a1a:if(--lc2a1a>0)goto L2a1c;
L2a1e:;{int t1=sx(m0);m4=(t1)&0xffffff;}
L2a1f:;SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a0f(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.r1=r1;S.r4=r4;S.m0=m0;S.m1=m1;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;r1=S.r1;r4=S.r4;m0=S.m0;m1=S.m1;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a10(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;u32 r1=S.r1;u32 r4=S.r4;u32 m0=S.m0;u32 m1=S.m1;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc2a1a=0;
{int t1=X[0xed98];b=(i64)(t1)<<32;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;x0=t2;}
{int t1=X[0xed99];{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;r4=(t1)&0xffffff;}
if(fz!=0)goto L2a1f;
{{u64 q=((i64)3<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz!=0&&(fz<0)==fv))goto L2a1f;
{m4=(511)&0xffffff;}
lc2a1a=sx(a>>32)&0xffffff;if(!lc2a1a)goto L2a1e;
L2a1c:;{int t1=x0;u32 t2=r4;r4=modu(r4,sx(1),0x1ff);X[tox(t2)]=t1;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;x0=t2;} E2a1a:if(--lc2a1a>0)goto L2a1c;
L2a1e:;{int t1=sx(m0);m4=(t1)&0xffffff;}
L2a1f:;SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.b=b;S.x0=x0;S.y0=y0;S.r0=r0;S.r2=r2;S.r4=r4;S.m0=m0;S.m2=m2;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL b=S.b;x0=S.x0;y0=S.y0;r0=S.r0;r2=S.r2;r4=S.r4;m0=S.m0;m2=S.m2;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a3f(State& S){
i64 b=S.b;int x0=S.x0;int y0=S.y0;u32 r0=S.r0;u32 r2=S.r2;u32 r4=S.r4;u32 m0=S.m0;u32 m2=S.m2;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{int t1=X[0xf];set1(b,t1);}
{{i64 s=b;int n=16;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{u32 t1=r4;{u32&r=t1;r=(r-0x7)&0xffffff;}int t2=X[atx(t1)];r2=(t2)&0xffffff;}
{r0=(r0+1)&0xffffff;{u32 s=(b>>32)&0xffffff;int n=1;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0-1)&0xffffff;y0=t2;}
{int t1=sx(b>>32);b=((i64)y0<<32);x0=t1;}
{fv=__builtin_sub_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;}
{int t1=sx(b>>32);X[tox(r0)]=t1;}
SPILL;S.call(r2,0);return;
}
#undef SPILL
#undef FILL
#define SPILL S.b=b;S.x0=x0;S.y0=y0;S.r0=r0;S.r2=r2;S.r4=r4;S.m0=m0;S.m2=m2;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL b=S.b;x0=S.x0;y0=S.y0;r0=S.r0;r2=S.r2;r4=S.r4;m0=S.m0;m2=S.m2;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a3f_1(State& S){
i64 b=S.b;int x0=S.x0;int y0=S.y0;u32 r0=S.r0;u32 r2=S.r2;u32 r4=S.r4;u32 m0=S.m0;u32 m2=S.m2;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{int t1=X[0xf];set1(b,t1);}
{{i64 s=b;int n=16;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{u32 t1=r4;{u32&r=t1;r=(r-0x7)&0xffffff;}int t2=X[atx(t1)];r2=(t2)&0xffffff;}
{r0=(r0+1)&0xffffff;{u32 s=(b>>32)&0xffffff;int n=1;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0-1)&0xffffff;y0=t2;}
{int t1=sx(b>>32);b=((i64)y0<<32);x0=t1;}
{fv=__builtin_sub_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;}
{int t1=sx(b>>32);X[tox(r0)]=t1;}
SPILL;S.call(r2,1);return;
}
#undef SPILL
#undef FILL
#define SPILL S.b=b;S.x0=x0;S.y0=y0;S.r0=r0;S.r2=r2;S.r4=r4;S.m0=m0;S.m2=m2;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL b=S.b;x0=S.x0;y0=S.y0;r0=S.r0;r2=S.r2;r4=S.r4;m0=S.m0;m2=S.m2;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a3f_2(State& S){
i64 b=S.b;int x0=S.x0;int y0=S.y0;u32 r0=S.r0;u32 r2=S.r2;u32 r4=S.r4;u32 m0=S.m0;u32 m2=S.m2;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{int t1=X[0xf];set1(b,t1);}
{{i64 s=b;int n=16;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{u32 t1=r4;{u32&r=t1;r=modu(r,-sx(0x7),0x17);}int t2=X[atx(t1)];r2=(t2)&0xffffff;}
{r0=modu(r0,sx(1),0x17);{u32 s=(b>>32)&0xffffff;int n=1;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=modu(r0,-sx(1),0x17);y0=t2;}
{int t1=sx(b>>32);b=((i64)y0<<32);x0=t1;}
{fv=__builtin_sub_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;}
{int t1=sx(b>>32);X[tox(r0)]=t1;}
SPILL;S.call(r2,2);return;
}
#undef SPILL
#undef FILL
#define SPILL S.b=b;S.x0=x0;S.y0=y0;S.r0=r0;S.r2=r2;S.r4=r4;S.m0=m0;S.m2=m2;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL b=S.b;x0=S.x0;y0=S.y0;r0=S.r0;r2=S.r2;r4=S.r4;m0=S.m0;m2=S.m2;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a3f_3(State& S){
i64 b=S.b;int x0=S.x0;int y0=S.y0;u32 r0=S.r0;u32 r2=S.r2;u32 r4=S.r4;u32 m0=S.m0;u32 m2=S.m2;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{int t1=X[0xf];set1(b,t1);}
{{i64 s=b;int n=16;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{u32 t1=r4;{u32&r=t1;r=(r-0x7)&0xffffff;}int t2=X[atx(t1)];r2=(t2)&0xffffff;}
{r0=(r0+1)&0xffffff;{u32 s=(b>>32)&0xffffff;int n=1;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0-1)&0xffffff;y0=t2;}
{int t1=sx(b>>32);b=((i64)y0<<32);x0=t1;}
{fv=__builtin_sub_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;}
{int t1=sx(b>>32);X[tox(r0)]=t1;}
SPILL;S.call(r2,3);return;
}
#undef SPILL
#undef FILL
#define SPILL S.b=b;S.x0=x0;S.y0=y0;S.r0=r0;S.r2=r2;S.r4=r4;S.m0=m0;S.m2=m2;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL b=S.b;x0=S.x0;y0=S.y0;r0=S.r0;r2=S.r2;r4=S.r4;m0=S.m0;m2=S.m2;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a3f_4(State& S){
i64 b=S.b;int x0=S.x0;int y0=S.y0;u32 r0=S.r0;u32 r2=S.r2;u32 r4=S.r4;u32 m0=S.m0;u32 m2=S.m2;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{int t1=X[0xf];set1(b,t1);}
{{i64 s=b;int n=16;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{u32 t1=r4;{u32&r=t1;r=wrap(r,-0x7,0x1f);}int t2=X[atx(t1)];r2=(t2)&0xffffff;}
{r0=wrap(r0,1,0x1f);{u32 s=(b>>32)&0xffffff;int n=1;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=wrap(r0,-1,0x1f);y0=t2;}
{int t1=sx(b>>32);b=((i64)y0<<32);x0=t1;}
{fv=__builtin_sub_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;}
{int t1=sx(b>>32);X[tox(r0)]=t1;}
SPILL;S.call(r2,4);return;
}
#undef SPILL
#undef FILL
#define SPILL S.b=b;S.x0=x0;S.y0=y0;S.r0=r0;S.r2=r2;S.r4=r4;S.m0=m0;S.m2=m2;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL b=S.b;x0=S.x0;y0=S.y0;r0=S.r0;r2=S.r2;r4=S.r4;m0=S.m0;m2=S.m2;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a3f_5(State& S){
i64 b=S.b;int x0=S.x0;int y0=S.y0;u32 r0=S.r0;u32 r2=S.r2;u32 r4=S.r4;u32 m0=S.m0;u32 m2=S.m2;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{int t1=X[0xf];set1(b,t1);}
{{i64 s=b;int n=16;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{u32 t1=r4;{u32&r=t1;r=(r-0x7)&0xffffff;}int t2=X[atx(t1)];r2=(t2)&0xffffff;}
{r0=(r0+1)&0xffffff;{u32 s=(b>>32)&0xffffff;int n=1;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0-1)&0xffffff;y0=t2;}
{int t1=sx(b>>32);b=((i64)y0<<32);x0=t1;}
{fv=__builtin_sub_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;}
{int t1=sx(b>>32);X[tox(r0)]=t1;}
SPILL;S.call(r2,5);return;
}
#undef SPILL
#undef FILL
#define SPILL S.b=b;S.x0=x0;S.y0=y0;S.r0=r0;S.r2=r2;S.r4=r4;S.m0=m0;S.m2=m2;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL b=S.b;x0=S.x0;y0=S.y0;r0=S.r0;r2=S.r2;r4=S.r4;m0=S.m0;m2=S.m2;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a3f_6(State& S){
i64 b=S.b;int x0=S.x0;int y0=S.y0;u32 r0=S.r0;u32 r2=S.r2;u32 r4=S.r4;u32 m0=S.m0;u32 m2=S.m2;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{int t1=X[0xf];set1(b,t1);}
{{i64 s=b;int n=16;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{u32 t1=r4;{u32&r=t1;r=wrap(r,-0x7,0xf);}int t2=X[atx(t1)];r2=(t2)&0xffffff;}
{r0=wrap(r0,1,0xf);{u32 s=(b>>32)&0xffffff;int n=1;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=wrap(r0,-1,0xf);y0=t2;}
{int t1=sx(b>>32);b=((i64)y0<<32);x0=t1;}
{fv=__builtin_sub_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;}
{int t1=sx(b>>32);X[tox(r0)]=t1;}
SPILL;S.call(r2,6);return;
}
#undef SPILL
#undef FILL
#define SPILL S.b=b;S.x0=x0;S.y0=y0;S.r0=r0;S.r2=r2;S.r4=r4;S.m0=m0;S.m2=m2;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL b=S.b;x0=S.x0;y0=S.y0;r0=S.r0;r2=S.r2;r4=S.r4;m0=S.m0;m2=S.m2;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a3f_9(State& S){
i64 b=S.b;int x0=S.x0;int y0=S.y0;u32 r0=S.r0;u32 r2=S.r2;u32 r4=S.r4;u32 m0=S.m0;u32 m2=S.m2;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{int t1=X[0xf];set1(b,t1);}
{{i64 s=b;int n=16;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{u32 t1=r4;{u32&r=t1;r=(r-0x7)&0xffffff;}int t2=X[atx(t1)];r2=(t2)&0xffffff;}
{r0=(r0+1)&0xffffff;{u32 s=(b>>32)&0xffffff;int n=1;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0-1)&0xffffff;y0=t2;}
{int t1=sx(b>>32);b=((i64)y0<<32);x0=t1;}
{fv=__builtin_sub_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;}
{int t1=sx(b>>32);X[tox(r0)]=t1;}
SPILL;S.call(r2,9);return;
}
#undef SPILL
#undef FILL
#define SPILL S.b=b;S.x0=x0;S.y0=y0;S.r0=r0;S.r2=r2;S.r4=r4;S.m0=m0;S.m2=m2;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL b=S.b;x0=S.x0;y0=S.y0;r0=S.r0;r2=S.r2;r4=S.r4;m0=S.m0;m2=S.m2;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a3f_10(State& S){
i64 b=S.b;int x0=S.x0;int y0=S.y0;u32 r0=S.r0;u32 r2=S.r2;u32 r4=S.r4;u32 m0=S.m0;u32 m2=S.m2;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{int t1=X[0xf];set1(b,t1);}
{{i64 s=b;int n=16;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{u32 t1=r4;{u32&r=t1;r=(r-0x7)&0xffffff;}int t2=X[atx(t1)];r2=(t2)&0xffffff;}
{r0=(r0+1)&0xffffff;{u32 s=(b>>32)&0xffffff;int n=1;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0-1)&0xffffff;y0=t2;}
{int t1=sx(b>>32);b=((i64)y0<<32);x0=t1;}
{fv=__builtin_sub_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;}
{int t1=sx(b>>32);X[tox(r0)]=t1;}
SPILL;S.call(r2,10);return;
}
#undef SPILL
#undef FILL
#define SPILL S.b=b;S.x0=x0;S.y0=y0;S.r0=r0;S.r2=r2;S.r4=r4;S.m0=m0;S.m2=m2;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL b=S.b;x0=S.x0;y0=S.y0;r0=S.r0;r2=S.r2;r4=S.r4;m0=S.m0;m2=S.m2;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a3f_11(State& S){
i64 b=S.b;int x0=S.x0;int y0=S.y0;u32 r0=S.r0;u32 r2=S.r2;u32 r4=S.r4;u32 m0=S.m0;u32 m2=S.m2;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{int t1=X[0xf];set1(b,t1);}
{{i64 s=b;int n=16;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{u32 t1=r4;{u32&r=t1;r=modu(r,-sx(0x7),0x17);}int t2=X[atx(t1)];r2=(t2)&0xffffff;}
{r0=modu(r0,sx(1),0x17);{u32 s=(b>>32)&0xffffff;int n=1;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=modu(r0,-sx(1),0x17);y0=t2;}
{int t1=sx(b>>32);b=((i64)y0<<32);x0=t1;}
{fv=__builtin_sub_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;}
{int t1=sx(b>>32);X[tox(r0)]=t1;}
SPILL;S.call(r2,11);return;
}
#undef SPILL
#undef FILL
#define SPILL S.b=b;S.x0=x0;S.y0=y0;S.r0=r0;S.r2=r2;S.r4=r4;S.m0=m0;S.m2=m2;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL b=S.b;x0=S.x0;y0=S.y0;r0=S.r0;r2=S.r2;r4=S.r4;m0=S.m0;m2=S.m2;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a3f_12(State& S){
i64 b=S.b;int x0=S.x0;int y0=S.y0;u32 r0=S.r0;u32 r2=S.r2;u32 r4=S.r4;u32 m0=S.m0;u32 m2=S.m2;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{int t1=X[0xf];set1(b,t1);}
{{i64 s=b;int n=16;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{u32 t1=r4;{u32&r=t1;r=wrap(r,-0x7,0xf);}int t2=X[atx(t1)];r2=(t2)&0xffffff;}
{r0=wrap(r0,1,0xf);{u32 s=(b>>32)&0xffffff;int n=1;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=wrap(r0,-1,0xf);y0=t2;}
{int t1=sx(b>>32);b=((i64)y0<<32);x0=t1;}
{fv=__builtin_sub_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;}
{int t1=sx(b>>32);X[tox(r0)]=t1;}
SPILL;S.call(r2,12);return;
}
#undef SPILL
#undef FILL
#define SPILL S.b=b;S.x0=x0;S.y0=y0;S.r0=r0;S.r2=r2;S.r4=r4;S.m0=m0;S.m2=m2;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL b=S.b;x0=S.x0;y0=S.y0;r0=S.r0;r2=S.r2;r4=S.r4;m0=S.m0;m2=S.m2;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a3f_13(State& S){
i64 b=S.b;int x0=S.x0;int y0=S.y0;u32 r0=S.r0;u32 r2=S.r2;u32 r4=S.r4;u32 m0=S.m0;u32 m2=S.m2;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{int t1=X[0xf];set1(b,t1);}
{{i64 s=b;int n=16;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{u32 t1=r4;{u32&r=t1;r=wrap(r,-0x7,0x1f);}int t2=X[atx(t1)];r2=(t2)&0xffffff;}
{r0=wrap(r0,1,0x1f);{u32 s=(b>>32)&0xffffff;int n=1;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=wrap(r0,-1,0x1f);y0=t2;}
{int t1=sx(b>>32);b=((i64)y0<<32);x0=t1;}
{fv=__builtin_sub_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;}
{int t1=sx(b>>32);X[tox(r0)]=t1;}
SPILL;S.call(r2,13);return;
}
#undef SPILL
#undef FILL
#define SPILL S.r2=r2;S.r4=r4;S.m2=m2;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL r2=S.r2;r4=S.r4;m2=S.m2;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a49(State& S){
u32 r2=S.r2;u32 r4=S.r4;u32 m2=S.m2;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{u32 t1=r4;{u32&r=t1;r=(r-0x7)&0xffffff;}int t2=X[atx(t1)];r2=(t2)&0xffffff;}
SPILL;S.call(r2,0);return;
}
#undef SPILL
#undef FILL
#define SPILL S.r2=r2;S.r4=r4;S.m2=m2;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL r2=S.r2;r4=S.r4;m2=S.m2;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a49_1(State& S){
u32 r2=S.r2;u32 r4=S.r4;u32 m2=S.m2;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{u32 t1=r4;{u32&r=t1;r=(r-0x7)&0xffffff;}int t2=X[atx(t1)];r2=(t2)&0xffffff;}
SPILL;S.call(r2,1);return;
}
#undef SPILL
#undef FILL
#define SPILL S.r2=r2;S.r4=r4;S.m2=m2;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL r2=S.r2;r4=S.r4;m2=S.m2;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a49_2(State& S){
u32 r2=S.r2;u32 r4=S.r4;u32 m2=S.m2;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{u32 t1=r4;{u32&r=t1;r=modu(r,-sx(0x7),0x17);}int t2=X[atx(t1)];r2=(t2)&0xffffff;}
SPILL;S.call(r2,2);return;
}
#undef SPILL
#undef FILL
#define SPILL S.r2=r2;S.r4=r4;S.m2=m2;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL r2=S.r2;r4=S.r4;m2=S.m2;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a49_3(State& S){
u32 r2=S.r2;u32 r4=S.r4;u32 m2=S.m2;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{u32 t1=r4;{u32&r=t1;r=(r-0x7)&0xffffff;}int t2=X[atx(t1)];r2=(t2)&0xffffff;}
SPILL;S.call(r2,3);return;
}
#undef SPILL
#undef FILL
#define SPILL S.r2=r2;S.r4=r4;S.m2=m2;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL r2=S.r2;r4=S.r4;m2=S.m2;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a49_4(State& S){
u32 r2=S.r2;u32 r4=S.r4;u32 m2=S.m2;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{u32 t1=r4;{u32&r=t1;r=wrap(r,-0x7,0x1f);}int t2=X[atx(t1)];r2=(t2)&0xffffff;}
SPILL;S.call(r2,4);return;
}
#undef SPILL
#undef FILL
#define SPILL S.r2=r2;S.r4=r4;S.m2=m2;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL r2=S.r2;r4=S.r4;m2=S.m2;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a49_5(State& S){
u32 r2=S.r2;u32 r4=S.r4;u32 m2=S.m2;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{u32 t1=r4;{u32&r=t1;r=(r-0x7)&0xffffff;}int t2=X[atx(t1)];r2=(t2)&0xffffff;}
SPILL;S.call(r2,5);return;
}
#undef SPILL
#undef FILL
#define SPILL S.r2=r2;S.r4=r4;S.m2=m2;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL r2=S.r2;r4=S.r4;m2=S.m2;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a49_6(State& S){
u32 r2=S.r2;u32 r4=S.r4;u32 m2=S.m2;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{u32 t1=r4;{u32&r=t1;r=wrap(r,-0x7,0xf);}int t2=X[atx(t1)];r2=(t2)&0xffffff;}
SPILL;S.call(r2,6);return;
}
#undef SPILL
#undef FILL
#define SPILL S.r2=r2;S.r4=r4;S.m2=m2;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL r2=S.r2;r4=S.r4;m2=S.m2;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a49_9(State& S){
u32 r2=S.r2;u32 r4=S.r4;u32 m2=S.m2;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{u32 t1=r4;{u32&r=t1;r=(r-0x7)&0xffffff;}int t2=X[atx(t1)];r2=(t2)&0xffffff;}
SPILL;S.call(r2,9);return;
}
#undef SPILL
#undef FILL
#define SPILL S.r2=r2;S.r4=r4;S.m2=m2;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL r2=S.r2;r4=S.r4;m2=S.m2;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a49_10(State& S){
u32 r2=S.r2;u32 r4=S.r4;u32 m2=S.m2;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{u32 t1=r4;{u32&r=t1;r=(r-0x7)&0xffffff;}int t2=X[atx(t1)];r2=(t2)&0xffffff;}
SPILL;S.call(r2,10);return;
}
#undef SPILL
#undef FILL
#define SPILL S.r2=r2;S.r4=r4;S.m2=m2;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL r2=S.r2;r4=S.r4;m2=S.m2;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a49_11(State& S){
u32 r2=S.r2;u32 r4=S.r4;u32 m2=S.m2;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{u32 t1=r4;{u32&r=t1;r=modu(r,-sx(0x7),0x17);}int t2=X[atx(t1)];r2=(t2)&0xffffff;}
SPILL;S.call(r2,11);return;
}
#undef SPILL
#undef FILL
#define SPILL S.r2=r2;S.r4=r4;S.m2=m2;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL r2=S.r2;r4=S.r4;m2=S.m2;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a49_12(State& S){
u32 r2=S.r2;u32 r4=S.r4;u32 m2=S.m2;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{u32 t1=r4;{u32&r=t1;r=wrap(r,-0x7,0xf);}int t2=X[atx(t1)];r2=(t2)&0xffffff;}
SPILL;S.call(r2,12);return;
}
#undef SPILL
#undef FILL
#define SPILL S.r2=r2;S.r4=r4;S.m2=m2;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL r2=S.r2;r4=S.r4;m2=S.m2;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a49_13(State& S){
u32 r2=S.r2;u32 r4=S.r4;u32 m2=S.m2;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{u32 t1=r4;{u32&r=t1;r=wrap(r,-0x7,0x1f);}int t2=X[atx(t1)];r2=(t2)&0xffffff;}
SPILL;S.call(r2,13);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r6=r6;S.r7=r7;S.n0=n0;S.n1=n1;S.n3=n3;S.n4=n4;S.n7=n7;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m6=m6;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r6=S.r6;r7=S.r7;n0=S.n0;n1=S.n1;n3=S.n3;n4=S.n4;n7=S.n7;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m6=S.m6;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a4c(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r6=S.r6;u32 r7=S.r7;u32 n0=S.n0;u32 n1=S.n1;u32 n3=S.n3;u32 n4=S.n4;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m6=S.m6;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{u32 t1=r0;int t2=X[atx(t1)],t3=Y[atx(t1)];r0=(r0+n0)&0xffffff;x1=t2;x0=t3;}
{u32 t1=r0;int t2=X[atx(t1)],t3=Y[atx(t1)];r0=(r0+1)&0xffffff;a=(i64)(t2)<<32;b=(i64)(t3)<<32;}
{fv=__builtin_add_overflow(a,((i64)(x1&0xffffff)*(i64)(x0&0xffffff)<<9),&a);fz=fe=a;}
{int t1=X[0xc];{u64 q=a;b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x0=t1;}
{int t1=sx(a>>32);r2=(t1)&0xffffff;}
{{i64 s=a;int n=11;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{set1(a,(int)(a>>32)&(2040));fz=sx(a>>32);fv=0;}
{int t1=sx(b>>32);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r1=(t1)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;m1=(t2)&0xffffff;}
{int t1=sx(a>>32);r6=(t1)&0xffffff;}
{int t1=sx(m2);n1=(t1)&0xffffff;}
{int t1=sx(m1);m2=(t1)&0xffffff;}
{int t1=Y[aty(r0)];x1=t1;}
{u32 t1=r6;int t2=X[atx(t1)];u32 t3=r1;int t4=Y[aty(t3)];r6=(r6+1)&0xffffff;r1=agu(r1,sx(1),m1);x0=t2;y0=t4;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=agu(r2,sx(1),m2);a=((i64)y0*x0<<9);fv=0;fz=fe=a;y0=t2;}
{u32 t1=r6;int t2=X[atx(t1)];u32 t3=r1;int t4=Y[aty(t3)];r6=(r6+1)&0xffffff;r1=agu(r1,sx(1),m1);b=((i64)y0*x0<<9);fv=0;fz=fe=b;x0=t2;y0=t4;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=agu(r2,sx(1),m2);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;y0=t2;}
{u32 t1=r6;int t2=X[atx(t1)];u32 t3=r1;int t4=Y[aty(t3)];r6=(r6+1)&0xffffff;r1=agu(r1,sx(1),m1);fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x0=t2;y0=t4;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=agu(r2,sx(1),m2);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;y0=t2;}
{u32 t1=r6;int t2=X[atx(t1)];u32 t3=r1;int t4=Y[aty(t3)];r6=(r6+1)&0xffffff;r1=agu(r1,sx(1),m1);fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x0=t2;y0=t4;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=agu(r2,sx(1),m2);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;y0=t2;}
{u32 t1=r6;int t2=X[atx(t1)];u32 t3=r1;int t4=Y[aty(t3)];r6=(r6+1)&0xffffff;r1=agu(r1,sx(1),m1);fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x0=t2;y0=t4;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=agu(r2,sx(1),m2);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;y0=t2;}
{u32 t1=r6;int t2=X[atx(t1)];u32 t3=r1;int t4=Y[aty(t3)];r6=(r6+1)&0xffffff;r1=agu(r1,sx(1),m1);fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x0=t2;y0=t4;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=agu(r2,sx(1),m2);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;y0=t2;}
{u32 t1=r6;int t2=X[atx(t1)];u32 t3=r1;int t4=Y[aty(t3)];r6=(r6+1)&0xffffff;r1=agu(r1,sx(1),m1);fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x0=t2;y0=t4;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=agu(r2,sx(1),m2);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;y0=t2;}
{u32 t1=r6;int t2=X[atx(t1)];u32 t3=r1;int t4=Y[aty(t3)];r6=(r6+1)&0xffffff;r1=agu(r1,sx(1),m1);fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x0=t2;y0=t4;}
{int t1=Y[aty(r2)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,0);fz=fe=a;y0=t1;}
{int t1=sx(r4);fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;b=rnd(b,0);fz=fe=b;r6=(t1)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(a);r4=(r4+1)&0xffffff;x0=t2;y0=t3;}
{int t1=lim(b);fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;y0=t1;}
{int t1=Y[aty(r4)];fv=__builtin_sub_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;b=rnd(b,0);fz=fe=b;a=(i64)(t1)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+1)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r2=(t2)&0xffffff;}
{int t1=X[atx(r5)];x0=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+n4)&0xffffff;r5=(t2)&0xffffff;}
{int t1=lim(b);u32 t2=r0;u32 t3=r4;int t4=Y[aty(t3)];r0=(r0+n0)&0xffffff;r4=(r4+1)&0xffffff;X[tox(t2)]=t1;y0=t4;}
{int t1=sx(n1);m2=(t1)&0xffffff;}
{int t1=lim(b);u32 t2=r7;int t3=y0;u32 t4=r3;r7=(r7+n7)&0xffffff;r3=(r3+n3)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{int t1=sx(m6);m1=(t1)&0xffffff;}
{int t1=sx(a>>32);X[tox(r6)]=t1;}
SPILL;S.call(r2,1);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r6=r6;S.r7=r7;S.n0=n0;S.n1=n1;S.n3=n3;S.n4=n4;S.n7=n7;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m6=m6;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r6=S.r6;r7=S.r7;n0=S.n0;n1=S.n1;n3=S.n3;n4=S.n4;n7=S.n7;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m6=S.m6;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a4c_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r6=S.r6;u32 r7=S.r7;u32 n0=S.n0;u32 n1=S.n1;u32 n3=S.n3;u32 n4=S.n4;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m6=S.m6;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{u32 t1=r0;int t2=X[atx(t1)],t3=Y[atx(t1)];r0=modu(r0,sx(n0),0x17);x1=t2;x0=t3;}
{u32 t1=r0;int t2=X[atx(t1)],t3=Y[atx(t1)];r0=modu(r0,sx(1),0x17);a=(i64)(t2)<<32;b=(i64)(t3)<<32;}
{fv=__builtin_add_overflow(a,((i64)(x1&0xffffff)*(i64)(x0&0xffffff)<<9),&a);fz=fe=a;}
{int t1=X[0xc];{u64 q=a;b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x0=t1;}
{int t1=sx(a>>32);r2=(t1)&0xffffff;}
{{i64 s=a;int n=11;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{set1(a,(int)(a>>32)&(2040));fz=sx(a>>32);fv=0;}
{int t1=sx(b>>32);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r1=(t1)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];r0=modu(r0,sx(1),0x17);m1=(t2)&0xffffff;}
{int t1=sx(a>>32);r6=(t1)&0xffffff;}
{int t1=sx(m2);n1=(t1)&0xffffff;}
{int t1=sx(m1);m2=(t1)&0xffffff;}
{int t1=Y[aty(r0)];x1=t1;}
{u32 t1=r6;int t2=X[atx(t1)];u32 t3=r1;int t4=Y[aty(t3)];r6=(r6+1)&0xffffff;r1=agu(r1,sx(1),m1);x0=t2;y0=t4;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=agu(r2,sx(1),m2);a=((i64)y0*x0<<9);fv=0;fz=fe=a;y0=t2;}
{u32 t1=r6;int t2=X[atx(t1)];u32 t3=r1;int t4=Y[aty(t3)];r6=(r6+1)&0xffffff;r1=agu(r1,sx(1),m1);b=((i64)y0*x0<<9);fv=0;fz=fe=b;x0=t2;y0=t4;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=agu(r2,sx(1),m2);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;y0=t2;}
{u32 t1=r6;int t2=X[atx(t1)];u32 t3=r1;int t4=Y[aty(t3)];r6=(r6+1)&0xffffff;r1=agu(r1,sx(1),m1);fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x0=t2;y0=t4;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=agu(r2,sx(1),m2);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;y0=t2;}
{u32 t1=r6;int t2=X[atx(t1)];u32 t3=r1;int t4=Y[aty(t3)];r6=(r6+1)&0xffffff;r1=agu(r1,sx(1),m1);fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x0=t2;y0=t4;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=agu(r2,sx(1),m2);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;y0=t2;}
{u32 t1=r6;int t2=X[atx(t1)];u32 t3=r1;int t4=Y[aty(t3)];r6=(r6+1)&0xffffff;r1=agu(r1,sx(1),m1);fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x0=t2;y0=t4;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=agu(r2,sx(1),m2);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;y0=t2;}
{u32 t1=r6;int t2=X[atx(t1)];u32 t3=r1;int t4=Y[aty(t3)];r6=(r6+1)&0xffffff;r1=agu(r1,sx(1),m1);fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x0=t2;y0=t4;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=agu(r2,sx(1),m2);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;y0=t2;}
{u32 t1=r6;int t2=X[atx(t1)];u32 t3=r1;int t4=Y[aty(t3)];r6=(r6+1)&0xffffff;r1=agu(r1,sx(1),m1);fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x0=t2;y0=t4;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=agu(r2,sx(1),m2);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;y0=t2;}
{u32 t1=r6;int t2=X[atx(t1)];u32 t3=r1;int t4=Y[aty(t3)];r6=(r6+1)&0xffffff;r1=agu(r1,sx(1),m1);fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x0=t2;y0=t4;}
{int t1=Y[aty(r2)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,0);fz=fe=a;y0=t1;}
{int t1=sx(r4);fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;b=rnd(b,0);fz=fe=b;r6=(t1)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(a);r4=modu(r4,sx(1),0x17);x0=t2;y0=t3;}
{int t1=lim(b);fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;y0=t1;}
{int t1=Y[aty(r4)];fv=__builtin_sub_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;b=rnd(b,0);fz=fe=b;a=(i64)(t1)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];r4=modu(r4,sx(1),0x17);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r2=(t2)&0xffffff;}
{int t1=X[atx(r5)];x0=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=modu(r4,sx(n4),0x17);r5=(t2)&0xffffff;}
{int t1=lim(b);u32 t2=r0;u32 t3=r4;int t4=Y[aty(t3)];r0=modu(r0,sx(n0),0x17);r4=modu(r4,sx(1),0x17);X[tox(t2)]=t1;y0=t4;}
{int t1=sx(n1);m2=(t1)&0xffffff;}
{int t1=lim(b);u32 t2=r7;int t3=y0;u32 t4=r3;r7=wrap(r7,(int)n7,0x1f);r3=wrap(r3,(int)n3,0xf);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{int t1=sx(m6);m1=(t1)&0xffffff;}
{int t1=sx(a>>32);X[tox(r6)]=t1;}
SPILL;S.call(r2,11);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r6=r6;S.r7=r7;S.n0=n0;S.n1=n1;S.n3=n3;S.n4=n4;S.n7=n7;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m6=m6;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r6=S.r6;r7=S.r7;n0=S.n0;n1=S.n1;n3=S.n3;n4=S.n4;n7=S.n7;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m6=S.m6;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a4c_3(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r6=S.r6;u32 r7=S.r7;u32 n0=S.n0;u32 n1=S.n1;u32 n3=S.n3;u32 n4=S.n4;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m6=S.m6;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{u32 t1=r0;int t2=X[atx(t1)],t3=Y[atx(t1)];r0=(r0+n0)&0xffffff;x1=t2;x0=t3;}
{u32 t1=r0;int t2=X[atx(t1)],t3=Y[atx(t1)];r0=(r0+1)&0xffffff;a=(i64)(t2)<<32;b=(i64)(t3)<<32;}
{fv=__builtin_add_overflow(a,((i64)(x1&0xffffff)*(i64)(x0&0xffffff)<<9),&a);fz=fe=a;}
{int t1=X[0xc];{u64 q=a;b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x0=t1;}
{int t1=sx(a>>32);r2=(t1)&0xffffff;}
{{i64 s=a;int n=11;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{set1(a,(int)(a>>32)&(2040));fz=sx(a>>32);fv=0;}
{int t1=sx(b>>32);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r1=(t1)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;m1=(t2)&0xffffff;}
{int t1=sx(a>>32);r6=(t1)&0xffffff;}
{int t1=sx(m2);n1=(t1)&0xffffff;}
{int t1=sx(m1);m2=(t1)&0xffffff;}
{int t1=Y[aty(r0)];x1=t1;}
{u32 t1=r6;int t2=X[atx(t1)];u32 t3=r1;int t4=Y[aty(t3)];r6=(r6+1)&0xffffff;r1=agu(r1,sx(1),m1);x0=t2;y0=t4;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=agu(r2,sx(1),m2);a=((i64)y0*x0<<9);fv=0;fz=fe=a;y0=t2;}
{u32 t1=r6;int t2=X[atx(t1)];u32 t3=r1;int t4=Y[aty(t3)];r6=(r6+1)&0xffffff;r1=agu(r1,sx(1),m1);b=((i64)y0*x0<<9);fv=0;fz=fe=b;x0=t2;y0=t4;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=agu(r2,sx(1),m2);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;y0=t2;}
{u32 t1=r6;int t2=X[atx(t1)];u32 t3=r1;int t4=Y[aty(t3)];r6=(r6+1)&0xffffff;r1=agu(r1,sx(1),m1);fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x0=t2;y0=t4;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=agu(r2,sx(1),m2);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;y0=t2;}
{u32 t1=r6;int t2=X[atx(t1)];u32 t3=r1;int t4=Y[aty(t3)];r6=(r6+1)&0xffffff;r1=agu(r1,sx(1),m1);fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x0=t2;y0=t4;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=agu(r2,sx(1),m2);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;y0=t2;}
{u32 t1=r6;int t2=X[atx(t1)];u32 t3=r1;int t4=Y[aty(t3)];r6=(r6+1)&0xffffff;r1=agu(r1,sx(1),m1);fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x0=t2;y0=t4;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=agu(r2,sx(1),m2);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;y0=t2;}
{u32 t1=r6;int t2=X[atx(t1)];u32 t3=r1;int t4=Y[aty(t3)];r6=(r6+1)&0xffffff;r1=agu(r1,sx(1),m1);fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x0=t2;y0=t4;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=agu(r2,sx(1),m2);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;y0=t2;}
{u32 t1=r6;int t2=X[atx(t1)];u32 t3=r1;int t4=Y[aty(t3)];r6=(r6+1)&0xffffff;r1=agu(r1,sx(1),m1);fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x0=t2;y0=t4;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=agu(r2,sx(1),m2);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;y0=t2;}
{u32 t1=r6;int t2=X[atx(t1)];u32 t3=r1;int t4=Y[aty(t3)];r6=(r6+1)&0xffffff;r1=agu(r1,sx(1),m1);fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x0=t2;y0=t4;}
{int t1=Y[aty(r2)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,0);fz=fe=a;y0=t1;}
{int t1=sx(r4);fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;b=rnd(b,0);fz=fe=b;r6=(t1)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(a);r4=(r4+1)&0xffffff;x0=t2;y0=t3;}
{int t1=lim(b);fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;y0=t1;}
{int t1=Y[aty(r4)];fv=__builtin_sub_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;b=rnd(b,0);fz=fe=b;a=(i64)(t1)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+1)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r2=(t2)&0xffffff;}
{int t1=X[atx(r5)];x0=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+n4)&0xffffff;r5=(t2)&0xffffff;}
{int t1=lim(b);u32 t2=r0;u32 t3=r4;int t4=Y[aty(t3)];r0=(r0+n0)&0xffffff;r4=(r4+1)&0xffffff;X[tox(t2)]=t1;y0=t4;}
{int t1=sx(n1);m2=(t1)&0xffffff;}
{int t1=lim(b);u32 t2=r7;int t3=y0;u32 t4=r3;r7=(r7+n7)&0xffffff;r3=wrap(r3,(int)n3,0xf);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{int t1=sx(m6);m1=(t1)&0xffffff;}
{int t1=sx(a>>32);X[tox(r6)]=t1;}
SPILL;S.call(r2,10);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r6=r6;S.r7=r7;S.n0=n0;S.n1=n1;S.n3=n3;S.n4=n4;S.n7=n7;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m6=m6;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r6=S.r6;r7=S.r7;n0=S.n0;n1=S.n1;n3=S.n3;n4=S.n4;n7=S.n7;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m6=S.m6;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a4c_4(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r6=S.r6;u32 r7=S.r7;u32 n0=S.n0;u32 n1=S.n1;u32 n3=S.n3;u32 n4=S.n4;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m6=S.m6;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{u32 t1=r0;int t2=X[atx(t1)],t3=Y[atx(t1)];r0=wrap(r0,(int)n0,0x1f);x1=t2;x0=t3;}
{u32 t1=r0;int t2=X[atx(t1)],t3=Y[atx(t1)];r0=wrap(r0,1,0x1f);a=(i64)(t2)<<32;b=(i64)(t3)<<32;}
{fv=__builtin_add_overflow(a,((i64)(x1&0xffffff)*(i64)(x0&0xffffff)<<9),&a);fz=fe=a;}
{int t1=X[0xc];{u64 q=a;b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x0=t1;}
{int t1=sx(a>>32);r2=(t1)&0xffffff;}
{{i64 s=a;int n=11;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{set1(a,(int)(a>>32)&(2040));fz=sx(a>>32);fv=0;}
{int t1=sx(b>>32);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r1=(t1)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];r0=wrap(r0,1,0x1f);m1=(t2)&0xffffff;}
{int t1=sx(a>>32);r6=(t1)&0xffffff;}
{int t1=sx(m2);n1=(t1)&0xffffff;}
{int t1=sx(m1);m2=(t1)&0xffffff;}
{int t1=Y[aty(r0)];x1=t1;}
{u32 t1=r6;int t2=X[atx(t1)];u32 t3=r1;int t4=Y[aty(t3)];r6=(r6+1)&0xffffff;r1=agu(r1,sx(1),m1);x0=t2;y0=t4;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=agu(r2,sx(1),m2);a=((i64)y0*x0<<9);fv=0;fz=fe=a;y0=t2;}
{u32 t1=r6;int t2=X[atx(t1)];u32 t3=r1;int t4=Y[aty(t3)];r6=(r6+1)&0xffffff;r1=agu(r1,sx(1),m1);b=((i64)y0*x0<<9);fv=0;fz=fe=b;x0=t2;y0=t4;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=agu(r2,sx(1),m2);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;y0=t2;}
{u32 t1=r6;int t2=X[atx(t1)];u32 t3=r1;int t4=Y[aty(t3)];r6=(r6+1)&0xffffff;r1=agu(r1,sx(1),m1);fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x0=t2;y0=t4;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=agu(r2,sx(1),m2);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;y0=t2;}
{u32 t1=r6;int t2=X[atx(t1)];u32 t3=r1;int t4=Y[aty(t3)];r6=(r6+1)&0xffffff;r1=agu(r1,sx(1),m1);fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x0=t2;y0=t4;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=agu(r2,sx(1),m2);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;y0=t2;}
{u32 t1=r6;int t2=X[atx(t1)];u32 t3=r1;int t4=Y[aty(t3)];r6=(r6+1)&0xffffff;r1=agu(r1,sx(1),m1);fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x0=t2;y0=t4;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=agu(r2,sx(1),m2);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;y0=t2;}
{u32 t1=r6;int t2=X[atx(t1)];u32 t3=r1;int t4=Y[aty(t3)];r6=(r6+1)&0xffffff;r1=agu(r1,sx(1),m1);fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x0=t2;y0=t4;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=agu(r2,sx(1),m2);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;y0=t2;}
{u32 t1=r6;int t2=X[atx(t1)];u32 t3=r1;int t4=Y[aty(t3)];r6=(r6+1)&0xffffff;r1=agu(r1,sx(1),m1);fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x0=t2;y0=t4;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=agu(r2,sx(1),m2);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;y0=t2;}
{u32 t1=r6;int t2=X[atx(t1)];u32 t3=r1;int t4=Y[aty(t3)];r6=(r6+1)&0xffffff;r1=agu(r1,sx(1),m1);fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x0=t2;y0=t4;}
{int t1=Y[aty(r2)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,0);fz=fe=a;y0=t1;}
{int t1=sx(r4);fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;b=rnd(b,0);fz=fe=b;r6=(t1)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(a);r4=wrap(r4,1,0x1f);x0=t2;y0=t3;}
{int t1=lim(b);fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;y0=t1;}
{int t1=Y[aty(r4)];fv=__builtin_sub_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;b=rnd(b,0);fz=fe=b;a=(i64)(t1)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];r4=wrap(r4,1,0x1f);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r2=(t2)&0xffffff;}
{int t1=X[atx(r5)];x0=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=wrap(r4,(int)n4,0x1f);r5=(t2)&0xffffff;}
{int t1=lim(b);u32 t2=r0;u32 t3=r4;int t4=Y[aty(t3)];r0=wrap(r0,(int)n0,0x1f);r4=wrap(r4,1,0x1f);X[tox(t2)]=t1;y0=t4;}
{int t1=sx(n1);m2=(t1)&0xffffff;}
{int t1=lim(b);u32 t2=r7;int t3=y0;u32 t4=r3;r7=modu(r7,sx(n7),0x2f);r3=modu(r3,sx(n3),0x17);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{int t1=sx(m6);m1=(t1)&0xffffff;}
{int t1=sx(a>>32);X[tox(r6)]=t1;}
SPILL;S.call(r2,13);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r6=r6;S.r7=r7;S.n0=n0;S.n1=n1;S.n3=n3;S.n4=n4;S.n7=n7;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m6=m6;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r6=S.r6;r7=S.r7;n0=S.n0;n1=S.n1;n3=S.n3;n4=S.n4;n7=S.n7;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m6=S.m6;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a4c_5(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r6=S.r6;u32 r7=S.r7;u32 n0=S.n0;u32 n1=S.n1;u32 n3=S.n3;u32 n4=S.n4;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m6=S.m6;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{u32 t1=r0;int t2=X[atx(t1)],t3=Y[atx(t1)];r0=(r0+n0)&0xffffff;x1=t2;x0=t3;}
{u32 t1=r0;int t2=X[atx(t1)],t3=Y[atx(t1)];r0=(r0+1)&0xffffff;a=(i64)(t2)<<32;b=(i64)(t3)<<32;}
{fv=__builtin_add_overflow(a,((i64)(x1&0xffffff)*(i64)(x0&0xffffff)<<9),&a);fz=fe=a;}
{int t1=X[0xc];{u64 q=a;b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x0=t1;}
{int t1=sx(a>>32);r2=(t1)&0xffffff;}
{{i64 s=a;int n=11;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{set1(a,(int)(a>>32)&(2040));fz=sx(a>>32);fv=0;}
{int t1=sx(b>>32);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r1=(t1)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;m1=(t2)&0xffffff;}
{int t1=sx(a>>32);r6=(t1)&0xffffff;}
{int t1=sx(m2);n1=(t1)&0xffffff;}
{int t1=sx(m1);m2=(t1)&0xffffff;}
{int t1=Y[aty(r0)];x1=t1;}
{u32 t1=r6;int t2=X[atx(t1)];u32 t3=r1;int t4=Y[aty(t3)];r6=(r6+1)&0xffffff;r1=agu(r1,sx(1),m1);x0=t2;y0=t4;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=agu(r2,sx(1),m2);a=((i64)y0*x0<<9);fv=0;fz=fe=a;y0=t2;}
{u32 t1=r6;int t2=X[atx(t1)];u32 t3=r1;int t4=Y[aty(t3)];r6=(r6+1)&0xffffff;r1=agu(r1,sx(1),m1);b=((i64)y0*x0<<9);fv=0;fz=fe=b;x0=t2;y0=t4;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=agu(r2,sx(1),m2);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;y0=t2;}
{u32 t1=r6;int t2=X[atx(t1)];u32 t3=r1;int t4=Y[aty(t3)];r6=(r6+1)&0xffffff;r1=agu(r1,sx(1),m1);fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x0=t2;y0=t4;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=agu(r2,sx(1),m2);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;y0=t2;}
{u32 t1=r6;int t2=X[atx(t1)];u32 t3=r1;int t4=Y[aty(t3)];r6=(r6+1)&0xffffff;r1=agu(r1,sx(1),m1);fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x0=t2;y0=t4;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=agu(r2,sx(1),m2);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;y0=t2;}
{u32 t1=r6;int t2=X[atx(t1)];u32 t3=r1;int t4=Y[aty(t3)];r6=(r6+1)&0xffffff;r1=agu(r1,sx(1),m1);fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x0=t2;y0=t4;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=agu(r2,sx(1),m2);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;y0=t2;}
{u32 t1=r6;int t2=X[atx(t1)];u32 t3=r1;int t4=Y[aty(t3)];r6=(r6+1)&0xffffff;r1=agu(r1,sx(1),m1);fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x0=t2;y0=t4;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=agu(r2,sx(1),m2);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;y0=t2;}
{u32 t1=r6;int t2=X[atx(t1)];u32 t3=r1;int t4=Y[aty(t3)];r6=(r6+1)&0xffffff;r1=agu(r1,sx(1),m1);fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x0=t2;y0=t4;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=agu(r2,sx(1),m2);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;y0=t2;}
{u32 t1=r6;int t2=X[atx(t1)];u32 t3=r1;int t4=Y[aty(t3)];r6=(r6+1)&0xffffff;r1=agu(r1,sx(1),m1);fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x0=t2;y0=t4;}
{int t1=Y[aty(r2)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,0);fz=fe=a;y0=t1;}
{int t1=sx(r4);fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;b=rnd(b,0);fz=fe=b;r6=(t1)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(a);r4=(r4+1)&0xffffff;x0=t2;y0=t3;}
{int t1=lim(b);fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;y0=t1;}
{int t1=Y[aty(r4)];fv=__builtin_sub_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;b=rnd(b,0);fz=fe=b;a=(i64)(t1)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+1)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r2=(t2)&0xffffff;}
{int t1=X[atx(r5)];x0=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+n4)&0xffffff;r5=(t2)&0xffffff;}
{int t1=lim(b);u32 t2=r0;u32 t3=r4;int t4=Y[aty(t3)];r0=(r0+n0)&0xffffff;r4=(r4+1)&0xffffff;X[tox(t2)]=t1;y0=t4;}
{int t1=sx(n1);m2=(t1)&0xffffff;}
{int t1=lim(b);u32 t2=r7;int t3=y0;u32 t4=r3;r7=(r7+n7)&0xffffff;r3=modu(r3,sx(n3),0x17);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{int t1=sx(m6);m1=(t1)&0xffffff;}
{int t1=sx(a>>32);X[tox(r6)]=t1;}
SPILL;S.call(r2,9);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r6=r6;S.r7=r7;S.n0=n0;S.n1=n1;S.n3=n3;S.n4=n4;S.n7=n7;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m6=m6;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r6=S.r6;r7=S.r7;n0=S.n0;n1=S.n1;n3=S.n3;n4=S.n4;n7=S.n7;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m6=S.m6;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a4c_6(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r6=S.r6;u32 r7=S.r7;u32 n0=S.n0;u32 n1=S.n1;u32 n3=S.n3;u32 n4=S.n4;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m6=S.m6;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{u32 t1=r0;int t2=X[atx(t1)],t3=Y[atx(t1)];r0=wrap(r0,(int)n0,0xf);x1=t2;x0=t3;}
{u32 t1=r0;int t2=X[atx(t1)],t3=Y[atx(t1)];r0=wrap(r0,1,0xf);a=(i64)(t2)<<32;b=(i64)(t3)<<32;}
{fv=__builtin_add_overflow(a,((i64)(x1&0xffffff)*(i64)(x0&0xffffff)<<9),&a);fz=fe=a;}
{int t1=X[0xc];{u64 q=a;b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x0=t1;}
{int t1=sx(a>>32);r2=(t1)&0xffffff;}
{{i64 s=a;int n=11;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{set1(a,(int)(a>>32)&(2040));fz=sx(a>>32);fv=0;}
{int t1=sx(b>>32);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r1=(t1)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];r0=wrap(r0,1,0xf);m1=(t2)&0xffffff;}
{int t1=sx(a>>32);r6=(t1)&0xffffff;}
{int t1=sx(m2);n1=(t1)&0xffffff;}
{int t1=sx(m1);m2=(t1)&0xffffff;}
{int t1=Y[aty(r0)];x1=t1;}
{u32 t1=r6;int t2=X[atx(t1)];u32 t3=r1;int t4=Y[aty(t3)];r6=(r6+1)&0xffffff;r1=agu(r1,sx(1),m1);x0=t2;y0=t4;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=agu(r2,sx(1),m2);a=((i64)y0*x0<<9);fv=0;fz=fe=a;y0=t2;}
{u32 t1=r6;int t2=X[atx(t1)];u32 t3=r1;int t4=Y[aty(t3)];r6=(r6+1)&0xffffff;r1=agu(r1,sx(1),m1);b=((i64)y0*x0<<9);fv=0;fz=fe=b;x0=t2;y0=t4;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=agu(r2,sx(1),m2);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;y0=t2;}
{u32 t1=r6;int t2=X[atx(t1)];u32 t3=r1;int t4=Y[aty(t3)];r6=(r6+1)&0xffffff;r1=agu(r1,sx(1),m1);fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x0=t2;y0=t4;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=agu(r2,sx(1),m2);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;y0=t2;}
{u32 t1=r6;int t2=X[atx(t1)];u32 t3=r1;int t4=Y[aty(t3)];r6=(r6+1)&0xffffff;r1=agu(r1,sx(1),m1);fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x0=t2;y0=t4;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=agu(r2,sx(1),m2);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;y0=t2;}
{u32 t1=r6;int t2=X[atx(t1)];u32 t3=r1;int t4=Y[aty(t3)];r6=(r6+1)&0xffffff;r1=agu(r1,sx(1),m1);fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x0=t2;y0=t4;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=agu(r2,sx(1),m2);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;y0=t2;}
{u32 t1=r6;int t2=X[atx(t1)];u32 t3=r1;int t4=Y[aty(t3)];r6=(r6+1)&0xffffff;r1=agu(r1,sx(1),m1);fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x0=t2;y0=t4;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=agu(r2,sx(1),m2);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;y0=t2;}
{u32 t1=r6;int t2=X[atx(t1)];u32 t3=r1;int t4=Y[aty(t3)];r6=(r6+1)&0xffffff;r1=agu(r1,sx(1),m1);fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x0=t2;y0=t4;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=agu(r2,sx(1),m2);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;y0=t2;}
{u32 t1=r6;int t2=X[atx(t1)];u32 t3=r1;int t4=Y[aty(t3)];r6=(r6+1)&0xffffff;r1=agu(r1,sx(1),m1);fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x0=t2;y0=t4;}
{int t1=Y[aty(r2)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,0);fz=fe=a;y0=t1;}
{int t1=sx(r4);fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;b=rnd(b,0);fz=fe=b;r6=(t1)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(a);r4=wrap(r4,1,0xf);x0=t2;y0=t3;}
{int t1=lim(b);fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;y0=t1;}
{int t1=Y[aty(r4)];fv=__builtin_sub_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;b=rnd(b,0);fz=fe=b;a=(i64)(t1)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];r4=wrap(r4,1,0xf);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r2=(t2)&0xffffff;}
{int t1=X[atx(r5)];x0=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=wrap(r4,(int)n4,0xf);r5=(t2)&0xffffff;}
{int t1=lim(b);u32 t2=r0;u32 t3=r4;int t4=Y[aty(t3)];r0=wrap(r0,(int)n0,0xf);r4=wrap(r4,1,0xf);X[tox(t2)]=t1;y0=t4;}
{int t1=sx(n1);m2=(t1)&0xffffff;}
{int t1=lim(b);u32 t2=r7;int t3=y0;u32 t4=r3;r7=(r7+n7)&0xffffff;r3=wrap(r3,(int)n3,0x7);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{int t1=sx(m6);m1=(t1)&0xffffff;}
{int t1=sx(a>>32);X[tox(r6)]=t1;}
SPILL;S.call(r2,12);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.x1=x1;S.r0=r0;S.r1=r1;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n3=n3;S.n7=n7;S.m0=m0;S.m1=m1;S.m3=m3;S.m4=m4;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;x1=S.x1;r0=S.r0;r1=S.r1;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n3=S.n3;n7=S.n7;m0=S.m0;m1=S.m1;m3=S.m3;m4=S.m4;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a77(State& S){
i64 a=S.a;int x0=S.x0;int x1=S.x1;u32 r0=S.r0;u32 r1=S.r1;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n3=S.n3;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m3=S.m3;u32 m4=S.m4;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{x1=10828;}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=(r-0x7)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;x0=t2;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;a=0;fz=fe=0;fv=0;r1=(t2)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+n0)&0xffffff;r5=(t2)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+n0)&0xffffff;x0=t2;}
{int t1=lim(a);u32 t2=r7;int t3=lim(a);u32 t4=r3;r7=(r7+n7)&0xffffff;r3=(r3+n3)&0xffffff;X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{int t1=sx(r0);r4=(t1)&0xffffff;}
SPILL;S.call(r1,0);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.x1=x1;S.r0=r0;S.r1=r1;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n3=n3;S.n7=n7;S.m0=m0;S.m1=m1;S.m3=m3;S.m4=m4;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;x1=S.x1;r0=S.r0;r1=S.r1;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n3=S.n3;n7=S.n7;m0=S.m0;m1=S.m1;m3=S.m3;m4=S.m4;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a77_1(State& S){
i64 a=S.a;int x0=S.x0;int x1=S.x1;u32 r0=S.r0;u32 r1=S.r1;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n3=S.n3;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m3=S.m3;u32 m4=S.m4;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{x1=10828;}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=(r-0x7)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;x0=t2;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;a=0;fz=fe=0;fv=0;r1=(t2)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+n0)&0xffffff;r5=(t2)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+n0)&0xffffff;x0=t2;}
{int t1=lim(a);u32 t2=r7;int t3=lim(a);u32 t4=r3;r7=(r7+n7)&0xffffff;r3=(r3+n3)&0xffffff;X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{int t1=sx(r0);r4=(t1)&0xffffff;}
SPILL;S.call(r1,1);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.x1=x1;S.r0=r0;S.r1=r1;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n3=n3;S.n7=n7;S.m0=m0;S.m1=m1;S.m3=m3;S.m4=m4;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;x1=S.x1;r0=S.r0;r1=S.r1;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n3=S.n3;n7=S.n7;m0=S.m0;m1=S.m1;m3=S.m3;m4=S.m4;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a77_2(State& S){
i64 a=S.a;int x0=S.x0;int x1=S.x1;u32 r0=S.r0;u32 r1=S.r1;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n3=S.n3;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m3=S.m3;u32 m4=S.m4;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{x1=10828;}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=modu(r,-sx(0x7),0x17);}X[tox(t2)]=t1;}
{u32 t1=r0;int t2=X[atx(t1)];r0=modu(r0,sx(1),0x17);x0=t2;}
{u32 t1=r0;int t2=X[atx(t1)];r0=modu(r0,sx(1),0x17);a=0;fz=fe=0;fv=0;r1=(t2)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];r0=modu(r0,sx(n0),0x17);r5=(t2)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];r0=modu(r0,sx(n0),0x17);x0=t2;}
{int t1=lim(a);u32 t2=r7;int t3=lim(a);u32 t4=r3;r7=wrap(r7,(int)n7,0x1f);r3=wrap(r3,(int)n3,0xf);X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{int t1=sx(r0);r4=(t1)&0xffffff;}
SPILL;S.call(r1,2);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.x1=x1;S.r0=r0;S.r1=r1;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n3=n3;S.n7=n7;S.m0=m0;S.m1=m1;S.m3=m3;S.m4=m4;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;x1=S.x1;r0=S.r0;r1=S.r1;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n3=S.n3;n7=S.n7;m0=S.m0;m1=S.m1;m3=S.m3;m4=S.m4;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a77_3(State& S){
i64 a=S.a;int x0=S.x0;int x1=S.x1;u32 r0=S.r0;u32 r1=S.r1;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n3=S.n3;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m3=S.m3;u32 m4=S.m4;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{x1=10828;}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=(r-0x7)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;x0=t2;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;a=0;fz=fe=0;fv=0;r1=(t2)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+n0)&0xffffff;r5=(t2)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+n0)&0xffffff;x0=t2;}
{int t1=lim(a);u32 t2=r7;int t3=lim(a);u32 t4=r3;r7=(r7+n7)&0xffffff;r3=wrap(r3,(int)n3,0xf);X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{int t1=sx(r0);r4=(t1)&0xffffff;}
SPILL;S.call(r1,3);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.x1=x1;S.r0=r0;S.r1=r1;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n3=n3;S.n7=n7;S.m0=m0;S.m1=m1;S.m3=m3;S.m4=m4;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;x1=S.x1;r0=S.r0;r1=S.r1;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n3=S.n3;n7=S.n7;m0=S.m0;m1=S.m1;m3=S.m3;m4=S.m4;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a77_4(State& S){
i64 a=S.a;int x0=S.x0;int x1=S.x1;u32 r0=S.r0;u32 r1=S.r1;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n3=S.n3;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m3=S.m3;u32 m4=S.m4;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{x1=10828;}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=wrap(r,-0x7,0x1f);}X[tox(t2)]=t1;}
{u32 t1=r0;int t2=X[atx(t1)];r0=wrap(r0,1,0x1f);x0=t2;}
{u32 t1=r0;int t2=X[atx(t1)];r0=wrap(r0,1,0x1f);a=0;fz=fe=0;fv=0;r1=(t2)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];r0=wrap(r0,(int)n0,0x1f);r5=(t2)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];r0=wrap(r0,(int)n0,0x1f);x0=t2;}
{int t1=lim(a);u32 t2=r7;int t3=lim(a);u32 t4=r3;r7=modu(r7,sx(n7),0x2f);r3=modu(r3,sx(n3),0x17);X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{int t1=sx(r0);r4=(t1)&0xffffff;}
SPILL;S.call(r1,4);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.x1=x1;S.r0=r0;S.r1=r1;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n3=n3;S.n7=n7;S.m0=m0;S.m1=m1;S.m3=m3;S.m4=m4;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;x1=S.x1;r0=S.r0;r1=S.r1;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n3=S.n3;n7=S.n7;m0=S.m0;m1=S.m1;m3=S.m3;m4=S.m4;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a77_5(State& S){
i64 a=S.a;int x0=S.x0;int x1=S.x1;u32 r0=S.r0;u32 r1=S.r1;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n3=S.n3;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m3=S.m3;u32 m4=S.m4;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{x1=10828;}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=(r-0x7)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;x0=t2;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;a=0;fz=fe=0;fv=0;r1=(t2)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+n0)&0xffffff;r5=(t2)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+n0)&0xffffff;x0=t2;}
{int t1=lim(a);u32 t2=r7;int t3=lim(a);u32 t4=r3;r7=(r7+n7)&0xffffff;r3=modu(r3,sx(n3),0x17);X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{int t1=sx(r0);r4=(t1)&0xffffff;}
SPILL;S.call(r1,5);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.x1=x1;S.r0=r0;S.r1=r1;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n3=n3;S.n7=n7;S.m0=m0;S.m1=m1;S.m3=m3;S.m4=m4;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;x1=S.x1;r0=S.r0;r1=S.r1;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n3=S.n3;n7=S.n7;m0=S.m0;m1=S.m1;m3=S.m3;m4=S.m4;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a77_6(State& S){
i64 a=S.a;int x0=S.x0;int x1=S.x1;u32 r0=S.r0;u32 r1=S.r1;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n3=S.n3;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m3=S.m3;u32 m4=S.m4;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{x1=10828;}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=wrap(r,-0x7,0xf);}X[tox(t2)]=t1;}
{u32 t1=r0;int t2=X[atx(t1)];r0=wrap(r0,1,0xf);x0=t2;}
{u32 t1=r0;int t2=X[atx(t1)];r0=wrap(r0,1,0xf);a=0;fz=fe=0;fv=0;r1=(t2)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];r0=wrap(r0,(int)n0,0xf);r5=(t2)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];r0=wrap(r0,(int)n0,0xf);x0=t2;}
{int t1=lim(a);u32 t2=r7;int t3=lim(a);u32 t4=r3;r7=(r7+n7)&0xffffff;r3=wrap(r3,(int)n3,0x7);X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{int t1=sx(r0);r4=(t1)&0xffffff;}
SPILL;S.call(r1,6);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.x1=x1;S.r0=r0;S.r1=r1;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n3=n3;S.n7=n7;S.m0=m0;S.m1=m1;S.m3=m3;S.m4=m4;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;x1=S.x1;r0=S.r0;r1=S.r1;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n3=S.n3;n7=S.n7;m0=S.m0;m1=S.m1;m3=S.m3;m4=S.m4;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a77_9(State& S){
i64 a=S.a;int x0=S.x0;int x1=S.x1;u32 r0=S.r0;u32 r1=S.r1;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n3=S.n3;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m3=S.m3;u32 m4=S.m4;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{x1=10828;}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=(r-0x7)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;x0=t2;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;a=0;fz=fe=0;fv=0;r1=(t2)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+n0)&0xffffff;r5=(t2)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+n0)&0xffffff;x0=t2;}
{int t1=lim(a);u32 t2=r7;int t3=lim(a);u32 t4=r3;r7=(r7+n7)&0xffffff;r3=modu(r3,sx(n3),0x17);X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{int t1=sx(r0);r4=(t1)&0xffffff;}
SPILL;S.call(r1,9);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.x1=x1;S.r0=r0;S.r1=r1;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n3=n3;S.n7=n7;S.m0=m0;S.m1=m1;S.m3=m3;S.m4=m4;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;x1=S.x1;r0=S.r0;r1=S.r1;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n3=S.n3;n7=S.n7;m0=S.m0;m1=S.m1;m3=S.m3;m4=S.m4;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a77_10(State& S){
i64 a=S.a;int x0=S.x0;int x1=S.x1;u32 r0=S.r0;u32 r1=S.r1;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n3=S.n3;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m3=S.m3;u32 m4=S.m4;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{x1=10828;}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=(r-0x7)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;x0=t2;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;a=0;fz=fe=0;fv=0;r1=(t2)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+n0)&0xffffff;r5=(t2)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+n0)&0xffffff;x0=t2;}
{int t1=lim(a);u32 t2=r7;int t3=lim(a);u32 t4=r3;r7=(r7+n7)&0xffffff;r3=wrap(r3,(int)n3,0xf);X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{int t1=sx(r0);r4=(t1)&0xffffff;}
SPILL;S.call(r1,10);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.x1=x1;S.r0=r0;S.r1=r1;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n3=n3;S.n7=n7;S.m0=m0;S.m1=m1;S.m3=m3;S.m4=m4;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;x1=S.x1;r0=S.r0;r1=S.r1;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n3=S.n3;n7=S.n7;m0=S.m0;m1=S.m1;m3=S.m3;m4=S.m4;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a77_11(State& S){
i64 a=S.a;int x0=S.x0;int x1=S.x1;u32 r0=S.r0;u32 r1=S.r1;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n3=S.n3;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m3=S.m3;u32 m4=S.m4;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{x1=10828;}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=modu(r,-sx(0x7),0x17);}X[tox(t2)]=t1;}
{u32 t1=r0;int t2=X[atx(t1)];r0=modu(r0,sx(1),0x17);x0=t2;}
{u32 t1=r0;int t2=X[atx(t1)];r0=modu(r0,sx(1),0x17);a=0;fz=fe=0;fv=0;r1=(t2)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];r0=modu(r0,sx(n0),0x17);r5=(t2)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];r0=modu(r0,sx(n0),0x17);x0=t2;}
{int t1=lim(a);u32 t2=r7;int t3=lim(a);u32 t4=r3;r7=wrap(r7,(int)n7,0x1f);r3=wrap(r3,(int)n3,0xf);X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{int t1=sx(r0);r4=(t1)&0xffffff;}
SPILL;S.call(r1,11);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.x1=x1;S.r0=r0;S.r1=r1;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n3=n3;S.n7=n7;S.m0=m0;S.m1=m1;S.m3=m3;S.m4=m4;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;x1=S.x1;r0=S.r0;r1=S.r1;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n3=S.n3;n7=S.n7;m0=S.m0;m1=S.m1;m3=S.m3;m4=S.m4;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a77_12(State& S){
i64 a=S.a;int x0=S.x0;int x1=S.x1;u32 r0=S.r0;u32 r1=S.r1;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n3=S.n3;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m3=S.m3;u32 m4=S.m4;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{x1=10828;}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=wrap(r,-0x7,0xf);}X[tox(t2)]=t1;}
{u32 t1=r0;int t2=X[atx(t1)];r0=wrap(r0,1,0xf);x0=t2;}
{u32 t1=r0;int t2=X[atx(t1)];r0=wrap(r0,1,0xf);a=0;fz=fe=0;fv=0;r1=(t2)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];r0=wrap(r0,(int)n0,0xf);r5=(t2)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];r0=wrap(r0,(int)n0,0xf);x0=t2;}
{int t1=lim(a);u32 t2=r7;int t3=lim(a);u32 t4=r3;r7=(r7+n7)&0xffffff;r3=wrap(r3,(int)n3,0x7);X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{int t1=sx(r0);r4=(t1)&0xffffff;}
SPILL;S.call(r1,12);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.x1=x1;S.r0=r0;S.r1=r1;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n3=n3;S.n7=n7;S.m0=m0;S.m1=m1;S.m3=m3;S.m4=m4;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;x1=S.x1;r0=S.r0;r1=S.r1;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n3=S.n3;n7=S.n7;m0=S.m0;m1=S.m1;m3=S.m3;m4=S.m4;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a77_13(State& S){
i64 a=S.a;int x0=S.x0;int x1=S.x1;u32 r0=S.r0;u32 r1=S.r1;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n3=S.n3;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m3=S.m3;u32 m4=S.m4;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{x1=10828;}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=wrap(r,-0x7,0x1f);}X[tox(t2)]=t1;}
{u32 t1=r0;int t2=X[atx(t1)];r0=wrap(r0,1,0x1f);x0=t2;}
{u32 t1=r0;int t2=X[atx(t1)];r0=wrap(r0,1,0x1f);a=0;fz=fe=0;fv=0;r1=(t2)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];r0=wrap(r0,(int)n0,0x1f);r5=(t2)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];r0=wrap(r0,(int)n0,0x1f);x0=t2;}
{int t1=lim(a);u32 t2=r7;int t3=lim(a);u32 t4=r3;r7=modu(r7,sx(n7),0x2f);r3=modu(r3,sx(n3),0x17);X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{int t1=sx(r0);r4=(t1)&0xffffff;}
SPILL;S.call(r1,13);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.r0=r0;S.r1=r1;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n3=n3;S.n7=n7;S.m0=m0;S.m1=m1;S.m3=m3;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;r0=S.r0;r1=S.r1;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n3=S.n3;n7=S.n7;m0=S.m0;m1=S.m1;m3=S.m3;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a7a(State& S){
i64 a=S.a;int x0=S.x0;u32 r0=S.r0;u32 r1=S.r1;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n3=S.n3;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m3=S.m3;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;x0=t2;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;a=0;fz=fe=0;fv=0;r1=(t2)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+n0)&0xffffff;r5=(t2)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+n0)&0xffffff;x0=t2;}
{int t1=lim(a);u32 t2=r7;int t3=lim(a);u32 t4=r3;r7=(r7+n7)&0xffffff;r3=(r3+n3)&0xffffff;X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{int t1=sx(r0);r4=(t1)&0xffffff;}
SPILL;S.call(r1,0);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.r0=r0;S.r1=r1;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n3=n3;S.n7=n7;S.m0=m0;S.m1=m1;S.m3=m3;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;r0=S.r0;r1=S.r1;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n3=S.n3;n7=S.n7;m0=S.m0;m1=S.m1;m3=S.m3;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a7a_1(State& S){
i64 a=S.a;int x0=S.x0;u32 r0=S.r0;u32 r1=S.r1;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n3=S.n3;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m3=S.m3;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;x0=t2;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;a=0;fz=fe=0;fv=0;r1=(t2)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+n0)&0xffffff;r5=(t2)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+n0)&0xffffff;x0=t2;}
{int t1=lim(a);u32 t2=r7;int t3=lim(a);u32 t4=r3;r7=(r7+n7)&0xffffff;r3=(r3+n3)&0xffffff;X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{int t1=sx(r0);r4=(t1)&0xffffff;}
SPILL;S.call(r1,1);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.r0=r0;S.r1=r1;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n3=n3;S.n7=n7;S.m0=m0;S.m1=m1;S.m3=m3;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;r0=S.r0;r1=S.r1;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n3=S.n3;n7=S.n7;m0=S.m0;m1=S.m1;m3=S.m3;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a7a_2(State& S){
i64 a=S.a;int x0=S.x0;u32 r0=S.r0;u32 r1=S.r1;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n3=S.n3;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m3=S.m3;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{u32 t1=r0;int t2=X[atx(t1)];r0=modu(r0,sx(1),0x17);x0=t2;}
{u32 t1=r0;int t2=X[atx(t1)];r0=modu(r0,sx(1),0x17);a=0;fz=fe=0;fv=0;r1=(t2)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];r0=modu(r0,sx(n0),0x17);r5=(t2)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];r0=modu(r0,sx(n0),0x17);x0=t2;}
{int t1=lim(a);u32 t2=r7;int t3=lim(a);u32 t4=r3;r7=wrap(r7,(int)n7,0x1f);r3=wrap(r3,(int)n3,0xf);X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{int t1=sx(r0);r4=(t1)&0xffffff;}
SPILL;S.call(r1,2);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.r0=r0;S.r1=r1;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n3=n3;S.n7=n7;S.m0=m0;S.m1=m1;S.m3=m3;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;r0=S.r0;r1=S.r1;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n3=S.n3;n7=S.n7;m0=S.m0;m1=S.m1;m3=S.m3;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a7a_3(State& S){
i64 a=S.a;int x0=S.x0;u32 r0=S.r0;u32 r1=S.r1;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n3=S.n3;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m3=S.m3;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;x0=t2;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;a=0;fz=fe=0;fv=0;r1=(t2)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+n0)&0xffffff;r5=(t2)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+n0)&0xffffff;x0=t2;}
{int t1=lim(a);u32 t2=r7;int t3=lim(a);u32 t4=r3;r7=(r7+n7)&0xffffff;r3=wrap(r3,(int)n3,0xf);X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{int t1=sx(r0);r4=(t1)&0xffffff;}
SPILL;S.call(r1,3);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.r0=r0;S.r1=r1;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n3=n3;S.n7=n7;S.m0=m0;S.m1=m1;S.m3=m3;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;r0=S.r0;r1=S.r1;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n3=S.n3;n7=S.n7;m0=S.m0;m1=S.m1;m3=S.m3;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a7a_4(State& S){
i64 a=S.a;int x0=S.x0;u32 r0=S.r0;u32 r1=S.r1;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n3=S.n3;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m3=S.m3;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{u32 t1=r0;int t2=X[atx(t1)];r0=wrap(r0,1,0x1f);x0=t2;}
{u32 t1=r0;int t2=X[atx(t1)];r0=wrap(r0,1,0x1f);a=0;fz=fe=0;fv=0;r1=(t2)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];r0=wrap(r0,(int)n0,0x1f);r5=(t2)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];r0=wrap(r0,(int)n0,0x1f);x0=t2;}
{int t1=lim(a);u32 t2=r7;int t3=lim(a);u32 t4=r3;r7=modu(r7,sx(n7),0x2f);r3=modu(r3,sx(n3),0x17);X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{int t1=sx(r0);r4=(t1)&0xffffff;}
SPILL;S.call(r1,4);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.r0=r0;S.r1=r1;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n3=n3;S.n7=n7;S.m0=m0;S.m1=m1;S.m3=m3;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;r0=S.r0;r1=S.r1;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n3=S.n3;n7=S.n7;m0=S.m0;m1=S.m1;m3=S.m3;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a7a_5(State& S){
i64 a=S.a;int x0=S.x0;u32 r0=S.r0;u32 r1=S.r1;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n3=S.n3;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m3=S.m3;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;x0=t2;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;a=0;fz=fe=0;fv=0;r1=(t2)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+n0)&0xffffff;r5=(t2)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+n0)&0xffffff;x0=t2;}
{int t1=lim(a);u32 t2=r7;int t3=lim(a);u32 t4=r3;r7=(r7+n7)&0xffffff;r3=modu(r3,sx(n3),0x17);X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{int t1=sx(r0);r4=(t1)&0xffffff;}
SPILL;S.call(r1,5);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.r0=r0;S.r1=r1;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n3=n3;S.n7=n7;S.m0=m0;S.m1=m1;S.m3=m3;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;r0=S.r0;r1=S.r1;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n3=S.n3;n7=S.n7;m0=S.m0;m1=S.m1;m3=S.m3;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a7a_6(State& S){
i64 a=S.a;int x0=S.x0;u32 r0=S.r0;u32 r1=S.r1;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n3=S.n3;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m3=S.m3;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{u32 t1=r0;int t2=X[atx(t1)];r0=wrap(r0,1,0xf);x0=t2;}
{u32 t1=r0;int t2=X[atx(t1)];r0=wrap(r0,1,0xf);a=0;fz=fe=0;fv=0;r1=(t2)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];r0=wrap(r0,(int)n0,0xf);r5=(t2)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];r0=wrap(r0,(int)n0,0xf);x0=t2;}
{int t1=lim(a);u32 t2=r7;int t3=lim(a);u32 t4=r3;r7=(r7+n7)&0xffffff;r3=wrap(r3,(int)n3,0x7);X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{int t1=sx(r0);r4=(t1)&0xffffff;}
SPILL;S.call(r1,6);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.r0=r0;S.r1=r1;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n3=n3;S.n7=n7;S.m0=m0;S.m1=m1;S.m3=m3;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;r0=S.r0;r1=S.r1;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n3=S.n3;n7=S.n7;m0=S.m0;m1=S.m1;m3=S.m3;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a7a_9(State& S){
i64 a=S.a;int x0=S.x0;u32 r0=S.r0;u32 r1=S.r1;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n3=S.n3;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m3=S.m3;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;x0=t2;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;a=0;fz=fe=0;fv=0;r1=(t2)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+n0)&0xffffff;r5=(t2)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+n0)&0xffffff;x0=t2;}
{int t1=lim(a);u32 t2=r7;int t3=lim(a);u32 t4=r3;r7=(r7+n7)&0xffffff;r3=modu(r3,sx(n3),0x17);X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{int t1=sx(r0);r4=(t1)&0xffffff;}
SPILL;S.call(r1,9);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.r0=r0;S.r1=r1;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n3=n3;S.n7=n7;S.m0=m0;S.m1=m1;S.m3=m3;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;r0=S.r0;r1=S.r1;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n3=S.n3;n7=S.n7;m0=S.m0;m1=S.m1;m3=S.m3;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a7a_10(State& S){
i64 a=S.a;int x0=S.x0;u32 r0=S.r0;u32 r1=S.r1;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n3=S.n3;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m3=S.m3;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;x0=t2;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;a=0;fz=fe=0;fv=0;r1=(t2)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+n0)&0xffffff;r5=(t2)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+n0)&0xffffff;x0=t2;}
{int t1=lim(a);u32 t2=r7;int t3=lim(a);u32 t4=r3;r7=(r7+n7)&0xffffff;r3=wrap(r3,(int)n3,0xf);X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{int t1=sx(r0);r4=(t1)&0xffffff;}
SPILL;S.call(r1,10);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.r0=r0;S.r1=r1;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n3=n3;S.n7=n7;S.m0=m0;S.m1=m1;S.m3=m3;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;r0=S.r0;r1=S.r1;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n3=S.n3;n7=S.n7;m0=S.m0;m1=S.m1;m3=S.m3;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a7a_11(State& S){
i64 a=S.a;int x0=S.x0;u32 r0=S.r0;u32 r1=S.r1;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n3=S.n3;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m3=S.m3;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{u32 t1=r0;int t2=X[atx(t1)];r0=modu(r0,sx(1),0x17);x0=t2;}
{u32 t1=r0;int t2=X[atx(t1)];r0=modu(r0,sx(1),0x17);a=0;fz=fe=0;fv=0;r1=(t2)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];r0=modu(r0,sx(n0),0x17);r5=(t2)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];r0=modu(r0,sx(n0),0x17);x0=t2;}
{int t1=lim(a);u32 t2=r7;int t3=lim(a);u32 t4=r3;r7=wrap(r7,(int)n7,0x1f);r3=wrap(r3,(int)n3,0xf);X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{int t1=sx(r0);r4=(t1)&0xffffff;}
SPILL;S.call(r1,11);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.r0=r0;S.r1=r1;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n3=n3;S.n7=n7;S.m0=m0;S.m1=m1;S.m3=m3;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;r0=S.r0;r1=S.r1;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n3=S.n3;n7=S.n7;m0=S.m0;m1=S.m1;m3=S.m3;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a7a_12(State& S){
i64 a=S.a;int x0=S.x0;u32 r0=S.r0;u32 r1=S.r1;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n3=S.n3;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m3=S.m3;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{u32 t1=r0;int t2=X[atx(t1)];r0=wrap(r0,1,0xf);x0=t2;}
{u32 t1=r0;int t2=X[atx(t1)];r0=wrap(r0,1,0xf);a=0;fz=fe=0;fv=0;r1=(t2)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];r0=wrap(r0,(int)n0,0xf);r5=(t2)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];r0=wrap(r0,(int)n0,0xf);x0=t2;}
{int t1=lim(a);u32 t2=r7;int t3=lim(a);u32 t4=r3;r7=(r7+n7)&0xffffff;r3=wrap(r3,(int)n3,0x7);X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{int t1=sx(r0);r4=(t1)&0xffffff;}
SPILL;S.call(r1,12);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.r0=r0;S.r1=r1;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n3=n3;S.n7=n7;S.m0=m0;S.m1=m1;S.m3=m3;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;r0=S.r0;r1=S.r1;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n3=S.n3;n7=S.n7;m0=S.m0;m1=S.m1;m3=S.m3;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a7a_13(State& S){
i64 a=S.a;int x0=S.x0;u32 r0=S.r0;u32 r1=S.r1;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n3=S.n3;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m3=S.m3;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{u32 t1=r0;int t2=X[atx(t1)];r0=wrap(r0,1,0x1f);x0=t2;}
{u32 t1=r0;int t2=X[atx(t1)];r0=wrap(r0,1,0x1f);a=0;fz=fe=0;fv=0;r1=(t2)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];r0=wrap(r0,(int)n0,0x1f);r5=(t2)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];r0=wrap(r0,(int)n0,0x1f);x0=t2;}
{int t1=lim(a);u32 t2=r7;int t3=lim(a);u32 t4=r3;r7=modu(r7,sx(n7),0x2f);r3=modu(r3,sx(n3),0x17);X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{int t1=sx(r0);r4=(t1)&0xffffff;}
SPILL;S.call(r1,13);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n1=n1;S.n4=n4;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n1=S.n1;n4=S.n4;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a81(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n1=S.n1;u32 n4=S.n4;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
goto L2a81;
L1853:;SPILL;S.flash(0x210,0);return;
L2a81:;{y0=10815;}
goto L2a86;
L2a86:;{n4=(6)&0xffffff;}
{set1(a,64);}
{{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x0=10871;}
{{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=10933;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r-0x7)&0xffffff;}X[tox(t2)]=t1;}
{int t1=y0;u32 t2=r4;{u32&r=t2;r=(r-0x6)&0xffffff;}X[tox(t2)]=t1;}
{int t1=x1;u32 t2=r3;{u32&r=t2;r=(r-0x2)&0xffffff;}X[tox(t2)]=t1;}
{int t1=sx(a>>32);u32 t2=r4;{u32&r=t2;r=(r+0x3)&0xffffff;}Y[toy(t2)]=t1;}
{int t1=Y[0x3a];b=(i64)(t1)<<32;}
{int t1=Y[0x3b];x0=t1;}
{int v=sx(r7);fc=v>>3&1;}
if(fc){b=((i64)x0<<32);}
{{i64 s=b;int n=16;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{u32 t1=r4;{u32&r=t1;r=(r+n4)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;a=(i64)(4608)<<32;}
{if(a>=b){b=a;fc=0;}else fc=1;x0=12224;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz!=0&&(fz<0)==fv)){b=((i64)x0<<32);}
{int t1=sx(b>>32);u32 t2=r4;{u32&r=t2;r=(r+n4)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r5;{u32&r=t1;r=(r+0x10)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{u32 t1=r5;{u32&r=t1;r=(r+0x11)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=lim(b);a=((i64)x0<<32);x1=t1;}
{set1(b,(int)(b>>32)|(x0));fz=sx(b>>32);fv=0;y0=512;}
{set1(b,(int)(b>>32)^(x0));fz=sx(b>>32);fv=0;}
{bool c=(sx(b>>32)>>9&1)==0;if(c)goto L2aa9;}
{{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{{u64 q=((i64)y0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
goto L2aac;
L2aa9:;{b=a;}
{{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{int t1=sx(b>>32);u32 t2=r5;{u32&r=t2;r=(r+0x11)&0xffffff;}X[tox(t2)]=t1;}
L2aac:;{b=((i64)x1<<32);x0=0;}
{int t1=sx(a>>32);{u64 q=((i64)y0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;r2=(t1)&0xffffff;}
{int t1=sx(a>>32);u32 t2=r4;{u32&r=t2;r=(r+0x4)&0xffffff;}Y[toy(t2)]=t1;}
{int t1=sx(b>>32);u32 t2=r5;{u32&r=t2;r=(r+0x10)&0xffffff;}X[tox(t2)]=t1;}
{int t1=y0;u32 t2=r2;{u32&r=t2;r=(r+0xfe)&0xffffff;}Y[toy(t2)]=t1;}
{int t1=y0;u32 t2=r2;{u32&r=t2;r=(r+0x1fe)&0xffffff;}Y[toy(t2)]=t1;}
{int t1=x0;X[tox(r4)]=t1;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;a=(i64)(t2)<<32;}
{{i64 s=a;int n=16;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)2807<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;b=(i64)(t2)<<32;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r1=(t1)&0xffffff;}
{{i64 s=b;int n=16;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{u64 q=((i64)5236<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+1)&0xffffff;{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;x1=t2;}
{int t1=sx(b>>32);b=0;fz=fe=0;fv=0;r2=(t1)&0xffffff;}
{int t1=sx(a>>8);a=((i64)x1<<32);x0=t1;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r1;int t4=Y[aty(t3)];r4=(r4+1)&0xffffff;r1=(r1+n1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;b=(i64)(t2)<<32;y1=t4;}
{int t1=Y[aty(r2)];fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;y1=t1;}
{int t1=y1;u32 t2=r4;{u32&r=t2;r=(r+0x6)&0xffffff;}Y[toy(t2)]=t1;}
{int t1=lim(a);int t2=lim(a);u32 t3=r4;r4=(r4-1)&0xffffff;x0=t1;Y[toy(t3)]=t2;}
{y1=163840;}
{{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;n4=(7)&0xffffff;}
if((fz!=0&&(fz<0)==fv))goto L2ae1;
{u32 t1=r4;{u32&r=t1;r=(r+n4)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{{i64 s=b;int n=3;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{{u64 q=b;fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz!=0&&(fz<0)==fv))goto L2ae1;
{{u64 q=((i64)y1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;y1=65536;}
{{i64 s=a;int n=6;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{a=0;fz=fe=0;fv=0;x1=11057;}
{int t1=lim(b);x0=t1;}
{b=((i64)x0*x0<<9);fv=0;fz=fe=b;set1(a,64);}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=(r-0x7)&0xffffff;}X[tox(t2)]=t1;}
{int t1=sx(a>>32);u32 t2=r4;r4=(r4+n4)&0xffffff;a=((i64)y0<<32);Y[toy(t2)]=t1;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);r4=(r4-1)&0xffffff;b=((i64)y1<<32);x1=t2;y1=t3;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x0=t2;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;a=(i64)(t2)<<32;}
{r4=(r4-1)&0xffffff;}
{{i64 s=a;int n=18;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)32<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{int t1=lim(b);{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;X[tox(r4)]=t1;}
if((fz<0)==fv){a=((i64)x0<<32);}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4-1)&0xffffff;{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;y0=t2;}
{b=0;fz=fe=0;fv=0;n4=(2)&0xffffff;}
goto L2afa;
L2ae1:;{b=0;fz=fe=0;fv=0;y1=-3407872;}
{int t1=Y[aty(r7)];fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;y0=t1;}
{a=(i64)clb(a)<<32;fz=a;fv=0;}
{fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a;set1(b,6);}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{{u64 q=b;fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;n4=(6)&0xffffff;}
if((fz<0)==fv){a=b;}
{set1(b,1);}
{int t1=sx(a>>32);a=b;x0=t1;}
{{u32 s=(a>>32)&0xffffff;int n=(x0&63);fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;}
{set1(b,128);}
{int t1=sx(a>>32);u32 t2=r4;r4=(r4+n4)&0xffffff;{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;Y[toy(t2)]=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4-1)&0xffffff;{u64 q=a;fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=t2;}
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{r4=(r4-1)&0xffffff;{u32 s=(b>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{int t1=sx(a>>32);a=((i64)y0<<32);X[tox(r4)]=t1;}
{{i64 s=a;int n=18;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)32<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;y0=10828;}
if((fz<0)==fv){a=((i64)x0<<32);}
{int t1=y0;u32 t2=r4;{u32&r=t2;r=(r-0xb)&0xffffff;}X[tox(t2)]=t1;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4-1)&0xffffff;{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;y0=t2;}
{n4=(2)&0xffffff;}
L2afa:;{int t1=y0;{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r0=(t1)&0xffffff;}
{int t1=sx(a>>8);a=0;fz=fe=0;fv=0;x0=t1;}
{int t1=sx(b>>32);u32 t2=r4;r4=(r4+n4)&0xffffff;set1(a,~(int)(a>>32));fz=sx(a>>32);fv=0;X[tox(t2)]=t1;}
{bool c=(X[0x6]>>9&1);if(c)goto L2b22;}
{u32 t1=r0;{u32&r=t1;r=(r+0xfe)&0xffffff;}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{int t1=x0;u32 t2=r4;r4=(r4+1)&0xffffff;{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;Y[toy(t2)]=t1;}
if(fz==0)goto L2b15;
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;n0=(256)&0xffffff;}
if(fz==0)goto L2b23;
{u32 t1=r0;{u32&r=t1;r=(r+0x1fe)&0xffffff;}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;b=(i64)(0)<<32;}
if(fz==0)goto L2b2b;
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0){i64 z=fz,e=fe;int v=fv,c=fc;set1(b,~(int)(b>>32));fz=sx(b>>32);fv=0; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4-1)&0xffffff;a=(i64)(t2)<<32;}
L2b0f:;{{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;y0=16640;}
{int t1=lim(b);Y[toy(r4)]=t1;}
{int t1=sx(a>>32);y1=t1;}
goto L1853;
L2b15:;{u32 t1=r0;{u32&r=t1;r=(r+0x1fe)&0xffffff;}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;n0=(256)&0xffffff;}
if(fz==0)goto L2b22;
{a=((i64)x1<<32);}
{{u64 q=((i64)63<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0)goto L2b22;
{r0=(r0+n0)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4-1)&0xffffff;b=0;fz=fe=0;fv=0;a=(i64)(t2)<<32;}
{{u64 q=((i64)1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
goto L2b0f;
L2b22:;SPILL;return;
L2b23:;{u32 t1=r0;{u32&r=t1;r=(r+0x1fe)&0xffffff;}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;a=(i64)(4194304)<<32;}
if(fz!=0)goto L2b2e;
{r4=(r4-1)&0xffffff;{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{int t1=lim(a);Y[toy(r4)]=t1;}
SPILL;return;
L2b2b:;{u32 t1=r4;int t2=X[atx(t1)];r4=(r4-1)&0xffffff;set1(b,~(int)(b>>32));fz=sx(b>>32);fv=0;a=(i64)(t2)<<32;}
{{u64 q=((i64)1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
goto L2b0f;
L2b2e:;{r0=(r0+n0)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4-1)&0xffffff;b=0;fz=fe=0;fv=0;a=(i64)(t2)<<32;}
goto L2b0f;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n1=n1;S.n4=n4;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n1=S.n1;n4=S.n4;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a81_1(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n1=S.n1;u32 n4=S.n4;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
goto L2a81;
L1853:;SPILL;S.flash(0x210,0);return;
L2a81:;{y0=10815;}
goto L2a86;
L2a86:;{n4=(6)&0xffffff;}
{set1(a,64);}
{{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x0=10871;}
{{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=10933;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r-0x7)&0xffffff;}X[tox(t2)]=t1;}
{int t1=y0;u32 t2=r4;{u32&r=t2;r=(r-0x6)&0xffffff;}X[tox(t2)]=t1;}
{int t1=x1;u32 t2=r3;{u32&r=t2;r=(r-0x2)&0xffffff;}X[tox(t2)]=t1;}
{int t1=sx(a>>32);u32 t2=r4;{u32&r=t2;r=(r+0x3)&0xffffff;}Y[toy(t2)]=t1;}
{int t1=Y[0x3a];b=(i64)(t1)<<32;}
{int t1=Y[0x3b];x0=t1;}
{int v=sx(r7);fc=v>>3&1;}
if(fc){b=((i64)x0<<32);}
{{i64 s=b;int n=16;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{u32 t1=r4;{u32&r=t1;r=(r+n4)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;a=(i64)(4608)<<32;}
{if(a>=b){b=a;fc=0;}else fc=1;x0=12224;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz!=0&&(fz<0)==fv)){b=((i64)x0<<32);}
{int t1=sx(b>>32);u32 t2=r4;{u32&r=t2;r=(r+n4)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r5;{u32&r=t1;r=(r+0x10)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{u32 t1=r5;{u32&r=t1;r=(r+0x11)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=lim(b);a=((i64)x0<<32);x1=t1;}
{set1(b,(int)(b>>32)|(x0));fz=sx(b>>32);fv=0;y0=512;}
{set1(b,(int)(b>>32)^(x0));fz=sx(b>>32);fv=0;}
{bool c=(sx(b>>32)>>9&1)==0;if(c)goto L2aa9;}
{{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{{u64 q=((i64)y0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
goto L2aac;
L2aa9:;{b=a;}
{{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{int t1=sx(b>>32);u32 t2=r5;{u32&r=t2;r=(r+0x11)&0xffffff;}X[tox(t2)]=t1;}
L2aac:;{b=((i64)x1<<32);x0=0;}
{int t1=sx(a>>32);{u64 q=((i64)y0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;r2=(t1)&0xffffff;}
{int t1=sx(a>>32);u32 t2=r4;{u32&r=t2;r=(r+0x4)&0xffffff;}Y[toy(t2)]=t1;}
{int t1=sx(b>>32);u32 t2=r5;{u32&r=t2;r=(r+0x10)&0xffffff;}X[tox(t2)]=t1;}
{int t1=y0;u32 t2=r2;{u32&r=t2;r=agu(r,sx(0xfe),m2);}Y[toy(t2)]=t1;}
{int t1=y0;u32 t2=r2;{u32&r=t2;r=agu(r,sx(0x1fe),m2);}Y[toy(t2)]=t1;}
{int t1=x0;X[tox(r4)]=t1;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;a=(i64)(t2)<<32;}
{{i64 s=a;int n=16;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)2807<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;b=(i64)(t2)<<32;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r1=(t1)&0xffffff;}
{{i64 s=b;int n=16;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{u64 q=((i64)5236<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+1)&0xffffff;{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;x1=t2;}
{int t1=sx(b>>32);b=0;fz=fe=0;fv=0;r2=(t1)&0xffffff;}
{int t1=sx(a>>8);a=((i64)x1<<32);x0=t1;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r1;int t4=Y[aty(t3)];r4=(r4+1)&0xffffff;r1=(r1+n1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;b=(i64)(t2)<<32;y1=t4;}
{int t1=Y[aty(r2)];fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;y1=t1;}
{int t1=y1;u32 t2=r4;{u32&r=t2;r=(r+0x6)&0xffffff;}Y[toy(t2)]=t1;}
{int t1=lim(a);int t2=lim(a);u32 t3=r4;r4=(r4-1)&0xffffff;x0=t1;Y[toy(t3)]=t2;}
{y1=163840;}
{{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;n4=(7)&0xffffff;}
if((fz!=0&&(fz<0)==fv))goto L2ae1;
{u32 t1=r4;{u32&r=t1;r=(r+n4)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{{i64 s=b;int n=3;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{{u64 q=b;fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz!=0&&(fz<0)==fv))goto L2ae1;
{{u64 q=((i64)y1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;y1=65536;}
{{i64 s=a;int n=6;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{a=0;fz=fe=0;fv=0;x1=11057;}
{int t1=lim(b);x0=t1;}
{b=((i64)x0*x0<<9);fv=0;fz=fe=b;set1(a,64);}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=(r-0x7)&0xffffff;}X[tox(t2)]=t1;}
{int t1=sx(a>>32);u32 t2=r4;r4=(r4+n4)&0xffffff;a=((i64)y0<<32);Y[toy(t2)]=t1;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);r4=(r4-1)&0xffffff;b=((i64)y1<<32);x1=t2;y1=t3;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x0=t2;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;a=(i64)(t2)<<32;}
{r4=(r4-1)&0xffffff;}
{{i64 s=a;int n=18;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)32<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{int t1=lim(b);{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;X[tox(r4)]=t1;}
if((fz<0)==fv){a=((i64)x0<<32);}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4-1)&0xffffff;{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;y0=t2;}
{b=0;fz=fe=0;fv=0;n4=(2)&0xffffff;}
goto L2afa;
L2ae1:;{b=0;fz=fe=0;fv=0;y1=-3407872;}
{int t1=Y[aty(r7)];fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;y0=t1;}
{a=(i64)clb(a)<<32;fz=a;fv=0;}
{fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a;set1(b,6);}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{{u64 q=b;fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;n4=(6)&0xffffff;}
if((fz<0)==fv){a=b;}
{set1(b,1);}
{int t1=sx(a>>32);a=b;x0=t1;}
{{u32 s=(a>>32)&0xffffff;int n=(x0&63);fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;}
{set1(b,128);}
{int t1=sx(a>>32);u32 t2=r4;r4=(r4+n4)&0xffffff;{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;Y[toy(t2)]=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4-1)&0xffffff;{u64 q=a;fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=t2;}
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{r4=(r4-1)&0xffffff;{u32 s=(b>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{int t1=sx(a>>32);a=((i64)y0<<32);X[tox(r4)]=t1;}
{{i64 s=a;int n=18;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)32<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;y0=10828;}
if((fz<0)==fv){a=((i64)x0<<32);}
{int t1=y0;u32 t2=r4;{u32&r=t2;r=(r-0xb)&0xffffff;}X[tox(t2)]=t1;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4-1)&0xffffff;{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;y0=t2;}
{n4=(2)&0xffffff;}
L2afa:;{int t1=y0;{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r0=(t1)&0xffffff;}
{int t1=sx(a>>8);a=0;fz=fe=0;fv=0;x0=t1;}
{int t1=sx(b>>32);u32 t2=r4;r4=(r4+n4)&0xffffff;set1(a,~(int)(a>>32));fz=sx(a>>32);fv=0;X[tox(t2)]=t1;}
{bool c=(X[0x6]>>9&1);if(c)goto L2b22;}
{u32 t1=r0;{u32&r=t1;r=(r+0xfe)&0xffffff;}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{int t1=x0;u32 t2=r4;r4=(r4+1)&0xffffff;{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;Y[toy(t2)]=t1;}
if(fz==0)goto L2b15;
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;n0=(256)&0xffffff;}
if(fz==0)goto L2b23;
{u32 t1=r0;{u32&r=t1;r=(r+0x1fe)&0xffffff;}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;b=(i64)(0)<<32;}
if(fz==0)goto L2b2b;
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0){i64 z=fz,e=fe;int v=fv,c=fc;set1(b,~(int)(b>>32));fz=sx(b>>32);fv=0; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4-1)&0xffffff;a=(i64)(t2)<<32;}
L2b0f:;{{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;y0=16640;}
{int t1=lim(b);Y[toy(r4)]=t1;}
{int t1=sx(a>>32);y1=t1;}
goto L1853;
L2b15:;{u32 t1=r0;{u32&r=t1;r=(r+0x1fe)&0xffffff;}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;n0=(256)&0xffffff;}
if(fz==0)goto L2b22;
{a=((i64)x1<<32);}
{{u64 q=((i64)63<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0)goto L2b22;
{r0=(r0+n0)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4-1)&0xffffff;b=0;fz=fe=0;fv=0;a=(i64)(t2)<<32;}
{{u64 q=((i64)1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
goto L2b0f;
L2b22:;SPILL;return;
L2b23:;{u32 t1=r0;{u32&r=t1;r=(r+0x1fe)&0xffffff;}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;a=(i64)(4194304)<<32;}
if(fz!=0)goto L2b2e;
{r4=(r4-1)&0xffffff;{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{int t1=lim(a);Y[toy(r4)]=t1;}
SPILL;return;
L2b2b:;{u32 t1=r4;int t2=X[atx(t1)];r4=(r4-1)&0xffffff;set1(b,~(int)(b>>32));fz=sx(b>>32);fv=0;a=(i64)(t2)<<32;}
{{u64 q=((i64)1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
goto L2b0f;
L2b2e:;{r0=(r0+n0)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4-1)&0xffffff;b=0;fz=fe=0;fv=0;a=(i64)(t2)<<32;}
goto L2b0f;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n1=n1;S.n4=n4;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n1=S.n1;n4=S.n4;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a81_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n1=S.n1;u32 n4=S.n4;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
goto L2a81;
L1853:;SPILL;S.flash(0x210,0);return;
L2a81:;{y0=10815;}
goto L2a86;
L2a86:;{n4=(6)&0xffffff;}
{set1(a,64);}
{{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x0=10871;}
{{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=10933;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=modu(r,-sx(0x7),0x17);}X[tox(t2)]=t1;}
{int t1=y0;u32 t2=r4;{u32&r=t2;r=modu(r,-sx(0x6),0x17);}X[tox(t2)]=t1;}
{int t1=x1;u32 t2=r3;{u32&r=t2;r=wrap(r,-0x2,0xf);}X[tox(t2)]=t1;}
{int t1=sx(a>>32);u32 t2=r4;{u32&r=t2;r=modu(r,sx(0x3),0x17);}Y[toy(t2)]=t1;}
{int t1=Y[0x3a];b=(i64)(t1)<<32;}
{int t1=Y[0x3b];x0=t1;}
{int v=sx(r7);fc=v>>3&1;}
if(fc){b=((i64)x0<<32);}
{{i64 s=b;int n=16;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{u32 t1=r4;{u32&r=t1;r=modu(r,sx(n4),0x17);}int t2=X[atx(t1)];x0=t2;}
{{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;a=(i64)(4608)<<32;}
{if(a>=b){b=a;fc=0;}else fc=1;x0=12224;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz!=0&&(fz<0)==fv)){b=((i64)x0<<32);}
{int t1=sx(b>>32);u32 t2=r4;{u32&r=t2;r=modu(r,sx(n4),0x17);}X[tox(t2)]=t1;}
{u32 t1=r5;{u32&r=t1;r=(r+0x10)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{u32 t1=r5;{u32&r=t1;r=(r+0x11)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=lim(b);a=((i64)x0<<32);x1=t1;}
{set1(b,(int)(b>>32)|(x0));fz=sx(b>>32);fv=0;y0=512;}
{set1(b,(int)(b>>32)^(x0));fz=sx(b>>32);fv=0;}
{bool c=(sx(b>>32)>>9&1)==0;if(c)goto L2aa9;}
{{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{{u64 q=((i64)y0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
goto L2aac;
L2aa9:;{b=a;}
{{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{int t1=sx(b>>32);u32 t2=r5;{u32&r=t2;r=(r+0x11)&0xffffff;}X[tox(t2)]=t1;}
L2aac:;{b=((i64)x1<<32);x0=0;}
{int t1=sx(a>>32);{u64 q=((i64)y0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;r2=(t1)&0xffffff;}
{int t1=sx(a>>32);u32 t2=r4;{u32&r=t2;r=modu(r,sx(0x4),0x17);}Y[toy(t2)]=t1;}
{int t1=sx(b>>32);u32 t2=r5;{u32&r=t2;r=(r+0x10)&0xffffff;}X[tox(t2)]=t1;}
{int t1=y0;u32 t2=r2;{u32&r=t2;r=wrap(r,0xfe,0x7);}Y[toy(t2)]=t1;}
{int t1=y0;u32 t2=r2;{u32&r=t2;r=wrap(r,0x1fe,0x7);}Y[toy(t2)]=t1;}
{int t1=x0;X[tox(r4)]=t1;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=wrap(r7,1,0x1f);a=(i64)(t2)<<32;}
{{i64 s=a;int n=16;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)2807<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=wrap(r7,1,0x1f);b=(i64)(t2)<<32;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r1=(t1)&0xffffff;}
{{i64 s=b;int n=16;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{u64 q=((i64)5236<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+1)&0xffffff;{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;x1=t2;}
{int t1=sx(b>>32);b=0;fz=fe=0;fv=0;r2=(t1)&0xffffff;}
{int t1=sx(a>>8);a=((i64)x1<<32);x0=t1;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r1;int t4=Y[aty(t3)];r4=modu(r4,sx(1),0x17);r1=(r1+n1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;b=(i64)(t2)<<32;y1=t4;}
{int t1=Y[aty(r2)];fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;y1=t1;}
{int t1=y1;u32 t2=r4;{u32&r=t2;r=modu(r,sx(0x6),0x17);}Y[toy(t2)]=t1;}
{int t1=lim(a);int t2=lim(a);u32 t3=r4;r4=modu(r4,-sx(1),0x17);x0=t1;Y[toy(t3)]=t2;}
{y1=163840;}
{{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;n4=(7)&0xffffff;}
if((fz!=0&&(fz<0)==fv))goto L2ae1;
{u32 t1=r4;{u32&r=t1;r=modu(r,sx(n4),0x17);}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{{i64 s=b;int n=3;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{{u64 q=b;fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz!=0&&(fz<0)==fv))goto L2ae1;
{{u64 q=((i64)y1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;y1=65536;}
{{i64 s=a;int n=6;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{a=0;fz=fe=0;fv=0;x1=11057;}
{int t1=lim(b);x0=t1;}
{b=((i64)x0*x0<<9);fv=0;fz=fe=b;set1(a,64);}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=modu(r,-sx(0x7),0x17);}X[tox(t2)]=t1;}
{int t1=sx(a>>32);u32 t2=r4;r4=modu(r4,sx(n4),0x17);a=((i64)y0<<32);Y[toy(t2)]=t1;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);r4=modu(r4,-sx(1),0x17);b=((i64)y1<<32);x1=t2;y1=t3;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=modu(r4,-sx(1),0x17);fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x0=t2;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=wrap(r7,1,0x1f);a=(i64)(t2)<<32;}
{r4=modu(r4,-sx(1),0x17);}
{{i64 s=a;int n=18;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)32<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{int t1=lim(b);{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;X[tox(r4)]=t1;}
if((fz<0)==fv){a=((i64)x0<<32);}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=modu(r4,-sx(1),0x17);{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;y0=t2;}
{b=0;fz=fe=0;fv=0;n4=(2)&0xffffff;}
goto L2afa;
L2ae1:;{b=0;fz=fe=0;fv=0;y1=-3407872;}
{int t1=Y[aty(r7)];fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;y0=t1;}
{a=(i64)clb(a)<<32;fz=a;fv=0;}
{fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a;set1(b,6);}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{{u64 q=b;fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;n4=(6)&0xffffff;}
if((fz<0)==fv){a=b;}
{set1(b,1);}
{int t1=sx(a>>32);a=b;x0=t1;}
{{u32 s=(a>>32)&0xffffff;int n=(x0&63);fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;}
{set1(b,128);}
{int t1=sx(a>>32);u32 t2=r4;r4=modu(r4,sx(n4),0x17);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;Y[toy(t2)]=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=modu(r4,-sx(1),0x17);{u64 q=a;fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=t2;}
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{r4=modu(r4,-sx(1),0x17);{u32 s=(b>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{int t1=sx(a>>32);a=((i64)y0<<32);X[tox(r4)]=t1;}
{{i64 s=a;int n=18;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)32<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;y0=10828;}
if((fz<0)==fv){a=((i64)x0<<32);}
{int t1=y0;u32 t2=r4;{u32&r=t2;r=modu(r,-sx(0xb),0x17);}X[tox(t2)]=t1;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=modu(r4,-sx(1),0x17);{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;y0=t2;}
{n4=(2)&0xffffff;}
L2afa:;{int t1=y0;{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r0=(t1)&0xffffff;}
{int t1=sx(a>>8);a=0;fz=fe=0;fv=0;x0=t1;}
{int t1=sx(b>>32);u32 t2=r4;r4=modu(r4,sx(n4),0x17);set1(a,~(int)(a>>32));fz=sx(a>>32);fv=0;X[tox(t2)]=t1;}
{bool c=(X[0x6]>>9&1);if(c)goto L2b22;}
{u32 t1=r0;{u32&r=t1;r=modu(r,sx(0xfe),0x17);}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{int t1=x0;u32 t2=r4;r4=modu(r4,sx(1),0x17);{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;Y[toy(t2)]=t1;}
if(fz==0)goto L2b15;
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;n0=(256)&0xffffff;}
if(fz==0)goto L2b23;
{u32 t1=r0;{u32&r=t1;r=modu(r,sx(0x1fe),0x17);}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;b=(i64)(0)<<32;}
if(fz==0)goto L2b2b;
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0){i64 z=fz,e=fe;int v=fv,c=fc;set1(b,~(int)(b>>32));fz=sx(b>>32);fv=0; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r4;int t2=X[atx(t1)];r4=modu(r4,-sx(1),0x17);a=(i64)(t2)<<32;}
L2b0f:;{{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;y0=16640;}
{int t1=lim(b);Y[toy(r4)]=t1;}
{int t1=sx(a>>32);y1=t1;}
goto L1853;
L2b15:;{u32 t1=r0;{u32&r=t1;r=modu(r,sx(0x1fe),0x17);}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;n0=(256)&0xffffff;}
if(fz==0)goto L2b22;
{a=((i64)x1<<32);}
{{u64 q=((i64)63<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0)goto L2b22;
{r0=modu(r0,sx(n0),0x17);}
{u32 t1=r4;int t2=X[atx(t1)];r4=modu(r4,-sx(1),0x17);b=0;fz=fe=0;fv=0;a=(i64)(t2)<<32;}
{{u64 q=((i64)1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
goto L2b0f;
L2b22:;SPILL;return;
L2b23:;{u32 t1=r0;{u32&r=t1;r=modu(r,sx(0x1fe),0x17);}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;a=(i64)(4194304)<<32;}
if(fz!=0)goto L2b2e;
{r4=modu(r4,-sx(1),0x17);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{int t1=lim(a);Y[toy(r4)]=t1;}
SPILL;return;
L2b2b:;{u32 t1=r4;int t2=X[atx(t1)];r4=modu(r4,-sx(1),0x17);set1(b,~(int)(b>>32));fz=sx(b>>32);fv=0;a=(i64)(t2)<<32;}
{{u64 q=((i64)1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
goto L2b0f;
L2b2e:;{r0=modu(r0,sx(n0),0x17);}
{u32 t1=r4;int t2=X[atx(t1)];r4=modu(r4,-sx(1),0x17);b=0;fz=fe=0;fv=0;a=(i64)(t2)<<32;}
goto L2b0f;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n1=n1;S.n4=n4;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n1=S.n1;n4=S.n4;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a81_3(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n1=S.n1;u32 n4=S.n4;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
goto L2a81;
L1853:;SPILL;S.flash(0x210,0);return;
L2a81:;{y0=10815;}
goto L2a86;
L2a86:;{n4=(6)&0xffffff;}
{set1(a,64);}
{{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x0=10871;}
{{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=10933;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r-0x7)&0xffffff;}X[tox(t2)]=t1;}
{int t1=y0;u32 t2=r4;{u32&r=t2;r=(r-0x6)&0xffffff;}X[tox(t2)]=t1;}
{int t1=x1;u32 t2=r3;{u32&r=t2;r=wrap(r,-0x2,0xf);}X[tox(t2)]=t1;}
{int t1=sx(a>>32);u32 t2=r4;{u32&r=t2;r=(r+0x3)&0xffffff;}Y[toy(t2)]=t1;}
{int t1=Y[0x3a];b=(i64)(t1)<<32;}
{int t1=Y[0x3b];x0=t1;}
{int v=sx(r7);fc=v>>3&1;}
if(fc){b=((i64)x0<<32);}
{{i64 s=b;int n=16;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{u32 t1=r4;{u32&r=t1;r=(r+n4)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;a=(i64)(4608)<<32;}
{if(a>=b){b=a;fc=0;}else fc=1;x0=12224;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz!=0&&(fz<0)==fv)){b=((i64)x0<<32);}
{int t1=sx(b>>32);u32 t2=r4;{u32&r=t2;r=(r+n4)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r5;{u32&r=t1;r=(r+0x10)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{u32 t1=r5;{u32&r=t1;r=(r+0x11)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=lim(b);a=((i64)x0<<32);x1=t1;}
{set1(b,(int)(b>>32)|(x0));fz=sx(b>>32);fv=0;y0=512;}
{set1(b,(int)(b>>32)^(x0));fz=sx(b>>32);fv=0;}
{bool c=(sx(b>>32)>>9&1)==0;if(c)goto L2aa9;}
{{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{{u64 q=((i64)y0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
goto L2aac;
L2aa9:;{b=a;}
{{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{int t1=sx(b>>32);u32 t2=r5;{u32&r=t2;r=(r+0x11)&0xffffff;}X[tox(t2)]=t1;}
L2aac:;{b=((i64)x1<<32);x0=0;}
{int t1=sx(a>>32);{u64 q=((i64)y0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;r2=(t1)&0xffffff;}
{int t1=sx(a>>32);u32 t2=r4;{u32&r=t2;r=(r+0x4)&0xffffff;}Y[toy(t2)]=t1;}
{int t1=sx(b>>32);u32 t2=r5;{u32&r=t2;r=(r+0x10)&0xffffff;}X[tox(t2)]=t1;}
{int t1=y0;u32 t2=r2;{u32&r=t2;r=(r+0xfe)&0xffffff;}Y[toy(t2)]=t1;}
{int t1=y0;u32 t2=r2;{u32&r=t2;r=(r+0x1fe)&0xffffff;}Y[toy(t2)]=t1;}
{int t1=x0;X[tox(r4)]=t1;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;a=(i64)(t2)<<32;}
{{i64 s=a;int n=16;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)2807<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;b=(i64)(t2)<<32;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r1=(t1)&0xffffff;}
{{i64 s=b;int n=16;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{u64 q=((i64)5236<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+1)&0xffffff;{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;x1=t2;}
{int t1=sx(b>>32);b=0;fz=fe=0;fv=0;r2=(t1)&0xffffff;}
{int t1=sx(a>>8);a=((i64)x1<<32);x0=t1;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r1;int t4=Y[aty(t3)];r4=(r4+1)&0xffffff;r1=(r1+n1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;b=(i64)(t2)<<32;y1=t4;}
{int t1=Y[aty(r2)];fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;y1=t1;}
{int t1=y1;u32 t2=r4;{u32&r=t2;r=(r+0x6)&0xffffff;}Y[toy(t2)]=t1;}
{int t1=lim(a);int t2=lim(a);u32 t3=r4;r4=(r4-1)&0xffffff;x0=t1;Y[toy(t3)]=t2;}
{y1=163840;}
{{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;n4=(7)&0xffffff;}
if((fz!=0&&(fz<0)==fv))goto L2ae1;
{u32 t1=r4;{u32&r=t1;r=(r+n4)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{{i64 s=b;int n=3;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{{u64 q=b;fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz!=0&&(fz<0)==fv))goto L2ae1;
{{u64 q=((i64)y1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;y1=65536;}
{{i64 s=a;int n=6;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{a=0;fz=fe=0;fv=0;x1=11057;}
{int t1=lim(b);x0=t1;}
{b=((i64)x0*x0<<9);fv=0;fz=fe=b;set1(a,64);}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=(r-0x7)&0xffffff;}X[tox(t2)]=t1;}
{int t1=sx(a>>32);u32 t2=r4;r4=(r4+n4)&0xffffff;a=((i64)y0<<32);Y[toy(t2)]=t1;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);r4=(r4-1)&0xffffff;b=((i64)y1<<32);x1=t2;y1=t3;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x0=t2;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;a=(i64)(t2)<<32;}
{r4=(r4-1)&0xffffff;}
{{i64 s=a;int n=18;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)32<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{int t1=lim(b);{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;X[tox(r4)]=t1;}
if((fz<0)==fv){a=((i64)x0<<32);}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4-1)&0xffffff;{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;y0=t2;}
{b=0;fz=fe=0;fv=0;n4=(2)&0xffffff;}
goto L2afa;
L2ae1:;{b=0;fz=fe=0;fv=0;y1=-3407872;}
{int t1=Y[aty(r7)];fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;y0=t1;}
{a=(i64)clb(a)<<32;fz=a;fv=0;}
{fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a;set1(b,6);}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{{u64 q=b;fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;n4=(6)&0xffffff;}
if((fz<0)==fv){a=b;}
{set1(b,1);}
{int t1=sx(a>>32);a=b;x0=t1;}
{{u32 s=(a>>32)&0xffffff;int n=(x0&63);fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;}
{set1(b,128);}
{int t1=sx(a>>32);u32 t2=r4;r4=(r4+n4)&0xffffff;{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;Y[toy(t2)]=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4-1)&0xffffff;{u64 q=a;fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=t2;}
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{r4=(r4-1)&0xffffff;{u32 s=(b>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{int t1=sx(a>>32);a=((i64)y0<<32);X[tox(r4)]=t1;}
{{i64 s=a;int n=18;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)32<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;y0=10828;}
if((fz<0)==fv){a=((i64)x0<<32);}
{int t1=y0;u32 t2=r4;{u32&r=t2;r=(r-0xb)&0xffffff;}X[tox(t2)]=t1;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4-1)&0xffffff;{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;y0=t2;}
{n4=(2)&0xffffff;}
L2afa:;{int t1=y0;{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r0=(t1)&0xffffff;}
{int t1=sx(a>>8);a=0;fz=fe=0;fv=0;x0=t1;}
{int t1=sx(b>>32);u32 t2=r4;r4=(r4+n4)&0xffffff;set1(a,~(int)(a>>32));fz=sx(a>>32);fv=0;X[tox(t2)]=t1;}
{bool c=(X[0x6]>>9&1);if(c)goto L2b22;}
{u32 t1=r0;{u32&r=t1;r=(r+0xfe)&0xffffff;}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{int t1=x0;u32 t2=r4;r4=(r4+1)&0xffffff;{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;Y[toy(t2)]=t1;}
if(fz==0)goto L2b15;
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;n0=(256)&0xffffff;}
if(fz==0)goto L2b23;
{u32 t1=r0;{u32&r=t1;r=(r+0x1fe)&0xffffff;}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;b=(i64)(0)<<32;}
if(fz==0)goto L2b2b;
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0){i64 z=fz,e=fe;int v=fv,c=fc;set1(b,~(int)(b>>32));fz=sx(b>>32);fv=0; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4-1)&0xffffff;a=(i64)(t2)<<32;}
L2b0f:;{{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;y0=16640;}
{int t1=lim(b);Y[toy(r4)]=t1;}
{int t1=sx(a>>32);y1=t1;}
goto L1853;
L2b15:;{u32 t1=r0;{u32&r=t1;r=(r+0x1fe)&0xffffff;}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;n0=(256)&0xffffff;}
if(fz==0)goto L2b22;
{a=((i64)x1<<32);}
{{u64 q=((i64)63<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0)goto L2b22;
{r0=(r0+n0)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4-1)&0xffffff;b=0;fz=fe=0;fv=0;a=(i64)(t2)<<32;}
{{u64 q=((i64)1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
goto L2b0f;
L2b22:;SPILL;return;
L2b23:;{u32 t1=r0;{u32&r=t1;r=(r+0x1fe)&0xffffff;}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;a=(i64)(4194304)<<32;}
if(fz!=0)goto L2b2e;
{r4=(r4-1)&0xffffff;{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{int t1=lim(a);Y[toy(r4)]=t1;}
SPILL;return;
L2b2b:;{u32 t1=r4;int t2=X[atx(t1)];r4=(r4-1)&0xffffff;set1(b,~(int)(b>>32));fz=sx(b>>32);fv=0;a=(i64)(t2)<<32;}
{{u64 q=((i64)1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
goto L2b0f;
L2b2e:;{r0=(r0+n0)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4-1)&0xffffff;b=0;fz=fe=0;fv=0;a=(i64)(t2)<<32;}
goto L2b0f;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n1=n1;S.n4=n4;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n1=S.n1;n4=S.n4;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a81_4(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n1=S.n1;u32 n4=S.n4;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
goto L2a81;
L1853:;SPILL;S.flash(0x210,0);return;
L2a81:;{y0=10815;}
goto L2a86;
L2a86:;{n4=(6)&0xffffff;}
{set1(a,64);}
{{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x0=10871;}
{{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=10933;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=wrap(r,-0x7,0x1f);}X[tox(t2)]=t1;}
{int t1=y0;u32 t2=r4;{u32&r=t2;r=wrap(r,-0x6,0x1f);}X[tox(t2)]=t1;}
{int t1=x1;u32 t2=r3;{u32&r=t2;r=modu(r,-sx(0x2),0x17);}X[tox(t2)]=t1;}
{int t1=sx(a>>32);u32 t2=r4;{u32&r=t2;r=wrap(r,0x3,0x1f);}Y[toy(t2)]=t1;}
{int t1=Y[0x3a];b=(i64)(t1)<<32;}
{int t1=Y[0x3b];x0=t1;}
{int v=sx(r7);fc=v>>3&1;}
if(fc){b=((i64)x0<<32);}
{{i64 s=b;int n=16;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{u32 t1=r4;{u32&r=t1;r=wrap(r,(int)n4,0x1f);}int t2=X[atx(t1)];x0=t2;}
{{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;a=(i64)(4608)<<32;}
{if(a>=b){b=a;fc=0;}else fc=1;x0=12224;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz!=0&&(fz<0)==fv)){b=((i64)x0<<32);}
{int t1=sx(b>>32);u32 t2=r4;{u32&r=t2;r=wrap(r,(int)n4,0x1f);}X[tox(t2)]=t1;}
{u32 t1=r5;{u32&r=t1;r=(r+0x10)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{u32 t1=r5;{u32&r=t1;r=(r+0x11)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=lim(b);a=((i64)x0<<32);x1=t1;}
{set1(b,(int)(b>>32)|(x0));fz=sx(b>>32);fv=0;y0=512;}
{set1(b,(int)(b>>32)^(x0));fz=sx(b>>32);fv=0;}
{bool c=(sx(b>>32)>>9&1)==0;if(c)goto L2aa9;}
{{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{{u64 q=((i64)y0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
goto L2aac;
L2aa9:;{b=a;}
{{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{int t1=sx(b>>32);u32 t2=r5;{u32&r=t2;r=(r+0x11)&0xffffff;}X[tox(t2)]=t1;}
L2aac:;{b=((i64)x1<<32);x0=0;}
{int t1=sx(a>>32);{u64 q=((i64)y0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;r2=(t1)&0xffffff;}
{int t1=sx(a>>32);u32 t2=r4;{u32&r=t2;r=wrap(r,0x4,0x1f);}Y[toy(t2)]=t1;}
{int t1=sx(b>>32);u32 t2=r5;{u32&r=t2;r=(r+0x10)&0xffffff;}X[tox(t2)]=t1;}
{int t1=y0;u32 t2=r2;{u32&r=t2;r=wrap(r,0xfe,0x7);}Y[toy(t2)]=t1;}
{int t1=y0;u32 t2=r2;{u32&r=t2;r=wrap(r,0x1fe,0x7);}Y[toy(t2)]=t1;}
{int t1=x0;X[tox(r4)]=t1;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=modu(r7,sx(1),0x2f);a=(i64)(t2)<<32;}
{{i64 s=a;int n=16;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)2807<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=modu(r7,sx(1),0x2f);b=(i64)(t2)<<32;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r1=(t1)&0xffffff;}
{{i64 s=b;int n=16;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{u64 q=((i64)5236<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+1)&0xffffff;{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;x1=t2;}
{int t1=sx(b>>32);b=0;fz=fe=0;fv=0;r2=(t1)&0xffffff;}
{int t1=sx(a>>8);a=((i64)x1<<32);x0=t1;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r1;int t4=Y[aty(t3)];r4=wrap(r4,1,0x1f);r1=(r1+n1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;b=(i64)(t2)<<32;y1=t4;}
{int t1=Y[aty(r2)];fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;y1=t1;}
{int t1=y1;u32 t2=r4;{u32&r=t2;r=wrap(r,0x6,0x1f);}Y[toy(t2)]=t1;}
{int t1=lim(a);int t2=lim(a);u32 t3=r4;r4=wrap(r4,-1,0x1f);x0=t1;Y[toy(t3)]=t2;}
{y1=163840;}
{{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;n4=(7)&0xffffff;}
if((fz!=0&&(fz<0)==fv))goto L2ae1;
{u32 t1=r4;{u32&r=t1;r=wrap(r,(int)n4,0x1f);}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{{i64 s=b;int n=3;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{{u64 q=b;fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz!=0&&(fz<0)==fv))goto L2ae1;
{{u64 q=((i64)y1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;y1=65536;}
{{i64 s=a;int n=6;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{a=0;fz=fe=0;fv=0;x1=11057;}
{int t1=lim(b);x0=t1;}
{b=((i64)x0*x0<<9);fv=0;fz=fe=b;set1(a,64);}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=wrap(r,-0x7,0x1f);}X[tox(t2)]=t1;}
{int t1=sx(a>>32);u32 t2=r4;r4=wrap(r4,(int)n4,0x1f);a=((i64)y0<<32);Y[toy(t2)]=t1;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);r4=wrap(r4,-1,0x1f);b=((i64)y1<<32);x1=t2;y1=t3;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=wrap(r4,-1,0x1f);fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x0=t2;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=modu(r7,sx(1),0x2f);a=(i64)(t2)<<32;}
{r4=wrap(r4,-1,0x1f);}
{{i64 s=a;int n=18;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)32<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{int t1=lim(b);{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;X[tox(r4)]=t1;}
if((fz<0)==fv){a=((i64)x0<<32);}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=wrap(r4,-1,0x1f);{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;y0=t2;}
{b=0;fz=fe=0;fv=0;n4=(2)&0xffffff;}
goto L2afa;
L2ae1:;{b=0;fz=fe=0;fv=0;y1=-3407872;}
{int t1=Y[aty(r7)];fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;y0=t1;}
{a=(i64)clb(a)<<32;fz=a;fv=0;}
{fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a;set1(b,6);}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{{u64 q=b;fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;n4=(6)&0xffffff;}
if((fz<0)==fv){a=b;}
{set1(b,1);}
{int t1=sx(a>>32);a=b;x0=t1;}
{{u32 s=(a>>32)&0xffffff;int n=(x0&63);fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;}
{set1(b,128);}
{int t1=sx(a>>32);u32 t2=r4;r4=wrap(r4,(int)n4,0x1f);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;Y[toy(t2)]=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=wrap(r4,-1,0x1f);{u64 q=a;fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=t2;}
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{r4=wrap(r4,-1,0x1f);{u32 s=(b>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{int t1=sx(a>>32);a=((i64)y0<<32);X[tox(r4)]=t1;}
{{i64 s=a;int n=18;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)32<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;y0=10828;}
if((fz<0)==fv){a=((i64)x0<<32);}
{int t1=y0;u32 t2=r4;{u32&r=t2;r=wrap(r,-0xb,0x1f);}X[tox(t2)]=t1;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=wrap(r4,-1,0x1f);{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;y0=t2;}
{n4=(2)&0xffffff;}
L2afa:;{int t1=y0;{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r0=(t1)&0xffffff;}
{int t1=sx(a>>8);a=0;fz=fe=0;fv=0;x0=t1;}
{int t1=sx(b>>32);u32 t2=r4;r4=wrap(r4,(int)n4,0x1f);set1(a,~(int)(a>>32));fz=sx(a>>32);fv=0;X[tox(t2)]=t1;}
{bool c=(X[0x6]>>9&1);if(c)goto L2b22;}
{u32 t1=r0;{u32&r=t1;r=wrap(r,0xfe,0x1f);}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{int t1=x0;u32 t2=r4;r4=wrap(r4,1,0x1f);{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;Y[toy(t2)]=t1;}
if(fz==0)goto L2b15;
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;n0=(256)&0xffffff;}
if(fz==0)goto L2b23;
{u32 t1=r0;{u32&r=t1;r=wrap(r,0x1fe,0x1f);}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;b=(i64)(0)<<32;}
if(fz==0)goto L2b2b;
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0){i64 z=fz,e=fe;int v=fv,c=fc;set1(b,~(int)(b>>32));fz=sx(b>>32);fv=0; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r4;int t2=X[atx(t1)];r4=wrap(r4,-1,0x1f);a=(i64)(t2)<<32;}
L2b0f:;{{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;y0=16640;}
{int t1=lim(b);Y[toy(r4)]=t1;}
{int t1=sx(a>>32);y1=t1;}
goto L1853;
L2b15:;{u32 t1=r0;{u32&r=t1;r=wrap(r,0x1fe,0x1f);}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;n0=(256)&0xffffff;}
if(fz==0)goto L2b22;
{a=((i64)x1<<32);}
{{u64 q=((i64)63<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0)goto L2b22;
{r0=wrap(r0,(int)n0,0x1f);}
{u32 t1=r4;int t2=X[atx(t1)];r4=wrap(r4,-1,0x1f);b=0;fz=fe=0;fv=0;a=(i64)(t2)<<32;}
{{u64 q=((i64)1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
goto L2b0f;
L2b22:;SPILL;return;
L2b23:;{u32 t1=r0;{u32&r=t1;r=wrap(r,0x1fe,0x1f);}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;a=(i64)(4194304)<<32;}
if(fz!=0)goto L2b2e;
{r4=wrap(r4,-1,0x1f);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{int t1=lim(a);Y[toy(r4)]=t1;}
SPILL;return;
L2b2b:;{u32 t1=r4;int t2=X[atx(t1)];r4=wrap(r4,-1,0x1f);set1(b,~(int)(b>>32));fz=sx(b>>32);fv=0;a=(i64)(t2)<<32;}
{{u64 q=((i64)1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
goto L2b0f;
L2b2e:;{r0=wrap(r0,(int)n0,0x1f);}
{u32 t1=r4;int t2=X[atx(t1)];r4=wrap(r4,-1,0x1f);b=0;fz=fe=0;fv=0;a=(i64)(t2)<<32;}
goto L2b0f;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n1=n1;S.n4=n4;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n1=S.n1;n4=S.n4;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a81_5(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n1=S.n1;u32 n4=S.n4;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
goto L2a81;
L1853:;SPILL;S.flash(0x210,0);return;
L2a81:;{y0=10815;}
goto L2a86;
L2a86:;{n4=(6)&0xffffff;}
{set1(a,64);}
{{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x0=10871;}
{{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=10933;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r-0x7)&0xffffff;}X[tox(t2)]=t1;}
{int t1=y0;u32 t2=r4;{u32&r=t2;r=(r-0x6)&0xffffff;}X[tox(t2)]=t1;}
{int t1=x1;u32 t2=r3;{u32&r=t2;r=modu(r,-sx(0x2),0x17);}X[tox(t2)]=t1;}
{int t1=sx(a>>32);u32 t2=r4;{u32&r=t2;r=(r+0x3)&0xffffff;}Y[toy(t2)]=t1;}
{int t1=Y[0x3a];b=(i64)(t1)<<32;}
{int t1=Y[0x3b];x0=t1;}
{int v=sx(r7);fc=v>>3&1;}
if(fc){b=((i64)x0<<32);}
{{i64 s=b;int n=16;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{u32 t1=r4;{u32&r=t1;r=(r+n4)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;a=(i64)(4608)<<32;}
{if(a>=b){b=a;fc=0;}else fc=1;x0=12224;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz!=0&&(fz<0)==fv)){b=((i64)x0<<32);}
{int t1=sx(b>>32);u32 t2=r4;{u32&r=t2;r=(r+n4)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r5;{u32&r=t1;r=(r+0x10)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{u32 t1=r5;{u32&r=t1;r=(r+0x11)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=lim(b);a=((i64)x0<<32);x1=t1;}
{set1(b,(int)(b>>32)|(x0));fz=sx(b>>32);fv=0;y0=512;}
{set1(b,(int)(b>>32)^(x0));fz=sx(b>>32);fv=0;}
{bool c=(sx(b>>32)>>9&1)==0;if(c)goto L2aa9;}
{{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{{u64 q=((i64)y0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
goto L2aac;
L2aa9:;{b=a;}
{{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{int t1=sx(b>>32);u32 t2=r5;{u32&r=t2;r=(r+0x11)&0xffffff;}X[tox(t2)]=t1;}
L2aac:;{b=((i64)x1<<32);x0=0;}
{int t1=sx(a>>32);{u64 q=((i64)y0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;r2=(t1)&0xffffff;}
{int t1=sx(a>>32);u32 t2=r4;{u32&r=t2;r=(r+0x4)&0xffffff;}Y[toy(t2)]=t1;}
{int t1=sx(b>>32);u32 t2=r5;{u32&r=t2;r=(r+0x10)&0xffffff;}X[tox(t2)]=t1;}
{int t1=y0;u32 t2=r2;{u32&r=t2;r=(r+0xfe)&0xffffff;}Y[toy(t2)]=t1;}
{int t1=y0;u32 t2=r2;{u32&r=t2;r=(r+0x1fe)&0xffffff;}Y[toy(t2)]=t1;}
{int t1=x0;X[tox(r4)]=t1;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;a=(i64)(t2)<<32;}
{{i64 s=a;int n=16;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)2807<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;b=(i64)(t2)<<32;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r1=(t1)&0xffffff;}
{{i64 s=b;int n=16;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{u64 q=((i64)5236<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+1)&0xffffff;{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;x1=t2;}
{int t1=sx(b>>32);b=0;fz=fe=0;fv=0;r2=(t1)&0xffffff;}
{int t1=sx(a>>8);a=((i64)x1<<32);x0=t1;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r1;int t4=Y[aty(t3)];r4=(r4+1)&0xffffff;r1=(r1+n1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;b=(i64)(t2)<<32;y1=t4;}
{int t1=Y[aty(r2)];fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;y1=t1;}
{int t1=y1;u32 t2=r4;{u32&r=t2;r=(r+0x6)&0xffffff;}Y[toy(t2)]=t1;}
{int t1=lim(a);int t2=lim(a);u32 t3=r4;r4=(r4-1)&0xffffff;x0=t1;Y[toy(t3)]=t2;}
{y1=163840;}
{{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;n4=(7)&0xffffff;}
if((fz!=0&&(fz<0)==fv))goto L2ae1;
{u32 t1=r4;{u32&r=t1;r=(r+n4)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{{i64 s=b;int n=3;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{{u64 q=b;fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz!=0&&(fz<0)==fv))goto L2ae1;
{{u64 q=((i64)y1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;y1=65536;}
{{i64 s=a;int n=6;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{a=0;fz=fe=0;fv=0;x1=11057;}
{int t1=lim(b);x0=t1;}
{b=((i64)x0*x0<<9);fv=0;fz=fe=b;set1(a,64);}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=(r-0x7)&0xffffff;}X[tox(t2)]=t1;}
{int t1=sx(a>>32);u32 t2=r4;r4=(r4+n4)&0xffffff;a=((i64)y0<<32);Y[toy(t2)]=t1;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);r4=(r4-1)&0xffffff;b=((i64)y1<<32);x1=t2;y1=t3;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x0=t2;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;a=(i64)(t2)<<32;}
{r4=(r4-1)&0xffffff;}
{{i64 s=a;int n=18;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)32<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{int t1=lim(b);{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;X[tox(r4)]=t1;}
if((fz<0)==fv){a=((i64)x0<<32);}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4-1)&0xffffff;{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;y0=t2;}
{b=0;fz=fe=0;fv=0;n4=(2)&0xffffff;}
goto L2afa;
L2ae1:;{b=0;fz=fe=0;fv=0;y1=-3407872;}
{int t1=Y[aty(r7)];fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;y0=t1;}
{a=(i64)clb(a)<<32;fz=a;fv=0;}
{fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a;set1(b,6);}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{{u64 q=b;fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;n4=(6)&0xffffff;}
if((fz<0)==fv){a=b;}
{set1(b,1);}
{int t1=sx(a>>32);a=b;x0=t1;}
{{u32 s=(a>>32)&0xffffff;int n=(x0&63);fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;}
{set1(b,128);}
{int t1=sx(a>>32);u32 t2=r4;r4=(r4+n4)&0xffffff;{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;Y[toy(t2)]=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4-1)&0xffffff;{u64 q=a;fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=t2;}
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{r4=(r4-1)&0xffffff;{u32 s=(b>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{int t1=sx(a>>32);a=((i64)y0<<32);X[tox(r4)]=t1;}
{{i64 s=a;int n=18;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)32<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;y0=10828;}
if((fz<0)==fv){a=((i64)x0<<32);}
{int t1=y0;u32 t2=r4;{u32&r=t2;r=(r-0xb)&0xffffff;}X[tox(t2)]=t1;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4-1)&0xffffff;{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;y0=t2;}
{n4=(2)&0xffffff;}
L2afa:;{int t1=y0;{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r0=(t1)&0xffffff;}
{int t1=sx(a>>8);a=0;fz=fe=0;fv=0;x0=t1;}
{int t1=sx(b>>32);u32 t2=r4;r4=(r4+n4)&0xffffff;set1(a,~(int)(a>>32));fz=sx(a>>32);fv=0;X[tox(t2)]=t1;}
{bool c=(X[0x6]>>9&1);if(c)goto L2b22;}
{u32 t1=r0;{u32&r=t1;r=(r+0xfe)&0xffffff;}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{int t1=x0;u32 t2=r4;r4=(r4+1)&0xffffff;{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;Y[toy(t2)]=t1;}
if(fz==0)goto L2b15;
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;n0=(256)&0xffffff;}
if(fz==0)goto L2b23;
{u32 t1=r0;{u32&r=t1;r=(r+0x1fe)&0xffffff;}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;b=(i64)(0)<<32;}
if(fz==0)goto L2b2b;
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0){i64 z=fz,e=fe;int v=fv,c=fc;set1(b,~(int)(b>>32));fz=sx(b>>32);fv=0; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4-1)&0xffffff;a=(i64)(t2)<<32;}
L2b0f:;{{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;y0=16640;}
{int t1=lim(b);Y[toy(r4)]=t1;}
{int t1=sx(a>>32);y1=t1;}
goto L1853;
L2b15:;{u32 t1=r0;{u32&r=t1;r=(r+0x1fe)&0xffffff;}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;n0=(256)&0xffffff;}
if(fz==0)goto L2b22;
{a=((i64)x1<<32);}
{{u64 q=((i64)63<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0)goto L2b22;
{r0=(r0+n0)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4-1)&0xffffff;b=0;fz=fe=0;fv=0;a=(i64)(t2)<<32;}
{{u64 q=((i64)1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
goto L2b0f;
L2b22:;SPILL;return;
L2b23:;{u32 t1=r0;{u32&r=t1;r=(r+0x1fe)&0xffffff;}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;a=(i64)(4194304)<<32;}
if(fz!=0)goto L2b2e;
{r4=(r4-1)&0xffffff;{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{int t1=lim(a);Y[toy(r4)]=t1;}
SPILL;return;
L2b2b:;{u32 t1=r4;int t2=X[atx(t1)];r4=(r4-1)&0xffffff;set1(b,~(int)(b>>32));fz=sx(b>>32);fv=0;a=(i64)(t2)<<32;}
{{u64 q=((i64)1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
goto L2b0f;
L2b2e:;{r0=(r0+n0)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4-1)&0xffffff;b=0;fz=fe=0;fv=0;a=(i64)(t2)<<32;}
goto L2b0f;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n1=n1;S.n4=n4;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n1=S.n1;n4=S.n4;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a81_6(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n1=S.n1;u32 n4=S.n4;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
goto L2a81;
L1853:;SPILL;S.flash(0x210,0);return;
L2a81:;{y0=10815;}
goto L2a86;
L2a86:;{n4=(6)&0xffffff;}
{set1(a,64);}
{{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x0=10871;}
{{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=10933;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=wrap(r,-0x7,0xf);}X[tox(t2)]=t1;}
{int t1=y0;u32 t2=r4;{u32&r=t2;r=wrap(r,-0x6,0xf);}X[tox(t2)]=t1;}
{int t1=x1;u32 t2=r3;{u32&r=t2;r=wrap(r,-0x2,0x7);}X[tox(t2)]=t1;}
{int t1=sx(a>>32);u32 t2=r4;{u32&r=t2;r=wrap(r,0x3,0xf);}Y[toy(t2)]=t1;}
{int t1=Y[0x3a];b=(i64)(t1)<<32;}
{int t1=Y[0x3b];x0=t1;}
{int v=sx(r7);fc=v>>3&1;}
if(fc){b=((i64)x0<<32);}
{{i64 s=b;int n=16;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{u32 t1=r4;{u32&r=t1;r=wrap(r,(int)n4,0xf);}int t2=X[atx(t1)];x0=t2;}
{{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;a=(i64)(4608)<<32;}
{if(a>=b){b=a;fc=0;}else fc=1;x0=12224;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz!=0&&(fz<0)==fv)){b=((i64)x0<<32);}
{int t1=sx(b>>32);u32 t2=r4;{u32&r=t2;r=wrap(r,(int)n4,0xf);}X[tox(t2)]=t1;}
{u32 t1=r5;{u32&r=t1;r=(r+0x10)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{u32 t1=r5;{u32&r=t1;r=(r+0x11)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=lim(b);a=((i64)x0<<32);x1=t1;}
{set1(b,(int)(b>>32)|(x0));fz=sx(b>>32);fv=0;y0=512;}
{set1(b,(int)(b>>32)^(x0));fz=sx(b>>32);fv=0;}
{bool c=(sx(b>>32)>>9&1)==0;if(c)goto L2aa9;}
{{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{{u64 q=((i64)y0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
goto L2aac;
L2aa9:;{b=a;}
{{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{int t1=sx(b>>32);u32 t2=r5;{u32&r=t2;r=(r+0x11)&0xffffff;}X[tox(t2)]=t1;}
L2aac:;{b=((i64)x1<<32);x0=0;}
{int t1=sx(a>>32);{u64 q=((i64)y0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;r2=(t1)&0xffffff;}
{int t1=sx(a>>32);u32 t2=r4;{u32&r=t2;r=wrap(r,0x4,0xf);}Y[toy(t2)]=t1;}
{int t1=sx(b>>32);u32 t2=r5;{u32&r=t2;r=(r+0x10)&0xffffff;}X[tox(t2)]=t1;}
{int t1=y0;u32 t2=r2;{u32&r=t2;r=wrap(r,0xfe,0x7);}Y[toy(t2)]=t1;}
{int t1=y0;u32 t2=r2;{u32&r=t2;r=wrap(r,0x1fe,0x7);}Y[toy(t2)]=t1;}
{int t1=x0;X[tox(r4)]=t1;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;a=(i64)(t2)<<32;}
{{i64 s=a;int n=16;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)2807<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;b=(i64)(t2)<<32;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r1=(t1)&0xffffff;}
{{i64 s=b;int n=16;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{u64 q=((i64)5236<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+1)&0xffffff;{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;x1=t2;}
{int t1=sx(b>>32);b=0;fz=fe=0;fv=0;r2=(t1)&0xffffff;}
{int t1=sx(a>>8);a=((i64)x1<<32);x0=t1;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r1;int t4=Y[aty(t3)];r4=wrap(r4,1,0xf);r1=(r1+n1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;b=(i64)(t2)<<32;y1=t4;}
{int t1=Y[aty(r2)];fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;y1=t1;}
{int t1=y1;u32 t2=r4;{u32&r=t2;r=wrap(r,0x6,0xf);}Y[toy(t2)]=t1;}
{int t1=lim(a);int t2=lim(a);u32 t3=r4;r4=wrap(r4,-1,0xf);x0=t1;Y[toy(t3)]=t2;}
{y1=163840;}
{{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;n4=(7)&0xffffff;}
if((fz!=0&&(fz<0)==fv))goto L2ae1;
{u32 t1=r4;{u32&r=t1;r=wrap(r,(int)n4,0xf);}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{{i64 s=b;int n=3;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{{u64 q=b;fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz!=0&&(fz<0)==fv))goto L2ae1;
{{u64 q=((i64)y1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;y1=65536;}
{{i64 s=a;int n=6;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{a=0;fz=fe=0;fv=0;x1=11057;}
{int t1=lim(b);x0=t1;}
{b=((i64)x0*x0<<9);fv=0;fz=fe=b;set1(a,64);}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=wrap(r,-0x7,0xf);}X[tox(t2)]=t1;}
{int t1=sx(a>>32);u32 t2=r4;r4=wrap(r4,(int)n4,0xf);a=((i64)y0<<32);Y[toy(t2)]=t1;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);r4=wrap(r4,-1,0xf);b=((i64)y1<<32);x1=t2;y1=t3;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=wrap(r4,-1,0xf);fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x0=t2;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;a=(i64)(t2)<<32;}
{r4=wrap(r4,-1,0xf);}
{{i64 s=a;int n=18;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)32<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{int t1=lim(b);{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;X[tox(r4)]=t1;}
if((fz<0)==fv){a=((i64)x0<<32);}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=wrap(r4,-1,0xf);{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;y0=t2;}
{b=0;fz=fe=0;fv=0;n4=(2)&0xffffff;}
goto L2afa;
L2ae1:;{b=0;fz=fe=0;fv=0;y1=-3407872;}
{int t1=Y[aty(r7)];fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;y0=t1;}
{a=(i64)clb(a)<<32;fz=a;fv=0;}
{fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a;set1(b,6);}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{{u64 q=b;fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;n4=(6)&0xffffff;}
if((fz<0)==fv){a=b;}
{set1(b,1);}
{int t1=sx(a>>32);a=b;x0=t1;}
{{u32 s=(a>>32)&0xffffff;int n=(x0&63);fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;}
{set1(b,128);}
{int t1=sx(a>>32);u32 t2=r4;r4=wrap(r4,(int)n4,0xf);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;Y[toy(t2)]=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=wrap(r4,-1,0xf);{u64 q=a;fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=t2;}
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{r4=wrap(r4,-1,0xf);{u32 s=(b>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{int t1=sx(a>>32);a=((i64)y0<<32);X[tox(r4)]=t1;}
{{i64 s=a;int n=18;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)32<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;y0=10828;}
if((fz<0)==fv){a=((i64)x0<<32);}
{int t1=y0;u32 t2=r4;{u32&r=t2;r=wrap(r,-0xb,0xf);}X[tox(t2)]=t1;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=wrap(r4,-1,0xf);{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;y0=t2;}
{n4=(2)&0xffffff;}
L2afa:;{int t1=y0;{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r0=(t1)&0xffffff;}
{int t1=sx(a>>8);a=0;fz=fe=0;fv=0;x0=t1;}
{int t1=sx(b>>32);u32 t2=r4;r4=wrap(r4,(int)n4,0xf);set1(a,~(int)(a>>32));fz=sx(a>>32);fv=0;X[tox(t2)]=t1;}
{bool c=(X[0x6]>>9&1);if(c)goto L2b22;}
{u32 t1=r0;{u32&r=t1;r=wrap(r,0xfe,0xf);}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{int t1=x0;u32 t2=r4;r4=wrap(r4,1,0xf);{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;Y[toy(t2)]=t1;}
if(fz==0)goto L2b15;
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;n0=(256)&0xffffff;}
if(fz==0)goto L2b23;
{u32 t1=r0;{u32&r=t1;r=wrap(r,0x1fe,0xf);}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;b=(i64)(0)<<32;}
if(fz==0)goto L2b2b;
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0){i64 z=fz,e=fe;int v=fv,c=fc;set1(b,~(int)(b>>32));fz=sx(b>>32);fv=0; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r4;int t2=X[atx(t1)];r4=wrap(r4,-1,0xf);a=(i64)(t2)<<32;}
L2b0f:;{{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;y0=16640;}
{int t1=lim(b);Y[toy(r4)]=t1;}
{int t1=sx(a>>32);y1=t1;}
goto L1853;
L2b15:;{u32 t1=r0;{u32&r=t1;r=wrap(r,0x1fe,0xf);}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;n0=(256)&0xffffff;}
if(fz==0)goto L2b22;
{a=((i64)x1<<32);}
{{u64 q=((i64)63<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0)goto L2b22;
{r0=wrap(r0,(int)n0,0xf);}
{u32 t1=r4;int t2=X[atx(t1)];r4=wrap(r4,-1,0xf);b=0;fz=fe=0;fv=0;a=(i64)(t2)<<32;}
{{u64 q=((i64)1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
goto L2b0f;
L2b22:;SPILL;return;
L2b23:;{u32 t1=r0;{u32&r=t1;r=wrap(r,0x1fe,0xf);}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;a=(i64)(4194304)<<32;}
if(fz!=0)goto L2b2e;
{r4=wrap(r4,-1,0xf);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{int t1=lim(a);Y[toy(r4)]=t1;}
SPILL;return;
L2b2b:;{u32 t1=r4;int t2=X[atx(t1)];r4=wrap(r4,-1,0xf);set1(b,~(int)(b>>32));fz=sx(b>>32);fv=0;a=(i64)(t2)<<32;}
{{u64 q=((i64)1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
goto L2b0f;
L2b2e:;{r0=wrap(r0,(int)n0,0xf);}
{u32 t1=r4;int t2=X[atx(t1)];r4=wrap(r4,-1,0xf);b=0;fz=fe=0;fv=0;a=(i64)(t2)<<32;}
goto L2b0f;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n1=n1;S.n4=n4;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n1=S.n1;n4=S.n4;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a81_9(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n1=S.n1;u32 n4=S.n4;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
goto L2a81;
L1853:;SPILL;S.flash(0x210,0);return;
L2a81:;{y0=10815;}
goto L2a86;
L2a86:;{n4=(6)&0xffffff;}
{set1(a,64);}
{{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x0=10871;}
{{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=10933;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r-0x7)&0xffffff;}X[tox(t2)]=t1;}
{int t1=y0;u32 t2=r4;{u32&r=t2;r=(r-0x6)&0xffffff;}X[tox(t2)]=t1;}
{int t1=x1;u32 t2=r3;{u32&r=t2;r=modu(r,-sx(0x2),0x17);}X[tox(t2)]=t1;}
{int t1=sx(a>>32);u32 t2=r4;{u32&r=t2;r=(r+0x3)&0xffffff;}Y[toy(t2)]=t1;}
{int t1=Y[0x3a];b=(i64)(t1)<<32;}
{int t1=Y[0x3b];x0=t1;}
{int v=sx(r7);fc=v>>3&1;}
if(fc){b=((i64)x0<<32);}
{{i64 s=b;int n=16;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{u32 t1=r4;{u32&r=t1;r=(r+n4)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;a=(i64)(4608)<<32;}
{if(a>=b){b=a;fc=0;}else fc=1;x0=12224;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz!=0&&(fz<0)==fv)){b=((i64)x0<<32);}
{int t1=sx(b>>32);u32 t2=r4;{u32&r=t2;r=(r+n4)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r5;{u32&r=t1;r=(r+0x10)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{u32 t1=r5;{u32&r=t1;r=(r+0x11)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=lim(b);a=((i64)x0<<32);x1=t1;}
{set1(b,(int)(b>>32)|(x0));fz=sx(b>>32);fv=0;y0=512;}
{set1(b,(int)(b>>32)^(x0));fz=sx(b>>32);fv=0;}
{bool c=(sx(b>>32)>>9&1)==0;if(c)goto L2aa9;}
{{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{{u64 q=((i64)y0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
goto L2aac;
L2aa9:;{b=a;}
{{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{int t1=sx(b>>32);u32 t2=r5;{u32&r=t2;r=(r+0x11)&0xffffff;}X[tox(t2)]=t1;}
L2aac:;{b=((i64)x1<<32);x0=0;}
{int t1=sx(a>>32);{u64 q=((i64)y0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;r2=(t1)&0xffffff;}
{int t1=sx(a>>32);u32 t2=r4;{u32&r=t2;r=(r+0x4)&0xffffff;}Y[toy(t2)]=t1;}
{int t1=sx(b>>32);u32 t2=r5;{u32&r=t2;r=(r+0x10)&0xffffff;}X[tox(t2)]=t1;}
{int t1=y0;u32 t2=r2;{u32&r=t2;r=agu(r,sx(0xfe),m2);}Y[toy(t2)]=t1;}
{int t1=y0;u32 t2=r2;{u32&r=t2;r=agu(r,sx(0x1fe),m2);}Y[toy(t2)]=t1;}
{int t1=x0;X[tox(r4)]=t1;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;a=(i64)(t2)<<32;}
{{i64 s=a;int n=16;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)2807<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;b=(i64)(t2)<<32;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r1=(t1)&0xffffff;}
{{i64 s=b;int n=16;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{u64 q=((i64)5236<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+1)&0xffffff;{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;x1=t2;}
{int t1=sx(b>>32);b=0;fz=fe=0;fv=0;r2=(t1)&0xffffff;}
{int t1=sx(a>>8);a=((i64)x1<<32);x0=t1;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r1;int t4=Y[aty(t3)];r4=(r4+1)&0xffffff;r1=(r1+n1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;b=(i64)(t2)<<32;y1=t4;}
{int t1=Y[aty(r2)];fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;y1=t1;}
{int t1=y1;u32 t2=r4;{u32&r=t2;r=(r+0x6)&0xffffff;}Y[toy(t2)]=t1;}
{int t1=lim(a);int t2=lim(a);u32 t3=r4;r4=(r4-1)&0xffffff;x0=t1;Y[toy(t3)]=t2;}
{y1=163840;}
{{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;n4=(7)&0xffffff;}
if((fz!=0&&(fz<0)==fv))goto L2ae1;
{u32 t1=r4;{u32&r=t1;r=(r+n4)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{{i64 s=b;int n=3;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{{u64 q=b;fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz!=0&&(fz<0)==fv))goto L2ae1;
{{u64 q=((i64)y1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;y1=65536;}
{{i64 s=a;int n=6;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{a=0;fz=fe=0;fv=0;x1=11057;}
{int t1=lim(b);x0=t1;}
{b=((i64)x0*x0<<9);fv=0;fz=fe=b;set1(a,64);}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=(r-0x7)&0xffffff;}X[tox(t2)]=t1;}
{int t1=sx(a>>32);u32 t2=r4;r4=(r4+n4)&0xffffff;a=((i64)y0<<32);Y[toy(t2)]=t1;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);r4=(r4-1)&0xffffff;b=((i64)y1<<32);x1=t2;y1=t3;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x0=t2;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;a=(i64)(t2)<<32;}
{r4=(r4-1)&0xffffff;}
{{i64 s=a;int n=18;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)32<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{int t1=lim(b);{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;X[tox(r4)]=t1;}
if((fz<0)==fv){a=((i64)x0<<32);}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4-1)&0xffffff;{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;y0=t2;}
{b=0;fz=fe=0;fv=0;n4=(2)&0xffffff;}
goto L2afa;
L2ae1:;{b=0;fz=fe=0;fv=0;y1=-3407872;}
{int t1=Y[aty(r7)];fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;y0=t1;}
{a=(i64)clb(a)<<32;fz=a;fv=0;}
{fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a;set1(b,6);}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{{u64 q=b;fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;n4=(6)&0xffffff;}
if((fz<0)==fv){a=b;}
{set1(b,1);}
{int t1=sx(a>>32);a=b;x0=t1;}
{{u32 s=(a>>32)&0xffffff;int n=(x0&63);fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;}
{set1(b,128);}
{int t1=sx(a>>32);u32 t2=r4;r4=(r4+n4)&0xffffff;{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;Y[toy(t2)]=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4-1)&0xffffff;{u64 q=a;fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=t2;}
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{r4=(r4-1)&0xffffff;{u32 s=(b>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{int t1=sx(a>>32);a=((i64)y0<<32);X[tox(r4)]=t1;}
{{i64 s=a;int n=18;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)32<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;y0=10828;}
if((fz<0)==fv){a=((i64)x0<<32);}
{int t1=y0;u32 t2=r4;{u32&r=t2;r=(r-0xb)&0xffffff;}X[tox(t2)]=t1;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4-1)&0xffffff;{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;y0=t2;}
{n4=(2)&0xffffff;}
L2afa:;{int t1=y0;{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r0=(t1)&0xffffff;}
{int t1=sx(a>>8);a=0;fz=fe=0;fv=0;x0=t1;}
{int t1=sx(b>>32);u32 t2=r4;r4=(r4+n4)&0xffffff;set1(a,~(int)(a>>32));fz=sx(a>>32);fv=0;X[tox(t2)]=t1;}
{bool c=(X[0x6]>>9&1);if(c)goto L2b22;}
{u32 t1=r0;{u32&r=t1;r=(r+0xfe)&0xffffff;}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{int t1=x0;u32 t2=r4;r4=(r4+1)&0xffffff;{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;Y[toy(t2)]=t1;}
if(fz==0)goto L2b15;
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;n0=(256)&0xffffff;}
if(fz==0)goto L2b23;
{u32 t1=r0;{u32&r=t1;r=(r+0x1fe)&0xffffff;}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;b=(i64)(0)<<32;}
if(fz==0)goto L2b2b;
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0){i64 z=fz,e=fe;int v=fv,c=fc;set1(b,~(int)(b>>32));fz=sx(b>>32);fv=0; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4-1)&0xffffff;a=(i64)(t2)<<32;}
L2b0f:;{{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;y0=16640;}
{int t1=lim(b);Y[toy(r4)]=t1;}
{int t1=sx(a>>32);y1=t1;}
goto L1853;
L2b15:;{u32 t1=r0;{u32&r=t1;r=(r+0x1fe)&0xffffff;}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;n0=(256)&0xffffff;}
if(fz==0)goto L2b22;
{a=((i64)x1<<32);}
{{u64 q=((i64)63<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0)goto L2b22;
{r0=(r0+n0)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4-1)&0xffffff;b=0;fz=fe=0;fv=0;a=(i64)(t2)<<32;}
{{u64 q=((i64)1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
goto L2b0f;
L2b22:;SPILL;return;
L2b23:;{u32 t1=r0;{u32&r=t1;r=(r+0x1fe)&0xffffff;}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;a=(i64)(4194304)<<32;}
if(fz!=0)goto L2b2e;
{r4=(r4-1)&0xffffff;{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{int t1=lim(a);Y[toy(r4)]=t1;}
SPILL;return;
L2b2b:;{u32 t1=r4;int t2=X[atx(t1)];r4=(r4-1)&0xffffff;set1(b,~(int)(b>>32));fz=sx(b>>32);fv=0;a=(i64)(t2)<<32;}
{{u64 q=((i64)1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
goto L2b0f;
L2b2e:;{r0=(r0+n0)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4-1)&0xffffff;b=0;fz=fe=0;fv=0;a=(i64)(t2)<<32;}
goto L2b0f;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n1=n1;S.n4=n4;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n1=S.n1;n4=S.n4;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a81_10(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n1=S.n1;u32 n4=S.n4;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
goto L2a81;
L1853:;SPILL;S.flash(0x210,0);return;
L2a81:;{y0=10815;}
goto L2a86;
L2a86:;{n4=(6)&0xffffff;}
{set1(a,64);}
{{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x0=10871;}
{{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=10933;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r-0x7)&0xffffff;}X[tox(t2)]=t1;}
{int t1=y0;u32 t2=r4;{u32&r=t2;r=(r-0x6)&0xffffff;}X[tox(t2)]=t1;}
{int t1=x1;u32 t2=r3;{u32&r=t2;r=wrap(r,-0x2,0xf);}X[tox(t2)]=t1;}
{int t1=sx(a>>32);u32 t2=r4;{u32&r=t2;r=(r+0x3)&0xffffff;}Y[toy(t2)]=t1;}
{int t1=Y[0x3a];b=(i64)(t1)<<32;}
{int t1=Y[0x3b];x0=t1;}
{int v=sx(r7);fc=v>>3&1;}
if(fc){b=((i64)x0<<32);}
{{i64 s=b;int n=16;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{u32 t1=r4;{u32&r=t1;r=(r+n4)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;a=(i64)(4608)<<32;}
{if(a>=b){b=a;fc=0;}else fc=1;x0=12224;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz!=0&&(fz<0)==fv)){b=((i64)x0<<32);}
{int t1=sx(b>>32);u32 t2=r4;{u32&r=t2;r=(r+n4)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r5;{u32&r=t1;r=(r+0x10)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{u32 t1=r5;{u32&r=t1;r=(r+0x11)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=lim(b);a=((i64)x0<<32);x1=t1;}
{set1(b,(int)(b>>32)|(x0));fz=sx(b>>32);fv=0;y0=512;}
{set1(b,(int)(b>>32)^(x0));fz=sx(b>>32);fv=0;}
{bool c=(sx(b>>32)>>9&1)==0;if(c)goto L2aa9;}
{{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{{u64 q=((i64)y0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
goto L2aac;
L2aa9:;{b=a;}
{{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{int t1=sx(b>>32);u32 t2=r5;{u32&r=t2;r=(r+0x11)&0xffffff;}X[tox(t2)]=t1;}
L2aac:;{b=((i64)x1<<32);x0=0;}
{int t1=sx(a>>32);{u64 q=((i64)y0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;r2=(t1)&0xffffff;}
{int t1=sx(a>>32);u32 t2=r4;{u32&r=t2;r=(r+0x4)&0xffffff;}Y[toy(t2)]=t1;}
{int t1=sx(b>>32);u32 t2=r5;{u32&r=t2;r=(r+0x10)&0xffffff;}X[tox(t2)]=t1;}
{int t1=y0;u32 t2=r2;{u32&r=t2;r=agu(r,sx(0xfe),m2);}Y[toy(t2)]=t1;}
{int t1=y0;u32 t2=r2;{u32&r=t2;r=agu(r,sx(0x1fe),m2);}Y[toy(t2)]=t1;}
{int t1=x0;X[tox(r4)]=t1;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;a=(i64)(t2)<<32;}
{{i64 s=a;int n=16;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)2807<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;b=(i64)(t2)<<32;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r1=(t1)&0xffffff;}
{{i64 s=b;int n=16;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{u64 q=((i64)5236<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+1)&0xffffff;{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;x1=t2;}
{int t1=sx(b>>32);b=0;fz=fe=0;fv=0;r2=(t1)&0xffffff;}
{int t1=sx(a>>8);a=((i64)x1<<32);x0=t1;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r1;int t4=Y[aty(t3)];r4=(r4+1)&0xffffff;r1=(r1+n1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;b=(i64)(t2)<<32;y1=t4;}
{int t1=Y[aty(r2)];fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;y1=t1;}
{int t1=y1;u32 t2=r4;{u32&r=t2;r=(r+0x6)&0xffffff;}Y[toy(t2)]=t1;}
{int t1=lim(a);int t2=lim(a);u32 t3=r4;r4=(r4-1)&0xffffff;x0=t1;Y[toy(t3)]=t2;}
{y1=163840;}
{{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;n4=(7)&0xffffff;}
if((fz!=0&&(fz<0)==fv))goto L2ae1;
{u32 t1=r4;{u32&r=t1;r=(r+n4)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{{i64 s=b;int n=3;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{{u64 q=b;fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz!=0&&(fz<0)==fv))goto L2ae1;
{{u64 q=((i64)y1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;y1=65536;}
{{i64 s=a;int n=6;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{a=0;fz=fe=0;fv=0;x1=11057;}
{int t1=lim(b);x0=t1;}
{b=((i64)x0*x0<<9);fv=0;fz=fe=b;set1(a,64);}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=(r-0x7)&0xffffff;}X[tox(t2)]=t1;}
{int t1=sx(a>>32);u32 t2=r4;r4=(r4+n4)&0xffffff;a=((i64)y0<<32);Y[toy(t2)]=t1;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);r4=(r4-1)&0xffffff;b=((i64)y1<<32);x1=t2;y1=t3;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x0=t2;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;a=(i64)(t2)<<32;}
{r4=(r4-1)&0xffffff;}
{{i64 s=a;int n=18;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)32<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{int t1=lim(b);{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;X[tox(r4)]=t1;}
if((fz<0)==fv){a=((i64)x0<<32);}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4-1)&0xffffff;{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;y0=t2;}
{b=0;fz=fe=0;fv=0;n4=(2)&0xffffff;}
goto L2afa;
L2ae1:;{b=0;fz=fe=0;fv=0;y1=-3407872;}
{int t1=Y[aty(r7)];fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;y0=t1;}
{a=(i64)clb(a)<<32;fz=a;fv=0;}
{fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a;set1(b,6);}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{{u64 q=b;fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;n4=(6)&0xffffff;}
if((fz<0)==fv){a=b;}
{set1(b,1);}
{int t1=sx(a>>32);a=b;x0=t1;}
{{u32 s=(a>>32)&0xffffff;int n=(x0&63);fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;}
{set1(b,128);}
{int t1=sx(a>>32);u32 t2=r4;r4=(r4+n4)&0xffffff;{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;Y[toy(t2)]=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4-1)&0xffffff;{u64 q=a;fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=t2;}
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{r4=(r4-1)&0xffffff;{u32 s=(b>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{int t1=sx(a>>32);a=((i64)y0<<32);X[tox(r4)]=t1;}
{{i64 s=a;int n=18;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)32<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;y0=10828;}
if((fz<0)==fv){a=((i64)x0<<32);}
{int t1=y0;u32 t2=r4;{u32&r=t2;r=(r-0xb)&0xffffff;}X[tox(t2)]=t1;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4-1)&0xffffff;{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;y0=t2;}
{n4=(2)&0xffffff;}
L2afa:;{int t1=y0;{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r0=(t1)&0xffffff;}
{int t1=sx(a>>8);a=0;fz=fe=0;fv=0;x0=t1;}
{int t1=sx(b>>32);u32 t2=r4;r4=(r4+n4)&0xffffff;set1(a,~(int)(a>>32));fz=sx(a>>32);fv=0;X[tox(t2)]=t1;}
{bool c=(X[0x6]>>9&1);if(c)goto L2b22;}
{u32 t1=r0;{u32&r=t1;r=(r+0xfe)&0xffffff;}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{int t1=x0;u32 t2=r4;r4=(r4+1)&0xffffff;{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;Y[toy(t2)]=t1;}
if(fz==0)goto L2b15;
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;n0=(256)&0xffffff;}
if(fz==0)goto L2b23;
{u32 t1=r0;{u32&r=t1;r=(r+0x1fe)&0xffffff;}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;b=(i64)(0)<<32;}
if(fz==0)goto L2b2b;
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0){i64 z=fz,e=fe;int v=fv,c=fc;set1(b,~(int)(b>>32));fz=sx(b>>32);fv=0; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4-1)&0xffffff;a=(i64)(t2)<<32;}
L2b0f:;{{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;y0=16640;}
{int t1=lim(b);Y[toy(r4)]=t1;}
{int t1=sx(a>>32);y1=t1;}
goto L1853;
L2b15:;{u32 t1=r0;{u32&r=t1;r=(r+0x1fe)&0xffffff;}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;n0=(256)&0xffffff;}
if(fz==0)goto L2b22;
{a=((i64)x1<<32);}
{{u64 q=((i64)63<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0)goto L2b22;
{r0=(r0+n0)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4-1)&0xffffff;b=0;fz=fe=0;fv=0;a=(i64)(t2)<<32;}
{{u64 q=((i64)1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
goto L2b0f;
L2b22:;SPILL;return;
L2b23:;{u32 t1=r0;{u32&r=t1;r=(r+0x1fe)&0xffffff;}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;a=(i64)(4194304)<<32;}
if(fz!=0)goto L2b2e;
{r4=(r4-1)&0xffffff;{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{int t1=lim(a);Y[toy(r4)]=t1;}
SPILL;return;
L2b2b:;{u32 t1=r4;int t2=X[atx(t1)];r4=(r4-1)&0xffffff;set1(b,~(int)(b>>32));fz=sx(b>>32);fv=0;a=(i64)(t2)<<32;}
{{u64 q=((i64)1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
goto L2b0f;
L2b2e:;{r0=(r0+n0)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4-1)&0xffffff;b=0;fz=fe=0;fv=0;a=(i64)(t2)<<32;}
goto L2b0f;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n1=n1;S.n4=n4;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n1=S.n1;n4=S.n4;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a81_11(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n1=S.n1;u32 n4=S.n4;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
goto L2a81;
L1853:;SPILL;S.flash(0x210,0);return;
L2a81:;{y0=10815;}
goto L2a86;
L2a86:;{n4=(6)&0xffffff;}
{set1(a,64);}
{{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x0=10871;}
{{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=10933;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=modu(r,-sx(0x7),0x17);}X[tox(t2)]=t1;}
{int t1=y0;u32 t2=r4;{u32&r=t2;r=modu(r,-sx(0x6),0x17);}X[tox(t2)]=t1;}
{int t1=x1;u32 t2=r3;{u32&r=t2;r=wrap(r,-0x2,0xf);}X[tox(t2)]=t1;}
{int t1=sx(a>>32);u32 t2=r4;{u32&r=t2;r=modu(r,sx(0x3),0x17);}Y[toy(t2)]=t1;}
{int t1=Y[0x3a];b=(i64)(t1)<<32;}
{int t1=Y[0x3b];x0=t1;}
{int v=sx(r7);fc=v>>3&1;}
if(fc){b=((i64)x0<<32);}
{{i64 s=b;int n=16;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{u32 t1=r4;{u32&r=t1;r=modu(r,sx(n4),0x17);}int t2=X[atx(t1)];x0=t2;}
{{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;a=(i64)(4608)<<32;}
{if(a>=b){b=a;fc=0;}else fc=1;x0=12224;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz!=0&&(fz<0)==fv)){b=((i64)x0<<32);}
{int t1=sx(b>>32);u32 t2=r4;{u32&r=t2;r=modu(r,sx(n4),0x17);}X[tox(t2)]=t1;}
{u32 t1=r5;{u32&r=t1;r=(r+0x10)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{u32 t1=r5;{u32&r=t1;r=(r+0x11)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=lim(b);a=((i64)x0<<32);x1=t1;}
{set1(b,(int)(b>>32)|(x0));fz=sx(b>>32);fv=0;y0=512;}
{set1(b,(int)(b>>32)^(x0));fz=sx(b>>32);fv=0;}
{bool c=(sx(b>>32)>>9&1)==0;if(c)goto L2aa9;}
{{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{{u64 q=((i64)y0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
goto L2aac;
L2aa9:;{b=a;}
{{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{int t1=sx(b>>32);u32 t2=r5;{u32&r=t2;r=(r+0x11)&0xffffff;}X[tox(t2)]=t1;}
L2aac:;{b=((i64)x1<<32);x0=0;}
{int t1=sx(a>>32);{u64 q=((i64)y0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;r2=(t1)&0xffffff;}
{int t1=sx(a>>32);u32 t2=r4;{u32&r=t2;r=modu(r,sx(0x4),0x17);}Y[toy(t2)]=t1;}
{int t1=sx(b>>32);u32 t2=r5;{u32&r=t2;r=(r+0x10)&0xffffff;}X[tox(t2)]=t1;}
{int t1=y0;u32 t2=r2;{u32&r=t2;r=agu(r,sx(0xfe),m2);}Y[toy(t2)]=t1;}
{int t1=y0;u32 t2=r2;{u32&r=t2;r=agu(r,sx(0x1fe),m2);}Y[toy(t2)]=t1;}
{int t1=x0;X[tox(r4)]=t1;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=wrap(r7,1,0x1f);a=(i64)(t2)<<32;}
{{i64 s=a;int n=16;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)2807<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=wrap(r7,1,0x1f);b=(i64)(t2)<<32;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r1=(t1)&0xffffff;}
{{i64 s=b;int n=16;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{u64 q=((i64)5236<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+1)&0xffffff;{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;x1=t2;}
{int t1=sx(b>>32);b=0;fz=fe=0;fv=0;r2=(t1)&0xffffff;}
{int t1=sx(a>>8);a=((i64)x1<<32);x0=t1;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r1;int t4=Y[aty(t3)];r4=modu(r4,sx(1),0x17);r1=(r1+n1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;b=(i64)(t2)<<32;y1=t4;}
{int t1=Y[aty(r2)];fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;y1=t1;}
{int t1=y1;u32 t2=r4;{u32&r=t2;r=modu(r,sx(0x6),0x17);}Y[toy(t2)]=t1;}
{int t1=lim(a);int t2=lim(a);u32 t3=r4;r4=modu(r4,-sx(1),0x17);x0=t1;Y[toy(t3)]=t2;}
{y1=163840;}
{{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;n4=(7)&0xffffff;}
if((fz!=0&&(fz<0)==fv))goto L2ae1;
{u32 t1=r4;{u32&r=t1;r=modu(r,sx(n4),0x17);}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{{i64 s=b;int n=3;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{{u64 q=b;fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz!=0&&(fz<0)==fv))goto L2ae1;
{{u64 q=((i64)y1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;y1=65536;}
{{i64 s=a;int n=6;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{a=0;fz=fe=0;fv=0;x1=11057;}
{int t1=lim(b);x0=t1;}
{b=((i64)x0*x0<<9);fv=0;fz=fe=b;set1(a,64);}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=modu(r,-sx(0x7),0x17);}X[tox(t2)]=t1;}
{int t1=sx(a>>32);u32 t2=r4;r4=modu(r4,sx(n4),0x17);a=((i64)y0<<32);Y[toy(t2)]=t1;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);r4=modu(r4,-sx(1),0x17);b=((i64)y1<<32);x1=t2;y1=t3;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=modu(r4,-sx(1),0x17);fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x0=t2;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=wrap(r7,1,0x1f);a=(i64)(t2)<<32;}
{r4=modu(r4,-sx(1),0x17);}
{{i64 s=a;int n=18;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)32<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{int t1=lim(b);{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;X[tox(r4)]=t1;}
if((fz<0)==fv){a=((i64)x0<<32);}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=modu(r4,-sx(1),0x17);{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;y0=t2;}
{b=0;fz=fe=0;fv=0;n4=(2)&0xffffff;}
goto L2afa;
L2ae1:;{b=0;fz=fe=0;fv=0;y1=-3407872;}
{int t1=Y[aty(r7)];fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;y0=t1;}
{a=(i64)clb(a)<<32;fz=a;fv=0;}
{fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a;set1(b,6);}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{{u64 q=b;fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;n4=(6)&0xffffff;}
if((fz<0)==fv){a=b;}
{set1(b,1);}
{int t1=sx(a>>32);a=b;x0=t1;}
{{u32 s=(a>>32)&0xffffff;int n=(x0&63);fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;}
{set1(b,128);}
{int t1=sx(a>>32);u32 t2=r4;r4=modu(r4,sx(n4),0x17);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;Y[toy(t2)]=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=modu(r4,-sx(1),0x17);{u64 q=a;fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=t2;}
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{r4=modu(r4,-sx(1),0x17);{u32 s=(b>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{int t1=sx(a>>32);a=((i64)y0<<32);X[tox(r4)]=t1;}
{{i64 s=a;int n=18;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)32<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;y0=10828;}
if((fz<0)==fv){a=((i64)x0<<32);}
{int t1=y0;u32 t2=r4;{u32&r=t2;r=modu(r,-sx(0xb),0x17);}X[tox(t2)]=t1;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=modu(r4,-sx(1),0x17);{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;y0=t2;}
{n4=(2)&0xffffff;}
L2afa:;{int t1=y0;{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r0=(t1)&0xffffff;}
{int t1=sx(a>>8);a=0;fz=fe=0;fv=0;x0=t1;}
{int t1=sx(b>>32);u32 t2=r4;r4=modu(r4,sx(n4),0x17);set1(a,~(int)(a>>32));fz=sx(a>>32);fv=0;X[tox(t2)]=t1;}
{bool c=(X[0x6]>>9&1);if(c)goto L2b22;}
{u32 t1=r0;{u32&r=t1;r=modu(r,sx(0xfe),0x17);}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{int t1=x0;u32 t2=r4;r4=modu(r4,sx(1),0x17);{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;Y[toy(t2)]=t1;}
if(fz==0)goto L2b15;
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;n0=(256)&0xffffff;}
if(fz==0)goto L2b23;
{u32 t1=r0;{u32&r=t1;r=modu(r,sx(0x1fe),0x17);}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;b=(i64)(0)<<32;}
if(fz==0)goto L2b2b;
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0){i64 z=fz,e=fe;int v=fv,c=fc;set1(b,~(int)(b>>32));fz=sx(b>>32);fv=0; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r4;int t2=X[atx(t1)];r4=modu(r4,-sx(1),0x17);a=(i64)(t2)<<32;}
L2b0f:;{{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;y0=16640;}
{int t1=lim(b);Y[toy(r4)]=t1;}
{int t1=sx(a>>32);y1=t1;}
goto L1853;
L2b15:;{u32 t1=r0;{u32&r=t1;r=modu(r,sx(0x1fe),0x17);}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;n0=(256)&0xffffff;}
if(fz==0)goto L2b22;
{a=((i64)x1<<32);}
{{u64 q=((i64)63<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0)goto L2b22;
{r0=modu(r0,sx(n0),0x17);}
{u32 t1=r4;int t2=X[atx(t1)];r4=modu(r4,-sx(1),0x17);b=0;fz=fe=0;fv=0;a=(i64)(t2)<<32;}
{{u64 q=((i64)1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
goto L2b0f;
L2b22:;SPILL;return;
L2b23:;{u32 t1=r0;{u32&r=t1;r=modu(r,sx(0x1fe),0x17);}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;a=(i64)(4194304)<<32;}
if(fz!=0)goto L2b2e;
{r4=modu(r4,-sx(1),0x17);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{int t1=lim(a);Y[toy(r4)]=t1;}
SPILL;return;
L2b2b:;{u32 t1=r4;int t2=X[atx(t1)];r4=modu(r4,-sx(1),0x17);set1(b,~(int)(b>>32));fz=sx(b>>32);fv=0;a=(i64)(t2)<<32;}
{{u64 q=((i64)1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
goto L2b0f;
L2b2e:;{r0=modu(r0,sx(n0),0x17);}
{u32 t1=r4;int t2=X[atx(t1)];r4=modu(r4,-sx(1),0x17);b=0;fz=fe=0;fv=0;a=(i64)(t2)<<32;}
goto L2b0f;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n1=n1;S.n4=n4;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n1=S.n1;n4=S.n4;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a81_12(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n1=S.n1;u32 n4=S.n4;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
goto L2a81;
L1853:;SPILL;S.flash(0x210,0);return;
L2a81:;{y0=10815;}
goto L2a86;
L2a86:;{n4=(6)&0xffffff;}
{set1(a,64);}
{{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x0=10871;}
{{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=10933;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=wrap(r,-0x7,0xf);}X[tox(t2)]=t1;}
{int t1=y0;u32 t2=r4;{u32&r=t2;r=wrap(r,-0x6,0xf);}X[tox(t2)]=t1;}
{int t1=x1;u32 t2=r3;{u32&r=t2;r=wrap(r,-0x2,0x7);}X[tox(t2)]=t1;}
{int t1=sx(a>>32);u32 t2=r4;{u32&r=t2;r=wrap(r,0x3,0xf);}Y[toy(t2)]=t1;}
{int t1=Y[0x3a];b=(i64)(t1)<<32;}
{int t1=Y[0x3b];x0=t1;}
{int v=sx(r7);fc=v>>3&1;}
if(fc){b=((i64)x0<<32);}
{{i64 s=b;int n=16;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{u32 t1=r4;{u32&r=t1;r=wrap(r,(int)n4,0xf);}int t2=X[atx(t1)];x0=t2;}
{{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;a=(i64)(4608)<<32;}
{if(a>=b){b=a;fc=0;}else fc=1;x0=12224;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz!=0&&(fz<0)==fv)){b=((i64)x0<<32);}
{int t1=sx(b>>32);u32 t2=r4;{u32&r=t2;r=wrap(r,(int)n4,0xf);}X[tox(t2)]=t1;}
{u32 t1=r5;{u32&r=t1;r=(r+0x10)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{u32 t1=r5;{u32&r=t1;r=(r+0x11)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=lim(b);a=((i64)x0<<32);x1=t1;}
{set1(b,(int)(b>>32)|(x0));fz=sx(b>>32);fv=0;y0=512;}
{set1(b,(int)(b>>32)^(x0));fz=sx(b>>32);fv=0;}
{bool c=(sx(b>>32)>>9&1)==0;if(c)goto L2aa9;}
{{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{{u64 q=((i64)y0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
goto L2aac;
L2aa9:;{b=a;}
{{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{int t1=sx(b>>32);u32 t2=r5;{u32&r=t2;r=(r+0x11)&0xffffff;}X[tox(t2)]=t1;}
L2aac:;{b=((i64)x1<<32);x0=0;}
{int t1=sx(a>>32);{u64 q=((i64)y0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;r2=(t1)&0xffffff;}
{int t1=sx(a>>32);u32 t2=r4;{u32&r=t2;r=wrap(r,0x4,0xf);}Y[toy(t2)]=t1;}
{int t1=sx(b>>32);u32 t2=r5;{u32&r=t2;r=(r+0x10)&0xffffff;}X[tox(t2)]=t1;}
{int t1=y0;u32 t2=r2;{u32&r=t2;r=agu(r,sx(0xfe),m2);}Y[toy(t2)]=t1;}
{int t1=y0;u32 t2=r2;{u32&r=t2;r=agu(r,sx(0x1fe),m2);}Y[toy(t2)]=t1;}
{int t1=x0;X[tox(r4)]=t1;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;a=(i64)(t2)<<32;}
{{i64 s=a;int n=16;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)2807<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;b=(i64)(t2)<<32;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r1=(t1)&0xffffff;}
{{i64 s=b;int n=16;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{u64 q=((i64)5236<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+1)&0xffffff;{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;x1=t2;}
{int t1=sx(b>>32);b=0;fz=fe=0;fv=0;r2=(t1)&0xffffff;}
{int t1=sx(a>>8);a=((i64)x1<<32);x0=t1;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r1;int t4=Y[aty(t3)];r4=wrap(r4,1,0xf);r1=(r1+n1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;b=(i64)(t2)<<32;y1=t4;}
{int t1=Y[aty(r2)];fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;y1=t1;}
{int t1=y1;u32 t2=r4;{u32&r=t2;r=wrap(r,0x6,0xf);}Y[toy(t2)]=t1;}
{int t1=lim(a);int t2=lim(a);u32 t3=r4;r4=wrap(r4,-1,0xf);x0=t1;Y[toy(t3)]=t2;}
{y1=163840;}
{{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;n4=(7)&0xffffff;}
if((fz!=0&&(fz<0)==fv))goto L2ae1;
{u32 t1=r4;{u32&r=t1;r=wrap(r,(int)n4,0xf);}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{{i64 s=b;int n=3;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{{u64 q=b;fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz!=0&&(fz<0)==fv))goto L2ae1;
{{u64 q=((i64)y1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;y1=65536;}
{{i64 s=a;int n=6;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{a=0;fz=fe=0;fv=0;x1=11057;}
{int t1=lim(b);x0=t1;}
{b=((i64)x0*x0<<9);fv=0;fz=fe=b;set1(a,64);}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=wrap(r,-0x7,0xf);}X[tox(t2)]=t1;}
{int t1=sx(a>>32);u32 t2=r4;r4=wrap(r4,(int)n4,0xf);a=((i64)y0<<32);Y[toy(t2)]=t1;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);r4=wrap(r4,-1,0xf);b=((i64)y1<<32);x1=t2;y1=t3;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=wrap(r4,-1,0xf);fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x0=t2;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;a=(i64)(t2)<<32;}
{r4=wrap(r4,-1,0xf);}
{{i64 s=a;int n=18;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)32<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{int t1=lim(b);{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;X[tox(r4)]=t1;}
if((fz<0)==fv){a=((i64)x0<<32);}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=wrap(r4,-1,0xf);{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;y0=t2;}
{b=0;fz=fe=0;fv=0;n4=(2)&0xffffff;}
goto L2afa;
L2ae1:;{b=0;fz=fe=0;fv=0;y1=-3407872;}
{int t1=Y[aty(r7)];fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;y0=t1;}
{a=(i64)clb(a)<<32;fz=a;fv=0;}
{fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a;set1(b,6);}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{{u64 q=b;fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;n4=(6)&0xffffff;}
if((fz<0)==fv){a=b;}
{set1(b,1);}
{int t1=sx(a>>32);a=b;x0=t1;}
{{u32 s=(a>>32)&0xffffff;int n=(x0&63);fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;}
{set1(b,128);}
{int t1=sx(a>>32);u32 t2=r4;r4=wrap(r4,(int)n4,0xf);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;Y[toy(t2)]=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=wrap(r4,-1,0xf);{u64 q=a;fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=t2;}
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{r4=wrap(r4,-1,0xf);{u32 s=(b>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{int t1=sx(a>>32);a=((i64)y0<<32);X[tox(r4)]=t1;}
{{i64 s=a;int n=18;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)32<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;y0=10828;}
if((fz<0)==fv){a=((i64)x0<<32);}
{int t1=y0;u32 t2=r4;{u32&r=t2;r=wrap(r,-0xb,0xf);}X[tox(t2)]=t1;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=wrap(r4,-1,0xf);{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;y0=t2;}
{n4=(2)&0xffffff;}
L2afa:;{int t1=y0;{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r0=(t1)&0xffffff;}
{int t1=sx(a>>8);a=0;fz=fe=0;fv=0;x0=t1;}
{int t1=sx(b>>32);u32 t2=r4;r4=wrap(r4,(int)n4,0xf);set1(a,~(int)(a>>32));fz=sx(a>>32);fv=0;X[tox(t2)]=t1;}
{bool c=(X[0x6]>>9&1);if(c)goto L2b22;}
{u32 t1=r0;{u32&r=t1;r=wrap(r,0xfe,0xf);}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{int t1=x0;u32 t2=r4;r4=wrap(r4,1,0xf);{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;Y[toy(t2)]=t1;}
if(fz==0)goto L2b15;
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;n0=(256)&0xffffff;}
if(fz==0)goto L2b23;
{u32 t1=r0;{u32&r=t1;r=wrap(r,0x1fe,0xf);}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;b=(i64)(0)<<32;}
if(fz==0)goto L2b2b;
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0){i64 z=fz,e=fe;int v=fv,c=fc;set1(b,~(int)(b>>32));fz=sx(b>>32);fv=0; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r4;int t2=X[atx(t1)];r4=wrap(r4,-1,0xf);a=(i64)(t2)<<32;}
L2b0f:;{{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;y0=16640;}
{int t1=lim(b);Y[toy(r4)]=t1;}
{int t1=sx(a>>32);y1=t1;}
goto L1853;
L2b15:;{u32 t1=r0;{u32&r=t1;r=wrap(r,0x1fe,0xf);}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;n0=(256)&0xffffff;}
if(fz==0)goto L2b22;
{a=((i64)x1<<32);}
{{u64 q=((i64)63<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0)goto L2b22;
{r0=wrap(r0,(int)n0,0xf);}
{u32 t1=r4;int t2=X[atx(t1)];r4=wrap(r4,-1,0xf);b=0;fz=fe=0;fv=0;a=(i64)(t2)<<32;}
{{u64 q=((i64)1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
goto L2b0f;
L2b22:;SPILL;return;
L2b23:;{u32 t1=r0;{u32&r=t1;r=wrap(r,0x1fe,0xf);}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;a=(i64)(4194304)<<32;}
if(fz!=0)goto L2b2e;
{r4=wrap(r4,-1,0xf);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{int t1=lim(a);Y[toy(r4)]=t1;}
SPILL;return;
L2b2b:;{u32 t1=r4;int t2=X[atx(t1)];r4=wrap(r4,-1,0xf);set1(b,~(int)(b>>32));fz=sx(b>>32);fv=0;a=(i64)(t2)<<32;}
{{u64 q=((i64)1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
goto L2b0f;
L2b2e:;{r0=wrap(r0,(int)n0,0xf);}
{u32 t1=r4;int t2=X[atx(t1)];r4=wrap(r4,-1,0xf);b=0;fz=fe=0;fv=0;a=(i64)(t2)<<32;}
goto L2b0f;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n1=n1;S.n4=n4;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n1=S.n1;n4=S.n4;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a81_13(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n1=S.n1;u32 n4=S.n4;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
goto L2a81;
L1853:;SPILL;S.flash(0x210,0);return;
L2a81:;{y0=10815;}
goto L2a86;
L2a86:;{n4=(6)&0xffffff;}
{set1(a,64);}
{{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x0=10871;}
{{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=10933;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=wrap(r,-0x7,0x1f);}X[tox(t2)]=t1;}
{int t1=y0;u32 t2=r4;{u32&r=t2;r=wrap(r,-0x6,0x1f);}X[tox(t2)]=t1;}
{int t1=x1;u32 t2=r3;{u32&r=t2;r=modu(r,-sx(0x2),0x17);}X[tox(t2)]=t1;}
{int t1=sx(a>>32);u32 t2=r4;{u32&r=t2;r=wrap(r,0x3,0x1f);}Y[toy(t2)]=t1;}
{int t1=Y[0x3a];b=(i64)(t1)<<32;}
{int t1=Y[0x3b];x0=t1;}
{int v=sx(r7);fc=v>>3&1;}
if(fc){b=((i64)x0<<32);}
{{i64 s=b;int n=16;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{u32 t1=r4;{u32&r=t1;r=wrap(r,(int)n4,0x1f);}int t2=X[atx(t1)];x0=t2;}
{{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;a=(i64)(4608)<<32;}
{if(a>=b){b=a;fc=0;}else fc=1;x0=12224;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz!=0&&(fz<0)==fv)){b=((i64)x0<<32);}
{int t1=sx(b>>32);u32 t2=r4;{u32&r=t2;r=wrap(r,(int)n4,0x1f);}X[tox(t2)]=t1;}
{u32 t1=r5;{u32&r=t1;r=(r+0x10)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{u32 t1=r5;{u32&r=t1;r=(r+0x11)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=lim(b);a=((i64)x0<<32);x1=t1;}
{set1(b,(int)(b>>32)|(x0));fz=sx(b>>32);fv=0;y0=512;}
{set1(b,(int)(b>>32)^(x0));fz=sx(b>>32);fv=0;}
{bool c=(sx(b>>32)>>9&1)==0;if(c)goto L2aa9;}
{{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{{u64 q=((i64)y0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
goto L2aac;
L2aa9:;{b=a;}
{{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{int t1=sx(b>>32);u32 t2=r5;{u32&r=t2;r=(r+0x11)&0xffffff;}X[tox(t2)]=t1;}
L2aac:;{b=((i64)x1<<32);x0=0;}
{int t1=sx(a>>32);{u64 q=((i64)y0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;r2=(t1)&0xffffff;}
{int t1=sx(a>>32);u32 t2=r4;{u32&r=t2;r=wrap(r,0x4,0x1f);}Y[toy(t2)]=t1;}
{int t1=sx(b>>32);u32 t2=r5;{u32&r=t2;r=(r+0x10)&0xffffff;}X[tox(t2)]=t1;}
{int t1=y0;u32 t2=r2;{u32&r=t2;r=agu(r,sx(0xfe),m2);}Y[toy(t2)]=t1;}
{int t1=y0;u32 t2=r2;{u32&r=t2;r=agu(r,sx(0x1fe),m2);}Y[toy(t2)]=t1;}
{int t1=x0;X[tox(r4)]=t1;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=modu(r7,sx(1),0x2f);a=(i64)(t2)<<32;}
{{i64 s=a;int n=16;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)2807<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=modu(r7,sx(1),0x2f);b=(i64)(t2)<<32;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r1=(t1)&0xffffff;}
{{i64 s=b;int n=16;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{u64 q=((i64)5236<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+1)&0xffffff;{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;x1=t2;}
{int t1=sx(b>>32);b=0;fz=fe=0;fv=0;r2=(t1)&0xffffff;}
{int t1=sx(a>>8);a=((i64)x1<<32);x0=t1;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r1;int t4=Y[aty(t3)];r4=wrap(r4,1,0x1f);r1=(r1+n1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;b=(i64)(t2)<<32;y1=t4;}
{int t1=Y[aty(r2)];fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;y1=t1;}
{int t1=y1;u32 t2=r4;{u32&r=t2;r=wrap(r,0x6,0x1f);}Y[toy(t2)]=t1;}
{int t1=lim(a);int t2=lim(a);u32 t3=r4;r4=wrap(r4,-1,0x1f);x0=t1;Y[toy(t3)]=t2;}
{y1=163840;}
{{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;n4=(7)&0xffffff;}
if((fz!=0&&(fz<0)==fv))goto L2ae1;
{u32 t1=r4;{u32&r=t1;r=wrap(r,(int)n4,0x1f);}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{{i64 s=b;int n=3;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{{u64 q=b;fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz!=0&&(fz<0)==fv))goto L2ae1;
{{u64 q=((i64)y1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;y1=65536;}
{{i64 s=a;int n=6;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{a=0;fz=fe=0;fv=0;x1=11057;}
{int t1=lim(b);x0=t1;}
{b=((i64)x0*x0<<9);fv=0;fz=fe=b;set1(a,64);}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=wrap(r,-0x7,0x1f);}X[tox(t2)]=t1;}
{int t1=sx(a>>32);u32 t2=r4;r4=wrap(r4,(int)n4,0x1f);a=((i64)y0<<32);Y[toy(t2)]=t1;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);r4=wrap(r4,-1,0x1f);b=((i64)y1<<32);x1=t2;y1=t3;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=wrap(r4,-1,0x1f);fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x0=t2;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=modu(r7,sx(1),0x2f);a=(i64)(t2)<<32;}
{r4=wrap(r4,-1,0x1f);}
{{i64 s=a;int n=18;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)32<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{int t1=lim(b);{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;X[tox(r4)]=t1;}
if((fz<0)==fv){a=((i64)x0<<32);}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=wrap(r4,-1,0x1f);{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;y0=t2;}
{b=0;fz=fe=0;fv=0;n4=(2)&0xffffff;}
goto L2afa;
L2ae1:;{b=0;fz=fe=0;fv=0;y1=-3407872;}
{int t1=Y[aty(r7)];fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;y0=t1;}
{a=(i64)clb(a)<<32;fz=a;fv=0;}
{fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a;set1(b,6);}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{{u64 q=b;fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;n4=(6)&0xffffff;}
if((fz<0)==fv){a=b;}
{set1(b,1);}
{int t1=sx(a>>32);a=b;x0=t1;}
{{u32 s=(a>>32)&0xffffff;int n=(x0&63);fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;}
{set1(b,128);}
{int t1=sx(a>>32);u32 t2=r4;r4=wrap(r4,(int)n4,0x1f);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;Y[toy(t2)]=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=wrap(r4,-1,0x1f);{u64 q=a;fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=t2;}
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{r4=wrap(r4,-1,0x1f);{u32 s=(b>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{int t1=sx(a>>32);a=((i64)y0<<32);X[tox(r4)]=t1;}
{{i64 s=a;int n=18;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)32<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;y0=10828;}
if((fz<0)==fv){a=((i64)x0<<32);}
{int t1=y0;u32 t2=r4;{u32&r=t2;r=wrap(r,-0xb,0x1f);}X[tox(t2)]=t1;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=wrap(r4,-1,0x1f);{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;y0=t2;}
{n4=(2)&0xffffff;}
L2afa:;{int t1=y0;{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r0=(t1)&0xffffff;}
{int t1=sx(a>>8);a=0;fz=fe=0;fv=0;x0=t1;}
{int t1=sx(b>>32);u32 t2=r4;r4=wrap(r4,(int)n4,0x1f);set1(a,~(int)(a>>32));fz=sx(a>>32);fv=0;X[tox(t2)]=t1;}
{bool c=(X[0x6]>>9&1);if(c)goto L2b22;}
{u32 t1=r0;{u32&r=t1;r=wrap(r,0xfe,0x1f);}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{int t1=x0;u32 t2=r4;r4=wrap(r4,1,0x1f);{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;Y[toy(t2)]=t1;}
if(fz==0)goto L2b15;
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;n0=(256)&0xffffff;}
if(fz==0)goto L2b23;
{u32 t1=r0;{u32&r=t1;r=wrap(r,0x1fe,0x1f);}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;b=(i64)(0)<<32;}
if(fz==0)goto L2b2b;
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0){i64 z=fz,e=fe;int v=fv,c=fc;set1(b,~(int)(b>>32));fz=sx(b>>32);fv=0; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r4;int t2=X[atx(t1)];r4=wrap(r4,-1,0x1f);a=(i64)(t2)<<32;}
L2b0f:;{{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;y0=16640;}
{int t1=lim(b);Y[toy(r4)]=t1;}
{int t1=sx(a>>32);y1=t1;}
goto L1853;
L2b15:;{u32 t1=r0;{u32&r=t1;r=wrap(r,0x1fe,0x1f);}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;n0=(256)&0xffffff;}
if(fz==0)goto L2b22;
{a=((i64)x1<<32);}
{{u64 q=((i64)63<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0)goto L2b22;
{r0=wrap(r0,(int)n0,0x1f);}
{u32 t1=r4;int t2=X[atx(t1)];r4=wrap(r4,-1,0x1f);b=0;fz=fe=0;fv=0;a=(i64)(t2)<<32;}
{{u64 q=((i64)1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
goto L2b0f;
L2b22:;SPILL;return;
L2b23:;{u32 t1=r0;{u32&r=t1;r=wrap(r,0x1fe,0x1f);}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;a=(i64)(4194304)<<32;}
if(fz!=0)goto L2b2e;
{r4=wrap(r4,-1,0x1f);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{int t1=lim(a);Y[toy(r4)]=t1;}
SPILL;return;
L2b2b:;{u32 t1=r4;int t2=X[atx(t1)];r4=wrap(r4,-1,0x1f);set1(b,~(int)(b>>32));fz=sx(b>>32);fv=0;a=(i64)(t2)<<32;}
{{u64 q=((i64)1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
goto L2b0f;
L2b2e:;{r0=wrap(r0,(int)n0,0x1f);}
{u32 t1=r4;int t2=X[atx(t1)];r4=wrap(r4,-1,0x1f);b=0;fz=fe=0;fv=0;a=(i64)(t2)<<32;}
goto L2b0f;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n1=n1;S.n4=n4;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n1=S.n1;n4=S.n4;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a84(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n1=S.n1;u32 n4=S.n4;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
goto L2a84;
L1853:;SPILL;S.flash(0x210,0);return;
L2a84:;{y0=10825;}
{n4=(6)&0xffffff;}
{set1(a,64);}
{{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x0=10871;}
{{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=10933;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r-0x7)&0xffffff;}X[tox(t2)]=t1;}
{int t1=y0;u32 t2=r4;{u32&r=t2;r=(r-0x6)&0xffffff;}X[tox(t2)]=t1;}
{int t1=x1;u32 t2=r3;{u32&r=t2;r=(r-0x2)&0xffffff;}X[tox(t2)]=t1;}
{int t1=sx(a>>32);u32 t2=r4;{u32&r=t2;r=(r+0x3)&0xffffff;}Y[toy(t2)]=t1;}
{int t1=Y[0x3a];b=(i64)(t1)<<32;}
{int t1=Y[0x3b];x0=t1;}
{int v=sx(r7);fc=v>>3&1;}
if(fc){b=((i64)x0<<32);}
{{i64 s=b;int n=16;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{u32 t1=r4;{u32&r=t1;r=(r+n4)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;a=(i64)(4608)<<32;}
{if(a>=b){b=a;fc=0;}else fc=1;x0=12224;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz!=0&&(fz<0)==fv)){b=((i64)x0<<32);}
{int t1=sx(b>>32);u32 t2=r4;{u32&r=t2;r=(r+n4)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r5;{u32&r=t1;r=(r+0x10)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{u32 t1=r5;{u32&r=t1;r=(r+0x11)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=lim(b);a=((i64)x0<<32);x1=t1;}
{set1(b,(int)(b>>32)|(x0));fz=sx(b>>32);fv=0;y0=512;}
{set1(b,(int)(b>>32)^(x0));fz=sx(b>>32);fv=0;}
{bool c=(sx(b>>32)>>9&1)==0;if(c)goto L2aa9;}
{{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{{u64 q=((i64)y0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
goto L2aac;
L2aa9:;{b=a;}
{{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{int t1=sx(b>>32);u32 t2=r5;{u32&r=t2;r=(r+0x11)&0xffffff;}X[tox(t2)]=t1;}
L2aac:;{b=((i64)x1<<32);x0=0;}
{int t1=sx(a>>32);{u64 q=((i64)y0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;r2=(t1)&0xffffff;}
{int t1=sx(a>>32);u32 t2=r4;{u32&r=t2;r=(r+0x4)&0xffffff;}Y[toy(t2)]=t1;}
{int t1=sx(b>>32);u32 t2=r5;{u32&r=t2;r=(r+0x10)&0xffffff;}X[tox(t2)]=t1;}
{int t1=y0;u32 t2=r2;{u32&r=t2;r=(r+0xfe)&0xffffff;}Y[toy(t2)]=t1;}
{int t1=y0;u32 t2=r2;{u32&r=t2;r=(r+0x1fe)&0xffffff;}Y[toy(t2)]=t1;}
{int t1=x0;X[tox(r4)]=t1;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;a=(i64)(t2)<<32;}
{{i64 s=a;int n=16;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)2807<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;b=(i64)(t2)<<32;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r1=(t1)&0xffffff;}
{{i64 s=b;int n=16;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{u64 q=((i64)5236<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+1)&0xffffff;{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;x1=t2;}
{int t1=sx(b>>32);b=0;fz=fe=0;fv=0;r2=(t1)&0xffffff;}
{int t1=sx(a>>8);a=((i64)x1<<32);x0=t1;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r1;int t4=Y[aty(t3)];r4=(r4+1)&0xffffff;r1=(r1+n1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;b=(i64)(t2)<<32;y1=t4;}
{int t1=Y[aty(r2)];fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;y1=t1;}
{int t1=y1;u32 t2=r4;{u32&r=t2;r=(r+0x6)&0xffffff;}Y[toy(t2)]=t1;}
{int t1=lim(a);int t2=lim(a);u32 t3=r4;r4=(r4-1)&0xffffff;x0=t1;Y[toy(t3)]=t2;}
{y1=163840;}
{{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;n4=(7)&0xffffff;}
if((fz!=0&&(fz<0)==fv))goto L2ae1;
{u32 t1=r4;{u32&r=t1;r=(r+n4)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{{i64 s=b;int n=3;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{{u64 q=b;fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz!=0&&(fz<0)==fv))goto L2ae1;
{{u64 q=((i64)y1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;y1=65536;}
{{i64 s=a;int n=6;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{a=0;fz=fe=0;fv=0;x1=11057;}
{int t1=lim(b);x0=t1;}
{b=((i64)x0*x0<<9);fv=0;fz=fe=b;set1(a,64);}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=(r-0x7)&0xffffff;}X[tox(t2)]=t1;}
{int t1=sx(a>>32);u32 t2=r4;r4=(r4+n4)&0xffffff;a=((i64)y0<<32);Y[toy(t2)]=t1;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);r4=(r4-1)&0xffffff;b=((i64)y1<<32);x1=t2;y1=t3;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x0=t2;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;a=(i64)(t2)<<32;}
{r4=(r4-1)&0xffffff;}
{{i64 s=a;int n=18;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)32<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{int t1=lim(b);{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;X[tox(r4)]=t1;}
if((fz<0)==fv){a=((i64)x0<<32);}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4-1)&0xffffff;{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;y0=t2;}
{b=0;fz=fe=0;fv=0;n4=(2)&0xffffff;}
goto L2afa;
L2ae1:;{b=0;fz=fe=0;fv=0;y1=-3407872;}
{int t1=Y[aty(r7)];fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;y0=t1;}
{a=(i64)clb(a)<<32;fz=a;fv=0;}
{fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a;set1(b,6);}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{{u64 q=b;fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;n4=(6)&0xffffff;}
if((fz<0)==fv){a=b;}
{set1(b,1);}
{int t1=sx(a>>32);a=b;x0=t1;}
{{u32 s=(a>>32)&0xffffff;int n=(x0&63);fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;}
{set1(b,128);}
{int t1=sx(a>>32);u32 t2=r4;r4=(r4+n4)&0xffffff;{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;Y[toy(t2)]=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4-1)&0xffffff;{u64 q=a;fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=t2;}
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{r4=(r4-1)&0xffffff;{u32 s=(b>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{int t1=sx(a>>32);a=((i64)y0<<32);X[tox(r4)]=t1;}
{{i64 s=a;int n=18;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)32<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;y0=10828;}
if((fz<0)==fv){a=((i64)x0<<32);}
{int t1=y0;u32 t2=r4;{u32&r=t2;r=(r-0xb)&0xffffff;}X[tox(t2)]=t1;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4-1)&0xffffff;{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;y0=t2;}
{n4=(2)&0xffffff;}
L2afa:;{int t1=y0;{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r0=(t1)&0xffffff;}
{int t1=sx(a>>8);a=0;fz=fe=0;fv=0;x0=t1;}
{int t1=sx(b>>32);u32 t2=r4;r4=(r4+n4)&0xffffff;set1(a,~(int)(a>>32));fz=sx(a>>32);fv=0;X[tox(t2)]=t1;}
{bool c=(X[0x6]>>9&1);if(c)goto L2b22;}
{u32 t1=r0;{u32&r=t1;r=(r+0xfe)&0xffffff;}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{int t1=x0;u32 t2=r4;r4=(r4+1)&0xffffff;{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;Y[toy(t2)]=t1;}
if(fz==0)goto L2b15;
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;n0=(256)&0xffffff;}
if(fz==0)goto L2b23;
{u32 t1=r0;{u32&r=t1;r=(r+0x1fe)&0xffffff;}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;b=(i64)(0)<<32;}
if(fz==0)goto L2b2b;
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0){i64 z=fz,e=fe;int v=fv,c=fc;set1(b,~(int)(b>>32));fz=sx(b>>32);fv=0; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4-1)&0xffffff;a=(i64)(t2)<<32;}
L2b0f:;{{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;y0=16640;}
{int t1=lim(b);Y[toy(r4)]=t1;}
{int t1=sx(a>>32);y1=t1;}
goto L1853;
L2b15:;{u32 t1=r0;{u32&r=t1;r=(r+0x1fe)&0xffffff;}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;n0=(256)&0xffffff;}
if(fz==0)goto L2b22;
{a=((i64)x1<<32);}
{{u64 q=((i64)63<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0)goto L2b22;
{r0=(r0+n0)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4-1)&0xffffff;b=0;fz=fe=0;fv=0;a=(i64)(t2)<<32;}
{{u64 q=((i64)1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
goto L2b0f;
L2b22:;SPILL;return;
L2b23:;{u32 t1=r0;{u32&r=t1;r=(r+0x1fe)&0xffffff;}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;a=(i64)(4194304)<<32;}
if(fz!=0)goto L2b2e;
{r4=(r4-1)&0xffffff;{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{int t1=lim(a);Y[toy(r4)]=t1;}
SPILL;return;
L2b2b:;{u32 t1=r4;int t2=X[atx(t1)];r4=(r4-1)&0xffffff;set1(b,~(int)(b>>32));fz=sx(b>>32);fv=0;a=(i64)(t2)<<32;}
{{u64 q=((i64)1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
goto L2b0f;
L2b2e:;{r0=(r0+n0)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4-1)&0xffffff;b=0;fz=fe=0;fv=0;a=(i64)(t2)<<32;}
goto L2b0f;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n1=n1;S.n4=n4;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n1=S.n1;n4=S.n4;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a84_1(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n1=S.n1;u32 n4=S.n4;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
goto L2a84;
L1853:;SPILL;S.flash(0x210,0);return;
L2a84:;{y0=10825;}
{n4=(6)&0xffffff;}
{set1(a,64);}
{{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x0=10871;}
{{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=10933;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r-0x7)&0xffffff;}X[tox(t2)]=t1;}
{int t1=y0;u32 t2=r4;{u32&r=t2;r=(r-0x6)&0xffffff;}X[tox(t2)]=t1;}
{int t1=x1;u32 t2=r3;{u32&r=t2;r=(r-0x2)&0xffffff;}X[tox(t2)]=t1;}
{int t1=sx(a>>32);u32 t2=r4;{u32&r=t2;r=(r+0x3)&0xffffff;}Y[toy(t2)]=t1;}
{int t1=Y[0x3a];b=(i64)(t1)<<32;}
{int t1=Y[0x3b];x0=t1;}
{int v=sx(r7);fc=v>>3&1;}
if(fc){b=((i64)x0<<32);}
{{i64 s=b;int n=16;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{u32 t1=r4;{u32&r=t1;r=(r+n4)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;a=(i64)(4608)<<32;}
{if(a>=b){b=a;fc=0;}else fc=1;x0=12224;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz!=0&&(fz<0)==fv)){b=((i64)x0<<32);}
{int t1=sx(b>>32);u32 t2=r4;{u32&r=t2;r=(r+n4)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r5;{u32&r=t1;r=(r+0x10)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{u32 t1=r5;{u32&r=t1;r=(r+0x11)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=lim(b);a=((i64)x0<<32);x1=t1;}
{set1(b,(int)(b>>32)|(x0));fz=sx(b>>32);fv=0;y0=512;}
{set1(b,(int)(b>>32)^(x0));fz=sx(b>>32);fv=0;}
{bool c=(sx(b>>32)>>9&1)==0;if(c)goto L2aa9;}
{{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{{u64 q=((i64)y0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
goto L2aac;
L2aa9:;{b=a;}
{{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{int t1=sx(b>>32);u32 t2=r5;{u32&r=t2;r=(r+0x11)&0xffffff;}X[tox(t2)]=t1;}
L2aac:;{b=((i64)x1<<32);x0=0;}
{int t1=sx(a>>32);{u64 q=((i64)y0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;r2=(t1)&0xffffff;}
{int t1=sx(a>>32);u32 t2=r4;{u32&r=t2;r=(r+0x4)&0xffffff;}Y[toy(t2)]=t1;}
{int t1=sx(b>>32);u32 t2=r5;{u32&r=t2;r=(r+0x10)&0xffffff;}X[tox(t2)]=t1;}
{int t1=y0;u32 t2=r2;{u32&r=t2;r=agu(r,sx(0xfe),m2);}Y[toy(t2)]=t1;}
{int t1=y0;u32 t2=r2;{u32&r=t2;r=agu(r,sx(0x1fe),m2);}Y[toy(t2)]=t1;}
{int t1=x0;X[tox(r4)]=t1;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;a=(i64)(t2)<<32;}
{{i64 s=a;int n=16;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)2807<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;b=(i64)(t2)<<32;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r1=(t1)&0xffffff;}
{{i64 s=b;int n=16;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{u64 q=((i64)5236<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+1)&0xffffff;{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;x1=t2;}
{int t1=sx(b>>32);b=0;fz=fe=0;fv=0;r2=(t1)&0xffffff;}
{int t1=sx(a>>8);a=((i64)x1<<32);x0=t1;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r1;int t4=Y[aty(t3)];r4=(r4+1)&0xffffff;r1=(r1+n1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;b=(i64)(t2)<<32;y1=t4;}
{int t1=Y[aty(r2)];fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;y1=t1;}
{int t1=y1;u32 t2=r4;{u32&r=t2;r=(r+0x6)&0xffffff;}Y[toy(t2)]=t1;}
{int t1=lim(a);int t2=lim(a);u32 t3=r4;r4=(r4-1)&0xffffff;x0=t1;Y[toy(t3)]=t2;}
{y1=163840;}
{{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;n4=(7)&0xffffff;}
if((fz!=0&&(fz<0)==fv))goto L2ae1;
{u32 t1=r4;{u32&r=t1;r=(r+n4)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{{i64 s=b;int n=3;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{{u64 q=b;fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz!=0&&(fz<0)==fv))goto L2ae1;
{{u64 q=((i64)y1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;y1=65536;}
{{i64 s=a;int n=6;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{a=0;fz=fe=0;fv=0;x1=11057;}
{int t1=lim(b);x0=t1;}
{b=((i64)x0*x0<<9);fv=0;fz=fe=b;set1(a,64);}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=(r-0x7)&0xffffff;}X[tox(t2)]=t1;}
{int t1=sx(a>>32);u32 t2=r4;r4=(r4+n4)&0xffffff;a=((i64)y0<<32);Y[toy(t2)]=t1;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);r4=(r4-1)&0xffffff;b=((i64)y1<<32);x1=t2;y1=t3;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x0=t2;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;a=(i64)(t2)<<32;}
{r4=(r4-1)&0xffffff;}
{{i64 s=a;int n=18;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)32<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{int t1=lim(b);{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;X[tox(r4)]=t1;}
if((fz<0)==fv){a=((i64)x0<<32);}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4-1)&0xffffff;{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;y0=t2;}
{b=0;fz=fe=0;fv=0;n4=(2)&0xffffff;}
goto L2afa;
L2ae1:;{b=0;fz=fe=0;fv=0;y1=-3407872;}
{int t1=Y[aty(r7)];fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;y0=t1;}
{a=(i64)clb(a)<<32;fz=a;fv=0;}
{fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a;set1(b,6);}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{{u64 q=b;fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;n4=(6)&0xffffff;}
if((fz<0)==fv){a=b;}
{set1(b,1);}
{int t1=sx(a>>32);a=b;x0=t1;}
{{u32 s=(a>>32)&0xffffff;int n=(x0&63);fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;}
{set1(b,128);}
{int t1=sx(a>>32);u32 t2=r4;r4=(r4+n4)&0xffffff;{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;Y[toy(t2)]=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4-1)&0xffffff;{u64 q=a;fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=t2;}
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{r4=(r4-1)&0xffffff;{u32 s=(b>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{int t1=sx(a>>32);a=((i64)y0<<32);X[tox(r4)]=t1;}
{{i64 s=a;int n=18;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)32<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;y0=10828;}
if((fz<0)==fv){a=((i64)x0<<32);}
{int t1=y0;u32 t2=r4;{u32&r=t2;r=(r-0xb)&0xffffff;}X[tox(t2)]=t1;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4-1)&0xffffff;{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;y0=t2;}
{n4=(2)&0xffffff;}
L2afa:;{int t1=y0;{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r0=(t1)&0xffffff;}
{int t1=sx(a>>8);a=0;fz=fe=0;fv=0;x0=t1;}
{int t1=sx(b>>32);u32 t2=r4;r4=(r4+n4)&0xffffff;set1(a,~(int)(a>>32));fz=sx(a>>32);fv=0;X[tox(t2)]=t1;}
{bool c=(X[0x6]>>9&1);if(c)goto L2b22;}
{u32 t1=r0;{u32&r=t1;r=(r+0xfe)&0xffffff;}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{int t1=x0;u32 t2=r4;r4=(r4+1)&0xffffff;{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;Y[toy(t2)]=t1;}
if(fz==0)goto L2b15;
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;n0=(256)&0xffffff;}
if(fz==0)goto L2b23;
{u32 t1=r0;{u32&r=t1;r=(r+0x1fe)&0xffffff;}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;b=(i64)(0)<<32;}
if(fz==0)goto L2b2b;
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0){i64 z=fz,e=fe;int v=fv,c=fc;set1(b,~(int)(b>>32));fz=sx(b>>32);fv=0; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4-1)&0xffffff;a=(i64)(t2)<<32;}
L2b0f:;{{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;y0=16640;}
{int t1=lim(b);Y[toy(r4)]=t1;}
{int t1=sx(a>>32);y1=t1;}
goto L1853;
L2b15:;{u32 t1=r0;{u32&r=t1;r=(r+0x1fe)&0xffffff;}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;n0=(256)&0xffffff;}
if(fz==0)goto L2b22;
{a=((i64)x1<<32);}
{{u64 q=((i64)63<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0)goto L2b22;
{r0=(r0+n0)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4-1)&0xffffff;b=0;fz=fe=0;fv=0;a=(i64)(t2)<<32;}
{{u64 q=((i64)1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
goto L2b0f;
L2b22:;SPILL;return;
L2b23:;{u32 t1=r0;{u32&r=t1;r=(r+0x1fe)&0xffffff;}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;a=(i64)(4194304)<<32;}
if(fz!=0)goto L2b2e;
{r4=(r4-1)&0xffffff;{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{int t1=lim(a);Y[toy(r4)]=t1;}
SPILL;return;
L2b2b:;{u32 t1=r4;int t2=X[atx(t1)];r4=(r4-1)&0xffffff;set1(b,~(int)(b>>32));fz=sx(b>>32);fv=0;a=(i64)(t2)<<32;}
{{u64 q=((i64)1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
goto L2b0f;
L2b2e:;{r0=(r0+n0)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4-1)&0xffffff;b=0;fz=fe=0;fv=0;a=(i64)(t2)<<32;}
goto L2b0f;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n1=n1;S.n4=n4;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n1=S.n1;n4=S.n4;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a84_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n1=S.n1;u32 n4=S.n4;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
goto L2a84;
L1853:;SPILL;S.flash(0x210,0);return;
L2a84:;{y0=10825;}
{n4=(6)&0xffffff;}
{set1(a,64);}
{{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x0=10871;}
{{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=10933;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=modu(r,-sx(0x7),0x17);}X[tox(t2)]=t1;}
{int t1=y0;u32 t2=r4;{u32&r=t2;r=modu(r,-sx(0x6),0x17);}X[tox(t2)]=t1;}
{int t1=x1;u32 t2=r3;{u32&r=t2;r=wrap(r,-0x2,0xf);}X[tox(t2)]=t1;}
{int t1=sx(a>>32);u32 t2=r4;{u32&r=t2;r=modu(r,sx(0x3),0x17);}Y[toy(t2)]=t1;}
{int t1=Y[0x3a];b=(i64)(t1)<<32;}
{int t1=Y[0x3b];x0=t1;}
{int v=sx(r7);fc=v>>3&1;}
if(fc){b=((i64)x0<<32);}
{{i64 s=b;int n=16;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{u32 t1=r4;{u32&r=t1;r=modu(r,sx(n4),0x17);}int t2=X[atx(t1)];x0=t2;}
{{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;a=(i64)(4608)<<32;}
{if(a>=b){b=a;fc=0;}else fc=1;x0=12224;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz!=0&&(fz<0)==fv)){b=((i64)x0<<32);}
{int t1=sx(b>>32);u32 t2=r4;{u32&r=t2;r=modu(r,sx(n4),0x17);}X[tox(t2)]=t1;}
{u32 t1=r5;{u32&r=t1;r=(r+0x10)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{u32 t1=r5;{u32&r=t1;r=(r+0x11)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=lim(b);a=((i64)x0<<32);x1=t1;}
{set1(b,(int)(b>>32)|(x0));fz=sx(b>>32);fv=0;y0=512;}
{set1(b,(int)(b>>32)^(x0));fz=sx(b>>32);fv=0;}
{bool c=(sx(b>>32)>>9&1)==0;if(c)goto L2aa9;}
{{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{{u64 q=((i64)y0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
goto L2aac;
L2aa9:;{b=a;}
{{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{int t1=sx(b>>32);u32 t2=r5;{u32&r=t2;r=(r+0x11)&0xffffff;}X[tox(t2)]=t1;}
L2aac:;{b=((i64)x1<<32);x0=0;}
{int t1=sx(a>>32);{u64 q=((i64)y0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;r2=(t1)&0xffffff;}
{int t1=sx(a>>32);u32 t2=r4;{u32&r=t2;r=modu(r,sx(0x4),0x17);}Y[toy(t2)]=t1;}
{int t1=sx(b>>32);u32 t2=r5;{u32&r=t2;r=(r+0x10)&0xffffff;}X[tox(t2)]=t1;}
{int t1=y0;u32 t2=r2;{u32&r=t2;r=wrap(r,0xfe,0x7);}Y[toy(t2)]=t1;}
{int t1=y0;u32 t2=r2;{u32&r=t2;r=wrap(r,0x1fe,0x7);}Y[toy(t2)]=t1;}
{int t1=x0;X[tox(r4)]=t1;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=wrap(r7,1,0x1f);a=(i64)(t2)<<32;}
{{i64 s=a;int n=16;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)2807<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=wrap(r7,1,0x1f);b=(i64)(t2)<<32;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r1=(t1)&0xffffff;}
{{i64 s=b;int n=16;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{u64 q=((i64)5236<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+1)&0xffffff;{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;x1=t2;}
{int t1=sx(b>>32);b=0;fz=fe=0;fv=0;r2=(t1)&0xffffff;}
{int t1=sx(a>>8);a=((i64)x1<<32);x0=t1;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r1;int t4=Y[aty(t3)];r4=modu(r4,sx(1),0x17);r1=(r1+n1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;b=(i64)(t2)<<32;y1=t4;}
{int t1=Y[aty(r2)];fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;y1=t1;}
{int t1=y1;u32 t2=r4;{u32&r=t2;r=modu(r,sx(0x6),0x17);}Y[toy(t2)]=t1;}
{int t1=lim(a);int t2=lim(a);u32 t3=r4;r4=modu(r4,-sx(1),0x17);x0=t1;Y[toy(t3)]=t2;}
{y1=163840;}
{{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;n4=(7)&0xffffff;}
if((fz!=0&&(fz<0)==fv))goto L2ae1;
{u32 t1=r4;{u32&r=t1;r=modu(r,sx(n4),0x17);}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{{i64 s=b;int n=3;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{{u64 q=b;fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz!=0&&(fz<0)==fv))goto L2ae1;
{{u64 q=((i64)y1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;y1=65536;}
{{i64 s=a;int n=6;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{a=0;fz=fe=0;fv=0;x1=11057;}
{int t1=lim(b);x0=t1;}
{b=((i64)x0*x0<<9);fv=0;fz=fe=b;set1(a,64);}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=modu(r,-sx(0x7),0x17);}X[tox(t2)]=t1;}
{int t1=sx(a>>32);u32 t2=r4;r4=modu(r4,sx(n4),0x17);a=((i64)y0<<32);Y[toy(t2)]=t1;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);r4=modu(r4,-sx(1),0x17);b=((i64)y1<<32);x1=t2;y1=t3;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=modu(r4,-sx(1),0x17);fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x0=t2;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=wrap(r7,1,0x1f);a=(i64)(t2)<<32;}
{r4=modu(r4,-sx(1),0x17);}
{{i64 s=a;int n=18;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)32<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{int t1=lim(b);{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;X[tox(r4)]=t1;}
if((fz<0)==fv){a=((i64)x0<<32);}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=modu(r4,-sx(1),0x17);{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;y0=t2;}
{b=0;fz=fe=0;fv=0;n4=(2)&0xffffff;}
goto L2afa;
L2ae1:;{b=0;fz=fe=0;fv=0;y1=-3407872;}
{int t1=Y[aty(r7)];fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;y0=t1;}
{a=(i64)clb(a)<<32;fz=a;fv=0;}
{fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a;set1(b,6);}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{{u64 q=b;fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;n4=(6)&0xffffff;}
if((fz<0)==fv){a=b;}
{set1(b,1);}
{int t1=sx(a>>32);a=b;x0=t1;}
{{u32 s=(a>>32)&0xffffff;int n=(x0&63);fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;}
{set1(b,128);}
{int t1=sx(a>>32);u32 t2=r4;r4=modu(r4,sx(n4),0x17);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;Y[toy(t2)]=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=modu(r4,-sx(1),0x17);{u64 q=a;fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=t2;}
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{r4=modu(r4,-sx(1),0x17);{u32 s=(b>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{int t1=sx(a>>32);a=((i64)y0<<32);X[tox(r4)]=t1;}
{{i64 s=a;int n=18;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)32<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;y0=10828;}
if((fz<0)==fv){a=((i64)x0<<32);}
{int t1=y0;u32 t2=r4;{u32&r=t2;r=modu(r,-sx(0xb),0x17);}X[tox(t2)]=t1;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=modu(r4,-sx(1),0x17);{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;y0=t2;}
{n4=(2)&0xffffff;}
L2afa:;{int t1=y0;{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r0=(t1)&0xffffff;}
{int t1=sx(a>>8);a=0;fz=fe=0;fv=0;x0=t1;}
{int t1=sx(b>>32);u32 t2=r4;r4=modu(r4,sx(n4),0x17);set1(a,~(int)(a>>32));fz=sx(a>>32);fv=0;X[tox(t2)]=t1;}
{bool c=(X[0x6]>>9&1);if(c)goto L2b22;}
{u32 t1=r0;{u32&r=t1;r=modu(r,sx(0xfe),0x17);}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{int t1=x0;u32 t2=r4;r4=modu(r4,sx(1),0x17);{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;Y[toy(t2)]=t1;}
if(fz==0)goto L2b15;
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;n0=(256)&0xffffff;}
if(fz==0)goto L2b23;
{u32 t1=r0;{u32&r=t1;r=modu(r,sx(0x1fe),0x17);}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;b=(i64)(0)<<32;}
if(fz==0)goto L2b2b;
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0){i64 z=fz,e=fe;int v=fv,c=fc;set1(b,~(int)(b>>32));fz=sx(b>>32);fv=0; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r4;int t2=X[atx(t1)];r4=modu(r4,-sx(1),0x17);a=(i64)(t2)<<32;}
L2b0f:;{{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;y0=16640;}
{int t1=lim(b);Y[toy(r4)]=t1;}
{int t1=sx(a>>32);y1=t1;}
goto L1853;
L2b15:;{u32 t1=r0;{u32&r=t1;r=modu(r,sx(0x1fe),0x17);}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;n0=(256)&0xffffff;}
if(fz==0)goto L2b22;
{a=((i64)x1<<32);}
{{u64 q=((i64)63<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0)goto L2b22;
{r0=modu(r0,sx(n0),0x17);}
{u32 t1=r4;int t2=X[atx(t1)];r4=modu(r4,-sx(1),0x17);b=0;fz=fe=0;fv=0;a=(i64)(t2)<<32;}
{{u64 q=((i64)1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
goto L2b0f;
L2b22:;SPILL;return;
L2b23:;{u32 t1=r0;{u32&r=t1;r=modu(r,sx(0x1fe),0x17);}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;a=(i64)(4194304)<<32;}
if(fz!=0)goto L2b2e;
{r4=modu(r4,-sx(1),0x17);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{int t1=lim(a);Y[toy(r4)]=t1;}
SPILL;return;
L2b2b:;{u32 t1=r4;int t2=X[atx(t1)];r4=modu(r4,-sx(1),0x17);set1(b,~(int)(b>>32));fz=sx(b>>32);fv=0;a=(i64)(t2)<<32;}
{{u64 q=((i64)1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
goto L2b0f;
L2b2e:;{r0=modu(r0,sx(n0),0x17);}
{u32 t1=r4;int t2=X[atx(t1)];r4=modu(r4,-sx(1),0x17);b=0;fz=fe=0;fv=0;a=(i64)(t2)<<32;}
goto L2b0f;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n1=n1;S.n4=n4;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n1=S.n1;n4=S.n4;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a84_3(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n1=S.n1;u32 n4=S.n4;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
goto L2a84;
L1853:;SPILL;S.flash(0x210,0);return;
L2a84:;{y0=10825;}
{n4=(6)&0xffffff;}
{set1(a,64);}
{{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x0=10871;}
{{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=10933;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r-0x7)&0xffffff;}X[tox(t2)]=t1;}
{int t1=y0;u32 t2=r4;{u32&r=t2;r=(r-0x6)&0xffffff;}X[tox(t2)]=t1;}
{int t1=x1;u32 t2=r3;{u32&r=t2;r=wrap(r,-0x2,0xf);}X[tox(t2)]=t1;}
{int t1=sx(a>>32);u32 t2=r4;{u32&r=t2;r=(r+0x3)&0xffffff;}Y[toy(t2)]=t1;}
{int t1=Y[0x3a];b=(i64)(t1)<<32;}
{int t1=Y[0x3b];x0=t1;}
{int v=sx(r7);fc=v>>3&1;}
if(fc){b=((i64)x0<<32);}
{{i64 s=b;int n=16;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{u32 t1=r4;{u32&r=t1;r=(r+n4)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;a=(i64)(4608)<<32;}
{if(a>=b){b=a;fc=0;}else fc=1;x0=12224;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz!=0&&(fz<0)==fv)){b=((i64)x0<<32);}
{int t1=sx(b>>32);u32 t2=r4;{u32&r=t2;r=(r+n4)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r5;{u32&r=t1;r=(r+0x10)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{u32 t1=r5;{u32&r=t1;r=(r+0x11)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=lim(b);a=((i64)x0<<32);x1=t1;}
{set1(b,(int)(b>>32)|(x0));fz=sx(b>>32);fv=0;y0=512;}
{set1(b,(int)(b>>32)^(x0));fz=sx(b>>32);fv=0;}
{bool c=(sx(b>>32)>>9&1)==0;if(c)goto L2aa9;}
{{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{{u64 q=((i64)y0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
goto L2aac;
L2aa9:;{b=a;}
{{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{int t1=sx(b>>32);u32 t2=r5;{u32&r=t2;r=(r+0x11)&0xffffff;}X[tox(t2)]=t1;}
L2aac:;{b=((i64)x1<<32);x0=0;}
{int t1=sx(a>>32);{u64 q=((i64)y0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;r2=(t1)&0xffffff;}
{int t1=sx(a>>32);u32 t2=r4;{u32&r=t2;r=(r+0x4)&0xffffff;}Y[toy(t2)]=t1;}
{int t1=sx(b>>32);u32 t2=r5;{u32&r=t2;r=(r+0x10)&0xffffff;}X[tox(t2)]=t1;}
{int t1=y0;u32 t2=r2;{u32&r=t2;r=(r+0xfe)&0xffffff;}Y[toy(t2)]=t1;}
{int t1=y0;u32 t2=r2;{u32&r=t2;r=(r+0x1fe)&0xffffff;}Y[toy(t2)]=t1;}
{int t1=x0;X[tox(r4)]=t1;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;a=(i64)(t2)<<32;}
{{i64 s=a;int n=16;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)2807<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;b=(i64)(t2)<<32;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r1=(t1)&0xffffff;}
{{i64 s=b;int n=16;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{u64 q=((i64)5236<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+1)&0xffffff;{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;x1=t2;}
{int t1=sx(b>>32);b=0;fz=fe=0;fv=0;r2=(t1)&0xffffff;}
{int t1=sx(a>>8);a=((i64)x1<<32);x0=t1;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r1;int t4=Y[aty(t3)];r4=(r4+1)&0xffffff;r1=(r1+n1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;b=(i64)(t2)<<32;y1=t4;}
{int t1=Y[aty(r2)];fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;y1=t1;}
{int t1=y1;u32 t2=r4;{u32&r=t2;r=(r+0x6)&0xffffff;}Y[toy(t2)]=t1;}
{int t1=lim(a);int t2=lim(a);u32 t3=r4;r4=(r4-1)&0xffffff;x0=t1;Y[toy(t3)]=t2;}
{y1=163840;}
{{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;n4=(7)&0xffffff;}
if((fz!=0&&(fz<0)==fv))goto L2ae1;
{u32 t1=r4;{u32&r=t1;r=(r+n4)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{{i64 s=b;int n=3;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{{u64 q=b;fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz!=0&&(fz<0)==fv))goto L2ae1;
{{u64 q=((i64)y1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;y1=65536;}
{{i64 s=a;int n=6;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{a=0;fz=fe=0;fv=0;x1=11057;}
{int t1=lim(b);x0=t1;}
{b=((i64)x0*x0<<9);fv=0;fz=fe=b;set1(a,64);}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=(r-0x7)&0xffffff;}X[tox(t2)]=t1;}
{int t1=sx(a>>32);u32 t2=r4;r4=(r4+n4)&0xffffff;a=((i64)y0<<32);Y[toy(t2)]=t1;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);r4=(r4-1)&0xffffff;b=((i64)y1<<32);x1=t2;y1=t3;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x0=t2;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;a=(i64)(t2)<<32;}
{r4=(r4-1)&0xffffff;}
{{i64 s=a;int n=18;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)32<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{int t1=lim(b);{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;X[tox(r4)]=t1;}
if((fz<0)==fv){a=((i64)x0<<32);}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4-1)&0xffffff;{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;y0=t2;}
{b=0;fz=fe=0;fv=0;n4=(2)&0xffffff;}
goto L2afa;
L2ae1:;{b=0;fz=fe=0;fv=0;y1=-3407872;}
{int t1=Y[aty(r7)];fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;y0=t1;}
{a=(i64)clb(a)<<32;fz=a;fv=0;}
{fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a;set1(b,6);}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{{u64 q=b;fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;n4=(6)&0xffffff;}
if((fz<0)==fv){a=b;}
{set1(b,1);}
{int t1=sx(a>>32);a=b;x0=t1;}
{{u32 s=(a>>32)&0xffffff;int n=(x0&63);fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;}
{set1(b,128);}
{int t1=sx(a>>32);u32 t2=r4;r4=(r4+n4)&0xffffff;{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;Y[toy(t2)]=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4-1)&0xffffff;{u64 q=a;fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=t2;}
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{r4=(r4-1)&0xffffff;{u32 s=(b>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{int t1=sx(a>>32);a=((i64)y0<<32);X[tox(r4)]=t1;}
{{i64 s=a;int n=18;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)32<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;y0=10828;}
if((fz<0)==fv){a=((i64)x0<<32);}
{int t1=y0;u32 t2=r4;{u32&r=t2;r=(r-0xb)&0xffffff;}X[tox(t2)]=t1;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4-1)&0xffffff;{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;y0=t2;}
{n4=(2)&0xffffff;}
L2afa:;{int t1=y0;{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r0=(t1)&0xffffff;}
{int t1=sx(a>>8);a=0;fz=fe=0;fv=0;x0=t1;}
{int t1=sx(b>>32);u32 t2=r4;r4=(r4+n4)&0xffffff;set1(a,~(int)(a>>32));fz=sx(a>>32);fv=0;X[tox(t2)]=t1;}
{bool c=(X[0x6]>>9&1);if(c)goto L2b22;}
{u32 t1=r0;{u32&r=t1;r=(r+0xfe)&0xffffff;}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{int t1=x0;u32 t2=r4;r4=(r4+1)&0xffffff;{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;Y[toy(t2)]=t1;}
if(fz==0)goto L2b15;
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;n0=(256)&0xffffff;}
if(fz==0)goto L2b23;
{u32 t1=r0;{u32&r=t1;r=(r+0x1fe)&0xffffff;}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;b=(i64)(0)<<32;}
if(fz==0)goto L2b2b;
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0){i64 z=fz,e=fe;int v=fv,c=fc;set1(b,~(int)(b>>32));fz=sx(b>>32);fv=0; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4-1)&0xffffff;a=(i64)(t2)<<32;}
L2b0f:;{{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;y0=16640;}
{int t1=lim(b);Y[toy(r4)]=t1;}
{int t1=sx(a>>32);y1=t1;}
goto L1853;
L2b15:;{u32 t1=r0;{u32&r=t1;r=(r+0x1fe)&0xffffff;}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;n0=(256)&0xffffff;}
if(fz==0)goto L2b22;
{a=((i64)x1<<32);}
{{u64 q=((i64)63<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0)goto L2b22;
{r0=(r0+n0)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4-1)&0xffffff;b=0;fz=fe=0;fv=0;a=(i64)(t2)<<32;}
{{u64 q=((i64)1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
goto L2b0f;
L2b22:;SPILL;return;
L2b23:;{u32 t1=r0;{u32&r=t1;r=(r+0x1fe)&0xffffff;}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;a=(i64)(4194304)<<32;}
if(fz!=0)goto L2b2e;
{r4=(r4-1)&0xffffff;{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{int t1=lim(a);Y[toy(r4)]=t1;}
SPILL;return;
L2b2b:;{u32 t1=r4;int t2=X[atx(t1)];r4=(r4-1)&0xffffff;set1(b,~(int)(b>>32));fz=sx(b>>32);fv=0;a=(i64)(t2)<<32;}
{{u64 q=((i64)1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
goto L2b0f;
L2b2e:;{r0=(r0+n0)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4-1)&0xffffff;b=0;fz=fe=0;fv=0;a=(i64)(t2)<<32;}
goto L2b0f;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n1=n1;S.n4=n4;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n1=S.n1;n4=S.n4;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a84_4(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n1=S.n1;u32 n4=S.n4;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
goto L2a84;
L1853:;SPILL;S.flash(0x210,0);return;
L2a84:;{y0=10825;}
{n4=(6)&0xffffff;}
{set1(a,64);}
{{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x0=10871;}
{{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=10933;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=wrap(r,-0x7,0x1f);}X[tox(t2)]=t1;}
{int t1=y0;u32 t2=r4;{u32&r=t2;r=wrap(r,-0x6,0x1f);}X[tox(t2)]=t1;}
{int t1=x1;u32 t2=r3;{u32&r=t2;r=modu(r,-sx(0x2),0x17);}X[tox(t2)]=t1;}
{int t1=sx(a>>32);u32 t2=r4;{u32&r=t2;r=wrap(r,0x3,0x1f);}Y[toy(t2)]=t1;}
{int t1=Y[0x3a];b=(i64)(t1)<<32;}
{int t1=Y[0x3b];x0=t1;}
{int v=sx(r7);fc=v>>3&1;}
if(fc){b=((i64)x0<<32);}
{{i64 s=b;int n=16;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{u32 t1=r4;{u32&r=t1;r=wrap(r,(int)n4,0x1f);}int t2=X[atx(t1)];x0=t2;}
{{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;a=(i64)(4608)<<32;}
{if(a>=b){b=a;fc=0;}else fc=1;x0=12224;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz!=0&&(fz<0)==fv)){b=((i64)x0<<32);}
{int t1=sx(b>>32);u32 t2=r4;{u32&r=t2;r=wrap(r,(int)n4,0x1f);}X[tox(t2)]=t1;}
{u32 t1=r5;{u32&r=t1;r=(r+0x10)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{u32 t1=r5;{u32&r=t1;r=(r+0x11)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=lim(b);a=((i64)x0<<32);x1=t1;}
{set1(b,(int)(b>>32)|(x0));fz=sx(b>>32);fv=0;y0=512;}
{set1(b,(int)(b>>32)^(x0));fz=sx(b>>32);fv=0;}
{bool c=(sx(b>>32)>>9&1)==0;if(c)goto L2aa9;}
{{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{{u64 q=((i64)y0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
goto L2aac;
L2aa9:;{b=a;}
{{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{int t1=sx(b>>32);u32 t2=r5;{u32&r=t2;r=(r+0x11)&0xffffff;}X[tox(t2)]=t1;}
L2aac:;{b=((i64)x1<<32);x0=0;}
{int t1=sx(a>>32);{u64 q=((i64)y0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;r2=(t1)&0xffffff;}
{int t1=sx(a>>32);u32 t2=r4;{u32&r=t2;r=wrap(r,0x4,0x1f);}Y[toy(t2)]=t1;}
{int t1=sx(b>>32);u32 t2=r5;{u32&r=t2;r=(r+0x10)&0xffffff;}X[tox(t2)]=t1;}
{int t1=y0;u32 t2=r2;{u32&r=t2;r=wrap(r,0xfe,0x7);}Y[toy(t2)]=t1;}
{int t1=y0;u32 t2=r2;{u32&r=t2;r=wrap(r,0x1fe,0x7);}Y[toy(t2)]=t1;}
{int t1=x0;X[tox(r4)]=t1;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=modu(r7,sx(1),0x2f);a=(i64)(t2)<<32;}
{{i64 s=a;int n=16;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)2807<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=modu(r7,sx(1),0x2f);b=(i64)(t2)<<32;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r1=(t1)&0xffffff;}
{{i64 s=b;int n=16;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{u64 q=((i64)5236<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+1)&0xffffff;{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;x1=t2;}
{int t1=sx(b>>32);b=0;fz=fe=0;fv=0;r2=(t1)&0xffffff;}
{int t1=sx(a>>8);a=((i64)x1<<32);x0=t1;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r1;int t4=Y[aty(t3)];r4=wrap(r4,1,0x1f);r1=(r1+n1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;b=(i64)(t2)<<32;y1=t4;}
{int t1=Y[aty(r2)];fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;y1=t1;}
{int t1=y1;u32 t2=r4;{u32&r=t2;r=wrap(r,0x6,0x1f);}Y[toy(t2)]=t1;}
{int t1=lim(a);int t2=lim(a);u32 t3=r4;r4=wrap(r4,-1,0x1f);x0=t1;Y[toy(t3)]=t2;}
{y1=163840;}
{{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;n4=(7)&0xffffff;}
if((fz!=0&&(fz<0)==fv))goto L2ae1;
{u32 t1=r4;{u32&r=t1;r=wrap(r,(int)n4,0x1f);}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{{i64 s=b;int n=3;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{{u64 q=b;fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz!=0&&(fz<0)==fv))goto L2ae1;
{{u64 q=((i64)y1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;y1=65536;}
{{i64 s=a;int n=6;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{a=0;fz=fe=0;fv=0;x1=11057;}
{int t1=lim(b);x0=t1;}
{b=((i64)x0*x0<<9);fv=0;fz=fe=b;set1(a,64);}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=wrap(r,-0x7,0x1f);}X[tox(t2)]=t1;}
{int t1=sx(a>>32);u32 t2=r4;r4=wrap(r4,(int)n4,0x1f);a=((i64)y0<<32);Y[toy(t2)]=t1;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);r4=wrap(r4,-1,0x1f);b=((i64)y1<<32);x1=t2;y1=t3;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=wrap(r4,-1,0x1f);fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x0=t2;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=modu(r7,sx(1),0x2f);a=(i64)(t2)<<32;}
{r4=wrap(r4,-1,0x1f);}
{{i64 s=a;int n=18;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)32<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{int t1=lim(b);{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;X[tox(r4)]=t1;}
if((fz<0)==fv){a=((i64)x0<<32);}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=wrap(r4,-1,0x1f);{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;y0=t2;}
{b=0;fz=fe=0;fv=0;n4=(2)&0xffffff;}
goto L2afa;
L2ae1:;{b=0;fz=fe=0;fv=0;y1=-3407872;}
{int t1=Y[aty(r7)];fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;y0=t1;}
{a=(i64)clb(a)<<32;fz=a;fv=0;}
{fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a;set1(b,6);}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{{u64 q=b;fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;n4=(6)&0xffffff;}
if((fz<0)==fv){a=b;}
{set1(b,1);}
{int t1=sx(a>>32);a=b;x0=t1;}
{{u32 s=(a>>32)&0xffffff;int n=(x0&63);fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;}
{set1(b,128);}
{int t1=sx(a>>32);u32 t2=r4;r4=wrap(r4,(int)n4,0x1f);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;Y[toy(t2)]=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=wrap(r4,-1,0x1f);{u64 q=a;fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=t2;}
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{r4=wrap(r4,-1,0x1f);{u32 s=(b>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{int t1=sx(a>>32);a=((i64)y0<<32);X[tox(r4)]=t1;}
{{i64 s=a;int n=18;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)32<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;y0=10828;}
if((fz<0)==fv){a=((i64)x0<<32);}
{int t1=y0;u32 t2=r4;{u32&r=t2;r=wrap(r,-0xb,0x1f);}X[tox(t2)]=t1;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=wrap(r4,-1,0x1f);{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;y0=t2;}
{n4=(2)&0xffffff;}
L2afa:;{int t1=y0;{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r0=(t1)&0xffffff;}
{int t1=sx(a>>8);a=0;fz=fe=0;fv=0;x0=t1;}
{int t1=sx(b>>32);u32 t2=r4;r4=wrap(r4,(int)n4,0x1f);set1(a,~(int)(a>>32));fz=sx(a>>32);fv=0;X[tox(t2)]=t1;}
{bool c=(X[0x6]>>9&1);if(c)goto L2b22;}
{u32 t1=r0;{u32&r=t1;r=wrap(r,0xfe,0x1f);}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{int t1=x0;u32 t2=r4;r4=wrap(r4,1,0x1f);{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;Y[toy(t2)]=t1;}
if(fz==0)goto L2b15;
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;n0=(256)&0xffffff;}
if(fz==0)goto L2b23;
{u32 t1=r0;{u32&r=t1;r=wrap(r,0x1fe,0x1f);}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;b=(i64)(0)<<32;}
if(fz==0)goto L2b2b;
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0){i64 z=fz,e=fe;int v=fv,c=fc;set1(b,~(int)(b>>32));fz=sx(b>>32);fv=0; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r4;int t2=X[atx(t1)];r4=wrap(r4,-1,0x1f);a=(i64)(t2)<<32;}
L2b0f:;{{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;y0=16640;}
{int t1=lim(b);Y[toy(r4)]=t1;}
{int t1=sx(a>>32);y1=t1;}
goto L1853;
L2b15:;{u32 t1=r0;{u32&r=t1;r=wrap(r,0x1fe,0x1f);}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;n0=(256)&0xffffff;}
if(fz==0)goto L2b22;
{a=((i64)x1<<32);}
{{u64 q=((i64)63<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0)goto L2b22;
{r0=wrap(r0,(int)n0,0x1f);}
{u32 t1=r4;int t2=X[atx(t1)];r4=wrap(r4,-1,0x1f);b=0;fz=fe=0;fv=0;a=(i64)(t2)<<32;}
{{u64 q=((i64)1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
goto L2b0f;
L2b22:;SPILL;return;
L2b23:;{u32 t1=r0;{u32&r=t1;r=wrap(r,0x1fe,0x1f);}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;a=(i64)(4194304)<<32;}
if(fz!=0)goto L2b2e;
{r4=wrap(r4,-1,0x1f);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{int t1=lim(a);Y[toy(r4)]=t1;}
SPILL;return;
L2b2b:;{u32 t1=r4;int t2=X[atx(t1)];r4=wrap(r4,-1,0x1f);set1(b,~(int)(b>>32));fz=sx(b>>32);fv=0;a=(i64)(t2)<<32;}
{{u64 q=((i64)1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
goto L2b0f;
L2b2e:;{r0=wrap(r0,(int)n0,0x1f);}
{u32 t1=r4;int t2=X[atx(t1)];r4=wrap(r4,-1,0x1f);b=0;fz=fe=0;fv=0;a=(i64)(t2)<<32;}
goto L2b0f;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n1=n1;S.n4=n4;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n1=S.n1;n4=S.n4;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a84_5(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n1=S.n1;u32 n4=S.n4;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
goto L2a84;
L1853:;SPILL;S.flash(0x210,0);return;
L2a84:;{y0=10825;}
{n4=(6)&0xffffff;}
{set1(a,64);}
{{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x0=10871;}
{{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=10933;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r-0x7)&0xffffff;}X[tox(t2)]=t1;}
{int t1=y0;u32 t2=r4;{u32&r=t2;r=(r-0x6)&0xffffff;}X[tox(t2)]=t1;}
{int t1=x1;u32 t2=r3;{u32&r=t2;r=modu(r,-sx(0x2),0x17);}X[tox(t2)]=t1;}
{int t1=sx(a>>32);u32 t2=r4;{u32&r=t2;r=(r+0x3)&0xffffff;}Y[toy(t2)]=t1;}
{int t1=Y[0x3a];b=(i64)(t1)<<32;}
{int t1=Y[0x3b];x0=t1;}
{int v=sx(r7);fc=v>>3&1;}
if(fc){b=((i64)x0<<32);}
{{i64 s=b;int n=16;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{u32 t1=r4;{u32&r=t1;r=(r+n4)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;a=(i64)(4608)<<32;}
{if(a>=b){b=a;fc=0;}else fc=1;x0=12224;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz!=0&&(fz<0)==fv)){b=((i64)x0<<32);}
{int t1=sx(b>>32);u32 t2=r4;{u32&r=t2;r=(r+n4)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r5;{u32&r=t1;r=(r+0x10)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{u32 t1=r5;{u32&r=t1;r=(r+0x11)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=lim(b);a=((i64)x0<<32);x1=t1;}
{set1(b,(int)(b>>32)|(x0));fz=sx(b>>32);fv=0;y0=512;}
{set1(b,(int)(b>>32)^(x0));fz=sx(b>>32);fv=0;}
{bool c=(sx(b>>32)>>9&1)==0;if(c)goto L2aa9;}
{{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{{u64 q=((i64)y0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
goto L2aac;
L2aa9:;{b=a;}
{{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{int t1=sx(b>>32);u32 t2=r5;{u32&r=t2;r=(r+0x11)&0xffffff;}X[tox(t2)]=t1;}
L2aac:;{b=((i64)x1<<32);x0=0;}
{int t1=sx(a>>32);{u64 q=((i64)y0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;r2=(t1)&0xffffff;}
{int t1=sx(a>>32);u32 t2=r4;{u32&r=t2;r=(r+0x4)&0xffffff;}Y[toy(t2)]=t1;}
{int t1=sx(b>>32);u32 t2=r5;{u32&r=t2;r=(r+0x10)&0xffffff;}X[tox(t2)]=t1;}
{int t1=y0;u32 t2=r2;{u32&r=t2;r=(r+0xfe)&0xffffff;}Y[toy(t2)]=t1;}
{int t1=y0;u32 t2=r2;{u32&r=t2;r=(r+0x1fe)&0xffffff;}Y[toy(t2)]=t1;}
{int t1=x0;X[tox(r4)]=t1;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;a=(i64)(t2)<<32;}
{{i64 s=a;int n=16;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)2807<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;b=(i64)(t2)<<32;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r1=(t1)&0xffffff;}
{{i64 s=b;int n=16;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{u64 q=((i64)5236<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+1)&0xffffff;{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;x1=t2;}
{int t1=sx(b>>32);b=0;fz=fe=0;fv=0;r2=(t1)&0xffffff;}
{int t1=sx(a>>8);a=((i64)x1<<32);x0=t1;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r1;int t4=Y[aty(t3)];r4=(r4+1)&0xffffff;r1=(r1+n1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;b=(i64)(t2)<<32;y1=t4;}
{int t1=Y[aty(r2)];fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;y1=t1;}
{int t1=y1;u32 t2=r4;{u32&r=t2;r=(r+0x6)&0xffffff;}Y[toy(t2)]=t1;}
{int t1=lim(a);int t2=lim(a);u32 t3=r4;r4=(r4-1)&0xffffff;x0=t1;Y[toy(t3)]=t2;}
{y1=163840;}
{{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;n4=(7)&0xffffff;}
if((fz!=0&&(fz<0)==fv))goto L2ae1;
{u32 t1=r4;{u32&r=t1;r=(r+n4)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{{i64 s=b;int n=3;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{{u64 q=b;fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz!=0&&(fz<0)==fv))goto L2ae1;
{{u64 q=((i64)y1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;y1=65536;}
{{i64 s=a;int n=6;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{a=0;fz=fe=0;fv=0;x1=11057;}
{int t1=lim(b);x0=t1;}
{b=((i64)x0*x0<<9);fv=0;fz=fe=b;set1(a,64);}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=(r-0x7)&0xffffff;}X[tox(t2)]=t1;}
{int t1=sx(a>>32);u32 t2=r4;r4=(r4+n4)&0xffffff;a=((i64)y0<<32);Y[toy(t2)]=t1;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);r4=(r4-1)&0xffffff;b=((i64)y1<<32);x1=t2;y1=t3;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x0=t2;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;a=(i64)(t2)<<32;}
{r4=(r4-1)&0xffffff;}
{{i64 s=a;int n=18;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)32<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{int t1=lim(b);{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;X[tox(r4)]=t1;}
if((fz<0)==fv){a=((i64)x0<<32);}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4-1)&0xffffff;{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;y0=t2;}
{b=0;fz=fe=0;fv=0;n4=(2)&0xffffff;}
goto L2afa;
L2ae1:;{b=0;fz=fe=0;fv=0;y1=-3407872;}
{int t1=Y[aty(r7)];fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;y0=t1;}
{a=(i64)clb(a)<<32;fz=a;fv=0;}
{fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a;set1(b,6);}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{{u64 q=b;fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;n4=(6)&0xffffff;}
if((fz<0)==fv){a=b;}
{set1(b,1);}
{int t1=sx(a>>32);a=b;x0=t1;}
{{u32 s=(a>>32)&0xffffff;int n=(x0&63);fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;}
{set1(b,128);}
{int t1=sx(a>>32);u32 t2=r4;r4=(r4+n4)&0xffffff;{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;Y[toy(t2)]=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4-1)&0xffffff;{u64 q=a;fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=t2;}
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{r4=(r4-1)&0xffffff;{u32 s=(b>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{int t1=sx(a>>32);a=((i64)y0<<32);X[tox(r4)]=t1;}
{{i64 s=a;int n=18;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)32<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;y0=10828;}
if((fz<0)==fv){a=((i64)x0<<32);}
{int t1=y0;u32 t2=r4;{u32&r=t2;r=(r-0xb)&0xffffff;}X[tox(t2)]=t1;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4-1)&0xffffff;{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;y0=t2;}
{n4=(2)&0xffffff;}
L2afa:;{int t1=y0;{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r0=(t1)&0xffffff;}
{int t1=sx(a>>8);a=0;fz=fe=0;fv=0;x0=t1;}
{int t1=sx(b>>32);u32 t2=r4;r4=(r4+n4)&0xffffff;set1(a,~(int)(a>>32));fz=sx(a>>32);fv=0;X[tox(t2)]=t1;}
{bool c=(X[0x6]>>9&1);if(c)goto L2b22;}
{u32 t1=r0;{u32&r=t1;r=(r+0xfe)&0xffffff;}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{int t1=x0;u32 t2=r4;r4=(r4+1)&0xffffff;{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;Y[toy(t2)]=t1;}
if(fz==0)goto L2b15;
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;n0=(256)&0xffffff;}
if(fz==0)goto L2b23;
{u32 t1=r0;{u32&r=t1;r=(r+0x1fe)&0xffffff;}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;b=(i64)(0)<<32;}
if(fz==0)goto L2b2b;
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0){i64 z=fz,e=fe;int v=fv,c=fc;set1(b,~(int)(b>>32));fz=sx(b>>32);fv=0; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4-1)&0xffffff;a=(i64)(t2)<<32;}
L2b0f:;{{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;y0=16640;}
{int t1=lim(b);Y[toy(r4)]=t1;}
{int t1=sx(a>>32);y1=t1;}
goto L1853;
L2b15:;{u32 t1=r0;{u32&r=t1;r=(r+0x1fe)&0xffffff;}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;n0=(256)&0xffffff;}
if(fz==0)goto L2b22;
{a=((i64)x1<<32);}
{{u64 q=((i64)63<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0)goto L2b22;
{r0=(r0+n0)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4-1)&0xffffff;b=0;fz=fe=0;fv=0;a=(i64)(t2)<<32;}
{{u64 q=((i64)1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
goto L2b0f;
L2b22:;SPILL;return;
L2b23:;{u32 t1=r0;{u32&r=t1;r=(r+0x1fe)&0xffffff;}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;a=(i64)(4194304)<<32;}
if(fz!=0)goto L2b2e;
{r4=(r4-1)&0xffffff;{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{int t1=lim(a);Y[toy(r4)]=t1;}
SPILL;return;
L2b2b:;{u32 t1=r4;int t2=X[atx(t1)];r4=(r4-1)&0xffffff;set1(b,~(int)(b>>32));fz=sx(b>>32);fv=0;a=(i64)(t2)<<32;}
{{u64 q=((i64)1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
goto L2b0f;
L2b2e:;{r0=(r0+n0)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4-1)&0xffffff;b=0;fz=fe=0;fv=0;a=(i64)(t2)<<32;}
goto L2b0f;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n1=n1;S.n4=n4;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n1=S.n1;n4=S.n4;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a84_6(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n1=S.n1;u32 n4=S.n4;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
goto L2a84;
L1853:;SPILL;S.flash(0x210,0);return;
L2a84:;{y0=10825;}
{n4=(6)&0xffffff;}
{set1(a,64);}
{{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x0=10871;}
{{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=10933;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=wrap(r,-0x7,0xf);}X[tox(t2)]=t1;}
{int t1=y0;u32 t2=r4;{u32&r=t2;r=wrap(r,-0x6,0xf);}X[tox(t2)]=t1;}
{int t1=x1;u32 t2=r3;{u32&r=t2;r=wrap(r,-0x2,0x7);}X[tox(t2)]=t1;}
{int t1=sx(a>>32);u32 t2=r4;{u32&r=t2;r=wrap(r,0x3,0xf);}Y[toy(t2)]=t1;}
{int t1=Y[0x3a];b=(i64)(t1)<<32;}
{int t1=Y[0x3b];x0=t1;}
{int v=sx(r7);fc=v>>3&1;}
if(fc){b=((i64)x0<<32);}
{{i64 s=b;int n=16;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{u32 t1=r4;{u32&r=t1;r=wrap(r,(int)n4,0xf);}int t2=X[atx(t1)];x0=t2;}
{{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;a=(i64)(4608)<<32;}
{if(a>=b){b=a;fc=0;}else fc=1;x0=12224;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz!=0&&(fz<0)==fv)){b=((i64)x0<<32);}
{int t1=sx(b>>32);u32 t2=r4;{u32&r=t2;r=wrap(r,(int)n4,0xf);}X[tox(t2)]=t1;}
{u32 t1=r5;{u32&r=t1;r=(r+0x10)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{u32 t1=r5;{u32&r=t1;r=(r+0x11)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=lim(b);a=((i64)x0<<32);x1=t1;}
{set1(b,(int)(b>>32)|(x0));fz=sx(b>>32);fv=0;y0=512;}
{set1(b,(int)(b>>32)^(x0));fz=sx(b>>32);fv=0;}
{bool c=(sx(b>>32)>>9&1)==0;if(c)goto L2aa9;}
{{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{{u64 q=((i64)y0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
goto L2aac;
L2aa9:;{b=a;}
{{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{int t1=sx(b>>32);u32 t2=r5;{u32&r=t2;r=(r+0x11)&0xffffff;}X[tox(t2)]=t1;}
L2aac:;{b=((i64)x1<<32);x0=0;}
{int t1=sx(a>>32);{u64 q=((i64)y0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;r2=(t1)&0xffffff;}
{int t1=sx(a>>32);u32 t2=r4;{u32&r=t2;r=wrap(r,0x4,0xf);}Y[toy(t2)]=t1;}
{int t1=sx(b>>32);u32 t2=r5;{u32&r=t2;r=(r+0x10)&0xffffff;}X[tox(t2)]=t1;}
{int t1=y0;u32 t2=r2;{u32&r=t2;r=wrap(r,0xfe,0x7);}Y[toy(t2)]=t1;}
{int t1=y0;u32 t2=r2;{u32&r=t2;r=wrap(r,0x1fe,0x7);}Y[toy(t2)]=t1;}
{int t1=x0;X[tox(r4)]=t1;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;a=(i64)(t2)<<32;}
{{i64 s=a;int n=16;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)2807<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;b=(i64)(t2)<<32;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r1=(t1)&0xffffff;}
{{i64 s=b;int n=16;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{u64 q=((i64)5236<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+1)&0xffffff;{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;x1=t2;}
{int t1=sx(b>>32);b=0;fz=fe=0;fv=0;r2=(t1)&0xffffff;}
{int t1=sx(a>>8);a=((i64)x1<<32);x0=t1;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r1;int t4=Y[aty(t3)];r4=wrap(r4,1,0xf);r1=(r1+n1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;b=(i64)(t2)<<32;y1=t4;}
{int t1=Y[aty(r2)];fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;y1=t1;}
{int t1=y1;u32 t2=r4;{u32&r=t2;r=wrap(r,0x6,0xf);}Y[toy(t2)]=t1;}
{int t1=lim(a);int t2=lim(a);u32 t3=r4;r4=wrap(r4,-1,0xf);x0=t1;Y[toy(t3)]=t2;}
{y1=163840;}
{{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;n4=(7)&0xffffff;}
if((fz!=0&&(fz<0)==fv))goto L2ae1;
{u32 t1=r4;{u32&r=t1;r=wrap(r,(int)n4,0xf);}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{{i64 s=b;int n=3;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{{u64 q=b;fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz!=0&&(fz<0)==fv))goto L2ae1;
{{u64 q=((i64)y1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;y1=65536;}
{{i64 s=a;int n=6;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{a=0;fz=fe=0;fv=0;x1=11057;}
{int t1=lim(b);x0=t1;}
{b=((i64)x0*x0<<9);fv=0;fz=fe=b;set1(a,64);}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=wrap(r,-0x7,0xf);}X[tox(t2)]=t1;}
{int t1=sx(a>>32);u32 t2=r4;r4=wrap(r4,(int)n4,0xf);a=((i64)y0<<32);Y[toy(t2)]=t1;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);r4=wrap(r4,-1,0xf);b=((i64)y1<<32);x1=t2;y1=t3;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=wrap(r4,-1,0xf);fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x0=t2;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;a=(i64)(t2)<<32;}
{r4=wrap(r4,-1,0xf);}
{{i64 s=a;int n=18;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)32<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{int t1=lim(b);{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;X[tox(r4)]=t1;}
if((fz<0)==fv){a=((i64)x0<<32);}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=wrap(r4,-1,0xf);{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;y0=t2;}
{b=0;fz=fe=0;fv=0;n4=(2)&0xffffff;}
goto L2afa;
L2ae1:;{b=0;fz=fe=0;fv=0;y1=-3407872;}
{int t1=Y[aty(r7)];fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;y0=t1;}
{a=(i64)clb(a)<<32;fz=a;fv=0;}
{fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a;set1(b,6);}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{{u64 q=b;fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;n4=(6)&0xffffff;}
if((fz<0)==fv){a=b;}
{set1(b,1);}
{int t1=sx(a>>32);a=b;x0=t1;}
{{u32 s=(a>>32)&0xffffff;int n=(x0&63);fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;}
{set1(b,128);}
{int t1=sx(a>>32);u32 t2=r4;r4=wrap(r4,(int)n4,0xf);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;Y[toy(t2)]=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=wrap(r4,-1,0xf);{u64 q=a;fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=t2;}
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{r4=wrap(r4,-1,0xf);{u32 s=(b>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{int t1=sx(a>>32);a=((i64)y0<<32);X[tox(r4)]=t1;}
{{i64 s=a;int n=18;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)32<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;y0=10828;}
if((fz<0)==fv){a=((i64)x0<<32);}
{int t1=y0;u32 t2=r4;{u32&r=t2;r=wrap(r,-0xb,0xf);}X[tox(t2)]=t1;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=wrap(r4,-1,0xf);{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;y0=t2;}
{n4=(2)&0xffffff;}
L2afa:;{int t1=y0;{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r0=(t1)&0xffffff;}
{int t1=sx(a>>8);a=0;fz=fe=0;fv=0;x0=t1;}
{int t1=sx(b>>32);u32 t2=r4;r4=wrap(r4,(int)n4,0xf);set1(a,~(int)(a>>32));fz=sx(a>>32);fv=0;X[tox(t2)]=t1;}
{bool c=(X[0x6]>>9&1);if(c)goto L2b22;}
{u32 t1=r0;{u32&r=t1;r=wrap(r,0xfe,0xf);}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{int t1=x0;u32 t2=r4;r4=wrap(r4,1,0xf);{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;Y[toy(t2)]=t1;}
if(fz==0)goto L2b15;
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;n0=(256)&0xffffff;}
if(fz==0)goto L2b23;
{u32 t1=r0;{u32&r=t1;r=wrap(r,0x1fe,0xf);}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;b=(i64)(0)<<32;}
if(fz==0)goto L2b2b;
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0){i64 z=fz,e=fe;int v=fv,c=fc;set1(b,~(int)(b>>32));fz=sx(b>>32);fv=0; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r4;int t2=X[atx(t1)];r4=wrap(r4,-1,0xf);a=(i64)(t2)<<32;}
L2b0f:;{{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;y0=16640;}
{int t1=lim(b);Y[toy(r4)]=t1;}
{int t1=sx(a>>32);y1=t1;}
goto L1853;
L2b15:;{u32 t1=r0;{u32&r=t1;r=wrap(r,0x1fe,0xf);}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;n0=(256)&0xffffff;}
if(fz==0)goto L2b22;
{a=((i64)x1<<32);}
{{u64 q=((i64)63<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0)goto L2b22;
{r0=wrap(r0,(int)n0,0xf);}
{u32 t1=r4;int t2=X[atx(t1)];r4=wrap(r4,-1,0xf);b=0;fz=fe=0;fv=0;a=(i64)(t2)<<32;}
{{u64 q=((i64)1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
goto L2b0f;
L2b22:;SPILL;return;
L2b23:;{u32 t1=r0;{u32&r=t1;r=wrap(r,0x1fe,0xf);}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;a=(i64)(4194304)<<32;}
if(fz!=0)goto L2b2e;
{r4=wrap(r4,-1,0xf);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{int t1=lim(a);Y[toy(r4)]=t1;}
SPILL;return;
L2b2b:;{u32 t1=r4;int t2=X[atx(t1)];r4=wrap(r4,-1,0xf);set1(b,~(int)(b>>32));fz=sx(b>>32);fv=0;a=(i64)(t2)<<32;}
{{u64 q=((i64)1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
goto L2b0f;
L2b2e:;{r0=wrap(r0,(int)n0,0xf);}
{u32 t1=r4;int t2=X[atx(t1)];r4=wrap(r4,-1,0xf);b=0;fz=fe=0;fv=0;a=(i64)(t2)<<32;}
goto L2b0f;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n1=n1;S.n4=n4;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n1=S.n1;n4=S.n4;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a84_9(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n1=S.n1;u32 n4=S.n4;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
goto L2a84;
L1853:;SPILL;S.flash(0x210,0);return;
L2a84:;{y0=10825;}
{n4=(6)&0xffffff;}
{set1(a,64);}
{{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x0=10871;}
{{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=10933;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r-0x7)&0xffffff;}X[tox(t2)]=t1;}
{int t1=y0;u32 t2=r4;{u32&r=t2;r=(r-0x6)&0xffffff;}X[tox(t2)]=t1;}
{int t1=x1;u32 t2=r3;{u32&r=t2;r=modu(r,-sx(0x2),0x17);}X[tox(t2)]=t1;}
{int t1=sx(a>>32);u32 t2=r4;{u32&r=t2;r=(r+0x3)&0xffffff;}Y[toy(t2)]=t1;}
{int t1=Y[0x3a];b=(i64)(t1)<<32;}
{int t1=Y[0x3b];x0=t1;}
{int v=sx(r7);fc=v>>3&1;}
if(fc){b=((i64)x0<<32);}
{{i64 s=b;int n=16;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{u32 t1=r4;{u32&r=t1;r=(r+n4)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;a=(i64)(4608)<<32;}
{if(a>=b){b=a;fc=0;}else fc=1;x0=12224;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz!=0&&(fz<0)==fv)){b=((i64)x0<<32);}
{int t1=sx(b>>32);u32 t2=r4;{u32&r=t2;r=(r+n4)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r5;{u32&r=t1;r=(r+0x10)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{u32 t1=r5;{u32&r=t1;r=(r+0x11)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=lim(b);a=((i64)x0<<32);x1=t1;}
{set1(b,(int)(b>>32)|(x0));fz=sx(b>>32);fv=0;y0=512;}
{set1(b,(int)(b>>32)^(x0));fz=sx(b>>32);fv=0;}
{bool c=(sx(b>>32)>>9&1)==0;if(c)goto L2aa9;}
{{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{{u64 q=((i64)y0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
goto L2aac;
L2aa9:;{b=a;}
{{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{int t1=sx(b>>32);u32 t2=r5;{u32&r=t2;r=(r+0x11)&0xffffff;}X[tox(t2)]=t1;}
L2aac:;{b=((i64)x1<<32);x0=0;}
{int t1=sx(a>>32);{u64 q=((i64)y0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;r2=(t1)&0xffffff;}
{int t1=sx(a>>32);u32 t2=r4;{u32&r=t2;r=(r+0x4)&0xffffff;}Y[toy(t2)]=t1;}
{int t1=sx(b>>32);u32 t2=r5;{u32&r=t2;r=(r+0x10)&0xffffff;}X[tox(t2)]=t1;}
{int t1=y0;u32 t2=r2;{u32&r=t2;r=agu(r,sx(0xfe),m2);}Y[toy(t2)]=t1;}
{int t1=y0;u32 t2=r2;{u32&r=t2;r=agu(r,sx(0x1fe),m2);}Y[toy(t2)]=t1;}
{int t1=x0;X[tox(r4)]=t1;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;a=(i64)(t2)<<32;}
{{i64 s=a;int n=16;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)2807<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;b=(i64)(t2)<<32;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r1=(t1)&0xffffff;}
{{i64 s=b;int n=16;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{u64 q=((i64)5236<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+1)&0xffffff;{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;x1=t2;}
{int t1=sx(b>>32);b=0;fz=fe=0;fv=0;r2=(t1)&0xffffff;}
{int t1=sx(a>>8);a=((i64)x1<<32);x0=t1;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r1;int t4=Y[aty(t3)];r4=(r4+1)&0xffffff;r1=(r1+n1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;b=(i64)(t2)<<32;y1=t4;}
{int t1=Y[aty(r2)];fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;y1=t1;}
{int t1=y1;u32 t2=r4;{u32&r=t2;r=(r+0x6)&0xffffff;}Y[toy(t2)]=t1;}
{int t1=lim(a);int t2=lim(a);u32 t3=r4;r4=(r4-1)&0xffffff;x0=t1;Y[toy(t3)]=t2;}
{y1=163840;}
{{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;n4=(7)&0xffffff;}
if((fz!=0&&(fz<0)==fv))goto L2ae1;
{u32 t1=r4;{u32&r=t1;r=(r+n4)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{{i64 s=b;int n=3;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{{u64 q=b;fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz!=0&&(fz<0)==fv))goto L2ae1;
{{u64 q=((i64)y1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;y1=65536;}
{{i64 s=a;int n=6;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{a=0;fz=fe=0;fv=0;x1=11057;}
{int t1=lim(b);x0=t1;}
{b=((i64)x0*x0<<9);fv=0;fz=fe=b;set1(a,64);}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=(r-0x7)&0xffffff;}X[tox(t2)]=t1;}
{int t1=sx(a>>32);u32 t2=r4;r4=(r4+n4)&0xffffff;a=((i64)y0<<32);Y[toy(t2)]=t1;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);r4=(r4-1)&0xffffff;b=((i64)y1<<32);x1=t2;y1=t3;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x0=t2;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;a=(i64)(t2)<<32;}
{r4=(r4-1)&0xffffff;}
{{i64 s=a;int n=18;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)32<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{int t1=lim(b);{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;X[tox(r4)]=t1;}
if((fz<0)==fv){a=((i64)x0<<32);}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4-1)&0xffffff;{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;y0=t2;}
{b=0;fz=fe=0;fv=0;n4=(2)&0xffffff;}
goto L2afa;
L2ae1:;{b=0;fz=fe=0;fv=0;y1=-3407872;}
{int t1=Y[aty(r7)];fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;y0=t1;}
{a=(i64)clb(a)<<32;fz=a;fv=0;}
{fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a;set1(b,6);}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{{u64 q=b;fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;n4=(6)&0xffffff;}
if((fz<0)==fv){a=b;}
{set1(b,1);}
{int t1=sx(a>>32);a=b;x0=t1;}
{{u32 s=(a>>32)&0xffffff;int n=(x0&63);fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;}
{set1(b,128);}
{int t1=sx(a>>32);u32 t2=r4;r4=(r4+n4)&0xffffff;{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;Y[toy(t2)]=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4-1)&0xffffff;{u64 q=a;fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=t2;}
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{r4=(r4-1)&0xffffff;{u32 s=(b>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{int t1=sx(a>>32);a=((i64)y0<<32);X[tox(r4)]=t1;}
{{i64 s=a;int n=18;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)32<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;y0=10828;}
if((fz<0)==fv){a=((i64)x0<<32);}
{int t1=y0;u32 t2=r4;{u32&r=t2;r=(r-0xb)&0xffffff;}X[tox(t2)]=t1;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4-1)&0xffffff;{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;y0=t2;}
{n4=(2)&0xffffff;}
L2afa:;{int t1=y0;{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r0=(t1)&0xffffff;}
{int t1=sx(a>>8);a=0;fz=fe=0;fv=0;x0=t1;}
{int t1=sx(b>>32);u32 t2=r4;r4=(r4+n4)&0xffffff;set1(a,~(int)(a>>32));fz=sx(a>>32);fv=0;X[tox(t2)]=t1;}
{bool c=(X[0x6]>>9&1);if(c)goto L2b22;}
{u32 t1=r0;{u32&r=t1;r=(r+0xfe)&0xffffff;}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{int t1=x0;u32 t2=r4;r4=(r4+1)&0xffffff;{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;Y[toy(t2)]=t1;}
if(fz==0)goto L2b15;
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;n0=(256)&0xffffff;}
if(fz==0)goto L2b23;
{u32 t1=r0;{u32&r=t1;r=(r+0x1fe)&0xffffff;}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;b=(i64)(0)<<32;}
if(fz==0)goto L2b2b;
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0){i64 z=fz,e=fe;int v=fv,c=fc;set1(b,~(int)(b>>32));fz=sx(b>>32);fv=0; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4-1)&0xffffff;a=(i64)(t2)<<32;}
L2b0f:;{{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;y0=16640;}
{int t1=lim(b);Y[toy(r4)]=t1;}
{int t1=sx(a>>32);y1=t1;}
goto L1853;
L2b15:;{u32 t1=r0;{u32&r=t1;r=(r+0x1fe)&0xffffff;}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;n0=(256)&0xffffff;}
if(fz==0)goto L2b22;
{a=((i64)x1<<32);}
{{u64 q=((i64)63<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0)goto L2b22;
{r0=(r0+n0)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4-1)&0xffffff;b=0;fz=fe=0;fv=0;a=(i64)(t2)<<32;}
{{u64 q=((i64)1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
goto L2b0f;
L2b22:;SPILL;return;
L2b23:;{u32 t1=r0;{u32&r=t1;r=(r+0x1fe)&0xffffff;}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;a=(i64)(4194304)<<32;}
if(fz!=0)goto L2b2e;
{r4=(r4-1)&0xffffff;{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{int t1=lim(a);Y[toy(r4)]=t1;}
SPILL;return;
L2b2b:;{u32 t1=r4;int t2=X[atx(t1)];r4=(r4-1)&0xffffff;set1(b,~(int)(b>>32));fz=sx(b>>32);fv=0;a=(i64)(t2)<<32;}
{{u64 q=((i64)1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
goto L2b0f;
L2b2e:;{r0=(r0+n0)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4-1)&0xffffff;b=0;fz=fe=0;fv=0;a=(i64)(t2)<<32;}
goto L2b0f;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n1=n1;S.n4=n4;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n1=S.n1;n4=S.n4;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a84_10(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n1=S.n1;u32 n4=S.n4;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
goto L2a84;
L1853:;SPILL;S.flash(0x210,0);return;
L2a84:;{y0=10825;}
{n4=(6)&0xffffff;}
{set1(a,64);}
{{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x0=10871;}
{{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=10933;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r-0x7)&0xffffff;}X[tox(t2)]=t1;}
{int t1=y0;u32 t2=r4;{u32&r=t2;r=(r-0x6)&0xffffff;}X[tox(t2)]=t1;}
{int t1=x1;u32 t2=r3;{u32&r=t2;r=wrap(r,-0x2,0xf);}X[tox(t2)]=t1;}
{int t1=sx(a>>32);u32 t2=r4;{u32&r=t2;r=(r+0x3)&0xffffff;}Y[toy(t2)]=t1;}
{int t1=Y[0x3a];b=(i64)(t1)<<32;}
{int t1=Y[0x3b];x0=t1;}
{int v=sx(r7);fc=v>>3&1;}
if(fc){b=((i64)x0<<32);}
{{i64 s=b;int n=16;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{u32 t1=r4;{u32&r=t1;r=(r+n4)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;a=(i64)(4608)<<32;}
{if(a>=b){b=a;fc=0;}else fc=1;x0=12224;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz!=0&&(fz<0)==fv)){b=((i64)x0<<32);}
{int t1=sx(b>>32);u32 t2=r4;{u32&r=t2;r=(r+n4)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r5;{u32&r=t1;r=(r+0x10)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{u32 t1=r5;{u32&r=t1;r=(r+0x11)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=lim(b);a=((i64)x0<<32);x1=t1;}
{set1(b,(int)(b>>32)|(x0));fz=sx(b>>32);fv=0;y0=512;}
{set1(b,(int)(b>>32)^(x0));fz=sx(b>>32);fv=0;}
{bool c=(sx(b>>32)>>9&1)==0;if(c)goto L2aa9;}
{{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{{u64 q=((i64)y0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
goto L2aac;
L2aa9:;{b=a;}
{{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{int t1=sx(b>>32);u32 t2=r5;{u32&r=t2;r=(r+0x11)&0xffffff;}X[tox(t2)]=t1;}
L2aac:;{b=((i64)x1<<32);x0=0;}
{int t1=sx(a>>32);{u64 q=((i64)y0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;r2=(t1)&0xffffff;}
{int t1=sx(a>>32);u32 t2=r4;{u32&r=t2;r=(r+0x4)&0xffffff;}Y[toy(t2)]=t1;}
{int t1=sx(b>>32);u32 t2=r5;{u32&r=t2;r=(r+0x10)&0xffffff;}X[tox(t2)]=t1;}
{int t1=y0;u32 t2=r2;{u32&r=t2;r=agu(r,sx(0xfe),m2);}Y[toy(t2)]=t1;}
{int t1=y0;u32 t2=r2;{u32&r=t2;r=agu(r,sx(0x1fe),m2);}Y[toy(t2)]=t1;}
{int t1=x0;X[tox(r4)]=t1;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;a=(i64)(t2)<<32;}
{{i64 s=a;int n=16;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)2807<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;b=(i64)(t2)<<32;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r1=(t1)&0xffffff;}
{{i64 s=b;int n=16;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{u64 q=((i64)5236<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+1)&0xffffff;{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;x1=t2;}
{int t1=sx(b>>32);b=0;fz=fe=0;fv=0;r2=(t1)&0xffffff;}
{int t1=sx(a>>8);a=((i64)x1<<32);x0=t1;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r1;int t4=Y[aty(t3)];r4=(r4+1)&0xffffff;r1=(r1+n1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;b=(i64)(t2)<<32;y1=t4;}
{int t1=Y[aty(r2)];fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;y1=t1;}
{int t1=y1;u32 t2=r4;{u32&r=t2;r=(r+0x6)&0xffffff;}Y[toy(t2)]=t1;}
{int t1=lim(a);int t2=lim(a);u32 t3=r4;r4=(r4-1)&0xffffff;x0=t1;Y[toy(t3)]=t2;}
{y1=163840;}
{{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;n4=(7)&0xffffff;}
if((fz!=0&&(fz<0)==fv))goto L2ae1;
{u32 t1=r4;{u32&r=t1;r=(r+n4)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{{i64 s=b;int n=3;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{{u64 q=b;fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz!=0&&(fz<0)==fv))goto L2ae1;
{{u64 q=((i64)y1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;y1=65536;}
{{i64 s=a;int n=6;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{a=0;fz=fe=0;fv=0;x1=11057;}
{int t1=lim(b);x0=t1;}
{b=((i64)x0*x0<<9);fv=0;fz=fe=b;set1(a,64);}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=(r-0x7)&0xffffff;}X[tox(t2)]=t1;}
{int t1=sx(a>>32);u32 t2=r4;r4=(r4+n4)&0xffffff;a=((i64)y0<<32);Y[toy(t2)]=t1;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);r4=(r4-1)&0xffffff;b=((i64)y1<<32);x1=t2;y1=t3;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x0=t2;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;a=(i64)(t2)<<32;}
{r4=(r4-1)&0xffffff;}
{{i64 s=a;int n=18;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)32<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{int t1=lim(b);{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;X[tox(r4)]=t1;}
if((fz<0)==fv){a=((i64)x0<<32);}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4-1)&0xffffff;{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;y0=t2;}
{b=0;fz=fe=0;fv=0;n4=(2)&0xffffff;}
goto L2afa;
L2ae1:;{b=0;fz=fe=0;fv=0;y1=-3407872;}
{int t1=Y[aty(r7)];fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;y0=t1;}
{a=(i64)clb(a)<<32;fz=a;fv=0;}
{fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a;set1(b,6);}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{{u64 q=b;fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;n4=(6)&0xffffff;}
if((fz<0)==fv){a=b;}
{set1(b,1);}
{int t1=sx(a>>32);a=b;x0=t1;}
{{u32 s=(a>>32)&0xffffff;int n=(x0&63);fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;}
{set1(b,128);}
{int t1=sx(a>>32);u32 t2=r4;r4=(r4+n4)&0xffffff;{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;Y[toy(t2)]=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4-1)&0xffffff;{u64 q=a;fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=t2;}
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{r4=(r4-1)&0xffffff;{u32 s=(b>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{int t1=sx(a>>32);a=((i64)y0<<32);X[tox(r4)]=t1;}
{{i64 s=a;int n=18;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)32<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;y0=10828;}
if((fz<0)==fv){a=((i64)x0<<32);}
{int t1=y0;u32 t2=r4;{u32&r=t2;r=(r-0xb)&0xffffff;}X[tox(t2)]=t1;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4-1)&0xffffff;{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;y0=t2;}
{n4=(2)&0xffffff;}
L2afa:;{int t1=y0;{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r0=(t1)&0xffffff;}
{int t1=sx(a>>8);a=0;fz=fe=0;fv=0;x0=t1;}
{int t1=sx(b>>32);u32 t2=r4;r4=(r4+n4)&0xffffff;set1(a,~(int)(a>>32));fz=sx(a>>32);fv=0;X[tox(t2)]=t1;}
{bool c=(X[0x6]>>9&1);if(c)goto L2b22;}
{u32 t1=r0;{u32&r=t1;r=(r+0xfe)&0xffffff;}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{int t1=x0;u32 t2=r4;r4=(r4+1)&0xffffff;{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;Y[toy(t2)]=t1;}
if(fz==0)goto L2b15;
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;n0=(256)&0xffffff;}
if(fz==0)goto L2b23;
{u32 t1=r0;{u32&r=t1;r=(r+0x1fe)&0xffffff;}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;b=(i64)(0)<<32;}
if(fz==0)goto L2b2b;
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0){i64 z=fz,e=fe;int v=fv,c=fc;set1(b,~(int)(b>>32));fz=sx(b>>32);fv=0; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4-1)&0xffffff;a=(i64)(t2)<<32;}
L2b0f:;{{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;y0=16640;}
{int t1=lim(b);Y[toy(r4)]=t1;}
{int t1=sx(a>>32);y1=t1;}
goto L1853;
L2b15:;{u32 t1=r0;{u32&r=t1;r=(r+0x1fe)&0xffffff;}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;n0=(256)&0xffffff;}
if(fz==0)goto L2b22;
{a=((i64)x1<<32);}
{{u64 q=((i64)63<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0)goto L2b22;
{r0=(r0+n0)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4-1)&0xffffff;b=0;fz=fe=0;fv=0;a=(i64)(t2)<<32;}
{{u64 q=((i64)1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
goto L2b0f;
L2b22:;SPILL;return;
L2b23:;{u32 t1=r0;{u32&r=t1;r=(r+0x1fe)&0xffffff;}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;a=(i64)(4194304)<<32;}
if(fz!=0)goto L2b2e;
{r4=(r4-1)&0xffffff;{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{int t1=lim(a);Y[toy(r4)]=t1;}
SPILL;return;
L2b2b:;{u32 t1=r4;int t2=X[atx(t1)];r4=(r4-1)&0xffffff;set1(b,~(int)(b>>32));fz=sx(b>>32);fv=0;a=(i64)(t2)<<32;}
{{u64 q=((i64)1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
goto L2b0f;
L2b2e:;{r0=(r0+n0)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4-1)&0xffffff;b=0;fz=fe=0;fv=0;a=(i64)(t2)<<32;}
goto L2b0f;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n1=n1;S.n4=n4;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n1=S.n1;n4=S.n4;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a84_11(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n1=S.n1;u32 n4=S.n4;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
goto L2a84;
L1853:;SPILL;S.flash(0x210,0);return;
L2a84:;{y0=10825;}
{n4=(6)&0xffffff;}
{set1(a,64);}
{{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x0=10871;}
{{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=10933;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=modu(r,-sx(0x7),0x17);}X[tox(t2)]=t1;}
{int t1=y0;u32 t2=r4;{u32&r=t2;r=modu(r,-sx(0x6),0x17);}X[tox(t2)]=t1;}
{int t1=x1;u32 t2=r3;{u32&r=t2;r=wrap(r,-0x2,0xf);}X[tox(t2)]=t1;}
{int t1=sx(a>>32);u32 t2=r4;{u32&r=t2;r=modu(r,sx(0x3),0x17);}Y[toy(t2)]=t1;}
{int t1=Y[0x3a];b=(i64)(t1)<<32;}
{int t1=Y[0x3b];x0=t1;}
{int v=sx(r7);fc=v>>3&1;}
if(fc){b=((i64)x0<<32);}
{{i64 s=b;int n=16;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{u32 t1=r4;{u32&r=t1;r=modu(r,sx(n4),0x17);}int t2=X[atx(t1)];x0=t2;}
{{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;a=(i64)(4608)<<32;}
{if(a>=b){b=a;fc=0;}else fc=1;x0=12224;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz!=0&&(fz<0)==fv)){b=((i64)x0<<32);}
{int t1=sx(b>>32);u32 t2=r4;{u32&r=t2;r=modu(r,sx(n4),0x17);}X[tox(t2)]=t1;}
{u32 t1=r5;{u32&r=t1;r=(r+0x10)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{u32 t1=r5;{u32&r=t1;r=(r+0x11)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=lim(b);a=((i64)x0<<32);x1=t1;}
{set1(b,(int)(b>>32)|(x0));fz=sx(b>>32);fv=0;y0=512;}
{set1(b,(int)(b>>32)^(x0));fz=sx(b>>32);fv=0;}
{bool c=(sx(b>>32)>>9&1)==0;if(c)goto L2aa9;}
{{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{{u64 q=((i64)y0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
goto L2aac;
L2aa9:;{b=a;}
{{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{int t1=sx(b>>32);u32 t2=r5;{u32&r=t2;r=(r+0x11)&0xffffff;}X[tox(t2)]=t1;}
L2aac:;{b=((i64)x1<<32);x0=0;}
{int t1=sx(a>>32);{u64 q=((i64)y0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;r2=(t1)&0xffffff;}
{int t1=sx(a>>32);u32 t2=r4;{u32&r=t2;r=modu(r,sx(0x4),0x17);}Y[toy(t2)]=t1;}
{int t1=sx(b>>32);u32 t2=r5;{u32&r=t2;r=(r+0x10)&0xffffff;}X[tox(t2)]=t1;}
{int t1=y0;u32 t2=r2;{u32&r=t2;r=agu(r,sx(0xfe),m2);}Y[toy(t2)]=t1;}
{int t1=y0;u32 t2=r2;{u32&r=t2;r=agu(r,sx(0x1fe),m2);}Y[toy(t2)]=t1;}
{int t1=x0;X[tox(r4)]=t1;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=wrap(r7,1,0x1f);a=(i64)(t2)<<32;}
{{i64 s=a;int n=16;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)2807<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=wrap(r7,1,0x1f);b=(i64)(t2)<<32;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r1=(t1)&0xffffff;}
{{i64 s=b;int n=16;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{u64 q=((i64)5236<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+1)&0xffffff;{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;x1=t2;}
{int t1=sx(b>>32);b=0;fz=fe=0;fv=0;r2=(t1)&0xffffff;}
{int t1=sx(a>>8);a=((i64)x1<<32);x0=t1;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r1;int t4=Y[aty(t3)];r4=modu(r4,sx(1),0x17);r1=(r1+n1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;b=(i64)(t2)<<32;y1=t4;}
{int t1=Y[aty(r2)];fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;y1=t1;}
{int t1=y1;u32 t2=r4;{u32&r=t2;r=modu(r,sx(0x6),0x17);}Y[toy(t2)]=t1;}
{int t1=lim(a);int t2=lim(a);u32 t3=r4;r4=modu(r4,-sx(1),0x17);x0=t1;Y[toy(t3)]=t2;}
{y1=163840;}
{{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;n4=(7)&0xffffff;}
if((fz!=0&&(fz<0)==fv))goto L2ae1;
{u32 t1=r4;{u32&r=t1;r=modu(r,sx(n4),0x17);}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{{i64 s=b;int n=3;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{{u64 q=b;fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz!=0&&(fz<0)==fv))goto L2ae1;
{{u64 q=((i64)y1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;y1=65536;}
{{i64 s=a;int n=6;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{a=0;fz=fe=0;fv=0;x1=11057;}
{int t1=lim(b);x0=t1;}
{b=((i64)x0*x0<<9);fv=0;fz=fe=b;set1(a,64);}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=modu(r,-sx(0x7),0x17);}X[tox(t2)]=t1;}
{int t1=sx(a>>32);u32 t2=r4;r4=modu(r4,sx(n4),0x17);a=((i64)y0<<32);Y[toy(t2)]=t1;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);r4=modu(r4,-sx(1),0x17);b=((i64)y1<<32);x1=t2;y1=t3;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=modu(r4,-sx(1),0x17);fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x0=t2;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=wrap(r7,1,0x1f);a=(i64)(t2)<<32;}
{r4=modu(r4,-sx(1),0x17);}
{{i64 s=a;int n=18;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)32<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{int t1=lim(b);{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;X[tox(r4)]=t1;}
if((fz<0)==fv){a=((i64)x0<<32);}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=modu(r4,-sx(1),0x17);{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;y0=t2;}
{b=0;fz=fe=0;fv=0;n4=(2)&0xffffff;}
goto L2afa;
L2ae1:;{b=0;fz=fe=0;fv=0;y1=-3407872;}
{int t1=Y[aty(r7)];fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;y0=t1;}
{a=(i64)clb(a)<<32;fz=a;fv=0;}
{fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a;set1(b,6);}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{{u64 q=b;fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;n4=(6)&0xffffff;}
if((fz<0)==fv){a=b;}
{set1(b,1);}
{int t1=sx(a>>32);a=b;x0=t1;}
{{u32 s=(a>>32)&0xffffff;int n=(x0&63);fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;}
{set1(b,128);}
{int t1=sx(a>>32);u32 t2=r4;r4=modu(r4,sx(n4),0x17);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;Y[toy(t2)]=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=modu(r4,-sx(1),0x17);{u64 q=a;fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=t2;}
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{r4=modu(r4,-sx(1),0x17);{u32 s=(b>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{int t1=sx(a>>32);a=((i64)y0<<32);X[tox(r4)]=t1;}
{{i64 s=a;int n=18;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)32<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;y0=10828;}
if((fz<0)==fv){a=((i64)x0<<32);}
{int t1=y0;u32 t2=r4;{u32&r=t2;r=modu(r,-sx(0xb),0x17);}X[tox(t2)]=t1;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=modu(r4,-sx(1),0x17);{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;y0=t2;}
{n4=(2)&0xffffff;}
L2afa:;{int t1=y0;{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r0=(t1)&0xffffff;}
{int t1=sx(a>>8);a=0;fz=fe=0;fv=0;x0=t1;}
{int t1=sx(b>>32);u32 t2=r4;r4=modu(r4,sx(n4),0x17);set1(a,~(int)(a>>32));fz=sx(a>>32);fv=0;X[tox(t2)]=t1;}
{bool c=(X[0x6]>>9&1);if(c)goto L2b22;}
{u32 t1=r0;{u32&r=t1;r=modu(r,sx(0xfe),0x17);}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{int t1=x0;u32 t2=r4;r4=modu(r4,sx(1),0x17);{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;Y[toy(t2)]=t1;}
if(fz==0)goto L2b15;
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;n0=(256)&0xffffff;}
if(fz==0)goto L2b23;
{u32 t1=r0;{u32&r=t1;r=modu(r,sx(0x1fe),0x17);}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;b=(i64)(0)<<32;}
if(fz==0)goto L2b2b;
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0){i64 z=fz,e=fe;int v=fv,c=fc;set1(b,~(int)(b>>32));fz=sx(b>>32);fv=0; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r4;int t2=X[atx(t1)];r4=modu(r4,-sx(1),0x17);a=(i64)(t2)<<32;}
L2b0f:;{{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;y0=16640;}
{int t1=lim(b);Y[toy(r4)]=t1;}
{int t1=sx(a>>32);y1=t1;}
goto L1853;
L2b15:;{u32 t1=r0;{u32&r=t1;r=modu(r,sx(0x1fe),0x17);}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;n0=(256)&0xffffff;}
if(fz==0)goto L2b22;
{a=((i64)x1<<32);}
{{u64 q=((i64)63<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0)goto L2b22;
{r0=modu(r0,sx(n0),0x17);}
{u32 t1=r4;int t2=X[atx(t1)];r4=modu(r4,-sx(1),0x17);b=0;fz=fe=0;fv=0;a=(i64)(t2)<<32;}
{{u64 q=((i64)1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
goto L2b0f;
L2b22:;SPILL;return;
L2b23:;{u32 t1=r0;{u32&r=t1;r=modu(r,sx(0x1fe),0x17);}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;a=(i64)(4194304)<<32;}
if(fz!=0)goto L2b2e;
{r4=modu(r4,-sx(1),0x17);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{int t1=lim(a);Y[toy(r4)]=t1;}
SPILL;return;
L2b2b:;{u32 t1=r4;int t2=X[atx(t1)];r4=modu(r4,-sx(1),0x17);set1(b,~(int)(b>>32));fz=sx(b>>32);fv=0;a=(i64)(t2)<<32;}
{{u64 q=((i64)1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
goto L2b0f;
L2b2e:;{r0=modu(r0,sx(n0),0x17);}
{u32 t1=r4;int t2=X[atx(t1)];r4=modu(r4,-sx(1),0x17);b=0;fz=fe=0;fv=0;a=(i64)(t2)<<32;}
goto L2b0f;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n1=n1;S.n4=n4;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n1=S.n1;n4=S.n4;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a84_12(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n1=S.n1;u32 n4=S.n4;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
goto L2a84;
L1853:;SPILL;S.flash(0x210,0);return;
L2a84:;{y0=10825;}
{n4=(6)&0xffffff;}
{set1(a,64);}
{{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x0=10871;}
{{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=10933;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=wrap(r,-0x7,0xf);}X[tox(t2)]=t1;}
{int t1=y0;u32 t2=r4;{u32&r=t2;r=wrap(r,-0x6,0xf);}X[tox(t2)]=t1;}
{int t1=x1;u32 t2=r3;{u32&r=t2;r=wrap(r,-0x2,0x7);}X[tox(t2)]=t1;}
{int t1=sx(a>>32);u32 t2=r4;{u32&r=t2;r=wrap(r,0x3,0xf);}Y[toy(t2)]=t1;}
{int t1=Y[0x3a];b=(i64)(t1)<<32;}
{int t1=Y[0x3b];x0=t1;}
{int v=sx(r7);fc=v>>3&1;}
if(fc){b=((i64)x0<<32);}
{{i64 s=b;int n=16;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{u32 t1=r4;{u32&r=t1;r=wrap(r,(int)n4,0xf);}int t2=X[atx(t1)];x0=t2;}
{{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;a=(i64)(4608)<<32;}
{if(a>=b){b=a;fc=0;}else fc=1;x0=12224;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz!=0&&(fz<0)==fv)){b=((i64)x0<<32);}
{int t1=sx(b>>32);u32 t2=r4;{u32&r=t2;r=wrap(r,(int)n4,0xf);}X[tox(t2)]=t1;}
{u32 t1=r5;{u32&r=t1;r=(r+0x10)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{u32 t1=r5;{u32&r=t1;r=(r+0x11)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=lim(b);a=((i64)x0<<32);x1=t1;}
{set1(b,(int)(b>>32)|(x0));fz=sx(b>>32);fv=0;y0=512;}
{set1(b,(int)(b>>32)^(x0));fz=sx(b>>32);fv=0;}
{bool c=(sx(b>>32)>>9&1)==0;if(c)goto L2aa9;}
{{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{{u64 q=((i64)y0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
goto L2aac;
L2aa9:;{b=a;}
{{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{int t1=sx(b>>32);u32 t2=r5;{u32&r=t2;r=(r+0x11)&0xffffff;}X[tox(t2)]=t1;}
L2aac:;{b=((i64)x1<<32);x0=0;}
{int t1=sx(a>>32);{u64 q=((i64)y0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;r2=(t1)&0xffffff;}
{int t1=sx(a>>32);u32 t2=r4;{u32&r=t2;r=wrap(r,0x4,0xf);}Y[toy(t2)]=t1;}
{int t1=sx(b>>32);u32 t2=r5;{u32&r=t2;r=(r+0x10)&0xffffff;}X[tox(t2)]=t1;}
{int t1=y0;u32 t2=r2;{u32&r=t2;r=agu(r,sx(0xfe),m2);}Y[toy(t2)]=t1;}
{int t1=y0;u32 t2=r2;{u32&r=t2;r=agu(r,sx(0x1fe),m2);}Y[toy(t2)]=t1;}
{int t1=x0;X[tox(r4)]=t1;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;a=(i64)(t2)<<32;}
{{i64 s=a;int n=16;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)2807<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;b=(i64)(t2)<<32;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r1=(t1)&0xffffff;}
{{i64 s=b;int n=16;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{u64 q=((i64)5236<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+1)&0xffffff;{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;x1=t2;}
{int t1=sx(b>>32);b=0;fz=fe=0;fv=0;r2=(t1)&0xffffff;}
{int t1=sx(a>>8);a=((i64)x1<<32);x0=t1;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r1;int t4=Y[aty(t3)];r4=wrap(r4,1,0xf);r1=(r1+n1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;b=(i64)(t2)<<32;y1=t4;}
{int t1=Y[aty(r2)];fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;y1=t1;}
{int t1=y1;u32 t2=r4;{u32&r=t2;r=wrap(r,0x6,0xf);}Y[toy(t2)]=t1;}
{int t1=lim(a);int t2=lim(a);u32 t3=r4;r4=wrap(r4,-1,0xf);x0=t1;Y[toy(t3)]=t2;}
{y1=163840;}
{{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;n4=(7)&0xffffff;}
if((fz!=0&&(fz<0)==fv))goto L2ae1;
{u32 t1=r4;{u32&r=t1;r=wrap(r,(int)n4,0xf);}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{{i64 s=b;int n=3;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{{u64 q=b;fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz!=0&&(fz<0)==fv))goto L2ae1;
{{u64 q=((i64)y1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;y1=65536;}
{{i64 s=a;int n=6;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{a=0;fz=fe=0;fv=0;x1=11057;}
{int t1=lim(b);x0=t1;}
{b=((i64)x0*x0<<9);fv=0;fz=fe=b;set1(a,64);}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=wrap(r,-0x7,0xf);}X[tox(t2)]=t1;}
{int t1=sx(a>>32);u32 t2=r4;r4=wrap(r4,(int)n4,0xf);a=((i64)y0<<32);Y[toy(t2)]=t1;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);r4=wrap(r4,-1,0xf);b=((i64)y1<<32);x1=t2;y1=t3;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=wrap(r4,-1,0xf);fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x0=t2;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;a=(i64)(t2)<<32;}
{r4=wrap(r4,-1,0xf);}
{{i64 s=a;int n=18;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)32<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{int t1=lim(b);{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;X[tox(r4)]=t1;}
if((fz<0)==fv){a=((i64)x0<<32);}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=wrap(r4,-1,0xf);{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;y0=t2;}
{b=0;fz=fe=0;fv=0;n4=(2)&0xffffff;}
goto L2afa;
L2ae1:;{b=0;fz=fe=0;fv=0;y1=-3407872;}
{int t1=Y[aty(r7)];fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;y0=t1;}
{a=(i64)clb(a)<<32;fz=a;fv=0;}
{fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a;set1(b,6);}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{{u64 q=b;fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;n4=(6)&0xffffff;}
if((fz<0)==fv){a=b;}
{set1(b,1);}
{int t1=sx(a>>32);a=b;x0=t1;}
{{u32 s=(a>>32)&0xffffff;int n=(x0&63);fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;}
{set1(b,128);}
{int t1=sx(a>>32);u32 t2=r4;r4=wrap(r4,(int)n4,0xf);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;Y[toy(t2)]=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=wrap(r4,-1,0xf);{u64 q=a;fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=t2;}
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{r4=wrap(r4,-1,0xf);{u32 s=(b>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{int t1=sx(a>>32);a=((i64)y0<<32);X[tox(r4)]=t1;}
{{i64 s=a;int n=18;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)32<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;y0=10828;}
if((fz<0)==fv){a=((i64)x0<<32);}
{int t1=y0;u32 t2=r4;{u32&r=t2;r=wrap(r,-0xb,0xf);}X[tox(t2)]=t1;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=wrap(r4,-1,0xf);{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;y0=t2;}
{n4=(2)&0xffffff;}
L2afa:;{int t1=y0;{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r0=(t1)&0xffffff;}
{int t1=sx(a>>8);a=0;fz=fe=0;fv=0;x0=t1;}
{int t1=sx(b>>32);u32 t2=r4;r4=wrap(r4,(int)n4,0xf);set1(a,~(int)(a>>32));fz=sx(a>>32);fv=0;X[tox(t2)]=t1;}
{bool c=(X[0x6]>>9&1);if(c)goto L2b22;}
{u32 t1=r0;{u32&r=t1;r=wrap(r,0xfe,0xf);}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{int t1=x0;u32 t2=r4;r4=wrap(r4,1,0xf);{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;Y[toy(t2)]=t1;}
if(fz==0)goto L2b15;
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;n0=(256)&0xffffff;}
if(fz==0)goto L2b23;
{u32 t1=r0;{u32&r=t1;r=wrap(r,0x1fe,0xf);}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;b=(i64)(0)<<32;}
if(fz==0)goto L2b2b;
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0){i64 z=fz,e=fe;int v=fv,c=fc;set1(b,~(int)(b>>32));fz=sx(b>>32);fv=0; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r4;int t2=X[atx(t1)];r4=wrap(r4,-1,0xf);a=(i64)(t2)<<32;}
L2b0f:;{{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;y0=16640;}
{int t1=lim(b);Y[toy(r4)]=t1;}
{int t1=sx(a>>32);y1=t1;}
goto L1853;
L2b15:;{u32 t1=r0;{u32&r=t1;r=wrap(r,0x1fe,0xf);}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;n0=(256)&0xffffff;}
if(fz==0)goto L2b22;
{a=((i64)x1<<32);}
{{u64 q=((i64)63<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0)goto L2b22;
{r0=wrap(r0,(int)n0,0xf);}
{u32 t1=r4;int t2=X[atx(t1)];r4=wrap(r4,-1,0xf);b=0;fz=fe=0;fv=0;a=(i64)(t2)<<32;}
{{u64 q=((i64)1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
goto L2b0f;
L2b22:;SPILL;return;
L2b23:;{u32 t1=r0;{u32&r=t1;r=wrap(r,0x1fe,0xf);}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;a=(i64)(4194304)<<32;}
if(fz!=0)goto L2b2e;
{r4=wrap(r4,-1,0xf);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{int t1=lim(a);Y[toy(r4)]=t1;}
SPILL;return;
L2b2b:;{u32 t1=r4;int t2=X[atx(t1)];r4=wrap(r4,-1,0xf);set1(b,~(int)(b>>32));fz=sx(b>>32);fv=0;a=(i64)(t2)<<32;}
{{u64 q=((i64)1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
goto L2b0f;
L2b2e:;{r0=wrap(r0,(int)n0,0xf);}
{u32 t1=r4;int t2=X[atx(t1)];r4=wrap(r4,-1,0xf);b=0;fz=fe=0;fv=0;a=(i64)(t2)<<32;}
goto L2b0f;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n1=n1;S.n4=n4;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n1=S.n1;n4=S.n4;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a84_13(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n1=S.n1;u32 n4=S.n4;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
goto L2a84;
L1853:;SPILL;S.flash(0x210,0);return;
L2a84:;{y0=10825;}
{n4=(6)&0xffffff;}
{set1(a,64);}
{{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x0=10871;}
{{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=10933;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=wrap(r,-0x7,0x1f);}X[tox(t2)]=t1;}
{int t1=y0;u32 t2=r4;{u32&r=t2;r=wrap(r,-0x6,0x1f);}X[tox(t2)]=t1;}
{int t1=x1;u32 t2=r3;{u32&r=t2;r=modu(r,-sx(0x2),0x17);}X[tox(t2)]=t1;}
{int t1=sx(a>>32);u32 t2=r4;{u32&r=t2;r=wrap(r,0x3,0x1f);}Y[toy(t2)]=t1;}
{int t1=Y[0x3a];b=(i64)(t1)<<32;}
{int t1=Y[0x3b];x0=t1;}
{int v=sx(r7);fc=v>>3&1;}
if(fc){b=((i64)x0<<32);}
{{i64 s=b;int n=16;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{u32 t1=r4;{u32&r=t1;r=wrap(r,(int)n4,0x1f);}int t2=X[atx(t1)];x0=t2;}
{{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;a=(i64)(4608)<<32;}
{if(a>=b){b=a;fc=0;}else fc=1;x0=12224;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz!=0&&(fz<0)==fv)){b=((i64)x0<<32);}
{int t1=sx(b>>32);u32 t2=r4;{u32&r=t2;r=wrap(r,(int)n4,0x1f);}X[tox(t2)]=t1;}
{u32 t1=r5;{u32&r=t1;r=(r+0x10)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{u32 t1=r5;{u32&r=t1;r=(r+0x11)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=lim(b);a=((i64)x0<<32);x1=t1;}
{set1(b,(int)(b>>32)|(x0));fz=sx(b>>32);fv=0;y0=512;}
{set1(b,(int)(b>>32)^(x0));fz=sx(b>>32);fv=0;}
{bool c=(sx(b>>32)>>9&1)==0;if(c)goto L2aa9;}
{{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{{u64 q=((i64)y0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
goto L2aac;
L2aa9:;{b=a;}
{{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{int t1=sx(b>>32);u32 t2=r5;{u32&r=t2;r=(r+0x11)&0xffffff;}X[tox(t2)]=t1;}
L2aac:;{b=((i64)x1<<32);x0=0;}
{int t1=sx(a>>32);{u64 q=((i64)y0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;r2=(t1)&0xffffff;}
{int t1=sx(a>>32);u32 t2=r4;{u32&r=t2;r=wrap(r,0x4,0x1f);}Y[toy(t2)]=t1;}
{int t1=sx(b>>32);u32 t2=r5;{u32&r=t2;r=(r+0x10)&0xffffff;}X[tox(t2)]=t1;}
{int t1=y0;u32 t2=r2;{u32&r=t2;r=agu(r,sx(0xfe),m2);}Y[toy(t2)]=t1;}
{int t1=y0;u32 t2=r2;{u32&r=t2;r=agu(r,sx(0x1fe),m2);}Y[toy(t2)]=t1;}
{int t1=x0;X[tox(r4)]=t1;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=modu(r7,sx(1),0x2f);a=(i64)(t2)<<32;}
{{i64 s=a;int n=16;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)2807<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=modu(r7,sx(1),0x2f);b=(i64)(t2)<<32;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r1=(t1)&0xffffff;}
{{i64 s=b;int n=16;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{u64 q=((i64)5236<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+1)&0xffffff;{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;x1=t2;}
{int t1=sx(b>>32);b=0;fz=fe=0;fv=0;r2=(t1)&0xffffff;}
{int t1=sx(a>>8);a=((i64)x1<<32);x0=t1;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r1;int t4=Y[aty(t3)];r4=wrap(r4,1,0x1f);r1=(r1+n1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;b=(i64)(t2)<<32;y1=t4;}
{int t1=Y[aty(r2)];fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;y1=t1;}
{int t1=y1;u32 t2=r4;{u32&r=t2;r=wrap(r,0x6,0x1f);}Y[toy(t2)]=t1;}
{int t1=lim(a);int t2=lim(a);u32 t3=r4;r4=wrap(r4,-1,0x1f);x0=t1;Y[toy(t3)]=t2;}
{y1=163840;}
{{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;n4=(7)&0xffffff;}
if((fz!=0&&(fz<0)==fv))goto L2ae1;
{u32 t1=r4;{u32&r=t1;r=wrap(r,(int)n4,0x1f);}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{{i64 s=b;int n=3;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{{u64 q=b;fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz!=0&&(fz<0)==fv))goto L2ae1;
{{u64 q=((i64)y1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;y1=65536;}
{{i64 s=a;int n=6;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{a=0;fz=fe=0;fv=0;x1=11057;}
{int t1=lim(b);x0=t1;}
{b=((i64)x0*x0<<9);fv=0;fz=fe=b;set1(a,64);}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=wrap(r,-0x7,0x1f);}X[tox(t2)]=t1;}
{int t1=sx(a>>32);u32 t2=r4;r4=wrap(r4,(int)n4,0x1f);a=((i64)y0<<32);Y[toy(t2)]=t1;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);r4=wrap(r4,-1,0x1f);b=((i64)y1<<32);x1=t2;y1=t3;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=wrap(r4,-1,0x1f);fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x0=t2;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=modu(r7,sx(1),0x2f);a=(i64)(t2)<<32;}
{r4=wrap(r4,-1,0x1f);}
{{i64 s=a;int n=18;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)32<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{int t1=lim(b);{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;X[tox(r4)]=t1;}
if((fz<0)==fv){a=((i64)x0<<32);}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=wrap(r4,-1,0x1f);{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;y0=t2;}
{b=0;fz=fe=0;fv=0;n4=(2)&0xffffff;}
goto L2afa;
L2ae1:;{b=0;fz=fe=0;fv=0;y1=-3407872;}
{int t1=Y[aty(r7)];fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;y0=t1;}
{a=(i64)clb(a)<<32;fz=a;fv=0;}
{fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a;set1(b,6);}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{{u64 q=b;fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;n4=(6)&0xffffff;}
if((fz<0)==fv){a=b;}
{set1(b,1);}
{int t1=sx(a>>32);a=b;x0=t1;}
{{u32 s=(a>>32)&0xffffff;int n=(x0&63);fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;}
{set1(b,128);}
{int t1=sx(a>>32);u32 t2=r4;r4=wrap(r4,(int)n4,0x1f);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;Y[toy(t2)]=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=wrap(r4,-1,0x1f);{u64 q=a;fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=t2;}
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{r4=wrap(r4,-1,0x1f);{u32 s=(b>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{int t1=sx(a>>32);a=((i64)y0<<32);X[tox(r4)]=t1;}
{{i64 s=a;int n=18;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)32<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;y0=10828;}
if((fz<0)==fv){a=((i64)x0<<32);}
{int t1=y0;u32 t2=r4;{u32&r=t2;r=wrap(r,-0xb,0x1f);}X[tox(t2)]=t1;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=wrap(r4,-1,0x1f);{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;y0=t2;}
{n4=(2)&0xffffff;}
L2afa:;{int t1=y0;{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r0=(t1)&0xffffff;}
{int t1=sx(a>>8);a=0;fz=fe=0;fv=0;x0=t1;}
{int t1=sx(b>>32);u32 t2=r4;r4=wrap(r4,(int)n4,0x1f);set1(a,~(int)(a>>32));fz=sx(a>>32);fv=0;X[tox(t2)]=t1;}
{bool c=(X[0x6]>>9&1);if(c)goto L2b22;}
{u32 t1=r0;{u32&r=t1;r=wrap(r,0xfe,0x1f);}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{int t1=x0;u32 t2=r4;r4=wrap(r4,1,0x1f);{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;Y[toy(t2)]=t1;}
if(fz==0)goto L2b15;
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;n0=(256)&0xffffff;}
if(fz==0)goto L2b23;
{u32 t1=r0;{u32&r=t1;r=wrap(r,0x1fe,0x1f);}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;b=(i64)(0)<<32;}
if(fz==0)goto L2b2b;
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0){i64 z=fz,e=fe;int v=fv,c=fc;set1(b,~(int)(b>>32));fz=sx(b>>32);fv=0; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r4;int t2=X[atx(t1)];r4=wrap(r4,-1,0x1f);a=(i64)(t2)<<32;}
L2b0f:;{{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;y0=16640;}
{int t1=lim(b);Y[toy(r4)]=t1;}
{int t1=sx(a>>32);y1=t1;}
goto L1853;
L2b15:;{u32 t1=r0;{u32&r=t1;r=wrap(r,0x1fe,0x1f);}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;n0=(256)&0xffffff;}
if(fz==0)goto L2b22;
{a=((i64)x1<<32);}
{{u64 q=((i64)63<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0)goto L2b22;
{r0=wrap(r0,(int)n0,0x1f);}
{u32 t1=r4;int t2=X[atx(t1)];r4=wrap(r4,-1,0x1f);b=0;fz=fe=0;fv=0;a=(i64)(t2)<<32;}
{{u64 q=((i64)1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
goto L2b0f;
L2b22:;SPILL;return;
L2b23:;{u32 t1=r0;{u32&r=t1;r=wrap(r,0x1fe,0x1f);}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;a=(i64)(4194304)<<32;}
if(fz!=0)goto L2b2e;
{r4=wrap(r4,-1,0x1f);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{int t1=lim(a);Y[toy(r4)]=t1;}
SPILL;return;
L2b2b:;{u32 t1=r4;int t2=X[atx(t1)];r4=wrap(r4,-1,0x1f);set1(b,~(int)(b>>32));fz=sx(b>>32);fv=0;a=(i64)(t2)<<32;}
{{u64 q=((i64)1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
goto L2b0f;
L2b2e:;{r0=wrap(r0,(int)n0,0x1f);}
{u32 t1=r4;int t2=X[atx(t1)];r4=wrap(r4,-1,0x1f);b=0;fz=fe=0;fv=0;a=(i64)(t2)<<32;}
goto L2b0f;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r7=r7;S.n0=n0;S.n1=n1;S.n4=n4;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r7=S.r7;n0=S.n0;n1=S.n1;n4=S.n4;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2ab5(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r7=S.r7;u32 n0=S.n0;u32 n1=S.n1;u32 n4=S.n4;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
goto L2ab5;
L1853:;SPILL;S.flash(0x210,0);return;
L2ab5:;{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;a=(i64)(t2)<<32;}
{{i64 s=a;int n=16;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)2807<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;b=(i64)(t2)<<32;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r1=(t1)&0xffffff;}
{{i64 s=b;int n=16;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{u64 q=((i64)5236<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+1)&0xffffff;{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;x1=t2;}
{int t1=sx(b>>32);b=0;fz=fe=0;fv=0;r2=(t1)&0xffffff;}
{int t1=sx(a>>8);a=((i64)x1<<32);x0=t1;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r1;int t4=Y[aty(t3)];r4=(r4+1)&0xffffff;r1=(r1+n1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;b=(i64)(t2)<<32;y1=t4;}
{int t1=Y[aty(r2)];fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;y1=t1;}
{int t1=y1;u32 t2=r4;{u32&r=t2;r=(r+0x6)&0xffffff;}Y[toy(t2)]=t1;}
{int t1=lim(a);int t2=lim(a);u32 t3=r4;r4=(r4-1)&0xffffff;x0=t1;Y[toy(t3)]=t2;}
{y1=163840;}
{{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;n4=(7)&0xffffff;}
if((fz!=0&&(fz<0)==fv))goto L2ae1;
{u32 t1=r4;{u32&r=t1;r=(r+n4)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{{i64 s=b;int n=3;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{{u64 q=b;fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz!=0&&(fz<0)==fv))goto L2ae1;
{{u64 q=((i64)y1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;y1=65536;}
{{i64 s=a;int n=6;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{a=0;fz=fe=0;fv=0;x1=11057;}
{int t1=lim(b);x0=t1;}
{b=((i64)x0*x0<<9);fv=0;fz=fe=b;set1(a,64);}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=(r-0x7)&0xffffff;}X[tox(t2)]=t1;}
{int t1=sx(a>>32);u32 t2=r4;r4=(r4+n4)&0xffffff;a=((i64)y0<<32);Y[toy(t2)]=t1;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);r4=(r4-1)&0xffffff;b=((i64)y1<<32);x1=t2;y1=t3;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x0=t2;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;a=(i64)(t2)<<32;}
{r4=(r4-1)&0xffffff;}
{{i64 s=a;int n=18;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)32<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{int t1=lim(b);{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;X[tox(r4)]=t1;}
if((fz<0)==fv){a=((i64)x0<<32);}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4-1)&0xffffff;{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;y0=t2;}
{b=0;fz=fe=0;fv=0;n4=(2)&0xffffff;}
goto L2afa;
L2ae1:;{b=0;fz=fe=0;fv=0;y1=-3407872;}
{int t1=Y[aty(r7)];fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;y0=t1;}
{a=(i64)clb(a)<<32;fz=a;fv=0;}
{fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a;set1(b,6);}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{{u64 q=b;fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;n4=(6)&0xffffff;}
if((fz<0)==fv){a=b;}
{set1(b,1);}
{int t1=sx(a>>32);a=b;x0=t1;}
{{u32 s=(a>>32)&0xffffff;int n=(x0&63);fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;}
{set1(b,128);}
{int t1=sx(a>>32);u32 t2=r4;r4=(r4+n4)&0xffffff;{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;Y[toy(t2)]=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4-1)&0xffffff;{u64 q=a;fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=t2;}
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{r4=(r4-1)&0xffffff;{u32 s=(b>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{int t1=sx(a>>32);a=((i64)y0<<32);X[tox(r4)]=t1;}
{{i64 s=a;int n=18;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)32<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;y0=10828;}
if((fz<0)==fv){a=((i64)x0<<32);}
{int t1=y0;u32 t2=r4;{u32&r=t2;r=(r-0xb)&0xffffff;}X[tox(t2)]=t1;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4-1)&0xffffff;{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;y0=t2;}
{n4=(2)&0xffffff;}
L2afa:;{int t1=y0;{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r0=(t1)&0xffffff;}
{int t1=sx(a>>8);a=0;fz=fe=0;fv=0;x0=t1;}
{int t1=sx(b>>32);u32 t2=r4;r4=(r4+n4)&0xffffff;set1(a,~(int)(a>>32));fz=sx(a>>32);fv=0;X[tox(t2)]=t1;}
{bool c=(X[0x6]>>9&1);if(c)goto L2b22;}
{u32 t1=r0;{u32&r=t1;r=(r+0xfe)&0xffffff;}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{int t1=x0;u32 t2=r4;r4=(r4+1)&0xffffff;{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;Y[toy(t2)]=t1;}
if(fz==0)goto L2b15;
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;n0=(256)&0xffffff;}
if(fz==0)goto L2b23;
{u32 t1=r0;{u32&r=t1;r=(r+0x1fe)&0xffffff;}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;b=(i64)(0)<<32;}
if(fz==0)goto L2b2b;
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0){i64 z=fz,e=fe;int v=fv,c=fc;set1(b,~(int)(b>>32));fz=sx(b>>32);fv=0; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4-1)&0xffffff;a=(i64)(t2)<<32;}
L2b0f:;{{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;y0=16640;}
{int t1=lim(b);Y[toy(r4)]=t1;}
{int t1=sx(a>>32);y1=t1;}
goto L1853;
L2b15:;{u32 t1=r0;{u32&r=t1;r=(r+0x1fe)&0xffffff;}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;n0=(256)&0xffffff;}
if(fz==0)goto L2b22;
{a=((i64)x1<<32);}
{{u64 q=((i64)63<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0)goto L2b22;
{r0=(r0+n0)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4-1)&0xffffff;b=0;fz=fe=0;fv=0;a=(i64)(t2)<<32;}
{{u64 q=((i64)1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
goto L2b0f;
L2b22:;SPILL;return;
L2b23:;{u32 t1=r0;{u32&r=t1;r=(r+0x1fe)&0xffffff;}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;a=(i64)(4194304)<<32;}
if(fz!=0)goto L2b2e;
{r4=(r4-1)&0xffffff;{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{int t1=lim(a);Y[toy(r4)]=t1;}
SPILL;return;
L2b2b:;{u32 t1=r4;int t2=X[atx(t1)];r4=(r4-1)&0xffffff;set1(b,~(int)(b>>32));fz=sx(b>>32);fv=0;a=(i64)(t2)<<32;}
{{u64 q=((i64)1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
goto L2b0f;
L2b2e:;{r0=(r0+n0)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4-1)&0xffffff;b=0;fz=fe=0;fv=0;a=(i64)(t2)<<32;}
goto L2b0f;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r7=r7;S.n0=n0;S.n1=n1;S.n4=n4;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r7=S.r7;n0=S.n0;n1=S.n1;n4=S.n4;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2ab5_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r7=S.r7;u32 n0=S.n0;u32 n1=S.n1;u32 n4=S.n4;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
goto L2ab5;
L1853:;SPILL;S.flash(0x210,0);return;
L2ab5:;{u32 t1=r7;int t2=Y[aty(t1)];r7=wrap(r7,1,0x1f);a=(i64)(t2)<<32;}
{{i64 s=a;int n=16;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)2807<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=wrap(r7,1,0x1f);b=(i64)(t2)<<32;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r1=(t1)&0xffffff;}
{{i64 s=b;int n=16;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{u64 q=((i64)5236<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+1)&0xffffff;{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;x1=t2;}
{int t1=sx(b>>32);b=0;fz=fe=0;fv=0;r2=(t1)&0xffffff;}
{int t1=sx(a>>8);a=((i64)x1<<32);x0=t1;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r1;int t4=Y[aty(t3)];r4=modu(r4,sx(1),0x17);r1=(r1+n1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;b=(i64)(t2)<<32;y1=t4;}
{int t1=Y[aty(r2)];fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;y1=t1;}
{int t1=y1;u32 t2=r4;{u32&r=t2;r=modu(r,sx(0x6),0x17);}Y[toy(t2)]=t1;}
{int t1=lim(a);int t2=lim(a);u32 t3=r4;r4=modu(r4,-sx(1),0x17);x0=t1;Y[toy(t3)]=t2;}
{y1=163840;}
{{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;n4=(7)&0xffffff;}
if((fz!=0&&(fz<0)==fv))goto L2ae1;
{u32 t1=r4;{u32&r=t1;r=modu(r,sx(n4),0x17);}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{{i64 s=b;int n=3;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{{u64 q=b;fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz!=0&&(fz<0)==fv))goto L2ae1;
{{u64 q=((i64)y1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;y1=65536;}
{{i64 s=a;int n=6;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{a=0;fz=fe=0;fv=0;x1=11057;}
{int t1=lim(b);x0=t1;}
{b=((i64)x0*x0<<9);fv=0;fz=fe=b;set1(a,64);}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=modu(r,-sx(0x7),0x17);}X[tox(t2)]=t1;}
{int t1=sx(a>>32);u32 t2=r4;r4=modu(r4,sx(n4),0x17);a=((i64)y0<<32);Y[toy(t2)]=t1;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);r4=modu(r4,-sx(1),0x17);b=((i64)y1<<32);x1=t2;y1=t3;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=modu(r4,-sx(1),0x17);fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x0=t2;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=wrap(r7,1,0x1f);a=(i64)(t2)<<32;}
{r4=modu(r4,-sx(1),0x17);}
{{i64 s=a;int n=18;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)32<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{int t1=lim(b);{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;X[tox(r4)]=t1;}
if((fz<0)==fv){a=((i64)x0<<32);}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=modu(r4,-sx(1),0x17);{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;y0=t2;}
{b=0;fz=fe=0;fv=0;n4=(2)&0xffffff;}
goto L2afa;
L2ae1:;{b=0;fz=fe=0;fv=0;y1=-3407872;}
{int t1=Y[aty(r7)];fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;y0=t1;}
{a=(i64)clb(a)<<32;fz=a;fv=0;}
{fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a;set1(b,6);}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{{u64 q=b;fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;n4=(6)&0xffffff;}
if((fz<0)==fv){a=b;}
{set1(b,1);}
{int t1=sx(a>>32);a=b;x0=t1;}
{{u32 s=(a>>32)&0xffffff;int n=(x0&63);fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;}
{set1(b,128);}
{int t1=sx(a>>32);u32 t2=r4;r4=modu(r4,sx(n4),0x17);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;Y[toy(t2)]=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=modu(r4,-sx(1),0x17);{u64 q=a;fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=t2;}
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{r4=modu(r4,-sx(1),0x17);{u32 s=(b>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{int t1=sx(a>>32);a=((i64)y0<<32);X[tox(r4)]=t1;}
{{i64 s=a;int n=18;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)32<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;y0=10828;}
if((fz<0)==fv){a=((i64)x0<<32);}
{int t1=y0;u32 t2=r4;{u32&r=t2;r=modu(r,-sx(0xb),0x17);}X[tox(t2)]=t1;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=modu(r4,-sx(1),0x17);{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;y0=t2;}
{n4=(2)&0xffffff;}
L2afa:;{int t1=y0;{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r0=(t1)&0xffffff;}
{int t1=sx(a>>8);a=0;fz=fe=0;fv=0;x0=t1;}
{int t1=sx(b>>32);u32 t2=r4;r4=modu(r4,sx(n4),0x17);set1(a,~(int)(a>>32));fz=sx(a>>32);fv=0;X[tox(t2)]=t1;}
{bool c=(X[0x6]>>9&1);if(c)goto L2b22;}
{u32 t1=r0;{u32&r=t1;r=modu(r,sx(0xfe),0x17);}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{int t1=x0;u32 t2=r4;r4=modu(r4,sx(1),0x17);{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;Y[toy(t2)]=t1;}
if(fz==0)goto L2b15;
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;n0=(256)&0xffffff;}
if(fz==0)goto L2b23;
{u32 t1=r0;{u32&r=t1;r=modu(r,sx(0x1fe),0x17);}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;b=(i64)(0)<<32;}
if(fz==0)goto L2b2b;
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0){i64 z=fz,e=fe;int v=fv,c=fc;set1(b,~(int)(b>>32));fz=sx(b>>32);fv=0; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r4;int t2=X[atx(t1)];r4=modu(r4,-sx(1),0x17);a=(i64)(t2)<<32;}
L2b0f:;{{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;y0=16640;}
{int t1=lim(b);Y[toy(r4)]=t1;}
{int t1=sx(a>>32);y1=t1;}
goto L1853;
L2b15:;{u32 t1=r0;{u32&r=t1;r=modu(r,sx(0x1fe),0x17);}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;n0=(256)&0xffffff;}
if(fz==0)goto L2b22;
{a=((i64)x1<<32);}
{{u64 q=((i64)63<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0)goto L2b22;
{r0=modu(r0,sx(n0),0x17);}
{u32 t1=r4;int t2=X[atx(t1)];r4=modu(r4,-sx(1),0x17);b=0;fz=fe=0;fv=0;a=(i64)(t2)<<32;}
{{u64 q=((i64)1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
goto L2b0f;
L2b22:;SPILL;return;
L2b23:;{u32 t1=r0;{u32&r=t1;r=modu(r,sx(0x1fe),0x17);}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;a=(i64)(4194304)<<32;}
if(fz!=0)goto L2b2e;
{r4=modu(r4,-sx(1),0x17);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{int t1=lim(a);Y[toy(r4)]=t1;}
SPILL;return;
L2b2b:;{u32 t1=r4;int t2=X[atx(t1)];r4=modu(r4,-sx(1),0x17);set1(b,~(int)(b>>32));fz=sx(b>>32);fv=0;a=(i64)(t2)<<32;}
{{u64 q=((i64)1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
goto L2b0f;
L2b2e:;{r0=modu(r0,sx(n0),0x17);}
{u32 t1=r4;int t2=X[atx(t1)];r4=modu(r4,-sx(1),0x17);b=0;fz=fe=0;fv=0;a=(i64)(t2)<<32;}
goto L2b0f;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r7=r7;S.n0=n0;S.n1=n1;S.n4=n4;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r7=S.r7;n0=S.n0;n1=S.n1;n4=S.n4;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2ab5_4(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r7=S.r7;u32 n0=S.n0;u32 n1=S.n1;u32 n4=S.n4;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
goto L2ab5;
L1853:;SPILL;S.flash(0x210,0);return;
L2ab5:;{u32 t1=r7;int t2=Y[aty(t1)];r7=modu(r7,sx(1),0x2f);a=(i64)(t2)<<32;}
{{i64 s=a;int n=16;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)2807<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=modu(r7,sx(1),0x2f);b=(i64)(t2)<<32;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r1=(t1)&0xffffff;}
{{i64 s=b;int n=16;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{u64 q=((i64)5236<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+1)&0xffffff;{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;x1=t2;}
{int t1=sx(b>>32);b=0;fz=fe=0;fv=0;r2=(t1)&0xffffff;}
{int t1=sx(a>>8);a=((i64)x1<<32);x0=t1;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r1;int t4=Y[aty(t3)];r4=wrap(r4,1,0x1f);r1=(r1+n1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;b=(i64)(t2)<<32;y1=t4;}
{int t1=Y[aty(r2)];fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;y1=t1;}
{int t1=y1;u32 t2=r4;{u32&r=t2;r=wrap(r,0x6,0x1f);}Y[toy(t2)]=t1;}
{int t1=lim(a);int t2=lim(a);u32 t3=r4;r4=wrap(r4,-1,0x1f);x0=t1;Y[toy(t3)]=t2;}
{y1=163840;}
{{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;n4=(7)&0xffffff;}
if((fz!=0&&(fz<0)==fv))goto L2ae1;
{u32 t1=r4;{u32&r=t1;r=wrap(r,(int)n4,0x1f);}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{{i64 s=b;int n=3;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{{u64 q=b;fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz!=0&&(fz<0)==fv))goto L2ae1;
{{u64 q=((i64)y1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;y1=65536;}
{{i64 s=a;int n=6;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{a=0;fz=fe=0;fv=0;x1=11057;}
{int t1=lim(b);x0=t1;}
{b=((i64)x0*x0<<9);fv=0;fz=fe=b;set1(a,64);}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=wrap(r,-0x7,0x1f);}X[tox(t2)]=t1;}
{int t1=sx(a>>32);u32 t2=r4;r4=wrap(r4,(int)n4,0x1f);a=((i64)y0<<32);Y[toy(t2)]=t1;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);r4=wrap(r4,-1,0x1f);b=((i64)y1<<32);x1=t2;y1=t3;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=wrap(r4,-1,0x1f);fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x0=t2;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=modu(r7,sx(1),0x2f);a=(i64)(t2)<<32;}
{r4=wrap(r4,-1,0x1f);}
{{i64 s=a;int n=18;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)32<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{int t1=lim(b);{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;X[tox(r4)]=t1;}
if((fz<0)==fv){a=((i64)x0<<32);}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=wrap(r4,-1,0x1f);{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;y0=t2;}
{b=0;fz=fe=0;fv=0;n4=(2)&0xffffff;}
goto L2afa;
L2ae1:;{b=0;fz=fe=0;fv=0;y1=-3407872;}
{int t1=Y[aty(r7)];fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;y0=t1;}
{a=(i64)clb(a)<<32;fz=a;fv=0;}
{fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a;set1(b,6);}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{{u64 q=b;fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;n4=(6)&0xffffff;}
if((fz<0)==fv){a=b;}
{set1(b,1);}
{int t1=sx(a>>32);a=b;x0=t1;}
{{u32 s=(a>>32)&0xffffff;int n=(x0&63);fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;}
{set1(b,128);}
{int t1=sx(a>>32);u32 t2=r4;r4=wrap(r4,(int)n4,0x1f);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;Y[toy(t2)]=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=wrap(r4,-1,0x1f);{u64 q=a;fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=t2;}
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{r4=wrap(r4,-1,0x1f);{u32 s=(b>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{int t1=sx(a>>32);a=((i64)y0<<32);X[tox(r4)]=t1;}
{{i64 s=a;int n=18;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)32<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;y0=10828;}
if((fz<0)==fv){a=((i64)x0<<32);}
{int t1=y0;u32 t2=r4;{u32&r=t2;r=wrap(r,-0xb,0x1f);}X[tox(t2)]=t1;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=wrap(r4,-1,0x1f);{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;y0=t2;}
{n4=(2)&0xffffff;}
L2afa:;{int t1=y0;{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r0=(t1)&0xffffff;}
{int t1=sx(a>>8);a=0;fz=fe=0;fv=0;x0=t1;}
{int t1=sx(b>>32);u32 t2=r4;r4=wrap(r4,(int)n4,0x1f);set1(a,~(int)(a>>32));fz=sx(a>>32);fv=0;X[tox(t2)]=t1;}
{bool c=(X[0x6]>>9&1);if(c)goto L2b22;}
{u32 t1=r0;{u32&r=t1;r=wrap(r,0xfe,0x1f);}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{int t1=x0;u32 t2=r4;r4=wrap(r4,1,0x1f);{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;Y[toy(t2)]=t1;}
if(fz==0)goto L2b15;
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;n0=(256)&0xffffff;}
if(fz==0)goto L2b23;
{u32 t1=r0;{u32&r=t1;r=wrap(r,0x1fe,0x1f);}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;b=(i64)(0)<<32;}
if(fz==0)goto L2b2b;
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0){i64 z=fz,e=fe;int v=fv,c=fc;set1(b,~(int)(b>>32));fz=sx(b>>32);fv=0; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r4;int t2=X[atx(t1)];r4=wrap(r4,-1,0x1f);a=(i64)(t2)<<32;}
L2b0f:;{{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;y0=16640;}
{int t1=lim(b);Y[toy(r4)]=t1;}
{int t1=sx(a>>32);y1=t1;}
goto L1853;
L2b15:;{u32 t1=r0;{u32&r=t1;r=wrap(r,0x1fe,0x1f);}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;n0=(256)&0xffffff;}
if(fz==0)goto L2b22;
{a=((i64)x1<<32);}
{{u64 q=((i64)63<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0)goto L2b22;
{r0=wrap(r0,(int)n0,0x1f);}
{u32 t1=r4;int t2=X[atx(t1)];r4=wrap(r4,-1,0x1f);b=0;fz=fe=0;fv=0;a=(i64)(t2)<<32;}
{{u64 q=((i64)1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
goto L2b0f;
L2b22:;SPILL;return;
L2b23:;{u32 t1=r0;{u32&r=t1;r=wrap(r,0x1fe,0x1f);}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;a=(i64)(4194304)<<32;}
if(fz!=0)goto L2b2e;
{r4=wrap(r4,-1,0x1f);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{int t1=lim(a);Y[toy(r4)]=t1;}
SPILL;return;
L2b2b:;{u32 t1=r4;int t2=X[atx(t1)];r4=wrap(r4,-1,0x1f);set1(b,~(int)(b>>32));fz=sx(b>>32);fv=0;a=(i64)(t2)<<32;}
{{u64 q=((i64)1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
goto L2b0f;
L2b2e:;{r0=wrap(r0,(int)n0,0x1f);}
{u32 t1=r4;int t2=X[atx(t1)];r4=wrap(r4,-1,0x1f);b=0;fz=fe=0;fv=0;a=(i64)(t2)<<32;}
goto L2b0f;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r7=r7;S.n0=n0;S.n1=n1;S.n4=n4;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r7=S.r7;n0=S.n0;n1=S.n1;n4=S.n4;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2ab5_6(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r7=S.r7;u32 n0=S.n0;u32 n1=S.n1;u32 n4=S.n4;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
goto L2ab5;
L1853:;SPILL;S.flash(0x210,0);return;
L2ab5:;{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;a=(i64)(t2)<<32;}
{{i64 s=a;int n=16;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)2807<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;b=(i64)(t2)<<32;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r1=(t1)&0xffffff;}
{{i64 s=b;int n=16;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{u64 q=((i64)5236<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+1)&0xffffff;{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;x1=t2;}
{int t1=sx(b>>32);b=0;fz=fe=0;fv=0;r2=(t1)&0xffffff;}
{int t1=sx(a>>8);a=((i64)x1<<32);x0=t1;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r1;int t4=Y[aty(t3)];r4=wrap(r4,1,0xf);r1=(r1+n1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;b=(i64)(t2)<<32;y1=t4;}
{int t1=Y[aty(r2)];fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;y1=t1;}
{int t1=y1;u32 t2=r4;{u32&r=t2;r=wrap(r,0x6,0xf);}Y[toy(t2)]=t1;}
{int t1=lim(a);int t2=lim(a);u32 t3=r4;r4=wrap(r4,-1,0xf);x0=t1;Y[toy(t3)]=t2;}
{y1=163840;}
{{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;n4=(7)&0xffffff;}
if((fz!=0&&(fz<0)==fv))goto L2ae1;
{u32 t1=r4;{u32&r=t1;r=wrap(r,(int)n4,0xf);}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{{i64 s=b;int n=3;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{{u64 q=b;fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz!=0&&(fz<0)==fv))goto L2ae1;
{{u64 q=((i64)y1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;y1=65536;}
{{i64 s=a;int n=6;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{a=0;fz=fe=0;fv=0;x1=11057;}
{int t1=lim(b);x0=t1;}
{b=((i64)x0*x0<<9);fv=0;fz=fe=b;set1(a,64);}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=wrap(r,-0x7,0xf);}X[tox(t2)]=t1;}
{int t1=sx(a>>32);u32 t2=r4;r4=wrap(r4,(int)n4,0xf);a=((i64)y0<<32);Y[toy(t2)]=t1;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);r4=wrap(r4,-1,0xf);b=((i64)y1<<32);x1=t2;y1=t3;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=wrap(r4,-1,0xf);fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x0=t2;}
{u32 t1=r7;int t2=Y[aty(t1)];r7=(r7+1)&0xffffff;a=(i64)(t2)<<32;}
{r4=wrap(r4,-1,0xf);}
{{i64 s=a;int n=18;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)32<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{int t1=lim(b);{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;X[tox(r4)]=t1;}
if((fz<0)==fv){a=((i64)x0<<32);}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=wrap(r4,-1,0xf);{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;y0=t2;}
{b=0;fz=fe=0;fv=0;n4=(2)&0xffffff;}
goto L2afa;
L2ae1:;{b=0;fz=fe=0;fv=0;y1=-3407872;}
{int t1=Y[aty(r7)];fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;y0=t1;}
{a=(i64)clb(a)<<32;fz=a;fv=0;}
{fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a;set1(b,6);}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{{u64 q=b;fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;n4=(6)&0xffffff;}
if((fz<0)==fv){a=b;}
{set1(b,1);}
{int t1=sx(a>>32);a=b;x0=t1;}
{{u32 s=(a>>32)&0xffffff;int n=(x0&63);fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;}
{set1(b,128);}
{int t1=sx(a>>32);u32 t2=r4;r4=wrap(r4,(int)n4,0xf);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;Y[toy(t2)]=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=wrap(r4,-1,0xf);{u64 q=a;fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=t2;}
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{r4=wrap(r4,-1,0xf);{u32 s=(b>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{int t1=sx(a>>32);a=((i64)y0<<32);X[tox(r4)]=t1;}
{{i64 s=a;int n=18;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)32<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;y0=10828;}
if((fz<0)==fv){a=((i64)x0<<32);}
{int t1=y0;u32 t2=r4;{u32&r=t2;r=wrap(r,-0xb,0xf);}X[tox(t2)]=t1;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=wrap(r4,-1,0xf);{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;y0=t2;}
{n4=(2)&0xffffff;}
L2afa:;{int t1=y0;{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r0=(t1)&0xffffff;}
{int t1=sx(a>>8);a=0;fz=fe=0;fv=0;x0=t1;}
{int t1=sx(b>>32);u32 t2=r4;r4=wrap(r4,(int)n4,0xf);set1(a,~(int)(a>>32));fz=sx(a>>32);fv=0;X[tox(t2)]=t1;}
{bool c=(X[0x6]>>9&1);if(c)goto L2b22;}
{u32 t1=r0;{u32&r=t1;r=wrap(r,0xfe,0xf);}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{int t1=x0;u32 t2=r4;r4=wrap(r4,1,0xf);{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;Y[toy(t2)]=t1;}
if(fz==0)goto L2b15;
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;n0=(256)&0xffffff;}
if(fz==0)goto L2b23;
{u32 t1=r0;{u32&r=t1;r=wrap(r,0x1fe,0xf);}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;b=(i64)(0)<<32;}
if(fz==0)goto L2b2b;
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0){i64 z=fz,e=fe;int v=fv,c=fc;set1(b,~(int)(b>>32));fz=sx(b>>32);fv=0; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r4;int t2=X[atx(t1)];r4=wrap(r4,-1,0xf);a=(i64)(t2)<<32;}
L2b0f:;{{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;y0=16640;}
{int t1=lim(b);Y[toy(r4)]=t1;}
{int t1=sx(a>>32);y1=t1;}
goto L1853;
L2b15:;{u32 t1=r0;{u32&r=t1;r=wrap(r,0x1fe,0xf);}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;n0=(256)&0xffffff;}
if(fz==0)goto L2b22;
{a=((i64)x1<<32);}
{{u64 q=((i64)63<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0)goto L2b22;
{r0=wrap(r0,(int)n0,0xf);}
{u32 t1=r4;int t2=X[atx(t1)];r4=wrap(r4,-1,0xf);b=0;fz=fe=0;fv=0;a=(i64)(t2)<<32;}
{{u64 q=((i64)1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
goto L2b0f;
L2b22:;SPILL;return;
L2b23:;{u32 t1=r0;{u32&r=t1;r=wrap(r,0x1fe,0xf);}int t2=Y[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;a=(i64)(4194304)<<32;}
if(fz!=0)goto L2b2e;
{r4=wrap(r4,-1,0xf);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{int t1=lim(a);Y[toy(r4)]=t1;}
SPILL;return;
L2b2b:;{u32 t1=r4;int t2=X[atx(t1)];r4=wrap(r4,-1,0xf);set1(b,~(int)(b>>32));fz=sx(b>>32);fv=0;a=(i64)(t2)<<32;}
{{u64 q=((i64)1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
goto L2b0f;
L2b2e:;{r0=wrap(r0,(int)n0,0xf);}
{u32 t1=r4;int t2=X[atx(t1)];r4=wrap(r4,-1,0xf);b=0;fz=fe=0;fv=0;a=(i64)(t2)<<32;}
goto L2b0f;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r6=r6;S.r7=r7;S.n0=n0;S.n1=n1;S.n3=n3;S.n4=n4;S.n6=n6;S.n7=n7;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m6=m6;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r6=S.r6;r7=S.r7;n0=S.n0;n1=S.n1;n3=S.n3;n4=S.n4;n6=S.n6;n7=S.n7;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m6=S.m6;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2b31(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r6=S.r6;u32 r7=S.r7;u32 n0=S.n0;u32 n1=S.n1;u32 n3=S.n3;u32 n4=S.n4;u32 n6=S.n6;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m6=S.m6;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{u32 t1=r0;int t2=X[atx(t1)],t3=Y[atx(t1)];r0=(r0+n0)&0xffffff;x1=t2;x0=t3;}
{u32 t1=r0;int t2=X[atx(t1)],t3=Y[atx(t1)];r0=(r0+1)&0xffffff;a=((i64)x1*x0<<9);fv=0;fz=fe=a;x1=t2;x0=t3;}
{{u64 q=((i64)3<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{set1(a,(int)(a>>32)&(127));fz=sx(a>>32);fv=0;}
{int t1=x0;{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t1)<<32;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;{u64 q=a;b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x1=t2;}
{int v=sx(a>>8);fc=v>>23&1;set0(a,sx(v^0x800000));}
{int t1=sx(m2);n1=(t1)&0xffffff;}
{m1=(127)&0xffffff;}
{int t1=sx(a>>8);y0=t1;}
{int t1=sx(a>>32);a=((i64)x1*y0<<9);fv=0;fz=fe=a;r2=(t1)&0xffffff;}
{{i64 s=a;int n=7;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{x0=-8388608;}
{int t1=lim(a);a=((i64)x0<<32);x0=t1;}
{int t1=sx(b>>32);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r1=(t1)&0xffffff;}
{int t1=y1;{u32 s=(a>>32)&0xffffff;int n=1;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;n6=(t1)&0xffffff;}
{int t1=sx(m1);m2=(t1)&0xffffff;}
{int t1=sx(a>>32);x0=t1;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=modu(r1,sx(1),0x7f);y0=t2;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=modu(r2,sx(1),0x7f);a=((i64)y0<<32);y1=t2;}
{int t1=Y[aty(r1)];fv=__builtin_sub_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;y0=t1;}
{int t1=Y[aty(r0)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t1;}
{int t1=sx(r4);b=((i64)y1<<32);r6=(t1)&0xffffff;}
{int t1=Y[aty(r2)];fv=__builtin_sub_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;y1=t1;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(a);r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;a=(i64)(t2)<<32;y0=t3;}
{int t1=sx(n1);m2=(t1)&0xffffff;}
{int t1=lim(b);int t2=Y[aty(r4)];fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;x0=t1;y1=t2;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+1)&0xffffff;fv=__builtin_sub_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;r2=(t2)&0xffffff;}
{int t1=X[atx(r5)];{u64 q=((i64)y1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+n4)&0xffffff;{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;r5=(t2)&0xffffff;}
{int t1=lim(b);u32 t2=r0;u32 t3=r4;int t4=Y[aty(t3)];r0=(r0+n0)&0xffffff;r4=(r4+1)&0xffffff;{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;X[tox(t2)]=t1;y0=t4;}
{int t1=sx(n6);y1=t1;}
{int t1=lim(b);u32 t2=r7;int t3=y0;u32 t4=r3;r7=(r7+n7)&0xffffff;r3=(r3+n3)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{int t1=sx(m6);m1=(t1)&0xffffff;}
{int t1=sx(a>>32);X[tox(r6)]=t1;}
SPILL;S.call(r2,1);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r6=r6;S.r7=r7;S.n0=n0;S.n1=n1;S.n3=n3;S.n4=n4;S.n6=n6;S.n7=n7;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m6=m6;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r6=S.r6;r7=S.r7;n0=S.n0;n1=S.n1;n3=S.n3;n4=S.n4;n6=S.n6;n7=S.n7;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m6=S.m6;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2b31_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r6=S.r6;u32 r7=S.r7;u32 n0=S.n0;u32 n1=S.n1;u32 n3=S.n3;u32 n4=S.n4;u32 n6=S.n6;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m6=S.m6;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{u32 t1=r0;int t2=X[atx(t1)],t3=Y[atx(t1)];r0=modu(r0,sx(n0),0x17);x1=t2;x0=t3;}
{u32 t1=r0;int t2=X[atx(t1)],t3=Y[atx(t1)];r0=modu(r0,sx(1),0x17);a=((i64)x1*x0<<9);fv=0;fz=fe=a;x1=t2;x0=t3;}
{{u64 q=((i64)3<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{set1(a,(int)(a>>32)&(127));fz=sx(a>>32);fv=0;}
{int t1=x0;{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t1)<<32;}
{u32 t1=r0;int t2=X[atx(t1)];r0=modu(r0,sx(1),0x17);{u64 q=a;b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x1=t2;}
{int v=sx(a>>8);fc=v>>23&1;set0(a,sx(v^0x800000));}
{int t1=sx(m2);n1=(t1)&0xffffff;}
{m1=(127)&0xffffff;}
{int t1=sx(a>>8);y0=t1;}
{int t1=sx(a>>32);a=((i64)x1*y0<<9);fv=0;fz=fe=a;r2=(t1)&0xffffff;}
{{i64 s=a;int n=7;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{x0=-8388608;}
{int t1=lim(a);a=((i64)x0<<32);x0=t1;}
{int t1=sx(b>>32);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r1=(t1)&0xffffff;}
{int t1=y1;{u32 s=(a>>32)&0xffffff;int n=1;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;n6=(t1)&0xffffff;}
{int t1=sx(m1);m2=(t1)&0xffffff;}
{int t1=sx(a>>32);x0=t1;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=modu(r1,sx(1),0x7f);y0=t2;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=modu(r2,sx(1),0x7f);a=((i64)y0<<32);y1=t2;}
{int t1=Y[aty(r1)];fv=__builtin_sub_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;y0=t1;}
{int t1=Y[aty(r0)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t1;}
{int t1=sx(r4);b=((i64)y1<<32);r6=(t1)&0xffffff;}
{int t1=Y[aty(r2)];fv=__builtin_sub_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;y1=t1;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(a);r4=modu(r4,sx(1),0x17);fv=__builtin_add_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;a=(i64)(t2)<<32;y0=t3;}
{int t1=sx(n1);m2=(t1)&0xffffff;}
{int t1=lim(b);int t2=Y[aty(r4)];fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;x0=t1;y1=t2;}
{u32 t1=r4;int t2=X[atx(t1)];r4=modu(r4,sx(1),0x17);fv=__builtin_sub_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;r2=(t2)&0xffffff;}
{int t1=X[atx(r5)];{u64 q=((i64)y1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=modu(r4,sx(n4),0x17);{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;r5=(t2)&0xffffff;}
{int t1=lim(b);u32 t2=r0;u32 t3=r4;int t4=Y[aty(t3)];r0=modu(r0,sx(n0),0x17);r4=modu(r4,sx(1),0x17);{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;X[tox(t2)]=t1;y0=t4;}
{int t1=sx(n6);y1=t1;}
{int t1=lim(b);u32 t2=r7;int t3=y0;u32 t4=r3;r7=wrap(r7,(int)n7,0x1f);r3=wrap(r3,(int)n3,0xf);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{int t1=sx(m6);m1=(t1)&0xffffff;}
{int t1=sx(a>>32);X[tox(r6)]=t1;}
SPILL;S.call(r2,11);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r6=r6;S.r7=r7;S.n0=n0;S.n1=n1;S.n3=n3;S.n4=n4;S.n6=n6;S.n7=n7;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m6=m6;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r6=S.r6;r7=S.r7;n0=S.n0;n1=S.n1;n3=S.n3;n4=S.n4;n6=S.n6;n7=S.n7;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m6=S.m6;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2b31_3(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r6=S.r6;u32 r7=S.r7;u32 n0=S.n0;u32 n1=S.n1;u32 n3=S.n3;u32 n4=S.n4;u32 n6=S.n6;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m6=S.m6;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{u32 t1=r0;int t2=X[atx(t1)],t3=Y[atx(t1)];r0=(r0+n0)&0xffffff;x1=t2;x0=t3;}
{u32 t1=r0;int t2=X[atx(t1)],t3=Y[atx(t1)];r0=(r0+1)&0xffffff;a=((i64)x1*x0<<9);fv=0;fz=fe=a;x1=t2;x0=t3;}
{{u64 q=((i64)3<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{set1(a,(int)(a>>32)&(127));fz=sx(a>>32);fv=0;}
{int t1=x0;{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t1)<<32;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;{u64 q=a;b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x1=t2;}
{int v=sx(a>>8);fc=v>>23&1;set0(a,sx(v^0x800000));}
{int t1=sx(m2);n1=(t1)&0xffffff;}
{m1=(127)&0xffffff;}
{int t1=sx(a>>8);y0=t1;}
{int t1=sx(a>>32);a=((i64)x1*y0<<9);fv=0;fz=fe=a;r2=(t1)&0xffffff;}
{{i64 s=a;int n=7;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{x0=-8388608;}
{int t1=lim(a);a=((i64)x0<<32);x0=t1;}
{int t1=sx(b>>32);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r1=(t1)&0xffffff;}
{int t1=y1;{u32 s=(a>>32)&0xffffff;int n=1;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;n6=(t1)&0xffffff;}
{int t1=sx(m1);m2=(t1)&0xffffff;}
{int t1=sx(a>>32);x0=t1;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=modu(r1,sx(1),0x7f);y0=t2;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=modu(r2,sx(1),0x7f);a=((i64)y0<<32);y1=t2;}
{int t1=Y[aty(r1)];fv=__builtin_sub_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;y0=t1;}
{int t1=Y[aty(r0)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t1;}
{int t1=sx(r4);b=((i64)y1<<32);r6=(t1)&0xffffff;}
{int t1=Y[aty(r2)];fv=__builtin_sub_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;y1=t1;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(a);r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;a=(i64)(t2)<<32;y0=t3;}
{int t1=sx(n1);m2=(t1)&0xffffff;}
{int t1=lim(b);int t2=Y[aty(r4)];fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;x0=t1;y1=t2;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+1)&0xffffff;fv=__builtin_sub_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;r2=(t2)&0xffffff;}
{int t1=X[atx(r5)];{u64 q=((i64)y1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+n4)&0xffffff;{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;r5=(t2)&0xffffff;}
{int t1=lim(b);u32 t2=r0;u32 t3=r4;int t4=Y[aty(t3)];r0=(r0+n0)&0xffffff;r4=(r4+1)&0xffffff;{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;X[tox(t2)]=t1;y0=t4;}
{int t1=sx(n6);y1=t1;}
{int t1=lim(b);u32 t2=r7;int t3=y0;u32 t4=r3;r7=(r7+n7)&0xffffff;r3=wrap(r3,(int)n3,0xf);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{int t1=sx(m6);m1=(t1)&0xffffff;}
{int t1=sx(a>>32);X[tox(r6)]=t1;}
SPILL;S.call(r2,10);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r6=r6;S.r7=r7;S.n0=n0;S.n1=n1;S.n3=n3;S.n4=n4;S.n6=n6;S.n7=n7;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m6=m6;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r6=S.r6;r7=S.r7;n0=S.n0;n1=S.n1;n3=S.n3;n4=S.n4;n6=S.n6;n7=S.n7;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m6=S.m6;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2b31_4(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r6=S.r6;u32 r7=S.r7;u32 n0=S.n0;u32 n1=S.n1;u32 n3=S.n3;u32 n4=S.n4;u32 n6=S.n6;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m6=S.m6;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{u32 t1=r0;int t2=X[atx(t1)],t3=Y[atx(t1)];r0=wrap(r0,(int)n0,0x1f);x1=t2;x0=t3;}
{u32 t1=r0;int t2=X[atx(t1)],t3=Y[atx(t1)];r0=wrap(r0,1,0x1f);a=((i64)x1*x0<<9);fv=0;fz=fe=a;x1=t2;x0=t3;}
{{u64 q=((i64)3<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{set1(a,(int)(a>>32)&(127));fz=sx(a>>32);fv=0;}
{int t1=x0;{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t1)<<32;}
{u32 t1=r0;int t2=X[atx(t1)];r0=wrap(r0,1,0x1f);{u64 q=a;b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x1=t2;}
{int v=sx(a>>8);fc=v>>23&1;set0(a,sx(v^0x800000));}
{int t1=sx(m2);n1=(t1)&0xffffff;}
{m1=(127)&0xffffff;}
{int t1=sx(a>>8);y0=t1;}
{int t1=sx(a>>32);a=((i64)x1*y0<<9);fv=0;fz=fe=a;r2=(t1)&0xffffff;}
{{i64 s=a;int n=7;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{x0=-8388608;}
{int t1=lim(a);a=((i64)x0<<32);x0=t1;}
{int t1=sx(b>>32);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r1=(t1)&0xffffff;}
{int t1=y1;{u32 s=(a>>32)&0xffffff;int n=1;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;n6=(t1)&0xffffff;}
{int t1=sx(m1);m2=(t1)&0xffffff;}
{int t1=sx(a>>32);x0=t1;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=modu(r1,sx(1),0x7f);y0=t2;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=modu(r2,sx(1),0x7f);a=((i64)y0<<32);y1=t2;}
{int t1=Y[aty(r1)];fv=__builtin_sub_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;y0=t1;}
{int t1=Y[aty(r0)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t1;}
{int t1=sx(r4);b=((i64)y1<<32);r6=(t1)&0xffffff;}
{int t1=Y[aty(r2)];fv=__builtin_sub_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;y1=t1;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(a);r4=wrap(r4,1,0x1f);fv=__builtin_add_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;a=(i64)(t2)<<32;y0=t3;}
{int t1=sx(n1);m2=(t1)&0xffffff;}
{int t1=lim(b);int t2=Y[aty(r4)];fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;x0=t1;y1=t2;}
{u32 t1=r4;int t2=X[atx(t1)];r4=wrap(r4,1,0x1f);fv=__builtin_sub_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;r2=(t2)&0xffffff;}
{int t1=X[atx(r5)];{u64 q=((i64)y1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=wrap(r4,(int)n4,0x1f);{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;r5=(t2)&0xffffff;}
{int t1=lim(b);u32 t2=r0;u32 t3=r4;int t4=Y[aty(t3)];r0=wrap(r0,(int)n0,0x1f);r4=wrap(r4,1,0x1f);{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;X[tox(t2)]=t1;y0=t4;}
{int t1=sx(n6);y1=t1;}
{int t1=lim(b);u32 t2=r7;int t3=y0;u32 t4=r3;r7=modu(r7,sx(n7),0x2f);r3=modu(r3,sx(n3),0x17);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{int t1=sx(m6);m1=(t1)&0xffffff;}
{int t1=sx(a>>32);X[tox(r6)]=t1;}
SPILL;S.call(r2,13);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r6=r6;S.r7=r7;S.n0=n0;S.n1=n1;S.n3=n3;S.n4=n4;S.n6=n6;S.n7=n7;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m6=m6;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r6=S.r6;r7=S.r7;n0=S.n0;n1=S.n1;n3=S.n3;n4=S.n4;n6=S.n6;n7=S.n7;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m6=S.m6;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2b31_5(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r6=S.r6;u32 r7=S.r7;u32 n0=S.n0;u32 n1=S.n1;u32 n3=S.n3;u32 n4=S.n4;u32 n6=S.n6;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m6=S.m6;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{u32 t1=r0;int t2=X[atx(t1)],t3=Y[atx(t1)];r0=(r0+n0)&0xffffff;x1=t2;x0=t3;}
{u32 t1=r0;int t2=X[atx(t1)],t3=Y[atx(t1)];r0=(r0+1)&0xffffff;a=((i64)x1*x0<<9);fv=0;fz=fe=a;x1=t2;x0=t3;}
{{u64 q=((i64)3<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{set1(a,(int)(a>>32)&(127));fz=sx(a>>32);fv=0;}
{int t1=x0;{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t1)<<32;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;{u64 q=a;b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x1=t2;}
{int v=sx(a>>8);fc=v>>23&1;set0(a,sx(v^0x800000));}
{int t1=sx(m2);n1=(t1)&0xffffff;}
{m1=(127)&0xffffff;}
{int t1=sx(a>>8);y0=t1;}
{int t1=sx(a>>32);a=((i64)x1*y0<<9);fv=0;fz=fe=a;r2=(t1)&0xffffff;}
{{i64 s=a;int n=7;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{x0=-8388608;}
{int t1=lim(a);a=((i64)x0<<32);x0=t1;}
{int t1=sx(b>>32);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r1=(t1)&0xffffff;}
{int t1=y1;{u32 s=(a>>32)&0xffffff;int n=1;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;n6=(t1)&0xffffff;}
{int t1=sx(m1);m2=(t1)&0xffffff;}
{int t1=sx(a>>32);x0=t1;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=modu(r1,sx(1),0x7f);y0=t2;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=modu(r2,sx(1),0x7f);a=((i64)y0<<32);y1=t2;}
{int t1=Y[aty(r1)];fv=__builtin_sub_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;y0=t1;}
{int t1=Y[aty(r0)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t1;}
{int t1=sx(r4);b=((i64)y1<<32);r6=(t1)&0xffffff;}
{int t1=Y[aty(r2)];fv=__builtin_sub_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;y1=t1;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(a);r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;a=(i64)(t2)<<32;y0=t3;}
{int t1=sx(n1);m2=(t1)&0xffffff;}
{int t1=lim(b);int t2=Y[aty(r4)];fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;x0=t1;y1=t2;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+1)&0xffffff;fv=__builtin_sub_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;r2=(t2)&0xffffff;}
{int t1=X[atx(r5)];{u64 q=((i64)y1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+n4)&0xffffff;{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;r5=(t2)&0xffffff;}
{int t1=lim(b);u32 t2=r0;u32 t3=r4;int t4=Y[aty(t3)];r0=(r0+n0)&0xffffff;r4=(r4+1)&0xffffff;{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;X[tox(t2)]=t1;y0=t4;}
{int t1=sx(n6);y1=t1;}
{int t1=lim(b);u32 t2=r7;int t3=y0;u32 t4=r3;r7=(r7+n7)&0xffffff;r3=modu(r3,sx(n3),0x17);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{int t1=sx(m6);m1=(t1)&0xffffff;}
{int t1=sx(a>>32);X[tox(r6)]=t1;}
SPILL;S.call(r2,9);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r6=r6;S.r7=r7;S.n0=n0;S.n1=n1;S.n3=n3;S.n4=n4;S.n6=n6;S.n7=n7;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m6=m6;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r6=S.r6;r7=S.r7;n0=S.n0;n1=S.n1;n3=S.n3;n4=S.n4;n6=S.n6;n7=S.n7;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m6=S.m6;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2b31_6(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r6=S.r6;u32 r7=S.r7;u32 n0=S.n0;u32 n1=S.n1;u32 n3=S.n3;u32 n4=S.n4;u32 n6=S.n6;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m6=S.m6;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{u32 t1=r0;int t2=X[atx(t1)],t3=Y[atx(t1)];r0=wrap(r0,(int)n0,0xf);x1=t2;x0=t3;}
{u32 t1=r0;int t2=X[atx(t1)],t3=Y[atx(t1)];r0=wrap(r0,1,0xf);a=((i64)x1*x0<<9);fv=0;fz=fe=a;x1=t2;x0=t3;}
{{u64 q=((i64)3<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{set1(a,(int)(a>>32)&(127));fz=sx(a>>32);fv=0;}
{int t1=x0;{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t1)<<32;}
{u32 t1=r0;int t2=X[atx(t1)];r0=wrap(r0,1,0xf);{u64 q=a;b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x1=t2;}
{int v=sx(a>>8);fc=v>>23&1;set0(a,sx(v^0x800000));}
{int t1=sx(m2);n1=(t1)&0xffffff;}
{m1=(127)&0xffffff;}
{int t1=sx(a>>8);y0=t1;}
{int t1=sx(a>>32);a=((i64)x1*y0<<9);fv=0;fz=fe=a;r2=(t1)&0xffffff;}
{{i64 s=a;int n=7;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{x0=-8388608;}
{int t1=lim(a);a=((i64)x0<<32);x0=t1;}
{int t1=sx(b>>32);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r1=(t1)&0xffffff;}
{int t1=y1;{u32 s=(a>>32)&0xffffff;int n=1;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;n6=(t1)&0xffffff;}
{int t1=sx(m1);m2=(t1)&0xffffff;}
{int t1=sx(a>>32);x0=t1;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=modu(r1,sx(1),0x7f);y0=t2;}
{u32 t1=r2;int t2=Y[aty(t1)];r2=modu(r2,sx(1),0x7f);a=((i64)y0<<32);y1=t2;}
{int t1=Y[aty(r1)];fv=__builtin_sub_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;y0=t1;}
{int t1=Y[aty(r0)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t1;}
{int t1=sx(r4);b=((i64)y1<<32);r6=(t1)&0xffffff;}
{int t1=Y[aty(r2)];fv=__builtin_sub_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;y1=t1;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(a);r4=wrap(r4,1,0xf);fv=__builtin_add_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;a=(i64)(t2)<<32;y0=t3;}
{int t1=sx(n1);m2=(t1)&0xffffff;}
{int t1=lim(b);int t2=Y[aty(r4)];fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;x0=t1;y1=t2;}
{u32 t1=r4;int t2=X[atx(t1)];r4=wrap(r4,1,0xf);fv=__builtin_sub_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;r2=(t2)&0xffffff;}
{int t1=X[atx(r5)];{u64 q=((i64)y1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=wrap(r4,(int)n4,0xf);{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;r5=(t2)&0xffffff;}
{int t1=lim(b);u32 t2=r0;u32 t3=r4;int t4=Y[aty(t3)];r0=wrap(r0,(int)n0,0xf);r4=wrap(r4,1,0xf);{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;X[tox(t2)]=t1;y0=t4;}
{int t1=sx(n6);y1=t1;}
{int t1=lim(b);u32 t2=r7;int t3=y0;u32 t4=r3;r7=(r7+n7)&0xffffff;r3=wrap(r3,(int)n3,0x7);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{int t1=sx(m6);m1=(t1)&0xffffff;}
{int t1=sx(a>>32);X[tox(r6)]=t1;}
SPILL;S.call(r2,12);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r2=r2;S.r4=r4;S.r5=r5;S.r7=r7;S.n4=n4;S.n7=n7;S.m2=m2;S.m4=m4;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r2=S.r2;r4=S.r4;r5=S.r5;r7=S.r7;n4=S.n4;n7=S.n7;m2=S.m2;m4=S.m4;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2b56(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n4=S.n4;u32 n7=S.n7;u32 m2=S.m2;u32 m4=S.m4;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc2bbf=0;int lc2b77=0;
L2b56:;{int t1=sx(b>>32);n7=(t1)&0xffffff;}
{{u32 s=(b>>32)&0xffffff;int n=9;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;}
{a=(i64)(-8388608)<<32;}
{int t1=sx(b>>32);x0=t1;}
{{i64 s=a;int n=(x0&63);fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;set1(b,1);}
{int v=x0;fc=v>>0&1;}
if(!fc){i64 z=fz,e=fe;int v=fv,c=fc;{u32 s=(b>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=X[0x2f1c];x1=t1;}
{int t1=lim(b);b=((i64)x1<<32);y0=t1;}
L2b61:;{int t1=sx(a>>32);set1(a,(int)(a>>32)&(x1));fz=sx(a>>32);fv=0;y1=t1;}
if(fz==0)goto L2b68;
{a=((i64)y1<<32);}
{{u32 s=(a>>32)&0xffffff;int n=(y0&63);fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;}
{bool c=(sx(a>>32)>>3&1)==0;if(c)goto L2b61;}
goto L2ba3;
L2b68:;{set1(b,(int)(b>>32)|(y1));fz=sx(b>>32);fv=0;a=(i64)(0)<<32;}
{int t1=sx(b>>32);set1(a,(int)(a>>32)|(y1));fz=sx(a>>32);fv=0;X[0x2f1c]=t1;}
{b=(i64)clb(a)<<32;fz=b;fv=0;}
{{u64 q=((i64)1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{fv=b==INT64_MIN;b=(i64)(0-(u64)b);fz=fe=b;r7=(12062)&0xffffff;}
{a=((i64)x0<<32);}
{int t1=sx(b>>32);{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;n7=(t1)&0xffffff;}
{{u32 s=(b>>32)&0xffffff;int n=9;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;}
{{u64 q=((i64)51200<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{int t1=sx(a>>32);X[0x2f1d]=t1;}
{r7=(r7+n7)&0xffffff;}
lc2b77=x0&0xffffff;if(!lc2b77)goto L2b7a;
L2b79:;{int t1=sx(r5);u32 t2=r7;r7=(r7+1)&0xffffff;X[tox(t2)]=t1;} E2b77:if(--lc2b77>0)goto L2b79;
L2b7a:;SPILL;return;
L2ba3:;{r4=(1771)&0xffffff;}
{n4=(2)&0xffffff;}
goto L2bab;
L2ba7:;{int t1=sx(r4);a=(i64)(t1)<<32;}
L2ba8:;{{u64 q=((i64)1746<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz==0||(fz<0)!=fv))goto L2bca;
L2bab:;{u32 t1=r4;int t2=X[atx(t1)];r4=(r4-1)&0xffffff;a=(i64)(t2)<<32;}
{int t1=sx(a>>32);fz=fe=a;fv=0;r2=(t1)&0xffffff;}
if(fz==0)goto L2ba7;
{u32 t1=r2;{u32&r=t1;r=(r+0x11)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
if(S.voices!=25){int own=0;for(int i=0;i<24;++i)own|=(X[i+0x2f1e]&0xffffff)==(int)r2;a=(i64)own<<32;}{int t1=sx(r4);fz=fe=a;fv=0;a=(i64)(t1)<<32;}
if(fz==0)goto L2ba8;
{x0=5646;}
{r4=(r4+n4)&0xffffff;}
{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r+0x3e)&0xffffff;}X[tox(t2)]=t1;}
L2bb5:;{u32 t1=r4;int t2=X[atx(t1)];r4=(r4-1)&0xffffff;a=(i64)(t2)<<32;}
{int t1=lim(a);u32 t2=r4;r4=(r4+n4)&0xffffff;fz=fe=a;fv=0;X[tox(t2)]=t1;}
if(fz!=0)goto L2bb5;
{b=0;fz=fe=0;fv=0;r7=(12062)&0xffffff;}
{int t1=sx(r2);x0=t1;}
{int t1=X[0x2f1c];set0(b,t1);}
{y1=-2;}
lc2bbf=24;if(!lc2bbf)goto L2bc6;
L2bc1:;{int t1=X[atx(r7)];{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;a=(i64)(t1)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
if(fz==0){i64 z=fz,e=fe;int v=fv,c=fc;set1(b,(int)(b>>32)&(y1));fz=sx(b>>32);fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=sx(a>>32);u32 t2=r7;r7=(r7+1)&0xffffff;X[tox(t2)]=t1;} E2bbf:if(--lc2bbf>0)goto L2bc1;
L2bc6:;{int t1=sx(b>>32);a=((i64)x0<<32);X[0x2f1c]=t1;}
{int t1=sx(n7);b=(i64)(t1)<<32;}
goto L2b56;
L2bca:;{int t1=sx(n7);a=0;fz=fe=0;fv=0;b=(i64)(t1)<<32;}
{int t1=lim(b);X[0x2f1c]=t1;}
goto L2b56;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.y1=y1;S.r5=r5;S.r7=r7;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;y1=S.y1;r5=S.r5;r7=S.r7;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2b7b(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int y1=S.y1;u32 r5=S.r5;u32 r7=S.r7;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc2b82=0;
{b=0;fz=fe=0;fv=0;r7=(12062)&0xffffff;}
{int t1=sx(r5);x0=t1;}
{int t1=X[0x2f1c];set0(b,t1);}
{y1=-2;}
lc2b82=24;if(!lc2b82)goto L2b89;
L2b84:;{int t1=X[atx(r7)];{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;a=(i64)(t1)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
if(fz==0){i64 z=fz,e=fe;int v=fv,c=fc;set1(b,(int)(b>>32)&(y1));fz=sx(b>>32);fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=sx(a>>32);u32 t2=r7;r7=(r7+1)&0xffffff;X[tox(t2)]=t1;} E2b82:if(--lc2b82>0)goto L2b84;
L2b89:;{int t1=sx(b>>32);a=((i64)x0<<32);X[0x2f1c]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r4=r4;S.r5=r5;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r4=S.r4;r5=S.r5;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2bce(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r4=S.r4;u32 r5=S.r5;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc2bd9=0;
if((fz<0)==fv)goto L2bf7;
{a=(i64)(65536)<<32;}
{int t1=sx(r5);fv=__builtin_add_overflow(a,((i64)y0*y0<<9),&a);fz=fe=a;r4=(t1)&0xffffff;}
{b=(i64)(1048576)<<32;}
{int t1=lim(a);{u64 q=((i64)y0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;y1=t1;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{{i64 s=b;int n=3;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{fv=b==INT64_MIN;b=(i64)(0-(u64)b);fz=fe=b;x1=2097152;}
{int t1=lim(a);{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;y0=t1;}
{u32 t1=r5;int t2=X[atx(t1)];r5=(r5+1)&0xffffff;{u64 q=((i64)x1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x0=t2;}
{int t1=lim(b);a=((i64)x0*y1<<9);fv=0;fz=fe=a;x1=t1;}
lc2bd9=16;if(!lc2bd9)goto L2bdf;
L2bdb:;{{i64 s=a;int n=8;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{int t1=lim(a);b=((i64)y0*x0<<9);fv=0;fz=fe=b;x0=t1;}
{u32 t1=r5;int t2=X[atx(t1)];r5=(r5+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;x0=t2;}
{int t1=lim(b);u32 t2=r4;r4=(r4+1)&0xffffff;a=((i64)x0*y1<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;} E2bd9:if(--lc2bd9>0)goto L2bdb;
L2bdf:;SPILL;return;
L2bf7:;SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r4=r4;S.r5=r5;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r4=S.r4;r5=S.r5;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2be0(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r4=S.r4;u32 r5=S.r5;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc2be7=0;
{a=(i64)(131072)<<32;}
{int t1=sx(r5);fv=__builtin_add_overflow(a,((i64)y0*y0<<9),&a);fz=fe=a;r4=(t1)&0xffffff;}
{u32 t1=r5;int t2=X[atx(t1)];r5=(r5+1)&0xffffff;x0=t2;}
{int t1=lim(a);y1=t1;}
{u32 t1=r5;int t2=X[atx(t1)];r5=(r5+1)&0xffffff;a=((i64)x0*y1<<9);fv=0;fz=fe=a;x0=t2;}
{b=((i64)x0*y1<<9);fv=0;fz=fe=b;}
{x1=2097152;}
lc2be7=8;if(!lc2be7)goto L2bf7;
L2be9:;{{i64 s=a;int n=7;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{{i64 s=b;int n=7;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{int t1=lim(a);{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;y0=t1;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;fv=__builtin_add_overflow(a,((i64)y0*y0<<9),&a);fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
if(fz>=0){i64 z=fz,e=fe;int v=fv,c=fc;fv=__builtin_sub_overflow(a,((i64)y0*y0<<9),&a);fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
{int t1=lim(b);{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;y0=t1;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;fv=__builtin_add_overflow(b,((i64)y0*y0<<9),&b);fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
if(fz>=0){i64 z=fz,e=fe;int v=fv,c=fc;fv=__builtin_sub_overflow(b,((i64)y0*y0<<9),&b);fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
{int t1=lim(a);y0=t1;}
{int t1=lim(b);a=((i64)x1*y0<<9);fv=0;fz=fe=a;y0=t1;}
{u32 t1=r5;int t2=X[atx(t1)];r5=(r5+1)&0xffffff;b=((i64)x1*y0<<9);fv=0;fz=fe=b;x0=t2;}
{int t1=lim(a);u32 t2=r4;r4=(r4+1)&0xffffff;a=((i64)x0*y1<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];r5=(r5+1)&0xffffff;x0=t2;}
{int t1=lim(b);u32 t2=r4;r4=(r4+1)&0xffffff;b=((i64)x0*y1<<9);fv=0;fz=fe=b;X[tox(t2)]=t1;} E2be7:if(--lc2be7>0)goto L2be9;
L2bf7:;SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2bf7(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r4=r4;S.r5=r5;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r4=S.r4;r5=S.r5;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2bf8(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r4=S.r4;u32 r5=S.r5;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc2bfe=0;
{a=(i64)(65536)<<32;}
{int t1=sx(r5);fv=__builtin_add_overflow(a,((i64)y0*y0<<9),&a);fz=fe=a;r4=(t1)&0xffffff;}
{u32 t1=r5;int t2=X[atx(t1)];r5=(r5+1)&0xffffff;x0=t2;}
{int t1=lim(a);y1=t1;}
{u32 t1=r5;int t2=X[atx(t1)];r5=(r5+1)&0xffffff;a=((i64)x0*y1<<9);fv=0;fz=fe=a;x0=t2;}
{b=((i64)x0*y1<<9);fv=0;fz=fe=b;}
lc2bfe=8;if(!lc2bfe)goto L2c0c;
L2c00:;{{i64 s=a;int n=8;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{{i64 s=b;int n=8;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{int t1=sx(a>>32);a=0;fz=fe=0;fv=0;y0=t1;}
{int t1=sx(b>>32);{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t1;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;fv=__builtin_add_overflow(a,((i64)y0*y0<<9),&a);fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
if(fz>=0){i64 z=fz,e=fe;int v=fv,c=fc;fv=__builtin_sub_overflow(a,((i64)y0*y0<<9),&a);fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r5;int t2=X[atx(t1)];r5=(r5+1)&0xffffff;b=0;fz=fe=0;fv=0;y0=t2;}
{u32 t1=r5;int t2=X[atx(t1)];r5=(r5+1)&0xffffff;{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x1=t2;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;fv=__builtin_add_overflow(b,((i64)x0*x0<<9),&b);fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
if(fz>=0){i64 z=fz,e=fe;int v=fv,c=fc;fv=__builtin_sub_overflow(b,((i64)x0*x0<<9),&b);fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
{int t1=lim(a);u32 t2=r4;r4=(r4+1)&0xffffff;a=((i64)y1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;}
{int t1=lim(b);u32 t2=r4;r4=(r4+1)&0xffffff;b=((i64)y1*x1<<9);fv=0;fz=fe=b;X[tox(t2)]=t1;} E2bfe:if(--lc2bfe>0)goto L2c00;
L2c0c:;SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r4=r4;S.r5=r5;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r4=S.r4;r5=S.r5;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2c1a(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r4=S.r4;u32 r5=S.r5;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc2c2a=0;
{b=(i64)(8323072)<<32;}
{{u64 q=((i64)y0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;a=(i64)(65536)<<32;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=lim(b);{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t1;}
{int t1=sx(r5);b=((i64)x0*x0<<9);fv=0;fz=fe=b;r4=(t1)&0xffffff;}
{{i64 s=b;int n=2;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{u64 q=((i64)1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{int t1=lim(a);x1=t1;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(b);r5=(r5+1)&0xffffff;a=b;x0=t2;y0=t3;}
{b=(i64)clb(a)<<32;fz=b;fv=0;}
{{int n=sx(b>>32);if(n>=0){n&=63;fc=n?(a>>(n+7))&1:0;a=(a>>n)&~255ll;fv=0;}else{n=-n&63;i64 s=a;fc=(s>>(64-n))&1;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}}fz=fe=a;}
{{i64 s=a;int n=2;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{int t1=sx(b>>32);set2(a,t1);}
{{i64 s=a;int n=7;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{int t1=lim(a);a=((i64)y0<<32);y1=t1;}
{fv=__builtin_add_overflow(a,((i64)x0*x0<<9),&a);fz=fe=a;}
lc2c2a=16;if(!lc2c2a)goto L2c39;
L2c2c:;{b=(i64)clb(a)<<32;fz=b;fv=0;}
{{int n=sx(b>>32);if(n>=0){n&=63;fc=n?(a>>(n+7))&1:0;a=(a>>n)&~255ll;fv=0;}else{n=-n&63;i64 s=a;fc=(s>>(64-n))&1;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}}fz=fe=a;}
{{i64 s=a;int n=2;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
if(fz==0){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=sx(b>>32);set2(a,t1);}
{{i64 s=a;int n=7;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{u64 q=((i64)y1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{int t1=lim(b);b=((i64)x1*x0<<9);fv=0;fz=fe=b;x0=t1;}
if(fz>=0){i64 z=fz,e=fe;int v=fv,c=fc;b=((i64)x1*x0<<9);fv=0;fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;b=-((i64)x1*x0<<9);fv=0;fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
{{i64 s=b;int n=6;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{u32 t1=r5;int t2=X[atx(t1)];r5=(r5+1)&0xffffff;a=((i64)y0<<32);x0=t2;}
{int t1=lim(b);u32 t2=r4;r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x0*x0<<9),&a);fz=fe=a;X[tox(t2)]=t1;} E2c2a:if(--lc2c2a>0)goto L2c2c;
L2c39:;SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r4=r4;S.r5=r5;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r4=S.r4;r5=S.r5;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2c25(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r4=S.r4;u32 r5=S.r5;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc2c2a=0;
{{i64 s=a;int n=2;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{int t1=sx(b>>32);set2(a,t1);}
{{i64 s=a;int n=7;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{int t1=lim(a);a=((i64)y0<<32);y1=t1;}
{fv=__builtin_add_overflow(a,((i64)x0*x0<<9),&a);fz=fe=a;}
lc2c2a=16;if(!lc2c2a)goto L2c39;
L2c2c:;{b=(i64)clb(a)<<32;fz=b;fv=0;}
{{int n=sx(b>>32);if(n>=0){n&=63;fc=n?(a>>(n+7))&1:0;a=(a>>n)&~255ll;fv=0;}else{n=-n&63;i64 s=a;fc=(s>>(64-n))&1;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}}fz=fe=a;}
{{i64 s=a;int n=2;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
if(fz==0){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=sx(b>>32);set2(a,t1);}
{{i64 s=a;int n=7;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{u64 q=((i64)y1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{int t1=lim(b);b=((i64)x1*x0<<9);fv=0;fz=fe=b;x0=t1;}
if(fz>=0){i64 z=fz,e=fe;int v=fv,c=fc;b=((i64)x1*x0<<9);fv=0;fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;b=-((i64)x1*x0<<9);fv=0;fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
{{i64 s=b;int n=6;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{u32 t1=r5;int t2=X[atx(t1)];r5=(r5+1)&0xffffff;a=((i64)y0<<32);x0=t2;}
{int t1=lim(b);u32 t2=r4;r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x0*x0<<9),&a);fz=fe=a;X[tox(t2)]=t1;} E2c2a:if(--lc2c2a>0)goto L2c2c;
L2c39:;SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r4=r4;S.r5=r5;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r4=S.r4;r5=S.r5;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2c2d(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r4=S.r4;u32 r5=S.r5;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{{int n=sx(b>>32);if(n>=0){n&=63;fc=n?(a>>(n+7))&1:0;a=(a>>n)&~255ll;fv=0;}else{n=-n&63;i64 s=a;fc=(s>>(64-n))&1;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}}fz=fe=a;}
{{i64 s=a;int n=2;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
if(fz==0){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=sx(b>>32);set2(a,t1);}
{{i64 s=a;int n=7;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{u64 q=((i64)y1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{int t1=lim(b);b=((i64)x1*x0<<9);fv=0;fz=fe=b;x0=t1;}
if(fz>=0){i64 z=fz,e=fe;int v=fv,c=fc;b=((i64)x1*x0<<9);fv=0;fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;b=-((i64)x1*x0<<9);fv=0;fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
{{i64 s=b;int n=6;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{u32 t1=r5;int t2=X[atx(t1)];r5=(r5+1)&0xffffff;a=((i64)y0<<32);x0=t2;}
{int t1=lim(b);u32 t2=r4;r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x0*x0<<9),&a);fz=fe=a;X[tox(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r4=r4;S.r5=r5;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r4=S.r4;r5=S.r5;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2c31(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r4=S.r4;u32 r5=S.r5;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{{i64 s=a;int n=7;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{u64 q=((i64)y1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{int t1=lim(b);b=((i64)x1*x0<<9);fv=0;fz=fe=b;x0=t1;}
if(fz>=0){i64 z=fz,e=fe;int v=fv,c=fc;b=((i64)x1*x0<<9);fv=0;fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;b=-((i64)x1*x0<<9);fv=0;fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
{{i64 s=b;int n=6;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{u32 t1=r5;int t2=X[atx(t1)];r5=(r5+1)&0xffffff;a=((i64)y0<<32);x0=t2;}
{int t1=lim(b);u32 t2=r4;r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x0*x0<<9),&a);fz=fe=a;X[tox(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.y0=y0;S.r4=r4;S.r5=r5;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;y0=S.y0;r4=S.r4;r5=S.r5;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2c36(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int y0=S.y0;u32 r4=S.r4;u32 r5=S.r5;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{{i64 s=b;int n=6;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{u32 t1=r5;int t2=X[atx(t1)];r5=(r5+1)&0xffffff;a=((i64)y0<<32);x0=t2;}
{int t1=lim(b);u32 t2=r4;r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x0*x0<<9),&a);fz=fe=a;X[tox(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r4=r4;S.r5=r5;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r4=S.r4;r5=S.r5;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2c3a(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r4=S.r4;u32 r5=S.r5;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc2c42=0;
{a=(i64)(131072)<<32;}
{int t1=sx(r5);fv=__builtin_add_overflow(a,((i64)y0*y0<<9),&a);fz=fe=a;r4=(t1)&0xffffff;}
{u32 t1=r5;int t2=X[atx(t1)];r5=(r5+1)&0xffffff;x0=t2;}
{int t1=lim(a);y1=t1;}
{u32 t1=r5;int t2=X[atx(t1)];r5=(r5+1)&0xffffff;a=((i64)x0*y1<<9);fv=0;fz=fe=a;x0=t2;}
{b=((i64)x0*y1<<9);fv=0;fz=fe=b;x1=4194304;}
{{i64 s=a;int n=7;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
lc2c42=8;if(!lc2c42)goto L2c54;
L2c44:;{u32 t1=r5;int t2=X[atx(t1)];r5=(r5+1)&0xffffff;fv=a==INT64_MIN;a=mag(a);fz=fe=a;y0=t2;}
{{i64 s=b;int n=7;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{int t1=lim(a);{u64 q=((i64)x1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;a=(i64)(t1)<<32;}
{fv=b==INT64_MIN;b=mag(b);fz=fe=b;}
{int t1=lim(b);{u64 q=((i64)x1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;b=(i64)(t1)<<32;}
{{u64 q=((i64)x1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{int t1=sx(a>>32);fz=fe=a;fv=0;x0=t1;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;fv=__builtin_add_overflow(a,((i64)x0*x0<<9),&a);fz=fe=a;a=rnd(a,0);fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
if(fz>=0){i64 z=fz,e=fe;int v=fv,c=fc;fv=__builtin_sub_overflow(a,((i64)x0*x0<<9),&a);fz=fe=a;a=rnd(a,0);fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
{int t1=sx(b>>32);fz=fe=b;fv=0;x0=t1;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;fv=__builtin_add_overflow(b,((i64)x0*x0<<9),&b);fz=fe=b;b=rnd(b,0);fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
if(fz>=0){i64 z=fz,e=fe;int v=fv,c=fc;fv=__builtin_sub_overflow(b,((i64)x0*x0<<9),&b);fz=fe=b;b=rnd(b,0);fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
{int t1=lim(a);u32 t2=r4;r4=(r4+1)&0xffffff;a=((i64)y1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;}
{{i64 s=a;int n=7;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{u32 t1=r5;int t2=X[atx(t1)];r5=(r5+1)&0xffffff;{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t2;}
{int t1=lim(b);u32 t2=r4;r4=(r4+1)&0xffffff;b=((i64)x0*y1<<9);fv=0;fz=fe=b;X[tox(t2)]=t1;} E2c42:if(--lc2c42>0)goto L2c44;
L2c54:;SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r4=r4;S.r5=r5;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r4=S.r4;r5=S.r5;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2c55(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r4=S.r4;u32 r5=S.r5;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc2c5f=0;
{a=(i64)(131072)<<32;}
{int t1=sx(r5);fv=__builtin_add_overflow(a,((i64)y0*y0<<9),&a);fz=fe=a;r4=(t1)&0xffffff;}
{u32 t1=r5;int t2=X[atx(t1)];r5=(r5+1)&0xffffff;x0=t2;}
{int t1=lim(a);y1=t1;}
{u32 t1=r5;int t2=X[atx(t1)];r5=(r5+1)&0xffffff;a=((i64)x0*y1<<9);fv=0;fz=fe=a;x0=t2;}
{b=((i64)x0*y1<<9);fv=0;fz=fe=b;x1=5931642;}
{{i64 s=a;int n=7;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{b=((i64)x0*y1<<9);fv=0;fz=fe=b;}
lc2c5f=8;if(!lc2c5f)goto L2c71;
L2c61:;{{i64 s=b;int n=7;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{int t1=lim(a);{u64 q=((i64)x1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x0=t1;}
{a=((i64)x0*x0<<9);fv=0;fz=fe=a;y0=4194304;}
{int t1=lim(b);{u64 q=((i64)y0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t1;}
{b=((i64)x0*x0<<9);fv=0;fz=fe=b;}
{u32 t1=r5;int t2=X[atx(t1)];r5=(r5+1)&0xffffff;{u64 q=((i64)y0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;y0=t2;}
{int t1=lim(a);fz=fe=a;fv=0;x0=t1;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;fv=__builtin_add_overflow(a,((i64)x0*x0<<9),&a);fz=fe=a;a=rnd(a,0);fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
if(fz>=0){i64 z=fz,e=fe;int v=fv,c=fc;fv=__builtin_sub_overflow(a,((i64)x0*x0<<9),&a);fz=fe=a;a=rnd(a,0);fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
{int t1=lim(b);fz=fe=b;fv=0;x0=t1;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;fv=__builtin_add_overflow(b,((i64)x0*x0<<9),&b);fz=fe=b;b=rnd(b,0);fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
if(fz>=0){i64 z=fz,e=fe;int v=fv,c=fc;fv=__builtin_sub_overflow(b,((i64)x0*x0<<9),&b);fz=fe=b;b=rnd(b,0);fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
{int t1=lim(a);u32 t2=r4;r4=(r4+1)&0xffffff;a=((i64)y1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;}
{{i64 s=a;int n=7;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{u32 t1=r5;int t2=X[atx(t1)];r5=(r5+1)&0xffffff;{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t2;}
{int t1=lim(b);u32 t2=r4;r4=(r4+1)&0xffffff;b=((i64)x0*y1<<9);fv=0;fz=fe=b;X[tox(t2)]=t1;} E2c5f:if(--lc2c5f>0)goto L2c61;
L2c71:;SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r4=r4;S.r5=r5;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r4=S.r4;r5=S.r5;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2c67(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r4=S.r4;u32 r5=S.r5;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{int t1=lim(a);fz=fe=a;fv=0;x0=t1;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;fv=__builtin_add_overflow(a,((i64)x0*x0<<9),&a);fz=fe=a;a=rnd(a,0);fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
if(fz>=0){i64 z=fz,e=fe;int v=fv,c=fc;fv=__builtin_sub_overflow(a,((i64)x0*x0<<9),&a);fz=fe=a;a=rnd(a,0);fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
{int t1=lim(b);fz=fe=b;fv=0;x0=t1;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;fv=__builtin_add_overflow(b,((i64)x0*x0<<9),&b);fz=fe=b;b=rnd(b,0);fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
if(fz>=0){i64 z=fz,e=fe;int v=fv,c=fc;fv=__builtin_sub_overflow(b,((i64)x0*x0<<9),&b);fz=fe=b;b=rnd(b,0);fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
{int t1=lim(a);u32 t2=r4;r4=(r4+1)&0xffffff;a=((i64)y1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;}
{{i64 s=a;int n=7;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{u32 t1=r5;int t2=X[atx(t1)];r5=(r5+1)&0xffffff;{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t2;}
{int t1=lim(b);u32 t2=r4;r4=(r4+1)&0xffffff;b=((i64)x0*y1<<9);fv=0;fz=fe=b;X[tox(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r4=r4;S.r5=r5;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r4=S.r4;r5=S.r5;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2c72(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r4=S.r4;u32 r5=S.r5;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc2c78=0;
{a=(i64)(65536)<<32;}
{int t1=sx(r5);fv=__builtin_add_overflow(a,((i64)y0*y0<<9),&a);fz=fe=a;r4=(t1)&0xffffff;}
{u32 t1=r5;int t2=X[atx(t1)];r5=(r5+1)&0xffffff;x0=t2;}
{int t1=lim(a);y1=t1;}
{u32 t1=r5;int t2=X[atx(t1)];r5=(r5+1)&0xffffff;a=((i64)x0*y1<<9);fv=0;fz=fe=a;x0=t2;}
{b=((i64)x0*y1<<9);fv=0;fz=fe=b;x1=2097152;}
lc2c78=8;if(!lc2c78)goto L2c82;
L2c7a:;{{i64 s=a;int n=8;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{{i64 s=b;int n=8;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{int t1=sx(a>>32);y0=t1;}
{int t1=sx(b>>32);a=((i64)x1*y0<<9);fv=0;fz=fe=a;x0=t1;}
{u32 t1=r5;int t2=X[atx(t1)];r5=(r5+1)&0xffffff;b=((i64)x1*x0<<9);fv=0;fz=fe=b;y0=t2;}
{int t1=lim(a);u32 t2=r4;r4=(r4+1)&0xffffff;a=((i64)y1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];r5=(r5+1)&0xffffff;y0=t2;}
{int t1=lim(b);u32 t2=r4;r4=(r4+1)&0xffffff;b=((i64)y1*y0<<9);fv=0;fz=fe=b;X[tox(t2)]=t1;} E2c78:if(--lc2c78>0)goto L2c7a;
L2c82:;SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.b=b;S.y0=y0;S.y1=y1;S.r4=r4;S.r5=r5;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL b=S.b;y0=S.y0;y1=S.y1;r4=S.r4;r5=S.r5;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2c80(State& S){
i64 b=S.b;int y0=S.y0;int y1=S.y1;u32 r4=S.r4;u32 r5=S.r5;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{u32 t1=r5;int t2=X[atx(t1)];r5=(r5+1)&0xffffff;y0=t2;}
{int t1=lim(b);u32 t2=r4;r4=(r4+1)&0xffffff;b=((i64)y1*y0<<9);fv=0;fz=fe=b;X[tox(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.r4=r4;S.r5=r5;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;r4=S.r4;r5=S.r5;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2c83(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;u32 r4=S.r4;u32 r5=S.r5;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc2c86=0;
{int t1=sx(r5);r4=(t1)&0xffffff;}
{u32 t1=r5;int t2=X[atx(t1)];r5=(r5+1)&0xffffff;x0=t2;}
{b=((i64)x0*x0<<9);fv=0;fz=fe=b;}
lc2c86=16;if(!lc2c86)goto L2c8e;
L2c88:;{int t1=lim(b);a=((i64)x0<<32);x1=t1;}
{b=((i64)x1*x0<<9);fv=0;fz=fe=b;}
{{i64 s=b;int n=3;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{int t1=lim(b);x1=t1;}
{u32 t1=r5;int t2=X[atx(t1)];r5=(r5+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;a=rnd(a,0);fz=fe=a;x0=t2;}
{int t1=lim(a);u32 t2=r4;r4=(r4+1)&0xffffff;b=((i64)x0*x0<<9);fv=0;fz=fe=b;X[tox(t2)]=t1;} E2c86:if(--lc2c86>0)goto L2c88;
L2c8e:;SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.r4=r4;S.r5=r5;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;r4=S.r4;r5=S.r5;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2c8f(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;u32 r4=S.r4;u32 r5=S.r5;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc2c91=0;
{int t1=sx(r5);r4=(t1)&0xffffff;}
{u32 t1=r5;int t2=X[atx(t1)];r5=(r5+1)&0xffffff;a=0;fz=fe=0;fv=0;x0=t2;}
lc2c91=16;if(!lc2c91)goto L2c99;
L2c93:;{int t1=x0;b=((i64)x0*x0<<9);fv=0;fz=fe=b;a=(i64)(t1)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];r5=(r5+1)&0xffffff;{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;x0=t2;}
{int t1=lim(b);fz=fe=a;fv=0;x1=t1;}
if(fz>=0){i64 z=fz,e=fe;int v=fv,c=fc;fv=__builtin_sub_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
{int t1=lim(a);u32 t2=r4;r4=(r4+1)&0xffffff;X[tox(t2)]=t1;} E2c91:if(--lc2c91>0)goto L2c93;
L2c99:;SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.y0=y0;S.y1=y1;S.r4=r4;S.r5=r5;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;y0=S.y0;y1=S.y1;r4=S.r4;r5=S.r5;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2c9a(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int y0=S.y0;int y1=S.y1;u32 r4=S.r4;u32 r5=S.r5;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc2c9f=0;
{x0=1572864;}
{a=((i64)y0*x0<<9);fv=0;fz=fe=a;b=(i64)(-8388608)<<32;}
{int t1=sx(r5);{u64 q=((i64)y0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;r4=(t1)&0xffffff;}
{int t1=lim(a);{u64 q=((i64)y0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;y1=t1;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(b);r5=(r5+1)&0xffffff;x0=t2;y0=t3;}
lc2c9f=16;if(!lc2c9f)goto L2ca6;
L2ca1:;{int t1=x0;a=((i64)y0*x0<<9);fv=0;fz=fe=a;b=(i64)(t1)<<32;}
{int t1=y1;fz=fe=b;fv=0;b=(i64)(t1)<<32;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;fv=b==INT64_MIN;b=(i64)(0-(u64)b);fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r5;int t2=X[atx(t1)];r5=(r5+1)&0xffffff;{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t2;}
{int t1=lim(a);u32 t2=r4;r4=(r4+1)&0xffffff;X[tox(t2)]=t1;} E2c9f:if(--lc2c9f>0)goto L2ca1;
L2ca6:;SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.y0=y0;S.r4=r4;S.r5=r5;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;y0=S.y0;r4=S.r4;r5=S.r5;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2ca7(State& S){
i64 a=S.a;i64 b=S.b;int y0=S.y0;u32 r4=S.r4;u32 r5=S.r5;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc2cae=0;
{b=(i64)(8323072)<<32;}
{int t1=sx(r5);{u64 q=((i64)y0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;r4=(t1)&0xffffff;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=lim(b);y0=t1;}
{u32 t1=r5;int t2=X[atx(t1)];r5=(r5+1)&0xffffff;b=((i64)y0*y0<<9);fv=0;fz=fe=b;a=(i64)(t2)<<32;}
{{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{int t1=lim(b);fv=a==INT64_MIN;a=mag(a);fz=fe=a;y0=t1;}
lc2cae=8;if(!lc2cae)goto L2cb6;
L2cb0:;{u32 t1=r5;int t2=X[atx(t1)];r5=(r5+1)&0xffffff;{u64 q=((i64)y0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;b=(i64)(t2)<<32;}
{{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{int t1=lim(a);u32 t2=r4;r4=(r4+1)&0xffffff;fv=b==INT64_MIN;b=mag(b);fz=fe=b;X[tox(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];r5=(r5+1)&0xffffff;{u64 q=((i64)y0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;a=(i64)(t2)<<32;}
{{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{int t1=lim(b);u32 t2=r4;r4=(r4+1)&0xffffff;fv=a==INT64_MIN;a=mag(a);fz=fe=a;X[tox(t2)]=t1;} E2cae:if(--lc2cae>0)goto L2cb0;
L2cb6:;SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r4=r4;S.r5=r5;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r4=S.r4;r5=S.r5;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2cb7(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r4=S.r4;u32 r5=S.r5;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc2cbf=0;
{b=(i64)(8323072)<<32;}
{int t1=sx(r5);{u64 q=((i64)y0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;r4=(t1)&0xffffff;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=y0;x1=t1;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(b);r5=(r5+1)&0xffffff;x0=t2;y1=t3;}
{u32 t1=r5;int t2=X[atx(t1)];r5=(r5+1)&0xffffff;b=((i64)x0*x0<<9);fv=0;fz=fe=b;y0=t2;}
{{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{a=((i64)y0*y0<<9);fv=0;fz=fe=a;}
lc2cbf=8;if(!lc2cbf)goto L2cc9;
L2cc1:;{{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{int t1=lim(b);b=((i64)x0*y1<<9);fv=0;fz=fe=b;x0=t1;}
{u32 t1=r5;int t2=X[atx(t1)];r5=(r5+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;x0=t2;}
{int t1=lim(a);a=((i64)y1*y0<<9);fv=0;fz=fe=a;y0=t1;}
{int t1=lim(b);u32 t2=r4;r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;X[tox(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];r5=(r5+1)&0xffffff;b=((i64)x0*x0<<9);fv=0;fz=fe=b;y0=t2;}
{{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{int t1=lim(a);u32 t2=r4;r4=(r4+1)&0xffffff;a=((i64)y0*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;} E2cbf:if(--lc2cbf>0)goto L2cc1;
L2cc9:;SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r4=r4;S.r5=r5;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r4=S.r4;r5=S.r5;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2cc2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r4=S.r4;u32 r5=S.r5;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{int t1=lim(b);b=((i64)x0*y1<<9);fv=0;fz=fe=b;x0=t1;}
{u32 t1=r5;int t2=X[atx(t1)];r5=(r5+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;x0=t2;}
{int t1=lim(a);a=((i64)y1*y0<<9);fv=0;fz=fe=a;y0=t1;}
{int t1=lim(b);u32 t2=r4;r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;X[tox(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];r5=(r5+1)&0xffffff;b=((i64)x0*x0<<9);fv=0;fz=fe=b;y0=t2;}
{{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{int t1=lim(a);u32 t2=r4;r4=(r4+1)&0xffffff;a=((i64)y0*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r4=r4;S.r5=r5;S.m0=m0;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r4=S.r4;r5=S.r5;m0=S.m0;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2cca(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r4=S.r4;u32 r5=S.r5;u32 m0=S.m0;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc2cd2=0;
{r0=(1344)&0xffffff;}
{b=(i64)(8323072)<<32;}
{int t1=sx(r5);{u64 q=((i64)y0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;r4=(t1)&0xffffff;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;x1=t2;}
{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(b);r5=(r5+1)&0xffffff;x0=t2;y1=t3;}
{b=((i64)x1*x0<<9);fv=0;fz=fe=b;}
lc2cd2=16;if(!lc2cd2)goto L2cd8;
L2cd4:;{int t1=lim(b);a=((i64)x0*y1<<9);fv=0;fz=fe=a;x1=t1;}
{u32 t1=r5;int t2=X[atx(t1)];r5=(r5+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;x0=t2;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;x1=t2;}
{int t1=lim(a);u32 t2=r4;r4=(r4+1)&0xffffff;b=((i64)x1*x0<<9);fv=0;fz=fe=b;X[tox(t2)]=t1;} E2cd2:if(--lc2cd2>0)goto L2cd4;
L2cd8:;SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.m0=m0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;m0=S.m0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2d1d(State& S){
i64 a=S.a;i64 b=S.b;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 m0=S.m0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
goto L2d1d;
L1853:;SPILL;S.flash(0x210,0);return;
L2d16:;{int t1=X[0x0];y1=t1;}
{{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;y0=6400;}
{r0=(11549)&0xffffff;}
goto L1853;
L2d1d:;{r0=(10246)&0xffffff;}
{int t1=X[0x0];y1=t1;}
{b=((i64)y1<<32);y0=-65536;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;a=(i64)(t2)<<32;}
{set1(a,(int)(a>>32)&(y0));fz=sx(a>>32);fv=0;x1=4063232;}
{int t1=X[atx(r0)];{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;a=(i64)(t1)<<32;}
if(fz!=0)goto L2d35;
{fz=fe=a;fv=0;x1=1023;}
if(fz>=0)goto L2d2f;
{int t1=Y[0x0];set1(b,(int)(b>>32)&(x1));fz=sx(b>>32);fv=0;r0=(t1)&0xffffff;}
{int t1=Y[0x0];{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t1)<<32;}
{int t1=sx(a>>32);u32 t2=r0;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;}
{{u64 q=((i64)61584<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz<0)==fv)goto L2d35;
{int t1=sx(r0);Y[0x0]=t1;}
L2d2f:;{b=(i64)(65536)<<32;}
{{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{bool c=(sx(b>>32)>>10&1);if(c)goto L2d35;}
{int t1=sx(b>>32);X[0x0]=t1;}
goto L2d16;
L2d35:;{int t1=Y[0x0];a=0;fz=fe=0;fv=0;r0=(t1)&0xffffff;}
{int t1=lim(a);X[tox(r0)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n3=n3;S.n4=n4;S.m0=m0;S.m1=m1;S.m3=m3;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n3=S.n3;n4=S.n4;m0=S.m0;m1=S.m1;m3=S.m3;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2d98(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n3=S.n3;u32 n4=S.n4;u32 m0=S.m0;u32 m1=S.m1;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc2d9d=0;int lc2daa=0;int lc2dae=0;int lc2dc4=0;int lc2de2=0;
goto L2d98;
L1853:;SPILL;S.flash(0x210,0);return;
L2d98:;{y1=1024;}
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
L2e29:;SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.y0=y0;S.y1=y1;S.r0=r0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;y0=S.y0;y1=S.y1;r0=S.r0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2e00(State& S){
i64 a=S.a;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
goto L2e00;
L1853:;SPILL;S.flash(0x210,0);return;
L2dfb:;{y0=7168;}
{int t1=sx(a>>32);y1=t1;}
goto L1853;
L2e00:;{int t1=X[0x2fc2];a=(i64)(t1)<<32;}
{r0=(11782)&0xffffff;}
{{u64 q=((i64)32<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
goto L2dfb;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r4=r4;S.m1=m1;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r4=S.r4;m1=S.m1;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2e06(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r4=S.r4;u32 m1=S.m1;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc2e0b=0;
goto L2e06;
L1853:;SPILL;S.flash(0x210,0);return;
L2e06:;{int t1=X[0x2fc1];a=0;fz=fe=0;fv=0;r4=(t1)&0xffffff;}
{r1=(10240)&0xffffff;}
{int t1=lim(a);x0=t1;}
lc2e0b=176;if(!lc2e0b)goto L2e14;
L2e0d:;{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+1)&0xffffff;set1(a,t2);}
{{i64 s=a;int n=16;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{int t1=sx(a>>32);u32 t2=r1;r1=(r1+1)&0xffffff;set1(a,(int)(a>>32)&(x0));fz=sx(a>>32);fv=0;X[tox(t2)]=t1;}
{{i64 s=a;int n=8;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{int t1=sx(a>>32);u32 t2=r1;r1=(r1+1)&0xffffff;set1(a,(int)(a>>32)&(x0));fz=sx(a>>32);fv=0;X[tox(t2)]=t1;}
{{i64 s=a;int n=8;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{int t1=sx(a>>32);u32 t2=r1;r1=(r1+1)&0xffffff;a=0;fz=fe=0;fv=0;X[tox(t2)]=t1;} E2e0b:if(--lc2e0b>0)goto L2e0d;
L2e14:;{int t1=sx(r4);X[0x2fc1]=t1;}
{int t1=X[0x2fc2];y1=t1;}
{y0=6656;}
{r0=(11806)&0xffffff;}
goto L1853;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r4=r4;S.m1=m1;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r4=S.r4;m1=S.m1;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2e1e(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r4=S.r4;u32 m1=S.m1;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc2e0b=0;
goto L2e1e;
L1853:;SPILL;S.flash(0x210,0);return;
L2e06:;{int t1=X[0x2fc1];a=0;fz=fe=0;fv=0;r4=(t1)&0xffffff;}
{r1=(10240)&0xffffff;}
{int t1=lim(a);x0=t1;}
lc2e0b=176;if(!lc2e0b)goto L2e14;
L2e0d:;{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+1)&0xffffff;set1(a,t2);}
{{i64 s=a;int n=16;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{int t1=sx(a>>32);u32 t2=r1;r1=(r1+1)&0xffffff;set1(a,(int)(a>>32)&(x0));fz=sx(a>>32);fv=0;X[tox(t2)]=t1;}
{{i64 s=a;int n=8;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{int t1=sx(a>>32);u32 t2=r1;r1=(r1+1)&0xffffff;set1(a,(int)(a>>32)&(x0));fz=sx(a>>32);fv=0;X[tox(t2)]=t1;}
{{i64 s=a;int n=8;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{int t1=sx(a>>32);u32 t2=r1;r1=(r1+1)&0xffffff;a=0;fz=fe=0;fv=0;X[tox(t2)]=t1;} E2e0b:if(--lc2e0b>0)goto L2e0d;
L2e14:;{int t1=sx(r4);X[0x2fc1]=t1;}
{int t1=X[0x2fc2];y1=t1;}
{y0=6656;}
{r0=(11806)&0xffffff;}
goto L1853;
L2e1e:;{int t1=X[0x2fc2];a=(i64)(t1)<<32;}
{{u64 q=((i64)1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{int t1=sx(a>>32);X[0x2fc2]=t1;}
{set1(a,(int)(a>>32)&(63));fz=sx(a>>32);fv=0;}
if(fz!=0)goto L2e06;
{SPILL;f_ae6(S);FILL;}
{int v=X[0x6];fc=v>>9&1;X[0x6]=sx(v&~0x200);}
{int v=X[0x6];fc=v>>20&1;X[0x6]=sx(v|0x100000);}
{int v=X[0x7];fc=v>>21&1;X[0x7]=sx(v&~0x200000);}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2e2a(State& S){
i64 a=S.a;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
goto L2e2a;
L2e26:;{int v=X[0x6];fc=v>>9&1;X[0x6]=sx(v&~0x200);}
{int v=X[0x6];fc=v>>20&1;X[0x6]=sx(v|0x100000);}
{int v=X[0x7];fc=v>>21&1;X[0x7]=sx(v&~0x200000);}
L2e29:;SPILL;return;
L2e2a:;{int t1=X[0x2fc3];a=(i64)(t1)<<32;}
{{u64 q=((i64)8<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{int t1=lim(a);X[0x2fc3]=t1;}
if(fz!=0)goto L2e29;
{bool c=(X[0x7]>>21&1);if(c)goto L2e26;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.y0=y0;S.y1=y1;S.r0=r0;S.r4=r4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;y0=S.y0;y1=S.y1;r0=S.r0;r4=S.r4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2e40(State& S){
i64 a=S.a;i64 b=S.b;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r4=S.r4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
goto L2e40;
L1853:;SPILL;S.flash(0x210,0);return;
L2e40:;{int t1=X[0x2d92];a=(i64)(t1)<<32;}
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
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.r1=r1;S.r4=r4;S.m1=m1;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;r1=S.r1;r4=S.r4;m1=S.m1;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2e50(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;u32 r1=S.r1;u32 r4=S.r4;u32 m1=S.m1;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc2e55=0;int lc2e6b=0;
{a=0;fz=fe=0;fv=0;r4=(65536)&0xffffff;}
{b=0;fz=fe=0;fv=0;x0=-8192000;}
{x1=5632;}
lc2e55=x1&0xffffff;if(!lc2e55)goto L2e5b;
L2e57:;{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+1)&0xffffff;{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;y0=t2;}
if(fc){i64 z=fz,e=fe;int v=fv,c=fc;set1(a,(int)(a>>32)^(x0));fz=sx(a>>32);fv=0; fz=z;fe=e;fv=v;fc=c;}
{set1(a,~(int)(a>>32));fz=sx(a>>32);fv=0;}
{set1(a,(int)(a>>32)^(y0));fz=sx(a>>32);fv=0;} E2e55:if(--lc2e55>0)goto L2e57;
L2e5b:;{fz=fe=a;fv=0;r1=(10240)&0xffffff;}
{b=0;fz=fe=0;fv=0;x0=0;}
{set0(b,-1032685);}
{SPILL;f_2e88(S);FILL;}
{set0(b,8351232);}
{SPILL;f_2e8a(S);FILL;}
{int t1=X[0x2d92];set0(b,t1);}
{{i64 s=b;int n=13;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{int t1=sx(b>>32);u32 t2=r1;r1=(r1+1)&0xffffff;set1(b,(int)(b>>32)&(x0));fz=sx(b>>32);fv=0;X[tox(t2)]=t1;}
{{i64 s=b;int n=6;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{int t1=sx(b>>32);u32 t2=r1;r1=(r1+1)&0xffffff;set1(b,(int)(b>>32)&(x0));fz=sx(b>>32);fv=0;X[tox(t2)]=t1;}
{int t1=sx(a>>32),t2=sx(a>>8);b=a;X[0x0]=t1;Y[0x0]=t2;}
lc2e6b=7;if(!lc2e6b)goto L2e70;
L2e6d:;{{i64 s=b;int n=7;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{int v=(int)(b>>56);fc=v>>7&1;set2(b,sx(v&~0x80));}
{int t1=(int)(b>>56);u32 t2=r1;r1=(r1+1)&0xffffff;X[tox(t2)]=t1;} E2e6b:if(--lc2e6b>0)goto L2e6d;
L2e70:;{set1(b,247);}
{int t1=sx(b>>32);u32 t2=r1;r1=(r1+1)&0xffffff;X[tox(t2)]=t1;}
{x1=10240;}
{int t1=sx(r1);a=(i64)(t1)<<32;}
{int t1=x1;{u64 q=((i64)x1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;r1=(t1)&0xffffff;}
{SPILL;f_29f6(S);FILL;}
{int t1=X[0x0],t2=Y[0x0];a=((i64)t1<<32)|((i64)(t2&0xffffff)<<8);}
{int t1=X[0x2d92];b=(i64)(t1)<<32;}
{{u64 q=((i64)13344<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz<0)!=fv){a=b;}
{fz=fe=a;fv=0;}
if(fz==0)goto L2e86;
{x0=11840;}
{int v=X[0x6];fc=v>>10&1;X[0x6]=sx(v|0x400);}
{int t1=x0;X[0x2a1a]=t1;}
SPILL;return;
L2e86:;{int v=X[0x6];fc=v>>9&1;X[0x6]=sx(v&~0x200);}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.b=b;S.x0=x0;S.r1=r1;S.m1=m1;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL b=S.b;x0=S.x0;r1=S.r1;m1=S.m1;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2e88(State& S){
i64 b=S.b;int x0=S.x0;u32 r1=S.r1;u32 m1=S.m1;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{{i64 s=b;int n=8;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{int t1=sx(b>>32);u32 t2=r1;r1=(r1+1)&0xffffff;set1(b,(int)(b>>32)&(x0));fz=sx(b>>32);fv=0;X[tox(t2)]=t1;}
{{i64 s=b;int n=8;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{int t1=sx(b>>32);u32 t2=r1;r1=(r1+1)&0xffffff;set1(b,(int)(b>>32)&(x0));fz=sx(b>>32);fv=0;X[tox(t2)]=t1;}
{{i64 s=b;int n=8;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{int t1=sx(b>>32);u32 t2=r1;r1=(r1+1)&0xffffff;set1(b,(int)(b>>32)&(x0));fz=sx(b>>32);fv=0;X[tox(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.b=b;S.x0=x0;S.r1=r1;S.m1=m1;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL b=S.b;x0=S.x0;r1=S.r1;m1=S.m1;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2e8a(State& S){
i64 b=S.b;int x0=S.x0;u32 r1=S.r1;u32 m1=S.m1;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{{i64 s=b;int n=8;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{int t1=sx(b>>32);u32 t2=r1;r1=(r1+1)&0xffffff;set1(b,(int)(b>>32)&(x0));fz=sx(b>>32);fv=0;X[tox(t2)]=t1;}
{{i64 s=b;int n=8;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{int t1=sx(b>>32);u32 t2=r1;r1=(r1+1)&0xffffff;set1(b,(int)(b>>32)&(x0));fz=sx(b>>32);fv=0;X[tox(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.n1=n1;S.n3=n3;S.n4=n4;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;n1=S.n1;n3=S.n3;n4=S.n4;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2ec3(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 n1=S.n1;u32 n3=S.n3;u32 n4=S.n4;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc2ecf=0;int lc2edc=0;int lc2ee6=0;int lc2eed=0;
{m4=(33791)&0xffffff;}
{y0=0;}
{n4=(201)&0xffffff;}
{r4=(51200)&0xffffff;}
{b=0;fz=fe=0;fv=0;x1=5555042;}
{a=(i64)(7915436)<<32;}
{x0=-8388608;}
{int t1=y0;u32 t2=r4;r4=wrap(r4,(int)n4,0x3ff);Y[toy(t2)]=t1;}
lc2ecf=1023;if(!lc2ecf)goto L2ed3;
L2ed1:;{int t1=lim(a);a=((i64)y0*x0<<9);fv=0;fz=fe=a;y0=t1;}
{int t1=y0;u32 t2=r4;r4=wrap(r4,(int)n4,0x3ff);fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;a=rnd(a,0);fz=fe=a;Y[toy(t2)]=t1;} E2ecf:if(--lc2ecf>0)goto L2ed1;
L2ed3:;{b=0;fz=fe=0;fv=0;r1=(3302)&0xffffff;}
for(int q=1806;q>0;q--){{int t1=lim(b);u32 t2=r1;r1=(r1+1)&0xffffff;Y[toy(t2)]=t1;}}
{r0=(3257)&0xffffff;}
{r1=(3303)&0xffffff;}
{n1=(3)&0xffffff;}
lc2edc=7;if(!lc2edc)goto L2ef8;
L2ede:;{r5=(3264)&0xffffff;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+1)&0xffffff;y0=t2;}
{set1(b,4);}
{int t1=sx(r1);r2=(t1)&0xffffff;}
{r3=(51202)&0xffffff;}
{n3=(4)&0xffffff;}
lc2ee6=y0&0xffffff;if(!lc2ee6)goto L2ef4;
L2ee8:;{int t1=sx(b>>32);n4=(t1)&0xffffff;}
{int t1=sx(r3);r4=(t1)&0xffffff;}
{int t1=sx(r2);r1=(t1)&0xffffff;}
{u32 t1=r5;int t2=Y[aty(t1)];r5=(r5+1)&0xffffff;y0=t2;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=wrap(r4,(int)n4,0x3ff);y1=t2;}
lc2eed=256;if(!lc2eed)goto L2ef2;
L2eef:;{int t1=Y[aty(r1)];a=(i64)(t1)<<32;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=wrap(r4,(int)n4,0x3ff);fv=__builtin_add_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;y1=t2;}
{int t1=lim(a);u32 t2=r1;r1=(r1+1)&0xffffff;Y[toy(t2)]=t1;} E2eed:if(--lc2eed>0)goto L2eef;
L2ef2:;{{u64 q=((i64)8<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{r3=(r3+n3)&0xffffff;} E2ee6:if(--lc2ee6>0)goto L2ee8;
L2ef4:;{u32 t1=r2;int t2=Y[aty(t1)];r2=(r2-1)&0xffffff;y0=t2;}
{int t1=y0;u32 t2=r1;r1=(r1-1)&0xffffff;Y[toy(t2)]=t1;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+n1)&0xffffff;y0=t2;}
{int t1=y0;Y[toy(r2)]=t1;} E2edc:if(--lc2edc>0)goto L2ede;
L2ef8:;{int t1=sx(m0);m4=(t1)&0xffffff;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.y0=y0;S.y1=y1;S.r0=r0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;y0=S.y0;y1=S.y1;r0=S.r0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2efa(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
goto L2efa;
L1853:;SPILL;S.flash(0x210,0);return;
L2efa:;{a=(i64)(4640)<<32;}
{i64 qt1=lim48(a,0);int t1=(int)(qt1>>24),t2=sx(qt1);X[0x0]=t1;Y[0x0]=t2;}
{int t1=X[0x0];y1=t1;}
{b=((i64)y1<<32);y0=6400;}
{{u64 q=((i64)64<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{r0=(12042)&0xffffff;}
{int t1=sx(b>>32);X[0x0]=t1;}
{{u64 q=((i64)8896<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz!=0&&(fz<0)==fv))goto L2f17;
goto L1853;
L2f17:;{int t1=Y[0x0];x0=t1;}
{int t1=x0;X[0x76d]=t1;}
{a=(i64)(1024)<<32;}
{i64 qt1=lim48(a,0);int t1=(int)(qt1>>24),t2=sx(qt1);X[0x0]=t1;Y[0x0]=t2;}
{int t1=X[0x0];y1=t1;}
{b=((i64)y1<<32);y0=6400;}
{{u64 q=((i64)64<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{r0=(12074)&0xffffff;}
{int t1=sx(b>>32);X[0x0]=t1;}
{{u64 q=((i64)2024<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz!=0&&(fz<0)==fv))goto L2f37;
goto L1853;
L2f37:;{int t1=Y[0x0];x0=t1;}
{b=0;fz=fe=0;fv=0;a=(i64)(13312)<<32;}
{set0(a,65536);}
{i64 qt1=lim48(a,0);int t1=(int)(qt1>>24),t2=sx(qt1);X[0x0]=t1;Y[0x0]=t2;}
{set1(a,127);}
{int t1=lim(b);set1(a,(int)(a>>32)&(x0));fz=sx(a>>32);fv=0;X[0x9]=t1;}
{int t1=sx(a>>32);X[0x76e]=t1;}
{int t1=X[0x0];y1=t1;}
{b=((i64)y1<<32);y0=6400;}
{{u64 q=((i64)3123<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{r0=(12110)&0xffffff;}
{int t1=sx(b>>32);X[0x0]=t1;}
{{u64 q=((i64)60848<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz!=0&&(fz<0)==fv))goto L2f5a;
goto L1853;
L2f5a:;{int t1=X[0x76d];b=0;fz=fe=0;fv=0;a=(i64)(t1)<<32;}
{int t1=X[0x9];fz=fe=a;fv=0;x0=t1;}
{set1(b,1);}
if(fz!=0){a=b;}
{b=(i64)(1576)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;set1(b,2);}
if(fz!=0){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
{int t1=sx(a>>32);X[0x76d]=t1;}
{set1(a,127);}
{int t1=sx(a>>32);X[0x76c]=t1;}
{y1=12288;}
{int t1=y1;X[0x2fc4]=t1;}
{int t1=X[0x2fc4];y1=t1;}
{{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;y0=6400;}
{r0=(12148)&0xffffff;}
goto L1853;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.y0=y0;S.y1=y1;S.r0=r0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;y0=S.y0;y1=S.y1;r0=S.r0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2f0a(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc2f0a=0;
goto L2f0a;
L1853:;SPILL;S.flash(0x210,0);return;
L2efd:;{int t1=X[0x0];y1=t1;}
{b=((i64)y1<<32);y0=6400;}
{{u64 q=((i64)64<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{r0=(12042)&0xffffff;}
{int t1=sx(b>>32);X[0x0]=t1;}
{{u64 q=((i64)8896<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz!=0&&(fz<0)==fv))goto L2f17;
goto L1853;
L2f0a:;lc2f0a=1280;if(!lc2f0a)goto L2f0e;
L2f0c:;
 E2f0a:if(--lc2f0a>0)goto L2f0c;
L2f0e:;{int t1=X[0x2a00];a=(i64)(t1)<<32;}
{{u64 q=((i64)32<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0)goto L2efd;
{int t1=X[0x0];a=(i64)(t1)<<32;}
{{u64 q=((i64)4608<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{{u32 s=(a>>32)&0xffffff;int n=6;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;}
{int t1=sx(a>>32);X[0x0]=t1;}
L2f17:;{int t1=Y[0x0];x0=t1;}
{int t1=x0;X[0x76d]=t1;}
{a=(i64)(1024)<<32;}
{i64 qt1=lim48(a,0);int t1=(int)(qt1>>24),t2=sx(qt1);X[0x0]=t1;Y[0x0]=t2;}
{int t1=X[0x0];y1=t1;}
{b=((i64)y1<<32);y0=6400;}
{{u64 q=((i64)64<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{r0=(12074)&0xffffff;}
{int t1=sx(b>>32);X[0x0]=t1;}
{{u64 q=((i64)2024<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz!=0&&(fz<0)==fv))goto L2f37;
goto L1853;
L2f37:;{int t1=Y[0x0];x0=t1;}
{b=0;fz=fe=0;fv=0;a=(i64)(13312)<<32;}
{set0(a,65536);}
{i64 qt1=lim48(a,0);int t1=(int)(qt1>>24),t2=sx(qt1);X[0x0]=t1;Y[0x0]=t2;}
{set1(a,127);}
{int t1=lim(b);set1(a,(int)(a>>32)&(x0));fz=sx(a>>32);fv=0;X[0x9]=t1;}
{int t1=sx(a>>32);X[0x76e]=t1;}
{int t1=X[0x0];y1=t1;}
{b=((i64)y1<<32);y0=6400;}
{{u64 q=((i64)3123<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{r0=(12110)&0xffffff;}
{int t1=sx(b>>32);X[0x0]=t1;}
{{u64 q=((i64)60848<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz!=0&&(fz<0)==fv))goto L2f5a;
goto L1853;
L2f5a:;{int t1=X[0x76d];b=0;fz=fe=0;fv=0;a=(i64)(t1)<<32;}
{int t1=X[0x9];fz=fe=a;fv=0;x0=t1;}
{set1(b,1);}
if(fz!=0){a=b;}
{b=(i64)(1576)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;set1(b,2);}
if(fz!=0){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
{int t1=sx(a>>32);X[0x76d]=t1;}
{set1(a,127);}
{int t1=sx(a>>32);X[0x76c]=t1;}
{y1=12288;}
{int t1=y1;X[0x2fc4]=t1;}
{int t1=X[0x2fc4];y1=t1;}
{{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;y0=6400;}
{r0=(12148)&0xffffff;}
goto L1853;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.y0=y0;S.y1=y1;S.r0=r0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;y0=S.y0;y1=S.y1;r0=S.r0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2f1e(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
goto L2f1e;
L1853:;SPILL;S.flash(0x210,0);return;
L2f1e:;{b=((i64)y1<<32);y0=6400;}
{{u64 q=((i64)64<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{r0=(12074)&0xffffff;}
{int t1=sx(b>>32);X[0x0]=t1;}
{{u64 q=((i64)2024<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz!=0&&(fz<0)==fv))goto L2f37;
goto L1853;
L2f37:;{int t1=Y[0x0];x0=t1;}
{b=0;fz=fe=0;fv=0;a=(i64)(13312)<<32;}
{set0(a,65536);}
{i64 qt1=lim48(a,0);int t1=(int)(qt1>>24),t2=sx(qt1);X[0x0]=t1;Y[0x0]=t2;}
{set1(a,127);}
{int t1=lim(b);set1(a,(int)(a>>32)&(x0));fz=sx(a>>32);fv=0;X[0x9]=t1;}
{int t1=sx(a>>32);X[0x76e]=t1;}
{int t1=X[0x0];y1=t1;}
{b=((i64)y1<<32);y0=6400;}
{{u64 q=((i64)3123<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{r0=(12110)&0xffffff;}
{int t1=sx(b>>32);X[0x0]=t1;}
{{u64 q=((i64)60848<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz!=0&&(fz<0)==fv))goto L2f5a;
goto L1853;
L2f5a:;{int t1=X[0x76d];b=0;fz=fe=0;fv=0;a=(i64)(t1)<<32;}
{int t1=X[0x9];fz=fe=a;fv=0;x0=t1;}
{set1(b,1);}
if(fz!=0){a=b;}
{b=(i64)(1576)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;set1(b,2);}
if(fz!=0){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
{int t1=sx(a>>32);X[0x76d]=t1;}
{set1(a,127);}
{int t1=sx(a>>32);X[0x76c]=t1;}
{y1=12288;}
{int t1=y1;X[0x2fc4]=t1;}
{int t1=X[0x2fc4];y1=t1;}
{{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;y0=6400;}
{r0=(12148)&0xffffff;}
goto L1853;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.y0=y0;S.y1=y1;S.r0=r0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;y0=S.y0;y1=S.y1;r0=S.r0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2f2a(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc2f2a=0;
goto L2f2a;
L1853:;SPILL;S.flash(0x210,0);return;
L2f1d:;{int t1=X[0x0];y1=t1;}
{b=((i64)y1<<32);y0=6400;}
{{u64 q=((i64)64<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{r0=(12074)&0xffffff;}
{int t1=sx(b>>32);X[0x0]=t1;}
{{u64 q=((i64)2024<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz!=0&&(fz<0)==fv))goto L2f37;
goto L1853;
L2f2a:;lc2f2a=1280;if(!lc2f2a)goto L2f2e;
L2f2c:;
 E2f2a:if(--lc2f2a>0)goto L2f2c;
L2f2e:;{int t1=X[0x2800];a=(i64)(t1)<<32;}
{{u64 q=((i64)255<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0)goto L2f1d;
{int t1=X[0x0];a=(i64)(t1)<<32;}
{{u64 q=((i64)1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{int t1=sx(a>>32);Y[0x0]=t1;}
goto L2f1d;
L2f37:;{int t1=Y[0x0];x0=t1;}
{b=0;fz=fe=0;fv=0;a=(i64)(13312)<<32;}
{set0(a,65536);}
{i64 qt1=lim48(a,0);int t1=(int)(qt1>>24),t2=sx(qt1);X[0x0]=t1;Y[0x0]=t2;}
{set1(a,127);}
{int t1=lim(b);set1(a,(int)(a>>32)&(x0));fz=sx(a>>32);fv=0;X[0x9]=t1;}
{int t1=sx(a>>32);X[0x76e]=t1;}
{int t1=X[0x0];y1=t1;}
{b=((i64)y1<<32);y0=6400;}
{{u64 q=((i64)3123<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{r0=(12110)&0xffffff;}
{int t1=sx(b>>32);X[0x0]=t1;}
{{u64 q=((i64)60848<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz!=0&&(fz<0)==fv))goto L2f5a;
goto L1853;
L2f5a:;{int t1=X[0x76d];b=0;fz=fe=0;fv=0;a=(i64)(t1)<<32;}
{int t1=X[0x9];fz=fe=a;fv=0;x0=t1;}
{set1(b,1);}
if(fz!=0){a=b;}
{b=(i64)(1576)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;set1(b,2);}
if(fz!=0){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
{int t1=sx(a>>32);X[0x76d]=t1;}
{set1(a,127);}
{int t1=sx(a>>32);X[0x76c]=t1;}
{y1=12288;}
{int t1=y1;X[0x2fc4]=t1;}
{int t1=X[0x2fc4];y1=t1;}
{{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;y0=6400;}
{r0=(12148)&0xffffff;}
goto L1853;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.y0=y0;S.y1=y1;S.r0=r0;S.m0=m0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;y0=S.y0;y1=S.y1;r0=S.r0;m0=S.m0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2f4e(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 m0=S.m0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc2f4e=0;
goto L2f4e;
L1853:;SPILL;S.flash(0x210,0);return;
L2f41:;{int t1=X[0x0];y1=t1;}
{b=((i64)y1<<32);y0=6400;}
{{u64 q=((i64)3123<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{r0=(12110)&0xffffff;}
{int t1=sx(b>>32);X[0x0]=t1;}
{{u64 q=((i64)60848<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz!=0&&(fz<0)==fv))goto L2f5a;
goto L1853;
L2f4e:;lc2f4e=1280;if(!lc2f4e)goto L2f52;
L2f50:;
 E2f4e:if(--lc2f4e>0)goto L2f50;
L2f52:;{int t1=Y[0x0];r0=(t1)&0xffffff;}
{int t1=X[0x2888];a=(i64)(t1)<<32;}
{int t1=X[0x9];b=(i64)(t1)<<32;}
{int t1=sx(a>>32);u32 t2=r0;r0=(r0+1)&0xffffff;{u64 q=a;b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{int t1=sx(b>>32);X[0x9]=t1;}
{int t1=sx(r0);Y[0x0]=t1;}
goto L2f41;
L2f5a:;{int t1=X[0x76d];b=0;fz=fe=0;fv=0;a=(i64)(t1)<<32;}
{int t1=X[0x9];fz=fe=a;fv=0;x0=t1;}
{set1(b,1);}
if(fz!=0){a=b;}
{b=(i64)(1576)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;set1(b,2);}
if(fz!=0){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
{int t1=sx(a>>32);X[0x76d]=t1;}
{set1(a,127);}
{int t1=sx(a>>32);X[0x76c]=t1;}
{y1=12288;}
{int t1=y1;X[0x2fc4]=t1;}
{int t1=X[0x2fc4];y1=t1;}
{{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;y0=6400;}
{r0=(12148)&0xffffff;}
goto L1853;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.m0=m0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;m0=S.m0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2f74(State& S){
i64 a=S.a;i64 b=S.b;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 m0=S.m0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc2f8b=0;
goto L2f74;
L1853:;SPILL;S.flash(0x210,0);return;
L2f6c:;{int t1=X[0x2fc4];y1=t1;}
{{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;y0=6400;}
{r0=(12148)&0xffffff;}
goto L1853;
L2f74:;{int t1=X[0x2fc4];b=0;fz=fe=0;fv=0;y1=t1;}
{set1(b,1);}
{int t1=X[0x2800];{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;a=(i64)(t1)<<32;}
{set1(a,(int)(a>>32)&(-8355712));fz=sx(a>>32);fv=0;}
if(fz!=0)goto L2f83;
{int t1=sx(b>>32);X[0x2fc4]=t1;}
{{u64 q=((i64)13055<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz!=0&&(fz<0)==fv))goto L2f83;
goto L2f6c;
L2f83:;{a=((i64)y1<<32);r0=(1888)&0xffffff;}
{set1(a,(int)(a>>32)&(2047));fz=sx(a>>32);fv=0;}
{set1(b,127);}
{int t1=sx(b>>32);u32 t2=r0;r0=(r0+1)&0xffffff;{u64 q=a;b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;X[tox(t2)]=t1;}
{{u32 s=(b>>32)&0xffffff;int n=7;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;}
{int t1=sx(b>>32);b=0;fz=fe=0;fv=0;x1=t1;}
lc2f8b=6;if(!lc2f8b)goto L2f93;
L2f8d:;{fz=fe=a;fv=0;set1(b,127);}
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{{u64 q=a;fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz!=0&&(fz<0)==fv)){b=a;}
{int t1=sx(b>>32);u32 t2=r0;r0=(r0+1)&0xffffff;{u64 q=b;fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;X[tox(t2)]=t1;} E2f8b:if(--lc2f8b>0)goto L2f8d;
L2f93:;{int t1=x1;X[tox(r0)]=t1;}
{int t1=X[0x721];b=(i64)(t1)<<32;}
{SPILL;f_900(S);FILL;}
SPILL;return;
}
#undef SPILL
#undef FILL
}
