// SPDX-License-Identifier: GPL-3.0-or-later
// The Virus C's own synthesis program, translated from its DSP56362 code by ~/tools/virus_re/gen/gen.py. Never edited by hand.
#include "vault_virus_core.hpp"
namespace virus {
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.n2=n2;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;n2=S.n2;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2b7a8_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 n2=S.n2;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc29213=0;int lc2923b=0;int lc28594=0;
goto L2b7a8;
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
L28527:;{int t1=X[0x2caee];b=((i64)y1<<32);a=(i64)(t1)<<32;}
{{u64 q=((i64)y0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{fz=fe=b;fv=0;}
{int t1=lim(a);X[0x2caee]=t1;}
if((fz!=0&&(fz<0)==fv))goto L2853f;
SPILL;return;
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
L2b7a8:;{int t1=X[0x3c03c];x0=t1;}
{x1=16896;}
{a=((i64)x1*x0<<9);fv=0;fz=fe=a;}
{{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{u32 t1=r1;{u32&r=t1;r=(r+0x52)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{int t1=sx(a>>8);fz=fe=b;fv=0;a=(i64)(t1)<<32;}
if(fz==0){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=X[0x3c04b];b=(i64)(t1)<<32;}
{fz=fe=b;fv=0;}
if(fz==0){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=X[0x3c047];y0=t1;}
{int t1=lim(a);y1=t1;}
{int t1=y1;X[0x3c047]=t1;}
goto L28527;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.n2=n2;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;n2=S.n2;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2b7be_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 n2=S.n2;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc29213=0;int lc2923b=0;int lc2aeb2=0;int lc28594=0;int lc2b7a0=0;
goto L2b7be;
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
L2b774:;
{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r+0x52)&0xffffff;}X[tox(t2)]=t1;}
{int t1=sx(r1);u32 t2=r1;{u32&r=t2;r=(r-0x40)&0xffffff;}X[tox(t2)]=t1;}
{{u64 q=((i64)131072<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{SPILL;f_29101_2(S);FILL;}
{u32 t1=r1;{u32&r=t1;r=(r+0x52)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)262144<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
if((fz<0)!=fv)goto L2b78e;
{int t1=lim(a);a=(i64)(187610)<<32;y0=t1;}
{fv=__builtin_add_overflow(a,((i64)y0*128<<9),&a);fz=fe=a;}
{x0=187618;}
{int t1=lim(a);{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;r2=(t1)&0xffffff;}
if((fz!=0&&(fz<0)==fv)){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
if((fz!=0&&(fz<0)==fv))goto L2b774;
{int t1=X[aty(r2)];x0=t1;}
{int t1=x0;X[0x3c049]=t1;}
L2b78e:;{int t1=X[0x3c04a];b=(i64)(t1)<<32;}
{int t1=sx(r1);fz=fe=b;fv=0;x0=t1;}
if(fz==0){b=((i64)x0<<32);}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if(fz!=0)goto L128;
{u32 t1=r1;{u32&r=t1;r=(r+0x52)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{fz=fe=a;fv=0;}
if(fz==0){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}

{int t1=lim(b);X[0x3c04a]=t1;}
{SPILL;f_2b7a8_2(S);FILL;}
{r0=(245500)&0xffffff;}
{a=0;fz=fe=0;fv=0;x0=32;}
lc2b7a0=x0&0xffffff;if(!lc2b7a0)goto L2b7a4;
L2b7a2:;for(int q=10;q>0;q--){{int t1=lim(a);u32 t2=r0;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;}} E2b7a0:if(--lc2b7a0>0)goto L2b7a2;
L2b7a4:;{SPILL;f_2b02f_2(S);FILL;}
goto L2ae95;
L2b7be:;{int t1=X[0x3c04a];r1=(t1)&0xffffff;}
{SPILL;f_119(S);FILL;}
{int t1=sx(r1);a=0;fz=fe=0;fv=0;b=(i64)(t1)<<32;}

{int t1=lim(a);X[0x3c04a]=t1;}
{int t1=lim(a);fz=fe=b;fv=0;y0=t1;}
if(fz!=0)goto L2b774;
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.x0=x0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL x0=S.x0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2b7c8(State& S){
int x0=S.x0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{x0=0;}
{int t1=x0;X[0x891]=t1;}
{int t1=x0;X[0x3c03c]=t1;}
{int t1=x0;X[0x3c03d]=t1;}
{int t1=x0;X[0x3c047]=t1;}
{int t1=x0;X[0x3c04b]=t1;}
{int t1=x0;X[0x3c04a]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.n0=n0;S.n1=n1;S.n2=n2;S.n5=n5;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;n0=S.n0;n1=S.n1;n2=S.n2;n5=S.n5;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2b7d6_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 n0=S.n0;u32 n1=S.n1;u32 n2=S.n2;u32 n5=S.n5;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc29018=0;int lc29108=0;int lc29172=0;int lc29181=0;
goto L2b7d6;
L128:;SPILL;return;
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
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.n0=n0;S.n2=n2;S.n5=n5;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;n0=S.n0;n2=S.n2;n5=S.n5;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2b7de_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 n0=S.n0;u32 n2=S.n2;u32 n5=S.n5;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc29018=0;int lc29108=0;int lc29172=0;int lc29181=0;
goto L2b7de;
L128:;SPILL;return;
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
L2b7de:;{int t1=Y[0x1];r4=(t1)&0xffffff;}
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
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.n0=n0;S.n2=n2;S.n5=n5;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;n0=S.n0;n2=S.n2;n5=S.n5;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2b7e7_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 n0=S.n0;u32 n2=S.n2;u32 n5=S.n5;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc29018=0;int lc29172=0;int lc29181=0;
goto L2b7e7;
L128:;SPILL;return;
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
L2b7e7:;{u32 t1=r1;{u32&r=t1;r=(r+0x58)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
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
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.n2=n2;S.n5=n5;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;n2=S.n2;n5=S.n5;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2b83a_1(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 n2=S.n2;u32 n5=S.n5;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L2b83a;
L128:;SPILL;return;
L2b83a:;{u32 t1=r1;{u32&r=t1;r=(r+0x54)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)178394<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0)goto L2b858;
{SPILL;f_2b86a_1(S);FILL;}
{SPILL;f_2b89e_1(S);FILL;}
goto L2ba22;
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
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r1=r1;S.r2=r2;S.r4=r4;S.n2=n2;S.m1=m1;S.m2=m2;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r1=S.r1;r2=S.r2;r4=S.r4;n2=S.n2;m1=S.m1;m2=S.m2;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2b86a_1(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 n2=S.n2;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{u32 t1=r1;{u32&r=t1;r=(r+0x56)&0xffffff;}int t2=X[atx(t1)];r2=(t2)&0xffffff;}
{SPILL;f_121_1(S);FILL;}
{u32 t1=r4;{u32&r=t1;r=(r+0x55)&0xffffff;}int t2=X[aty(t1)];x1=t2;}
{x0=786432;}
{a=((i64)x1*x0<<9);fv=0;fz=fe=a;}
{int t1=X[atx(r2)];{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;y1=t1;}
{u32 t1=r2;{u32&r=t1;r=(r+n2)&0xffffff;}int t2=X[aty(t1)];y0=t2;}
{int t1=sx(a>>8);a=(i64)(t1)<<32;}
{{u64 q=((i64)y1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{int t1=y1;u32 t2=r1;{u32&r=t2;r=(r+0x57)&0xffffff;}X[tox(t2)]=t1;}
{int t1=lim(a);y1=t1;}
{int t1=X[0x2df92];b=(i64)(t1)<<32;}
{{u64 q=((i64)6553600<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x0=65536;}
if((fz==0||(fz<0)!=fv)){b=((i64)x0<<32);}

{int t1=lim(b);y0=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.r1=r1;S.r4=r4;S.r5=r5;S.m1=m1;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;r1=S.r1;r4=S.r4;r5=S.r5;m1=S.m1;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2b882_1(State& S){
i64 a=S.a;u32 r1=S.r1;u32 r4=S.r4;u32 r5=S.r5;u32 m1=S.m1;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{a=0;fz=fe=0;fv=0;}
{u32 t1=r4;{u32&r=t1;r=(r+0x5b)&0xffffff;}int t2=X[aty(t1)];r5=(t2)&0xffffff;}
{int t1=sx(r5);u32 t2=r1;{u32&r=t2;r=(r+0x5a)&0xffffff;}X[tox(t2)]=t1;}
{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r+0x59)&0xffffff;}X[tox(t2)]=t1;}
{int t1=lim(a);u32 t2=r4;{u32&r=t2;r=(r+0x5a)&0xffffff;}X[toy(t2)]=t1;}
{int t1=lim(a);u32 t2=r4;{u32&r=t2;r=(r+0x55)&0xffffff;}X[toy(t2)]=t1;}
{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r+0x57)&0xffffff;}X[tox(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.n0=n0;S.n2=n2;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;n0=S.n0;n2=S.n2;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2b890_1(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 n0=S.n0;u32 n2=S.n2;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc29018=0;int lc29172=0;int lc29181=0;
goto L2b890;
L128:;SPILL;return;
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
L2b890:;{int t1=X[0x2eff4];a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;}
if(fz!=0){SPILL;f_280d0_1(S);FILL;}
{u32 t1=r4;{u32&r=t1;r=(r-0x3d)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{fz=fe=a;fv=0;x0=327680;}
if(fz==0)goto L28eeb;
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0)goto L28eeb;
goto L29004;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.n0=n0;S.n2=n2;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;n0=S.n0;n2=S.n2;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2b890_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 n0=S.n0;u32 n2=S.n2;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc29018=0;int lc29172=0;int lc29181=0;
goto L2b890;
L128:;SPILL;return;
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
L2b890:;{int t1=X[0x2eff4];a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;}
if(fz!=0){SPILL;f_280d0_1(S);FILL;}
{u32 t1=r4;{u32&r=t1;r=(r-0x3d)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{fz=fe=a;fv=0;x0=327680;}
if(fz==0)goto L28eeb;
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0)goto L28eeb;
goto L29004;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.n0=n0;S.n2=n2;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;n0=S.n0;n2=S.n2;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2b895_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 n0=S.n0;u32 n2=S.n2;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc29018=0;int lc29172=0;int lc29181=0;
goto L2b895;
L128:;SPILL;return;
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
L2b895:;{u32 t1=r4;{u32&r=t1;r=(r-0x3d)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{fz=fe=a;fv=0;x0=327680;}
if(fz==0)goto L28eeb;
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0)goto L28eeb;
goto L29004;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.n0=n0;S.n2=n2;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;n0=S.n0;n2=S.n2;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2b899_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 n0=S.n0;u32 n2=S.n2;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc29018=0;int lc29172=0;int lc29181=0;
goto L2b899;
L128:;SPILL;return;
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
L2b899:;{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0)goto L28eeb;
goto L29004;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.n0=n0;S.n2=n2;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;n0=S.n0;n2=S.n2;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2b89c_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 n0=S.n0;u32 n2=S.n2;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc29018=0;int lc29172=0;int lc29181=0;
goto L2b89c;
L128:;SPILL;return;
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
L2b89c:;goto L29004;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y1=y1;S.r0=r0;S.r1=r1;S.n0=n0;S.m0=m0;S.m1=m1;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y1=S.y1;r0=S.r0;r1=S.r1;n0=S.n0;m0=S.m0;m1=S.m1;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2b89e_1(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 n0=S.n0;u32 m0=S.m0;u32 m1=S.m1;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc290cf=0;
goto L2b89e;
L290c0:;{int t1=X[0x2ce5f];a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;}
if(fz!=0){SPILL;f_2a134_1(S);FILL;}
{b=(i64)(0)<<32;}
{int t1=sx(r1);x0=t1;}
{u32 t1=r1;{u32&r=t1;r=(r-0x3e)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{fz=fe=a;fv=0;x1=-65536;}
if(fz==0){b=((i64)x1<<32);}
{r0=(22)&0xffffff;}
{n0=(45)&0xffffff;}
{int t1=lim(b);x1=t1;}
{int t1=X[0x2cc1a];a=(i64)(t1)<<32;}
lc290cf=lim(a)&0xffffff;if(!lc290cf)goto L290e3;
L290d1:;{u32 t1=r0;{u32&r=t1;r=(r+0x1)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0)goto L290e2;
{u32 t1=r0;{u32&r=t1;r=(r+0x3)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0)goto L290e2;
{u32 t1=r0;{u32&r=t1;r=(r+0x3)&0xffffff;}int t2=X[aty(t1)];b=(i64)(t2)<<32;}
{{u64 q=((i64)x1<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;a=(i64)(131072)<<32;}
if((fz==0||(fz<0)!=fv))goto L290e2;
{{u64 q=a;fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if(fz==0)goto L290e7;
L290dc:;{int t1=x1;u32 t2=r0;{u32&r=t2;r=(r+0x3)&0xffffff;}X[toy(t2)]=t1;}
{int t1=X[0x2cc1f];a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;}
if(fz==0)goto L290e2;
{int t1=lim(a);u32 t2=r0;{u32&r=t2;r=(r+0x4)&0xffffff;}X[toy(t2)]=t1;}
L290e2:;{r0=(r0+n0)&0xffffff;} E290cf:if(--lc290cf>0)goto L290d1;
L290e3:;{x0=0;}
{int t1=x0;X[0x2cc1f]=t1;}
SPILL;return;
L290e7:;{int t1=X[0x2cc20];a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;}
if(fz!=0)goto L290dc;
{int t1=sx(r0);X[0x2cc20]=t1;}
goto L290e2;
L2b89e:;{int t1=X[0x2eff4];a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;}
if(fz!=0){SPILL;f_280d2_1(S);FILL;}
goto L290c0;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y1=y1;S.r0=r0;S.r1=r1;S.n0=n0;S.m0=m0;S.m1=m1;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y1=S.y1;r0=S.r0;r1=S.r1;n0=S.n0;m0=S.m0;m1=S.m1;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2b8a3_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 n0=S.n0;u32 m0=S.m0;u32 m1=S.m1;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc290cf=0;
goto L2b8a3;
L290c0:;{int t1=X[0x2ce5f];a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;}
if(fz!=0){SPILL;f_2a134_1(S);FILL;}
{b=(i64)(0)<<32;}
{int t1=sx(r1);x0=t1;}
{u32 t1=r1;{u32&r=t1;r=(r-0x3e)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{fz=fe=a;fv=0;x1=-65536;}
if(fz==0){b=((i64)x1<<32);}
{r0=(22)&0xffffff;}
{n0=(45)&0xffffff;}
{int t1=lim(b);x1=t1;}
{int t1=X[0x2cc1a];a=(i64)(t1)<<32;}
lc290cf=lim(a)&0xffffff;if(!lc290cf)goto L290e3;
L290d1:;{u32 t1=r0;{u32&r=t1;r=(r+0x1)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0)goto L290e2;
{u32 t1=r0;{u32&r=t1;r=(r+0x3)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0)goto L290e2;
{u32 t1=r0;{u32&r=t1;r=(r+0x3)&0xffffff;}int t2=X[aty(t1)];b=(i64)(t2)<<32;}
{{u64 q=((i64)x1<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;a=(i64)(131072)<<32;}
if((fz==0||(fz<0)!=fv))goto L290e2;
{{u64 q=a;fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if(fz==0)goto L290e7;
L290dc:;{int t1=x1;u32 t2=r0;{u32&r=t2;r=(r+0x3)&0xffffff;}X[toy(t2)]=t1;}
{int t1=X[0x2cc1f];a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;}
if(fz==0)goto L290e2;
{int t1=lim(a);u32 t2=r0;{u32&r=t2;r=(r+0x4)&0xffffff;}X[toy(t2)]=t1;}
L290e2:;{r0=(r0+n0)&0xffffff;} E290cf:if(--lc290cf>0)goto L290d1;
L290e3:;{x0=0;}
{int t1=x0;X[0x2cc1f]=t1;}
SPILL;return;
L290e7:;{int t1=X[0x2cc20];a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;}
if(fz!=0)goto L290dc;
{int t1=sx(r0);X[0x2cc20]=t1;}
goto L290e2;
L2b8a3:;goto L290c0;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.x1=x1;S.r1=r1;S.r2=r2;S.r4=r4;S.m1=m1;S.m2=m2;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;x1=S.x1;r1=S.r1;r2=S.r2;r4=S.r4;m1=S.m1;m2=S.m2;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2b8a5_2(State& S){
i64 a=S.a;int x0=S.x0;int x1=S.x1;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L2b8a5;
L128:;SPILL;return;
L2b8a5:;{u32 t1=r1;{u32&r=t1;r=(r+0x56)&0xffffff;}int t2=X[atx(t1)];r2=(t2)&0xffffff;}
{int t1=X[0x2df90];x1=t1;}
{u32 t1=r4;{u32&r=t1;r=(r+0x56)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{r2=(r2+1)&0xffffff;}
{int t1=sx(r2);a=(i64)(t1)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)==fv){a=((i64)x1<<32);}

{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r+0x56)&0xffffff;}X[tox(t2)]=t1;}
if((fz<0)!=fv)goto L128;
{u32 t1=r4;{u32&r=t1;r=(r+0x55)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{x0=1;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{u32 t1=r1;{u32&r=t1;r=(r+0x55)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz!=0&&(fz<0)==fv)){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}

{int t1=lim(a);u32 t2=r4;{u32&r=t2;r=(r+0x55)&0xffffff;}X[toy(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r1=r1;S.r4=r4;S.m1=m1;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r1=S.r1;r4=S.r4;m1=S.m1;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2b8c0_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r1=S.r1;u32 r4=S.r4;u32 m1=S.m1;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{SPILL;f_293f1_1(S);FILL;}
{int t1=X[0x2df90];fv=a==INT64_MIN;a=mag(a);fz=fe=a;x1=t1;}
{u32 t1=r4;{u32&r=t1;r=(r+0x56)&0xffffff;}int t2=X[aty(t1)];b=(i64)(t2)<<32;}
{{u64 q=((i64)x1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{int t1=lim(a);y1=t1;}
{int t1=lim(b);a=((i64)x1<<32);y0=t1;}
{fv=__builtin_add_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;}

{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r+0x56)&0xffffff;}X[tox(t2)]=t1;}
{SPILL;f_293f1_1(S);FILL;}
{fv=a==INT64_MIN;a=mag(a);fz=fe=a;}
{u32 t1=r1;{u32&r=t1;r=(r+0x55)&0xffffff;}int t2=X[atx(t1)];y1=t2;}
{int t1=lim(a);y0=t1;}
{a=((i64)y1*y0<<9);fv=0;fz=fe=a;x0=1;}
{fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;}

{int t1=lim(a);u32 t2=r4;{u32&r=t2;r=(r+0x55)&0xffffff;}X[toy(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2b8da_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.r4=r4;S.r5=r5;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL r4=S.r4;r5=S.r5;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2b8db_2(State& S){
u32 r4=S.r4;u32 r5=S.r5;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{u32 t1=r4;{u32&r=t1;r=(r+0x57)&0xffffff;}int t2=X[aty(t1)];r5=(t2)&0xffffff;}



SPILL;S.call(r5,2);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2b8e1_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L2b8e1;
L128:;SPILL;return;
L2b8e1:;{SPILL;f_2b8e9_2(S);FILL;}
{r5=(r5-1)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if(fz==0)goto L2b914;
{int t1=sx(r5);u32 t2=r1;{u32&r=t2;r=(r+0x56)&0xffffff;}X[tox(t2)]=t1;}
{int t1=lim(b);u32 t2=r1;{u32&r=t2;r=(r+0x57)&0xffffff;}X[tox(t2)]=t1;}
SPILL;return;
L2b914:;{u32 t1=r4;{u32&r=t1;r=(r+0x55)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{x0=1;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x1=178395;}
{u32 t1=r1;{u32&r=t1;r=(r+0x54)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{u32 t1=r1;{u32&r=t1;r=(r+0x55)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{{u64 q=((i64)x1<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if(fz==0)goto L2b935;
{int t1=X[0x2df90];{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;r2=(t1)&0xffffff;}
if((fz!=0&&(fz<0)==fv)){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}

{int t1=lim(a);u32 t2=r4;{u32&r=t2;r=(r+0x55)&0xffffff;}X[toy(t2)]=t1;}
L2b926:;{u32 t1=r4;{u32&r=t1;r=(r+0x56)&0xffffff;}int t2=X[aty(t1)];x1=t2;}
{b=(i64)(8323072)<<32;}
L2b929:;{u32 t1=r2;int t2=X[atx(t1)];r2=(r2+1)&0xffffff;a=(i64)(t2)<<32;}
{{u64 q=b;fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)!=fv){b=a;r5=r2;}
{int t1=sx(r2);a=(i64)(t1)<<32;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)!=fv)goto L2b929;
{r5=(r5-1)&0xffffff;}
{int t1=sx(r5);u32 t2=r1;{u32&r=t2;r=(r+0x56)&0xffffff;}X[tox(t2)]=t1;}
{int t1=lim(b);u32 t2=r1;{u32&r=t2;r=(r+0x57)&0xffffff;}X[tox(t2)]=t1;}
SPILL;return;
L2b935:;{int t1=X[0x2df90];{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;r2=(t1)&0xffffff;}
{int t1=lim(a);u32 t2=r4;{u32&r=t2;r=(r+0x55)&0xffffff;}X[toy(t2)]=t1;}
if((fz==0||(fz<0)!=fv))goto L2b926;
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r+0x55)&0xffffff;}X[toy(t2)]=t1;}
{x1=178427;}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=(r+0x57)&0xffffff;}X[toy(t2)]=t1;}
{SPILL;f_2b903_1(S);FILL;}
{r5=(r5-1)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if(fz==0)goto L128;
{int t1=sx(r5);u32 t2=r1;{u32&r=t2;r=(r+0x56)&0xffffff;}X[tox(t2)]=t1;}
{int t1=lim(b);u32 t2=r1;{u32&r=t2;r=(r+0x57)&0xffffff;}X[tox(t2)]=t1;}
goto L128;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y1=y1;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.m1=m1;S.m2=m2;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y1=S.y1;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;m1=S.m1;m2=S.m2;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2b8e9_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y1=S.y1;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{int t1=X[0x2df90];r2=(t1)&0xffffff;}

{int t1=sx(r2);r5=(t1)&0xffffff;}
{u32 t1=r1;{u32&r=t1;r=(r+0x57)&0xffffff;}int t2=X[atx(t1)];y1=t2;}
{u32 t1=r4;{u32&r=t1;r=(r+0x56)&0xffffff;}int t2=X[aty(t1)];x1=t2;}
{b=(i64)(8323072)<<32;}
L2b8f2:;{u32 t1=r2;int t2=X[atx(t1)];r2=(r2+1)&0xffffff;a=(i64)(t2)<<32;}
{{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz==0||(fz<0)!=fv))goto L2b8f7;
{{u64 q=b;fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)!=fv){b=a;r5=r2;}
L2b8f7:;{int t1=sx(r2);a=(i64)(t1)<<32;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x0=8323072;}
if((fz<0)!=fv)goto L2b8f2;
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2b8fb_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L2b8fb;
L128:;SPILL;return;
L2b8fb:;{SPILL;f_2b903_1(S);FILL;}
{r5=(r5-1)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if(fz==0)goto L2b948;
{int t1=sx(r5);u32 t2=r1;{u32&r=t2;r=(r+0x56)&0xffffff;}X[tox(t2)]=t1;}
{int t1=lim(b);u32 t2=r1;{u32&r=t2;r=(r+0x57)&0xffffff;}X[tox(t2)]=t1;}
SPILL;return;
L2b948:;{u32 t1=r4;{u32&r=t1;r=(r+0x55)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{x0=1;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x1=178395;}
{u32 t1=r1;{u32&r=t1;r=(r+0x54)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{u32 t1=r1;{u32&r=t1;r=(r+0x55)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{{u64 q=((i64)x1<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if(fz==0)goto L2b969;
{int t1=X[0x2df90];fz=fe=a;fv=0;r2=(t1)&0xffffff;}
if((fz<0)!=fv){a=((i64)x0<<32);}

{int t1=lim(a);u32 t2=r4;{u32&r=t2;r=(r+0x55)&0xffffff;}X[toy(t2)]=t1;}
L2b95a:;{u32 t1=r4;{u32&r=t1;r=(r+0x56)&0xffffff;}int t2=X[aty(t1)];x1=t2;}
{b=(i64)(0)<<32;}
L2b95d:;{u32 t1=r2;int t2=X[atx(t1)];r2=(r2+1)&0xffffff;a=(i64)(t2)<<32;}
{{u64 q=b;fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz!=0&&(fz<0)==fv)){b=a;r5=r2;}
{int t1=sx(r2);a=(i64)(t1)<<32;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)!=fv)goto L2b95d;
{r5=(r5-1)&0xffffff;}
{int t1=sx(r5);u32 t2=r1;{u32&r=t2;r=(r+0x56)&0xffffff;}X[tox(t2)]=t1;}
{int t1=lim(b);u32 t2=r1;{u32&r=t2;r=(r+0x57)&0xffffff;}X[tox(t2)]=t1;}
SPILL;return;
L2b969:;{int t1=X[0x2df90];fz=fe=a;fv=0;r2=(t1)&0xffffff;}
{int t1=lim(a);u32 t2=r4;{u32&r=t2;r=(r+0x55)&0xffffff;}X[toy(t2)]=t1;}
if((fz<0)==fv)goto L2b95a;
{x0=0;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r+0x55)&0xffffff;}X[toy(t2)]=t1;}
{x1=178401;}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=(r+0x57)&0xffffff;}X[toy(t2)]=t1;}
{SPILL;f_2b8e9_2(S);FILL;}
{r5=(r5-1)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if(fz==0)goto L128;
{int t1=sx(r5);u32 t2=r1;{u32&r=t2;r=(r+0x56)&0xffffff;}X[tox(t2)]=t1;}
{int t1=lim(b);u32 t2=r1;{u32&r=t2;r=(r+0x57)&0xffffff;}X[tox(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y1=y1;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.m1=m1;S.m2=m2;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y1=S.y1;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;m1=S.m1;m2=S.m2;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2b903_1(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y1=S.y1;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{int t1=X[0x2df90];r2=(t1)&0xffffff;}
{u32 t1=r1;{u32&r=t1;r=(r+0x57)&0xffffff;}int t2=X[atx(t1)];y1=t2;}
{u32 t1=r4;{u32&r=t1;r=(r+0x56)&0xffffff;}int t2=X[aty(t1)];x1=t2;}
{int t1=sx(r2);r5=(t1)&0xffffff;}
{b=(i64)(0)<<32;}
L2b90b:;{u32 t1=r2;int t2=X[atx(t1)];r2=(r2+1)&0xffffff;a=(i64)(t2)<<32;}
{{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)==fv)goto L2b910;
{{u64 q=b;fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz!=0&&(fz<0)==fv)){b=a;r5=r2;}
L2b910:;{int t1=sx(r2);a=(i64)(t1)<<32;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x0=0;}
if((fz<0)!=fv)goto L2b90b;
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2b914_1(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L2b914;
L128:;SPILL;return;
L2b914:;{u32 t1=r4;{u32&r=t1;r=(r+0x55)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{x0=1;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x1=178395;}
{u32 t1=r1;{u32&r=t1;r=(r+0x54)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{u32 t1=r1;{u32&r=t1;r=(r+0x55)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{{u64 q=((i64)x1<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if(fz==0)goto L2b935;
{int t1=X[0x2df90];{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;r2=(t1)&0xffffff;}
if((fz!=0&&(fz<0)==fv)){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}

{int t1=lim(a);u32 t2=r4;{u32&r=t2;r=(r+0x55)&0xffffff;}X[toy(t2)]=t1;}
L2b926:;{u32 t1=r4;{u32&r=t1;r=(r+0x56)&0xffffff;}int t2=X[aty(t1)];x1=t2;}
{b=(i64)(8323072)<<32;}
L2b929:;{u32 t1=r2;int t2=X[atx(t1)];r2=(r2+1)&0xffffff;a=(i64)(t2)<<32;}
{{u64 q=b;fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)!=fv){b=a;r5=r2;}
{int t1=sx(r2);a=(i64)(t1)<<32;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)!=fv)goto L2b929;
{r5=(r5-1)&0xffffff;}
{int t1=sx(r5);u32 t2=r1;{u32&r=t2;r=(r+0x56)&0xffffff;}X[tox(t2)]=t1;}
{int t1=lim(b);u32 t2=r1;{u32&r=t2;r=(r+0x57)&0xffffff;}X[tox(t2)]=t1;}
SPILL;return;
L2b935:;{int t1=X[0x2df90];{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;r2=(t1)&0xffffff;}
{int t1=lim(a);u32 t2=r4;{u32&r=t2;r=(r+0x55)&0xffffff;}X[toy(t2)]=t1;}
if((fz==0||(fz<0)!=fv))goto L2b926;
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r+0x55)&0xffffff;}X[toy(t2)]=t1;}
{x1=178427;}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=(r+0x57)&0xffffff;}X[toy(t2)]=t1;}
{SPILL;f_2b903_1(S);FILL;}
{r5=(r5-1)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if(fz==0)goto L128;
{int t1=sx(r5);u32 t2=r1;{u32&r=t2;r=(r+0x56)&0xffffff;}X[tox(t2)]=t1;}
{int t1=lim(b);u32 t2=r1;{u32&r=t2;r=(r+0x57)&0xffffff;}X[tox(t2)]=t1;}
goto L128;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.n0=n0;S.n1=n1;S.n2=n2;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;n0=S.n0;n1=S.n1;n2=S.n2;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2b97d_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 n0=S.n0;u32 n1=S.n1;u32 n2=S.n2;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc29018=0;int lc29172=0;int lc29181=0;
goto L2b97d;
L128:;SPILL;return;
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
L2b890:;{int t1=X[0x2eff4];a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;}
if(fz!=0){SPILL;f_280d0_1(S);FILL;}
{u32 t1=r4;{u32&r=t1;r=(r-0x3d)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{fz=fe=a;fv=0;x0=327680;}
if(fz==0)goto L28eeb;
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0)goto L28eeb;
goto L29004;
L2b97d:;{u32 t1=r4;{u32&r=t1;r=(r+0x58)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{fz=fe=a;fv=0;}
if(fz!=0){SPILL;f_2ba02_2(S);FILL;}
{n1=(110)&0xffffff;}


{x0=8323072;}
{int t1=x0;u32 t2=r1;{u32&r=t2;r=(r-0x40)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r1;{u32&r=t1;r=(r+n1)&0xffffff;}r2=((int)t1)&0xffffff;}
{SPILL;f_121_1(S);FILL;}
{u32 t1=r4;{u32&r=t1;r=(r+0x56)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{int t1=sx(r2);x0=t1;}
{int t1=lim(a);{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;r2=(t1)&0xffffff;}
if((fz<0)==fv)goto L128;
{n1=(94)&0xffffff;}
{int t1=y0;u32 t2=r2;{u32&r=t2;r=(r+n2)&0xffffff;}X[toy(t2)]=t1;}
{int t1=y1;u32 t2=r2;r2=(r2+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=sx(r2);u32 t2=r4;{u32&r=t2;r=(r+0x56)&0xffffff;}X[toy(t2)]=t1;}
{u32 t1=r1;{u32&r=t1;r=(r+n1)&0xffffff;}r2=((int)t1)&0xffffff;}
{int t1=sx(r2);x0=t1;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0)goto L2b99e;
{int t1=X[0x8ed];a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;}
if((fz!=0&&(fz<0)==fv))goto L2b9a9;
{x0=-65536;}
{int t1=x0;u32 t2=r1;{u32&r=t2;r=(r+0x58)&0xffffff;}X[tox(t2)]=t1;}
SPILL;return;
L2b99e:;{u32 t1=r1;{u32&r=t1;r=(r+0x54)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)178394<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0)goto L128;
{int t1=X[0x8ed];a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;}
if((fz!=0&&(fz<0)==fv))goto L2b9a9;
goto L2b890;
L2b9a9:;{int t1=X[0x8eb],t2=Y[0x8eb];a=((i64)t1<<32)|((i64)(t2&0xffffff)<<8);}
{{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{x0=699050;}
{int t1=lim(a);x1=t1;}
{a=((i64)x1*x0<<9);fv=0;fz=fe=a;x0=12;}

{int t1=sx(a>>8);x1=t1;}
{a=((i64)x1*x0<<9);fv=0;fz=fe=a;a=rnd(a,0);fz=fe=a;x0=6;}
{{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0){i64 z=fz,e=fe;int v=fv,c=fc;fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
{fz=fe=a;fv=0;}
{int t1=lim(a);u32 t2=r4;{u32&r=t2;r=(r+0x5a)&0xffffff;}X[toy(t2)]=t1;}
{int t1=sx(r1);X[0x2]=t1;}
{int t1=sx(r4);Y[0x2]=t1;}
if((fz<0)==fv){SPILL;f_2b890_2(S);FILL;}
{int t1=X[0x2];r1=(t1)&0xffffff;}
{int t1=Y[0x2];r4=(t1)&0xffffff;}


{u32 t1=r1;{u32&r=t1;r=(r+0x5c)&0xffffff;}int t2=X[atx(t1)];y1=t2;}
{SPILL;f_2baa7_1(S);FILL;}
{x0=0;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r+0x55)&0xffffff;}X[toy(t2)]=t1;}
{int t1=x0;u32 t2=r1;{u32&r=t2;r=(r+0x57)&0xffffff;}X[tox(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.y1=y1;S.r1=r1;S.r2=r2;S.r4=r4;S.n1=n1;S.n2=n2;S.m1=m1;S.m2=m2;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;y1=S.y1;r1=S.r1;r2=S.r2;r4=S.r4;n1=S.n1;n2=S.n2;m1=S.m1;m2=S.m2;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2b9cd_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int y1=S.y1;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 n1=S.n1;u32 n2=S.n2;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L2b9cd;
L128:;SPILL;return;
L2b9cd:;{n1=(94)&0xffffff;}



{u32 t1=r1;{u32&r=t1;r=(r+n1)&0xffffff;}r2=((int)t1)&0xffffff;}
{SPILL;f_121_1(S);FILL;}
L2b9d3:;{u32 t1=r4;{u32&r=t1;r=(r+0x56)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{int t1=sx(r2);b=(i64)(t1)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz<0)==fv)goto L128;
L2b9d8:;{int t1=X[atx(r2)];a=(i64)(t1)<<32;}
{int t1=sx(r2);{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;b=(i64)(t1)<<32;}
if(fz==0)goto L2b9de;
{r2=(r2+1)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz<0)!=fv)goto L2b9d8;
SPILL;return;
L2b9de:;{u32 t1=r4;{u32&r=t1;r=(r+0x54)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{fz=fe=a;fv=0;x0=-65536;}
if(fz!=0)goto L2b9e9;
{u32 t1=r4;{u32&r=t1;r=(r+0x58)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{fz=fe=a;fv=0;}
if(fz!=0)goto L2b9e9;
{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r+n2)&0xffffff;}X[toy(t2)]=t1;}
{r2=(r2+1)&0xffffff;}
goto L2b9d3;
L2b9e9:;{u32 t1=r2;{u32&r=t1;r=(r+n2)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{int v=x0;fc=v>>0&1;x0=sx(v|0x1);}
{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r+n2)&0xffffff;}X[toy(t2)]=t1;}
{r2=(r2+1)&0xffffff;}
goto L2b9d3;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.y0=y0;S.y1=y1;S.r1=r1;S.r2=r2;S.r4=r4;S.n1=n1;S.n2=n2;S.m1=m1;S.m2=m2;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;y0=S.y0;y1=S.y1;r1=S.r1;r2=S.r2;r4=S.r4;n1=S.n1;n2=S.n2;m1=S.m1;m2=S.m2;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2b9ee_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int y0=S.y0;int y1=S.y1;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 n1=S.n1;u32 n2=S.n2;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L2b9ee;
L128:;SPILL;return;
L2b9ee:;{int t1=lim(a);u32 t2=r4;{u32&r=t2;r=(r+0x54)&0xffffff;}X[toy(t2)]=t1;}
{fz=fe=a;fv=0;n1=(94)&0xffffff;}
if(fz!=0)goto L128;
{y1=-65536;}
{u32 t1=r1;{u32&r=t1;r=(r+n1)&0xffffff;}r2=((int)t1)&0xffffff;}
{SPILL;f_121_1(S);FILL;}
{u32 t1=r4;{u32&r=t1;r=(r+0x56)&0xffffff;}int t2=X[aty(t1)];y0=t2;}
{int t1=sx(r2);b=(i64)(t1)<<32;}
{{u64 q=((i64)y0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz<0)==fv)goto L128;
L2b9fa:;{u32 t1=r2;{u32&r=t1;r=(r+n2)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{bool c=(x0>>0&1)==0;if(c)goto L2b9fe;}
{int t1=y1;u32 t2=r2;{u32&r=t2;r=(r+n2)&0xffffff;}X[toy(t2)]=t1;}
L2b9fe:;{int t1=sx(r2);b=(i64)(t1)<<32;}
{r2=(r2+1)&0xffffff;{u64 q=((i64)y0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz<0)!=fv)goto L2b9fa;
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.b=b;S.x0=x0;S.y0=y0;S.y1=y1;S.r1=r1;S.r2=r2;S.r4=r4;S.n1=n1;S.n2=n2;S.m1=m1;S.m2=m2;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL b=S.b;x0=S.x0;y0=S.y0;y1=S.y1;r1=S.r1;r2=S.r2;r4=S.r4;n1=S.n1;n2=S.n2;m1=S.m1;m2=S.m2;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2b9f2_2(State& S){
i64 b=S.b;int x0=S.x0;int y0=S.y0;int y1=S.y1;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 n1=S.n1;u32 n2=S.n2;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L2b9f2;
L128:;SPILL;return;
L2b9f2:;{y1=-65536;}
{u32 t1=r1;{u32&r=t1;r=(r+n1)&0xffffff;}r2=((int)t1)&0xffffff;}
{SPILL;f_121_1(S);FILL;}
{u32 t1=r4;{u32&r=t1;r=(r+0x56)&0xffffff;}int t2=X[aty(t1)];y0=t2;}
{int t1=sx(r2);b=(i64)(t1)<<32;}
{{u64 q=((i64)y0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz<0)==fv)goto L128;
L2b9fa:;{u32 t1=r2;{u32&r=t1;r=(r+n2)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{bool c=(x0>>0&1)==0;if(c)goto L2b9fe;}
{int t1=y1;u32 t2=r2;{u32&r=t2;r=(r+n2)&0xffffff;}X[toy(t2)]=t1;}
L2b9fe:;{int t1=sx(r2);b=(i64)(t1)<<32;}
{r2=(r2+1)&0xffffff;{u64 q=((i64)y0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz<0)!=fv)goto L2b9fa;
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.y0=y0;S.y1=y1;S.r1=r1;S.r2=r2;S.r4=r4;S.n1=n1;S.n2=n2;S.n5=n5;S.m1=m1;S.m2=m2;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;y0=S.y0;y1=S.y1;r1=S.r1;r2=S.r2;r4=S.r4;n1=S.n1;n2=S.n2;n5=S.n5;m1=S.m1;m2=S.m2;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2ba02_2(State& S){
i64 a=S.a;i64 b=S.b;int y0=S.y0;int y1=S.y1;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 n1=S.n1;u32 n2=S.n2;u32 n5=S.n5;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{n1=(94)&0xffffff;}


{int t1=y1,t2=y0;X[0xd]=t1;Y[0xd]=t2;}
{u32 t1=r1;{u32&r=t1;r=(r+n1)&0xffffff;}r2=((int)t1)&0xffffff;}
{int t1=sx(r2);X[0x2df90]=t1;}
{int t1=sx(r2);b=(i64)(t1)<<32;}
{u32 t1=r4;{u32&r=t1;r=(r+0x56)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{int t1=lim(b);{u64 q=a;fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;r2=(t1)&0xffffff;}
if((fz!=0&&(fz<0)==fv))goto L2ba1e;
{int t1=lim(a);y0=t1;}
{SPILL;f_121_1(S);FILL;}
{int t1=sx(n2);a=0;fz=fe=0;fv=0;n5=(t1)&0xffffff;}
L2ba12:;{u32 t1=r2;{u32&r=t1;r=(r+n2)&0xffffff;}int t2=X[aty(t1)];y1=t2;}
{int v=y1;fc=v>>0&1;}
if(!fc){a=((i64)y0<<32);}
{int t1=sx(r2);b=(i64)(t1)<<32;}
{r2=(r2+1)&0xffffff;{u64 q=((i64)y0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz<0)!=fv)goto L2ba12;
{fz=fe=a;fv=0;n1=(94)&0xffffff;}
if(fz!=0)goto L2ba1e;
{SPILL;f_2b9f2_2(S);FILL;}
{SPILL;f_2ba22_1(S);FILL;}
{SPILL;f_2913e_1(S);FILL;}
L2ba1e:;{int t1=X[0x2df90];r2=(t1)&0xffffff;}
{int t1=X[0xd],t2=Y[0xd];y1=t1;y0=t2;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.n2=n2;S.n5=n5;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;n2=S.n2;n5=S.n5;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2ba22_1(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 n2=S.n2;u32 n5=S.n5;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L2ba22;
L128:;SPILL;return;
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
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.r0=r0;S.r1=r1;S.r2=r2;S.n0=n0;S.m0=m0;S.m1=m1;S.m2=m2;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;r0=S.r0;r1=S.r1;r2=S.r2;n0=S.n0;m0=S.m0;m1=S.m1;m2=S.m2;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2ba4b_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 n0=S.n0;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc29144=0;
goto L2ba4b;
L128:;SPILL;return;
L2913a:;{SPILL;f_2bb48_2(S);FILL;}
{SPILL;f_2a1b0_2(S);FILL;}
L2913e:;{r0=(22)&0xffffff;}
{n0=(45)&0xffffff;}
{x0=-65536;}
{int t1=sx(r1);a=(i64)(t1)<<32;}
{int t1=X[0x2cc1a];x1=t1;}
lc29144=x1&0xffffff;if(!lc29144)goto L2914f;
L29146:;{u32 t1=r0;{u32&r=t1;r=(r+0x1)&0xffffff;}int t2=X[aty(t1)];x1=t2;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0)goto L2914e;
{u32 t1=r0;{u32&r=t1;r=(r+0x3)&0xffffff;}int t2=X[aty(t1)];b=(i64)(t2)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz!=0&&(fz<0)==fv)){b=((i64)x0<<32);}

{int t1=lim(b);u32 t2=r0;{u32&r=t2;r=(r+0x3)&0xffffff;}X[toy(t2)]=t1;}
L2914e:;{r0=(r0+n0)&0xffffff;} E29144:if(--lc29144>0)goto L29146;
L2914f:;SPILL;return;
L2ba4b:;
{int t1=X[0x2df8f];b=(i64)(t1)<<32;}
{fz=fe=b;fv=0;}
if(fz==0){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}

{int t1=lim(a);a=(i64)(191525)<<32;y0=t1;}
{fv=__builtin_add_overflow(a,((i64)y0*128<<9),&a);fz=fe=a;}
{x0=191531;}
{int t1=lim(a);{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;r2=(t1)&0xffffff;}
if((fz!=0&&(fz<0)==fv))goto L128;
{u32 t1=r1;{u32&r=t1;r=(r+0x54)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{int t1=X[aty(r2)];x1=t1;}
{int t1=x1;u32 t2=r1;{u32&r=t2;r=(r+0x54)&0xffffff;}X[tox(t2)]=t1;}
{a=((i64)y0<<32);x0=0;}
{int t1=x0;u32 t2=r1;{u32&r=t2;r=(r-0x3e)&0xffffff;}X[tox(t2)]=t1;}
{{u64 q=((i64)x1<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if(fz==0)goto L128;
{fz=fe=a;fv=0;}
if(fz==0)goto L2913a;
{fz=fe=b;fv=0;}
if(fz==0)goto L2913e;
{{u64 q=((i64)178394<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if(fz==0)goto L2913e;
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.r0=r0;S.r1=r1;S.n0=n0;S.m0=m0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;r0=S.r0;r1=S.r1;n0=S.n0;m0=S.m0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2ba64_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;u32 r0=S.r0;u32 r1=S.r1;u32 n0=S.n0;u32 m0=S.m0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc29144=0;
goto L2ba64;
L2913e:;{r0=(22)&0xffffff;}
{n0=(45)&0xffffff;}
{x0=-65536;}
{int t1=sx(r1);a=(i64)(t1)<<32;}
{int t1=X[0x2cc1a];x1=t1;}
lc29144=x1&0xffffff;if(!lc29144)goto L2914f;
L29146:;{u32 t1=r0;{u32&r=t1;r=(r+0x1)&0xffffff;}int t2=X[aty(t1)];x1=t2;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0)goto L2914e;
{u32 t1=r0;{u32&r=t1;r=(r+0x3)&0xffffff;}int t2=X[aty(t1)];b=(i64)(t2)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz!=0&&(fz<0)==fv)){b=((i64)x0<<32);}

{int t1=lim(b);u32 t2=r0;{u32&r=t2;r=(r+0x3)&0xffffff;}X[toy(t2)]=t1;}
L2914e:;{r0=(r0+n0)&0xffffff;} E29144:if(--lc29144>0)goto L29146;
L2914f:;SPILL;return;
L2ba64:;{fz=fe=b;fv=0;}
if(fz==0)goto L2913e;
{{u64 q=((i64)178394<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if(fz==0)goto L2913e;
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.y0=y0;S.y1=y1;S.r1=r1;S.r2=r2;S.r4=r4;S.n1=n1;S.n2=n2;S.m1=m1;S.m2=m2;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;y0=S.y0;y1=S.y1;r1=S.r1;r2=S.r2;r4=S.r4;n1=S.n1;n2=S.n2;m1=S.m1;m2=S.m2;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2ba6c_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int y0=S.y0;int y1=S.y1;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 n1=S.n1;u32 n2=S.n2;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L2ba6c;
L128:;SPILL;return;
L2b9f2:;{y1=-65536;}
{u32 t1=r1;{u32&r=t1;r=(r+n1)&0xffffff;}r2=((int)t1)&0xffffff;}
{SPILL;f_121_1(S);FILL;}
{u32 t1=r4;{u32&r=t1;r=(r+0x56)&0xffffff;}int t2=X[aty(t1)];y0=t2;}
{int t1=sx(r2);b=(i64)(t1)<<32;}
{{u64 q=((i64)y0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz<0)==fv)goto L128;
L2b9fa:;{u32 t1=r2;{u32&r=t1;r=(r+n2)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{bool c=(x0>>0&1)==0;if(c)goto L2b9fe;}
{int t1=y1;u32 t2=r2;{u32&r=t2;r=(r+n2)&0xffffff;}X[toy(t2)]=t1;}
L2b9fe:;{int t1=sx(r2);b=(i64)(t1)<<32;}
{r2=(r2+1)&0xffffff;{u64 q=((i64)y0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz<0)!=fv)goto L2b9fa;
SPILL;return;
L2ba6c:;
{int t1=lim(a);u32 t2=r4;{u32&r=t2;r=(r+0x58)&0xffffff;}X[toy(t2)]=t1;}
{n1=(94)&0xffffff;}
goto L2b9f2;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.r1=r1;S.m1=m1;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;r1=S.r1;m1=S.m1;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2ba71_2(State& S){
i64 a=S.a;u32 r1=S.r1;u32 m1=S.m1;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;

{{i64 s=a;int n=16;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{set1(a,(int)(a>>32)&(7));fz=sx(a>>32);fv=0;}

{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r+0x55)&0xffffff;}X[tox(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.y0=y0;S.r1=r1;S.m1=m1;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL y0=S.y0;r1=S.r1;m1=S.m1;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2ba78_2(State& S){
int y0=S.y0;u32 r1=S.r1;u32 m1=S.m1;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;

{int v=y0;fc=v>>0&1;y0=sx(v|0x1);}
{int t1=y0;u32 t2=r1;{u32&r=t2;r=(r+0x5c)&0xffffff;}X[tox(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.y1=y1;S.r1=r1;S.r4=r4;S.m1=m1;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;y1=S.y1;r1=S.r1;r4=S.r4;m1=S.m1;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2ba7d_2(State& S){
i64 a=S.a;int y1=S.y1;u32 r1=S.r1;u32 r4=S.r4;u32 m1=S.m1;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;

{u32 t1=r1;{u32&r=t1;r=(r+0x5c)&0xffffff;}int t2=X[atx(t1)];y1=t2;}
{int v=y1;fc=v>>0&1;y1=sx(v|0x1);}
{int t1=y1;u32 t2=r1;{u32&r=t2;r=(r+0x5c)&0xffffff;}X[tox(t2)]=t1;}
{int t1=lim(a);u32 t2=r4;{u32&r=t2;r=(r+0x5c)&0xffffff;}X[toy(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.y1=y1;S.r1=r1;S.r4=r4;S.m1=m1;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;y1=S.y1;r1=S.r1;r4=S.r4;m1=S.m1;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2ba86_2(State& S){
i64 a=S.a;int x0=S.x0;int y1=S.y1;u32 r1=S.r1;u32 r4=S.r4;u32 m1=S.m1;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;

{{i64 s=a;int n=2;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{x0=4194304;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{x0=-8388608;}
{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r+0x5d)&0xffffff;}X[tox(t2)]=t1;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a;}
{u32 t1=r1;{u32&r=t1;r=(r+0x5c)&0xffffff;}int t2=X[atx(t1)];y1=t2;}
{int v=y1;fc=v>>0&1;y1=sx(v|0x1);}
{int t1=y1;u32 t2=r1;{u32&r=t2;r=(r+0x5c)&0xffffff;}X[tox(t2)]=t1;}
{int t1=lim(a);u32 t2=r4;{u32&r=t2;r=(r+0x5d)&0xffffff;}X[toy(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.y0=y0;S.y1=y1;S.r1=r1;S.r4=r4;S.m1=m1;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;y0=S.y0;y1=S.y1;r1=S.r1;r4=S.r4;m1=S.m1;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2ba97_2(State& S){
i64 a=S.a;int x0=S.x0;int y0=S.y0;int y1=S.y1;u32 r1=S.r1;u32 r4=S.r4;u32 m1=S.m1;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;

{fz=fe=a;fv=0;x0=65536;}
if(fz==0){a=((i64)x0<<32);}

{int t1=lim(a);y0=t1;}
{SPILL;f_28e52_2(S);FILL;}
{{i64 s=a;int n=6;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{u32 t1=r1;{u32&r=t1;r=(r+0x5c)&0xffffff;}int t2=X[atx(t1)];y1=t2;}
{int v=y1;fc=v>>0&1;y1=sx(v|0x1);}
{int t1=y1;u32 t2=r1;{u32&r=t2;r=(r+0x5c)&0xffffff;}X[tox(t2)]=t1;}
{int t1=lim(a);u32 t2=r4;{u32&r=t2;r=(r+0x59)&0xffffff;}X[toy(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.n1=n1;S.n2=n2;S.n5=n5;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;n1=S.n1;n2=S.n2;n5=S.n5;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2baa7_1(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 n1=S.n1;u32 n2=S.n2;u32 n5=S.n5;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L2baa7;
L128:;SPILL;return;
L2b83a:;{u32 t1=r1;{u32&r=t1;r=(r+0x54)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)178394<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0)goto L2b858;
{SPILL;f_2b86a_1(S);FILL;}
{SPILL;f_2b89e_1(S);FILL;}
goto L2ba22;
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
L2baa7:;{int t1=y1;u32 t2=r1;{u32&r=t2;r=(r+0x5c)&0xffffff;}X[tox(t2)]=t1;}
{a=(i64)(191461)<<32;}
{fv=__builtin_add_overflow(a,((i64)y1*128<<9),&a);fz=fe=a;}
{x0=191524;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz!=0&&(fz<0)==fv)){a=((i64)x0<<32);}

{int t1=lim(a);r2=(t1)&0xffffff;}
{u32 t1=r4;{u32&r=t1;r=(r+0x5b)&0xffffff;}int t2=X[aty(t1)];r5=(t2)&0xffffff;}

{int t1=X[atx(r2)];b=0;fz=fe=0;fv=0;r2=(t1)&0xffffff;}
L2bab6:;{u32 t1=r4;{u32&r=t1;r=(r+0x59)&0xffffff;}int t2=X[aty(t1)];y0=t2;}
{u32 t1=r4;{u32&r=t1;r=(r+0x5c)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{a=((i64)y0*x0<<9);fv=0;fz=fe=a;}
{{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{x0=-65536;}
{int t1=lim(a);y1=t1;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2+1)&0xffffff;a=(i64)(t2)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0)goto L2bb14;
{int t1=lim(a);x0=t1;}
{a=((i64)x0*y1<<9);fv=0;fz=fe=a;a=rnd(a,0);fz=fe=a;x0=1;}
if(fz==0){a=((i64)x0<<32);}

{int t1=lim(a);X[0xd]=t1;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2+1)&0xffffff;x0=t2;}
{int t1=x0;a=((i64)x0<<32);Y[0xd]=t1;}
L2bac9:;{x1=131072;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)==fv){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)x1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
if((fz<0)==fv){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)x1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
if((fz<0)==fv)goto L2bac9;
{int t1=lim(a);y1=t1;}
{{i64 s=b;int n=16;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;}
{{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{x0=-8388608;}
{int t1=sx(a>>8);a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;}
if((fz!=0&&(fz<0)==fv)){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
{fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a;}
{{i64 s=a;int n=7;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz!=0&&(fz<0)==fv)){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{{u64 q=a;b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{int t1=lim(a);X[0x910]=t1;}
{{u64 q=((i64)y1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=0;}
{fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a;x1=65536;}
{int t1=lim(b);{u64 q=a;b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;y0=t1;}
{int t1=lim(a);X[0x911]=t1;}
{int t1=x0;X[0x912]=t1;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)!=fv)goto L2baeb;
{{u64 q=((i64)x1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{int t1=x1;X[0x911]=t1;}
{int t1=lim(a);X[0x912]=t1;}
L2baeb:;{u32 t1=r1;{u32&r=t1;r=(r+0x5d)&0xffffff;}int t2=X[atx(t1)];x1=t2;}
{u32 t1=r4;{u32&r=t1;r=(r+0x5d)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{bool c=(y0>>16&1)==0;if(c)goto L2baf5;}
{u32 t1=r4;{u32&r=t1;r=(r+0x5d)&0xffffff;}int t2=X[aty(t1)];x1=t2;}
{u32 t1=r1;{u32&r=t1;r=(r+0x5d)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
L2baf5:;{int t1=X[0x910];y0=t1;}
{int t1=X[0x911];a=((i64)y0*x0<<9);fv=0;fz=fe=a;y0=t1;}
{int t1=X[0x912];fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;y0=t1;}
{fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;}
{{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}

{int t1=lim(a);x0=t1;}
{int t1=Y[0xd];a=(i64)(t1)<<32;}
{set1(a,(int)(a>>32)&(-131072));fz=sx(a>>32);fv=0;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{u32 t1=r4;{u32&r=t1;r=(r+0x59)&0xffffff;}int t2=X[aty(t1)];y0=t2;}
{int t1=lim(a);x0=t1;}
{a=((i64)y0*x0<<9);fv=0;fz=fe=a;a=rnd(a,0);fz=fe=a;}
{int t1=X[0xd];y1=t1;}
{int t1=lim(a);a=((i64)y1<<32);x1=t1;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz!=0&&(fz<0)==fv)){a=((i64)x1<<32);}

{int t1=lim(a);{u64 q=((i64)x1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;y1=t1;}

{u32 t1=r2;int t2=X[atx(t1)];int t3=lim(a);r2=(r2+1)&0xffffff;a=(i64)(t2)<<32;y0=t3;}
{{u64 q=((i64)y1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}

{int t1=lim(a);u32 t2=r5;r5=(r5+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=y0;u32 t2=r5;r5=(r5+1)&0xffffff;X[tox(t2)]=t1;}
goto L2bab6;
L2bb14:;{int t1=lim(a);u32 t2=r5;r5=(r5+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=lim(b);x0=t1;}
{u32 t1=r4;{u32&r=t1;r=(r+0x59)&0xffffff;}int t2=X[aty(t1)];y0=t2;}
{b=((i64)y0*x0<<9);fv=0;fz=fe=b;}
{u32 t1=r1;{u32&r=t1;r=(r+0x5b)&0xffffff;}int t2=X[atx(t1)];y0=t2;}
{int t1=lim(b);u32 t2=r1;{u32&r=t2;r=(r+0x5b)&0xffffff;}X[tox(t2)]=t1;}
{int t1=lim(b);y1=t1;}
{u32 t1=r4;{u32&r=t1;r=(r+0x5b)&0xffffff;}int t2=X[aty(t1)];r2=(t2)&0xffffff;}
{int t1=sx(r2);r5=(t1)&0xffffff;}
{u32 t1=r4;{u32&r=t1;r=(r+0x5a)&0xffffff;}int t2=X[aty(t1)];b=(i64)(t2)<<32;}
{{u64 q=((i64)y0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
for(int q=16;q>0;q--){if((fz<0)!=fv){{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}}

{int t1=lim(b);u32 t2=r4;{u32&r=t2;r=(r+0x5a)&0xffffff;}X[toy(t2)]=t1;}
L2bb29:;{u32 t1=r5;int t2=X[aty(t1)];r5=(r5+1)&0xffffff;a=(i64)(t2)<<32;}
{x0=-65536;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0){r5=r2;}
if(fz==0)goto L2bb29;
{int t1=lim(a);fv=a==INT64_MIN;a=mag(a);fz=fe=a;x1=t1;}
{x0=65535;}
{set1(a,(int)(a>>32)&(x0));fz=sx(a>>32);fv=0;}
{int t1=x1;{u64 q=a;fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;a=(i64)(t1)<<32;}
if((fz<0)==fv)goto L2bb29;
{fv=b==INT64_MIN;b=(i64)(0-(u64)b);fz=fe=b;}
{int t1=sx(r5);u32 t2=r1;{u32&r=t2;r=(r+0x5a)&0xffffff;}X[tox(t2)]=t1;}
{int t1=lim(b);u32 t2=r1;{u32&r=t2;r=(r+0x59)&0xffffff;}X[tox(t2)]=t1;}
{fz=fe=a;fv=0;n1=(94)&0xffffff;}
if((fz!=0&&(fz<0)==fv))goto L128;
{u32 t1=r1;{u32&r=t1;r=(r+n1)&0xffffff;}r5=((int)t1)&0xffffff;}
{int t1=sx(r5);b=(i64)(t1)<<32;}
{u32 t1=r4;{u32&r=t1;r=(r+0x56)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{int t1=sx(r5);{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;X[0x2df90]=t1;}
if(fz==0)goto L128;
goto L2b83a;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2bb44_2(State& S){
i64 a=S.a;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;

{int t1=lim(a);X[0x2df8f]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.r1=r1;S.r4=r4;S.m1=m1;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;r1=S.r1;r4=S.r4;m1=S.m1;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2bb48_2(State& S){
i64 a=S.a;u32 r1=S.r1;u32 r4=S.r4;u32 m1=S.m1;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{int t1=sx(r1);a=(i64)(t1)<<32;}
{{u64 q=((i64)94<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}

{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r+0x56)&0xffffff;}X[tox(t2)]=t1;}
{int t1=lim(a);u32 t2=r4;{u32&r=t2;r=(r+0x56)&0xffffff;}X[toy(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r1=r1;S.r4=r4;S.n1=n1;S.n4=n4;S.m1=m1;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r1=S.r1;r4=S.r4;n1=S.n1;n4=S.n4;m1=S.m1;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2bb51(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r1=S.r1;u32 r4=S.r4;u32 n1=S.n1;u32 n4=S.n4;u32 m1=S.m1;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc2bb5e=0;int lc2bb78=0;
{r1=(2111)&0xffffff;}
{n1=(226)&0xffffff;}
{a=(i64)(2205)<<32;}
{x0=226;}
{b=(i64)(245836)<<32;}
{y0=129;}
{x1=178401;}
lc2bb5e=1;if(!lc2bb5e)goto L2bb6d;
L2bb60:;{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r+0x56)&0xffffff;}X[tox(t2)]=t1;}
{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r+0x56)&0xffffff;}X[toy(t2)]=t1;}
{int t1=lim(b);u32 t2=r1;{u32&r=t2;r=(r+0x5a)&0xffffff;}X[tox(t2)]=t1;}
{int t1=lim(b);u32 t2=r1;{u32&r=t2;r=(r+0x5b)&0xffffff;}X[toy(t2)]=t1;}
{int t1=x1;u32 t2=r1;{u32&r=t2;r=(r+0x57)&0xffffff;}X[toy(t2)]=t1;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{r1=(r1+n1)&0xffffff;} E2bb5e:if(--lc2bb5e>0)goto L2bb60;
L2bb6d:;{r1=(154760)&0xffffff;}
{int t1=lim(b);y1=t1;}
{SPILL;f_119(S);FILL;}
{n1=(452)&0xffffff;}
{int t1=sx(n1);b=((i64)y1<<32);n4=(t1)&0xffffff;}
{a=(i64)(154854)<<32;}
{x0=452;}
lc2bb78=15;if(!lc2bb78)goto L2bb88;
L2bb7a:;{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r+0x56)&0xffffff;}X[tox(t2)]=t1;}
{int t1=lim(a);u32 t2=r4;{u32&r=t2;r=(r+0x56)&0xffffff;}X[toy(t2)]=t1;}
{int t1=lim(b);u32 t2=r1;{u32&r=t2;r=(r+0x5a)&0xffffff;}X[tox(t2)]=t1;}
{int t1=lim(b);u32 t2=r4;{u32&r=t2;r=(r+0x5b)&0xffffff;}X[toy(t2)]=t1;}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=(r+0x57)&0xffffff;}X[toy(t2)]=t1;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{r1=(r1+n1)&0xffffff;}
{r4=(r4+n4)&0xffffff;} E2bb78:if(--lc2bb78>0)goto L2bb7a;
L2bb88:;SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r2=r2;S.n0=n0;S.n2=n2;S.m0=m0;S.m1=m1;S.m2=m2;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r2=S.r2;n0=S.n0;n2=S.n2;m0=S.m0;m1=S.m1;m2=S.m2;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2bb89_1(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r2=S.r2;u32 n0=S.n0;u32 n2=S.n2;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc2bbba=0;
goto L2bb89;
L128:;SPILL;return;
L28233:;{y0=-786432;}
{int t1=y0;u32 t2=r0;{u32&r=t2;r=modu(r,-sx(1),0x13f);}r0=t2;X[tox(t2)]=t1;}
{int t1=sx(r0);X[0x2c9b7]=t1;}
{int t1=sx(m1);m0=(t1)&0xffffff;}
{int v=S.pread(0xffffc2);fc=v>>1&1;}
SPILL;return;
L2bb89:;{int t1=X[0x2ec99];a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;}
if(fz==0)goto L128;
{int t1=X[0x2ec40];a=(i64)(t1)<<32;}
{{u64 q=((i64)-5701632<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0)goto L2bb96;
{SPILL;f_291ee_1(S);FILL;}
{SPILL;f_2bf79_1(S);FILL;}
L2bb96:;;
{int t1=X[0x2ec9a];r0=(t1)&0xffffff;}

{int t1=sx(r0);a=(i64)(t1)<<32;}
{{u64 q=((i64)191568<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)==fv)goto L2bba8;
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;y1=t2;}
{int t1=sx(r0);a=(i64)(t1)<<32;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;y0=t2;}
{int t1=X[0x2ec90];x0=t1;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;a=(i64)(191556)<<32;}
if((fz<0)!=fv)goto L2bbbf;
;
goto L2bc1a;
L2bba8:;{x0=191556;}
{int t1=x0;X[0x2ec9a]=t1;}
{int t1=X[0x2ec90];a=(i64)(t1)<<32;}
{x0=191568;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x0=16;}
if((fz<0)==fv){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a; fz=z;fe=e;fv=v;fc=c;}

{int t1=lim(a);X[0x2ec90]=t1;}
{r2=(191552)&0xffffff;}
{n2=(16)&0xffffff;}
lc2bbba=48;if(!lc2bbba)goto L2bbbe;
L2bbbc:;{u32 t1=r2;{u32&r=t1;r=(r+n2)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=x0;u32 t2=r2;r2=(r2+1)&0xffffff;X[tox(t2)]=t1;} E2bbba:if(--lc2bbba>0)goto L2bbbc;
L2bbbe:;goto L2bb96;
L2bbbf:;{int t1=sx(r0);X[0x2ec9a]=t1;}
;
{a=((i64)y1<<32);x0=6291456;}
{int t1=X[0x2ecb7];{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;r0=(t1)&0xffffff;}
if((fz<0)!=fv)goto L2bbc7;
if((fz<0)==fv){SPILL;S.call(r0,1);return;}
L2bbc7:;{int t1=X[0x2ec9f];a=(i64)(t1)<<32;}
{{u64 q=((i64)y1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(-7340032)<<32;}
{x1=-8388608;}
{int t1=lim(a);y1=t1;}
{a=((i64)y0<<32);x0=4194304;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)==fv){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
if((fz<0)!=fv){b=((i64)x1<<32);}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a;}
{{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;x0=786432;}

{int t1=lim(a);a=((i64)y1<<32);y0=t1;}
{fz=fe=a;fv=0;x1=191672;}
L2bbd7:;{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)==fv){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
if((fz<0)==fv)goto L2bbd7;
{{i64 s=a;int n=16;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}

{int t1=lim(a);r0=(t1)&0xffffff;}

{x0=32;}
{int t1=X[atx(r0)];a=((i64)y0*x0<<9);fv=0;fz=fe=a;x0=t1;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{SPILL;f_12f_1(S);FILL;}
{int t1=lim(a);y0=t1;}
{a=(i64)(191750)<<32;}
{fv=__builtin_add_overflow(a,((i64)y0*8<<9),&a);fz=fe=a;}
{int t1=y1;X[0x4]=t1;}
{n0=(8)&0xffffff;}
{int t1=lim(a);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r0=(t1)&0xffffff;}
{int t1=lim(b);{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;X[0xd]=t1;}
{int t1=X[0x2efb0];y1=t1;}
{int t1=sx(a>>8);y0=t1;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;b=((i64)y1*y0<<9);fv=0;fz=fe=b;x0=t2;}
{a=((i64)x0<<32);}
{int t1=lim(b);fv=__builtin_sub_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;x1=t1;}
{fv=__builtin_sub_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+n0)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;x0=t2;}
{fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;x0=t2;}
{fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;x0=t2;}
{int t1=X[0x4];fv=__builtin_add_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;y1=t1;}
{int t1=X[0xd];b=(i64)(t1)<<32;}
{int t1=lim(a);y0=t1;}
{S.ret=0x2bbfd;SPILL;f_2be0f_1(S);if(S.skip){S.skip=0;return;}FILL;}
goto L2bb96;
L2bc1a:;{int t1=X[0x2eca0];a=(i64)(t1)<<32;}
{int t1=X[0x2ec94];fz=fe=a;fv=0;y0=t1;}
if((fz==0||(fz<0)!=fv))goto L2bc66;
{x0=65536;}
{int t1=X[0x2eca3];a=(i64)(t1)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}

{int t1=lim(a);X[0x2eca3]=t1;}
{b=((i64)y0<<32);x0=4194304;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=327680;}
{fv=b==INT64_MIN;b=mag(b);fz=fe=b;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=X[0x2eca1];x0=t1;}
{int t1=X[0x2eca2];{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;x1=t1;}
{int t1=lim(b);y1=t1;}
if((fz==0||(fz<0)!=fv))goto L2bc3e;
L2bc32:;{int t1=y1;X[0x2eca1]=t1;}
{int t1=x1;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;a=(i64)(t1)<<32;}
{x0=4653056;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;x0=8192;}
if((fz!=0&&(fz<0)==fv)){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
{b=((i64)y1<<32);}
{int t1=lim(a);x1=t1;}
{int t1=x1;X[0x2eca2]=t1;}
if((fz!=0&&(fz<0)==fv))goto L2bc32;
L2bc3e:;{int t1=y0;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;a=(i64)(t1)<<32;}
{x0=4194304;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;fv=b==INT64_MIN;b=(i64)(0-(u64)b);fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
{int t1=X[0x2eca4];{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;a=(i64)(t1)<<32;}
{{u64 q=a;fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=65536;}
{{u64 q=mag(((i64)x0<<32)),p=mag(b);fc=q>p;fz=fe=(i64)(p-q);}fv=0;}
if((fz==0||(fz<0)!=fv)){i64 z=fz,e=fe;int v=fv,c=fc;{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
{{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}

{int t1=lim(a);X[0x2eca4]=t1;}
{{i64 s=a;int n=14;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{a=rnd(a,0);fv=0;fz=fe=a;}
{{i64 s=a;int n=14;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}

{int t1=lim(a);a=(i64)(t1)<<32;}
{int t1=X[0x2eca3];b=(i64)(t1)<<32;}
{fz=fe=b;fv=0;}
if(fz!=0)goto L2bc82;
{int t1=X[0x2eca5];x1=t1;}
{int t1=lim(a);{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;X[0x2eca5]=t1;}
if(fz==0)goto L2bc82;
{x0=524288;}
{int t1=x0;X[0x2eca3]=t1;}
{int t1=lim(a);y0=t1;}
{{u32 s=(a>>32)&0xffffff;int n=7;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;}
{b=(i64)(-2097152)<<32;}
{int t1=sx(a>>32);y1=t1;}
{int v=y1;fc=v>>23&1;y1=sx(v&~0x800000);}
{S.ret=0x2bc65;SPILL;f_2be0f_1(S);if(S.skip){S.skip=0;return;}FILL;}
goto L2bc82;
L2bc66:;{b=((i64)y0<<32);x0=4194304;}
{int v=y0;fc=v>>0&1;y0=sx(v|0x1);}
if(fc)goto L2bc82;
{int t1=X[0x2eca0];a=(i64)(t1)<<32;}
{int t1=y0;{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;X[0x2ec94]=t1;}
{x0=65536;}
if(fz==0){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a; fz=z;fe=e;fv=v;fc=c;}

{int t1=lim(a);X[0x2eca0]=t1;}
{int t1=X[0x2ec81];a=(i64)(t1)<<32;}
{{i64 s=b;int n=4;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{int t1=X[0x2eca3];b=(i64)(t1)<<32;}
{int t1=y0;X[0x2eca3]=t1;}
{{u64 q=((i64)y0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{u64 q=b;fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}

{int t1=lim(a);X[0x2ec81]=t1;}
goto L2bc82;
L2bc82:;{int t1=X[0x2eca6];a=(i64)(t1)<<32;}
{int t1=X[0x2ec95];fz=fe=a;fv=0;y0=t1;}
if((fz==0||(fz<0)!=fv))goto L2bcde;
{int t1=y0;b=0;fz=fe=0;fv=0;a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;x0=65536;}
if(fz==0)goto L2bccd;
{int t1=lim(b);X[0x2ecac]=t1;}
L2bc8c:;{int t1=X[0x2eca9];a=(i64)(t1)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}

{int t1=lim(a);X[0x2eca9]=t1;}
{int t1=X[0x2eca6];b=((i64)y0<<32);x0=t1;}
{int t1=X[0x2eca7];{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=t1;}
{int t1=X[0x2eca8];{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;x1=t1;}
{int t1=lim(b);y1=t1;}
if((fz==0||(fz<0)!=fv))goto L2bca7;
L2bc9b:;{int t1=y1;X[0x2eca7]=t1;}
{int t1=x1;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;a=(i64)(t1)<<32;}
{{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;x0=4259840;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;x0=16384;}
if((fz!=0&&(fz<0)==fv)){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
{b=((i64)y1<<32);}
{int t1=lim(a);x1=t1;}
{int t1=x1;X[0x2eca8]=t1;}
if((fz!=0&&(fz<0)==fv))goto L2bc9b;
L2bca7:;{int t1=X[0x2ecaa];fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;a=(i64)(t1)<<32;}
{{u64 q=a;fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=131072;}
{{u64 q=mag(((i64)x0<<32)),p=mag(b);fc=q>p;fz=fe=(i64)(p-q);}fv=0;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}

{int t1=lim(a);X[0x2ecaa]=t1;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{{i64 s=a;int n=16;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{a=rnd(a,0);fv=0;fz=fe=a;}
{{i64 s=a;int n=16;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{x0=-65536;}
{int t1=lim(a);a=(i64)(t1)<<32;}
{set1(a,(int)(a>>32)&(x0));fz=sx(a>>32);fv=0;}
{int t1=X[0x2eca9];b=(i64)(t1)<<32;}
{fz=fe=b;fv=0;}
if(fz!=0)goto L2bd04;
{int t1=X[0x2ecab];x1=t1;}
{int t1=lim(a);{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;X[0x2ecab]=t1;}
if(fz==0)goto L2bd04;
{x0=524288;}
{int t1=x0;X[0x2eca9]=t1;}
{int t1=X[0x2efba];b=(i64)(t1)<<32;}
{int t1=lim(a);fz=fe=b;fv=0;y0=t1;}
if(fz==0)goto L2bd04;
{int t1=lim(b);y1=t1;}
{b=(i64)(-5242880)<<32;}
{S.ret=0x2bccc;SPILL;f_2be0f_1(S);if(S.skip){S.skip=0;return;}FILL;}
goto L2bd04;
L2bccd:;{int t1=X[0x2ecac];a=(i64)(t1)<<32;}
{x0=65536;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=-8388608;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x0=65536;}
{int t1=lim(a);X[0x2ecac]=t1;}
if(fz!=0)goto L2bc8c;
{x0=-524288;}
{int t1=x0;X[0x2eca6]=t1;}
{x0=0;}
{int t1=x0;X[0x2ec82]=t1;}
{int t1=x0;X[0x2ecac]=t1;}
goto L2bd04;
L2bcde:;{b=((i64)y0<<32);x0=196608;}
{int v=y0;fc=v>>0&1;y0=sx(v|0x1);}
if(fc)goto L2bd04;
{int t1=X[0x2eca6];a=(i64)(t1)<<32;}
{int t1=y0;{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;X[0x2ec95]=t1;}
{x0=65536;}
if(fz==0){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a; fz=z;fe=e;fv=v;fc=c;}

{int t1=lim(a);X[0x2eca6]=t1;}
{int t1=X[0x2ec82];a=(i64)(t1)<<32;}
{{i64 s=b;int n=4;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{int t1=X[0x2eca9];b=(i64)(t1)<<32;}
{int t1=y0;X[0x2eca9]=t1;}
{{u64 q=((i64)y0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{u64 q=b;fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}

{int t1=lim(a);X[0x2ec82]=t1;}
{int t1=X[0x2eca6];a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;}
if((fz==0||(fz<0)!=fv))goto L2bd04;
{x0=458752;}
{int t1=x0;X[0x2eca6]=t1;}
{x0=524288;}
{int t1=x0;X[0x2eca9]=t1;}
goto L2bd04;
L2bd04:;{int t1=X[0x2ecad];a=(i64)(t1)<<32;}
{int t1=X[0x2ec96];fz=fe=a;fv=0;y0=t1;}
if((fz<0)!=fv)goto L2bd4a;
{x0=65536;}
{int t1=X[0x2ecad];a=(i64)(t1)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}

{int t1=lim(a);X[0x2ecad]=t1;}
{a=((i64)y0<<32);x0=4194304;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}

{int t1=lim(a);a=(i64)(191777)<<32;y0=t1;}
{fv=__builtin_add_overflow(a,((i64)y0*8<<9),&a);fz=fe=a;}
{SPILL;f_12f_1(S);FILL;}
{{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{int t1=X[0x2efc0];b=(i64)(t1)<<32;}
{x0=4194304;}
{int t1=lim(a);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;y1=t1;}
{{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}

{a=b;x0=-8388608;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{int t1=lim(b);y0=t1;}
{int t1=lim(a);x0=t1;}
{a=((i64)x0*y1<<9);fv=0;fz=fe=a;}

{int t1=lim(a);y1=t1;}
{a=(i64)(183447)<<32;}
{fv=__builtin_add_overflow(a,((i64)y0*16<<9),&a);fz=fe=a;}
{SPILL;f_12f_1(S);FILL;}
{int t1=lim(a);x0=t1;}
{a=((i64)x0*y1<<9);fv=0;fz=fe=a;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=-8388608;}
{{i64 s=a;int n=16;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{{i64 s=a;int n=16;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{a=rnd(a,0);fv=0;fz=fe=a;}
{{i64 s=a;int n=16;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{x0=-65536;}
{int t1=lim(a);a=(i64)(t1)<<32;}
{set1(a,(int)(a>>32)&(x0));fz=sx(a>>32);fv=0;}
{int t1=X[0x2ecad];b=(i64)(t1)<<32;}
{fz=fe=b;fv=0;}
if(fz!=0)goto L2bd58;
{int t1=X[0x2ecae];x1=t1;}
{int t1=lim(a);{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;X[0x2ecae]=t1;}
if(fz==0)goto L2bd58;
{x0=524288;}
{int t1=x0;X[0x2ecad]=t1;}
{b=(i64)(-3145728)<<32;}
{y1=-65536;}
{int t1=lim(a);y0=t1;}
{S.ret=0x2bd49;SPILL;f_2be0f_1(S);if(S.skip){S.skip=0;return;}FILL;}
goto L2bd58;
L2bd4a:;{x1=-4194304;}
{int t1=y0;{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;a=(i64)(t1)<<32;}
if(fz==0)goto L2bd58;
{fz=fe=a;fv=0;x0=4194304;}
if((fz<0)!=fv)goto L2bd58;
{int t1=x1;{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;b=(i64)(t1)<<32;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}

{int t1=lim(b);X[0x2ecad]=t1;}
if((fz<0)!=fv)goto L2c00e;
if((fz<0)==fv)goto L2c01c;
L2bd58:;{int t1=X[0x2ecaf];a=(i64)(t1)<<32;}
{int t1=X[0x2ec97];fz=fe=a;fv=0;y0=t1;}
if((fz<0)!=fv)goto L2bda6;
{int t1=X[0x2efbc];a=(i64)(t1)<<32;}
{x0=4194304;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x0=4325376;}
if((fz<0)!=fv)goto L2bd73;
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)==fv)goto L2bd73;
{a=((i64)y0<<32);x0=4194304;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x0=8323072;}
if((fz<0)==fv){a=((i64)x0<<32);}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=X[0x2ecaf];b=(i64)(t1)<<32;}
{fz=fe=b;fv=0;x0=8323072;}
if(fz!=0){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
if(fz!=0){i64 z=fz,e=fe;int v=fv,c=fc;fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
{int t1=X[0x2ecb2];x1=t1;}
{int t1=lim(a);{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;X[0x2ecb2]=t1;}
if(fz==0)goto L2bdb3;
goto L2bd9d;
L2bd73:;{x0=65536;}
{int t1=X[0x2ecb0];a=(i64)(t1)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}

{int t1=lim(a);X[0x2ecb0]=t1;}
{a=(i64)(191768)<<32;}
{fv=__builtin_add_overflow(a,((i64)y0*8<<9),&a);fz=fe=a;}
{SPILL;f_12f_1(S);FILL;}
{{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{int t1=X[0x2ecb1];b=a;a=(i64)(t1)<<32;}
{{u64 q=a;fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=131072;}
{{u64 q=mag(((i64)x0<<32)),p=mag(b);fc=q>p;fz=fe=(i64)(p-q);}fv=0;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}

{int t1=lim(a);X[0x2ecb1]=t1;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{{i64 s=a;int n=16;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{a=rnd(a,0);fv=0;fz=fe=a;}
{{i64 s=a;int n=16;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{x0=-65536;}
{int t1=lim(a);a=(i64)(t1)<<32;}
{set1(a,(int)(a>>32)&(x0));fz=sx(a>>32);fv=0;}
{int t1=X[0x2ecb0];b=(i64)(t1)<<32;}
{fz=fe=b;fv=0;}
if(fz!=0)goto L2bdb3;
{int t1=X[0x2ecb2];x1=t1;}
{int t1=lim(a);{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;X[0x2ecb2]=t1;}
if(fz==0)goto L2bdb3;
{x0=524288;}
{int t1=x0;X[0x2ecb0]=t1;}
L2bd9d:;{int t1=X[0x2efbc];b=(i64)(t1)<<32;}
{int t1=lim(a);fz=fe=b;fv=0;y0=t1;}
if(fz==0)goto L2bdb3;
{int t1=lim(b);y1=t1;}
{b=(i64)(-5242880)<<32;}
{S.ret=0x2bda5;SPILL;f_2be0f_1(S);if(S.skip){S.skip=0;return;}FILL;}
goto L2bdb3;
L2bda6:;{x0=65536;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=-4194304;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
{int t1=lim(a);X[0x2ecaf]=t1;}
if(fz!=0)goto L2bdb3;
{a=((i64)y0<<32);x0=4194304;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}

{int t1=lim(a);X[0x2ecaf]=t1;}
goto L2bdb3;
L2bdb3:;{int t1=X[0x2ecb3];a=(i64)(t1)<<32;}
{int t1=X[0x2ec93];fz=fe=a;fv=0;y0=t1;}
if((fz<0)!=fv)goto L2be01;
{int t1=X[0x2efbe];a=(i64)(t1)<<32;}
{x0=4194304;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x0=4325376;}
if((fz<0)!=fv)goto L2bdce;
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)==fv)goto L2bdce;
{a=((i64)y0<<32);x0=4194304;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x0=8323072;}
if((fz<0)==fv){a=((i64)x0<<32);}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=X[0x2ecb3];b=(i64)(t1)<<32;}
{fz=fe=b;fv=0;x0=8323072;}
if(fz!=0){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
if(fz!=0){i64 z=fz,e=fe;int v=fv,c=fc;fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
{int t1=X[0x2ecb6];x1=t1;}
{int t1=lim(a);{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;X[0x2ecb6]=t1;}
if(fz==0)goto L2be0e;
goto L2bdf8;
L2bdce:;{x0=65536;}
{int t1=X[0x2ecb4];a=(i64)(t1)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}

{int t1=lim(a);X[0x2ecb4]=t1;}
{a=(i64)(191768)<<32;}
{fv=__builtin_add_overflow(a,((i64)y0*8<<9),&a);fz=fe=a;}
{SPILL;f_12f_1(S);FILL;}
{{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{int t1=X[0x2ecb5];b=a;a=(i64)(t1)<<32;}
{{u64 q=a;fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=131072;}
{{u64 q=mag(((i64)x0<<32)),p=mag(b);fc=q>p;fz=fe=(i64)(p-q);}fv=0;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}

{int t1=lim(a);X[0x2ecb5]=t1;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{{i64 s=a;int n=16;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{a=rnd(a,0);fv=0;fz=fe=a;}
{{i64 s=a;int n=16;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{x0=-65536;}
{int t1=lim(a);a=(i64)(t1)<<32;}
{set1(a,(int)(a>>32)&(x0));fz=sx(a>>32);fv=0;}
{int t1=X[0x2ecb4];b=(i64)(t1)<<32;}
{fz=fe=b;fv=0;}
if(fz!=0)goto L2be0e;
{int t1=X[0x2ecb6];x1=t1;}
{int t1=lim(a);{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;X[0x2ecb6]=t1;}
if(fz==0)goto L2be0e;
{x0=524288;}
{int t1=x0;X[0x2ecb4]=t1;}
L2bdf8:;{int t1=X[0x2efbe];b=(i64)(t1)<<32;}
{int t1=lim(a);fz=fe=b;fv=0;y0=t1;}
if(fz==0)goto L2be0e;
{int t1=lim(b);y1=t1;}
{b=(i64)(-5242880)<<32;}
{S.ret=0x2be00;SPILL;f_2be0f_1(S);if(S.skip){S.skip=0;return;}FILL;}
goto L2be0e;
L2be01:;{x0=65536;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=-4194304;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
{int t1=lim(a);X[0x2ecb3]=t1;}
if(fz!=0)goto L2be0e;
{a=((i64)y0<<32);x0=4194304;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}

{int t1=lim(a);X[0x2ecb3]=t1;}
goto L2be0e;
L2be0e:;SPILL;return;
L2c00e:;{x0=393216;}
{int t1=x0;X[0x2cb2f]=t1;}
{x0=2359296;}
{int t1=x0;X[0x2ec9f]=t1;}
{SPILL;f_28228(S);FILL;}
{y0=65536;}
{int t1=y0;u32 t2=r0;{u32&r=t2;r=modu(r,-sx(1),0x13f);}r0=t2;X[tox(t2)]=t1;}
{y0=8323072;}
{int t1=y0;u32 t2=r0;{u32&r=t2;r=modu(r,-sx(1),0x13f);}r0=t2;X[tox(t2)]=t1;}
goto L28233;
L2c01c:;{x0=458752;}
{int t1=x0;X[0x2cb2f]=t1;}
{x0=3145728;}
{int t1=x0;X[0x2ec9f]=t1;}
{SPILL;f_28228(S);FILL;}
{y0=131072;}
{int t1=y0;u32 t2=r0;{u32&r=t2;r=modu(r,-sx(1),0x13f);}r0=t2;X[tox(t2)]=t1;}
{y0=8323072;}
{int t1=y0;u32 t2=r0;{u32&r=t2;r=modu(r,-sx(1),0x13f);}r0=t2;X[tox(t2)]=t1;}
goto L28233;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r2=r2;S.n0=n0;S.n2=n2;S.m0=m0;S.m1=m1;S.m2=m2;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r2=S.r2;n0=S.n0;n2=S.n2;m0=S.m0;m1=S.m1;m2=S.m2;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2bb89_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r2=S.r2;u32 n0=S.n0;u32 n2=S.n2;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc2bbba=0;
goto L2bb89;
L128:;SPILL;return;
L28233:;{y0=-786432;}
{int t1=y0;u32 t2=r0;{u32&r=t2;r=modu(r,-sx(1),0x13f);}r0=t2;X[tox(t2)]=t1;}
{int t1=sx(r0);X[0x2c9b7]=t1;}
{int t1=sx(m1);m0=(t1)&0xffffff;}
{int v=S.pread(0xffffc2);fc=v>>1&1;}
SPILL;return;
L2bb89:;{int t1=X[0x2ec99];a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;}
if(fz==0)goto L128;
{int t1=X[0x2ec40];a=(i64)(t1)<<32;}
{{u64 q=((i64)-5701632<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0)goto L2bb96;
{SPILL;f_291ee_2(S);FILL;}
{SPILL;f_2bf79_1(S);FILL;}
L2bb96:;;
{int t1=X[0x2ec9a];r0=(t1)&0xffffff;}

{int t1=sx(r0);a=(i64)(t1)<<32;}
{{u64 q=((i64)191568<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)==fv)goto L2bba8;
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;y1=t2;}
{int t1=sx(r0);a=(i64)(t1)<<32;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;y0=t2;}
{int t1=X[0x2ec90];x0=t1;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;a=(i64)(191556)<<32;}
if((fz<0)!=fv)goto L2bbbf;
;
goto L2bc1a;
L2bba8:;{x0=191556;}
{int t1=x0;X[0x2ec9a]=t1;}
{int t1=X[0x2ec90];a=(i64)(t1)<<32;}
{x0=191568;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x0=16;}
if((fz<0)==fv){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a; fz=z;fe=e;fv=v;fc=c;}

{int t1=lim(a);X[0x2ec90]=t1;}
{r2=(191552)&0xffffff;}
{n2=(16)&0xffffff;}
lc2bbba=48;if(!lc2bbba)goto L2bbbe;
L2bbbc:;{u32 t1=r2;{u32&r=t1;r=(r+n2)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=x0;u32 t2=r2;r2=(r2+1)&0xffffff;X[tox(t2)]=t1;} E2bbba:if(--lc2bbba>0)goto L2bbbc;
L2bbbe:;goto L2bb96;
L2bbbf:;{int t1=sx(r0);X[0x2ec9a]=t1;}
;
{a=((i64)y1<<32);x0=6291456;}
{int t1=X[0x2ecb7];{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;r0=(t1)&0xffffff;}
if((fz<0)!=fv)goto L2bbc7;
if((fz<0)==fv){SPILL;S.call(r0,2);return;}
L2bbc7:;{int t1=X[0x2ec9f];a=(i64)(t1)<<32;}
{{u64 q=((i64)y1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(-7340032)<<32;}
{x1=-8388608;}
{int t1=lim(a);y1=t1;}
{a=((i64)y0<<32);x0=4194304;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)==fv){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
if((fz<0)!=fv){b=((i64)x1<<32);}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a;}
{{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;x0=786432;}

{int t1=lim(a);a=((i64)y1<<32);y0=t1;}
{fz=fe=a;fv=0;x1=191672;}
L2bbd7:;{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)==fv){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
if((fz<0)==fv)goto L2bbd7;
{{i64 s=a;int n=16;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}

{int t1=lim(a);r0=(t1)&0xffffff;}

{x0=32;}
{int t1=X[atx(r0)];a=((i64)y0*x0<<9);fv=0;fz=fe=a;x0=t1;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{SPILL;f_12f_1(S);FILL;}
{int t1=lim(a);y0=t1;}
{a=(i64)(191750)<<32;}
{fv=__builtin_add_overflow(a,((i64)y0*8<<9),&a);fz=fe=a;}
{int t1=y1;X[0x4]=t1;}
{n0=(8)&0xffffff;}
{int t1=lim(a);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r0=(t1)&0xffffff;}
{int t1=lim(b);{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;X[0xd]=t1;}
{int t1=X[0x2efb0];y1=t1;}
{int t1=sx(a>>8);y0=t1;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;b=((i64)y1*y0<<9);fv=0;fz=fe=b;x0=t2;}
{a=((i64)x0<<32);}
{int t1=lim(b);fv=__builtin_sub_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;x1=t1;}
{fv=__builtin_sub_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+n0)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;x0=t2;}
{fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;x0=t2;}
{fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;x0=t2;}
{int t1=X[0x4];fv=__builtin_add_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;y1=t1;}
{int t1=X[0xd];b=(i64)(t1)<<32;}
{int t1=lim(a);y0=t1;}
{S.ret=0x2bbfd;SPILL;f_2be0f_2(S);if(S.skip){S.skip=0;return;}FILL;}
goto L2bb96;
L2bc1a:;{int t1=X[0x2eca0];a=(i64)(t1)<<32;}
{int t1=X[0x2ec94];fz=fe=a;fv=0;y0=t1;}
if((fz==0||(fz<0)!=fv))goto L2bc66;
{x0=65536;}
{int t1=X[0x2eca3];a=(i64)(t1)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}

{int t1=lim(a);X[0x2eca3]=t1;}
{b=((i64)y0<<32);x0=4194304;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=327680;}
{fv=b==INT64_MIN;b=mag(b);fz=fe=b;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=X[0x2eca1];x0=t1;}
{int t1=X[0x2eca2];{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;x1=t1;}
{int t1=lim(b);y1=t1;}
if((fz==0||(fz<0)!=fv))goto L2bc3e;
L2bc32:;{int t1=y1;X[0x2eca1]=t1;}
{int t1=x1;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;a=(i64)(t1)<<32;}
{x0=4653056;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;x0=8192;}
if((fz!=0&&(fz<0)==fv)){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
{b=((i64)y1<<32);}
{int t1=lim(a);x1=t1;}
{int t1=x1;X[0x2eca2]=t1;}
if((fz!=0&&(fz<0)==fv))goto L2bc32;
L2bc3e:;{int t1=y0;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;a=(i64)(t1)<<32;}
{x0=4194304;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;fv=b==INT64_MIN;b=(i64)(0-(u64)b);fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
{int t1=X[0x2eca4];{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;a=(i64)(t1)<<32;}
{{u64 q=a;fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=65536;}
{{u64 q=mag(((i64)x0<<32)),p=mag(b);fc=q>p;fz=fe=(i64)(p-q);}fv=0;}
if((fz==0||(fz<0)!=fv)){i64 z=fz,e=fe;int v=fv,c=fc;{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
{{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}

{int t1=lim(a);X[0x2eca4]=t1;}
{{i64 s=a;int n=14;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{a=rnd(a,0);fv=0;fz=fe=a;}
{{i64 s=a;int n=14;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}

{int t1=lim(a);a=(i64)(t1)<<32;}
{int t1=X[0x2eca3];b=(i64)(t1)<<32;}
{fz=fe=b;fv=0;}
if(fz!=0)goto L2bc82;
{int t1=X[0x2eca5];x1=t1;}
{int t1=lim(a);{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;X[0x2eca5]=t1;}
if(fz==0)goto L2bc82;
{x0=524288;}
{int t1=x0;X[0x2eca3]=t1;}
{int t1=lim(a);y0=t1;}
{{u32 s=(a>>32)&0xffffff;int n=7;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;}
{b=(i64)(-2097152)<<32;}
{int t1=sx(a>>32);y1=t1;}
{int v=y1;fc=v>>23&1;y1=sx(v&~0x800000);}
{S.ret=0x2bc65;SPILL;f_2be0f_2(S);if(S.skip){S.skip=0;return;}FILL;}
goto L2bc82;
L2bc66:;{b=((i64)y0<<32);x0=4194304;}
{int v=y0;fc=v>>0&1;y0=sx(v|0x1);}
if(fc)goto L2bc82;
{int t1=X[0x2eca0];a=(i64)(t1)<<32;}
{int t1=y0;{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;X[0x2ec94]=t1;}
{x0=65536;}
if(fz==0){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a; fz=z;fe=e;fv=v;fc=c;}

{int t1=lim(a);X[0x2eca0]=t1;}
{int t1=X[0x2ec81];a=(i64)(t1)<<32;}
{{i64 s=b;int n=4;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{int t1=X[0x2eca3];b=(i64)(t1)<<32;}
{int t1=y0;X[0x2eca3]=t1;}
{{u64 q=((i64)y0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{u64 q=b;fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}

{int t1=lim(a);X[0x2ec81]=t1;}
goto L2bc82;
L2bc82:;{int t1=X[0x2eca6];a=(i64)(t1)<<32;}
{int t1=X[0x2ec95];fz=fe=a;fv=0;y0=t1;}
if((fz==0||(fz<0)!=fv))goto L2bcde;
{int t1=y0;b=0;fz=fe=0;fv=0;a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;x0=65536;}
if(fz==0)goto L2bccd;
{int t1=lim(b);X[0x2ecac]=t1;}
L2bc8c:;{int t1=X[0x2eca9];a=(i64)(t1)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}

{int t1=lim(a);X[0x2eca9]=t1;}
{int t1=X[0x2eca6];b=((i64)y0<<32);x0=t1;}
{int t1=X[0x2eca7];{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=t1;}
{int t1=X[0x2eca8];{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;x1=t1;}
{int t1=lim(b);y1=t1;}
if((fz==0||(fz<0)!=fv))goto L2bca7;
L2bc9b:;{int t1=y1;X[0x2eca7]=t1;}
{int t1=x1;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;a=(i64)(t1)<<32;}
{{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;x0=4259840;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;x0=16384;}
if((fz!=0&&(fz<0)==fv)){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
{b=((i64)y1<<32);}
{int t1=lim(a);x1=t1;}
{int t1=x1;X[0x2eca8]=t1;}
if((fz!=0&&(fz<0)==fv))goto L2bc9b;
L2bca7:;{int t1=X[0x2ecaa];fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;a=(i64)(t1)<<32;}
{{u64 q=a;fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=131072;}
{{u64 q=mag(((i64)x0<<32)),p=mag(b);fc=q>p;fz=fe=(i64)(p-q);}fv=0;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}

{int t1=lim(a);X[0x2ecaa]=t1;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{{i64 s=a;int n=16;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{a=rnd(a,0);fv=0;fz=fe=a;}
{{i64 s=a;int n=16;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{x0=-65536;}
{int t1=lim(a);a=(i64)(t1)<<32;}
{set1(a,(int)(a>>32)&(x0));fz=sx(a>>32);fv=0;}
{int t1=X[0x2eca9];b=(i64)(t1)<<32;}
{fz=fe=b;fv=0;}
if(fz!=0)goto L2bd04;
{int t1=X[0x2ecab];x1=t1;}
{int t1=lim(a);{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;X[0x2ecab]=t1;}
if(fz==0)goto L2bd04;
{x0=524288;}
{int t1=x0;X[0x2eca9]=t1;}
{int t1=X[0x2efba];b=(i64)(t1)<<32;}
{int t1=lim(a);fz=fe=b;fv=0;y0=t1;}
if(fz==0)goto L2bd04;
{int t1=lim(b);y1=t1;}
{b=(i64)(-5242880)<<32;}
{S.ret=0x2bccc;SPILL;f_2be0f_2(S);if(S.skip){S.skip=0;return;}FILL;}
goto L2bd04;
L2bccd:;{int t1=X[0x2ecac];a=(i64)(t1)<<32;}
{x0=65536;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=-8388608;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x0=65536;}
{int t1=lim(a);X[0x2ecac]=t1;}
if(fz!=0)goto L2bc8c;
{x0=-524288;}
{int t1=x0;X[0x2eca6]=t1;}
{x0=0;}
{int t1=x0;X[0x2ec82]=t1;}
{int t1=x0;X[0x2ecac]=t1;}
goto L2bd04;
L2bcde:;{b=((i64)y0<<32);x0=196608;}
{int v=y0;fc=v>>0&1;y0=sx(v|0x1);}
if(fc)goto L2bd04;
{int t1=X[0x2eca6];a=(i64)(t1)<<32;}
{int t1=y0;{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;X[0x2ec95]=t1;}
{x0=65536;}
if(fz==0){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a; fz=z;fe=e;fv=v;fc=c;}

{int t1=lim(a);X[0x2eca6]=t1;}
{int t1=X[0x2ec82];a=(i64)(t1)<<32;}
{{i64 s=b;int n=4;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{int t1=X[0x2eca9];b=(i64)(t1)<<32;}
{int t1=y0;X[0x2eca9]=t1;}
{{u64 q=((i64)y0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{u64 q=b;fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}

{int t1=lim(a);X[0x2ec82]=t1;}
{int t1=X[0x2eca6];a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;}
if((fz==0||(fz<0)!=fv))goto L2bd04;
{x0=458752;}
{int t1=x0;X[0x2eca6]=t1;}
{x0=524288;}
{int t1=x0;X[0x2eca9]=t1;}
goto L2bd04;
L2bd04:;{int t1=X[0x2ecad];a=(i64)(t1)<<32;}
{int t1=X[0x2ec96];fz=fe=a;fv=0;y0=t1;}
if((fz<0)!=fv)goto L2bd4a;
{x0=65536;}
{int t1=X[0x2ecad];a=(i64)(t1)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}

{int t1=lim(a);X[0x2ecad]=t1;}
{a=((i64)y0<<32);x0=4194304;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}

{int t1=lim(a);a=(i64)(191777)<<32;y0=t1;}
{fv=__builtin_add_overflow(a,((i64)y0*8<<9),&a);fz=fe=a;}
{SPILL;f_12f_1(S);FILL;}
{{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{int t1=X[0x2efc0];b=(i64)(t1)<<32;}
{x0=4194304;}
{int t1=lim(a);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;y1=t1;}
{{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}

{a=b;x0=-8388608;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{int t1=lim(b);y0=t1;}
{int t1=lim(a);x0=t1;}
{a=((i64)x0*y1<<9);fv=0;fz=fe=a;}

{int t1=lim(a);y1=t1;}
{a=(i64)(183447)<<32;}
{fv=__builtin_add_overflow(a,((i64)y0*16<<9),&a);fz=fe=a;}
{SPILL;f_12f_1(S);FILL;}
{int t1=lim(a);x0=t1;}
{a=((i64)x0*y1<<9);fv=0;fz=fe=a;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=-8388608;}
{{i64 s=a;int n=16;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{{i64 s=a;int n=16;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{a=rnd(a,0);fv=0;fz=fe=a;}
{{i64 s=a;int n=16;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{x0=-65536;}
{int t1=lim(a);a=(i64)(t1)<<32;}
{set1(a,(int)(a>>32)&(x0));fz=sx(a>>32);fv=0;}
{int t1=X[0x2ecad];b=(i64)(t1)<<32;}
{fz=fe=b;fv=0;}
if(fz!=0)goto L2bd58;
{int t1=X[0x2ecae];x1=t1;}
{int t1=lim(a);{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;X[0x2ecae]=t1;}
if(fz==0)goto L2bd58;
{x0=524288;}
{int t1=x0;X[0x2ecad]=t1;}
{b=(i64)(-3145728)<<32;}
{y1=-65536;}
{int t1=lim(a);y0=t1;}
{S.ret=0x2bd49;SPILL;f_2be0f_2(S);if(S.skip){S.skip=0;return;}FILL;}
goto L2bd58;
L2bd4a:;{x1=-4194304;}
{int t1=y0;{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;a=(i64)(t1)<<32;}
if(fz==0)goto L2bd58;
{fz=fe=a;fv=0;x0=4194304;}
if((fz<0)!=fv)goto L2bd58;
{int t1=x1;{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;b=(i64)(t1)<<32;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}

{int t1=lim(b);X[0x2ecad]=t1;}
if((fz<0)!=fv)goto L2c00e;
if((fz<0)==fv)goto L2c01c;
L2bd58:;{int t1=X[0x2ecaf];a=(i64)(t1)<<32;}
{int t1=X[0x2ec97];fz=fe=a;fv=0;y0=t1;}
if((fz<0)!=fv)goto L2bda6;
{int t1=X[0x2efbc];a=(i64)(t1)<<32;}
{x0=4194304;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x0=4325376;}
if((fz<0)!=fv)goto L2bd73;
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)==fv)goto L2bd73;
{a=((i64)y0<<32);x0=4194304;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x0=8323072;}
if((fz<0)==fv){a=((i64)x0<<32);}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=X[0x2ecaf];b=(i64)(t1)<<32;}
{fz=fe=b;fv=0;x0=8323072;}
if(fz!=0){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
if(fz!=0){i64 z=fz,e=fe;int v=fv,c=fc;fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
{int t1=X[0x2ecb2];x1=t1;}
{int t1=lim(a);{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;X[0x2ecb2]=t1;}
if(fz==0)goto L2bdb3;
goto L2bd9d;
L2bd73:;{x0=65536;}
{int t1=X[0x2ecb0];a=(i64)(t1)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}

{int t1=lim(a);X[0x2ecb0]=t1;}
{a=(i64)(191768)<<32;}
{fv=__builtin_add_overflow(a,((i64)y0*8<<9),&a);fz=fe=a;}
{SPILL;f_12f_1(S);FILL;}
{{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{int t1=X[0x2ecb1];b=a;a=(i64)(t1)<<32;}
{{u64 q=a;fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=131072;}
{{u64 q=mag(((i64)x0<<32)),p=mag(b);fc=q>p;fz=fe=(i64)(p-q);}fv=0;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}

{int t1=lim(a);X[0x2ecb1]=t1;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{{i64 s=a;int n=16;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{a=rnd(a,0);fv=0;fz=fe=a;}
{{i64 s=a;int n=16;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{x0=-65536;}
{int t1=lim(a);a=(i64)(t1)<<32;}
{set1(a,(int)(a>>32)&(x0));fz=sx(a>>32);fv=0;}
{int t1=X[0x2ecb0];b=(i64)(t1)<<32;}
{fz=fe=b;fv=0;}
if(fz!=0)goto L2bdb3;
{int t1=X[0x2ecb2];x1=t1;}
{int t1=lim(a);{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;X[0x2ecb2]=t1;}
if(fz==0)goto L2bdb3;
{x0=524288;}
{int t1=x0;X[0x2ecb0]=t1;}
L2bd9d:;{int t1=X[0x2efbc];b=(i64)(t1)<<32;}
{int t1=lim(a);fz=fe=b;fv=0;y0=t1;}
if(fz==0)goto L2bdb3;
{int t1=lim(b);y1=t1;}
{b=(i64)(-5242880)<<32;}
{S.ret=0x2bda5;SPILL;f_2be0f_2(S);if(S.skip){S.skip=0;return;}FILL;}
goto L2bdb3;
L2bda6:;{x0=65536;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=-4194304;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
{int t1=lim(a);X[0x2ecaf]=t1;}
if(fz!=0)goto L2bdb3;
{a=((i64)y0<<32);x0=4194304;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}

{int t1=lim(a);X[0x2ecaf]=t1;}
goto L2bdb3;
L2bdb3:;{int t1=X[0x2ecb3];a=(i64)(t1)<<32;}
{int t1=X[0x2ec93];fz=fe=a;fv=0;y0=t1;}
if((fz<0)!=fv)goto L2be01;
{int t1=X[0x2efbe];a=(i64)(t1)<<32;}
{x0=4194304;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x0=4325376;}
if((fz<0)!=fv)goto L2bdce;
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)==fv)goto L2bdce;
{a=((i64)y0<<32);x0=4194304;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x0=8323072;}
if((fz<0)==fv){a=((i64)x0<<32);}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=X[0x2ecb3];b=(i64)(t1)<<32;}
{fz=fe=b;fv=0;x0=8323072;}
if(fz!=0){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
if(fz!=0){i64 z=fz,e=fe;int v=fv,c=fc;fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
{int t1=X[0x2ecb6];x1=t1;}
{int t1=lim(a);{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;X[0x2ecb6]=t1;}
if(fz==0)goto L2be0e;
goto L2bdf8;
L2bdce:;{x0=65536;}
{int t1=X[0x2ecb4];a=(i64)(t1)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}

{int t1=lim(a);X[0x2ecb4]=t1;}
{a=(i64)(191768)<<32;}
{fv=__builtin_add_overflow(a,((i64)y0*8<<9),&a);fz=fe=a;}
{SPILL;f_12f_1(S);FILL;}
{{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{int t1=X[0x2ecb5];b=a;a=(i64)(t1)<<32;}
{{u64 q=a;fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=131072;}
{{u64 q=mag(((i64)x0<<32)),p=mag(b);fc=q>p;fz=fe=(i64)(p-q);}fv=0;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}

{int t1=lim(a);X[0x2ecb5]=t1;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{{i64 s=a;int n=16;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{a=rnd(a,0);fv=0;fz=fe=a;}
{{i64 s=a;int n=16;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{x0=-65536;}
{int t1=lim(a);a=(i64)(t1)<<32;}
{set1(a,(int)(a>>32)&(x0));fz=sx(a>>32);fv=0;}
{int t1=X[0x2ecb4];b=(i64)(t1)<<32;}
{fz=fe=b;fv=0;}
if(fz!=0)goto L2be0e;
{int t1=X[0x2ecb6];x1=t1;}
{int t1=lim(a);{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;X[0x2ecb6]=t1;}
if(fz==0)goto L2be0e;
{x0=524288;}
{int t1=x0;X[0x2ecb4]=t1;}
L2bdf8:;{int t1=X[0x2efbe];b=(i64)(t1)<<32;}
{int t1=lim(a);fz=fe=b;fv=0;y0=t1;}
if(fz==0)goto L2be0e;
{int t1=lim(b);y1=t1;}
{b=(i64)(-5242880)<<32;}
{S.ret=0x2be00;SPILL;f_2be0f_2(S);if(S.skip){S.skip=0;return;}FILL;}
goto L2be0e;
L2be01:;{x0=65536;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=-4194304;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
{int t1=lim(a);X[0x2ecb3]=t1;}
if(fz!=0)goto L2be0e;
{a=((i64)y0<<32);x0=4194304;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}

{int t1=lim(a);X[0x2ecb3]=t1;}
goto L2be0e;
L2be0e:;SPILL;return;
L2c00e:;{x0=393216;}
{int t1=x0;X[0x2cb2f]=t1;}
{x0=2359296;}
{int t1=x0;X[0x2ec9f]=t1;}
{SPILL;f_28228(S);FILL;}
{y0=65536;}
{int t1=y0;u32 t2=r0;{u32&r=t2;r=modu(r,-sx(1),0x13f);}r0=t2;X[tox(t2)]=t1;}
{y0=8323072;}
{int t1=y0;u32 t2=r0;{u32&r=t2;r=modu(r,-sx(1),0x13f);}r0=t2;X[tox(t2)]=t1;}
goto L28233;
L2c01c:;{x0=458752;}
{int t1=x0;X[0x2cb2f]=t1;}
{x0=3145728;}
{int t1=x0;X[0x2ec9f]=t1;}
{SPILL;f_28228(S);FILL;}
{y0=131072;}
{int t1=y0;u32 t2=r0;{u32&r=t2;r=modu(r,-sx(1),0x13f);}r0=t2;X[tox(t2)]=t1;}
{y0=8323072;}
{int t1=y0;u32 t2=r0;{u32&r=t2;r=modu(r,-sx(1),0x13f);}r0=t2;X[tox(t2)]=t1;}
goto L28233;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r2=r2;S.n0=n0;S.n2=n2;S.m0=m0;S.m1=m1;S.m2=m2;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r2=S.r2;n0=S.n0;n2=S.n2;m0=S.m0;m1=S.m1;m2=S.m2;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2bbfe_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r2=S.r2;u32 n0=S.n0;u32 n2=S.n2;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc2bbba=0;
goto L2bbfe;
L28233:;{y0=-786432;}
{int t1=y0;u32 t2=r0;{u32&r=t2;r=modu(r,-sx(1),0x13f);}r0=t2;X[tox(t2)]=t1;}
{int t1=sx(r0);X[0x2c9b7]=t1;}
{int t1=sx(m1);m0=(t1)&0xffffff;}
{int v=S.pread(0xffffc2);fc=v>>1&1;}
SPILL;return;
L2bb96:;;
{int t1=X[0x2ec9a];r0=(t1)&0xffffff;}

{int t1=sx(r0);a=(i64)(t1)<<32;}
{{u64 q=((i64)191568<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)==fv)goto L2bba8;
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;y1=t2;}
{int t1=sx(r0);a=(i64)(t1)<<32;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;y0=t2;}
{int t1=X[0x2ec90];x0=t1;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;a=(i64)(191556)<<32;}
if((fz<0)!=fv)goto L2bbbf;
;
goto L2bc1a;
L2bba8:;{x0=191556;}
{int t1=x0;X[0x2ec9a]=t1;}
{int t1=X[0x2ec90];a=(i64)(t1)<<32;}
{x0=191568;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x0=16;}
if((fz<0)==fv){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a; fz=z;fe=e;fv=v;fc=c;}

{int t1=lim(a);X[0x2ec90]=t1;}
{r2=(191552)&0xffffff;}
{n2=(16)&0xffffff;}
lc2bbba=48;if(!lc2bbba)goto L2bbbe;
L2bbbc:;{u32 t1=r2;{u32&r=t1;r=(r+n2)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=x0;u32 t2=r2;r2=(r2+1)&0xffffff;X[tox(t2)]=t1;} E2bbba:if(--lc2bbba>0)goto L2bbbc;
L2bbbe:;goto L2bb96;
L2bbbf:;{int t1=sx(r0);X[0x2ec9a]=t1;}
;
{a=((i64)y1<<32);x0=6291456;}
{int t1=X[0x2ecb7];{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;r0=(t1)&0xffffff;}
if((fz<0)!=fv)goto L2bbc7;
if((fz<0)==fv){SPILL;S.call(r0,2);return;}
L2bbc7:;{int t1=X[0x2ec9f];a=(i64)(t1)<<32;}
{{u64 q=((i64)y1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(-7340032)<<32;}
{x1=-8388608;}
{int t1=lim(a);y1=t1;}
{a=((i64)y0<<32);x0=4194304;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)==fv){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
if((fz<0)!=fv){b=((i64)x1<<32);}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a;}
{{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;x0=786432;}

{int t1=lim(a);a=((i64)y1<<32);y0=t1;}
{fz=fe=a;fv=0;x1=191672;}
L2bbd7:;{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)==fv){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
if((fz<0)==fv)goto L2bbd7;
{{i64 s=a;int n=16;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}

{int t1=lim(a);r0=(t1)&0xffffff;}

{x0=32;}
{int t1=X[atx(r0)];a=((i64)y0*x0<<9);fv=0;fz=fe=a;x0=t1;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{SPILL;f_12f_1(S);FILL;}
{int t1=lim(a);y0=t1;}
{a=(i64)(191750)<<32;}
{fv=__builtin_add_overflow(a,((i64)y0*8<<9),&a);fz=fe=a;}
{int t1=y1;X[0x4]=t1;}
{n0=(8)&0xffffff;}
{int t1=lim(a);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r0=(t1)&0xffffff;}
{int t1=lim(b);{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;X[0xd]=t1;}
{int t1=X[0x2efb0];y1=t1;}
{int t1=sx(a>>8);y0=t1;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;b=((i64)y1*y0<<9);fv=0;fz=fe=b;x0=t2;}
{a=((i64)x0<<32);}
{int t1=lim(b);fv=__builtin_sub_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;x1=t1;}
{fv=__builtin_sub_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+n0)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;x0=t2;}
{fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;x0=t2;}
{fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;x0=t2;}
{int t1=X[0x4];fv=__builtin_add_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;y1=t1;}
{int t1=X[0xd];b=(i64)(t1)<<32;}
{int t1=lim(a);y0=t1;}
{S.ret=0x2bbfd;SPILL;f_2be0f_2(S);if(S.skip){S.skip=0;return;}FILL;}
goto L2bb96;
L2bbfe:;{a=((i64)y1<<32);x0=7602176;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=191635;}
if((fz<0)!=fv)goto L2bb96;
{{i64 s=a;int n=17;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{b=0;fz=fe=0;fv=0;}
{int t1=sx(a>>8);set1(b,t1);}
{int t1=lim(a);{u32 s=(b>>32)&0xffffff;int n=1;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;r0=(t1)&0xffffff;}
{fv=__builtin_add_overflow(b,((i64)y0*4194304<<9),&b);fz=fe=b;}


{int t1=lim(b);X[tox(r0)]=t1;}
goto L2bb96;
L2bc1a:;{int t1=X[0x2eca0];a=(i64)(t1)<<32;}
{int t1=X[0x2ec94];fz=fe=a;fv=0;y0=t1;}
if((fz==0||(fz<0)!=fv))goto L2bc66;
{x0=65536;}
{int t1=X[0x2eca3];a=(i64)(t1)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}

{int t1=lim(a);X[0x2eca3]=t1;}
{b=((i64)y0<<32);x0=4194304;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=327680;}
{fv=b==INT64_MIN;b=mag(b);fz=fe=b;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=X[0x2eca1];x0=t1;}
{int t1=X[0x2eca2];{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;x1=t1;}
{int t1=lim(b);y1=t1;}
if((fz==0||(fz<0)!=fv))goto L2bc3e;
L2bc32:;{int t1=y1;X[0x2eca1]=t1;}
{int t1=x1;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;a=(i64)(t1)<<32;}
{x0=4653056;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;x0=8192;}
if((fz!=0&&(fz<0)==fv)){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
{b=((i64)y1<<32);}
{int t1=lim(a);x1=t1;}
{int t1=x1;X[0x2eca2]=t1;}
if((fz!=0&&(fz<0)==fv))goto L2bc32;
L2bc3e:;{int t1=y0;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;a=(i64)(t1)<<32;}
{x0=4194304;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;fv=b==INT64_MIN;b=(i64)(0-(u64)b);fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
{int t1=X[0x2eca4];{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;a=(i64)(t1)<<32;}
{{u64 q=a;fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=65536;}
{{u64 q=mag(((i64)x0<<32)),p=mag(b);fc=q>p;fz=fe=(i64)(p-q);}fv=0;}
if((fz==0||(fz<0)!=fv)){i64 z=fz,e=fe;int v=fv,c=fc;{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
{{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}

{int t1=lim(a);X[0x2eca4]=t1;}
{{i64 s=a;int n=14;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{a=rnd(a,0);fv=0;fz=fe=a;}
{{i64 s=a;int n=14;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}

{int t1=lim(a);a=(i64)(t1)<<32;}
{int t1=X[0x2eca3];b=(i64)(t1)<<32;}
{fz=fe=b;fv=0;}
if(fz!=0)goto L2bc82;
{int t1=X[0x2eca5];x1=t1;}
{int t1=lim(a);{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;X[0x2eca5]=t1;}
if(fz==0)goto L2bc82;
{x0=524288;}
{int t1=x0;X[0x2eca3]=t1;}
{int t1=lim(a);y0=t1;}
{{u32 s=(a>>32)&0xffffff;int n=7;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;}
{b=(i64)(-2097152)<<32;}
{int t1=sx(a>>32);y1=t1;}
{int v=y1;fc=v>>23&1;y1=sx(v&~0x800000);}
{S.ret=0x2bc65;SPILL;f_2be0f_2(S);if(S.skip){S.skip=0;return;}FILL;}
goto L2bc82;
L2bc66:;{b=((i64)y0<<32);x0=4194304;}
{int v=y0;fc=v>>0&1;y0=sx(v|0x1);}
if(fc)goto L2bc82;
{int t1=X[0x2eca0];a=(i64)(t1)<<32;}
{int t1=y0;{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;X[0x2ec94]=t1;}
{x0=65536;}
if(fz==0){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a; fz=z;fe=e;fv=v;fc=c;}

{int t1=lim(a);X[0x2eca0]=t1;}
{int t1=X[0x2ec81];a=(i64)(t1)<<32;}
{{i64 s=b;int n=4;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{int t1=X[0x2eca3];b=(i64)(t1)<<32;}
{int t1=y0;X[0x2eca3]=t1;}
{{u64 q=((i64)y0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{u64 q=b;fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}

{int t1=lim(a);X[0x2ec81]=t1;}
goto L2bc82;
L2bc82:;{int t1=X[0x2eca6];a=(i64)(t1)<<32;}
{int t1=X[0x2ec95];fz=fe=a;fv=0;y0=t1;}
if((fz==0||(fz<0)!=fv))goto L2bcde;
{int t1=y0;b=0;fz=fe=0;fv=0;a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;x0=65536;}
if(fz==0)goto L2bccd;
{int t1=lim(b);X[0x2ecac]=t1;}
L2bc8c:;{int t1=X[0x2eca9];a=(i64)(t1)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}

{int t1=lim(a);X[0x2eca9]=t1;}
{int t1=X[0x2eca6];b=((i64)y0<<32);x0=t1;}
{int t1=X[0x2eca7];{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=t1;}
{int t1=X[0x2eca8];{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;x1=t1;}
{int t1=lim(b);y1=t1;}
if((fz==0||(fz<0)!=fv))goto L2bca7;
L2bc9b:;{int t1=y1;X[0x2eca7]=t1;}
{int t1=x1;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;a=(i64)(t1)<<32;}
{{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;x0=4259840;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;x0=16384;}
if((fz!=0&&(fz<0)==fv)){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
{b=((i64)y1<<32);}
{int t1=lim(a);x1=t1;}
{int t1=x1;X[0x2eca8]=t1;}
if((fz!=0&&(fz<0)==fv))goto L2bc9b;
L2bca7:;{int t1=X[0x2ecaa];fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;a=(i64)(t1)<<32;}
{{u64 q=a;fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=131072;}
{{u64 q=mag(((i64)x0<<32)),p=mag(b);fc=q>p;fz=fe=(i64)(p-q);}fv=0;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}

{int t1=lim(a);X[0x2ecaa]=t1;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{{i64 s=a;int n=16;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{a=rnd(a,0);fv=0;fz=fe=a;}
{{i64 s=a;int n=16;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{x0=-65536;}
{int t1=lim(a);a=(i64)(t1)<<32;}
{set1(a,(int)(a>>32)&(x0));fz=sx(a>>32);fv=0;}
{int t1=X[0x2eca9];b=(i64)(t1)<<32;}
{fz=fe=b;fv=0;}
if(fz!=0)goto L2bd04;
{int t1=X[0x2ecab];x1=t1;}
{int t1=lim(a);{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;X[0x2ecab]=t1;}
if(fz==0)goto L2bd04;
{x0=524288;}
{int t1=x0;X[0x2eca9]=t1;}
{int t1=X[0x2efba];b=(i64)(t1)<<32;}
{int t1=lim(a);fz=fe=b;fv=0;y0=t1;}
if(fz==0)goto L2bd04;
{int t1=lim(b);y1=t1;}
{b=(i64)(-5242880)<<32;}
{S.ret=0x2bccc;SPILL;f_2be0f_2(S);if(S.skip){S.skip=0;return;}FILL;}
goto L2bd04;
L2bccd:;{int t1=X[0x2ecac];a=(i64)(t1)<<32;}
{x0=65536;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=-8388608;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x0=65536;}
{int t1=lim(a);X[0x2ecac]=t1;}
if(fz!=0)goto L2bc8c;
{x0=-524288;}
{int t1=x0;X[0x2eca6]=t1;}
{x0=0;}
{int t1=x0;X[0x2ec82]=t1;}
{int t1=x0;X[0x2ecac]=t1;}
goto L2bd04;
L2bcde:;{b=((i64)y0<<32);x0=196608;}
{int v=y0;fc=v>>0&1;y0=sx(v|0x1);}
if(fc)goto L2bd04;
{int t1=X[0x2eca6];a=(i64)(t1)<<32;}
{int t1=y0;{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;X[0x2ec95]=t1;}
{x0=65536;}
if(fz==0){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a; fz=z;fe=e;fv=v;fc=c;}

{int t1=lim(a);X[0x2eca6]=t1;}
{int t1=X[0x2ec82];a=(i64)(t1)<<32;}
{{i64 s=b;int n=4;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{int t1=X[0x2eca9];b=(i64)(t1)<<32;}
{int t1=y0;X[0x2eca9]=t1;}
{{u64 q=((i64)y0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{u64 q=b;fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}

{int t1=lim(a);X[0x2ec82]=t1;}
{int t1=X[0x2eca6];a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;}
if((fz==0||(fz<0)!=fv))goto L2bd04;
{x0=458752;}
{int t1=x0;X[0x2eca6]=t1;}
{x0=524288;}
{int t1=x0;X[0x2eca9]=t1;}
goto L2bd04;
L2bd04:;{int t1=X[0x2ecad];a=(i64)(t1)<<32;}
{int t1=X[0x2ec96];fz=fe=a;fv=0;y0=t1;}
if((fz<0)!=fv)goto L2bd4a;
{x0=65536;}
{int t1=X[0x2ecad];a=(i64)(t1)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}

{int t1=lim(a);X[0x2ecad]=t1;}
{a=((i64)y0<<32);x0=4194304;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}

{int t1=lim(a);a=(i64)(191777)<<32;y0=t1;}
{fv=__builtin_add_overflow(a,((i64)y0*8<<9),&a);fz=fe=a;}
{SPILL;f_12f_1(S);FILL;}
{{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{int t1=X[0x2efc0];b=(i64)(t1)<<32;}
{x0=4194304;}
{int t1=lim(a);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;y1=t1;}
{{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}

{a=b;x0=-8388608;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{int t1=lim(b);y0=t1;}
{int t1=lim(a);x0=t1;}
{a=((i64)x0*y1<<9);fv=0;fz=fe=a;}

{int t1=lim(a);y1=t1;}
{a=(i64)(183447)<<32;}
{fv=__builtin_add_overflow(a,((i64)y0*16<<9),&a);fz=fe=a;}
{SPILL;f_12f_1(S);FILL;}
{int t1=lim(a);x0=t1;}
{a=((i64)x0*y1<<9);fv=0;fz=fe=a;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=-8388608;}
{{i64 s=a;int n=16;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{{i64 s=a;int n=16;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{a=rnd(a,0);fv=0;fz=fe=a;}
{{i64 s=a;int n=16;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{x0=-65536;}
{int t1=lim(a);a=(i64)(t1)<<32;}
{set1(a,(int)(a>>32)&(x0));fz=sx(a>>32);fv=0;}
{int t1=X[0x2ecad];b=(i64)(t1)<<32;}
{fz=fe=b;fv=0;}
if(fz!=0)goto L2bd58;
{int t1=X[0x2ecae];x1=t1;}
{int t1=lim(a);{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;X[0x2ecae]=t1;}
if(fz==0)goto L2bd58;
{x0=524288;}
{int t1=x0;X[0x2ecad]=t1;}
{b=(i64)(-3145728)<<32;}
{y1=-65536;}
{int t1=lim(a);y0=t1;}
{S.ret=0x2bd49;SPILL;f_2be0f_2(S);if(S.skip){S.skip=0;return;}FILL;}
goto L2bd58;
L2bd4a:;{x1=-4194304;}
{int t1=y0;{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;a=(i64)(t1)<<32;}
if(fz==0)goto L2bd58;
{fz=fe=a;fv=0;x0=4194304;}
if((fz<0)!=fv)goto L2bd58;
{int t1=x1;{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;b=(i64)(t1)<<32;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}

{int t1=lim(b);X[0x2ecad]=t1;}
if((fz<0)!=fv)goto L2c00e;
if((fz<0)==fv)goto L2c01c;
L2bd58:;{int t1=X[0x2ecaf];a=(i64)(t1)<<32;}
{int t1=X[0x2ec97];fz=fe=a;fv=0;y0=t1;}
if((fz<0)!=fv)goto L2bda6;
{int t1=X[0x2efbc];a=(i64)(t1)<<32;}
{x0=4194304;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x0=4325376;}
if((fz<0)!=fv)goto L2bd73;
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)==fv)goto L2bd73;
{a=((i64)y0<<32);x0=4194304;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x0=8323072;}
if((fz<0)==fv){a=((i64)x0<<32);}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=X[0x2ecaf];b=(i64)(t1)<<32;}
{fz=fe=b;fv=0;x0=8323072;}
if(fz!=0){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
if(fz!=0){i64 z=fz,e=fe;int v=fv,c=fc;fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
{int t1=X[0x2ecb2];x1=t1;}
{int t1=lim(a);{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;X[0x2ecb2]=t1;}
if(fz==0)goto L2bdb3;
goto L2bd9d;
L2bd73:;{x0=65536;}
{int t1=X[0x2ecb0];a=(i64)(t1)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}

{int t1=lim(a);X[0x2ecb0]=t1;}
{a=(i64)(191768)<<32;}
{fv=__builtin_add_overflow(a,((i64)y0*8<<9),&a);fz=fe=a;}
{SPILL;f_12f_1(S);FILL;}
{{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{int t1=X[0x2ecb1];b=a;a=(i64)(t1)<<32;}
{{u64 q=a;fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=131072;}
{{u64 q=mag(((i64)x0<<32)),p=mag(b);fc=q>p;fz=fe=(i64)(p-q);}fv=0;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}

{int t1=lim(a);X[0x2ecb1]=t1;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{{i64 s=a;int n=16;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{a=rnd(a,0);fv=0;fz=fe=a;}
{{i64 s=a;int n=16;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{x0=-65536;}
{int t1=lim(a);a=(i64)(t1)<<32;}
{set1(a,(int)(a>>32)&(x0));fz=sx(a>>32);fv=0;}
{int t1=X[0x2ecb0];b=(i64)(t1)<<32;}
{fz=fe=b;fv=0;}
if(fz!=0)goto L2bdb3;
{int t1=X[0x2ecb2];x1=t1;}
{int t1=lim(a);{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;X[0x2ecb2]=t1;}
if(fz==0)goto L2bdb3;
{x0=524288;}
{int t1=x0;X[0x2ecb0]=t1;}
L2bd9d:;{int t1=X[0x2efbc];b=(i64)(t1)<<32;}
{int t1=lim(a);fz=fe=b;fv=0;y0=t1;}
if(fz==0)goto L2bdb3;
{int t1=lim(b);y1=t1;}
{b=(i64)(-5242880)<<32;}
{S.ret=0x2bda5;SPILL;f_2be0f_2(S);if(S.skip){S.skip=0;return;}FILL;}
goto L2bdb3;
L2bda6:;{x0=65536;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=-4194304;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
{int t1=lim(a);X[0x2ecaf]=t1;}
if(fz!=0)goto L2bdb3;
{a=((i64)y0<<32);x0=4194304;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}

{int t1=lim(a);X[0x2ecaf]=t1;}
goto L2bdb3;
L2bdb3:;{int t1=X[0x2ecb3];a=(i64)(t1)<<32;}
{int t1=X[0x2ec93];fz=fe=a;fv=0;y0=t1;}
if((fz<0)!=fv)goto L2be01;
{int t1=X[0x2efbe];a=(i64)(t1)<<32;}
{x0=4194304;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x0=4325376;}
if((fz<0)!=fv)goto L2bdce;
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)==fv)goto L2bdce;
{a=((i64)y0<<32);x0=4194304;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x0=8323072;}
if((fz<0)==fv){a=((i64)x0<<32);}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=X[0x2ecb3];b=(i64)(t1)<<32;}
{fz=fe=b;fv=0;x0=8323072;}
if(fz!=0){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
if(fz!=0){i64 z=fz,e=fe;int v=fv,c=fc;fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
{int t1=X[0x2ecb6];x1=t1;}
{int t1=lim(a);{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;X[0x2ecb6]=t1;}
if(fz==0)goto L2be0e;
goto L2bdf8;
L2bdce:;{x0=65536;}
{int t1=X[0x2ecb4];a=(i64)(t1)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}

{int t1=lim(a);X[0x2ecb4]=t1;}
{a=(i64)(191768)<<32;}
{fv=__builtin_add_overflow(a,((i64)y0*8<<9),&a);fz=fe=a;}
{SPILL;f_12f_1(S);FILL;}
{{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{int t1=X[0x2ecb5];b=a;a=(i64)(t1)<<32;}
{{u64 q=a;fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=131072;}
{{u64 q=mag(((i64)x0<<32)),p=mag(b);fc=q>p;fz=fe=(i64)(p-q);}fv=0;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}

{int t1=lim(a);X[0x2ecb5]=t1;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{{i64 s=a;int n=16;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{a=rnd(a,0);fv=0;fz=fe=a;}
{{i64 s=a;int n=16;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{x0=-65536;}
{int t1=lim(a);a=(i64)(t1)<<32;}
{set1(a,(int)(a>>32)&(x0));fz=sx(a>>32);fv=0;}
{int t1=X[0x2ecb4];b=(i64)(t1)<<32;}
{fz=fe=b;fv=0;}
if(fz!=0)goto L2be0e;
{int t1=X[0x2ecb6];x1=t1;}
{int t1=lim(a);{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;X[0x2ecb6]=t1;}
if(fz==0)goto L2be0e;
{x0=524288;}
{int t1=x0;X[0x2ecb4]=t1;}
L2bdf8:;{int t1=X[0x2efbe];b=(i64)(t1)<<32;}
{int t1=lim(a);fz=fe=b;fv=0;y0=t1;}
if(fz==0)goto L2be0e;
{int t1=lim(b);y1=t1;}
{b=(i64)(-5242880)<<32;}
{S.ret=0x2be00;SPILL;f_2be0f_2(S);if(S.skip){S.skip=0;return;}FILL;}
goto L2be0e;
L2be01:;{x0=65536;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=-4194304;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
{int t1=lim(a);X[0x2ecb3]=t1;}
if(fz!=0)goto L2be0e;
{a=((i64)y0<<32);x0=4194304;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}

{int t1=lim(a);X[0x2ecb3]=t1;}
goto L2be0e;
L2be0e:;SPILL;return;
L2c00e:;{x0=393216;}
{int t1=x0;X[0x2cb2f]=t1;}
{x0=2359296;}
{int t1=x0;X[0x2ec9f]=t1;}
{SPILL;f_28228(S);FILL;}
{y0=65536;}
{int t1=y0;u32 t2=r0;{u32&r=t2;r=modu(r,-sx(1),0x13f);}r0=t2;X[tox(t2)]=t1;}
{y0=8323072;}
{int t1=y0;u32 t2=r0;{u32&r=t2;r=modu(r,-sx(1),0x13f);}r0=t2;X[tox(t2)]=t1;}
goto L28233;
L2c01c:;{x0=458752;}
{int t1=x0;X[0x2cb2f]=t1;}
{x0=3145728;}
{int t1=x0;X[0x2ec9f]=t1;}
{SPILL;f_28228(S);FILL;}
{y0=131072;}
{int t1=y0;u32 t2=r0;{u32&r=t2;r=modu(r,-sx(1),0x13f);}r0=t2;X[tox(t2)]=t1;}
{y0=8323072;}
{int t1=y0;u32 t2=r0;{u32&r=t2;r=modu(r,-sx(1),0x13f);}r0=t2;X[tox(t2)]=t1;}
goto L28233;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r2=r2;S.n0=n0;S.n2=n2;S.m0=m0;S.m1=m1;S.m2=m2;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r2=S.r2;n0=S.n0;n2=S.n2;m0=S.m0;m1=S.m1;m2=S.m2;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2bc0c_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r2=S.r2;u32 n0=S.n0;u32 n2=S.n2;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc2bbba=0;
goto L2bc0c;
L28233:;{y0=-786432;}
{int t1=y0;u32 t2=r0;{u32&r=t2;r=modu(r,-sx(1),0x13f);}r0=t2;X[tox(t2)]=t1;}
{int t1=sx(r0);X[0x2c9b7]=t1;}
{int t1=sx(m1);m0=(t1)&0xffffff;}
{int v=S.pread(0xffffc2);fc=v>>1&1;}
SPILL;return;
L2bb96:;;
{int t1=X[0x2ec9a];r0=(t1)&0xffffff;}

{int t1=sx(r0);a=(i64)(t1)<<32;}
{{u64 q=((i64)191568<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)==fv)goto L2bba8;
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;y1=t2;}
{int t1=sx(r0);a=(i64)(t1)<<32;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;y0=t2;}
{int t1=X[0x2ec90];x0=t1;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;a=(i64)(191556)<<32;}
if((fz<0)!=fv)goto L2bbbf;
;
goto L2bc1a;
L2bba8:;{x0=191556;}
{int t1=x0;X[0x2ec9a]=t1;}
{int t1=X[0x2ec90];a=(i64)(t1)<<32;}
{x0=191568;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x0=16;}
if((fz<0)==fv){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a; fz=z;fe=e;fv=v;fc=c;}

{int t1=lim(a);X[0x2ec90]=t1;}
{r2=(191552)&0xffffff;}
{n2=(16)&0xffffff;}
lc2bbba=48;if(!lc2bbba)goto L2bbbe;
L2bbbc:;{u32 t1=r2;{u32&r=t1;r=(r+n2)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=x0;u32 t2=r2;r2=(r2+1)&0xffffff;X[tox(t2)]=t1;} E2bbba:if(--lc2bbba>0)goto L2bbbc;
L2bbbe:;goto L2bb96;
L2bbbf:;{int t1=sx(r0);X[0x2ec9a]=t1;}
;
{a=((i64)y1<<32);x0=6291456;}
{int t1=X[0x2ecb7];{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;r0=(t1)&0xffffff;}
if((fz<0)!=fv)goto L2bbc7;
if((fz<0)==fv){SPILL;S.call(r0,2);return;}
L2bbc7:;{int t1=X[0x2ec9f];a=(i64)(t1)<<32;}
{{u64 q=((i64)y1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(-7340032)<<32;}
{x1=-8388608;}
{int t1=lim(a);y1=t1;}
{a=((i64)y0<<32);x0=4194304;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)==fv){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
if((fz<0)!=fv){b=((i64)x1<<32);}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a;}
{{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;x0=786432;}

{int t1=lim(a);a=((i64)y1<<32);y0=t1;}
{fz=fe=a;fv=0;x1=191672;}
L2bbd7:;{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)==fv){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
if((fz<0)==fv)goto L2bbd7;
{{i64 s=a;int n=16;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}

{int t1=lim(a);r0=(t1)&0xffffff;}

{x0=32;}
{int t1=X[atx(r0)];a=((i64)y0*x0<<9);fv=0;fz=fe=a;x0=t1;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{SPILL;f_12f_1(S);FILL;}
{int t1=lim(a);y0=t1;}
{a=(i64)(191750)<<32;}
{fv=__builtin_add_overflow(a,((i64)y0*8<<9),&a);fz=fe=a;}
{int t1=y1;X[0x4]=t1;}
{n0=(8)&0xffffff;}
{int t1=lim(a);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r0=(t1)&0xffffff;}
{int t1=lim(b);{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;X[0xd]=t1;}
{int t1=X[0x2efb0];y1=t1;}
{int t1=sx(a>>8);y0=t1;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;b=((i64)y1*y0<<9);fv=0;fz=fe=b;x0=t2;}
{a=((i64)x0<<32);}
{int t1=lim(b);fv=__builtin_sub_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;x1=t1;}
{fv=__builtin_sub_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+n0)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;x0=t2;}
{fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;x0=t2;}
{fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;x0=t2;}
{int t1=X[0x4];fv=__builtin_add_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;y1=t1;}
{int t1=X[0xd];b=(i64)(t1)<<32;}
{int t1=lim(a);y0=t1;}
{S.ret=0x2bbfd;SPILL;f_2be0f_2(S);if(S.skip){S.skip=0;return;}FILL;}
goto L2bb96;
L2bbfe:;{a=((i64)y1<<32);x0=7602176;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=191635;}
if((fz<0)!=fv)goto L2bb96;
{{i64 s=a;int n=17;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{b=0;fz=fe=0;fv=0;}
{int t1=sx(a>>8);set1(b,t1);}
{int t1=lim(a);{u32 s=(b>>32)&0xffffff;int n=1;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;r0=(t1)&0xffffff;}
{fv=__builtin_add_overflow(b,((i64)y0*4194304<<9),&b);fz=fe=b;}


{int t1=lim(b);X[tox(r0)]=t1;}
goto L2bb96;
L2bc0c:;{a=((i64)y1<<32);x0=7471104;}
{int t1=y0;{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;a=(i64)(t1)<<32;}
if(fz!=0)goto L2bbfe;
{fz=fe=a;fv=0;x0=-65536;}
if(fz!=0){a=((i64)x0<<32);}
{x0=179198;}
{int t1=x0;X[0x2ecb7]=t1;}
{int t1=lim(a);X[0x2ecad]=t1;}
if(fz==0){SPILL;f_2c01c_2(S);FILL;}
goto L2bb96;
L2bc1a:;{int t1=X[0x2eca0];a=(i64)(t1)<<32;}
{int t1=X[0x2ec94];fz=fe=a;fv=0;y0=t1;}
if((fz==0||(fz<0)!=fv))goto L2bc66;
{x0=65536;}
{int t1=X[0x2eca3];a=(i64)(t1)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}

{int t1=lim(a);X[0x2eca3]=t1;}
{b=((i64)y0<<32);x0=4194304;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=327680;}
{fv=b==INT64_MIN;b=mag(b);fz=fe=b;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=X[0x2eca1];x0=t1;}
{int t1=X[0x2eca2];{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;x1=t1;}
{int t1=lim(b);y1=t1;}
if((fz==0||(fz<0)!=fv))goto L2bc3e;
L2bc32:;{int t1=y1;X[0x2eca1]=t1;}
{int t1=x1;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;a=(i64)(t1)<<32;}
{x0=4653056;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;x0=8192;}
if((fz!=0&&(fz<0)==fv)){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
{b=((i64)y1<<32);}
{int t1=lim(a);x1=t1;}
{int t1=x1;X[0x2eca2]=t1;}
if((fz!=0&&(fz<0)==fv))goto L2bc32;
L2bc3e:;{int t1=y0;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;a=(i64)(t1)<<32;}
{x0=4194304;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;fv=b==INT64_MIN;b=(i64)(0-(u64)b);fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
{int t1=X[0x2eca4];{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;a=(i64)(t1)<<32;}
{{u64 q=a;fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=65536;}
{{u64 q=mag(((i64)x0<<32)),p=mag(b);fc=q>p;fz=fe=(i64)(p-q);}fv=0;}
if((fz==0||(fz<0)!=fv)){i64 z=fz,e=fe;int v=fv,c=fc;{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
{{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}

{int t1=lim(a);X[0x2eca4]=t1;}
{{i64 s=a;int n=14;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{a=rnd(a,0);fv=0;fz=fe=a;}
{{i64 s=a;int n=14;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}

{int t1=lim(a);a=(i64)(t1)<<32;}
{int t1=X[0x2eca3];b=(i64)(t1)<<32;}
{fz=fe=b;fv=0;}
if(fz!=0)goto L2bc82;
{int t1=X[0x2eca5];x1=t1;}
{int t1=lim(a);{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;X[0x2eca5]=t1;}
if(fz==0)goto L2bc82;
{x0=524288;}
{int t1=x0;X[0x2eca3]=t1;}
{int t1=lim(a);y0=t1;}
{{u32 s=(a>>32)&0xffffff;int n=7;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;}
{b=(i64)(-2097152)<<32;}
{int t1=sx(a>>32);y1=t1;}
{int v=y1;fc=v>>23&1;y1=sx(v&~0x800000);}
{S.ret=0x2bc65;SPILL;f_2be0f_2(S);if(S.skip){S.skip=0;return;}FILL;}
goto L2bc82;
L2bc66:;{b=((i64)y0<<32);x0=4194304;}
{int v=y0;fc=v>>0&1;y0=sx(v|0x1);}
if(fc)goto L2bc82;
{int t1=X[0x2eca0];a=(i64)(t1)<<32;}
{int t1=y0;{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;X[0x2ec94]=t1;}
{x0=65536;}
if(fz==0){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a; fz=z;fe=e;fv=v;fc=c;}

{int t1=lim(a);X[0x2eca0]=t1;}
{int t1=X[0x2ec81];a=(i64)(t1)<<32;}
{{i64 s=b;int n=4;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{int t1=X[0x2eca3];b=(i64)(t1)<<32;}
{int t1=y0;X[0x2eca3]=t1;}
{{u64 q=((i64)y0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{u64 q=b;fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}

{int t1=lim(a);X[0x2ec81]=t1;}
goto L2bc82;
L2bc82:;{int t1=X[0x2eca6];a=(i64)(t1)<<32;}
{int t1=X[0x2ec95];fz=fe=a;fv=0;y0=t1;}
if((fz==0||(fz<0)!=fv))goto L2bcde;
{int t1=y0;b=0;fz=fe=0;fv=0;a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;x0=65536;}
if(fz==0)goto L2bccd;
{int t1=lim(b);X[0x2ecac]=t1;}
L2bc8c:;{int t1=X[0x2eca9];a=(i64)(t1)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}

{int t1=lim(a);X[0x2eca9]=t1;}
{int t1=X[0x2eca6];b=((i64)y0<<32);x0=t1;}
{int t1=X[0x2eca7];{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=t1;}
{int t1=X[0x2eca8];{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;x1=t1;}
{int t1=lim(b);y1=t1;}
if((fz==0||(fz<0)!=fv))goto L2bca7;
L2bc9b:;{int t1=y1;X[0x2eca7]=t1;}
{int t1=x1;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;a=(i64)(t1)<<32;}
{{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;x0=4259840;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;x0=16384;}
if((fz!=0&&(fz<0)==fv)){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
{b=((i64)y1<<32);}
{int t1=lim(a);x1=t1;}
{int t1=x1;X[0x2eca8]=t1;}
if((fz!=0&&(fz<0)==fv))goto L2bc9b;
L2bca7:;{int t1=X[0x2ecaa];fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;a=(i64)(t1)<<32;}
{{u64 q=a;fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=131072;}
{{u64 q=mag(((i64)x0<<32)),p=mag(b);fc=q>p;fz=fe=(i64)(p-q);}fv=0;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}

{int t1=lim(a);X[0x2ecaa]=t1;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{{i64 s=a;int n=16;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{a=rnd(a,0);fv=0;fz=fe=a;}
{{i64 s=a;int n=16;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{x0=-65536;}
{int t1=lim(a);a=(i64)(t1)<<32;}
{set1(a,(int)(a>>32)&(x0));fz=sx(a>>32);fv=0;}
{int t1=X[0x2eca9];b=(i64)(t1)<<32;}
{fz=fe=b;fv=0;}
if(fz!=0)goto L2bd04;
{int t1=X[0x2ecab];x1=t1;}
{int t1=lim(a);{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;X[0x2ecab]=t1;}
if(fz==0)goto L2bd04;
{x0=524288;}
{int t1=x0;X[0x2eca9]=t1;}
{int t1=X[0x2efba];b=(i64)(t1)<<32;}
{int t1=lim(a);fz=fe=b;fv=0;y0=t1;}
if(fz==0)goto L2bd04;
{int t1=lim(b);y1=t1;}
{b=(i64)(-5242880)<<32;}
{S.ret=0x2bccc;SPILL;f_2be0f_2(S);if(S.skip){S.skip=0;return;}FILL;}
goto L2bd04;
L2bccd:;{int t1=X[0x2ecac];a=(i64)(t1)<<32;}
{x0=65536;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=-8388608;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x0=65536;}
{int t1=lim(a);X[0x2ecac]=t1;}
if(fz!=0)goto L2bc8c;
{x0=-524288;}
{int t1=x0;X[0x2eca6]=t1;}
{x0=0;}
{int t1=x0;X[0x2ec82]=t1;}
{int t1=x0;X[0x2ecac]=t1;}
goto L2bd04;
L2bcde:;{b=((i64)y0<<32);x0=196608;}
{int v=y0;fc=v>>0&1;y0=sx(v|0x1);}
if(fc)goto L2bd04;
{int t1=X[0x2eca6];a=(i64)(t1)<<32;}
{int t1=y0;{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;X[0x2ec95]=t1;}
{x0=65536;}
if(fz==0){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a; fz=z;fe=e;fv=v;fc=c;}

{int t1=lim(a);X[0x2eca6]=t1;}
{int t1=X[0x2ec82];a=(i64)(t1)<<32;}
{{i64 s=b;int n=4;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{int t1=X[0x2eca9];b=(i64)(t1)<<32;}
{int t1=y0;X[0x2eca9]=t1;}
{{u64 q=((i64)y0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{u64 q=b;fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}

{int t1=lim(a);X[0x2ec82]=t1;}
{int t1=X[0x2eca6];a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;}
if((fz==0||(fz<0)!=fv))goto L2bd04;
{x0=458752;}
{int t1=x0;X[0x2eca6]=t1;}
{x0=524288;}
{int t1=x0;X[0x2eca9]=t1;}
goto L2bd04;
L2bd04:;{int t1=X[0x2ecad];a=(i64)(t1)<<32;}
{int t1=X[0x2ec96];fz=fe=a;fv=0;y0=t1;}
if((fz<0)!=fv)goto L2bd4a;
{x0=65536;}
{int t1=X[0x2ecad];a=(i64)(t1)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}

{int t1=lim(a);X[0x2ecad]=t1;}
{a=((i64)y0<<32);x0=4194304;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}

{int t1=lim(a);a=(i64)(191777)<<32;y0=t1;}
{fv=__builtin_add_overflow(a,((i64)y0*8<<9),&a);fz=fe=a;}
{SPILL;f_12f_1(S);FILL;}
{{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{int t1=X[0x2efc0];b=(i64)(t1)<<32;}
{x0=4194304;}
{int t1=lim(a);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;y1=t1;}
{{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}

{a=b;x0=-8388608;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{int t1=lim(b);y0=t1;}
{int t1=lim(a);x0=t1;}
{a=((i64)x0*y1<<9);fv=0;fz=fe=a;}

{int t1=lim(a);y1=t1;}
{a=(i64)(183447)<<32;}
{fv=__builtin_add_overflow(a,((i64)y0*16<<9),&a);fz=fe=a;}
{SPILL;f_12f_1(S);FILL;}
{int t1=lim(a);x0=t1;}
{a=((i64)x0*y1<<9);fv=0;fz=fe=a;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=-8388608;}
{{i64 s=a;int n=16;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{{i64 s=a;int n=16;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{a=rnd(a,0);fv=0;fz=fe=a;}
{{i64 s=a;int n=16;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{x0=-65536;}
{int t1=lim(a);a=(i64)(t1)<<32;}
{set1(a,(int)(a>>32)&(x0));fz=sx(a>>32);fv=0;}
{int t1=X[0x2ecad];b=(i64)(t1)<<32;}
{fz=fe=b;fv=0;}
if(fz!=0)goto L2bd58;
{int t1=X[0x2ecae];x1=t1;}
{int t1=lim(a);{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;X[0x2ecae]=t1;}
if(fz==0)goto L2bd58;
{x0=524288;}
{int t1=x0;X[0x2ecad]=t1;}
{b=(i64)(-3145728)<<32;}
{y1=-65536;}
{int t1=lim(a);y0=t1;}
{S.ret=0x2bd49;SPILL;f_2be0f_2(S);if(S.skip){S.skip=0;return;}FILL;}
goto L2bd58;
L2bd4a:;{x1=-4194304;}
{int t1=y0;{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;a=(i64)(t1)<<32;}
if(fz==0)goto L2bd58;
{fz=fe=a;fv=0;x0=4194304;}
if((fz<0)!=fv)goto L2bd58;
{int t1=x1;{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;b=(i64)(t1)<<32;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}

{int t1=lim(b);X[0x2ecad]=t1;}
if((fz<0)!=fv)goto L2c00e;
if((fz<0)==fv)goto L2c01c;
L2bd58:;{int t1=X[0x2ecaf];a=(i64)(t1)<<32;}
{int t1=X[0x2ec97];fz=fe=a;fv=0;y0=t1;}
if((fz<0)!=fv)goto L2bda6;
{int t1=X[0x2efbc];a=(i64)(t1)<<32;}
{x0=4194304;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x0=4325376;}
if((fz<0)!=fv)goto L2bd73;
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)==fv)goto L2bd73;
{a=((i64)y0<<32);x0=4194304;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x0=8323072;}
if((fz<0)==fv){a=((i64)x0<<32);}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=X[0x2ecaf];b=(i64)(t1)<<32;}
{fz=fe=b;fv=0;x0=8323072;}
if(fz!=0){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
if(fz!=0){i64 z=fz,e=fe;int v=fv,c=fc;fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
{int t1=X[0x2ecb2];x1=t1;}
{int t1=lim(a);{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;X[0x2ecb2]=t1;}
if(fz==0)goto L2bdb3;
goto L2bd9d;
L2bd73:;{x0=65536;}
{int t1=X[0x2ecb0];a=(i64)(t1)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}

{int t1=lim(a);X[0x2ecb0]=t1;}
{a=(i64)(191768)<<32;}
{fv=__builtin_add_overflow(a,((i64)y0*8<<9),&a);fz=fe=a;}
{SPILL;f_12f_1(S);FILL;}
{{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{int t1=X[0x2ecb1];b=a;a=(i64)(t1)<<32;}
{{u64 q=a;fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=131072;}
{{u64 q=mag(((i64)x0<<32)),p=mag(b);fc=q>p;fz=fe=(i64)(p-q);}fv=0;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}

{int t1=lim(a);X[0x2ecb1]=t1;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{{i64 s=a;int n=16;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{a=rnd(a,0);fv=0;fz=fe=a;}
{{i64 s=a;int n=16;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{x0=-65536;}
{int t1=lim(a);a=(i64)(t1)<<32;}
{set1(a,(int)(a>>32)&(x0));fz=sx(a>>32);fv=0;}
{int t1=X[0x2ecb0];b=(i64)(t1)<<32;}
{fz=fe=b;fv=0;}
if(fz!=0)goto L2bdb3;
{int t1=X[0x2ecb2];x1=t1;}
{int t1=lim(a);{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;X[0x2ecb2]=t1;}
if(fz==0)goto L2bdb3;
{x0=524288;}
{int t1=x0;X[0x2ecb0]=t1;}
L2bd9d:;{int t1=X[0x2efbc];b=(i64)(t1)<<32;}
{int t1=lim(a);fz=fe=b;fv=0;y0=t1;}
if(fz==0)goto L2bdb3;
{int t1=lim(b);y1=t1;}
{b=(i64)(-5242880)<<32;}
{S.ret=0x2bda5;SPILL;f_2be0f_2(S);if(S.skip){S.skip=0;return;}FILL;}
goto L2bdb3;
L2bda6:;{x0=65536;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=-4194304;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
{int t1=lim(a);X[0x2ecaf]=t1;}
if(fz!=0)goto L2bdb3;
{a=((i64)y0<<32);x0=4194304;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}

{int t1=lim(a);X[0x2ecaf]=t1;}
goto L2bdb3;
L2bdb3:;{int t1=X[0x2ecb3];a=(i64)(t1)<<32;}
{int t1=X[0x2ec93];fz=fe=a;fv=0;y0=t1;}
if((fz<0)!=fv)goto L2be01;
{int t1=X[0x2efbe];a=(i64)(t1)<<32;}
{x0=4194304;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x0=4325376;}
if((fz<0)!=fv)goto L2bdce;
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)==fv)goto L2bdce;
{a=((i64)y0<<32);x0=4194304;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x0=8323072;}
if((fz<0)==fv){a=((i64)x0<<32);}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=X[0x2ecb3];b=(i64)(t1)<<32;}
{fz=fe=b;fv=0;x0=8323072;}
if(fz!=0){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
if(fz!=0){i64 z=fz,e=fe;int v=fv,c=fc;fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
{int t1=X[0x2ecb6];x1=t1;}
{int t1=lim(a);{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;X[0x2ecb6]=t1;}
if(fz==0)goto L2be0e;
goto L2bdf8;
L2bdce:;{x0=65536;}
{int t1=X[0x2ecb4];a=(i64)(t1)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}

{int t1=lim(a);X[0x2ecb4]=t1;}
{a=(i64)(191768)<<32;}
{fv=__builtin_add_overflow(a,((i64)y0*8<<9),&a);fz=fe=a;}
{SPILL;f_12f_1(S);FILL;}
{{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{int t1=X[0x2ecb5];b=a;a=(i64)(t1)<<32;}
{{u64 q=a;fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=131072;}
{{u64 q=mag(((i64)x0<<32)),p=mag(b);fc=q>p;fz=fe=(i64)(p-q);}fv=0;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}

{int t1=lim(a);X[0x2ecb5]=t1;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{{i64 s=a;int n=16;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{a=rnd(a,0);fv=0;fz=fe=a;}
{{i64 s=a;int n=16;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{x0=-65536;}
{int t1=lim(a);a=(i64)(t1)<<32;}
{set1(a,(int)(a>>32)&(x0));fz=sx(a>>32);fv=0;}
{int t1=X[0x2ecb4];b=(i64)(t1)<<32;}
{fz=fe=b;fv=0;}
if(fz!=0)goto L2be0e;
{int t1=X[0x2ecb6];x1=t1;}
{int t1=lim(a);{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;X[0x2ecb6]=t1;}
if(fz==0)goto L2be0e;
{x0=524288;}
{int t1=x0;X[0x2ecb4]=t1;}
L2bdf8:;{int t1=X[0x2efbe];b=(i64)(t1)<<32;}
{int t1=lim(a);fz=fe=b;fv=0;y0=t1;}
if(fz==0)goto L2be0e;
{int t1=lim(b);y1=t1;}
{b=(i64)(-5242880)<<32;}
{S.ret=0x2be00;SPILL;f_2be0f_2(S);if(S.skip){S.skip=0;return;}FILL;}
goto L2be0e;
L2be01:;{x0=65536;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=-4194304;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
{int t1=lim(a);X[0x2ecb3]=t1;}
if(fz!=0)goto L2be0e;
{a=((i64)y0<<32);x0=4194304;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}

{int t1=lim(a);X[0x2ecb3]=t1;}
goto L2be0e;
L2be0e:;SPILL;return;
L2c00e:;{x0=393216;}
{int t1=x0;X[0x2cb2f]=t1;}
{x0=2359296;}
{int t1=x0;X[0x2ec9f]=t1;}
{SPILL;f_28228(S);FILL;}
{y0=65536;}
{int t1=y0;u32 t2=r0;{u32&r=t2;r=modu(r,-sx(1),0x13f);}r0=t2;X[tox(t2)]=t1;}
{y0=8323072;}
{int t1=y0;u32 t2=r0;{u32&r=t2;r=modu(r,-sx(1),0x13f);}r0=t2;X[tox(t2)]=t1;}
goto L28233;
L2c01c:;{x0=458752;}
{int t1=x0;X[0x2cb2f]=t1;}
{x0=3145728;}
{int t1=x0;X[0x2ec9f]=t1;}
{SPILL;f_28228(S);FILL;}
{y0=131072;}
{int t1=y0;u32 t2=r0;{u32&r=t2;r=modu(r,-sx(1),0x13f);}r0=t2;X[tox(t2)]=t1;}
{y0=8323072;}
{int t1=y0;u32 t2=r0;{u32&r=t2;r=modu(r,-sx(1),0x13f);}r0=t2;X[tox(t2)]=t1;}
goto L28233;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2be0f_1(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L2be0f;
L128:;SPILL;return;
L28023:;{int t1=y1;X[0x2c982]=t1;}
{int t1=y0;{u32 s=(b>>32)&0xffffff;int n=1;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;X[0x2c983]=t1;}
{int t1=sx(b>>32);x1=t1;}
{set1(b,(int)(b>>32)&(491520));fz=sx(b>>32);fv=0;}
{{u32 s=(b>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;x0=0;}

{int t1=sx(b>>32);X[0x2c98b]=t1;}
{a=(i64)(182665)<<32;}
{fv=__builtin_add_overflow(a,((i64)x1*16<<9),&a);fz=fe=a;}
{x0=182720;}
{int t1=lim(a);b=0;fz=fe=0;fv=0;r2=(t1)&0xffffff;}
{int t1=x0;X[0x2c98c]=t1;}
{int t1=lim(b);X[0x2c98d]=t1;}
{int t1=X[aty(r2)];r2=(t1)&0xffffff;}
{int t1=X[0x2c9be];b=(i64)(t1)<<32;}
{int t1=sx(r2);fz=fe=b;fv=0;X[0x2c98a]=t1;}
if(fz!=0)goto L2805f;
L2803e:;{int t1=X[0x2c98c];r0=(t1)&0xffffff;}

{int t1=sx(r0);a=(i64)(t1)<<32;}
{{u64 q=((i64)182736<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0)goto L128;
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;r1=(t2)&0xffffff;}
{int t1=sx(r0);X[0x2c98c]=t1;}
{int t1=X[0x2c98b];a=(i64)(t1)<<32;}
{u32 t1=r1;{u32&r=t1;r=(r-0x3f)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0)goto L2803e;
{int t1=X[0x2c982];y1=t1;}
{int t1=X[0x2c983];y0=t1;}
{int t1=X[0x2c98a];a=((i64)y0<<32);r2=(t1)&0xffffff;}
{SPILL;f_119(S);FILL;}
{S.ret=0x28056;SPILL;S.call(r2,1);if(S.skip){S.skip=0;return;}FILL;}
{int t1=X[0x2c98d];b=(i64)(t1)<<32;}
{fz=fe=b;fv=0;}
if(fz!=0)goto L2803e;
{u32 t1=r4;{u32&r=t1;r=(r-0x3f)&0xffffff;}int t2=X[aty(t1)];b=(i64)(t2)<<32;}
{fz=fe=b;fv=0;}
if(fz==0)goto L2803e;
SPILL;return;
L2805f:;{int t1=X[0x2c9bd];x0=t1;}
{int t1=X[0x2c98b];b=(i64)(t1)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if(fz!=0)goto L128;
{a=((i64)y0<<32);r1=(2111)&0xffffff;}
{SPILL;f_119(S);FILL;}
SPILL;S.call(r2,1);return;
L2be0f:;{int t1=X[0x2c9bf];r1=(t1)&0xffffff;}
{int t1=X[0x2c9be];a=(i64)(t1)<<32;}
{int t1=X[0x2c9bd];fz=fe=a;fv=0;a=(i64)(t1)<<32;}
{u32 t1=r1;{u32&r=t1;r=(r-0x3f)&0xffffff;}int t2=X[atx(t1)];x1=t2;}
if(fz==0){a=((i64)x1<<32);}

{int t1=lim(a);x1=t1;}
if(fz!=0)goto L2be1e;
{int t1=X[0x2ec2d];a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;}
if(fz!=0)goto L2be4f;
L2be1e:;{x0=-7340032;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz==0||(fz<0)!=fv)){SPILL;f_2be2a_1(S);FILL;}
{{u64 q=((i64)x1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{SPILL;f_280ef_1(S);FILL;}
{int t1=X[0x2ec2c];a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;}
if(fz!=0)goto L28023;
SPILL;return;
L2be4f:;{int t1=lim(b);X[0x2c98e]=t1;}
{int t1=y1;X[0x2c982]=t1;}
{int t1=y0;{u32 s=(b>>32)&0xffffff;int n=1;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;X[0x2c983]=t1;}
{int t1=sx(b>>32);x1=t1;}
{a=(i64)(182665)<<32;}
{fv=__builtin_add_overflow(a,((i64)x1*16<<9),&a);fz=fe=a;}
{x0=182720;}
{int t1=lim(a);r2=(t1)&0xffffff;}
{int t1=x0;X[0x2c98c]=t1;}

{int t1=X[aty(r2)];r2=(t1)&0xffffff;}

{int t1=sx(r2);X[0x2c98a]=t1;}
L2be63:;{int t1=X[0x2c98c];r0=(t1)&0xffffff;}

{int t1=sx(r0);a=(i64)(t1)<<32;}
{{u64 q=((i64)182736<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0)goto L128;
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;r1=(t2)&0xffffff;}
{int t1=sx(r0);X[0x2c98c]=t1;}
{SPILL;f_119(S);FILL;}
{u32 t1=r1;{u32&r=t1;r=(r+0x6e)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{int t1=X[0x2c982];fz=fe=a;fv=0;y1=t1;}
if(fz==0)goto L2be7d;
{int t1=X[0x2c98e];b=(i64)(t1)<<32;}
{x0=-7340032;}
{int t1=X[0x2c983];{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;y0=t1;}
if((fz==0||(fz<0)!=fv))goto L2be8c;
L2be79:;{u32 t1=r1;{u32&r=t1;r=(r-0x3f)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{SPILL;f_280ef_1(S);FILL;}
L2be7d:;{int t1=X[0x2ec2c];a=(i64)(t1)<<32;}
{int t1=X[0x2c98a];fz=fe=a;fv=0;r2=(t1)&0xffffff;}
if(fz==0)goto L2be63;
{u32 t1=r4;{u32&r=t1;r=(r+0x6e)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{int t1=X[0x2c983];fz=fe=a;fv=0;y0=t1;}
if(fz==0)goto L2be63;
{int t1=X[0x2c982];a=((i64)y0<<32);y1=t1;}
{S.ret=0x2be8a;SPILL;S.call(r2,1);if(S.skip){S.skip=0;return;}FILL;}
goto L2be63;
L2be8c:;{int t1=X[0x2ec2e];a=(i64)(t1)<<32;}
{{u64 q=((i64)y1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}

{int t1=lim(a);y1=t1;}
{u32 t1=r1;{u32&r=t1;r=(r-0x3b)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{u32 t1=r4;{u32&r=t1;r=(r-0x3b)&0xffffff;}int t2=X[aty(t1)];b=(i64)(t2)<<32;}
{{u64 q=a;fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz<0)!=fv)goto L2be9b;
{{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz!=0&&(fz<0)==fv))goto L2be7d;
{{u64 q=((i64)y1<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz<0)!=fv)goto L2be7d;
goto L2bea0;
L2be9b:;{{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz==0||(fz<0)!=fv))goto L2bea0;
{{u64 q=((i64)y1<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz<0)==fv)goto L2bea0;
goto L2be7d;
L2bea0:;{u32 t1=r4;{u32&r=t1;r=(r-0x4)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)y1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=X[0x2c98e];b=(i64)(t1)<<32;}
{int t1=lim(a);y1=t1;}
goto L2be79;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2be0f_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L2be0f;
L128:;SPILL;return;
L28023:;{int t1=y1;X[0x2c982]=t1;}
{int t1=y0;{u32 s=(b>>32)&0xffffff;int n=1;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;X[0x2c983]=t1;}
{int t1=sx(b>>32);x1=t1;}
{set1(b,(int)(b>>32)&(491520));fz=sx(b>>32);fv=0;}
{{u32 s=(b>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;x0=0;}

{int t1=sx(b>>32);X[0x2c98b]=t1;}
{a=(i64)(182665)<<32;}
{fv=__builtin_add_overflow(a,((i64)x1*16<<9),&a);fz=fe=a;}
{x0=182720;}
{int t1=lim(a);b=0;fz=fe=0;fv=0;r2=(t1)&0xffffff;}
{int t1=x0;X[0x2c98c]=t1;}
{int t1=lim(b);X[0x2c98d]=t1;}
{int t1=X[aty(r2)];r2=(t1)&0xffffff;}
{int t1=X[0x2c9be];b=(i64)(t1)<<32;}
{int t1=sx(r2);fz=fe=b;fv=0;X[0x2c98a]=t1;}
if(fz!=0)goto L2805f;
L2803e:;{int t1=X[0x2c98c];r0=(t1)&0xffffff;}

{int t1=sx(r0);a=(i64)(t1)<<32;}
{{u64 q=((i64)182736<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0)goto L128;
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;r1=(t2)&0xffffff;}
{int t1=sx(r0);X[0x2c98c]=t1;}
{int t1=X[0x2c98b];a=(i64)(t1)<<32;}
{u32 t1=r1;{u32&r=t1;r=(r-0x3f)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0)goto L2803e;
{int t1=X[0x2c982];y1=t1;}
{int t1=X[0x2c983];y0=t1;}
{int t1=X[0x2c98a];a=((i64)y0<<32);r2=(t1)&0xffffff;}
{SPILL;f_119(S);FILL;}
{S.ret=0x28056;SPILL;S.call(r2,2);if(S.skip){S.skip=0;return;}FILL;}
{int t1=X[0x2c98d];b=(i64)(t1)<<32;}
{fz=fe=b;fv=0;}
if(fz!=0)goto L2803e;
{u32 t1=r4;{u32&r=t1;r=(r-0x3f)&0xffffff;}int t2=X[aty(t1)];b=(i64)(t2)<<32;}
{fz=fe=b;fv=0;}
if(fz==0)goto L2803e;
SPILL;return;
L2805f:;{int t1=X[0x2c9bd];x0=t1;}
{int t1=X[0x2c98b];b=(i64)(t1)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if(fz!=0)goto L128;
{a=((i64)y0<<32);r1=(2111)&0xffffff;}
{SPILL;f_119(S);FILL;}
SPILL;S.call(r2,2);return;
L2be0f:;{int t1=X[0x2c9bf];r1=(t1)&0xffffff;}
{int t1=X[0x2c9be];a=(i64)(t1)<<32;}
{int t1=X[0x2c9bd];fz=fe=a;fv=0;a=(i64)(t1)<<32;}
{u32 t1=r1;{u32&r=t1;r=(r-0x3f)&0xffffff;}int t2=X[atx(t1)];x1=t2;}
if(fz==0){a=((i64)x1<<32);}

{int t1=lim(a);x1=t1;}
if(fz!=0)goto L2be1e;
{int t1=X[0x2ec2d];a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;}
if(fz!=0)goto L2be4f;
L2be1e:;{x0=-7340032;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz==0||(fz<0)!=fv)){SPILL;f_2be2a_1(S);FILL;}
{{u64 q=((i64)x1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{SPILL;f_280ef_1(S);FILL;}
{int t1=X[0x2ec2c];a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;}
if(fz!=0)goto L28023;
SPILL;return;
L2be4f:;{int t1=lim(b);X[0x2c98e]=t1;}
{int t1=y1;X[0x2c982]=t1;}
{int t1=y0;{u32 s=(b>>32)&0xffffff;int n=1;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;X[0x2c983]=t1;}
{int t1=sx(b>>32);x1=t1;}
{a=(i64)(182665)<<32;}
{fv=__builtin_add_overflow(a,((i64)x1*16<<9),&a);fz=fe=a;}
{x0=182720;}
{int t1=lim(a);r2=(t1)&0xffffff;}
{int t1=x0;X[0x2c98c]=t1;}

{int t1=X[aty(r2)];r2=(t1)&0xffffff;}

{int t1=sx(r2);X[0x2c98a]=t1;}
L2be63:;{int t1=X[0x2c98c];r0=(t1)&0xffffff;}

{int t1=sx(r0);a=(i64)(t1)<<32;}
{{u64 q=((i64)182736<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0)goto L128;
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;r1=(t2)&0xffffff;}
{int t1=sx(r0);X[0x2c98c]=t1;}
{SPILL;f_119(S);FILL;}
{u32 t1=r1;{u32&r=t1;r=(r+0x6e)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{int t1=X[0x2c982];fz=fe=a;fv=0;y1=t1;}
if(fz==0)goto L2be7d;
{int t1=X[0x2c98e];b=(i64)(t1)<<32;}
{x0=-7340032;}
{int t1=X[0x2c983];{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;y0=t1;}
if((fz==0||(fz<0)!=fv))goto L2be8c;
L2be79:;{u32 t1=r1;{u32&r=t1;r=(r-0x3f)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{SPILL;f_280ef_1(S);FILL;}
L2be7d:;{int t1=X[0x2ec2c];a=(i64)(t1)<<32;}
{int t1=X[0x2c98a];fz=fe=a;fv=0;r2=(t1)&0xffffff;}
if(fz==0)goto L2be63;
{u32 t1=r4;{u32&r=t1;r=(r+0x6e)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{int t1=X[0x2c983];fz=fe=a;fv=0;y0=t1;}
if(fz==0)goto L2be63;
{int t1=X[0x2c982];a=((i64)y0<<32);y1=t1;}
{S.ret=0x2be8a;SPILL;S.call(r2,2);if(S.skip){S.skip=0;return;}FILL;}
goto L2be63;
L2be8c:;{int t1=X[0x2ec2e];a=(i64)(t1)<<32;}
{{u64 q=((i64)y1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}

{int t1=lim(a);y1=t1;}
{u32 t1=r1;{u32&r=t1;r=(r-0x3b)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{u32 t1=r4;{u32&r=t1;r=(r-0x3b)&0xffffff;}int t2=X[aty(t1)];b=(i64)(t2)<<32;}
{{u64 q=a;fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz<0)!=fv)goto L2be9b;
{{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz!=0&&(fz<0)==fv))goto L2be7d;
{{u64 q=((i64)y1<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz<0)!=fv)goto L2be7d;
goto L2bea0;
L2be9b:;{{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz==0||(fz<0)!=fv))goto L2bea0;
{{u64 q=((i64)y1<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz<0)==fv)goto L2bea0;
goto L2be7d;
L2bea0:;{u32 t1=r4;{u32&r=t1;r=(r-0x4)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)y1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=X[0x2c98e];b=(i64)(t1)<<32;}
{int t1=lim(a);y1=t1;}
goto L2be79;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.x1=x1;S.y1=y1;S.r2=r2;S.n2=n2;S.m2=m2;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;x1=S.x1;y1=S.y1;r2=S.r2;n2=S.n2;m2=S.m2;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2be2a_1(State& S){
i64 a=S.a;int x0=S.x0;int x1=S.x1;int y1=S.y1;u32 r2=S.r2;u32 n2=S.n2;u32 m2=S.m2;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc2be30=0;int lc2be3c=0;
{r2=(247900)&0xffffff;}
{n2=(3)&0xffffff;}
{int t1=X[0x2ec2e];x0=t1;}
if((fz<0)!=fv)goto L2be3c;
lc2be30=16;if(!lc2be30)goto L2be3b;
L2be32:;{int t1=X[atx(r2)];a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;}
if(fz!=0)goto L2be3a;
lc2be30=1;
{int t1=y1;u32 t2=r2;r2=(r2+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=x1;u32 t2=r2;r2=(r2+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=x0;X[tox(r2)]=t1;}
goto L2be49;
L2be3a:;{r2=(r2+n2)&0xffffff;} E2be30:if(--lc2be30>0)goto L2be32;
L2be3b:;goto L2be49;
L2be3c:;lc2be3c=16;if(!lc2be3c)goto L2be48;
L2be3e:;{int t1=X[atx(r2)];a=(i64)(t1)<<32;}
{{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0)goto L2be47;
lc2be3c=1;
{x0=0;}
{int t1=x0;u32 t2=r2;r2=(r2+1)&0xffffff;X[tox(t2)]=t1;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2+1)&0xffffff;x1=t2;}
{int t1=X[atx(r2)];x0=t1;}
goto L2be49;
L2be47:;{r2=(r2+n2)&0xffffff;} E2be3c:if(--lc2be3c>0)goto L2be3e;
L2be48:;goto L2be49;
L2be49:;{a=((i64)x0<<32);}
{{u64 q=((i64)y1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}

{int t1=lim(a);y1=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.y0=y0;S.y1=y1;S.r1=r1;S.r2=r2;S.r4=r4;S.m1=m1;S.m2=m2;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;y0=S.y0;y1=S.y1;r1=S.r1;r2=S.r2;r4=S.r4;m1=S.m1;m2=S.m2;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2bec8_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int y0=S.y0;int y1=S.y1;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc2beaa=0;int lc2bebb=0;int lc2bf5c=0;
goto L2bec8;
L128:;SPILL;return;
L2bea8:;{r2=(182720)&0xffffff;}
lc2beaa=16;if(!lc2beaa)goto L2beb3;
L2beac:;{u32 t1=r2;int t2=X[atx(t1)];r2=(r2+1)&0xffffff;r1=(t2)&0xffffff;}
{SPILL;f_119(S);FILL;}
{u32 t1=r4;{u32&r=t1;r=(r-0x3f)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r+0x6e)&0xffffff;}X[toy(t2)]=t1;}
{int t1=sx(r2);u32 t2=r4;{u32&r=t2;r=(r-0x3f)&0xffffff;}X[toy(t2)]=t1;} E2beaa:if(--lc2beaa>0)goto L2beac;
L2beb3:;{SPILL;f_29150_2(S);FILL;}
{SPILL;f_2bf68(S);FILL;}
goto L2bf57;
L2beb9:;{r2=(182720)&0xffffff;}
lc2bebb=16;if(!lc2bebb)goto L2bec2;
L2bebd:;{u32 t1=r2;int t2=X[atx(t1)];r2=(r2+1)&0xffffff;r1=(t2)&0xffffff;}
{SPILL;f_119(S);FILL;}
{u32 t1=r4;{u32&r=t1;r=(r+0x6e)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r-0x3f)&0xffffff;}X[toy(t2)]=t1;} E2bebb:if(--lc2bebb>0)goto L2bebd;
L2bec2:;{SPILL;f_29150_2(S);FILL;}
{SPILL;f_2bf68(S);FILL;}
goto L2bf57;
L2bec8:;
{int t1=X[0x2ec2d];x0=t1;}
{int t1=lim(a);{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;X[0x2ec2d]=t1;}
if(fz==0)goto L128;
if(fz!=0)goto L2bea8;
if(fz==0)goto L2beb9;
{set1(a,(int)(a>>32)&(524288));fz=sx(a>>32);fv=0;}

{u32 t1=r1;{u32&r=t1;r=(r+0x6e)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{fz=fe=a;fv=0;}
if(fz==0){SPILL;f_2bf42_2(S);FILL;}
{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r+0x6e)&0xffffff;}X[tox(t2)]=t1;}
SPILL;return;
L2bf57:;{int t1=X[0x2ec99];b=(i64)(t1)<<32;}
{fz=fe=b;fv=0;}
if(fz==0)goto L128;
{b=(i64)(-5242880)<<32;}
lc2bf5c=16;if(!lc2bf5c)goto L2bf67;
L2bf5e:;{int t1=lim(b);X[0xd]=t1;}
{y1=8060928;}
{y0=0;}
{SPILL;f_280e4_2(S);FILL;}
{int t1=X[0xd];b=(i64)(t1)<<32;}
{x0=65536;}
{{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
 E2bf5c:if(--lc2bf5c>0)goto L2bf5e;
L2bf67:;SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.r1=r1;S.m1=m1;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;r1=S.r1;m1=S.m1;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2bed2_2(State& S){
i64 a=S.a;int x0=S.x0;u32 r1=S.r1;u32 m1=S.m1;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;

{u32 t1=r1;{u32&r=t1;r=(r+0x6e)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{fz=fe=a;fv=0;}
if(fz==0){SPILL;f_2bf42_2(S);FILL;}
{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r+0x6e)&0xffffff;}X[tox(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.r0=r0;S.n0=n0;S.m0=m0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;r0=S.r0;n0=S.n0;m0=S.m0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2beda_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;u32 r0=S.r0;u32 n0=S.n0;u32 m0=S.m0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc29155=0;
goto L2beda;
L29150:;{r0=(22)&0xffffff;}
{n0=(45)&0xffffff;}
{x0=-65536;}
{int t1=X[0x2cc1a];x1=t1;}
lc29155=x1&0xffffff;if(!lc29155)goto L2915d;
L29157:;{u32 t1=r0;{u32&r=t1;r=(r+0x3)&0xffffff;}int t2=X[aty(t1)];b=(i64)(t2)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz!=0&&(fz<0)==fv)){b=((i64)x0<<32);}

{int t1=lim(b);u32 t2=r0;{u32&r=t2;r=(r+0x3)&0xffffff;}X[toy(t2)]=t1;}
{r0=(r0+n0)&0xffffff;} E29155:if(--lc29155>0)goto L29157;
L2915d:;{SPILL;f_2bb51(S);FILL;}
goto L2a1b0;
L2a1b0:;{a=0;fz=fe=0;fv=0;r0=(244701)&0xffffff;}
for(int q=12;q>0;q--){{int t1=lim(a);u32 t2=r0;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;}}
{a=0;fz=fe=0;fv=0;r0=(244720)&0xffffff;}
for(int q=12;q>0;q--){{int t1=lim(a);u32 t2=r0;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;}}
{int t1=lim(a);X[0x2ce61]=t1;}
SPILL;return;
L2beda:;
{S.ret=0x2bedc;SPILL;f_db0_2(S);if(S.skip){S.skip=0;return;}FILL;}
{int t1=lim(a);fz=fe=a;fv=0;X[0x2ec2c]=t1;}
if(fz==0)goto L29150;
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.y0=y0;S.y1=y1;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;y0=S.y0;y1=S.y1;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2bee1_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int y0=S.y0;int y1=S.y1;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc2bf5c=0;
goto L2bee1;
L128:;SPILL;return;
L2bee1:;
{SPILL;f_13c_1(S);FILL;}
{{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{int t1=X[0x2ec2d];b=(i64)(t1)<<32;}
{int t1=lim(a);fz=fe=b;fv=0;X[0x2ec2e]=t1;}
if(fz==0)goto L128;
{SPILL;f_29150_2(S);FILL;}
goto L2bf57;
L2bf57:;{int t1=X[0x2ec99];b=(i64)(t1)<<32;}
{fz=fe=b;fv=0;}
if(fz==0)goto L128;
{b=(i64)(-5242880)<<32;}
lc2bf5c=16;if(!lc2bf5c)goto L2bf67;
L2bf5e:;{int t1=lim(b);X[0xd]=t1;}
{y1=8060928;}
{y0=0;}
{SPILL;f_280e4_2(S);FILL;}
{int t1=X[0xd];b=(i64)(t1)<<32;}
{x0=65536;}
{{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
 E2bf5c:if(--lc2bf5c>0)goto L2bf5e;
L2bf67:;SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.r4=r4;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;r4=S.r4;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2beec_2(State& S){
i64 a=S.a;i64 b=S.b;u32 r4=S.r4;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{int t1=lim(a);u32 t2=r4;{u32&r=t2;r=(r+0x6e)&0xffffff;}X[toy(t2)]=t1;}
{int t1=X[0x2ec2d];b=(i64)(t1)<<32;}
{fz=fe=b;fv=0;}
if(fz!=0){a=b;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.y0=y0;S.y1=y1;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;y0=S.y0;y1=S.y1;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2bef3_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int y0=S.y0;int y1=S.y1;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{int t1=lim(a);a=((i64)y0<<32);Y[0xd]=t1;}
{int t1=X[0x2ec2d];b=(i64)(t1)<<32;}
{fz=fe=b;fv=0;x0=65535;}
if(fz==0)goto L2bf03;
{set1(a,(int)(a>>32)&(x0));fz=sx(a>>32);fv=0;}
if(fz!=0)goto L2bf03;
{a=((i64)y0<<32);}
{fz=fe=a;fv=0;x0=8323072;}
if(fz==0){a=((i64)x0<<32);}
{b=(i64)(-5242880)<<32;}
{y1=458752;}
{int t1=lim(a);y0=t1;}
{SPILL;f_280e4_2(S);FILL;}
L2bf03:;{int t1=Y[0xd];y0=t1;}
{a=((i64)y0<<32);}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.r4=r4;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;r4=S.r4;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2bf06_2(State& S){
i64 a=S.a;u32 r4=S.r4;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{set1(a,(int)(a>>32)&(4194304));fz=sx(a>>32);fv=0;}

{int t1=lim(a);u32 t2=r4;{u32&r=t2;r=(r+0x6f)&0xffffff;}X[toy(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r4=r4;S.m0=m0;S.m1=m1;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r4=S.r4;m0=S.m0;m1=S.m1;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2bf0c_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r4=S.r4;u32 m0=S.m0;u32 m1=S.m1;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L2bf0c;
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
L2bf0c:;
{int t1=X[0x2ec99];b=(i64)(t1)<<32;}
{int t1=X[0x2ec2d];fz=fe=b;fv=0;b=(i64)(t1)<<32;}
if(fz==0)goto L128;
{int t1=lim(a);fz=fe=b;fv=0;Y[0xd]=t1;}
if(fz==0)goto L128;
{u32 t1=r1;{u32&r=t1;r=(r+0x6e)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{fz=fe=b;fv=0;}
if(fz==0)goto L128;
{u32 t1=r4;{u32&r=t1;r=(r+0x6f)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{fz=fe=a;fv=0;}
if(fz==0)goto L128;
{b=(i64)(-5242880)<<32;}
{y1=0;}
{y0=0;}
{SPILL;f_280e4_2(S);FILL;}
{b=(i64)(-5242880)<<32;}
{y1=2097152;}
{int t1=Y[0xd];y0=t1;}
goto L280e4;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r4=r4;S.m0=m0;S.m1=m1;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r4=S.r4;m0=S.m0;m1=S.m1;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2bf26_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r4=S.r4;u32 m0=S.m0;u32 m1=S.m1;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L2bf26;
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
L2bf26:;
{int t1=X[0x2ec99];b=(i64)(t1)<<32;}
{int t1=X[0x2ec2d];fz=fe=b;fv=0;b=(i64)(t1)<<32;}
if(fz==0)goto L128;
{int t1=lim(a);fz=fe=b;fv=0;Y[0xd]=t1;}
if(fz==0)goto L128;
{u32 t1=r1;{u32&r=t1;r=(r+0x6e)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{fz=fe=b;fv=0;}
if(fz==0)goto L128;
{u32 t1=r4;{u32&r=t1;r=(r+0x6f)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{fz=fe=a;fv=0;}
if(fz==0)goto L128;
{b=(i64)(-4194304)<<32;}
{y1=-65536;}
goto L280e4;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x1=x1;S.y0=y0;S.y1=y1;S.r1=r1;S.m1=m1;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x1=S.x1;y0=S.y0;y1=S.y1;r1=S.r1;m1=S.m1;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2bf3a_2(State& S){
i64 a=S.a;i64 b=S.b;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r1=S.r1;u32 m1=S.m1;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L2bf3a;
L128:;SPILL;return;
L2bf3a:;{u32 t1=r1;{u32&r=t1;r=(r-0x3f)&0xffffff;}int t2=X[atx(t1)];x1=t2;}
goto L2bf42;
L2bf42:;{int t1=X[0x2ec99];b=(i64)(t1)<<32;}
{int t1=X[0x2ec2d];fz=fe=b;fv=0;b=(i64)(t1)<<32;}
if(fz==0)goto L128;
{int t1=lim(a);fz=fe=b;fv=0;Y[0xd]=t1;}
if(fz==0)goto L128;
{u32 t1=r1;{u32&r=t1;r=(r+0x6e)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{fz=fe=b;fv=0;}
if(fz==0)goto L128;
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0)goto L128;
{b=(i64)(-5242880)<<32;}
{y1=8060928;}
{y0=0;}
{SPILL;f_280e4_2(S);FILL;}
{int t1=Y[0xd];y0=t1;}
{a=((i64)y0<<32);}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x1=x1;S.y0=y0;S.y1=y1;S.r1=r1;S.r4=r4;S.m1=m1;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x1=S.x1;y0=S.y0;y1=S.y1;r1=S.r1;r4=S.r4;m1=S.m1;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2bf3c_2(State& S){
i64 a=S.a;i64 b=S.b;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r1=S.r1;u32 r4=S.r4;u32 m1=S.m1;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L2bf3c;
L128:;SPILL;return;
L2bf3c:;{u32 t1=r4;{u32&r=t1;r=(r-0x4)&0xffffff;}int t2=X[aty(t1)];x1=t2;}
goto L2bf42;
L2bf42:;{int t1=X[0x2ec99];b=(i64)(t1)<<32;}
{int t1=X[0x2ec2d];fz=fe=b;fv=0;b=(i64)(t1)<<32;}
if(fz==0)goto L128;
{int t1=lim(a);fz=fe=b;fv=0;Y[0xd]=t1;}
if(fz==0)goto L128;
{u32 t1=r1;{u32&r=t1;r=(r+0x6e)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{fz=fe=b;fv=0;}
if(fz==0)goto L128;
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0)goto L128;
{b=(i64)(-5242880)<<32;}
{y1=8060928;}
{y0=0;}
{SPILL;f_280e4_2(S);FILL;}
{int t1=Y[0xd];y0=t1;}
{a=((i64)y0<<32);}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x1=x1;S.y0=y0;S.y1=y1;S.r1=r1;S.m1=m1;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x1=S.x1;y0=S.y0;y1=S.y1;r1=S.r1;m1=S.m1;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2bf3e_2(State& S){
i64 a=S.a;i64 b=S.b;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r1=S.r1;u32 m1=S.m1;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L2bf3e;
L128:;SPILL;return;
L2bf3e:;{u32 t1=r1;{u32&r=t1;r=(r-0x3b)&0xffffff;}int t2=X[atx(t1)];x1=t2;}
goto L2bf42;
L2bf42:;{int t1=X[0x2ec99];b=(i64)(t1)<<32;}
{int t1=X[0x2ec2d];fz=fe=b;fv=0;b=(i64)(t1)<<32;}
if(fz==0)goto L128;
{int t1=lim(a);fz=fe=b;fv=0;Y[0xd]=t1;}
if(fz==0)goto L128;
{u32 t1=r1;{u32&r=t1;r=(r+0x6e)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{fz=fe=b;fv=0;}
if(fz==0)goto L128;
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0)goto L128;
{b=(i64)(-5242880)<<32;}
{y1=8060928;}
{y0=0;}
{SPILL;f_280e4_2(S);FILL;}
{int t1=Y[0xd];y0=t1;}
{a=((i64)y0<<32);}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x1=x1;S.y0=y0;S.y1=y1;S.r1=r1;S.r4=r4;S.m1=m1;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x1=S.x1;y0=S.y0;y1=S.y1;r1=S.r1;r4=S.r4;m1=S.m1;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2bf40_2(State& S){
i64 a=S.a;i64 b=S.b;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r1=S.r1;u32 r4=S.r4;u32 m1=S.m1;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L2bf40;
L128:;SPILL;return;
L2bf40:;{u32 t1=r4;{u32&r=t1;r=(r-0x3b)&0xffffff;}int t2=X[aty(t1)];x1=t2;}
goto L2bf42;
L2bf42:;{int t1=X[0x2ec99];b=(i64)(t1)<<32;}
{int t1=X[0x2ec2d];fz=fe=b;fv=0;b=(i64)(t1)<<32;}
if(fz==0)goto L128;
{int t1=lim(a);fz=fe=b;fv=0;Y[0xd]=t1;}
if(fz==0)goto L128;
{u32 t1=r1;{u32&r=t1;r=(r+0x6e)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{fz=fe=b;fv=0;}
if(fz==0)goto L128;
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0)goto L128;
{b=(i64)(-5242880)<<32;}
{y1=8060928;}
{y0=0;}
{SPILL;f_280e4_2(S);FILL;}
{int t1=Y[0xd];y0=t1;}
{a=((i64)y0<<32);}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x1=x1;S.y0=y0;S.y1=y1;S.r1=r1;S.m1=m1;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x1=S.x1;y0=S.y0;y1=S.y1;r1=S.r1;m1=S.m1;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2bf42_2(State& S){
i64 a=S.a;i64 b=S.b;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r1=S.r1;u32 m1=S.m1;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L2bf42;
L128:;SPILL;return;
L2bf42:;{int t1=X[0x2ec99];b=(i64)(t1)<<32;}
{int t1=X[0x2ec2d];fz=fe=b;fv=0;b=(i64)(t1)<<32;}
if(fz==0)goto L128;
{int t1=lim(a);fz=fe=b;fv=0;Y[0xd]=t1;}
if(fz==0)goto L128;
{u32 t1=r1;{u32&r=t1;r=(r+0x6e)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{fz=fe=b;fv=0;}
if(fz==0)goto L128;
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0)goto L128;
{b=(i64)(-5242880)<<32;}
{y1=8060928;}
{y0=0;}
{SPILL;f_280e4_2(S);FILL;}
{int t1=Y[0xd];y0=t1;}
{a=((i64)y0<<32);}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.r2=r2;S.m2=m2;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;r2=S.r2;m2=S.m2;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2bf68(State& S){
i64 a=S.a;u32 r2=S.r2;u32 m2=S.m2;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{a=0;fz=fe=0;fv=0;r2=(247900)&0xffffff;}
for(int q=48;q>0;q--){{int t1=lim(a);u32 t2=r2;r2=(r2+1)&0xffffff;X[tox(t2)]=t1;}}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.y0=y0;S.r0=r0;S.m0=m0;S.m1=m1;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;y0=S.y0;r0=S.r0;m0=S.m0;m1=S.m1;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2bf6d(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int y0=S.y0;u32 r0=S.r0;u32 m0=S.m0;u32 m1=S.m1;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc2bf8d=0;int lc2bfa6=0;
goto L2bf6d;
L28233:;{y0=-786432;}
{int t1=y0;u32 t2=r0;{u32&r=t2;r=modu(r,-sx(1),0x13f);}r0=t2;X[tox(t2)]=t1;}
{int t1=sx(r0);X[0x2c9b7]=t1;}
{int t1=sx(m1);m0=(t1)&0xffffff;}
{int v=S.pread(0xffffc2);fc=v>>1&1;}
SPILL;return;
L2bf6d:;{x0=1;}
{int t1=x0;X[0x2ec99]=t1;}
{x0=191552;}
{int t1=x0;X[0x2ec90]=t1;}
{x0=31;}
{int t1=x0;X[0x2ec92]=t1;}
L2bf79:;{int v=S.pread(0xffff8f);fc=v>>1&1;}
{x0=191552;}
{int t1=x0;X[0x2ec90]=t1;}
{x0=191616;}
{int t1=x0;X[0x2ec91]=t1;}
;
;
{SPILL;f_1ad(S);FILL;}
{int t1=X[0x2cc24];a=(i64)(t1)<<32;}
{{i64 s=a;int n=21;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{fv=a==INT64_MIN;a=mag(a);fz=fe=a;}

lc2bf8d=lim(a)&0xffffff;if(!lc2bf8d)goto L2bf97;
L2bf8f:;;
for(int q=50;q>0;q--){}
;
for(int q=50;q>0;q--){} E2bf8d:if(--lc2bf8d>0)goto L2bf8f;
L2bf97:;;
;
{int v=S.pread(0xffff8f);fc=v>>1&1;}
L2bf9d:;{int t1=X[0x2ec90];a=(i64)(t1)<<32;}
{x0=191582;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)!=fv)goto L2bf9d;
{r0=(191553)&0xffffff;}
{b=0;fz=fe=0;fv=0;x0=-8388608;}
lc2bfa6=29;if(!lc2bfa6)goto L2bfaf;
L2bfa8:;{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;a=(i64)(t2)<<32;}
{{u64 q=a;b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0)goto L2bfae;
lc2bfa6=1;
goto L2bfbf;
L2bfae:; E2bfa6:if(--lc2bfa6>0)goto L2bfa8;
L2bfaf:;{int t1=X[0x2ec99];a=(i64)(t1)<<32;}
{{u64 q=((i64)1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{{u64 q=((i64)100<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz!=0&&(fz<0)==fv)){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=lim(a);fz=fe=b;fv=0;X[0x2ec99]=t1;}
if(fz!=0)goto L2bf79;
{int t1=lim(b);X[0x2ec99]=t1;}
;
{int v=S.pread(0xffff8f);fc=v>>1&1;}
goto L2c003;
L2bfbf:;{int t1=sx(r0);a=(i64)(t1)<<32;}
{x0=191554;}
{int t1=X[0x2ec90];{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;b=(i64)(t1)<<32;}
{{u64 q=a;fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}

{int t1=lim(b);X[0x2ec90]=t1;}
L2bfc8:;{int t1=X[0x2ec90];a=(i64)(t1)<<32;}
{x0=191558;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0)goto L2bfc8;
{int t1=X[0x2ec40];a=(i64)(t1)<<32;}
{{u64 q=((i64)-5701632<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0)goto L2bf79;
{r0=(191556)&0xffffff;}
{int t1=sx(r0);X[0x2ec9a]=t1;}
{x0=63;}
{int t1=x0;X[0x2ec92]=t1;}
{x0=-524288;}
{int t1=x0;X[0x2eca0]=t1;}
{int t1=x0;X[0x2eca6]=t1;}
{x0=0;}
{int t1=x0;X[0x2ec81]=t1;}
{int t1=x0;X[0x2ec94]=t1;}
{int t1=x0;X[0x2ec82]=t1;}
{int t1=x0;X[0x2ec95]=t1;}
{x0=3145728;}
{int t1=x0;X[0x2eca1]=t1;}
{x0=7340032;}
{int t1=x0;X[0x2eca7]=t1;}
{x0=4194304;}
{int t1=x0;X[0x2eca2]=t1;}
{x0=2097152;}
{int t1=x0;X[0x2eca8]=t1;}
{x0=-65536;}
{int t1=x0;X[0x2ecaf]=t1;}
{int t1=x0;X[0x2ecb3]=t1;}
{int t1=x0;X[0x2ec96]=t1;}
{x0=179212;}
{int t1=x0;X[0x2ecb7]=t1;}
{SPILL;f_2bf68(S);FILL;}
SPILL;return;
L2c003:;{x0=327680;}
{int t1=x0;X[0x2cb2f]=t1;}
{SPILL;f_28228(S);FILL;}
{y0=0;}
{int t1=y0;u32 t2=r0;{u32&r=t2;r=modu(r,-sx(1),0x13f);}r0=t2;X[tox(t2)]=t1;}
{y0=8323072;}
{int t1=y0;u32 t2=r0;{u32&r=t2;r=modu(r,-sx(1),0x13f);}r0=t2;X[tox(t2)]=t1;}
goto L28233;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.y0=y0;S.r0=r0;S.m0=m0;S.m1=m1;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;y0=S.y0;r0=S.r0;m0=S.m0;m1=S.m1;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2bf79_1(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int y0=S.y0;u32 r0=S.r0;u32 m0=S.m0;u32 m1=S.m1;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc2bf8d=0;int lc2bfa6=0;
goto L2bf79;
L28233:;{y0=-786432;}
{int t1=y0;u32 t2=r0;{u32&r=t2;r=modu(r,-sx(1),0x13f);}r0=t2;X[tox(t2)]=t1;}
{int t1=sx(r0);X[0x2c9b7]=t1;}
{int t1=sx(m1);m0=(t1)&0xffffff;}
{int v=S.pread(0xffffc2);fc=v>>1&1;}
SPILL;return;
L2bf79:;{int v=S.pread(0xffff8f);fc=v>>1&1;}
{x0=191552;}
{int t1=x0;X[0x2ec90]=t1;}
{x0=191616;}
{int t1=x0;X[0x2ec91]=t1;}
;
;
{SPILL;f_1ad(S);FILL;}
{int t1=X[0x2cc24];a=(i64)(t1)<<32;}
{{i64 s=a;int n=21;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{fv=a==INT64_MIN;a=mag(a);fz=fe=a;}

lc2bf8d=lim(a)&0xffffff;if(!lc2bf8d)goto L2bf97;
L2bf8f:;;
for(int q=50;q>0;q--){}
;
for(int q=50;q>0;q--){} E2bf8d:if(--lc2bf8d>0)goto L2bf8f;
L2bf97:;;
;
{int v=S.pread(0xffff8f);fc=v>>1&1;}
L2bf9d:;{int t1=X[0x2ec90];a=(i64)(t1)<<32;}
{x0=191582;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)!=fv)goto L2bf9d;
{r0=(191553)&0xffffff;}
{b=0;fz=fe=0;fv=0;x0=-8388608;}
lc2bfa6=29;if(!lc2bfa6)goto L2bfaf;
L2bfa8:;{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;a=(i64)(t2)<<32;}
{{u64 q=a;b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0)goto L2bfae;
lc2bfa6=1;
goto L2bfbf;
L2bfae:; E2bfa6:if(--lc2bfa6>0)goto L2bfa8;
L2bfaf:;{int t1=X[0x2ec99];a=(i64)(t1)<<32;}
{{u64 q=((i64)1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{{u64 q=((i64)100<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz!=0&&(fz<0)==fv)){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=lim(a);fz=fe=b;fv=0;X[0x2ec99]=t1;}
if(fz!=0)goto L2bf79;
{int t1=lim(b);X[0x2ec99]=t1;}
;
{int v=S.pread(0xffff8f);fc=v>>1&1;}
goto L2c003;
L2bfbf:;{int t1=sx(r0);a=(i64)(t1)<<32;}
{x0=191554;}
{int t1=X[0x2ec90];{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;b=(i64)(t1)<<32;}
{{u64 q=a;fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}

{int t1=lim(b);X[0x2ec90]=t1;}
L2bfc8:;{int t1=X[0x2ec90];a=(i64)(t1)<<32;}
{x0=191558;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0)goto L2bfc8;
{int t1=X[0x2ec40];a=(i64)(t1)<<32;}
{{u64 q=((i64)-5701632<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0)goto L2bf79;
{r0=(191556)&0xffffff;}
{int t1=sx(r0);X[0x2ec9a]=t1;}
{x0=63;}
{int t1=x0;X[0x2ec92]=t1;}
{x0=-524288;}
{int t1=x0;X[0x2eca0]=t1;}
{int t1=x0;X[0x2eca6]=t1;}
{x0=0;}
{int t1=x0;X[0x2ec81]=t1;}
{int t1=x0;X[0x2ec94]=t1;}
{int t1=x0;X[0x2ec82]=t1;}
{int t1=x0;X[0x2ec95]=t1;}
{x0=3145728;}
{int t1=x0;X[0x2eca1]=t1;}
{x0=7340032;}
{int t1=x0;X[0x2eca7]=t1;}
{x0=4194304;}
{int t1=x0;X[0x2eca2]=t1;}
{x0=2097152;}
{int t1=x0;X[0x2eca8]=t1;}
{x0=-65536;}
{int t1=x0;X[0x2ecaf]=t1;}
{int t1=x0;X[0x2ecb3]=t1;}
{int t1=x0;X[0x2ec96]=t1;}
{x0=179212;}
{int t1=x0;X[0x2ecb7]=t1;}
{SPILL;f_2bf68(S);FILL;}
SPILL;return;
L2c003:;{x0=327680;}
{int t1=x0;X[0x2cb2f]=t1;}
{SPILL;f_28228(S);FILL;}
{y0=0;}
{int t1=y0;u32 t2=r0;{u32&r=t2;r=modu(r,-sx(1),0x13f);}r0=t2;X[tox(t2)]=t1;}
{y0=8323072;}
{int t1=y0;u32 t2=r0;{u32&r=t2;r=modu(r,-sx(1),0x13f);}r0=t2;X[tox(t2)]=t1;}
goto L28233;
}
#undef SPILL
#undef FILL
#define SPILL S.x0=x0;S.r0=r0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL x0=S.x0;r0=S.r0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2bfd3_1(State& S){
int x0=S.x0;u32 r0=S.r0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{r0=(191556)&0xffffff;}
{int t1=sx(r0);X[0x2ec9a]=t1;}
{x0=63;}
{int t1=x0;X[0x2ec92]=t1;}
{x0=-524288;}
{int t1=x0;X[0x2eca0]=t1;}
{int t1=x0;X[0x2eca6]=t1;}
{x0=0;}
{int t1=x0;X[0x2ec81]=t1;}
{int t1=x0;X[0x2ec94]=t1;}
{int t1=x0;X[0x2ec82]=t1;}
{int t1=x0;X[0x2ec95]=t1;}
{x0=3145728;}
{int t1=x0;X[0x2eca1]=t1;}
{x0=7340032;}
{int t1=x0;X[0x2eca7]=t1;}
{x0=4194304;}
{int t1=x0;X[0x2eca2]=t1;}
{x0=2097152;}
{int t1=x0;X[0x2eca8]=t1;}
{x0=-65536;}
{int t1=x0;X[0x2ecaf]=t1;}
{int t1=x0;X[0x2ecb3]=t1;}
{int t1=x0;X[0x2ec96]=t1;}
{x0=179212;}
{int t1=x0;X[0x2ecb7]=t1;}
{SPILL;f_2bf68(S);FILL;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.x0=x0;S.y0=y0;S.r0=r0;S.m0=m0;S.m1=m1;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL x0=S.x0;y0=S.y0;r0=S.r0;m0=S.m0;m1=S.m1;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2c01c_2(State& S){
int x0=S.x0;int y0=S.y0;u32 r0=S.r0;u32 m0=S.m0;u32 m1=S.m1;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L2c01c;
L28233:;{y0=-786432;}
{int t1=y0;u32 t2=r0;{u32&r=t2;r=modu(r,-sx(1),0x13f);}r0=t2;X[tox(t2)]=t1;}
{int t1=sx(r0);X[0x2c9b7]=t1;}
{int t1=sx(m1);m0=(t1)&0xffffff;}
{int v=S.pread(0xffffc2);fc=v>>1&1;}
SPILL;return;
L2c01c:;{x0=458752;}
{int t1=x0;X[0x2cb2f]=t1;}
{x0=3145728;}
{int t1=x0;X[0x2ec9f]=t1;}
{SPILL;f_28228(S);FILL;}
{y0=131072;}
{int t1=y0;u32 t2=r0;{u32&r=t2;r=modu(r,-sx(1),0x13f);}r0=t2;X[tox(t2)]=t1;}
{y0=8323072;}
{int t1=y0;u32 t2=r0;{u32&r=t2;r=modu(r,-sx(1),0x13f);}r0=t2;X[tox(t2)]=t1;}
goto L28233;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.y0=y0;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.r6=r6;S.n0=n0;S.n6=n6;S.m0=m0;S.m1=m1;S.m2=m2;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;y0=S.y0;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;r6=S.r6;n0=S.n0;n6=S.n6;m0=S.m0;m1=S.m1;m2=S.m2;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2c02e(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int y0=S.y0;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 r6=S.r6;u32 n0=S.n0;u32 n6=S.n6;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc2c200=0;
L2c02e:;{SPILL;f_2c03d(S);FILL;}
{fz=fe=b;fv=0;}
if((fz<0)!=fv){SPILL;return;}
{SPILL;f_2c068(S);FILL;}
{SPILL;f_2c053(S);FILL;}
goto L2c181;
L2c038:;{SPILL;f_2c03d(S);FILL;}
{int t1=lim(a);X[0x2c02c]=t1;}
{SPILL;return;}
L2c181:;{int t1=X[0x2c02c];x0=t1;}
{y0=1024;}
{a=((i64)y0*x0<<9);fv=0;fz=fe=a;}
{{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{{u64 q=((i64)y0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}

{int t1=lim(a);X[0x2ed2a]=t1;}
{int t1=lim(a);X[0x2ed2b]=t1;}
{SPILL;f_285a4(S);FILL;}
{SPILL;f_28459(S);FILL;}
{x0=-8388608;}
{int t1=x0;X[0x2ed2a]=t1;}
{m6=(127)&0xffffff;}
{n6=(2)&0xffffff;}
{SPILL;f_2c166_1(S);FILL;}
goto L2c1a9;
L2c19a:;{int t1=sx(m0);m6=(t1)&0xffffff;}
goto L2c038;
L2c1a9:;{S.ret=0x2c1ab;SPILL;f_2bb89_1(S);if(S.skip){S.skip=0;return;}FILL;}
{S.ret=0x2c1ac;SPILL;f_100_1(S);if(S.skip){S.skip=0;return;}FILL;}
{SPILL;f_280a9_1(S);FILL;}
{SPILL;f_28d7f_1(S);FILL;}
{SPILL;f_28e60_1(S);FILL;}
{S.ret=0x2c1b4;SPILL;f_29269_1(S);if(S.skip){S.skip=0;return;}FILL;}
{SPILL;f_2841e_1(S);FILL;}
{SPILL;f_dc5_1(S);FILL;}
{SPILL;f_282c1_1(S);FILL;}
{SPILL;f_1ad(S);FILL;}
{SPILL;f_2a7ac_1(S);FILL;}
{SPILL;f_2b6_1(S);FILL;}
{r2=(182720)&0xffffff;}
{int t1=sx(r2);Y[0x7]=t1;}
L2c1c0:;{int t1=Y[0x7];r2=(t1)&0xffffff;}

{int t1=sx(r2);a=(i64)(t1)<<32;}
{{u64 q=((i64)182736<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0)goto L2c246;
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2+1)&0xffffff;r1=(t2)&0xffffff;}
{SPILL;f_119(S);FILL;}
{int t1=sx(r2);Y[0x7]=t1;}
{int t1=X[0x2cac9];b=0;fz=fe=0;fv=0;a=(i64)(t1)<<32;}
{{u64 q=((i64)182987<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0){b=a;}
{u32 t1=r1;{u32&r=t1;r=(r+0x26)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)173706<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0){b=a;}

{int t1=lim(b);fz=fe=b;fv=0;X[0x2ccc8]=t1;}
if(fz==0)goto L2c1da;
{a=0;fz=fe=0;fv=0;r6=(2944)&0xffffff;}
for(int q=128;q>0;q--){{u32 t1=r6;i64 qt2=lim48(a,0);int t2=(int)(qt2>>24),t3=sx(qt2);r6=modu(r6,sx(1),0x7f);X[tox(t1)]=t2;X[toy(t1)]=t3;}}
L2c1da:;{r6=(2816)&0xffffff;}
{int t1=sx(r1);X[0x1]=t1;}
{int t1=sx(r4);Y[0x1]=t1;}
{SPILL;f_d54_1(S);FILL;}
{int t1=X[0x1];r1=(t1)&0xffffff;}
{int t1=Y[0x1];r4=(t1)&0xffffff;}
{SPILL;f_29731_1(S);FILL;}
{int t1=X[0x1];r1=(t1)&0xffffff;}
{int t1=Y[0x1];r4=(t1)&0xffffff;}
{SPILL;f_2c462_1(S);FILL;}
{x0=0;}
{int t1=x0;X[0x2df91]=t1;}
{u32 t1=r1;{u32&r=t1;r=(r-0x40)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{fz=fe=a;fv=0;x0=0;}
if(fz==0)goto L2c1c0;
{int t1=x0;u32 t2=r1;{u32&r=t2;r=(r-0x40)&0xffffff;}X[tox(t2)]=t1;}
{SPILL;f_d49_1(S);FILL;}
{int t1=X[0x1];r1=(t1)&0xffffff;}
{int t1=Y[0x1];r4=(t1)&0xffffff;}
{SPILL;f_29845_1(S);FILL;}
{u32 t1=r1;{u32&r=t1;r=(r-0x40)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{u32 t1=r1;{u32&r=t1;r=(r-0x3d)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{fz=fe=b;fv=0;}
if(fz!=0){a=b;}

{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r-0x40)&0xffffff;}X[tox(t2)]=t1;}
{int t1=X[0x1];r1=(t1)&0xffffff;}
{int t1=Y[0x1];r4=(t1)&0xffffff;}
{r0=(22)&0xffffff;}
{n0=(45)&0xffffff;}
{int t1=X[0x1];a=(i64)(t1)<<32;}
{int t1=X[0x2cc1a];y0=t1;}
lc2c200=y0&0xffffff;if(!lc2c200)goto L2c214;
L2c202:;{u32 t1=r0;{u32&r=t1;r=(r+0x1)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=lim(a);{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;r1=(t1)&0xffffff;}
if(fz!=0)goto L2c213;
{u32 t1=r0;{u32&r=t1;r=(r+0x1)&0xffffff;}int t2=X[aty(t1)];b=(i64)(t2)<<32;}
{fz=fe=b;fv=0;}
if((fz<0)!=fv)goto L2c213;
{int t1=lim(b);u32 t2=r1;{u32&r=t2;r=(r-0x40)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r0;{u32&r=t1;r=(r+0x0)&0xffffff;}int t2=X[atx(t1)];r5=(t2)&0xffffff;}
{int t1=sx(r0);X[0x3]=t1;}
{int t1=sx(r5);Y[0x3]=t1;}
goto L2c24d;
L2c20e:;{int t1=X[0x3];r0=(t1)&0xffffff;}
{n0=(45)&0xffffff;}
{int t1=X[0x1];a=(i64)(t1)<<32;}
{int t1=sx(r0);X[0x2ccc8]=t1;}
L2c213:;{r0=(r0+n0)&0xffffff;} E2c200:if(--lc2c200>0)goto L2c202;
L2c214:;{SPILL;f_2847a_1(S);FILL;}
{int t1=X[0x2ccc8];a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;r6=(2944)&0xffffff;}
if(fz!=0)goto L2c222;
{u32 t1=r1;{u32&r=t1;r=(r-0x13)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)196608<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0)goto L2c222;
{a=0;fz=fe=0;fv=0;}
for(int q=128;q>0;q--){{u32 t1=r6;i64 qt2=lim48(a,0);int t2=(int)(qt2>>24),t3=sx(qt2);r6=agu(r6,sx(1),m6);X[tox(t1)]=t2;X[toy(t1)]=t3;}}
L2c222:;{int t1=X[0x1];r1=(t1)&0xffffff;}
{int t1=Y[0x1];r4=(t1)&0xffffff;}
{SPILL;f_e26_2(S);FILL;}
{int t1=X[0x1];r1=(t1)&0xffffff;}
{int t1=Y[0x1];r4=(t1)&0xffffff;}
{SPILL;f_2b4c5_2(S);FILL;}
{int t1=X[0x1];r1=(t1)&0xffffff;}
{int t1=Y[0x1];r4=(t1)&0xffffff;}
{SPILL;f_2a988_2(S);FILL;}
{int t1=X[0x1];r1=(t1)&0xffffff;}
{int t1=Y[0x1];r4=(t1)&0xffffff;}
{SPILL;f_2a9e9_2(S);FILL;}
{int t1=X[0x1];r1=(t1)&0xffffff;}
{int t1=Y[0x1];r4=(t1)&0xffffff;}
{SPILL;f_2aa8b_2(S);FILL;}
{int t1=X[0x1];r1=(t1)&0xffffff;}
{int t1=Y[0x1];r4=(t1)&0xffffff;}
{SPILL;f_2ad20_2(S);FILL;}
{int t1=X[0x1];r1=(t1)&0xffffff;}
{int t1=Y[0x1];r4=(t1)&0xffffff;}
{SPILL;f_2af5a_2(S);FILL;}
{int t1=X[0x1];r1=(t1)&0xffffff;}
{int t1=Y[0x1];r4=(t1)&0xffffff;}
{SPILL;f_2a789_2(S);FILL;}
{int t1=X[0x1];r1=(t1)&0xffffff;}
{int t1=Y[0x1];r4=(t1)&0xffffff;}
{SPILL;f_2a725_1(S);FILL;}
goto L2c1c0;
L2c246:;{SPILL;f_2b0ba_1(S);FILL;}
{SPILL;f_29804_1(S);FILL;}
{S.ret=0x2c24b;SPILL;f_15d_1(S);if(S.skip){S.skip=0;return;}FILL;}
goto L2c19a;
L2c24d:;{SPILL;f_2842f_1(S);FILL;}
{int t1=X[0x1];r1=(t1)&0xffffff;}
{int t1=Y[0x1];r4=(t1)&0xffffff;}
{SPILL;f_e17_1(S);FILL;}
{SPILL;f_2c2b1_1(S);FILL;}
{int t1=X[0x3];r0=(t1)&0xffffff;}
{int t1=X[0x1];r1=(t1)&0xffffff;}
{int t1=Y[0x1];r4=(t1)&0xffffff;}
{SPILL;f_800_1(S);FILL;}
{int t1=X[0x1];r1=(t1)&0xffffff;}
{int t1=Y[0x1];r4=(t1)&0xffffff;}
{SPILL;f_29f1e_1(S);FILL;}
{int t1=Y[0x3];r0=(t1)&0xffffff;}
{int t1=X[0x1];r1=(t1)&0xffffff;}
{int t1=Y[0x1];r4=(t1)&0xffffff;}
{SPILL;f_d34_1(S);FILL;}
{int t1=X[0x1];r1=(t1)&0xffffff;}
{int t1=Y[0x1];r4=(t1)&0xffffff;}
{SPILL;f_29374_1(S);FILL;}
{SPILL;f_28466_1(S);FILL;}
{int t1=Y[0x3];r0=(t1)&0xffffff;}
{int t1=X[0x1];r1=(t1)&0xffffff;}
{int t1=Y[0x1];r4=(t1)&0xffffff;}
{SPILL;f_d4f_2(S);FILL;}
{u32 t1=r1;{u32&r=t1;r=(r+0x52)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{fz=fe=a;fv=0;}
if(fz!=0)goto L2c27d;
{int t1=X[0x3];r0=(t1)&0xffffff;}
{int t1=X[0x1];r1=(t1)&0xffffff;}
{int t1=Y[0x1];r4=(t1)&0xffffff;}
{S.ret=0x2c273;SPILL;f_3b8e2_2(S);if(S.skip){S.skip=0;return;}FILL;}
{int t1=Y[0x3];r0=(t1)&0xffffff;}
{int t1=X[0x1];r1=(t1)&0xffffff;}
{int t1=Y[0x1];r4=(t1)&0xffffff;}
{S.ret=0x2c278;SPILL;f_3b8b2_2(S);if(S.skip){S.skip=0;return;}FILL;}
{int t1=X[0x3];r0=(t1)&0xffffff;}
{int t1=X[0x1];r1=(t1)&0xffffff;}
{int t1=Y[0x1];r4=(t1)&0xffffff;}
{S.ret=0x2c27d;SPILL;f_3b935_2(S);if(S.skip){S.skip=0;return;}FILL;}
L2c27d:;{int t1=X[0x3];r0=(t1)&0xffffff;}
{int t1=X[0x1];r1=(t1)&0xffffff;}
{int t1=Y[0x1];r4=(t1)&0xffffff;}
{SPILL;f_3b800_2(S);FILL;}
{int t1=X[0x2cac6];a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;}
if(fz==0)goto L2c20e;
{SPILL;f_dcd_2(S);FILL;}
L2c287:;{int t1=lim(a);X[0x7]=t1;}
{SPILL;f_2c19d_2(S);FILL;}
{SPILL;f_2846c_2(S);FILL;}
{SPILL;f_2c2b1_2(S);FILL;}
{SPILL;f_de0_2(S);FILL;}
{int t1=Y[0x3];r0=(t1)&0xffffff;}
{int t1=X[0x1];r1=(t1)&0xffffff;}
{int t1=Y[0x1];r4=(t1)&0xffffff;}
{SPILL;f_d4f_2(S);FILL;}
{u32 t1=r1;{u32&r=t1;r=(r+0x52)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{fz=fe=a;fv=0;}
if(fz!=0)goto L2c2a5;
{int t1=X[0x3];r0=(t1)&0xffffff;}
{int t1=X[0x1];r1=(t1)&0xffffff;}
{int t1=Y[0x1];r4=(t1)&0xffffff;}
{S.ret=0x2c29b;SPILL;f_3b8e2_2(S);if(S.skip){S.skip=0;return;}FILL;}
{int t1=Y[0x3];r0=(t1)&0xffffff;}
{int t1=X[0x1];r1=(t1)&0xffffff;}
{int t1=Y[0x1];r4=(t1)&0xffffff;}
{S.ret=0x2c2a0;SPILL;f_3b8b2_2(S);if(S.skip){S.skip=0;return;}FILL;}
{int t1=X[0x3];r0=(t1)&0xffffff;}
{int t1=X[0x1];r1=(t1)&0xffffff;}
{int t1=Y[0x1];r4=(t1)&0xffffff;}
{S.ret=0x2c2a5;SPILL;f_3b935_2(S);if(S.skip){S.skip=0;return;}FILL;}
L2c2a5:;{int t1=X[0x3];r0=(t1)&0xffffff;}
{int t1=X[0x1];r1=(t1)&0xffffff;}
{int t1=Y[0x1];r4=(t1)&0xffffff;}
{SPILL;f_3b800_2(S);FILL;}
{int t1=X[0x7];a=(i64)(t1)<<32;}
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
if((fz!=0&&(fz<0)==fv))goto L2c287;
{r6=(2816)&0xffffff;}
{m6=(127)&0xffffff;}
goto L2c20e;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2c038_2(State& S){
i64 a=S.a;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L2c038;
L2c02e:;SPILL;return;
L2c038:;{SPILL;f_2c03d(S);FILL;}
{int t1=lim(a);X[0x2c02c]=t1;}
{SPILL;return;}
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x1=x1;S.y1=y1;S.r7=r7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x1=S.x1;y1=S.y1;r7=S.r7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2c03d(State& S){
i64 a=S.a;i64 b=S.b;int x1=S.x1;int y1=S.y1;u32 r7=S.r7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{int t1=sx(r7);a=(i64)(t1)<<32;}
{int t1=X[0x2c02b];b=(i64)(t1)<<32;}
{y1=1024;}
{{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{{u64 q=b;fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x1=3072;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
{{u64 q=b;fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{{i64 s=a;int n=2;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
fc=0;
for(int q=12;q>0;q--){{{int o=a<0;int c=o!=(y1<0);u64 q=((u64)a<<1)|((u64)fc<<8);u64 v=(u64)(i64)y1<<32;fv=((i64)q<0)!=o;a=(i64)(c?q+v:q-v);fc=a>=0;}}}
{{i64 s=a;int n=11;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}

{int t1=sx(a>>8);a=(i64)(t1)<<32;}
{{i64 s=a;int n=2;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{b=(i64)(-4194304)<<32;}
{int t1=lim(a);{u64 q=a;b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;X[0x2c02d]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.y1=y1;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;y1=S.y1;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2c053(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int y1=S.y1;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{int t1=X[0x2c02b];b=(i64)(t1)<<32;}
{y1=1024;}
{int t1=X[0x2c02d];a=(i64)(t1)<<32;}
{int t1=X[0x28adb];x0=t1;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
{{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x0=240640;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;x0=3072;}
if((fz<0)==fv){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
{x0=0;}
{int t1=x0;X[0x2c02d]=t1;}
{int t1=lim(b);X[0x2c02b]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.r1=r1;S.r5=r5;S.r6=r6;S.n1=n1;S.n6=n6;S.m0=m0;S.m1=m1;S.m5=m5;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;r1=S.r1;r5=S.r5;r6=S.r6;n1=S.n1;n6=S.n6;m0=S.m0;m1=S.m1;m5=S.m5;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2c068(State& S){
i64 a=S.a;i64 b=S.b;u32 r1=S.r1;u32 r5=S.r5;u32 r6=S.r6;u32 n1=S.n1;u32 n6=S.n6;u32 m0=S.m0;u32 m1=S.m1;u32 m5=S.m5;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc2c06d=0;int lc2c07b=0;
{SPILL;f_2c179(S);FILL;}
{r1=(180384)&0xffffff;}
{n1=(6)&0xffffff;}
lc2c06d=10;if(!lc2c06d)goto L2c082;
L2c06f:;{u32 t1=r1;{u32&r=t1;r=(r+0x4)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{fz=fe=a;fv=0;b=(i64)(0)<<32;}
if(fz!=0)goto L2c07f;
{u32 t1=r1;{u32&r=t1;r=(r+0x0)&0xffffff;}int t2=X[aty(t1)];r5=(t2)&0xffffff;}
{u32 t1=r1;{u32&r=t1;r=(r+0x5)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{fz=fe=b;fv=0;b=(i64)(0)<<32;}
if(fz==0)goto L2c07f;
{S.ret=0x2c078;SPILL;S.call(r5,0);if(S.skip){S.skip=0;return;}FILL;}
{m6=(3071)&0xffffff;}
{a=0;fz=fe=0;fv=0;b=(i64)(0)<<32;}
lc2c07b=384;if(!lc2c07b)goto L2c07e;
L2c07d:;{int t1=lim(b);u32 t2=r6;r6=modu(r6,sx(n6),0xbff);X[toy(t2)]=t1;} E2c07b:if(--lc2c07b>0)goto L2c07d;
L2c07e:;{int t1=sx(m0);m6=(t1)&0xffffff;}
L2c07f:;{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r+0x5)&0xffffff;}X[tox(t2)]=t1;}
{int t1=lim(b);u32 t2=r1;{u32&r=t2;r=(r+0x4)&0xffffff;}X[tox(t2)]=t1;}
{r1=(r1+n1)&0xffffff;} E2c06d:if(--lc2c06d>0)goto L2c06f;
L2c082:;SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.r1=r1;S.r5=r5;S.r6=r6;S.n1=n1;S.n6=n6;S.m0=m0;S.m1=m1;S.m5=m5;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;r1=S.r1;r5=S.r5;r6=S.r6;n1=S.n1;n6=S.n6;m0=S.m0;m1=S.m1;m5=S.m5;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2c068_2(State& S){
i64 a=S.a;i64 b=S.b;u32 r1=S.r1;u32 r5=S.r5;u32 r6=S.r6;u32 n1=S.n1;u32 n6=S.n6;u32 m0=S.m0;u32 m1=S.m1;u32 m5=S.m5;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc2c06d=0;int lc2c07b=0;
{SPILL;f_2c179(S);FILL;}
{r1=(180384)&0xffffff;}
{n1=(6)&0xffffff;}
lc2c06d=10;if(!lc2c06d)goto L2c082;
L2c06f:;{u32 t1=r1;{u32&r=t1;r=(r+0x4)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{fz=fe=a;fv=0;b=(i64)(0)<<32;}
if(fz!=0)goto L2c07f;
{u32 t1=r1;{u32&r=t1;r=(r+0x0)&0xffffff;}int t2=X[aty(t1)];r5=(t2)&0xffffff;}
{u32 t1=r1;{u32&r=t1;r=(r+0x5)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{fz=fe=b;fv=0;b=(i64)(0)<<32;}
if(fz==0)goto L2c07f;
{S.ret=0x2c078;SPILL;S.call(r5,2);if(S.skip){S.skip=0;return;}FILL;}
{m6=(3071)&0xffffff;}
{a=0;fz=fe=0;fv=0;b=(i64)(0)<<32;}
lc2c07b=384;if(!lc2c07b)goto L2c07e;
L2c07d:;{int t1=lim(b);u32 t2=r6;r6=modu(r6,sx(n6),0xbff);X[toy(t2)]=t1;} E2c07b:if(--lc2c07b>0)goto L2c07d;
L2c07e:;{int t1=sx(m0);m6=(t1)&0xffffff;}
L2c07f:;{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r+0x5)&0xffffff;}X[tox(t2)]=t1;}
{int t1=lim(b);u32 t2=r1;{u32&r=t2;r=(r+0x4)&0xffffff;}X[tox(t2)]=t1;}
{r1=(r1+n1)&0xffffff;} E2c06d:if(--lc2c06d>0)goto L2c06f;
L2c082:;SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r1=r1;S.r4=r4;S.r6=r6;S.n4=n4;S.n6=n6;S.m1=m1;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r1=S.r1;r4=S.r4;r6=S.r6;n4=S.n4;n6=S.n6;m1=S.m1;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2c08f_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r1=S.r1;u32 r4=S.r4;u32 r6=S.r6;u32 n4=S.n4;u32 n6=S.n6;u32 m1=S.m1;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{u32 t1=r1;{u32&r=t1;r=(r+0x1)&0xffffff;}int t2=X[aty(t1)];x1=t2;}
{y0=8;}
{int t1=X[0x2c02b];b=((i64)y0<<32);y1=t1;}
{int t1=X[0x28ada];{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;x0=t1;}
{int t1=y0;a=((i64)x0*y1<<9);fv=0;fz=fe=a;n4=(t1)&0xffffff;}
{int t1=X[0x28ade];fv=__builtin_add_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;x0=t1;}
{int t1=y0;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;n6=(t1)&0xffffff;}
{{i64 s=a;int n=23;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{int t1=lim(b);X[0x28adf]=t1;}
{int t1=lim(a);r4=(t1)&0xffffff;}
{int t1=lim(a);r6=(t1)&0xffffff;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.r7=r7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL r7=S.r7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2c13d(State& S){
u32 r7=S.r7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{int v=S.pread(0xffffb5);fc=v>>23&1;}
{r7=(237568)&0xffffff;}
L2c140:;{bool c=(S.pread(0xffffb3)>>13&1)==0;if(c)goto L2c140;}
L2c142:;{bool c=(S.pread(0xffffb3)>>13&1);if(c)goto L2c142;}
{int v=S.pread(0xffffb5);fc=v>>23&1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2c146_2(State& S){
i64 a=S.a;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{SPILL;f_2c6_1(S);FILL;}
{int t1=lim(a);X[0x2ed2d]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.x1=x1;S.r7=r7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;x1=S.x1;r7=S.r7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2c14a_2(State& S){
i64 a=S.a;int x0=S.x0;int x1=S.x1;u32 r7=S.r7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L2c14a;
L128:;SPILL;return;
L2c13d:;{int v=S.pread(0xffffb5);fc=v>>23&1;}
{r7=(237568)&0xffffff;}
L2c140:;{bool c=(S.pread(0xffffb3)>>13&1)==0;if(c)goto L2c140;}
L2c142:;{bool c=(S.pread(0xffffb3)>>13&1);if(c)goto L2c142;}
{int v=S.pread(0xffffb5);fc=v>>23&1;}
SPILL;return;
L2c14a:;
{x0=65536;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=3932160;}
{x1=1835008;}
{{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x1=-4980736;}
if((fz<0)!=fv){a=((i64)x0<<32);}
{{i64 s=a;int n=16;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{int t1=S.pread(0xfffffd);x0=t1;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0)goto L128;
{int t1=lim(a);}
goto L2c13d;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2c166_1(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L2c166;
L128:;SPILL;return;
L2c166:;{int t1=X[0x2ed2c];a=(i64)(t1)<<32;}
{int t1=Y[0x8e1];fz=fe=a;fv=0;b=(i64)(t1)<<32;}
if(fz!=0)goto L128;
{fz=fe=b;fv=0;}
if(fz==0)goto L128;
{x1=855446;}
{}
{int v=S.pread(0xffffb5);fc=v>>1&1;}
{int v=S.pread(0xffffb5);fc=v>>2&1;}
{int v=S.pread(0xffffbf);fc=v>>9&1;}
{int v=S.pread(0xffffbf);fc=v>>10&1;}
{x0=65536;}
{int t1=x0;X[0x2ed2c]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.x0=x0;S.r0=r0;S.m0=m0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL x0=S.x0;r0=S.r0;m0=S.m0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2c179(State& S){
int x0=S.x0;u32 r0=S.r0;u32 m0=S.m0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc2c17b=0;
{r0=(237568)&0xffffff;}
lc2c17b=8;if(!lc2c17b)goto L2c180;
L2c17d:;{int t1=X[atx(r0)];x0=t1;}
{int v=x0;fc=v>>0&1;x0=sx(v|0x1);}
{int t1=x0;u32 t2=r0;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;} E2c17b:if(--lc2c17b>0)goto L2c17d;
L2c180:;SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.y0=y0;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.r6=r6;S.n0=n0;S.n6=n6;S.m0=m0;S.m1=m1;S.m2=m2;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;y0=S.y0;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;r6=S.r6;n0=S.n0;n6=S.n6;m0=S.m0;m1=S.m1;m2=S.m2;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2c181_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int y0=S.y0;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 r6=S.r6;u32 n0=S.n0;u32 n6=S.n6;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc2c200=0;
goto L2c181;
L2c02e:;SPILL;return;
L2c038:;{SPILL;f_2c03d(S);FILL;}
{int t1=lim(a);X[0x2c02c]=t1;}
{SPILL;return;}
L2c181:;{int t1=X[0x2c02c];x0=t1;}
{y0=1024;}
{a=((i64)y0*x0<<9);fv=0;fz=fe=a;}
{{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{{u64 q=((i64)y0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}

{int t1=lim(a);X[0x2ed2a]=t1;}
{int t1=lim(a);X[0x2ed2b]=t1;}
{SPILL;f_285a4_2(S);FILL;}
{SPILL;f_28459(S);FILL;}
{x0=-8388608;}
{int t1=x0;X[0x2ed2a]=t1;}
{m6=(127)&0xffffff;}
{n6=(2)&0xffffff;}
{SPILL;f_2c166_1(S);FILL;}
goto L2c1a9;
L2c19a:;{int t1=sx(m0);m6=(t1)&0xffffff;}
goto L2c038;
L2c1a9:;{S.ret=0x2c1ab;SPILL;f_2bb89_1(S);if(S.skip){S.skip=0;return;}FILL;}
{S.ret=0x2c1ac;SPILL;f_100_1(S);if(S.skip){S.skip=0;return;}FILL;}
{SPILL;f_280a9_1(S);FILL;}
{SPILL;f_28d7f_1(S);FILL;}
{SPILL;f_28e60_1(S);FILL;}
{S.ret=0x2c1b4;SPILL;f_29269_1(S);if(S.skip){S.skip=0;return;}FILL;}
{SPILL;f_2841e_1(S);FILL;}
{SPILL;f_dc5_1(S);FILL;}
{SPILL;f_282c1_1(S);FILL;}
{SPILL;f_1ad(S);FILL;}
{SPILL;f_2a7ac_1(S);FILL;}
{SPILL;f_2b6_1(S);FILL;}
{r2=(182720)&0xffffff;}
{int t1=sx(r2);Y[0x7]=t1;}
L2c1c0:;{int t1=Y[0x7];r2=(t1)&0xffffff;}

{int t1=sx(r2);a=(i64)(t1)<<32;}
{{u64 q=((i64)182736<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0)goto L2c246;
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2+1)&0xffffff;r1=(t2)&0xffffff;}
{SPILL;f_119(S);FILL;}
{int t1=sx(r2);Y[0x7]=t1;}
{int t1=X[0x2cac9];b=0;fz=fe=0;fv=0;a=(i64)(t1)<<32;}
{{u64 q=((i64)182987<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0){b=a;}
{u32 t1=r1;{u32&r=t1;r=(r+0x26)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)173706<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0){b=a;}

{int t1=lim(b);fz=fe=b;fv=0;X[0x2ccc8]=t1;}
if(fz==0)goto L2c1da;
{a=0;fz=fe=0;fv=0;r6=(2944)&0xffffff;}
for(int q=128;q>0;q--){{u32 t1=r6;i64 qt2=lim48(a,0);int t2=(int)(qt2>>24),t3=sx(qt2);r6=modu(r6,sx(1),0x7f);X[tox(t1)]=t2;X[toy(t1)]=t3;}}
L2c1da:;{r6=(2816)&0xffffff;}
{int t1=sx(r1);X[0x1]=t1;}
{int t1=sx(r4);Y[0x1]=t1;}
{SPILL;f_d54_1(S);FILL;}
{int t1=X[0x1];r1=(t1)&0xffffff;}
{int t1=Y[0x1];r4=(t1)&0xffffff;}
{SPILL;f_29731_1(S);FILL;}
{int t1=X[0x1];r1=(t1)&0xffffff;}
{int t1=Y[0x1];r4=(t1)&0xffffff;}
{SPILL;f_2c462_1(S);FILL;}
{x0=0;}
{int t1=x0;X[0x2df91]=t1;}
{u32 t1=r1;{u32&r=t1;r=(r-0x40)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{fz=fe=a;fv=0;x0=0;}
if(fz==0)goto L2c1c0;
{int t1=x0;u32 t2=r1;{u32&r=t2;r=(r-0x40)&0xffffff;}X[tox(t2)]=t1;}
{SPILL;f_d49_1(S);FILL;}
{int t1=X[0x1];r1=(t1)&0xffffff;}
{int t1=Y[0x1];r4=(t1)&0xffffff;}
{SPILL;f_29845_1(S);FILL;}
{u32 t1=r1;{u32&r=t1;r=(r-0x40)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{u32 t1=r1;{u32&r=t1;r=(r-0x3d)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{fz=fe=b;fv=0;}
if(fz!=0){a=b;}

{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r-0x40)&0xffffff;}X[tox(t2)]=t1;}
{int t1=X[0x1];r1=(t1)&0xffffff;}
{int t1=Y[0x1];r4=(t1)&0xffffff;}
{r0=(22)&0xffffff;}
{n0=(45)&0xffffff;}
{int t1=X[0x1];a=(i64)(t1)<<32;}
{int t1=X[0x2cc1a];y0=t1;}
lc2c200=y0&0xffffff;if(!lc2c200)goto L2c214;
L2c202:;{u32 t1=r0;{u32&r=t1;r=(r+0x1)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=lim(a);{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;r1=(t1)&0xffffff;}
if(fz!=0)goto L2c213;
{u32 t1=r0;{u32&r=t1;r=(r+0x1)&0xffffff;}int t2=X[aty(t1)];b=(i64)(t2)<<32;}
{fz=fe=b;fv=0;}
if((fz<0)!=fv)goto L2c213;
{int t1=lim(b);u32 t2=r1;{u32&r=t2;r=(r-0x40)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r0;{u32&r=t1;r=(r+0x0)&0xffffff;}int t2=X[atx(t1)];r5=(t2)&0xffffff;}
{int t1=sx(r0);X[0x3]=t1;}
{int t1=sx(r5);Y[0x3]=t1;}
goto L2c24d;
L2c20e:;{int t1=X[0x3];r0=(t1)&0xffffff;}
{n0=(45)&0xffffff;}
{int t1=X[0x1];a=(i64)(t1)<<32;}
{int t1=sx(r0);X[0x2ccc8]=t1;}
L2c213:;{r0=(r0+n0)&0xffffff;} E2c200:if(--lc2c200>0)goto L2c202;
L2c214:;{SPILL;f_2847a_1(S);FILL;}
{int t1=X[0x2ccc8];a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;r6=(2944)&0xffffff;}
if(fz!=0)goto L2c222;
{u32 t1=r1;{u32&r=t1;r=(r-0x13)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)196608<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0)goto L2c222;
{a=0;fz=fe=0;fv=0;}
for(int q=128;q>0;q--){{u32 t1=r6;i64 qt2=lim48(a,0);int t2=(int)(qt2>>24),t3=sx(qt2);r6=agu(r6,sx(1),m6);X[tox(t1)]=t2;X[toy(t1)]=t3;}}
L2c222:;{int t1=X[0x1];r1=(t1)&0xffffff;}
{int t1=Y[0x1];r4=(t1)&0xffffff;}
{SPILL;f_e26_2(S);FILL;}
{int t1=X[0x1];r1=(t1)&0xffffff;}
{int t1=Y[0x1];r4=(t1)&0xffffff;}
{SPILL;f_2b4c5_2(S);FILL;}
{int t1=X[0x1];r1=(t1)&0xffffff;}
{int t1=Y[0x1];r4=(t1)&0xffffff;}
{SPILL;f_2a988_2(S);FILL;}
{int t1=X[0x1];r1=(t1)&0xffffff;}
{int t1=Y[0x1];r4=(t1)&0xffffff;}
{SPILL;f_2a9e9_2(S);FILL;}
{int t1=X[0x1];r1=(t1)&0xffffff;}
{int t1=Y[0x1];r4=(t1)&0xffffff;}
{SPILL;f_2aa8b_2(S);FILL;}
{int t1=X[0x1];r1=(t1)&0xffffff;}
{int t1=Y[0x1];r4=(t1)&0xffffff;}
{SPILL;f_2ad20_2(S);FILL;}
{int t1=X[0x1];r1=(t1)&0xffffff;}
{int t1=Y[0x1];r4=(t1)&0xffffff;}
{SPILL;f_2af5a_2(S);FILL;}
{int t1=X[0x1];r1=(t1)&0xffffff;}
{int t1=Y[0x1];r4=(t1)&0xffffff;}
{SPILL;f_2a789_2(S);FILL;}
{int t1=X[0x1];r1=(t1)&0xffffff;}
{int t1=Y[0x1];r4=(t1)&0xffffff;}
{SPILL;f_2a725_1(S);FILL;}
goto L2c1c0;
L2c246:;{SPILL;f_2b0ba_1(S);FILL;}
{SPILL;f_29804_1(S);FILL;}
{S.ret=0x2c24b;SPILL;f_15d_1(S);if(S.skip){S.skip=0;return;}FILL;}
goto L2c19a;
L2c24d:;{SPILL;f_2842f_1(S);FILL;}
{int t1=X[0x1];r1=(t1)&0xffffff;}
{int t1=Y[0x1];r4=(t1)&0xffffff;}
{SPILL;f_e17_1(S);FILL;}
{SPILL;f_2c2b1_1(S);FILL;}
{int t1=X[0x3];r0=(t1)&0xffffff;}
{int t1=X[0x1];r1=(t1)&0xffffff;}
{int t1=Y[0x1];r4=(t1)&0xffffff;}
{SPILL;f_800_1(S);FILL;}
{int t1=X[0x1];r1=(t1)&0xffffff;}
{int t1=Y[0x1];r4=(t1)&0xffffff;}
{SPILL;f_29f1e_1(S);FILL;}
{int t1=Y[0x3];r0=(t1)&0xffffff;}
{int t1=X[0x1];r1=(t1)&0xffffff;}
{int t1=Y[0x1];r4=(t1)&0xffffff;}
{SPILL;f_d34_1(S);FILL;}
{int t1=X[0x1];r1=(t1)&0xffffff;}
{int t1=Y[0x1];r4=(t1)&0xffffff;}
{SPILL;f_29374_1(S);FILL;}
{SPILL;f_28466_1(S);FILL;}
{int t1=Y[0x3];r0=(t1)&0xffffff;}
{int t1=X[0x1];r1=(t1)&0xffffff;}
{int t1=Y[0x1];r4=(t1)&0xffffff;}
{SPILL;f_d4f_2(S);FILL;}
{u32 t1=r1;{u32&r=t1;r=(r+0x52)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{fz=fe=a;fv=0;}
if(fz!=0)goto L2c27d;
{int t1=X[0x3];r0=(t1)&0xffffff;}
{int t1=X[0x1];r1=(t1)&0xffffff;}
{int t1=Y[0x1];r4=(t1)&0xffffff;}
{S.ret=0x2c273;SPILL;f_3b8e2_2(S);if(S.skip){S.skip=0;return;}FILL;}
{int t1=Y[0x3];r0=(t1)&0xffffff;}
{int t1=X[0x1];r1=(t1)&0xffffff;}
{int t1=Y[0x1];r4=(t1)&0xffffff;}
{S.ret=0x2c278;SPILL;f_3b8b2_2(S);if(S.skip){S.skip=0;return;}FILL;}
{int t1=X[0x3];r0=(t1)&0xffffff;}
{int t1=X[0x1];r1=(t1)&0xffffff;}
{int t1=Y[0x1];r4=(t1)&0xffffff;}
{S.ret=0x2c27d;SPILL;f_3b935_2(S);if(S.skip){S.skip=0;return;}FILL;}
L2c27d:;{int t1=X[0x3];r0=(t1)&0xffffff;}
{int t1=X[0x1];r1=(t1)&0xffffff;}
{int t1=Y[0x1];r4=(t1)&0xffffff;}
{SPILL;f_3b800_2(S);FILL;}
{int t1=X[0x2cac6];a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;}
if(fz==0)goto L2c20e;
{SPILL;f_dcd_2(S);FILL;}
L2c287:;{int t1=lim(a);X[0x7]=t1;}
{SPILL;f_2c19d_2(S);FILL;}
{SPILL;f_2846c_2(S);FILL;}
{SPILL;f_2c2b1_2(S);FILL;}
{SPILL;f_de0_2(S);FILL;}
{int t1=Y[0x3];r0=(t1)&0xffffff;}
{int t1=X[0x1];r1=(t1)&0xffffff;}
{int t1=Y[0x1];r4=(t1)&0xffffff;}
{SPILL;f_d4f_2(S);FILL;}
{u32 t1=r1;{u32&r=t1;r=(r+0x52)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{fz=fe=a;fv=0;}
if(fz!=0)goto L2c2a5;
{int t1=X[0x3];r0=(t1)&0xffffff;}
{int t1=X[0x1];r1=(t1)&0xffffff;}
{int t1=Y[0x1];r4=(t1)&0xffffff;}
{S.ret=0x2c29b;SPILL;f_3b8e2_2(S);if(S.skip){S.skip=0;return;}FILL;}
{int t1=Y[0x3];r0=(t1)&0xffffff;}
{int t1=X[0x1];r1=(t1)&0xffffff;}
{int t1=Y[0x1];r4=(t1)&0xffffff;}
{S.ret=0x2c2a0;SPILL;f_3b8b2_2(S);if(S.skip){S.skip=0;return;}FILL;}
{int t1=X[0x3];r0=(t1)&0xffffff;}
{int t1=X[0x1];r1=(t1)&0xffffff;}
{int t1=Y[0x1];r4=(t1)&0xffffff;}
{S.ret=0x2c2a5;SPILL;f_3b935_2(S);if(S.skip){S.skip=0;return;}FILL;}
L2c2a5:;{int t1=X[0x3];r0=(t1)&0xffffff;}
{int t1=X[0x1];r1=(t1)&0xffffff;}
{int t1=Y[0x1];r4=(t1)&0xffffff;}
{SPILL;f_3b800_2(S);FILL;}
{int t1=X[0x7];a=(i64)(t1)<<32;}
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
if((fz!=0&&(fz<0)==fv))goto L2c287;
{r6=(2816)&0xffffff;}
{m6=(127)&0xffffff;}
goto L2c20e;
}
#undef SPILL
#undef FILL
}
