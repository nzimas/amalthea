// SPDX-License-Identifier: GPL-3.0-or-later
// The Biofield's synthesis program, partly translated from an instrument's DSP code. Written by a tool, never edited by hand.
#include "vault_biofield_core.hpp"
namespace biofield {
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r4=r4;S.n0=n0;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m6=m6;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r4=S.r4;n0=S.n0;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m6=S.m6;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_10b(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r4=S.r4;u32 n0=S.n0;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m6=S.m6;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc12c=0;int lc143=0;
{m0=(16777215)&0xffffff;}
{int t1=sx(m0);m1=(t1)&0xffffff;}
{int t1=sx(m0);m2=(t1)&0xffffff;}
{int t1=sx(m0);m3=(t1)&0xffffff;}
{int t1=sx(m0);m4=(t1)&0xffffff;}
{int t1=sx(m0);m5=(t1)&0xffffff;}
{int t1=sx(m0);m6=(t1)&0xffffff;}
{int t1=sx(m0);m7=(t1)&0xffffff;}
{b=0;fz=fe=0;fv=0;r0=(2256)&0xffffff;}
{int t1=sx(m1);a=(i64)(t1)<<32;}
for(int q=77;q>0;q--){{int t1=sx(a>>32);u32 t2=r0;r0=(r0+1)&0xffffff;Y[toy(t2)]=t1;}}
{r0=(2936)&0xffffff;}
for(int q=77;q>0;q--){{int t1=lim(b);u32 t2=r0;r0=(r0+1)&0xffffff;Y[toy(t2)]=t1;}}
;
;
;
;
;
{SPILL;f_44a(S);FILL;}
{r0=(56990)&0xffffff;}
{r1=(59029)&0xffffff;}
lc12c=1016;if(!lc12c)goto L130;
L12e:;{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;x0=t2;}
{int t1=x0;u32 t2=r1;r1=(r1-1)&0xffffff;X[tox(t2)]=t1;} E12c:if(--lc12c>0)goto L12e;
L130:;{;}
{;}
{SPILL;f_2ec3(S);FILL;}
;
{a=0;fz=fe=0;fv=0;r0=(2358)&0xffffff;}
{x0=6848;}
for(int q=x0&0xffffff;q>0;q--){{int t1=lim(a);u32 t2=r0;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;}}
{SPILL;f_28ca(S);FILL;}
{a=0;fz=fe=0;fv=0;y0=2358;}
{y1=0;}
{r4=(1826)&0xffffff;}
lc143=16;if(!lc143)goto L167;
L145:;{int t1=y0;a=((i64)y0<<32);X[0x3]=t1;}
{{u64 q=((i64)404<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{int t1=y1;X[0x2]=t1;}
{int t1=sx(a>>32);r0=(t1)&0xffffff;}
{x0=8323072;}
{int t1=x0;u32 t2=r0;r0=(r0+1)&0xffffff;a=0;fz=fe=0;fv=0;X[tox(t2)]=t1;}
{int t1=y0;r1=(t1)&0xffffff;}
for(int q=16;q>0;q--){{int t1=lim(a);u32 t2=r0;r0=(r0+1)&0xffffff;b=0;fz=fe=0;fv=0;X[tox(t2)]=t1;}}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+1)&0xffffff;a=(i64)(t2)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+1)&0xffffff;x0=t2;}
{int t1=sx(a>>32);u32 t2=r1;{u32&r=t2;r=(r+0x183)&0xffffff;}X[tox(t2)]=t1;}
{{u32 s=(a>>32)&0xffffff;int n=7;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;}
{int t1=sx(r4);set1(a,(int)(a>>32)|(x0));fz=sx(a>>32);fv=0;X[0x1]=t1;}
{int t1=sx(a>>32);u32 t2=r1;{u32&r=t2;r=(r+0x182)&0xffffff;}X[tox(t2)]=t1;}
{SPILL;f_274e(S);FILL;}
L159:;{bool c=(X[0x6]>>10&1)==0;if(c)goto L159;}
{SPILL;f_187a(S);FILL;}
{if((X[0x6]>>10&1)){SPILL;f_187a(S);FILL;}}
{int t1=X[0x3];a=(i64)(t1)<<32;}
{{u64 q=((i64)428<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{int t1=X[0x2];b=(i64)(t1)<<32;}
{{u64 q=((i64)1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{int t1=sx(a>>32);y0=t1;}
{int t1=sx(b>>32);y1=t1;}
{int t1=X[0x1];r4=(t1)&0xffffff;} E143:if(--lc143>0)goto L145;
L167:;{y1=768;}
{y0=6400;}
{r0=(369)&0xffffff;}
{SPILL;S.flash(0x210,0);FILL;}
L16f:;{bool c=(X[0x6]>>10&1)==0;if(c)goto L16f;}
{int t1=X[0x280a];b=(i64)(t1)<<32;}
{int v=X[0x6];fc=v>>10&1;X[0x6]=sx(v&~0x400);}
{{u64 q=((i64)76<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if(fz!=0)goto L178;
{int v=X[0x7];fc=v>>0&1;X[0x7]=sx(v|0x1);}
L178:;{int t1=X[0x280e];b=(i64)(t1)<<32;}
{{u64 q=((i64)77<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if(fz!=0)goto L17e;
{int v=X[0x7];fc=v>>1&1;X[0x7]=sx(v|0x2);}
L17e:;{n0=(32)&0xffffff;}
{r0=(67)&0xffffff;}
{a=(i64)(1344)<<32;}
{int t1=sx(n0);b=0;fz=fe=0;fv=0;y1=t1;}
for(int q=25;q>0;q--){{int t1=sx(a>>32);u32 t2=r0;r0=(r0+n0)&0xffffff;{u64 q=((i64)y1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}}
{SPILL;f_1bf4(S);FILL;}
{a=0;fz=fe=0;fv=0;x1=4128768;}
{set1(a,~(int)(a>>32));fz=sx(a>>32);fv=0;x0=861144;}
{}
{}
{x1=4130816;}
{}
{}
{r1=(62720)&0xffffff;}
for(int q=256;q>0;q--){{int t1=sx(a>>32);u32 t2=r1;r1=(r1+1)&0xffffff;X[tox(t2)]=t1;}}
{SPILL;f_2efa(S);FILL;}
{SPILL;f_c53(S);FILL;}
{SPILL;f_c5d(S);FILL;}
{SPILL;f_2407(S);FILL;}
{int t1=X[0x5];b=0;fz=fe=0;fv=0;x0=t1;} SPILL;return;
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r4=r4;S.r5=r5;S.n1=n1;S.n4=n4;S.m0=m0;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r4=S.r4;r5=S.r5;n1=S.n1;n4=S.n4;m0=S.m0;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_19d(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r4=S.r4;u32 r5=S.r5;u32 n1=S.n1;u32 n4=S.n4;u32 m0=S.m0;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc202=0;int lc222=0;
goto L19d;
L198:;{SPILL;f_c53(S);FILL;}
{SPILL;f_c5d(S);FILL;}
{SPILL;f_2407(S);FILL;}
{int t1=X[0x5];b=0;fz=fe=0;fv=0;x0=t1;} SPILL;return;
L19d:;{int t1=S.pread(0xffffef);a=(i64)(t1)<<32;}
{set1(a,(int)(a>>32)&(32));fz=sx(a>>32);fv=0;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0)goto L198;
{int t1=sx(a>>32);X[0x5]=t1;}
{b=0;fz=fe=0;fv=0;r0=(1568)&0xffffff;}
{r1=(1632)&0xffffff;}
{int t1=X[0x5];n1=(t1)&0xffffff;}
;
{SPILL;f_27b(S);FILL;}
{if((X[0x6]>>10&1)){SPILL;f_187a(S);FILL;}}
;
{int t1=X[0x2c];a=(i64)(t1)<<32;}
{int t1=X[0x3a];fz=fe=a;fv=0;b=(i64)(t1)<<32;}
if(fz==0)goto L1b5;
{{u64 q=((i64)1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{int t1=sx(a>>32);X[0x2c]=t1;}
{if((sx(a>>32)>>5&1)){SPILL;f_1aa4(S);FILL;}}
L1b5:;{fz=fe=b;fv=0;set1(a,1);}
if(fz==0)goto L1bb;
{{u64 q=((i64)1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{int t1=sx(b>>32);X[0x3a]=t1;}
{if((sx(b>>32)>>6&1)){SPILL;f_2766(S);FILL;}}
L1bb:;{int t1=X[0x6a4];r5=(t1)&0xffffff;}
{a=0;fz=fe=0;fv=0;r0=(1440)&0xffffff;}
{r4=(1264)&0xffffff;}
{SPILL;S.call(r5,0);FILL;}
{if((X[0x6]>>12&1)){SPILL;f_26e2(S);FILL;}}
{r5=(1440)&0xffffff;}
{int t1=X[0x6a0];y0=t1;}
{int t1=X[0x6a1];y1=t1;}
{int v=X[0x6];fc=v>>6&1;X[0x6]=sx(v|0x40);}
{SPILL;f_251(S);FILL;}
{int v=X[0x6];fc=v>>6&1;X[0x6]=sx(v&~0x40);}
{bool c=(X[0x6]>>18&1)==0;if(c)goto L20a;}
{int t1=X[0x6ae];r5=(t1)&0xffffff;}
{a=0;fz=fe=0;fv=0;r0=(1472)&0xffffff;}
{r4=(1280)&0xffffff;}
{SPILL;S.call(r5,0);FILL;}
{r5=(1472)&0xffffff;}
{int t1=X[0x6aa];y0=t1;}
{int t1=X[0x6ab];y1=t1;}
{SPILL;f_251(S);FILL;}
{int t1=X[0x6b8];r5=(t1)&0xffffff;}
{a=0;fz=fe=0;fv=0;r0=(1504)&0xffffff;}
{r4=(1296)&0xffffff;}
{SPILL;S.call(r5,0);FILL;}
{r5=(1504)&0xffffff;}
{int t1=X[0x6b4];y0=t1;}
{int t1=X[0x6b5];y1=t1;}
{SPILL;f_251(S);FILL;}
{int t1=X[0x6c2];r5=(t1)&0xffffff;}
{a=0;fz=fe=0;fv=0;r0=(1536)&0xffffff;}
{r4=(1312)&0xffffff;}
{SPILL;S.call(r5,0);FILL;}
{r5=(1536)&0xffffff;}
{int t1=X[0x6be];y0=t1;}
{int t1=X[0x6bf];y1=t1;}
{SPILL;f_251(S);FILL;}
{r4=(1600)&0xffffff;}
{r0=(2208)&0xffffff;}
{int t1=sx(r4);r5=(t1)&0xffffff;}
{y1=0;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=Y[aty(r0)];r4=(r4+1)&0xffffff;a=(i64)(t2)<<32;y0=t3;}
{int t1=y1;u32 t2=r0;r0=(r0+1)&0xffffff;{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=Y[aty(r0)];r4=(r4+1)&0xffffff;b=(i64)(t2)<<32;y0=t3;}
lc202=15;if(!lc202)goto L208;
L204:;{int t1=lim(a);u32 t2=r5;int t3=y1;u32 t4=r0;r5=(r5+1)&0xffffff;r0=(r0+1)&0xffffff;{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=Y[aty(r0)];r4=(r4+1)&0xffffff;a=(i64)(t2)<<32;y0=t3;}
{int t1=lim(b);u32 t2=r5;int t3=y1;u32 t4=r0;r5=(r5+1)&0xffffff;r0=(r0+1)&0xffffff;{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=Y[aty(r0)];r4=(r4+1)&0xffffff;b=(i64)(t2)<<32;y0=t3;} E202:if(--lc202>0)goto L204;
L208:;{int t1=lim(a);u32 t2=r5;int t3=y1;r5=(r5+1)&0xffffff;{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;X[tox(t2)]=t1;Y[toy(r0)]=t3;}
{int t1=lim(b);X[tox(r5)]=t1;}
L20a:;{int t1=X[0x6cc];r5=(t1)&0xffffff;}
{a=0;fz=fe=0;fv=0;r0=(1600)&0xffffff;}
{r4=(1328)&0xffffff;}
{SPILL;S.call(r5,0);FILL;}
{if((X[0x7]>>21&1)){SPILL;f_2e2a(S);FILL;}}
{bool c=(X[0x6]>>9&1);if(c)goto L21b;}
{if((X[0x35]>>23&1)){SPILL;f_26cd(S);FILL;}}
{int t1=X[0x6];a=(i64)(t1)<<32;}
{{u32 s=(a>>32)&0xffffff;int n=20;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;}
if(fz!=0){SPILL;f_1fc3(S);FILL;}
L21b:;{int t1=X[0x12];r0=(t1)&0xffffff;}
{n4=(2)&0xffffff;}
{r4=(1568)&0xffffff;}
{int t1=sx(r0);r1=(t1)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=(r4+1)&0xffffff;r0=(r0+1)&0xffffff;b=(i64)(t2)<<32;y0=t4;}
{{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x1=0;}
lc222=16;if(!lc222)goto L228;
L224:;{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r0=(r0+1)&0xffffff;a=(i64)(t2)<<32;y0=t4;}
{int t1=lim(b);u32 t2=r4;r4=(r4+n4)&0xffffff;{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;X[tox(t2)]=t1;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r0=(r0+1)&0xffffff;b=(i64)(t2)<<32;y0=t4;}
{int t1=lim(a);u32 t2=r4;r4=(r4+n4)&0xffffff;{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;X[tox(t2)]=t1;} E222:if(--lc222>0)goto L224;
L228:;{if((X[0x1c]>>23&1)){SPILL;f_1e56(S);FILL;}}
{SPILL;f_1cc1(S);FILL;}
{SPILL;f_436(S);FILL;}
{int t1=X[0x11];set1(a,t1);}
{{u32 s=(a>>32)&0xffffff;int n=1;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;y1=-8126464;}
if(fc){i64 z=fz,e=fe;int v=fv,c=fc;set1(a,(int)(a>>32)^(y1));fz=sx(a>>32);fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=X[0x4];b=(i64)(t1)<<32;}
{{u64 q=((i64)4096<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{int t1=sx(a>>32);X[0x11]=t1;}
{int t1=sx(b>>32);X[0x4]=t1;}
{int t1=X[0x1e];b=0;fz=fe=0;fv=0;a=(i64)(t1)<<32;}
{{u64 q=((i64)18432<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{int t1=X[0x1d];y0=t1;}
{int t1=X[0x19];{u64 q=((i64)y0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x0=t1;}
if((fz<0)!=fv)goto L23d;
{{u64 q=((i64)y0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;b=(i64)(-8388608)<<32;}
{int v=X[0x7];fc=v>>23&1;X[0x7]=sx(v&~0x800000);}
L23d:;{int t1=sx(b>>32);b=((i64)x0<<32);X[0x1c]=t1;}
{{u64 q=((i64)1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=lim(a);X[0x1e]=t1;}
{int t1=sx(b>>32);X[0x19]=t1;}
if(fz==0){SPILL;f_28f2(S);FILL;}
{bool c=(X[0x6]>>7&1)==0;if(c)goto L198;}
{int t1=X[0x15];r0=(t1)&0xffffff;}
{int t1=X[0x16];b=0;fz=fe=0;fv=0;x0=t1;}
{a=((i64)x0<<32);y0=8257536;}
{int t1=X[atx(r0)];fv=__builtin_sub_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t1;}
{fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;a=rnd(a,0);fz=fe=a;set1(b,250);}
{int t1=lim(a);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;X[tox(r0)]=t1;}
{{u64 q=mag(b),p=mag(a);fc=q>p;fz=fe=(i64)(p-q);}fv=0;}
if((fz!=0&&(fz<0)==fv))goto L198;
{int v=X[0x6];fc=v>>7&1;X[0x6]=sx(v&~0x80);}
{int t1=x0;X[tox(r0)]=t1;}
goto L198;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r4=r4;S.r5=r5;S.n1=n1;S.n4=n4;S.m0=m0;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r4=S.r4;r5=S.r5;n1=S.n1;n4=S.n4;m0=S.m0;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_1a0(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r4=S.r4;u32 r5=S.r5;u32 n1=S.n1;u32 n4=S.n4;u32 m0=S.m0;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc202=0;int lc222=0;
goto L1a0;
L198:;{SPILL;f_c53(S);FILL;}
{SPILL;f_c5d(S);FILL;}
{SPILL;f_2407(S);FILL;}
{int t1=X[0x5];b=0;fz=fe=0;fv=0;x0=t1;} SPILL;return;
SPILL;return;
L1a0:;if(fz==0)goto L198;
{int t1=sx(a>>32);X[0x5]=t1;}
{b=0;fz=fe=0;fv=0;r0=(1568)&0xffffff;}
{r1=(1632)&0xffffff;}
{int t1=X[0x5];n1=(t1)&0xffffff;}
;
{SPILL;f_27b(S);FILL;}
{if((X[0x6]>>10&1)){SPILL;f_187a(S);FILL;}}
;
{int t1=X[0x2c];a=(i64)(t1)<<32;}
{int t1=X[0x3a];fz=fe=a;fv=0;b=(i64)(t1)<<32;}
if(fz==0)goto L1b5;
{{u64 q=((i64)1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{int t1=sx(a>>32);X[0x2c]=t1;}
{if((sx(a>>32)>>5&1)){SPILL;f_1aa4(S);FILL;}}
L1b5:;{fz=fe=b;fv=0;set1(a,1);}
if(fz==0)goto L1bb;
{{u64 q=((i64)1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{int t1=sx(b>>32);X[0x3a]=t1;}
{if((sx(b>>32)>>6&1)){SPILL;f_2766(S);FILL;}}
L1bb:;{int t1=X[0x6a4];r5=(t1)&0xffffff;}
{a=0;fz=fe=0;fv=0;r0=(1440)&0xffffff;}
{r4=(1264)&0xffffff;}
{SPILL;S.call(r5,0);FILL;}
{if((X[0x6]>>12&1)){SPILL;f_26e2(S);FILL;}}
{r5=(1440)&0xffffff;}
{int t1=X[0x6a0];y0=t1;}
{int t1=X[0x6a1];y1=t1;}
{int v=X[0x6];fc=v>>6&1;X[0x6]=sx(v|0x40);}
{SPILL;f_251(S);FILL;}
{int v=X[0x6];fc=v>>6&1;X[0x6]=sx(v&~0x40);}
{bool c=(X[0x6]>>18&1)==0;if(c)goto L20a;}
{int t1=X[0x6ae];r5=(t1)&0xffffff;}
{a=0;fz=fe=0;fv=0;r0=(1472)&0xffffff;}
{r4=(1280)&0xffffff;}
{SPILL;S.call(r5,0);FILL;}
{r5=(1472)&0xffffff;}
{int t1=X[0x6aa];y0=t1;}
{int t1=X[0x6ab];y1=t1;}
{SPILL;f_251(S);FILL;}
{int t1=X[0x6b8];r5=(t1)&0xffffff;}
{a=0;fz=fe=0;fv=0;r0=(1504)&0xffffff;}
{r4=(1296)&0xffffff;}
{SPILL;S.call(r5,0);FILL;}
{r5=(1504)&0xffffff;}
{int t1=X[0x6b4];y0=t1;}
{int t1=X[0x6b5];y1=t1;}
{SPILL;f_251(S);FILL;}
{int t1=X[0x6c2];r5=(t1)&0xffffff;}
{a=0;fz=fe=0;fv=0;r0=(1536)&0xffffff;}
{r4=(1312)&0xffffff;}
{SPILL;S.call(r5,0);FILL;}
{r5=(1536)&0xffffff;}
{int t1=X[0x6be];y0=t1;}
{int t1=X[0x6bf];y1=t1;}
{SPILL;f_251(S);FILL;}
{r4=(1600)&0xffffff;}
{r0=(2208)&0xffffff;}
{int t1=sx(r4);r5=(t1)&0xffffff;}
{y1=0;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=Y[aty(r0)];r4=(r4+1)&0xffffff;a=(i64)(t2)<<32;y0=t3;}
{int t1=y1;u32 t2=r0;r0=(r0+1)&0xffffff;{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=Y[aty(r0)];r4=(r4+1)&0xffffff;b=(i64)(t2)<<32;y0=t3;}
lc202=15;if(!lc202)goto L208;
L204:;{int t1=lim(a);u32 t2=r5;int t3=y1;u32 t4=r0;r5=(r5+1)&0xffffff;r0=(r0+1)&0xffffff;{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=Y[aty(r0)];r4=(r4+1)&0xffffff;a=(i64)(t2)<<32;y0=t3;}
{int t1=lim(b);u32 t2=r5;int t3=y1;u32 t4=r0;r5=(r5+1)&0xffffff;r0=(r0+1)&0xffffff;{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=Y[aty(r0)];r4=(r4+1)&0xffffff;b=(i64)(t2)<<32;y0=t3;} E202:if(--lc202>0)goto L204;
L208:;{int t1=lim(a);u32 t2=r5;int t3=y1;r5=(r5+1)&0xffffff;{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;X[tox(t2)]=t1;Y[toy(r0)]=t3;}
{int t1=lim(b);X[tox(r5)]=t1;}
L20a:;{int t1=X[0x6cc];r5=(t1)&0xffffff;}
{a=0;fz=fe=0;fv=0;r0=(1600)&0xffffff;}
{r4=(1328)&0xffffff;}
{SPILL;S.call(r5,0);FILL;}
{if((X[0x7]>>21&1)){SPILL;f_2e2a(S);FILL;}}
{bool c=(X[0x6]>>9&1);if(c)goto L21b;}
{if((X[0x35]>>23&1)){SPILL;f_26cd(S);FILL;}}
{int t1=X[0x6];a=(i64)(t1)<<32;}
{{u32 s=(a>>32)&0xffffff;int n=20;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;}
if(fz!=0){SPILL;f_1fc3(S);FILL;}
L21b:;{int t1=X[0x12];r0=(t1)&0xffffff;}
{n4=(2)&0xffffff;}
{r4=(1568)&0xffffff;}
{int t1=sx(r0);r1=(t1)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=(r4+1)&0xffffff;r0=(r0+1)&0xffffff;b=(i64)(t2)<<32;y0=t4;}
{{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x1=0;}
lc222=16;if(!lc222)goto L228;
L224:;{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r0=(r0+1)&0xffffff;a=(i64)(t2)<<32;y0=t4;}
{int t1=lim(b);u32 t2=r4;r4=(r4+n4)&0xffffff;{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;X[tox(t2)]=t1;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r0=(r0+1)&0xffffff;b=(i64)(t2)<<32;y0=t4;}
{int t1=lim(a);u32 t2=r4;r4=(r4+n4)&0xffffff;{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;X[tox(t2)]=t1;} E222:if(--lc222>0)goto L224;
L228:;{if((X[0x1c]>>23&1)){SPILL;f_1e56(S);FILL;}}
{SPILL;f_1cc1(S);FILL;}
{SPILL;f_436(S);FILL;}
{int t1=X[0x11];set1(a,t1);}
{{u32 s=(a>>32)&0xffffff;int n=1;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;y1=-8126464;}
if(fc){i64 z=fz,e=fe;int v=fv,c=fc;set1(a,(int)(a>>32)^(y1));fz=sx(a>>32);fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=X[0x4];b=(i64)(t1)<<32;}
{{u64 q=((i64)4096<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{int t1=sx(a>>32);X[0x11]=t1;}
{int t1=sx(b>>32);X[0x4]=t1;}
{int t1=X[0x1e];b=0;fz=fe=0;fv=0;a=(i64)(t1)<<32;}
{{u64 q=((i64)18432<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{int t1=X[0x1d];y0=t1;}
{int t1=X[0x19];{u64 q=((i64)y0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x0=t1;}
if((fz<0)!=fv)goto L23d;
{{u64 q=((i64)y0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;b=(i64)(-8388608)<<32;}
{int v=X[0x7];fc=v>>23&1;X[0x7]=sx(v&~0x800000);}
L23d:;{int t1=sx(b>>32);b=((i64)x0<<32);X[0x1c]=t1;}
{{u64 q=((i64)1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=lim(a);X[0x1e]=t1;}
{int t1=sx(b>>32);X[0x19]=t1;}
if(fz==0){SPILL;f_28f2(S);FILL;}
{bool c=(X[0x6]>>7&1)==0;if(c)goto L198;}
{int t1=X[0x15];r0=(t1)&0xffffff;}
{int t1=X[0x16];b=0;fz=fe=0;fv=0;x0=t1;}
{a=((i64)x0<<32);y0=8257536;}
{int t1=X[atx(r0)];fv=__builtin_sub_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t1;}
{fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;a=rnd(a,0);fz=fe=a;set1(b,250);}
{int t1=lim(a);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;X[tox(r0)]=t1;}
{{u64 q=mag(b),p=mag(a);fc=q>p;fz=fe=(i64)(p-q);}fv=0;}
if((fz!=0&&(fz<0)==fv))goto L198;
{int v=X[0x6];fc=v>>7&1;X[0x6]=sx(v&~0x80);}
{int t1=x0;X[tox(r0)]=t1;}
goto L198;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r4=r4;S.r5=r5;S.n4=n4;S.m0=m0;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r4=S.r4;r5=S.r5;n4=S.n4;m0=S.m0;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_1ac(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r4=S.r4;u32 r5=S.r5;u32 n4=S.n4;u32 m0=S.m0;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc202=0;int lc222=0;
goto L1ac;
L198:;{SPILL;f_c53(S);FILL;}
{SPILL;f_c5d(S);FILL;}
{SPILL;f_2407(S);FILL;}
{int t1=X[0x5];b=0;fz=fe=0;fv=0;x0=t1;} SPILL;return;
SPILL;return;
L1ac:;;
{int t1=X[0x2c];a=(i64)(t1)<<32;}
{int t1=X[0x3a];fz=fe=a;fv=0;b=(i64)(t1)<<32;}
if(fz==0)goto L1b5;
{{u64 q=((i64)1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{int t1=sx(a>>32);X[0x2c]=t1;}
{if((sx(a>>32)>>5&1)){SPILL;f_1aa4(S);FILL;}}
L1b5:;{fz=fe=b;fv=0;set1(a,1);}
if(fz==0)goto L1bb;
{{u64 q=((i64)1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{int t1=sx(b>>32);X[0x3a]=t1;}
{if((sx(b>>32)>>6&1)){SPILL;f_2766(S);FILL;}}
L1bb:;{int t1=X[0x6a4];r5=(t1)&0xffffff;}
{a=0;fz=fe=0;fv=0;r0=(1440)&0xffffff;}
{r4=(1264)&0xffffff;}
{SPILL;S.call(r5,0);FILL;}
{if((X[0x6]>>12&1)){SPILL;f_26e2(S);FILL;}}
{r5=(1440)&0xffffff;}
{int t1=X[0x6a0];y0=t1;}
{int t1=X[0x6a1];y1=t1;}
{int v=X[0x6];fc=v>>6&1;X[0x6]=sx(v|0x40);}
{SPILL;f_251(S);FILL;}
{int v=X[0x6];fc=v>>6&1;X[0x6]=sx(v&~0x40);}
{bool c=(X[0x6]>>18&1)==0;if(c)goto L20a;}
{int t1=X[0x6ae];r5=(t1)&0xffffff;}
{a=0;fz=fe=0;fv=0;r0=(1472)&0xffffff;}
{r4=(1280)&0xffffff;}
{SPILL;S.call(r5,0);FILL;}
{r5=(1472)&0xffffff;}
{int t1=X[0x6aa];y0=t1;}
{int t1=X[0x6ab];y1=t1;}
{SPILL;f_251(S);FILL;}
{int t1=X[0x6b8];r5=(t1)&0xffffff;}
{a=0;fz=fe=0;fv=0;r0=(1504)&0xffffff;}
{r4=(1296)&0xffffff;}
{SPILL;S.call(r5,0);FILL;}
{r5=(1504)&0xffffff;}
{int t1=X[0x6b4];y0=t1;}
{int t1=X[0x6b5];y1=t1;}
{SPILL;f_251(S);FILL;}
{int t1=X[0x6c2];r5=(t1)&0xffffff;}
{a=0;fz=fe=0;fv=0;r0=(1536)&0xffffff;}
{r4=(1312)&0xffffff;}
{SPILL;S.call(r5,0);FILL;}
{r5=(1536)&0xffffff;}
{int t1=X[0x6be];y0=t1;}
{int t1=X[0x6bf];y1=t1;}
{SPILL;f_251(S);FILL;}
{r4=(1600)&0xffffff;}
{r0=(2208)&0xffffff;}
{int t1=sx(r4);r5=(t1)&0xffffff;}
{y1=0;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=Y[aty(r0)];r4=(r4+1)&0xffffff;a=(i64)(t2)<<32;y0=t3;}
{int t1=y1;u32 t2=r0;r0=(r0+1)&0xffffff;{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=Y[aty(r0)];r4=(r4+1)&0xffffff;b=(i64)(t2)<<32;y0=t3;}
lc202=15;if(!lc202)goto L208;
L204:;{int t1=lim(a);u32 t2=r5;int t3=y1;u32 t4=r0;r5=(r5+1)&0xffffff;r0=(r0+1)&0xffffff;{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=Y[aty(r0)];r4=(r4+1)&0xffffff;a=(i64)(t2)<<32;y0=t3;}
{int t1=lim(b);u32 t2=r5;int t3=y1;u32 t4=r0;r5=(r5+1)&0xffffff;r0=(r0+1)&0xffffff;{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=Y[aty(r0)];r4=(r4+1)&0xffffff;b=(i64)(t2)<<32;y0=t3;} E202:if(--lc202>0)goto L204;
L208:;{int t1=lim(a);u32 t2=r5;int t3=y1;r5=(r5+1)&0xffffff;{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;X[tox(t2)]=t1;Y[toy(r0)]=t3;}
{int t1=lim(b);X[tox(r5)]=t1;}
L20a:;{int t1=X[0x6cc];r5=(t1)&0xffffff;}
{a=0;fz=fe=0;fv=0;r0=(1600)&0xffffff;}
{r4=(1328)&0xffffff;}
{SPILL;S.call(r5,0);FILL;}
{if((X[0x7]>>21&1)){SPILL;f_2e2a(S);FILL;}}
{bool c=(X[0x6]>>9&1);if(c)goto L21b;}
{if((X[0x35]>>23&1)){SPILL;f_26cd(S);FILL;}}
{int t1=X[0x6];a=(i64)(t1)<<32;}
{{u32 s=(a>>32)&0xffffff;int n=20;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;}
if(fz!=0){SPILL;f_1fc3(S);FILL;}
L21b:;{int t1=X[0x12];r0=(t1)&0xffffff;}
{n4=(2)&0xffffff;}
{r4=(1568)&0xffffff;}
{int t1=sx(r0);r1=(t1)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=(r4+1)&0xffffff;r0=(r0+1)&0xffffff;b=(i64)(t2)<<32;y0=t4;}
{{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x1=0;}
lc222=16;if(!lc222)goto L228;
L224:;{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r0=(r0+1)&0xffffff;a=(i64)(t2)<<32;y0=t4;}
{int t1=lim(b);u32 t2=r4;r4=(r4+n4)&0xffffff;{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;X[tox(t2)]=t1;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r0=(r0+1)&0xffffff;b=(i64)(t2)<<32;y0=t4;}
{int t1=lim(a);u32 t2=r4;r4=(r4+n4)&0xffffff;{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;X[tox(t2)]=t1;} E222:if(--lc222>0)goto L224;
L228:;{if((X[0x1c]>>23&1)){SPILL;f_1e56(S);FILL;}}
{SPILL;f_1cc1(S);FILL;}
{SPILL;f_436(S);FILL;}
{int t1=X[0x11];set1(a,t1);}
{{u32 s=(a>>32)&0xffffff;int n=1;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;y1=-8126464;}
if(fc){i64 z=fz,e=fe;int v=fv,c=fc;set1(a,(int)(a>>32)^(y1));fz=sx(a>>32);fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=X[0x4];b=(i64)(t1)<<32;}
{{u64 q=((i64)4096<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{int t1=sx(a>>32);X[0x11]=t1;}
{int t1=sx(b>>32);X[0x4]=t1;}
{int t1=X[0x1e];b=0;fz=fe=0;fv=0;a=(i64)(t1)<<32;}
{{u64 q=((i64)18432<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{int t1=X[0x1d];y0=t1;}
{int t1=X[0x19];{u64 q=((i64)y0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x0=t1;}
if((fz<0)!=fv)goto L23d;
{{u64 q=((i64)y0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;b=(i64)(-8388608)<<32;}
{int v=X[0x7];fc=v>>23&1;X[0x7]=sx(v&~0x800000);}
L23d:;{int t1=sx(b>>32);b=((i64)x0<<32);X[0x1c]=t1;}
{{u64 q=((i64)1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=lim(a);X[0x1e]=t1;}
{int t1=sx(b>>32);X[0x19]=t1;}
if(fz==0){SPILL;f_28f2(S);FILL;}
{bool c=(X[0x6]>>7&1)==0;if(c)goto L198;}
{int t1=X[0x15];r0=(t1)&0xffffff;}
{int t1=X[0x16];b=0;fz=fe=0;fv=0;x0=t1;}
{a=((i64)x0<<32);y0=8257536;}
{int t1=X[atx(r0)];fv=__builtin_sub_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t1;}
{fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;a=rnd(a,0);fz=fe=a;set1(b,250);}
{int t1=lim(a);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;X[tox(r0)]=t1;}
{{u64 q=mag(b),p=mag(a);fc=q>p;fz=fe=(i64)(p-q);}fv=0;}
if((fz!=0&&(fz<0)==fv))goto L198;
{int v=X[0x6];fc=v>>7&1;X[0x6]=sx(v&~0x80);}
{int t1=x0;X[tox(r0)]=t1;}
goto L198;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r4=r4;S.r5=r5;S.n4=n4;S.m0=m0;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r4=S.r4;r5=S.r5;n4=S.n4;m0=S.m0;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_1f4(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r4=S.r4;u32 r5=S.r5;u32 n4=S.n4;u32 m0=S.m0;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc202=0;int lc222=0;
goto L1f4;
L198:;{SPILL;f_c53(S);FILL;}
{SPILL;f_c5d(S);FILL;}
{SPILL;f_2407(S);FILL;}
{int t1=X[0x5];b=0;fz=fe=0;fv=0;x0=t1;} SPILL;return;
SPILL;return;
L1f4:;{int t1=X[0x6be];y0=t1;}
{int t1=X[0x6bf];y1=t1;}
{SPILL;f_251(S);FILL;}
{r4=(1600)&0xffffff;}
{r0=(2208)&0xffffff;}
{int t1=sx(r4);r5=(t1)&0xffffff;}
{y1=0;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=Y[aty(r0)];r4=(r4+1)&0xffffff;a=(i64)(t2)<<32;y0=t3;}
{int t1=y1;u32 t2=r0;r0=(r0+1)&0xffffff;{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=Y[aty(r0)];r4=(r4+1)&0xffffff;b=(i64)(t2)<<32;y0=t3;}
lc202=15;if(!lc202)goto L208;
L204:;{int t1=lim(a);u32 t2=r5;int t3=y1;u32 t4=r0;r5=(r5+1)&0xffffff;r0=(r0+1)&0xffffff;{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=Y[aty(r0)];r4=(r4+1)&0xffffff;a=(i64)(t2)<<32;y0=t3;}
{int t1=lim(b);u32 t2=r5;int t3=y1;u32 t4=r0;r5=(r5+1)&0xffffff;r0=(r0+1)&0xffffff;{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=Y[aty(r0)];r4=(r4+1)&0xffffff;b=(i64)(t2)<<32;y0=t3;} E202:if(--lc202>0)goto L204;
L208:;{int t1=lim(a);u32 t2=r5;int t3=y1;r5=(r5+1)&0xffffff;{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;X[tox(t2)]=t1;Y[toy(r0)]=t3;}
{int t1=lim(b);X[tox(r5)]=t1;}
{int t1=X[0x6cc];r5=(t1)&0xffffff;}
{a=0;fz=fe=0;fv=0;r0=(1600)&0xffffff;}
{r4=(1328)&0xffffff;}
{SPILL;S.call(r5,0);FILL;}
{if((X[0x7]>>21&1)){SPILL;f_2e2a(S);FILL;}}
{bool c=(X[0x6]>>9&1);if(c)goto L21b;}
{if((X[0x35]>>23&1)){SPILL;f_26cd(S);FILL;}}
{int t1=X[0x6];a=(i64)(t1)<<32;}
{{u32 s=(a>>32)&0xffffff;int n=20;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;}
if(fz!=0){SPILL;f_1fc3(S);FILL;}
L21b:;{int t1=X[0x12];r0=(t1)&0xffffff;}
{n4=(2)&0xffffff;}
{r4=(1568)&0xffffff;}
{int t1=sx(r0);r1=(t1)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=(r4+1)&0xffffff;r0=(r0+1)&0xffffff;b=(i64)(t2)<<32;y0=t4;}
{{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x1=0;}
lc222=16;if(!lc222)goto L228;
L224:;{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r0=(r0+1)&0xffffff;a=(i64)(t2)<<32;y0=t4;}
{int t1=lim(b);u32 t2=r4;r4=(r4+n4)&0xffffff;{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;X[tox(t2)]=t1;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r0=(r0+1)&0xffffff;b=(i64)(t2)<<32;y0=t4;}
{int t1=lim(a);u32 t2=r4;r4=(r4+n4)&0xffffff;{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;X[tox(t2)]=t1;} E222:if(--lc222>0)goto L224;
L228:;{if((X[0x1c]>>23&1)){SPILL;f_1e56(S);FILL;}}
{SPILL;f_1cc1(S);FILL;}
{SPILL;f_436(S);FILL;}
{int t1=X[0x11];set1(a,t1);}
{{u32 s=(a>>32)&0xffffff;int n=1;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;y1=-8126464;}
if(fc){i64 z=fz,e=fe;int v=fv,c=fc;set1(a,(int)(a>>32)^(y1));fz=sx(a>>32);fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=X[0x4];b=(i64)(t1)<<32;}
{{u64 q=((i64)4096<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{int t1=sx(a>>32);X[0x11]=t1;}
{int t1=sx(b>>32);X[0x4]=t1;}
{int t1=X[0x1e];b=0;fz=fe=0;fv=0;a=(i64)(t1)<<32;}
{{u64 q=((i64)18432<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{int t1=X[0x1d];y0=t1;}
{int t1=X[0x19];{u64 q=((i64)y0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x0=t1;}
if((fz<0)!=fv)goto L23d;
{{u64 q=((i64)y0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;b=(i64)(-8388608)<<32;}
{int v=X[0x7];fc=v>>23&1;X[0x7]=sx(v&~0x800000);}
L23d:;{int t1=sx(b>>32);b=((i64)x0<<32);X[0x1c]=t1;}
{{u64 q=((i64)1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=lim(a);X[0x1e]=t1;}
{int t1=sx(b>>32);X[0x19]=t1;}
if(fz==0){SPILL;f_28f2(S);FILL;}
{bool c=(X[0x6]>>7&1)==0;if(c)goto L198;}
{int t1=X[0x15];r0=(t1)&0xffffff;}
{int t1=X[0x16];b=0;fz=fe=0;fv=0;x0=t1;}
{a=((i64)x0<<32);y0=8257536;}
{int t1=X[atx(r0)];fv=__builtin_sub_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t1;}
{fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;a=rnd(a,0);fz=fe=a;set1(b,250);}
{int t1=lim(a);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;X[tox(r0)]=t1;}
{{u64 q=mag(b),p=mag(a);fc=q>p;fz=fe=(i64)(p-q);}fv=0;}
if((fz!=0&&(fz<0)==fv))goto L198;
{int v=X[0x6];fc=v>>7&1;X[0x6]=sx(v&~0x80);}
{int t1=x0;X[tox(r0)]=t1;}
goto L198;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r4=r4;S.r5=r5;S.n4=n4;S.m0=m0;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r4=S.r4;r5=S.r5;n4=S.n4;m0=S.m0;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_1ff(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r4=S.r4;u32 r5=S.r5;u32 n4=S.n4;u32 m0=S.m0;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc202=0;int lc222=0;
goto L1ff;
L198:;{SPILL;f_c53(S);FILL;}
{SPILL;f_c5d(S);FILL;}
{SPILL;f_2407(S);FILL;}
{int t1=X[0x5];b=0;fz=fe=0;fv=0;x0=t1;} SPILL;return;
SPILL;return;
L1ff:;{u32 t1=r4;int t2=X[atx(t1)];int t3=Y[aty(r0)];r4=(r4+1)&0xffffff;a=(i64)(t2)<<32;y0=t3;}
{int t1=y1;u32 t2=r0;r0=(r0+1)&0xffffff;{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=Y[aty(r0)];r4=(r4+1)&0xffffff;b=(i64)(t2)<<32;y0=t3;}
lc202=15;if(!lc202)goto L208;
L204:;{int t1=lim(a);u32 t2=r5;int t3=y1;u32 t4=r0;r5=(r5+1)&0xffffff;r0=(r0+1)&0xffffff;{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=Y[aty(r0)];r4=(r4+1)&0xffffff;a=(i64)(t2)<<32;y0=t3;}
{int t1=lim(b);u32 t2=r5;int t3=y1;u32 t4=r0;r5=(r5+1)&0xffffff;r0=(r0+1)&0xffffff;{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=Y[aty(r0)];r4=(r4+1)&0xffffff;b=(i64)(t2)<<32;y0=t3;} E202:if(--lc202>0)goto L204;
L208:;{int t1=lim(a);u32 t2=r5;int t3=y1;r5=(r5+1)&0xffffff;{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;X[tox(t2)]=t1;Y[toy(r0)]=t3;}
{int t1=lim(b);X[tox(r5)]=t1;}
{int t1=X[0x6cc];r5=(t1)&0xffffff;}
{a=0;fz=fe=0;fv=0;r0=(1600)&0xffffff;}
{r4=(1328)&0xffffff;}
{SPILL;S.call(r5,0);FILL;}
{if((X[0x7]>>21&1)){SPILL;f_2e2a(S);FILL;}}
{bool c=(X[0x6]>>9&1);if(c)goto L21b;}
{if((X[0x35]>>23&1)){SPILL;f_26cd(S);FILL;}}
{int t1=X[0x6];a=(i64)(t1)<<32;}
{{u32 s=(a>>32)&0xffffff;int n=20;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;}
if(fz!=0){SPILL;f_1fc3(S);FILL;}
L21b:;{int t1=X[0x12];r0=(t1)&0xffffff;}
{n4=(2)&0xffffff;}
{r4=(1568)&0xffffff;}
{int t1=sx(r0);r1=(t1)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=(r4+1)&0xffffff;r0=(r0+1)&0xffffff;b=(i64)(t2)<<32;y0=t4;}
{{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x1=0;}
lc222=16;if(!lc222)goto L228;
L224:;{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r0=(r0+1)&0xffffff;a=(i64)(t2)<<32;y0=t4;}
{int t1=lim(b);u32 t2=r4;r4=(r4+n4)&0xffffff;{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;X[tox(t2)]=t1;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r0=(r0+1)&0xffffff;b=(i64)(t2)<<32;y0=t4;}
{int t1=lim(a);u32 t2=r4;r4=(r4+n4)&0xffffff;{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;X[tox(t2)]=t1;} E222:if(--lc222>0)goto L224;
L228:;{if((X[0x1c]>>23&1)){SPILL;f_1e56(S);FILL;}}
{SPILL;f_1cc1(S);FILL;}
{SPILL;f_436(S);FILL;}
{int t1=X[0x11];set1(a,t1);}
{{u32 s=(a>>32)&0xffffff;int n=1;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;y1=-8126464;}
if(fc){i64 z=fz,e=fe;int v=fv,c=fc;set1(a,(int)(a>>32)^(y1));fz=sx(a>>32);fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=X[0x4];b=(i64)(t1)<<32;}
{{u64 q=((i64)4096<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{int t1=sx(a>>32);X[0x11]=t1;}
{int t1=sx(b>>32);X[0x4]=t1;}
{int t1=X[0x1e];b=0;fz=fe=0;fv=0;a=(i64)(t1)<<32;}
{{u64 q=((i64)18432<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{int t1=X[0x1d];y0=t1;}
{int t1=X[0x19];{u64 q=((i64)y0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x0=t1;}
if((fz<0)!=fv)goto L23d;
{{u64 q=((i64)y0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;b=(i64)(-8388608)<<32;}
{int v=X[0x7];fc=v>>23&1;X[0x7]=sx(v&~0x800000);}
L23d:;{int t1=sx(b>>32);b=((i64)x0<<32);X[0x1c]=t1;}
{{u64 q=((i64)1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=lim(a);X[0x1e]=t1;}
{int t1=sx(b>>32);X[0x19]=t1;}
if(fz==0){SPILL;f_28f2(S);FILL;}
{bool c=(X[0x6]>>7&1)==0;if(c)goto L198;}
{int t1=X[0x15];r0=(t1)&0xffffff;}
{int t1=X[0x16];b=0;fz=fe=0;fv=0;x0=t1;}
{a=((i64)x0<<32);y0=8257536;}
{int t1=X[atx(r0)];fv=__builtin_sub_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t1;}
{fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;a=rnd(a,0);fz=fe=a;set1(b,250);}
{int t1=lim(a);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;X[tox(r0)]=t1;}
{{u64 q=mag(b),p=mag(a);fc=q>p;fz=fe=(i64)(p-q);}fv=0;}
if((fz!=0&&(fz<0)==fv))goto L198;
{int v=X[0x6];fc=v>>7&1;X[0x6]=sx(v&~0x80);}
{int t1=x0;X[tox(r0)]=t1;}
goto L198;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r4=r4;S.r5=r5;S.n4=n4;S.m0=m0;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r4=S.r4;r5=S.r5;n4=S.n4;m0=S.m0;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_200(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r4=S.r4;u32 r5=S.r5;u32 n4=S.n4;u32 m0=S.m0;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc202=0;int lc222=0;
goto L200;
L198:;{SPILL;f_c53(S);FILL;}
{SPILL;f_c5d(S);FILL;}
{SPILL;f_2407(S);FILL;}
{int t1=X[0x5];b=0;fz=fe=0;fv=0;x0=t1;} SPILL;return;
SPILL;return;
L200:;{int t1=y1;u32 t2=r0;r0=(r0+1)&0xffffff;{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=Y[aty(r0)];r4=(r4+1)&0xffffff;b=(i64)(t2)<<32;y0=t3;}
lc202=15;if(!lc202)goto L208;
L204:;{int t1=lim(a);u32 t2=r5;int t3=y1;u32 t4=r0;r5=(r5+1)&0xffffff;r0=(r0+1)&0xffffff;{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=Y[aty(r0)];r4=(r4+1)&0xffffff;a=(i64)(t2)<<32;y0=t3;}
{int t1=lim(b);u32 t2=r5;int t3=y1;u32 t4=r0;r5=(r5+1)&0xffffff;r0=(r0+1)&0xffffff;{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=Y[aty(r0)];r4=(r4+1)&0xffffff;b=(i64)(t2)<<32;y0=t3;} E202:if(--lc202>0)goto L204;
L208:;{int t1=lim(a);u32 t2=r5;int t3=y1;r5=(r5+1)&0xffffff;{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;X[tox(t2)]=t1;Y[toy(r0)]=t3;}
{int t1=lim(b);X[tox(r5)]=t1;}
{int t1=X[0x6cc];r5=(t1)&0xffffff;}
{a=0;fz=fe=0;fv=0;r0=(1600)&0xffffff;}
{r4=(1328)&0xffffff;}
{SPILL;S.call(r5,0);FILL;}
{if((X[0x7]>>21&1)){SPILL;f_2e2a(S);FILL;}}
{bool c=(X[0x6]>>9&1);if(c)goto L21b;}
{if((X[0x35]>>23&1)){SPILL;f_26cd(S);FILL;}}
{int t1=X[0x6];a=(i64)(t1)<<32;}
{{u32 s=(a>>32)&0xffffff;int n=20;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;}
if(fz!=0){SPILL;f_1fc3(S);FILL;}
L21b:;{int t1=X[0x12];r0=(t1)&0xffffff;}
{n4=(2)&0xffffff;}
{r4=(1568)&0xffffff;}
{int t1=sx(r0);r1=(t1)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=(r4+1)&0xffffff;r0=(r0+1)&0xffffff;b=(i64)(t2)<<32;y0=t4;}
{{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x1=0;}
lc222=16;if(!lc222)goto L228;
L224:;{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r0=(r0+1)&0xffffff;a=(i64)(t2)<<32;y0=t4;}
{int t1=lim(b);u32 t2=r4;r4=(r4+n4)&0xffffff;{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;X[tox(t2)]=t1;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r0=(r0+1)&0xffffff;b=(i64)(t2)<<32;y0=t4;}
{int t1=lim(a);u32 t2=r4;r4=(r4+n4)&0xffffff;{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;X[tox(t2)]=t1;} E222:if(--lc222>0)goto L224;
L228:;{if((X[0x1c]>>23&1)){SPILL;f_1e56(S);FILL;}}
{SPILL;f_1cc1(S);FILL;}
{SPILL;f_436(S);FILL;}
{int t1=X[0x11];set1(a,t1);}
{{u32 s=(a>>32)&0xffffff;int n=1;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;y1=-8126464;}
if(fc){i64 z=fz,e=fe;int v=fv,c=fc;set1(a,(int)(a>>32)^(y1));fz=sx(a>>32);fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=X[0x4];b=(i64)(t1)<<32;}
{{u64 q=((i64)4096<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{int t1=sx(a>>32);X[0x11]=t1;}
{int t1=sx(b>>32);X[0x4]=t1;}
{int t1=X[0x1e];b=0;fz=fe=0;fv=0;a=(i64)(t1)<<32;}
{{u64 q=((i64)18432<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{int t1=X[0x1d];y0=t1;}
{int t1=X[0x19];{u64 q=((i64)y0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x0=t1;}
if((fz<0)!=fv)goto L23d;
{{u64 q=((i64)y0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;b=(i64)(-8388608)<<32;}
{int v=X[0x7];fc=v>>23&1;X[0x7]=sx(v&~0x800000);}
L23d:;{int t1=sx(b>>32);b=((i64)x0<<32);X[0x1c]=t1;}
{{u64 q=((i64)1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=lim(a);X[0x1e]=t1;}
{int t1=sx(b>>32);X[0x19]=t1;}
if(fz==0){SPILL;f_28f2(S);FILL;}
{bool c=(X[0x6]>>7&1)==0;if(c)goto L198;}
{int t1=X[0x15];r0=(t1)&0xffffff;}
{int t1=X[0x16];b=0;fz=fe=0;fv=0;x0=t1;}
{a=((i64)x0<<32);y0=8257536;}
{int t1=X[atx(r0)];fv=__builtin_sub_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t1;}
{fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;a=rnd(a,0);fz=fe=a;set1(b,250);}
{int t1=lim(a);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;X[tox(r0)]=t1;}
{{u64 q=mag(b),p=mag(a);fc=q>p;fz=fe=(i64)(p-q);}fv=0;}
if((fz!=0&&(fz<0)==fv))goto L198;
{int v=X[0x6];fc=v>>7&1;X[0x6]=sx(v&~0x80);}
{int t1=x0;X[tox(r0)]=t1;}
goto L198;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r4=r4;S.r5=r5;S.n4=n4;S.m0=m0;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r4=S.r4;r5=S.r5;n4=S.n4;m0=S.m0;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_202(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r4=S.r4;u32 r5=S.r5;u32 n4=S.n4;u32 m0=S.m0;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc202=0;int lc222=0;
goto L202;
L198:;{SPILL;f_c53(S);FILL;}
{SPILL;f_c5d(S);FILL;}
{SPILL;f_2407(S);FILL;}
{int t1=X[0x5];b=0;fz=fe=0;fv=0;x0=t1;} SPILL;return;
SPILL;return;
L202:;lc202=15;if(!lc202)goto L208;
L204:;{int t1=lim(a);u32 t2=r5;int t3=y1;u32 t4=r0;r5=(r5+1)&0xffffff;r0=(r0+1)&0xffffff;{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=Y[aty(r0)];r4=(r4+1)&0xffffff;a=(i64)(t2)<<32;y0=t3;}
{int t1=lim(b);u32 t2=r5;int t3=y1;u32 t4=r0;r5=(r5+1)&0xffffff;r0=(r0+1)&0xffffff;{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=Y[aty(r0)];r4=(r4+1)&0xffffff;b=(i64)(t2)<<32;y0=t3;} E202:if(--lc202>0)goto L204;
L208:;{int t1=lim(a);u32 t2=r5;int t3=y1;r5=(r5+1)&0xffffff;{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;X[tox(t2)]=t1;Y[toy(r0)]=t3;}
{int t1=lim(b);X[tox(r5)]=t1;}
{int t1=X[0x6cc];r5=(t1)&0xffffff;}
{a=0;fz=fe=0;fv=0;r0=(1600)&0xffffff;}
{r4=(1328)&0xffffff;}
{SPILL;S.call(r5,0);FILL;}
{if((X[0x7]>>21&1)){SPILL;f_2e2a(S);FILL;}}
{bool c=(X[0x6]>>9&1);if(c)goto L21b;}
{if((X[0x35]>>23&1)){SPILL;f_26cd(S);FILL;}}
{int t1=X[0x6];a=(i64)(t1)<<32;}
{{u32 s=(a>>32)&0xffffff;int n=20;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;}
if(fz!=0){SPILL;f_1fc3(S);FILL;}
L21b:;{int t1=X[0x12];r0=(t1)&0xffffff;}
{n4=(2)&0xffffff;}
{r4=(1568)&0xffffff;}
{int t1=sx(r0);r1=(t1)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=(r4+1)&0xffffff;r0=(r0+1)&0xffffff;b=(i64)(t2)<<32;y0=t4;}
{{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x1=0;}
lc222=16;if(!lc222)goto L228;
L224:;{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r0=(r0+1)&0xffffff;a=(i64)(t2)<<32;y0=t4;}
{int t1=lim(b);u32 t2=r4;r4=(r4+n4)&0xffffff;{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;X[tox(t2)]=t1;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r0=(r0+1)&0xffffff;b=(i64)(t2)<<32;y0=t4;}
{int t1=lim(a);u32 t2=r4;r4=(r4+n4)&0xffffff;{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;X[tox(t2)]=t1;} E222:if(--lc222>0)goto L224;
L228:;{if((X[0x1c]>>23&1)){SPILL;f_1e56(S);FILL;}}
{SPILL;f_1cc1(S);FILL;}
{SPILL;f_436(S);FILL;}
{int t1=X[0x11];set1(a,t1);}
{{u32 s=(a>>32)&0xffffff;int n=1;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;y1=-8126464;}
if(fc){i64 z=fz,e=fe;int v=fv,c=fc;set1(a,(int)(a>>32)^(y1));fz=sx(a>>32);fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=X[0x4];b=(i64)(t1)<<32;}
{{u64 q=((i64)4096<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{int t1=sx(a>>32);X[0x11]=t1;}
{int t1=sx(b>>32);X[0x4]=t1;}
{int t1=X[0x1e];b=0;fz=fe=0;fv=0;a=(i64)(t1)<<32;}
{{u64 q=((i64)18432<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{int t1=X[0x1d];y0=t1;}
{int t1=X[0x19];{u64 q=((i64)y0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x0=t1;}
if((fz<0)!=fv)goto L23d;
{{u64 q=((i64)y0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;b=(i64)(-8388608)<<32;}
{int v=X[0x7];fc=v>>23&1;X[0x7]=sx(v&~0x800000);}
L23d:;{int t1=sx(b>>32);b=((i64)x0<<32);X[0x1c]=t1;}
{{u64 q=((i64)1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=lim(a);X[0x1e]=t1;}
{int t1=sx(b>>32);X[0x19]=t1;}
if(fz==0){SPILL;f_28f2(S);FILL;}
{bool c=(X[0x6]>>7&1)==0;if(c)goto L198;}
{int t1=X[0x15];r0=(t1)&0xffffff;}
{int t1=X[0x16];b=0;fz=fe=0;fv=0;x0=t1;}
{a=((i64)x0<<32);y0=8257536;}
{int t1=X[atx(r0)];fv=__builtin_sub_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t1;}
{fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;a=rnd(a,0);fz=fe=a;set1(b,250);}
{int t1=lim(a);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;X[tox(r0)]=t1;}
{{u64 q=mag(b),p=mag(a);fc=q>p;fz=fe=(i64)(p-q);}fv=0;}
if((fz!=0&&(fz<0)==fv))goto L198;
{int v=X[0x6];fc=v>>7&1;X[0x6]=sx(v&~0x80);}
{int t1=x0;X[tox(r0)]=t1;}
goto L198;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r4=r4;S.r5=r5;S.n4=n4;S.m0=m0;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r4=S.r4;r5=S.r5;n4=S.n4;m0=S.m0;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_210(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r4=S.r4;u32 r5=S.r5;u32 n4=S.n4;u32 m0=S.m0;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc222=0;
goto L210;
L198:;{SPILL;f_c53(S);FILL;}
{SPILL;f_c5d(S);FILL;}
{SPILL;f_2407(S);FILL;}
{int t1=X[0x5];b=0;fz=fe=0;fv=0;x0=t1;} SPILL;return;
SPILL;return;
L210:;{SPILL;S.call(r5,0);FILL;}
{if((X[0x7]>>21&1)){SPILL;f_2e2a(S);FILL;}}
{bool c=(X[0x6]>>9&1);if(c)goto L21b;}
{if((X[0x35]>>23&1)){SPILL;f_26cd(S);FILL;}}
{int t1=X[0x6];a=(i64)(t1)<<32;}
{{u32 s=(a>>32)&0xffffff;int n=20;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;}
if(fz!=0){SPILL;f_1fc3(S);FILL;}
L21b:;{int t1=X[0x12];r0=(t1)&0xffffff;}
{n4=(2)&0xffffff;}
{r4=(1568)&0xffffff;}
{int t1=sx(r0);r1=(t1)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=(r4+1)&0xffffff;r0=(r0+1)&0xffffff;b=(i64)(t2)<<32;y0=t4;}
{{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x1=0;}
lc222=16;if(!lc222)goto L228;
L224:;{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r0=(r0+1)&0xffffff;a=(i64)(t2)<<32;y0=t4;}
{int t1=lim(b);u32 t2=r4;r4=(r4+n4)&0xffffff;{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;X[tox(t2)]=t1;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r0=(r0+1)&0xffffff;b=(i64)(t2)<<32;y0=t4;}
{int t1=lim(a);u32 t2=r4;r4=(r4+n4)&0xffffff;{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;X[tox(t2)]=t1;} E222:if(--lc222>0)goto L224;
L228:;{if((X[0x1c]>>23&1)){SPILL;f_1e56(S);FILL;}}
{SPILL;f_1cc1(S);FILL;}
{SPILL;f_436(S);FILL;}
{int t1=X[0x11];set1(a,t1);}
{{u32 s=(a>>32)&0xffffff;int n=1;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;y1=-8126464;}
if(fc){i64 z=fz,e=fe;int v=fv,c=fc;set1(a,(int)(a>>32)^(y1));fz=sx(a>>32);fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=X[0x4];b=(i64)(t1)<<32;}
{{u64 q=((i64)4096<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{int t1=sx(a>>32);X[0x11]=t1;}
{int t1=sx(b>>32);X[0x4]=t1;}
{int t1=X[0x1e];b=0;fz=fe=0;fv=0;a=(i64)(t1)<<32;}
{{u64 q=((i64)18432<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{int t1=X[0x1d];y0=t1;}
{int t1=X[0x19];{u64 q=((i64)y0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x0=t1;}
if((fz<0)!=fv)goto L23d;
{{u64 q=((i64)y0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;b=(i64)(-8388608)<<32;}
{int v=X[0x7];fc=v>>23&1;X[0x7]=sx(v&~0x800000);}
L23d:;{int t1=sx(b>>32);b=((i64)x0<<32);X[0x1c]=t1;}
{{u64 q=((i64)1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
if(fz<0){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=lim(a);X[0x1e]=t1;}
{int t1=sx(b>>32);X[0x19]=t1;}
if(fz==0){SPILL;f_28f2(S);FILL;}
{bool c=(X[0x6]>>7&1)==0;if(c)goto L198;}
{int t1=X[0x15];r0=(t1)&0xffffff;}
{int t1=X[0x16];b=0;fz=fe=0;fv=0;x0=t1;}
{a=((i64)x0<<32);y0=8257536;}
{int t1=X[atx(r0)];fv=__builtin_sub_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t1;}
{fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;a=rnd(a,0);fz=fe=a;set1(b,250);}
{int t1=lim(a);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;X[tox(r0)]=t1;}
{{u64 q=mag(b),p=mag(a);fc=q>p;fz=fe=(i64)(p-q);}fv=0;}
if((fz!=0&&(fz<0)==fv))goto L198;
{int v=X[0x6];fc=v>>7&1;X[0x6]=sx(v&~0x80);}
{int t1=x0;X[tox(r0)]=t1;}
goto L198;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r4=r4;S.r5=r5;S.r7=r7;S.n4=n4;S.m0=m0;S.m1=m1;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r4=S.r4;r5=S.r5;r7=S.r7;n4=S.n4;m0=S.m0;m1=S.m1;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_251(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n4=S.n4;u32 m0=S.m0;u32 m1=S.m1;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc265=0;int lc272=0;
{a=0;fz=fe=0;fv=0;x0=-8388608;}
{{u64 q=((i64)y0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;r1=(2176)&0xffffff;}
{m1=(32771)&0xffffff;}
{{u64 q=((i64)y1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;r7=(1600)&0xffffff;}
{fv=__builtin_add_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;n4=(2)&0xffffff;}
{int t1=X[0x12];{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;r0=(t1)&0xffffff;}
{b=((i64)y0<<32);x1=0;}
{int t1=lim(a);u32 t2=r1;r1=wrap(r1,1,0x3);fv=__builtin_sub_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;Y[toy(t2)]=t1;}
{a=((i64)y1<<32);r4=(1568)&0xffffff;}
{int t1=lim(b);u32 t2=r1;r1=wrap(r1,1,0x3);fv=__builtin_sub_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;Y[toy(t2)]=t1;}
{int t1=X[atx(r5)];u32 t2=r0;int t3=Y[aty(t2)];r0=(r0+1)&0xffffff;b=((i64)y1*y0<<9);fv=0;fz=fe=b;x0=t1;y0=t3;}
{int t1=lim(a);u32 t2=r1;r1=wrap(r1,1,0x3);Y[toy(t2)]=t1;}
{int t1=lim(b);u32 t2=r1;r1=wrap(r1,1,0x3);Y[toy(t2)]=t1;}
{bool c=(X[0x6]>>6&1);if(c)goto L26f;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r1;int t4=Y[aty(t3)];r4=(r4+1)&0xffffff;r1=wrap(r1,1,0x3);a=(i64)(t2)<<32;y1=t4;}
lc265=32;if(!lc265)goto L26d;
L267:;{int t1=X[atx(r7)];u32 t2=r1;int t3=Y[aty(t2)];r1=wrap(r1,1,0x3);fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;b=(i64)(t1)<<32;y1=t3;}
{int t1=x1;u32 t2=r5;u32 t3=r1;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r1=wrap(r1,1,0x3);fv=__builtin_add_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;X[tox(t2)]=t1;y1=t4;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r1;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r1=wrap(r1,1,0x3);fv=__builtin_add_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;x0=t2;y1=t4;}
{int t1=lim(a);u32 t2=r4;u32 t3=r1;int t4=Y[aty(t3)];r4=(r4+n4)&0xffffff;r1=wrap(r1,1,0x3);fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;X[tox(t2)]=t1;y1=t4;}
{int t1=X[atx(r5)];u32 t2=r0;int t3=Y[aty(t2)];r0=(r0+1)&0xffffff;a=((i64)x0<<32);x0=t1;y0=t3;}
{int t1=lim(b);u32 t2=r7;r7=(r7+1)&0xffffff;X[tox(t2)]=t1;} E265:if(--lc265>0)goto L267;
L26d:;{int t1=sx(m0);m1=(t1)&0xffffff;}
SPILL;return;
L26f:;{u32 t1=r1;int t2=Y[aty(t1)];r1=wrap(r1,1,0x3);y1=t2;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=wrap(r1,1,0x3);a=((i64)x0*y1<<9);fv=0;fz=fe=a;y1=t2;}
{int v=S.pread(0xffff9d);fc=v>>9&1;}
lc272=32;if(!lc272)goto L279;
L274:;{int t1=x1;u32 t2=r5;u32 t3=r1;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r1=wrap(r1,1,0x3);fv=__builtin_add_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;X[tox(t2)]=t1;y1=t4;}
{int t1=X[atx(r5)];u32 t2=r1;int t3=Y[aty(t2)];r1=wrap(r1,1,0x3);b=((i64)x0*y1<<9);fv=0;fz=fe=b;x0=t1;y1=t3;}
{int t1=lim(a);u32 t2=r4;u32 t3=r1;int t4=Y[aty(t3)];r4=(r4+1)&0xffffff;r1=wrap(r1,1,0x3);fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;X[tox(t2)]=t1;y1=t4;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+1)&0xffffff;y0=t2;}
{int t1=lim(b);u32 t2=r7;u32 t3=r1;int t4=Y[aty(t3)];r7=(r7+1)&0xffffff;r1=wrap(r1,1,0x3);a=((i64)x0*y1<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y1=t4;} E272:if(--lc272>0)goto L274;
L279:;{int t1=sx(m0);m1=(t1)&0xffffff;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r4=r4;S.r5=r5;S.r7=r7;S.n4=n4;S.m0=m0;S.m1=m1;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r4=S.r4;r5=S.r5;r7=S.r7;n4=S.n4;m0=S.m0;m1=S.m1;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_258(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n4=S.n4;u32 m0=S.m0;u32 m1=S.m1;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc265=0;int lc272=0;
{fv=__builtin_add_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;n4=(2)&0xffffff;}
{int t1=X[0x12];{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;r0=(t1)&0xffffff;}
{b=((i64)y0<<32);x1=0;}
{int t1=lim(a);u32 t2=r1;r1=(r1+1)&0xffffff;fv=__builtin_sub_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;Y[toy(t2)]=t1;}
{a=((i64)y1<<32);r4=(1568)&0xffffff;}
{int t1=lim(b);u32 t2=r1;r1=(r1+1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;Y[toy(t2)]=t1;}
{int t1=X[atx(r5)];u32 t2=r0;int t3=Y[aty(t2)];r0=(r0+1)&0xffffff;b=((i64)y1*y0<<9);fv=0;fz=fe=b;x0=t1;y0=t3;}
{int t1=lim(a);u32 t2=r1;r1=(r1+1)&0xffffff;Y[toy(t2)]=t1;}
{int t1=lim(b);u32 t2=r1;r1=(r1+1)&0xffffff;Y[toy(t2)]=t1;}
{bool c=(X[0x6]>>6&1);if(c)goto L26f;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r1;int t4=Y[aty(t3)];r4=(r4+1)&0xffffff;r1=(r1+1)&0xffffff;a=(i64)(t2)<<32;y1=t4;}
lc265=32;if(!lc265)goto L26d;
L267:;{int t1=X[atx(r7)];u32 t2=r1;int t3=Y[aty(t2)];r1=(r1+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;b=(i64)(t1)<<32;y1=t3;}
{int t1=x1;u32 t2=r5;u32 t3=r1;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r1=(r1+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;X[tox(t2)]=t1;y1=t4;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r1;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r1=(r1+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;x0=t2;y1=t4;}
{int t1=lim(a);u32 t2=r4;u32 t3=r1;int t4=Y[aty(t3)];r4=(r4+n4)&0xffffff;r1=(r1+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;X[tox(t2)]=t1;y1=t4;}
{int t1=X[atx(r5)];u32 t2=r0;int t3=Y[aty(t2)];r0=(r0+1)&0xffffff;a=((i64)x0<<32);x0=t1;y0=t3;}
{int t1=lim(b);u32 t2=r7;r7=(r7+1)&0xffffff;X[tox(t2)]=t1;} E265:if(--lc265>0)goto L267;
L26d:;{int t1=sx(m0);m1=(t1)&0xffffff;}
SPILL;return;
L26f:;{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+1)&0xffffff;y1=t2;}
{u32 t1=r1;int t2=Y[aty(t1)];r1=(r1+1)&0xffffff;a=((i64)x0*y1<<9);fv=0;fz=fe=a;y1=t2;}
{int v=S.pread(0xffff9d);fc=v>>9&1;}
lc272=32;if(!lc272)goto L279;
L274:;{int t1=x1;u32 t2=r5;u32 t3=r1;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r1=(r1+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;X[tox(t2)]=t1;y1=t4;}
{int t1=X[atx(r5)];u32 t2=r1;int t3=Y[aty(t2)];r1=(r1+1)&0xffffff;b=((i64)x0*y1<<9);fv=0;fz=fe=b;x0=t1;y1=t3;}
{int t1=lim(a);u32 t2=r4;u32 t3=r1;int t4=Y[aty(t3)];r4=(r4+1)&0xffffff;r1=(r1+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;X[tox(t2)]=t1;y1=t4;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+1)&0xffffff;y0=t2;}
{int t1=lim(b);u32 t2=r7;u32 t3=r1;int t4=Y[aty(t3)];r7=(r7+1)&0xffffff;r1=(r1+1)&0xffffff;a=((i64)x0*y1<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y1=t4;} E272:if(--lc272>0)goto L274;
L279:;{int t1=sx(m0);m1=(t1)&0xffffff;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.n1=n1;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;n1=S.n1;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_27b(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 n1=S.n1;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc28b=0;
{int t1=X[0x17];x0=t1;}
{x1=8388601;}
{a=((i64)x1*x0<<9);fv=0;fz=fe=a;x1=7905894;}
{b=((i64)x1*x0<<9);fv=0;fz=fe=b;r4=(1)&0xffffff;}
{r2=(70)&0xffffff;}
{int t1=lim(a);x1=t1;}
{int t1=lim(b);u32 t2=r1;int t3=Y[aty(t2)];r1=(r1+n1)&0xffffff;X[tox(r4)]=t1;y0=t3;}
{y1=8110106;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;y0=t2;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;x0=t2;}
{u32 t1=r2;int t2=X[atx(t1)];int t3=y1;r2=(r2-1)&0xffffff;b=(i64)(t2)<<32;Y[toy(r4)]=t3;}
{int t1=sx(r1);r5=(t1)&0xffffff;}
{int t1=Y[aty(r2)];fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;y1=t1;}
lc28b=16;if(!lc28b)goto L295;
L28d:;{int t1=X[atx(r4)];int t2=y0;u32 t3=r2;r2=(r2+1)&0xffffff;x0=t1;Y[toy(t3)]=t2;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;y0=t2;}
{int t1=lim(b);int t2=Y[aty(r4)];b=((i64)x1*y0<<9);fv=0;fz=fe=b;x0=t1;y1=t2;}
{int t1=lim(a);u32 t2=r5;int t3=Y[aty(r2)];r5=(r5+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;X[tox(t2)]=t1;y1=t3;}
{int t1=X[atx(r4)];int t2=y0;u32 t3=r2;r2=(r2-1)&0xffffff;x0=t1;Y[toy(t3)]=t2;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;fv=__builtin_sub_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;y0=t2;}
{int t1=lim(a);int t2=Y[aty(r4)];a=((i64)x1*y0<<9);fv=0;fz=fe=a;x0=t1;y1=t2;}
{int t1=lim(b);u32 t2=r5;int t3=Y[aty(r2)];r5=(r5+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;X[tox(t2)]=t1;y1=t3;} E28b:if(--lc28b>0)goto L28d;
L295:;{int t1=x0;u32 t2=r2;r2=(r2+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=lim(b);X[tox(r2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.r0=r0;S.r5=r5;S.m0=m0;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;r0=S.r0;r5=S.r5;m0=S.m0;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_298(State& S){
i64 a=S.a;i64 b=S.b;u32 r0=S.r0;u32 r5=S.r5;u32 m0=S.m0;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc29b=0;
{int t1=X[0x12];r5=(t1)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;a=(i64)(t2)<<32;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;b=(i64)(t2)<<32;}
lc29b=16;if(!lc29b)goto L29f;
L29d:;{u32 t1=r0;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r5;r0=(r0+1)&0xffffff;r5=(r5+1)&0xffffff;a=(i64)(t2)<<32;Y[toy(t4)]=t3;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r5;r0=(r0+1)&0xffffff;r5=(r5+1)&0xffffff;b=(i64)(t2)<<32;Y[toy(t4)]=t3;} E29b:if(--lc29b>0)goto L29d;
L29f:;SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.r0=r0;S.r5=r5;S.m0=m0;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;r0=S.r0;r5=S.r5;m0=S.m0;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_298_2(State& S){
i64 a=S.a;i64 b=S.b;u32 r0=S.r0;u32 r5=S.r5;u32 m0=S.m0;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc29b=0;
{int t1=X[0x12];r5=(t1)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];r0=modu(r0,sx(1),0x17);a=(i64)(t2)<<32;}
{u32 t1=r0;int t2=X[atx(t1)];r0=modu(r0,sx(1),0x17);b=(i64)(t2)<<32;}
lc29b=16;if(!lc29b)goto L29f;
L29d:;{u32 t1=r0;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r5;r0=modu(r0,sx(1),0x17);r5=(r5+1)&0xffffff;a=(i64)(t2)<<32;Y[toy(t4)]=t3;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r5;r0=modu(r0,sx(1),0x17);r5=(r5+1)&0xffffff;b=(i64)(t2)<<32;Y[toy(t4)]=t3;} E29b:if(--lc29b>0)goto L29d;
L29f:;SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.r0=r0;S.r5=r5;S.m0=m0;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;r0=S.r0;r5=S.r5;m0=S.m0;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_298_4(State& S){
i64 a=S.a;i64 b=S.b;u32 r0=S.r0;u32 r5=S.r5;u32 m0=S.m0;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc29b=0;
{int t1=X[0x12];r5=(t1)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];r0=wrap(r0,1,0x1f);a=(i64)(t2)<<32;}
{u32 t1=r0;int t2=X[atx(t1)];r0=wrap(r0,1,0x1f);b=(i64)(t2)<<32;}
lc29b=16;if(!lc29b)goto L29f;
L29d:;{u32 t1=r0;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r5;r0=wrap(r0,1,0x1f);r5=(r5+1)&0xffffff;a=(i64)(t2)<<32;Y[toy(t4)]=t3;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r5;r0=wrap(r0,1,0x1f);r5=(r5+1)&0xffffff;b=(i64)(t2)<<32;Y[toy(t4)]=t3;} E29b:if(--lc29b>0)goto L29d;
L29f:;SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.r0=r0;S.r5=r5;S.m0=m0;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;r0=S.r0;r5=S.r5;m0=S.m0;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_298_6(State& S){
i64 a=S.a;i64 b=S.b;u32 r0=S.r0;u32 r5=S.r5;u32 m0=S.m0;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;int lc29b=0;
{int t1=X[0x12];r5=(t1)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];r0=wrap(r0,1,0xf);a=(i64)(t2)<<32;}
{u32 t1=r0;int t2=X[atx(t1)];r0=wrap(r0,1,0xf);b=(i64)(t2)<<32;}
lc29b=16;if(!lc29b)goto L29f;
L29d:;{u32 t1=r0;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r5;r0=wrap(r0,1,0xf);r5=(r5+1)&0xffffff;a=(i64)(t2)<<32;Y[toy(t4)]=t3;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r5;r0=wrap(r0,1,0xf);r5=(r5+1)&0xffffff;b=(i64)(t2)<<32;Y[toy(t4)]=t3;} E29b:if(--lc29b>0)goto L29d;
L29f:;SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n2=n2;S.n3=n3;S.n4=n4;S.n5=n5;S.n7=n7;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n2=S.n2;n3=S.n3;n4=S.n4;n5=S.n5;n7=S.n7;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a0(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n2=S.n2;u32 n3=S.n3;u32 n4=S.n4;u32 n5=S.n5;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int spins=0;int*const X=S.X;int*const Y=S.Y;
{u32 t1=r4;{u32&r=t1;r=(r-0x7)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{b=0;fz=fe=0;fv=0;a=(i64)(773)<<32;}
{int t1=X[0xf];{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x0=t1;}
if(fz==0)goto L2b0;
{int t1=X[0xd];b=0;fz=fe=0;fv=0;a=(i64)(t1)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=(r4+n4)&0xffffff;r0=(r0+1)&0xffffff;set1(a,(int)(a>>32)&(x0));fz=sx(a>>32);fv=0;x0=t2;y0=t4;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=Y[aty(r3)];r4=(r4-1)&0xffffff;x1=t2;y0=t3;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);r4=(r4-1)&0xffffff;b=((i64)x1<<32);x1=t2;Y[toy(r3)]=t3;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;r1=(t2)&0xffffff;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+n0)&0xffffff;r5=(t2)&0xffffff;}
{int t1=lim(b);u32 t2=r0;u32 t3=r4;int t4=Y[aty(t3)];r0=(r0+n0)&0xffffff;r4=(r4-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;X[tox(t2)]=t1;y0=t4;}
{int t1=X[0xf];x0=t1;}
{r4=(r4-1)&0xffffff;}
{int t1=lim(b);u32 t2=r7;r7=(r7+n7)&0xffffff;b=0;fz=fe=0;fv=0;X[tox(t2)]=t1;}
goto L2d9;
L2b0:;{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=(r4+n4)&0xffffff;r0=(r0+1)&0xffffff;b=0;fz=fe=0;fv=0;x1=t2;y0=t4;}
{int t1=Y[aty(r0)];y0=t1;}
{int t1=lim(b);u32 t2=r0;r0=(r0+n0)&0xffffff;b=((i64)y0<<32);Y[toy(t2)]=t1;}
{int t1=Y[aty(r0)];y0=t1;}
{int t1=X[0xe];{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;a=(i64)(t1)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=Y[aty(r3)];r4=(r4-1)&0xffffff;if(a>=b){b=a;fc=0;}else fc=1;a=(i64)(t2)<<32;y0=t3;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;x1=t2;}
{int t1=lim(b);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(r0)]=t1;}
{int t1=lim(a);u32 t2=r4;r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;X[tox(t2)]=t1;}
{int t1=sx(b>>32);Y[toy(r4)]=t1;}
{int t1=lim(a);u32 t2=r7;u32 t3=r0;int t4=Y[aty(t3)];r7=(r7+n7)&0xffffff;r0=(r0-1)&0xffffff;a=0;fz=fe=0;fv=0;X[tox(t2)]=t1;y0=t4;}
{int t1=X[atx(r0)];{u64 q=((i64)y0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=t1;}
{int t1=X[0xb];fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x1=t1;}
{int t1=lim(a);u32 t2=r3;r3=(r3+n3)&0xffffff;Y[toy(t2)]=t1;}
{int t1=sx(b>>32);u32 t2=r0;r0=(r0-1)&0xffffff;set1(b,(int)(b>>32)&(x1));fz=sx(b>>32);fv=0;Y[toy(t2)]=t1;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0-1)&0xffffff;r5=(t2)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+n0)&0xffffff;r1=(t2)&0xffffff;}
{int t1=sx(b>>32);X[tox(r4)]=t1;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=(r4+1)&0xffffff;r0=(r0+n0)&0xffffff;a=(i64)(t2)<<32;y0=t4;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=(r4+1)&0xffffff;r0=(r0+1)&0xffffff;{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x0=t2;y0=t4;}
if(fz!=0){SPILL;S.call(r1,0);return;}
goto L310;
L2d4:;if(++spins>64){SPILL;S.trap(0x2d4);S.call(r1,0);return;}{r4=(r4-1)&0xffffff;b=0;fz=fe=0;fv=0;}
{r4=(r4-1)&0xffffff;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4-n4)&0xffffff;x0=t2;}
{r3=(r3-n3)&0xffffff;set1(a,(int)(a>>32)^(x0));fz=sx(a>>32);fv=0;}
{int t1=x0;X[0xf]=t1;}
L2d9:;{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+1)&0xffffff;{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4-1)&0xffffff;{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r1=(t2)&0xffffff;}
{int t1=X[0xc];{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=t1;}
{int t1=y0;int t2=lim(b);u32 t3=r4;r4=(r4+n4)&0xffffff;{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t1)<<32;Y[toy(t3)]=t2;}
{r0=(r0-n0)&0xffffff;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0-1)&0xffffff;y0=t2;}
{int t1=sx(r5);n5=(t1)&0xffffff;}
{int t1=sx(a>>32);{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r5=(t1)&0xffffff;}
{int t1=X[0xe];a=(i64)(t1)<<32;}
{int t1=sx(r3);if(a>=b){b=a;fc=0;}else fc=1;r2=(t1)&0xffffff;}
{r3=(r3+n3)&0xffffff;}
{int t1=lim(b);y0=t1;}
{int t1=lim(b);u32 t2=r0;r0=(r0-1)&0xffffff;{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2+1)&0xffffff;x0=t2;}
{int t1=sx(b>>32);x1=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2+1)&0xffffff;x0=t2;a=(i64)(t4)<<32;}
{int t1=x1;u32 t2=r4;r4=(r4+1)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{int t1=X[atx(r5)];u32 t2=r2;int t3=Y[aty(t2)];r2=(r2-1)&0xffffff;x0=t1;b=(i64)(t3)<<32;}
{int t1=lim(a);u32 t2=r2;r2=(r2+1)&0xffffff;{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{a=((i64)x1<<32);x0=773;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r-0xe)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);r4=(r4+1)&0xffffff;{u64 q=((i64)y0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t2;Y[toy(r2)]=t3;}
{int t1=X[atx(r0)];x0=t1;}
{int t1=X[0xb];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t1;}
{int t1=sx(n5);r5=(t1)&0xffffff;}
{int t1=sx(a>>32);u32 t2=r0;r0=(r0+n0)&0xffffff;set1(a,(int)(a>>32)&(x1));fz=sx(a>>32);fv=0;Y[toy(t2)]=t1;}
{int t1=sx(a>>32);u32 t2=r0;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=sx(a>>32);a=(i64)(t1)<<32;}
{r0=(r0+1)&0xffffff;{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0){SPILL;S.call(r1,0);return;}
goto L310;
L310:;{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r0=(r0-1)&0xffffff;r4=(r4-1)&0xffffff;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r0=(r0-1)&0xffffff;r4=(r4-1)&0xffffff;x0=t2;y0=t4;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0-n0)&0xffffff;b=(i64)(t2)<<32;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+n0)&0xffffff;y0=t2;}
{int t1=X[0xb];set1(a,(int)(a>>32)^(y0));fz=sx(a>>32);fv=0;x0=t1;}
{r3=(r3-n3)&0xffffff;set1(b,(int)(b>>32)&(x0));fz=sx(b>>32);fv=0;}
{int t1=X[0xc];{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;y0=t1;}
{{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=713;}
{int t1=sx(r5);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;n5=(t1)&0xffffff;}
{int t1=sx(r3);{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r2=(t1)&0xffffff;}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=(r-0xd)&0xffffff;}X[tox(t2)]=t1;}
{int t1=sx(a>>32);r5=(t1)&0xffffff;}
{r3=(r3+n3)&0xffffff;}
{r2=(r2+1)&0xffffff;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2+1)&0xffffff;x0=t2;a=(i64)(t4)<<32;}
{int t1=sx(b>>32);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x1=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;x0=t2;b=(i64)(t4)<<32;}
{int t1=x1;u32 t2=r4;int t3=lim(a);u32 t4=r2;r4=(r4+1)&0xffffff;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;x0=t2;a=(i64)(t4)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r2;r4=(r4+1)&0xffffff;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{int t1=X[atx(r5)];u32 t2=r2;int t3=Y[aty(t2)];r2=(r2-1)&0xffffff;x0=t1;b=(i64)(t3)<<32;}
{int t1=lim(a);u32 t2=r2;r2=(r2+1)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{int t1=sx(n5);a=((i64)x1<<32);r5=(t1)&0xffffff;}
{int t1=sx(r4);r0=(t1)&0xffffff;}
{int t1=lim(b);{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;Y[toy(r2)]=t1;}
if(fz!=0){SPILL;S.call(r1,0);return;}
goto L2d4;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n2=n2;S.n3=n3;S.n4=n4;S.n5=n5;S.n7=n7;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n2=S.n2;n3=S.n3;n4=S.n4;n5=S.n5;n7=S.n7;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a0_1(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n2=S.n2;u32 n3=S.n3;u32 n4=S.n4;u32 n5=S.n5;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int spins=0;int*const X=S.X;int*const Y=S.Y;
{u32 t1=r4;{u32&r=t1;r=(r-0x7)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{b=0;fz=fe=0;fv=0;a=(i64)(773)<<32;}
{int t1=X[0xf];{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x0=t1;}
if(fz==0)goto L2b0;
{int t1=X[0xd];b=0;fz=fe=0;fv=0;a=(i64)(t1)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=(r4+n4)&0xffffff;r0=(r0+1)&0xffffff;set1(a,(int)(a>>32)&(x0));fz=sx(a>>32);fv=0;x0=t2;y0=t4;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=Y[aty(r3)];r4=(r4-1)&0xffffff;x1=t2;y0=t3;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);r4=(r4-1)&0xffffff;b=((i64)x1<<32);x1=t2;Y[toy(r3)]=t3;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;r1=(t2)&0xffffff;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+n0)&0xffffff;r5=(t2)&0xffffff;}
{int t1=lim(b);u32 t2=r0;u32 t3=r4;int t4=Y[aty(t3)];r0=(r0+n0)&0xffffff;r4=(r4-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;X[tox(t2)]=t1;y0=t4;}
{int t1=X[0xf];x0=t1;}
{r4=(r4-1)&0xffffff;}
{int t1=lim(b);u32 t2=r7;r7=(r7+n7)&0xffffff;b=0;fz=fe=0;fv=0;X[tox(t2)]=t1;}
goto L2d9;
L2b0:;{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=(r4+n4)&0xffffff;r0=(r0+1)&0xffffff;b=0;fz=fe=0;fv=0;x1=t2;y0=t4;}
{int t1=Y[aty(r0)];y0=t1;}
{int t1=lim(b);u32 t2=r0;r0=(r0+n0)&0xffffff;b=((i64)y0<<32);Y[toy(t2)]=t1;}
{int t1=Y[aty(r0)];y0=t1;}
{int t1=X[0xe];{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;a=(i64)(t1)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=Y[aty(r3)];r4=(r4-1)&0xffffff;if(a>=b){b=a;fc=0;}else fc=1;a=(i64)(t2)<<32;y0=t3;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;x1=t2;}
{int t1=lim(b);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(r0)]=t1;}
{int t1=lim(a);u32 t2=r4;r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;X[tox(t2)]=t1;}
{int t1=sx(b>>32);Y[toy(r4)]=t1;}
{int t1=lim(a);u32 t2=r7;u32 t3=r0;int t4=Y[aty(t3)];r7=(r7+n7)&0xffffff;r0=(r0-1)&0xffffff;a=0;fz=fe=0;fv=0;X[tox(t2)]=t1;y0=t4;}
{int t1=X[atx(r0)];{u64 q=((i64)y0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=t1;}
{int t1=X[0xb];fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x1=t1;}
{int t1=lim(a);u32 t2=r3;r3=(r3+n3)&0xffffff;Y[toy(t2)]=t1;}
{int t1=sx(b>>32);u32 t2=r0;r0=(r0-1)&0xffffff;set1(b,(int)(b>>32)&(x1));fz=sx(b>>32);fv=0;Y[toy(t2)]=t1;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0-1)&0xffffff;r5=(t2)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+n0)&0xffffff;r1=(t2)&0xffffff;}
{int t1=sx(b>>32);X[tox(r4)]=t1;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=(r4+1)&0xffffff;r0=(r0+n0)&0xffffff;a=(i64)(t2)<<32;y0=t4;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=(r4+1)&0xffffff;r0=(r0+1)&0xffffff;{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x0=t2;y0=t4;}
if(fz!=0){SPILL;S.call(r1,1);return;}
goto L310;
L2d4:;if(++spins>64){SPILL;S.trap(0x2d4);S.call(r1,1);return;}{r4=(r4-1)&0xffffff;b=0;fz=fe=0;fv=0;}
{r4=(r4-1)&0xffffff;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4-n4)&0xffffff;x0=t2;}
{r3=(r3-n3)&0xffffff;set1(a,(int)(a>>32)^(x0));fz=sx(a>>32);fv=0;}
{int t1=x0;X[0xf]=t1;}
L2d9:;{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+1)&0xffffff;{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4-1)&0xffffff;{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r1=(t2)&0xffffff;}
{int t1=X[0xc];{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=t1;}
{int t1=y0;int t2=lim(b);u32 t3=r4;r4=(r4+n4)&0xffffff;{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t1)<<32;Y[toy(t3)]=t2;}
{r0=(r0-n0)&0xffffff;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0-1)&0xffffff;y0=t2;}
{int t1=sx(r5);n5=(t1)&0xffffff;}
{int t1=sx(a>>32);{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r5=(t1)&0xffffff;}
{int t1=X[0xe];a=(i64)(t1)<<32;}
{int t1=sx(r3);if(a>=b){b=a;fc=0;}else fc=1;r2=(t1)&0xffffff;}
{r3=(r3+n3)&0xffffff;}
{int t1=lim(b);y0=t1;}
{int t1=lim(b);u32 t2=r0;r0=(r0-1)&0xffffff;{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r2;int t2=X[atx(t1)];r2=agu(r2,sx(1),m2);x0=t2;}
{int t1=sx(b>>32);x1=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=x1;u32 t2=r4;r4=(r4+1)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{int t1=X[atx(r5)];u32 t2=r2;int t3=Y[aty(t2)];r2=agu(r2,-sx(1),m2);x0=t1;b=(i64)(t3)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(1),m2);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{a=((i64)x1<<32);x0=773;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r-0xe)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);r4=(r4+1)&0xffffff;{u64 q=((i64)y0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t2;Y[toy(r2)]=t3;}
{int t1=X[atx(r0)];x0=t1;}
{int t1=X[0xb];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t1;}
{int t1=sx(n5);r5=(t1)&0xffffff;}
{int t1=sx(a>>32);u32 t2=r0;r0=(r0+n0)&0xffffff;set1(a,(int)(a>>32)&(x1));fz=sx(a>>32);fv=0;Y[toy(t2)]=t1;}
{int t1=sx(a>>32);u32 t2=r0;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=sx(a>>32);a=(i64)(t1)<<32;}
{r0=(r0+1)&0xffffff;{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0){SPILL;S.call(r1,1);return;}
goto L310;
L310:;{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r0=(r0-1)&0xffffff;r4=(r4-1)&0xffffff;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r0=(r0-1)&0xffffff;r4=(r4-1)&0xffffff;x0=t2;y0=t4;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0-n0)&0xffffff;b=(i64)(t2)<<32;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+n0)&0xffffff;y0=t2;}
{int t1=X[0xb];set1(a,(int)(a>>32)^(y0));fz=sx(a>>32);fv=0;x0=t1;}
{r3=(r3-n3)&0xffffff;set1(b,(int)(b>>32)&(x0));fz=sx(b>>32);fv=0;}
{int t1=X[0xc];{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;y0=t1;}
{{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=713;}
{int t1=sx(r5);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;n5=(t1)&0xffffff;}
{int t1=sx(r3);{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r2=(t1)&0xffffff;}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=(r-0xd)&0xffffff;}X[tox(t2)]=t1;}
{int t1=sx(a>>32);r5=(t1)&0xffffff;}
{r3=(r3+n3)&0xffffff;}
{r2=agu(r2,sx(1),m2);}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=sx(b>>32);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x1=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;b=(i64)(t4)<<32;}
{int t1=x1;u32 t2=r4;int t3=lim(a);u32 t4=r2;r4=(r4+1)&0xffffff;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r2;r4=(r4+1)&0xffffff;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{int t1=X[atx(r5)];u32 t2=r2;int t3=Y[aty(t2)];r2=agu(r2,-sx(1),m2);x0=t1;b=(i64)(t3)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(1),m2);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{int t1=sx(n5);a=((i64)x1<<32);r5=(t1)&0xffffff;}
{int t1=sx(r4);r0=(t1)&0xffffff;}
{int t1=lim(b);{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;Y[toy(r2)]=t1;}
if(fz!=0){SPILL;S.call(r1,1);return;}
goto L2d4;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n2=n2;S.n3=n3;S.n4=n4;S.n5=n5;S.n7=n7;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n2=S.n2;n3=S.n3;n4=S.n4;n5=S.n5;n7=S.n7;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a0_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n2=S.n2;u32 n3=S.n3;u32 n4=S.n4;u32 n5=S.n5;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int spins=0;int*const X=S.X;int*const Y=S.Y;
{u32 t1=r4;{u32&r=t1;r=modu(r,-sx(0x7),0x17);}int t2=X[atx(t1)];x0=t2;}
{b=0;fz=fe=0;fv=0;a=(i64)(773)<<32;}
{int t1=X[0xf];{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x0=t1;}
if(fz==0)goto L2b0;
{int t1=X[0xd];b=0;fz=fe=0;fv=0;a=(i64)(t1)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=modu(r4,sx(n4),0x17);r0=modu(r0,sx(1),0x17);set1(a,(int)(a>>32)&(x0));fz=sx(a>>32);fv=0;x0=t2;y0=t4;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=Y[aty(r3)];r4=modu(r4,-sx(1),0x17);x1=t2;y0=t3;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);r4=modu(r4,-sx(1),0x17);b=((i64)x1<<32);x1=t2;Y[toy(r3)]=t3;}
{u32 t1=r0;int t2=X[atx(t1)];r0=modu(r0,sx(1),0x17);fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;r1=(t2)&0xffffff;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=modu(r0,sx(n0),0x17);r5=(t2)&0xffffff;}
{int t1=lim(b);u32 t2=r0;u32 t3=r4;int t4=Y[aty(t3)];r0=modu(r0,sx(n0),0x17);r4=modu(r4,-sx(1),0x17);fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;X[tox(t2)]=t1;y0=t4;}
{int t1=X[0xf];x0=t1;}
{r4=modu(r4,-sx(1),0x17);}
{int t1=lim(b);u32 t2=r7;r7=wrap(r7,(int)n7,0x1f);b=0;fz=fe=0;fv=0;X[tox(t2)]=t1;}
goto L2d9;
L2b0:;{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=modu(r4,sx(n4),0x17);r0=modu(r0,sx(1),0x17);b=0;fz=fe=0;fv=0;x1=t2;y0=t4;}
{int t1=Y[aty(r0)];y0=t1;}
{int t1=lim(b);u32 t2=r0;r0=modu(r0,sx(n0),0x17);b=((i64)y0<<32);Y[toy(t2)]=t1;}
{int t1=Y[aty(r0)];y0=t1;}
{int t1=X[0xe];{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;a=(i64)(t1)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=Y[aty(r3)];r4=modu(r4,-sx(1),0x17);if(a>=b){b=a;fc=0;}else fc=1;a=(i64)(t2)<<32;y0=t3;}
{u32 t1=r4;int t2=X[atx(t1)];r4=modu(r4,sx(1),0x17);fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;x1=t2;}
{int t1=lim(b);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(r0)]=t1;}
{int t1=lim(a);u32 t2=r4;r4=modu(r4,sx(1),0x17);fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;X[tox(t2)]=t1;}
{int t1=sx(b>>32);Y[toy(r4)]=t1;}
{int t1=lim(a);u32 t2=r7;u32 t3=r0;int t4=Y[aty(t3)];r7=wrap(r7,(int)n7,0x1f);r0=modu(r0,-sx(1),0x17);a=0;fz=fe=0;fv=0;X[tox(t2)]=t1;y0=t4;}
{int t1=X[atx(r0)];{u64 q=((i64)y0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=t1;}
{int t1=X[0xb];fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x1=t1;}
{int t1=lim(a);u32 t2=r3;r3=wrap(r3,(int)n3,0xf);Y[toy(t2)]=t1;}
{int t1=sx(b>>32);u32 t2=r0;r0=modu(r0,-sx(1),0x17);set1(b,(int)(b>>32)&(x1));fz=sx(b>>32);fv=0;Y[toy(t2)]=t1;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=modu(r0,-sx(1),0x17);r5=(t2)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];r0=modu(r0,sx(n0),0x17);r1=(t2)&0xffffff;}
{int t1=sx(b>>32);X[tox(r4)]=t1;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=modu(r4,sx(1),0x17);r0=modu(r0,sx(n0),0x17);a=(i64)(t2)<<32;y0=t4;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=modu(r4,sx(1),0x17);r0=modu(r0,sx(1),0x17);{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x0=t2;y0=t4;}
if(fz!=0){SPILL;S.call(r1,2);return;}
goto L310;
L2d4:;if(++spins>64){SPILL;S.trap(0x2d4);S.call(r1,2);return;}{r4=modu(r4,-sx(1),0x17);b=0;fz=fe=0;fv=0;}
{r4=modu(r4,-sx(1),0x17);}
{u32 t1=r4;int t2=Y[aty(t1)];r4=modu(r4,-sx(n4),0x17);x0=t2;}
{r3=wrap(r3,-(int)n3,0xf);set1(a,(int)(a>>32)^(x0));fz=sx(a>>32);fv=0;}
{int t1=x0;X[0xf]=t1;}
L2d9:;{u32 t1=r4;int t2=Y[aty(t1)];r4=modu(r4,sx(1),0x17);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];r4=modu(r4,-sx(1),0x17);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r1=(t2)&0xffffff;}
{int t1=X[0xc];{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=t1;}
{int t1=y0;int t2=lim(b);u32 t3=r4;r4=modu(r4,sx(n4),0x17);{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t1)<<32;Y[toy(t3)]=t2;}
{r0=modu(r0,-sx(n0),0x17);}
{u32 t1=r0;int t2=Y[aty(t1)];r0=modu(r0,-sx(1),0x17);y0=t2;}
{int t1=sx(r5);n5=(t1)&0xffffff;}
{int t1=sx(a>>32);{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r5=(t1)&0xffffff;}
{int t1=X[0xe];a=(i64)(t1)<<32;}
{int t1=sx(r3);if(a>=b){b=a;fc=0;}else fc=1;r2=(t1)&0xffffff;}
{r3=wrap(r3,(int)n3,0xf);}
{int t1=lim(b);y0=t1;}
{int t1=lim(b);u32 t2=r0;r0=modu(r0,-sx(1),0x17);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r2;int t2=X[atx(t1)];r2=wrap(r2,1,0x7);x0=t2;}
{int t1=sx(b>>32);x1=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,1,0x7);x0=t2;a=(i64)(t4)<<32;}
{int t1=x1;u32 t2=r4;r4=modu(r4,sx(1),0x17);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{int t1=X[atx(r5)];u32 t2=r2;int t3=Y[aty(t2)];r2=wrap(r2,-1,0x7);x0=t1;b=(i64)(t3)<<32;}
{int t1=lim(a);u32 t2=r2;r2=wrap(r2,1,0x7);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{a=((i64)x1<<32);x0=773;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=modu(r,-sx(0xe),0x17);}X[tox(t2)]=t1;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);r4=modu(r4,sx(1),0x17);{u64 q=((i64)y0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t2;Y[toy(r2)]=t3;}
{int t1=X[atx(r0)];x0=t1;}
{int t1=X[0xb];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t1;}
{int t1=sx(n5);r5=(t1)&0xffffff;}
{int t1=sx(a>>32);u32 t2=r0;r0=modu(r0,sx(n0),0x17);set1(a,(int)(a>>32)&(x1));fz=sx(a>>32);fv=0;Y[toy(t2)]=t1;}
{int t1=sx(a>>32);u32 t2=r0;r0=modu(r0,sx(1),0x17);X[tox(t2)]=t1;}
{int t1=sx(a>>32);a=(i64)(t1)<<32;}
{r0=modu(r0,sx(1),0x17);{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0){SPILL;S.call(r1,2);return;}
goto L310;
L310:;{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r0=modu(r0,-sx(1),0x17);r4=modu(r4,-sx(1),0x17);x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r0=modu(r0,-sx(1),0x17);r4=modu(r4,-sx(1),0x17);x0=t2;y0=t4;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=modu(r0,-sx(n0),0x17);b=(i64)(t2)<<32;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=modu(r0,sx(n0),0x17);y0=t2;}
{int t1=X[0xb];set1(a,(int)(a>>32)^(y0));fz=sx(a>>32);fv=0;x0=t1;}
{r3=wrap(r3,-(int)n3,0xf);set1(b,(int)(b>>32)&(x0));fz=sx(b>>32);fv=0;}
{int t1=X[0xc];{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;y0=t1;}
{{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=713;}
{int t1=sx(r5);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;n5=(t1)&0xffffff;}
{int t1=sx(r3);{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r2=(t1)&0xffffff;}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=modu(r,-sx(0xd),0x17);}X[tox(t2)]=t1;}
{int t1=sx(a>>32);r5=(t1)&0xffffff;}
{r3=wrap(r3,(int)n3,0xf);}
{r2=wrap(r2,1,0x7);}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,1,0x7);x0=t2;a=(i64)(t4)<<32;}
{int t1=sx(b>>32);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x1=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);x0=t2;b=(i64)(t4)<<32;}
{int t1=x1;u32 t2=r4;int t3=lim(a);u32 t4=r2;r4=modu(r4,sx(1),0x17);r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);x0=t2;a=(i64)(t4)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r2;r4=modu(r4,sx(1),0x17);r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{int t1=X[atx(r5)];u32 t2=r2;int t3=Y[aty(t2)];r2=wrap(r2,-1,0x7);x0=t1;b=(i64)(t3)<<32;}
{int t1=lim(a);u32 t2=r2;r2=wrap(r2,1,0x7);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{int t1=sx(n5);a=((i64)x1<<32);r5=(t1)&0xffffff;}
{int t1=sx(r4);r0=(t1)&0xffffff;}
{int t1=lim(b);{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;Y[toy(r2)]=t1;}
if(fz!=0){SPILL;S.call(r1,2);return;}
goto L2d4;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n2=n2;S.n3=n3;S.n4=n4;S.n5=n5;S.n7=n7;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n2=S.n2;n3=S.n3;n4=S.n4;n5=S.n5;n7=S.n7;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a0_3(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n2=S.n2;u32 n3=S.n3;u32 n4=S.n4;u32 n5=S.n5;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int spins=0;int*const X=S.X;int*const Y=S.Y;
{u32 t1=r4;{u32&r=t1;r=(r-0x7)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{b=0;fz=fe=0;fv=0;a=(i64)(773)<<32;}
{int t1=X[0xf];{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x0=t1;}
if(fz==0)goto L2b0;
{int t1=X[0xd];b=0;fz=fe=0;fv=0;a=(i64)(t1)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=(r4+n4)&0xffffff;r0=(r0+1)&0xffffff;set1(a,(int)(a>>32)&(x0));fz=sx(a>>32);fv=0;x0=t2;y0=t4;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=Y[aty(r3)];r4=(r4-1)&0xffffff;x1=t2;y0=t3;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);r4=(r4-1)&0xffffff;b=((i64)x1<<32);x1=t2;Y[toy(r3)]=t3;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;r1=(t2)&0xffffff;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+n0)&0xffffff;r5=(t2)&0xffffff;}
{int t1=lim(b);u32 t2=r0;u32 t3=r4;int t4=Y[aty(t3)];r0=(r0+n0)&0xffffff;r4=(r4-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;X[tox(t2)]=t1;y0=t4;}
{int t1=X[0xf];x0=t1;}
{r4=(r4-1)&0xffffff;}
{int t1=lim(b);u32 t2=r7;r7=(r7+n7)&0xffffff;b=0;fz=fe=0;fv=0;X[tox(t2)]=t1;}
goto L2d9;
L2b0:;{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=(r4+n4)&0xffffff;r0=(r0+1)&0xffffff;b=0;fz=fe=0;fv=0;x1=t2;y0=t4;}
{int t1=Y[aty(r0)];y0=t1;}
{int t1=lim(b);u32 t2=r0;r0=(r0+n0)&0xffffff;b=((i64)y0<<32);Y[toy(t2)]=t1;}
{int t1=Y[aty(r0)];y0=t1;}
{int t1=X[0xe];{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;a=(i64)(t1)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=Y[aty(r3)];r4=(r4-1)&0xffffff;if(a>=b){b=a;fc=0;}else fc=1;a=(i64)(t2)<<32;y0=t3;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;x1=t2;}
{int t1=lim(b);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(r0)]=t1;}
{int t1=lim(a);u32 t2=r4;r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;X[tox(t2)]=t1;}
{int t1=sx(b>>32);Y[toy(r4)]=t1;}
{int t1=lim(a);u32 t2=r7;u32 t3=r0;int t4=Y[aty(t3)];r7=(r7+n7)&0xffffff;r0=(r0-1)&0xffffff;a=0;fz=fe=0;fv=0;X[tox(t2)]=t1;y0=t4;}
{int t1=X[atx(r0)];{u64 q=((i64)y0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=t1;}
{int t1=X[0xb];fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x1=t1;}
{int t1=lim(a);u32 t2=r3;r3=wrap(r3,(int)n3,0xf);Y[toy(t2)]=t1;}
{int t1=sx(b>>32);u32 t2=r0;r0=(r0-1)&0xffffff;set1(b,(int)(b>>32)&(x1));fz=sx(b>>32);fv=0;Y[toy(t2)]=t1;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0-1)&0xffffff;r5=(t2)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+n0)&0xffffff;r1=(t2)&0xffffff;}
{int t1=sx(b>>32);X[tox(r4)]=t1;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=(r4+1)&0xffffff;r0=(r0+n0)&0xffffff;a=(i64)(t2)<<32;y0=t4;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=(r4+1)&0xffffff;r0=(r0+1)&0xffffff;{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x0=t2;y0=t4;}
if(fz!=0){SPILL;S.call(r1,3);return;}
goto L310;
L2d4:;if(++spins>64){SPILL;S.trap(0x2d4);S.call(r1,3);return;}{r4=(r4-1)&0xffffff;b=0;fz=fe=0;fv=0;}
{r4=(r4-1)&0xffffff;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4-n4)&0xffffff;x0=t2;}
{r3=wrap(r3,-(int)n3,0xf);set1(a,(int)(a>>32)^(x0));fz=sx(a>>32);fv=0;}
{int t1=x0;X[0xf]=t1;}
L2d9:;{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+1)&0xffffff;{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4-1)&0xffffff;{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r1=(t2)&0xffffff;}
{int t1=X[0xc];{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=t1;}
{int t1=y0;int t2=lim(b);u32 t3=r4;r4=(r4+n4)&0xffffff;{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t1)<<32;Y[toy(t3)]=t2;}
{r0=(r0-n0)&0xffffff;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0-1)&0xffffff;y0=t2;}
{int t1=sx(r5);n5=(t1)&0xffffff;}
{int t1=sx(a>>32);{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r5=(t1)&0xffffff;}
{int t1=X[0xe];a=(i64)(t1)<<32;}
{int t1=sx(r3);if(a>=b){b=a;fc=0;}else fc=1;r2=(t1)&0xffffff;}
{r3=wrap(r3,(int)n3,0xf);}
{int t1=lim(b);y0=t1;}
{int t1=lim(b);u32 t2=r0;r0=(r0-1)&0xffffff;{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2+1)&0xffffff;x0=t2;}
{int t1=sx(b>>32);x1=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2+1)&0xffffff;x0=t2;a=(i64)(t4)<<32;}
{int t1=x1;u32 t2=r4;r4=(r4+1)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{int t1=X[atx(r5)];u32 t2=r2;int t3=Y[aty(t2)];r2=(r2-1)&0xffffff;x0=t1;b=(i64)(t3)<<32;}
{int t1=lim(a);u32 t2=r2;r2=(r2+1)&0xffffff;{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{a=((i64)x1<<32);x0=773;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r-0xe)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);r4=(r4+1)&0xffffff;{u64 q=((i64)y0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t2;Y[toy(r2)]=t3;}
{int t1=X[atx(r0)];x0=t1;}
{int t1=X[0xb];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t1;}
{int t1=sx(n5);r5=(t1)&0xffffff;}
{int t1=sx(a>>32);u32 t2=r0;r0=(r0+n0)&0xffffff;set1(a,(int)(a>>32)&(x1));fz=sx(a>>32);fv=0;Y[toy(t2)]=t1;}
{int t1=sx(a>>32);u32 t2=r0;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=sx(a>>32);a=(i64)(t1)<<32;}
{r0=(r0+1)&0xffffff;{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0){SPILL;S.call(r1,3);return;}
goto L310;
L310:;{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r0=(r0-1)&0xffffff;r4=(r4-1)&0xffffff;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r0=(r0-1)&0xffffff;r4=(r4-1)&0xffffff;x0=t2;y0=t4;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0-n0)&0xffffff;b=(i64)(t2)<<32;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+n0)&0xffffff;y0=t2;}
{int t1=X[0xb];set1(a,(int)(a>>32)^(y0));fz=sx(a>>32);fv=0;x0=t1;}
{r3=wrap(r3,-(int)n3,0xf);set1(b,(int)(b>>32)&(x0));fz=sx(b>>32);fv=0;}
{int t1=X[0xc];{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;y0=t1;}
{{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=713;}
{int t1=sx(r5);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;n5=(t1)&0xffffff;}
{int t1=sx(r3);{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r2=(t1)&0xffffff;}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=(r-0xd)&0xffffff;}X[tox(t2)]=t1;}
{int t1=sx(a>>32);r5=(t1)&0xffffff;}
{r3=wrap(r3,(int)n3,0xf);}
{r2=(r2+1)&0xffffff;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2+1)&0xffffff;x0=t2;a=(i64)(t4)<<32;}
{int t1=sx(b>>32);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x1=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;x0=t2;b=(i64)(t4)<<32;}
{int t1=x1;u32 t2=r4;int t3=lim(a);u32 t4=r2;r4=(r4+1)&0xffffff;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;x0=t2;a=(i64)(t4)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r2;r4=(r4+1)&0xffffff;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{int t1=X[atx(r5)];u32 t2=r2;int t3=Y[aty(t2)];r2=(r2-1)&0xffffff;x0=t1;b=(i64)(t3)<<32;}
{int t1=lim(a);u32 t2=r2;r2=(r2+1)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{int t1=sx(n5);a=((i64)x1<<32);r5=(t1)&0xffffff;}
{int t1=sx(r4);r0=(t1)&0xffffff;}
{int t1=lim(b);{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;Y[toy(r2)]=t1;}
if(fz!=0){SPILL;S.call(r1,3);return;}
goto L2d4;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n2=n2;S.n3=n3;S.n4=n4;S.n5=n5;S.n7=n7;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n2=S.n2;n3=S.n3;n4=S.n4;n5=S.n5;n7=S.n7;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a0_4(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n2=S.n2;u32 n3=S.n3;u32 n4=S.n4;u32 n5=S.n5;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int spins=0;int*const X=S.X;int*const Y=S.Y;
{u32 t1=r4;{u32&r=t1;r=wrap(r,-0x7,0x1f);}int t2=X[atx(t1)];x0=t2;}
{b=0;fz=fe=0;fv=0;a=(i64)(773)<<32;}
{int t1=X[0xf];{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x0=t1;}
if(fz==0)goto L2b0;
{int t1=X[0xd];b=0;fz=fe=0;fv=0;a=(i64)(t1)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=wrap(r4,(int)n4,0x1f);r0=wrap(r0,1,0x1f);set1(a,(int)(a>>32)&(x0));fz=sx(a>>32);fv=0;x0=t2;y0=t4;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=Y[aty(r3)];r4=wrap(r4,-1,0x1f);x1=t2;y0=t3;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);r4=wrap(r4,-1,0x1f);b=((i64)x1<<32);x1=t2;Y[toy(r3)]=t3;}
{u32 t1=r0;int t2=X[atx(t1)];r0=wrap(r0,1,0x1f);fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;r1=(t2)&0xffffff;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=wrap(r0,(int)n0,0x1f);r5=(t2)&0xffffff;}
{int t1=lim(b);u32 t2=r0;u32 t3=r4;int t4=Y[aty(t3)];r0=wrap(r0,(int)n0,0x1f);r4=wrap(r4,-1,0x1f);fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;X[tox(t2)]=t1;y0=t4;}
{int t1=X[0xf];x0=t1;}
{r4=wrap(r4,-1,0x1f);}
{int t1=lim(b);u32 t2=r7;r7=modu(r7,sx(n7),0x2f);b=0;fz=fe=0;fv=0;X[tox(t2)]=t1;}
goto L2d9;
L2b0:;{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=wrap(r4,(int)n4,0x1f);r0=wrap(r0,1,0x1f);b=0;fz=fe=0;fv=0;x1=t2;y0=t4;}
{int t1=Y[aty(r0)];y0=t1;}
{int t1=lim(b);u32 t2=r0;r0=wrap(r0,(int)n0,0x1f);b=((i64)y0<<32);Y[toy(t2)]=t1;}
{int t1=Y[aty(r0)];y0=t1;}
{int t1=X[0xe];{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;a=(i64)(t1)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=Y[aty(r3)];r4=wrap(r4,-1,0x1f);if(a>=b){b=a;fc=0;}else fc=1;a=(i64)(t2)<<32;y0=t3;}
{u32 t1=r4;int t2=X[atx(t1)];r4=wrap(r4,1,0x1f);fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;x1=t2;}
{int t1=lim(b);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(r0)]=t1;}
{int t1=lim(a);u32 t2=r4;r4=wrap(r4,1,0x1f);fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;X[tox(t2)]=t1;}
{int t1=sx(b>>32);Y[toy(r4)]=t1;}
{int t1=lim(a);u32 t2=r7;u32 t3=r0;int t4=Y[aty(t3)];r7=modu(r7,sx(n7),0x2f);r0=wrap(r0,-1,0x1f);a=0;fz=fe=0;fv=0;X[tox(t2)]=t1;y0=t4;}
{int t1=X[atx(r0)];{u64 q=((i64)y0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=t1;}
{int t1=X[0xb];fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x1=t1;}
{int t1=lim(a);u32 t2=r3;r3=modu(r3,sx(n3),0x17);Y[toy(t2)]=t1;}
{int t1=sx(b>>32);u32 t2=r0;r0=wrap(r0,-1,0x1f);set1(b,(int)(b>>32)&(x1));fz=sx(b>>32);fv=0;Y[toy(t2)]=t1;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=wrap(r0,-1,0x1f);r5=(t2)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];r0=wrap(r0,(int)n0,0x1f);r1=(t2)&0xffffff;}
{int t1=sx(b>>32);X[tox(r4)]=t1;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=wrap(r4,1,0x1f);r0=wrap(r0,(int)n0,0x1f);a=(i64)(t2)<<32;y0=t4;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=wrap(r4,1,0x1f);r0=wrap(r0,1,0x1f);{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x0=t2;y0=t4;}
if(fz!=0){SPILL;S.call(r1,4);return;}
goto L310;
L2d4:;if(++spins>64){SPILL;S.trap(0x2d4);S.call(r1,4);return;}{r4=wrap(r4,-1,0x1f);b=0;fz=fe=0;fv=0;}
{r4=wrap(r4,-1,0x1f);}
{u32 t1=r4;int t2=Y[aty(t1)];r4=wrap(r4,-(int)n4,0x1f);x0=t2;}
{r3=modu(r3,-sx(n3),0x17);set1(a,(int)(a>>32)^(x0));fz=sx(a>>32);fv=0;}
{int t1=x0;X[0xf]=t1;}
L2d9:;{u32 t1=r4;int t2=Y[aty(t1)];r4=wrap(r4,1,0x1f);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];r4=wrap(r4,-1,0x1f);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r1=(t2)&0xffffff;}
{int t1=X[0xc];{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=t1;}
{int t1=y0;int t2=lim(b);u32 t3=r4;r4=wrap(r4,(int)n4,0x1f);{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t1)<<32;Y[toy(t3)]=t2;}
{r0=wrap(r0,-(int)n0,0x1f);}
{u32 t1=r0;int t2=Y[aty(t1)];r0=wrap(r0,-1,0x1f);y0=t2;}
{int t1=sx(r5);n5=(t1)&0xffffff;}
{int t1=sx(a>>32);{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r5=(t1)&0xffffff;}
{int t1=X[0xe];a=(i64)(t1)<<32;}
{int t1=sx(r3);if(a>=b){b=a;fc=0;}else fc=1;r2=(t1)&0xffffff;}
{r3=modu(r3,sx(n3),0x17);}
{int t1=lim(b);y0=t1;}
{int t1=lim(b);u32 t2=r0;r0=wrap(r0,-1,0x1f);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r2;int t2=X[atx(t1)];r2=wrap(r2,1,0x7);x0=t2;}
{int t1=sx(b>>32);x1=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,1,0x7);x0=t2;a=(i64)(t4)<<32;}
{int t1=x1;u32 t2=r4;r4=wrap(r4,1,0x1f);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{int t1=X[atx(r5)];u32 t2=r2;int t3=Y[aty(t2)];r2=wrap(r2,-1,0x7);x0=t1;b=(i64)(t3)<<32;}
{int t1=lim(a);u32 t2=r2;r2=wrap(r2,1,0x7);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{a=((i64)x1<<32);x0=773;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=wrap(r,-0xe,0x1f);}X[tox(t2)]=t1;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);r4=wrap(r4,1,0x1f);{u64 q=((i64)y0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t2;Y[toy(r2)]=t3;}
{int t1=X[atx(r0)];x0=t1;}
{int t1=X[0xb];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t1;}
{int t1=sx(n5);r5=(t1)&0xffffff;}
{int t1=sx(a>>32);u32 t2=r0;r0=wrap(r0,(int)n0,0x1f);set1(a,(int)(a>>32)&(x1));fz=sx(a>>32);fv=0;Y[toy(t2)]=t1;}
{int t1=sx(a>>32);u32 t2=r0;r0=wrap(r0,1,0x1f);X[tox(t2)]=t1;}
{int t1=sx(a>>32);a=(i64)(t1)<<32;}
{r0=wrap(r0,1,0x1f);{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0){SPILL;S.call(r1,4);return;}
goto L310;
L310:;{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r0=wrap(r0,-1,0x1f);r4=wrap(r4,-1,0x1f);x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r0=wrap(r0,-1,0x1f);r4=wrap(r4,-1,0x1f);x0=t2;y0=t4;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=wrap(r0,-(int)n0,0x1f);b=(i64)(t2)<<32;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=wrap(r0,(int)n0,0x1f);y0=t2;}
{int t1=X[0xb];set1(a,(int)(a>>32)^(y0));fz=sx(a>>32);fv=0;x0=t1;}
{r3=modu(r3,-sx(n3),0x17);set1(b,(int)(b>>32)&(x0));fz=sx(b>>32);fv=0;}
{int t1=X[0xc];{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;y0=t1;}
{{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=713;}
{int t1=sx(r5);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;n5=(t1)&0xffffff;}
{int t1=sx(r3);{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r2=(t1)&0xffffff;}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=wrap(r,-0xd,0x1f);}X[tox(t2)]=t1;}
{int t1=sx(a>>32);r5=(t1)&0xffffff;}
{r3=modu(r3,sx(n3),0x17);}
{r2=wrap(r2,1,0x7);}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,1,0x7);x0=t2;a=(i64)(t4)<<32;}
{int t1=sx(b>>32);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x1=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);x0=t2;b=(i64)(t4)<<32;}
{int t1=x1;u32 t2=r4;int t3=lim(a);u32 t4=r2;r4=wrap(r4,1,0x1f);r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);x0=t2;a=(i64)(t4)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r2;r4=wrap(r4,1,0x1f);r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{int t1=X[atx(r5)];u32 t2=r2;int t3=Y[aty(t2)];r2=wrap(r2,-1,0x7);x0=t1;b=(i64)(t3)<<32;}
{int t1=lim(a);u32 t2=r2;r2=wrap(r2,1,0x7);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{int t1=sx(n5);a=((i64)x1<<32);r5=(t1)&0xffffff;}
{int t1=sx(r4);r0=(t1)&0xffffff;}
{int t1=lim(b);{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;Y[toy(r2)]=t1;}
if(fz!=0){SPILL;S.call(r1,4);return;}
goto L2d4;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n2=n2;S.n3=n3;S.n4=n4;S.n5=n5;S.n7=n7;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n2=S.n2;n3=S.n3;n4=S.n4;n5=S.n5;n7=S.n7;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a0_5(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n2=S.n2;u32 n3=S.n3;u32 n4=S.n4;u32 n5=S.n5;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int spins=0;int*const X=S.X;int*const Y=S.Y;
{u32 t1=r4;{u32&r=t1;r=(r-0x7)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{b=0;fz=fe=0;fv=0;a=(i64)(773)<<32;}
{int t1=X[0xf];{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x0=t1;}
if(fz==0)goto L2b0;
{int t1=X[0xd];b=0;fz=fe=0;fv=0;a=(i64)(t1)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=(r4+n4)&0xffffff;r0=(r0+1)&0xffffff;set1(a,(int)(a>>32)&(x0));fz=sx(a>>32);fv=0;x0=t2;y0=t4;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=Y[aty(r3)];r4=(r4-1)&0xffffff;x1=t2;y0=t3;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);r4=(r4-1)&0xffffff;b=((i64)x1<<32);x1=t2;Y[toy(r3)]=t3;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;r1=(t2)&0xffffff;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+n0)&0xffffff;r5=(t2)&0xffffff;}
{int t1=lim(b);u32 t2=r0;u32 t3=r4;int t4=Y[aty(t3)];r0=(r0+n0)&0xffffff;r4=(r4-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;X[tox(t2)]=t1;y0=t4;}
{int t1=X[0xf];x0=t1;}
{r4=(r4-1)&0xffffff;}
{int t1=lim(b);u32 t2=r7;r7=(r7+n7)&0xffffff;b=0;fz=fe=0;fv=0;X[tox(t2)]=t1;}
goto L2d9;
L2b0:;{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=(r4+n4)&0xffffff;r0=(r0+1)&0xffffff;b=0;fz=fe=0;fv=0;x1=t2;y0=t4;}
{int t1=Y[aty(r0)];y0=t1;}
{int t1=lim(b);u32 t2=r0;r0=(r0+n0)&0xffffff;b=((i64)y0<<32);Y[toy(t2)]=t1;}
{int t1=Y[aty(r0)];y0=t1;}
{int t1=X[0xe];{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;a=(i64)(t1)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=Y[aty(r3)];r4=(r4-1)&0xffffff;if(a>=b){b=a;fc=0;}else fc=1;a=(i64)(t2)<<32;y0=t3;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;x1=t2;}
{int t1=lim(b);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(r0)]=t1;}
{int t1=lim(a);u32 t2=r4;r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;X[tox(t2)]=t1;}
{int t1=sx(b>>32);Y[toy(r4)]=t1;}
{int t1=lim(a);u32 t2=r7;u32 t3=r0;int t4=Y[aty(t3)];r7=(r7+n7)&0xffffff;r0=(r0-1)&0xffffff;a=0;fz=fe=0;fv=0;X[tox(t2)]=t1;y0=t4;}
{int t1=X[atx(r0)];{u64 q=((i64)y0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=t1;}
{int t1=X[0xb];fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x1=t1;}
{int t1=lim(a);u32 t2=r3;r3=modu(r3,sx(n3),0x17);Y[toy(t2)]=t1;}
{int t1=sx(b>>32);u32 t2=r0;r0=(r0-1)&0xffffff;set1(b,(int)(b>>32)&(x1));fz=sx(b>>32);fv=0;Y[toy(t2)]=t1;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0-1)&0xffffff;r5=(t2)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+n0)&0xffffff;r1=(t2)&0xffffff;}
{int t1=sx(b>>32);X[tox(r4)]=t1;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=(r4+1)&0xffffff;r0=(r0+n0)&0xffffff;a=(i64)(t2)<<32;y0=t4;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=(r4+1)&0xffffff;r0=(r0+1)&0xffffff;{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x0=t2;y0=t4;}
if(fz!=0){SPILL;S.call(r1,5);return;}
goto L310;
L2d4:;if(++spins>64){SPILL;S.trap(0x2d4);S.call(r1,5);return;}{r4=(r4-1)&0xffffff;b=0;fz=fe=0;fv=0;}
{r4=(r4-1)&0xffffff;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4-n4)&0xffffff;x0=t2;}
{r3=modu(r3,-sx(n3),0x17);set1(a,(int)(a>>32)^(x0));fz=sx(a>>32);fv=0;}
{int t1=x0;X[0xf]=t1;}
L2d9:;{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+1)&0xffffff;{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4-1)&0xffffff;{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r1=(t2)&0xffffff;}
{int t1=X[0xc];{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=t1;}
{int t1=y0;int t2=lim(b);u32 t3=r4;r4=(r4+n4)&0xffffff;{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t1)<<32;Y[toy(t3)]=t2;}
{r0=(r0-n0)&0xffffff;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0-1)&0xffffff;y0=t2;}
{int t1=sx(r5);n5=(t1)&0xffffff;}
{int t1=sx(a>>32);{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r5=(t1)&0xffffff;}
{int t1=X[0xe];a=(i64)(t1)<<32;}
{int t1=sx(r3);if(a>=b){b=a;fc=0;}else fc=1;r2=(t1)&0xffffff;}
{r3=modu(r3,sx(n3),0x17);}
{int t1=lim(b);y0=t1;}
{int t1=lim(b);u32 t2=r0;r0=(r0-1)&0xffffff;{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2+1)&0xffffff;x0=t2;}
{int t1=sx(b>>32);x1=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2+1)&0xffffff;x0=t2;a=(i64)(t4)<<32;}
{int t1=x1;u32 t2=r4;r4=(r4+1)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{int t1=X[atx(r5)];u32 t2=r2;int t3=Y[aty(t2)];r2=(r2-1)&0xffffff;x0=t1;b=(i64)(t3)<<32;}
{int t1=lim(a);u32 t2=r2;r2=(r2+1)&0xffffff;{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{a=((i64)x1<<32);x0=773;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r-0xe)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);r4=(r4+1)&0xffffff;{u64 q=((i64)y0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t2;Y[toy(r2)]=t3;}
{int t1=X[atx(r0)];x0=t1;}
{int t1=X[0xb];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t1;}
{int t1=sx(n5);r5=(t1)&0xffffff;}
{int t1=sx(a>>32);u32 t2=r0;r0=(r0+n0)&0xffffff;set1(a,(int)(a>>32)&(x1));fz=sx(a>>32);fv=0;Y[toy(t2)]=t1;}
{int t1=sx(a>>32);u32 t2=r0;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=sx(a>>32);a=(i64)(t1)<<32;}
{r0=(r0+1)&0xffffff;{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0){SPILL;S.call(r1,5);return;}
goto L310;
L310:;{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r0=(r0-1)&0xffffff;r4=(r4-1)&0xffffff;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r0=(r0-1)&0xffffff;r4=(r4-1)&0xffffff;x0=t2;y0=t4;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0-n0)&0xffffff;b=(i64)(t2)<<32;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+n0)&0xffffff;y0=t2;}
{int t1=X[0xb];set1(a,(int)(a>>32)^(y0));fz=sx(a>>32);fv=0;x0=t1;}
{r3=modu(r3,-sx(n3),0x17);set1(b,(int)(b>>32)&(x0));fz=sx(b>>32);fv=0;}
{int t1=X[0xc];{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;y0=t1;}
{{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=713;}
{int t1=sx(r5);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;n5=(t1)&0xffffff;}
{int t1=sx(r3);{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r2=(t1)&0xffffff;}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=(r-0xd)&0xffffff;}X[tox(t2)]=t1;}
{int t1=sx(a>>32);r5=(t1)&0xffffff;}
{r3=modu(r3,sx(n3),0x17);}
{r2=(r2+1)&0xffffff;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2+1)&0xffffff;x0=t2;a=(i64)(t4)<<32;}
{int t1=sx(b>>32);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x1=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;x0=t2;b=(i64)(t4)<<32;}
{int t1=x1;u32 t2=r4;int t3=lim(a);u32 t4=r2;r4=(r4+1)&0xffffff;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;x0=t2;a=(i64)(t4)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r2;r4=(r4+1)&0xffffff;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{int t1=X[atx(r5)];u32 t2=r2;int t3=Y[aty(t2)];r2=(r2-1)&0xffffff;x0=t1;b=(i64)(t3)<<32;}
{int t1=lim(a);u32 t2=r2;r2=(r2+1)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{int t1=sx(n5);a=((i64)x1<<32);r5=(t1)&0xffffff;}
{int t1=sx(r4);r0=(t1)&0xffffff;}
{int t1=lim(b);{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;Y[toy(r2)]=t1;}
if(fz!=0){SPILL;S.call(r1,5);return;}
goto L2d4;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n2=n2;S.n3=n3;S.n4=n4;S.n5=n5;S.n7=n7;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n2=S.n2;n3=S.n3;n4=S.n4;n5=S.n5;n7=S.n7;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a0_6(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n2=S.n2;u32 n3=S.n3;u32 n4=S.n4;u32 n5=S.n5;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int spins=0;int*const X=S.X;int*const Y=S.Y;
{u32 t1=r4;{u32&r=t1;r=wrap(r,-0x7,0xf);}int t2=X[atx(t1)];x0=t2;}
{b=0;fz=fe=0;fv=0;a=(i64)(773)<<32;}
{int t1=X[0xf];{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x0=t1;}
if(fz==0)goto L2b0;
{int t1=X[0xd];b=0;fz=fe=0;fv=0;a=(i64)(t1)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=wrap(r4,(int)n4,0xf);r0=wrap(r0,1,0xf);set1(a,(int)(a>>32)&(x0));fz=sx(a>>32);fv=0;x0=t2;y0=t4;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=Y[aty(r3)];r4=wrap(r4,-1,0xf);x1=t2;y0=t3;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);r4=wrap(r4,-1,0xf);b=((i64)x1<<32);x1=t2;Y[toy(r3)]=t3;}
{u32 t1=r0;int t2=X[atx(t1)];r0=wrap(r0,1,0xf);fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;r1=(t2)&0xffffff;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=wrap(r0,(int)n0,0xf);r5=(t2)&0xffffff;}
{int t1=lim(b);u32 t2=r0;u32 t3=r4;int t4=Y[aty(t3)];r0=wrap(r0,(int)n0,0xf);r4=wrap(r4,-1,0xf);fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;X[tox(t2)]=t1;y0=t4;}
{int t1=X[0xf];x0=t1;}
{r4=wrap(r4,-1,0xf);}
{int t1=lim(b);u32 t2=r7;r7=(r7+n7)&0xffffff;b=0;fz=fe=0;fv=0;X[tox(t2)]=t1;}
goto L2d9;
L2b0:;{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=wrap(r4,(int)n4,0xf);r0=wrap(r0,1,0xf);b=0;fz=fe=0;fv=0;x1=t2;y0=t4;}
{int t1=Y[aty(r0)];y0=t1;}
{int t1=lim(b);u32 t2=r0;r0=wrap(r0,(int)n0,0xf);b=((i64)y0<<32);Y[toy(t2)]=t1;}
{int t1=Y[aty(r0)];y0=t1;}
{int t1=X[0xe];{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;a=(i64)(t1)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=Y[aty(r3)];r4=wrap(r4,-1,0xf);if(a>=b){b=a;fc=0;}else fc=1;a=(i64)(t2)<<32;y0=t3;}
{u32 t1=r4;int t2=X[atx(t1)];r4=wrap(r4,1,0xf);fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;x1=t2;}
{int t1=lim(b);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(r0)]=t1;}
{int t1=lim(a);u32 t2=r4;r4=wrap(r4,1,0xf);fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;X[tox(t2)]=t1;}
{int t1=sx(b>>32);Y[toy(r4)]=t1;}
{int t1=lim(a);u32 t2=r7;u32 t3=r0;int t4=Y[aty(t3)];r7=(r7+n7)&0xffffff;r0=wrap(r0,-1,0xf);a=0;fz=fe=0;fv=0;X[tox(t2)]=t1;y0=t4;}
{int t1=X[atx(r0)];{u64 q=((i64)y0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=t1;}
{int t1=X[0xb];fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x1=t1;}
{int t1=lim(a);u32 t2=r3;r3=wrap(r3,(int)n3,0x7);Y[toy(t2)]=t1;}
{int t1=sx(b>>32);u32 t2=r0;r0=wrap(r0,-1,0xf);set1(b,(int)(b>>32)&(x1));fz=sx(b>>32);fv=0;Y[toy(t2)]=t1;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=wrap(r0,-1,0xf);r5=(t2)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];r0=wrap(r0,(int)n0,0xf);r1=(t2)&0xffffff;}
{int t1=sx(b>>32);X[tox(r4)]=t1;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=wrap(r4,1,0xf);r0=wrap(r0,(int)n0,0xf);a=(i64)(t2)<<32;y0=t4;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=wrap(r4,1,0xf);r0=wrap(r0,1,0xf);{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x0=t2;y0=t4;}
if(fz!=0){SPILL;S.call(r1,6);return;}
goto L310;
L2d4:;if(++spins>64){SPILL;S.trap(0x2d4);S.call(r1,6);return;}{r4=wrap(r4,-1,0xf);b=0;fz=fe=0;fv=0;}
{r4=wrap(r4,-1,0xf);}
{u32 t1=r4;int t2=Y[aty(t1)];r4=wrap(r4,-(int)n4,0xf);x0=t2;}
{r3=wrap(r3,-(int)n3,0x7);set1(a,(int)(a>>32)^(x0));fz=sx(a>>32);fv=0;}
{int t1=x0;X[0xf]=t1;}
L2d9:;{u32 t1=r4;int t2=Y[aty(t1)];r4=wrap(r4,1,0xf);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];r4=wrap(r4,-1,0xf);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r1=(t2)&0xffffff;}
{int t1=X[0xc];{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=t1;}
{int t1=y0;int t2=lim(b);u32 t3=r4;r4=wrap(r4,(int)n4,0xf);{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t1)<<32;Y[toy(t3)]=t2;}
{r0=wrap(r0,-(int)n0,0xf);}
{u32 t1=r0;int t2=Y[aty(t1)];r0=wrap(r0,-1,0xf);y0=t2;}
{int t1=sx(r5);n5=(t1)&0xffffff;}
{int t1=sx(a>>32);{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r5=(t1)&0xffffff;}
{int t1=X[0xe];a=(i64)(t1)<<32;}
{int t1=sx(r3);if(a>=b){b=a;fc=0;}else fc=1;r2=(t1)&0xffffff;}
{r3=wrap(r3,(int)n3,0x7);}
{int t1=lim(b);y0=t1;}
{int t1=lim(b);u32 t2=r0;r0=wrap(r0,-1,0xf);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r2;int t2=X[atx(t1)];r2=wrap(r2,1,0x7);x0=t2;}
{int t1=sx(b>>32);x1=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,1,0x7);x0=t2;a=(i64)(t4)<<32;}
{int t1=x1;u32 t2=r4;r4=wrap(r4,1,0xf);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{int t1=X[atx(r5)];u32 t2=r2;int t3=Y[aty(t2)];r2=wrap(r2,-1,0x7);x0=t1;b=(i64)(t3)<<32;}
{int t1=lim(a);u32 t2=r2;r2=wrap(r2,1,0x7);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{a=((i64)x1<<32);x0=773;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=wrap(r,-0xe,0xf);}X[tox(t2)]=t1;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);r4=wrap(r4,1,0xf);{u64 q=((i64)y0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t2;Y[toy(r2)]=t3;}
{int t1=X[atx(r0)];x0=t1;}
{int t1=X[0xb];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t1;}
{int t1=sx(n5);r5=(t1)&0xffffff;}
{int t1=sx(a>>32);u32 t2=r0;r0=wrap(r0,(int)n0,0xf);set1(a,(int)(a>>32)&(x1));fz=sx(a>>32);fv=0;Y[toy(t2)]=t1;}
{int t1=sx(a>>32);u32 t2=r0;r0=wrap(r0,1,0xf);X[tox(t2)]=t1;}
{int t1=sx(a>>32);a=(i64)(t1)<<32;}
{r0=wrap(r0,1,0xf);{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0){SPILL;S.call(r1,6);return;}
goto L310;
L310:;{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r0=wrap(r0,-1,0xf);r4=wrap(r4,-1,0xf);x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r0=wrap(r0,-1,0xf);r4=wrap(r4,-1,0xf);x0=t2;y0=t4;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=wrap(r0,-(int)n0,0xf);b=(i64)(t2)<<32;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=wrap(r0,(int)n0,0xf);y0=t2;}
{int t1=X[0xb];set1(a,(int)(a>>32)^(y0));fz=sx(a>>32);fv=0;x0=t1;}
{r3=wrap(r3,-(int)n3,0x7);set1(b,(int)(b>>32)&(x0));fz=sx(b>>32);fv=0;}
{int t1=X[0xc];{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;y0=t1;}
{{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=713;}
{int t1=sx(r5);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;n5=(t1)&0xffffff;}
{int t1=sx(r3);{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r2=(t1)&0xffffff;}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=wrap(r,-0xd,0xf);}X[tox(t2)]=t1;}
{int t1=sx(a>>32);r5=(t1)&0xffffff;}
{r3=wrap(r3,(int)n3,0x7);}
{r2=wrap(r2,1,0x7);}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,1,0x7);x0=t2;a=(i64)(t4)<<32;}
{int t1=sx(b>>32);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x1=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);x0=t2;b=(i64)(t4)<<32;}
{int t1=x1;u32 t2=r4;int t3=lim(a);u32 t4=r2;r4=wrap(r4,1,0xf);r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);x0=t2;a=(i64)(t4)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r2;r4=wrap(r4,1,0xf);r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{int t1=X[atx(r5)];u32 t2=r2;int t3=Y[aty(t2)];r2=wrap(r2,-1,0x7);x0=t1;b=(i64)(t3)<<32;}
{int t1=lim(a);u32 t2=r2;r2=wrap(r2,1,0x7);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{int t1=sx(n5);a=((i64)x1<<32);r5=(t1)&0xffffff;}
{int t1=sx(r4);r0=(t1)&0xffffff;}
{int t1=lim(b);{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;Y[toy(r2)]=t1;}
if(fz!=0){SPILL;S.call(r1,6);return;}
goto L2d4;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n2=n2;S.n3=n3;S.n4=n4;S.n5=n5;S.n7=n7;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n2=S.n2;n3=S.n3;n4=S.n4;n5=S.n5;n7=S.n7;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a0_9(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n2=S.n2;u32 n3=S.n3;u32 n4=S.n4;u32 n5=S.n5;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int spins=0;int*const X=S.X;int*const Y=S.Y;
{u32 t1=r4;{u32&r=t1;r=(r-0x7)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{b=0;fz=fe=0;fv=0;a=(i64)(773)<<32;}
{int t1=X[0xf];{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x0=t1;}
if(fz==0)goto L2b0;
{int t1=X[0xd];b=0;fz=fe=0;fv=0;a=(i64)(t1)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=(r4+n4)&0xffffff;r0=(r0+1)&0xffffff;set1(a,(int)(a>>32)&(x0));fz=sx(a>>32);fv=0;x0=t2;y0=t4;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=Y[aty(r3)];r4=(r4-1)&0xffffff;x1=t2;y0=t3;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);r4=(r4-1)&0xffffff;b=((i64)x1<<32);x1=t2;Y[toy(r3)]=t3;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;r1=(t2)&0xffffff;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+n0)&0xffffff;r5=(t2)&0xffffff;}
{int t1=lim(b);u32 t2=r0;u32 t3=r4;int t4=Y[aty(t3)];r0=(r0+n0)&0xffffff;r4=(r4-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;X[tox(t2)]=t1;y0=t4;}
{int t1=X[0xf];x0=t1;}
{r4=(r4-1)&0xffffff;}
{int t1=lim(b);u32 t2=r7;r7=(r7+n7)&0xffffff;b=0;fz=fe=0;fv=0;X[tox(t2)]=t1;}
goto L2d9;
L2b0:;{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=(r4+n4)&0xffffff;r0=(r0+1)&0xffffff;b=0;fz=fe=0;fv=0;x1=t2;y0=t4;}
{int t1=Y[aty(r0)];y0=t1;}
{int t1=lim(b);u32 t2=r0;r0=(r0+n0)&0xffffff;b=((i64)y0<<32);Y[toy(t2)]=t1;}
{int t1=Y[aty(r0)];y0=t1;}
{int t1=X[0xe];{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;a=(i64)(t1)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=Y[aty(r3)];r4=(r4-1)&0xffffff;if(a>=b){b=a;fc=0;}else fc=1;a=(i64)(t2)<<32;y0=t3;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;x1=t2;}
{int t1=lim(b);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(r0)]=t1;}
{int t1=lim(a);u32 t2=r4;r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;X[tox(t2)]=t1;}
{int t1=sx(b>>32);Y[toy(r4)]=t1;}
{int t1=lim(a);u32 t2=r7;u32 t3=r0;int t4=Y[aty(t3)];r7=(r7+n7)&0xffffff;r0=(r0-1)&0xffffff;a=0;fz=fe=0;fv=0;X[tox(t2)]=t1;y0=t4;}
{int t1=X[atx(r0)];{u64 q=((i64)y0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=t1;}
{int t1=X[0xb];fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x1=t1;}
{int t1=lim(a);u32 t2=r3;r3=modu(r3,sx(n3),0x17);Y[toy(t2)]=t1;}
{int t1=sx(b>>32);u32 t2=r0;r0=(r0-1)&0xffffff;set1(b,(int)(b>>32)&(x1));fz=sx(b>>32);fv=0;Y[toy(t2)]=t1;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0-1)&0xffffff;r5=(t2)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+n0)&0xffffff;r1=(t2)&0xffffff;}
{int t1=sx(b>>32);X[tox(r4)]=t1;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=(r4+1)&0xffffff;r0=(r0+n0)&0xffffff;a=(i64)(t2)<<32;y0=t4;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=(r4+1)&0xffffff;r0=(r0+1)&0xffffff;{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x0=t2;y0=t4;}
if(fz!=0){SPILL;S.call(r1,9);return;}
goto L310;
L2d4:;if(++spins>64){SPILL;S.trap(0x2d4);S.call(r1,9);return;}{r4=(r4-1)&0xffffff;b=0;fz=fe=0;fv=0;}
{r4=(r4-1)&0xffffff;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4-n4)&0xffffff;x0=t2;}
{r3=modu(r3,-sx(n3),0x17);set1(a,(int)(a>>32)^(x0));fz=sx(a>>32);fv=0;}
{int t1=x0;X[0xf]=t1;}
L2d9:;{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+1)&0xffffff;{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4-1)&0xffffff;{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r1=(t2)&0xffffff;}
{int t1=X[0xc];{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=t1;}
{int t1=y0;int t2=lim(b);u32 t3=r4;r4=(r4+n4)&0xffffff;{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t1)<<32;Y[toy(t3)]=t2;}
{r0=(r0-n0)&0xffffff;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0-1)&0xffffff;y0=t2;}
{int t1=sx(r5);n5=(t1)&0xffffff;}
{int t1=sx(a>>32);{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r5=(t1)&0xffffff;}
{int t1=X[0xe];a=(i64)(t1)<<32;}
{int t1=sx(r3);if(a>=b){b=a;fc=0;}else fc=1;r2=(t1)&0xffffff;}
{r3=modu(r3,sx(n3),0x17);}
{int t1=lim(b);y0=t1;}
{int t1=lim(b);u32 t2=r0;r0=(r0-1)&0xffffff;{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r2;int t2=X[atx(t1)];r2=agu(r2,sx(1),m2);x0=t2;}
{int t1=sx(b>>32);x1=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=x1;u32 t2=r4;r4=(r4+1)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{int t1=X[atx(r5)];u32 t2=r2;int t3=Y[aty(t2)];r2=agu(r2,-sx(1),m2);x0=t1;b=(i64)(t3)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(1),m2);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{a=((i64)x1<<32);x0=773;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r-0xe)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);r4=(r4+1)&0xffffff;{u64 q=((i64)y0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t2;Y[toy(r2)]=t3;}
{int t1=X[atx(r0)];x0=t1;}
{int t1=X[0xb];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t1;}
{int t1=sx(n5);r5=(t1)&0xffffff;}
{int t1=sx(a>>32);u32 t2=r0;r0=(r0+n0)&0xffffff;set1(a,(int)(a>>32)&(x1));fz=sx(a>>32);fv=0;Y[toy(t2)]=t1;}
{int t1=sx(a>>32);u32 t2=r0;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=sx(a>>32);a=(i64)(t1)<<32;}
{r0=(r0+1)&0xffffff;{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0){SPILL;S.call(r1,9);return;}
goto L310;
L310:;{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r0=(r0-1)&0xffffff;r4=(r4-1)&0xffffff;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r0=(r0-1)&0xffffff;r4=(r4-1)&0xffffff;x0=t2;y0=t4;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0-n0)&0xffffff;b=(i64)(t2)<<32;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+n0)&0xffffff;y0=t2;}
{int t1=X[0xb];set1(a,(int)(a>>32)^(y0));fz=sx(a>>32);fv=0;x0=t1;}
{r3=modu(r3,-sx(n3),0x17);set1(b,(int)(b>>32)&(x0));fz=sx(b>>32);fv=0;}
{int t1=X[0xc];{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;y0=t1;}
{{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=713;}
{int t1=sx(r5);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;n5=(t1)&0xffffff;}
{int t1=sx(r3);{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r2=(t1)&0xffffff;}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=(r-0xd)&0xffffff;}X[tox(t2)]=t1;}
{int t1=sx(a>>32);r5=(t1)&0xffffff;}
{r3=modu(r3,sx(n3),0x17);}
{r2=agu(r2,sx(1),m2);}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=sx(b>>32);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x1=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;b=(i64)(t4)<<32;}
{int t1=x1;u32 t2=r4;int t3=lim(a);u32 t4=r2;r4=(r4+1)&0xffffff;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r2;r4=(r4+1)&0xffffff;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{int t1=X[atx(r5)];u32 t2=r2;int t3=Y[aty(t2)];r2=agu(r2,-sx(1),m2);x0=t1;b=(i64)(t3)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(1),m2);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{int t1=sx(n5);a=((i64)x1<<32);r5=(t1)&0xffffff;}
{int t1=sx(r4);r0=(t1)&0xffffff;}
{int t1=lim(b);{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;Y[toy(r2)]=t1;}
if(fz!=0){SPILL;S.call(r1,9);return;}
goto L2d4;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n2=n2;S.n3=n3;S.n4=n4;S.n5=n5;S.n7=n7;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n2=S.n2;n3=S.n3;n4=S.n4;n5=S.n5;n7=S.n7;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a0_10(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n2=S.n2;u32 n3=S.n3;u32 n4=S.n4;u32 n5=S.n5;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int spins=0;int*const X=S.X;int*const Y=S.Y;
{u32 t1=r4;{u32&r=t1;r=(r-0x7)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{b=0;fz=fe=0;fv=0;a=(i64)(773)<<32;}
{int t1=X[0xf];{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x0=t1;}
if(fz==0)goto L2b0;
{int t1=X[0xd];b=0;fz=fe=0;fv=0;a=(i64)(t1)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=(r4+n4)&0xffffff;r0=(r0+1)&0xffffff;set1(a,(int)(a>>32)&(x0));fz=sx(a>>32);fv=0;x0=t2;y0=t4;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=Y[aty(r3)];r4=(r4-1)&0xffffff;x1=t2;y0=t3;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);r4=(r4-1)&0xffffff;b=((i64)x1<<32);x1=t2;Y[toy(r3)]=t3;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;r1=(t2)&0xffffff;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+n0)&0xffffff;r5=(t2)&0xffffff;}
{int t1=lim(b);u32 t2=r0;u32 t3=r4;int t4=Y[aty(t3)];r0=(r0+n0)&0xffffff;r4=(r4-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;X[tox(t2)]=t1;y0=t4;}
{int t1=X[0xf];x0=t1;}
{r4=(r4-1)&0xffffff;}
{int t1=lim(b);u32 t2=r7;r7=(r7+n7)&0xffffff;b=0;fz=fe=0;fv=0;X[tox(t2)]=t1;}
goto L2d9;
L2b0:;{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=(r4+n4)&0xffffff;r0=(r0+1)&0xffffff;b=0;fz=fe=0;fv=0;x1=t2;y0=t4;}
{int t1=Y[aty(r0)];y0=t1;}
{int t1=lim(b);u32 t2=r0;r0=(r0+n0)&0xffffff;b=((i64)y0<<32);Y[toy(t2)]=t1;}
{int t1=Y[aty(r0)];y0=t1;}
{int t1=X[0xe];{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;a=(i64)(t1)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=Y[aty(r3)];r4=(r4-1)&0xffffff;if(a>=b){b=a;fc=0;}else fc=1;a=(i64)(t2)<<32;y0=t3;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;x1=t2;}
{int t1=lim(b);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(r0)]=t1;}
{int t1=lim(a);u32 t2=r4;r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;X[tox(t2)]=t1;}
{int t1=sx(b>>32);Y[toy(r4)]=t1;}
{int t1=lim(a);u32 t2=r7;u32 t3=r0;int t4=Y[aty(t3)];r7=(r7+n7)&0xffffff;r0=(r0-1)&0xffffff;a=0;fz=fe=0;fv=0;X[tox(t2)]=t1;y0=t4;}
{int t1=X[atx(r0)];{u64 q=((i64)y0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=t1;}
{int t1=X[0xb];fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x1=t1;}
{int t1=lim(a);u32 t2=r3;r3=wrap(r3,(int)n3,0xf);Y[toy(t2)]=t1;}
{int t1=sx(b>>32);u32 t2=r0;r0=(r0-1)&0xffffff;set1(b,(int)(b>>32)&(x1));fz=sx(b>>32);fv=0;Y[toy(t2)]=t1;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0-1)&0xffffff;r5=(t2)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+n0)&0xffffff;r1=(t2)&0xffffff;}
{int t1=sx(b>>32);X[tox(r4)]=t1;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=(r4+1)&0xffffff;r0=(r0+n0)&0xffffff;a=(i64)(t2)<<32;y0=t4;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=(r4+1)&0xffffff;r0=(r0+1)&0xffffff;{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x0=t2;y0=t4;}
if(fz!=0){SPILL;S.call(r1,10);return;}
goto L310;
L2d4:;if(++spins>64){SPILL;S.trap(0x2d4);S.call(r1,10);return;}{r4=(r4-1)&0xffffff;b=0;fz=fe=0;fv=0;}
{r4=(r4-1)&0xffffff;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4-n4)&0xffffff;x0=t2;}
{r3=wrap(r3,-(int)n3,0xf);set1(a,(int)(a>>32)^(x0));fz=sx(a>>32);fv=0;}
{int t1=x0;X[0xf]=t1;}
L2d9:;{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+1)&0xffffff;{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4-1)&0xffffff;{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r1=(t2)&0xffffff;}
{int t1=X[0xc];{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=t1;}
{int t1=y0;int t2=lim(b);u32 t3=r4;r4=(r4+n4)&0xffffff;{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t1)<<32;Y[toy(t3)]=t2;}
{r0=(r0-n0)&0xffffff;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0-1)&0xffffff;y0=t2;}
{int t1=sx(r5);n5=(t1)&0xffffff;}
{int t1=sx(a>>32);{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r5=(t1)&0xffffff;}
{int t1=X[0xe];a=(i64)(t1)<<32;}
{int t1=sx(r3);if(a>=b){b=a;fc=0;}else fc=1;r2=(t1)&0xffffff;}
{r3=wrap(r3,(int)n3,0xf);}
{int t1=lim(b);y0=t1;}
{int t1=lim(b);u32 t2=r0;r0=(r0-1)&0xffffff;{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r2;int t2=X[atx(t1)];r2=agu(r2,sx(1),m2);x0=t2;}
{int t1=sx(b>>32);x1=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=x1;u32 t2=r4;r4=(r4+1)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{int t1=X[atx(r5)];u32 t2=r2;int t3=Y[aty(t2)];r2=agu(r2,-sx(1),m2);x0=t1;b=(i64)(t3)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(1),m2);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{a=((i64)x1<<32);x0=773;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r-0xe)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);r4=(r4+1)&0xffffff;{u64 q=((i64)y0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t2;Y[toy(r2)]=t3;}
{int t1=X[atx(r0)];x0=t1;}
{int t1=X[0xb];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t1;}
{int t1=sx(n5);r5=(t1)&0xffffff;}
{int t1=sx(a>>32);u32 t2=r0;r0=(r0+n0)&0xffffff;set1(a,(int)(a>>32)&(x1));fz=sx(a>>32);fv=0;Y[toy(t2)]=t1;}
{int t1=sx(a>>32);u32 t2=r0;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=sx(a>>32);a=(i64)(t1)<<32;}
{r0=(r0+1)&0xffffff;{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0){SPILL;S.call(r1,10);return;}
goto L310;
L310:;{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r0=(r0-1)&0xffffff;r4=(r4-1)&0xffffff;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r0=(r0-1)&0xffffff;r4=(r4-1)&0xffffff;x0=t2;y0=t4;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0-n0)&0xffffff;b=(i64)(t2)<<32;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+n0)&0xffffff;y0=t2;}
{int t1=X[0xb];set1(a,(int)(a>>32)^(y0));fz=sx(a>>32);fv=0;x0=t1;}
{r3=wrap(r3,-(int)n3,0xf);set1(b,(int)(b>>32)&(x0));fz=sx(b>>32);fv=0;}
{int t1=X[0xc];{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;y0=t1;}
{{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=713;}
{int t1=sx(r5);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;n5=(t1)&0xffffff;}
{int t1=sx(r3);{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r2=(t1)&0xffffff;}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=(r-0xd)&0xffffff;}X[tox(t2)]=t1;}
{int t1=sx(a>>32);r5=(t1)&0xffffff;}
{r3=wrap(r3,(int)n3,0xf);}
{r2=agu(r2,sx(1),m2);}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=sx(b>>32);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x1=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;b=(i64)(t4)<<32;}
{int t1=x1;u32 t2=r4;int t3=lim(a);u32 t4=r2;r4=(r4+1)&0xffffff;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r2;r4=(r4+1)&0xffffff;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{int t1=X[atx(r5)];u32 t2=r2;int t3=Y[aty(t2)];r2=agu(r2,-sx(1),m2);x0=t1;b=(i64)(t3)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(1),m2);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{int t1=sx(n5);a=((i64)x1<<32);r5=(t1)&0xffffff;}
{int t1=sx(r4);r0=(t1)&0xffffff;}
{int t1=lim(b);{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;Y[toy(r2)]=t1;}
if(fz!=0){SPILL;S.call(r1,10);return;}
goto L2d4;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n2=n2;S.n3=n3;S.n4=n4;S.n5=n5;S.n7=n7;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n2=S.n2;n3=S.n3;n4=S.n4;n5=S.n5;n7=S.n7;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a0_11(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n2=S.n2;u32 n3=S.n3;u32 n4=S.n4;u32 n5=S.n5;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int spins=0;int*const X=S.X;int*const Y=S.Y;
{u32 t1=r4;{u32&r=t1;r=modu(r,-sx(0x7),0x17);}int t2=X[atx(t1)];x0=t2;}
{b=0;fz=fe=0;fv=0;a=(i64)(773)<<32;}
{int t1=X[0xf];{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x0=t1;}
if(fz==0)goto L2b0;
{int t1=X[0xd];b=0;fz=fe=0;fv=0;a=(i64)(t1)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=modu(r4,sx(n4),0x17);r0=modu(r0,sx(1),0x17);set1(a,(int)(a>>32)&(x0));fz=sx(a>>32);fv=0;x0=t2;y0=t4;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=Y[aty(r3)];r4=modu(r4,-sx(1),0x17);x1=t2;y0=t3;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);r4=modu(r4,-sx(1),0x17);b=((i64)x1<<32);x1=t2;Y[toy(r3)]=t3;}
{u32 t1=r0;int t2=X[atx(t1)];r0=modu(r0,sx(1),0x17);fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;r1=(t2)&0xffffff;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=modu(r0,sx(n0),0x17);r5=(t2)&0xffffff;}
{int t1=lim(b);u32 t2=r0;u32 t3=r4;int t4=Y[aty(t3)];r0=modu(r0,sx(n0),0x17);r4=modu(r4,-sx(1),0x17);fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;X[tox(t2)]=t1;y0=t4;}
{int t1=X[0xf];x0=t1;}
{r4=modu(r4,-sx(1),0x17);}
{int t1=lim(b);u32 t2=r7;r7=wrap(r7,(int)n7,0x1f);b=0;fz=fe=0;fv=0;X[tox(t2)]=t1;}
goto L2d9;
L2b0:;{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=modu(r4,sx(n4),0x17);r0=modu(r0,sx(1),0x17);b=0;fz=fe=0;fv=0;x1=t2;y0=t4;}
{int t1=Y[aty(r0)];y0=t1;}
{int t1=lim(b);u32 t2=r0;r0=modu(r0,sx(n0),0x17);b=((i64)y0<<32);Y[toy(t2)]=t1;}
{int t1=Y[aty(r0)];y0=t1;}
{int t1=X[0xe];{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;a=(i64)(t1)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=Y[aty(r3)];r4=modu(r4,-sx(1),0x17);if(a>=b){b=a;fc=0;}else fc=1;a=(i64)(t2)<<32;y0=t3;}
{u32 t1=r4;int t2=X[atx(t1)];r4=modu(r4,sx(1),0x17);fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;x1=t2;}
{int t1=lim(b);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(r0)]=t1;}
{int t1=lim(a);u32 t2=r4;r4=modu(r4,sx(1),0x17);fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;X[tox(t2)]=t1;}
{int t1=sx(b>>32);Y[toy(r4)]=t1;}
{int t1=lim(a);u32 t2=r7;u32 t3=r0;int t4=Y[aty(t3)];r7=wrap(r7,(int)n7,0x1f);r0=modu(r0,-sx(1),0x17);a=0;fz=fe=0;fv=0;X[tox(t2)]=t1;y0=t4;}
{int t1=X[atx(r0)];{u64 q=((i64)y0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=t1;}
{int t1=X[0xb];fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x1=t1;}
{int t1=lim(a);u32 t2=r3;r3=wrap(r3,(int)n3,0xf);Y[toy(t2)]=t1;}
{int t1=sx(b>>32);u32 t2=r0;r0=modu(r0,-sx(1),0x17);set1(b,(int)(b>>32)&(x1));fz=sx(b>>32);fv=0;Y[toy(t2)]=t1;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=modu(r0,-sx(1),0x17);r5=(t2)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];r0=modu(r0,sx(n0),0x17);r1=(t2)&0xffffff;}
{int t1=sx(b>>32);X[tox(r4)]=t1;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=modu(r4,sx(1),0x17);r0=modu(r0,sx(n0),0x17);a=(i64)(t2)<<32;y0=t4;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=modu(r4,sx(1),0x17);r0=modu(r0,sx(1),0x17);{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x0=t2;y0=t4;}
if(fz!=0){SPILL;S.call(r1,11);return;}
goto L310;
L2d4:;if(++spins>64){SPILL;S.trap(0x2d4);S.call(r1,11);return;}{r4=modu(r4,-sx(1),0x17);b=0;fz=fe=0;fv=0;}
{r4=modu(r4,-sx(1),0x17);}
{u32 t1=r4;int t2=Y[aty(t1)];r4=modu(r4,-sx(n4),0x17);x0=t2;}
{r3=wrap(r3,-(int)n3,0xf);set1(a,(int)(a>>32)^(x0));fz=sx(a>>32);fv=0;}
{int t1=x0;X[0xf]=t1;}
L2d9:;{u32 t1=r4;int t2=Y[aty(t1)];r4=modu(r4,sx(1),0x17);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];r4=modu(r4,-sx(1),0x17);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r1=(t2)&0xffffff;}
{int t1=X[0xc];{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=t1;}
{int t1=y0;int t2=lim(b);u32 t3=r4;r4=modu(r4,sx(n4),0x17);{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t1)<<32;Y[toy(t3)]=t2;}
{r0=modu(r0,-sx(n0),0x17);}
{u32 t1=r0;int t2=Y[aty(t1)];r0=modu(r0,-sx(1),0x17);y0=t2;}
{int t1=sx(r5);n5=(t1)&0xffffff;}
{int t1=sx(a>>32);{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r5=(t1)&0xffffff;}
{int t1=X[0xe];a=(i64)(t1)<<32;}
{int t1=sx(r3);if(a>=b){b=a;fc=0;}else fc=1;r2=(t1)&0xffffff;}
{r3=wrap(r3,(int)n3,0xf);}
{int t1=lim(b);y0=t1;}
{int t1=lim(b);u32 t2=r0;r0=modu(r0,-sx(1),0x17);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r2;int t2=X[atx(t1)];r2=agu(r2,sx(1),m2);x0=t2;}
{int t1=sx(b>>32);x1=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=x1;u32 t2=r4;r4=modu(r4,sx(1),0x17);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{int t1=X[atx(r5)];u32 t2=r2;int t3=Y[aty(t2)];r2=agu(r2,-sx(1),m2);x0=t1;b=(i64)(t3)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(1),m2);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{a=((i64)x1<<32);x0=773;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=modu(r,-sx(0xe),0x17);}X[tox(t2)]=t1;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);r4=modu(r4,sx(1),0x17);{u64 q=((i64)y0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t2;Y[toy(r2)]=t3;}
{int t1=X[atx(r0)];x0=t1;}
{int t1=X[0xb];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t1;}
{int t1=sx(n5);r5=(t1)&0xffffff;}
{int t1=sx(a>>32);u32 t2=r0;r0=modu(r0,sx(n0),0x17);set1(a,(int)(a>>32)&(x1));fz=sx(a>>32);fv=0;Y[toy(t2)]=t1;}
{int t1=sx(a>>32);u32 t2=r0;r0=modu(r0,sx(1),0x17);X[tox(t2)]=t1;}
{int t1=sx(a>>32);a=(i64)(t1)<<32;}
{r0=modu(r0,sx(1),0x17);{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0){SPILL;S.call(r1,11);return;}
goto L310;
L310:;{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r0=modu(r0,-sx(1),0x17);r4=modu(r4,-sx(1),0x17);x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r0=modu(r0,-sx(1),0x17);r4=modu(r4,-sx(1),0x17);x0=t2;y0=t4;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=modu(r0,-sx(n0),0x17);b=(i64)(t2)<<32;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=modu(r0,sx(n0),0x17);y0=t2;}
{int t1=X[0xb];set1(a,(int)(a>>32)^(y0));fz=sx(a>>32);fv=0;x0=t1;}
{r3=wrap(r3,-(int)n3,0xf);set1(b,(int)(b>>32)&(x0));fz=sx(b>>32);fv=0;}
{int t1=X[0xc];{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;y0=t1;}
{{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=713;}
{int t1=sx(r5);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;n5=(t1)&0xffffff;}
{int t1=sx(r3);{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r2=(t1)&0xffffff;}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=modu(r,-sx(0xd),0x17);}X[tox(t2)]=t1;}
{int t1=sx(a>>32);r5=(t1)&0xffffff;}
{r3=wrap(r3,(int)n3,0xf);}
{r2=agu(r2,sx(1),m2);}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=sx(b>>32);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x1=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;b=(i64)(t4)<<32;}
{int t1=x1;u32 t2=r4;int t3=lim(a);u32 t4=r2;r4=modu(r4,sx(1),0x17);r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r2;r4=modu(r4,sx(1),0x17);r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{int t1=X[atx(r5)];u32 t2=r2;int t3=Y[aty(t2)];r2=agu(r2,-sx(1),m2);x0=t1;b=(i64)(t3)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(1),m2);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{int t1=sx(n5);a=((i64)x1<<32);r5=(t1)&0xffffff;}
{int t1=sx(r4);r0=(t1)&0xffffff;}
{int t1=lim(b);{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;Y[toy(r2)]=t1;}
if(fz!=0){SPILL;S.call(r1,11);return;}
goto L2d4;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n2=n2;S.n3=n3;S.n4=n4;S.n5=n5;S.n7=n7;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n2=S.n2;n3=S.n3;n4=S.n4;n5=S.n5;n7=S.n7;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a0_12(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n2=S.n2;u32 n3=S.n3;u32 n4=S.n4;u32 n5=S.n5;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int spins=0;int*const X=S.X;int*const Y=S.Y;
{u32 t1=r4;{u32&r=t1;r=wrap(r,-0x7,0xf);}int t2=X[atx(t1)];x0=t2;}
{b=0;fz=fe=0;fv=0;a=(i64)(773)<<32;}
{int t1=X[0xf];{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x0=t1;}
if(fz==0)goto L2b0;
{int t1=X[0xd];b=0;fz=fe=0;fv=0;a=(i64)(t1)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=wrap(r4,(int)n4,0xf);r0=wrap(r0,1,0xf);set1(a,(int)(a>>32)&(x0));fz=sx(a>>32);fv=0;x0=t2;y0=t4;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=Y[aty(r3)];r4=wrap(r4,-1,0xf);x1=t2;y0=t3;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);r4=wrap(r4,-1,0xf);b=((i64)x1<<32);x1=t2;Y[toy(r3)]=t3;}
{u32 t1=r0;int t2=X[atx(t1)];r0=wrap(r0,1,0xf);fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;r1=(t2)&0xffffff;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=wrap(r0,(int)n0,0xf);r5=(t2)&0xffffff;}
{int t1=lim(b);u32 t2=r0;u32 t3=r4;int t4=Y[aty(t3)];r0=wrap(r0,(int)n0,0xf);r4=wrap(r4,-1,0xf);fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;X[tox(t2)]=t1;y0=t4;}
{int t1=X[0xf];x0=t1;}
{r4=wrap(r4,-1,0xf);}
{int t1=lim(b);u32 t2=r7;r7=(r7+n7)&0xffffff;b=0;fz=fe=0;fv=0;X[tox(t2)]=t1;}
goto L2d9;
L2b0:;{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=wrap(r4,(int)n4,0xf);r0=wrap(r0,1,0xf);b=0;fz=fe=0;fv=0;x1=t2;y0=t4;}
{int t1=Y[aty(r0)];y0=t1;}
{int t1=lim(b);u32 t2=r0;r0=wrap(r0,(int)n0,0xf);b=((i64)y0<<32);Y[toy(t2)]=t1;}
{int t1=Y[aty(r0)];y0=t1;}
{int t1=X[0xe];{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;a=(i64)(t1)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=Y[aty(r3)];r4=wrap(r4,-1,0xf);if(a>=b){b=a;fc=0;}else fc=1;a=(i64)(t2)<<32;y0=t3;}
{u32 t1=r4;int t2=X[atx(t1)];r4=wrap(r4,1,0xf);fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;x1=t2;}
{int t1=lim(b);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(r0)]=t1;}
{int t1=lim(a);u32 t2=r4;r4=wrap(r4,1,0xf);fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;X[tox(t2)]=t1;}
{int t1=sx(b>>32);Y[toy(r4)]=t1;}
{int t1=lim(a);u32 t2=r7;u32 t3=r0;int t4=Y[aty(t3)];r7=(r7+n7)&0xffffff;r0=wrap(r0,-1,0xf);a=0;fz=fe=0;fv=0;X[tox(t2)]=t1;y0=t4;}
{int t1=X[atx(r0)];{u64 q=((i64)y0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=t1;}
{int t1=X[0xb];fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x1=t1;}
{int t1=lim(a);u32 t2=r3;r3=wrap(r3,(int)n3,0x7);Y[toy(t2)]=t1;}
{int t1=sx(b>>32);u32 t2=r0;r0=wrap(r0,-1,0xf);set1(b,(int)(b>>32)&(x1));fz=sx(b>>32);fv=0;Y[toy(t2)]=t1;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=wrap(r0,-1,0xf);r5=(t2)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];r0=wrap(r0,(int)n0,0xf);r1=(t2)&0xffffff;}
{int t1=sx(b>>32);X[tox(r4)]=t1;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=wrap(r4,1,0xf);r0=wrap(r0,(int)n0,0xf);a=(i64)(t2)<<32;y0=t4;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=wrap(r4,1,0xf);r0=wrap(r0,1,0xf);{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x0=t2;y0=t4;}
if(fz!=0){SPILL;S.call(r1,12);return;}
goto L310;
L2d4:;if(++spins>64){SPILL;S.trap(0x2d4);S.call(r1,12);return;}{r4=wrap(r4,-1,0xf);b=0;fz=fe=0;fv=0;}
{r4=wrap(r4,-1,0xf);}
{u32 t1=r4;int t2=Y[aty(t1)];r4=wrap(r4,-(int)n4,0xf);x0=t2;}
{r3=wrap(r3,-(int)n3,0x7);set1(a,(int)(a>>32)^(x0));fz=sx(a>>32);fv=0;}
{int t1=x0;X[0xf]=t1;}
L2d9:;{u32 t1=r4;int t2=Y[aty(t1)];r4=wrap(r4,1,0xf);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];r4=wrap(r4,-1,0xf);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r1=(t2)&0xffffff;}
{int t1=X[0xc];{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=t1;}
{int t1=y0;int t2=lim(b);u32 t3=r4;r4=wrap(r4,(int)n4,0xf);{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t1)<<32;Y[toy(t3)]=t2;}
{r0=wrap(r0,-(int)n0,0xf);}
{u32 t1=r0;int t2=Y[aty(t1)];r0=wrap(r0,-1,0xf);y0=t2;}
{int t1=sx(r5);n5=(t1)&0xffffff;}
{int t1=sx(a>>32);{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r5=(t1)&0xffffff;}
{int t1=X[0xe];a=(i64)(t1)<<32;}
{int t1=sx(r3);if(a>=b){b=a;fc=0;}else fc=1;r2=(t1)&0xffffff;}
{r3=wrap(r3,(int)n3,0x7);}
{int t1=lim(b);y0=t1;}
{int t1=lim(b);u32 t2=r0;r0=wrap(r0,-1,0xf);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r2;int t2=X[atx(t1)];r2=agu(r2,sx(1),m2);x0=t2;}
{int t1=sx(b>>32);x1=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=x1;u32 t2=r4;r4=wrap(r4,1,0xf);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{int t1=X[atx(r5)];u32 t2=r2;int t3=Y[aty(t2)];r2=agu(r2,-sx(1),m2);x0=t1;b=(i64)(t3)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(1),m2);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{a=((i64)x1<<32);x0=773;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=wrap(r,-0xe,0xf);}X[tox(t2)]=t1;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);r4=wrap(r4,1,0xf);{u64 q=((i64)y0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t2;Y[toy(r2)]=t3;}
{int t1=X[atx(r0)];x0=t1;}
{int t1=X[0xb];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t1;}
{int t1=sx(n5);r5=(t1)&0xffffff;}
{int t1=sx(a>>32);u32 t2=r0;r0=wrap(r0,(int)n0,0xf);set1(a,(int)(a>>32)&(x1));fz=sx(a>>32);fv=0;Y[toy(t2)]=t1;}
{int t1=sx(a>>32);u32 t2=r0;r0=wrap(r0,1,0xf);X[tox(t2)]=t1;}
{int t1=sx(a>>32);a=(i64)(t1)<<32;}
{r0=wrap(r0,1,0xf);{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0){SPILL;S.call(r1,12);return;}
goto L310;
L310:;{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r0=wrap(r0,-1,0xf);r4=wrap(r4,-1,0xf);x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r0=wrap(r0,-1,0xf);r4=wrap(r4,-1,0xf);x0=t2;y0=t4;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=wrap(r0,-(int)n0,0xf);b=(i64)(t2)<<32;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=wrap(r0,(int)n0,0xf);y0=t2;}
{int t1=X[0xb];set1(a,(int)(a>>32)^(y0));fz=sx(a>>32);fv=0;x0=t1;}
{r3=wrap(r3,-(int)n3,0x7);set1(b,(int)(b>>32)&(x0));fz=sx(b>>32);fv=0;}
{int t1=X[0xc];{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;y0=t1;}
{{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=713;}
{int t1=sx(r5);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;n5=(t1)&0xffffff;}
{int t1=sx(r3);{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r2=(t1)&0xffffff;}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=wrap(r,-0xd,0xf);}X[tox(t2)]=t1;}
{int t1=sx(a>>32);r5=(t1)&0xffffff;}
{r3=wrap(r3,(int)n3,0x7);}
{r2=agu(r2,sx(1),m2);}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=sx(b>>32);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x1=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;b=(i64)(t4)<<32;}
{int t1=x1;u32 t2=r4;int t3=lim(a);u32 t4=r2;r4=wrap(r4,1,0xf);r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r2;r4=wrap(r4,1,0xf);r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{int t1=X[atx(r5)];u32 t2=r2;int t3=Y[aty(t2)];r2=agu(r2,-sx(1),m2);x0=t1;b=(i64)(t3)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(1),m2);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{int t1=sx(n5);a=((i64)x1<<32);r5=(t1)&0xffffff;}
{int t1=sx(r4);r0=(t1)&0xffffff;}
{int t1=lim(b);{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;Y[toy(r2)]=t1;}
if(fz!=0){SPILL;S.call(r1,12);return;}
goto L2d4;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n2=n2;S.n3=n3;S.n4=n4;S.n5=n5;S.n7=n7;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n2=S.n2;n3=S.n3;n4=S.n4;n5=S.n5;n7=S.n7;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a0_13(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n2=S.n2;u32 n3=S.n3;u32 n4=S.n4;u32 n5=S.n5;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int spins=0;int*const X=S.X;int*const Y=S.Y;
{u32 t1=r4;{u32&r=t1;r=wrap(r,-0x7,0x1f);}int t2=X[atx(t1)];x0=t2;}
{b=0;fz=fe=0;fv=0;a=(i64)(773)<<32;}
{int t1=X[0xf];{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x0=t1;}
if(fz==0)goto L2b0;
{int t1=X[0xd];b=0;fz=fe=0;fv=0;a=(i64)(t1)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=wrap(r4,(int)n4,0x1f);r0=wrap(r0,1,0x1f);set1(a,(int)(a>>32)&(x0));fz=sx(a>>32);fv=0;x0=t2;y0=t4;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=Y[aty(r3)];r4=wrap(r4,-1,0x1f);x1=t2;y0=t3;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);r4=wrap(r4,-1,0x1f);b=((i64)x1<<32);x1=t2;Y[toy(r3)]=t3;}
{u32 t1=r0;int t2=X[atx(t1)];r0=wrap(r0,1,0x1f);fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;r1=(t2)&0xffffff;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=wrap(r0,(int)n0,0x1f);r5=(t2)&0xffffff;}
{int t1=lim(b);u32 t2=r0;u32 t3=r4;int t4=Y[aty(t3)];r0=wrap(r0,(int)n0,0x1f);r4=wrap(r4,-1,0x1f);fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;X[tox(t2)]=t1;y0=t4;}
{int t1=X[0xf];x0=t1;}
{r4=wrap(r4,-1,0x1f);}
{int t1=lim(b);u32 t2=r7;r7=modu(r7,sx(n7),0x2f);b=0;fz=fe=0;fv=0;X[tox(t2)]=t1;}
goto L2d9;
L2b0:;{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=wrap(r4,(int)n4,0x1f);r0=wrap(r0,1,0x1f);b=0;fz=fe=0;fv=0;x1=t2;y0=t4;}
{int t1=Y[aty(r0)];y0=t1;}
{int t1=lim(b);u32 t2=r0;r0=wrap(r0,(int)n0,0x1f);b=((i64)y0<<32);Y[toy(t2)]=t1;}
{int t1=Y[aty(r0)];y0=t1;}
{int t1=X[0xe];{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;a=(i64)(t1)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=Y[aty(r3)];r4=wrap(r4,-1,0x1f);if(a>=b){b=a;fc=0;}else fc=1;a=(i64)(t2)<<32;y0=t3;}
{u32 t1=r4;int t2=X[atx(t1)];r4=wrap(r4,1,0x1f);fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;x1=t2;}
{int t1=lim(b);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(r0)]=t1;}
{int t1=lim(a);u32 t2=r4;r4=wrap(r4,1,0x1f);fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;X[tox(t2)]=t1;}
{int t1=sx(b>>32);Y[toy(r4)]=t1;}
{int t1=lim(a);u32 t2=r7;u32 t3=r0;int t4=Y[aty(t3)];r7=modu(r7,sx(n7),0x2f);r0=wrap(r0,-1,0x1f);a=0;fz=fe=0;fv=0;X[tox(t2)]=t1;y0=t4;}
{int t1=X[atx(r0)];{u64 q=((i64)y0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=t1;}
{int t1=X[0xb];fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x1=t1;}
{int t1=lim(a);u32 t2=r3;r3=modu(r3,sx(n3),0x17);Y[toy(t2)]=t1;}
{int t1=sx(b>>32);u32 t2=r0;r0=wrap(r0,-1,0x1f);set1(b,(int)(b>>32)&(x1));fz=sx(b>>32);fv=0;Y[toy(t2)]=t1;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=wrap(r0,-1,0x1f);r5=(t2)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];r0=wrap(r0,(int)n0,0x1f);r1=(t2)&0xffffff;}
{int t1=sx(b>>32);X[tox(r4)]=t1;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=wrap(r4,1,0x1f);r0=wrap(r0,(int)n0,0x1f);a=(i64)(t2)<<32;y0=t4;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=wrap(r4,1,0x1f);r0=wrap(r0,1,0x1f);{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x0=t2;y0=t4;}
if(fz!=0){SPILL;S.call(r1,13);return;}
goto L310;
L2d4:;if(++spins>64){SPILL;S.trap(0x2d4);S.call(r1,13);return;}{r4=wrap(r4,-1,0x1f);b=0;fz=fe=0;fv=0;}
{r4=wrap(r4,-1,0x1f);}
{u32 t1=r4;int t2=Y[aty(t1)];r4=wrap(r4,-(int)n4,0x1f);x0=t2;}
{r3=modu(r3,-sx(n3),0x17);set1(a,(int)(a>>32)^(x0));fz=sx(a>>32);fv=0;}
{int t1=x0;X[0xf]=t1;}
L2d9:;{u32 t1=r4;int t2=Y[aty(t1)];r4=wrap(r4,1,0x1f);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];r4=wrap(r4,-1,0x1f);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r1=(t2)&0xffffff;}
{int t1=X[0xc];{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=t1;}
{int t1=y0;int t2=lim(b);u32 t3=r4;r4=wrap(r4,(int)n4,0x1f);{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t1)<<32;Y[toy(t3)]=t2;}
{r0=wrap(r0,-(int)n0,0x1f);}
{u32 t1=r0;int t2=Y[aty(t1)];r0=wrap(r0,-1,0x1f);y0=t2;}
{int t1=sx(r5);n5=(t1)&0xffffff;}
{int t1=sx(a>>32);{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r5=(t1)&0xffffff;}
{int t1=X[0xe];a=(i64)(t1)<<32;}
{int t1=sx(r3);if(a>=b){b=a;fc=0;}else fc=1;r2=(t1)&0xffffff;}
{r3=modu(r3,sx(n3),0x17);}
{int t1=lim(b);y0=t1;}
{int t1=lim(b);u32 t2=r0;r0=wrap(r0,-1,0x1f);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r2;int t2=X[atx(t1)];r2=agu(r2,sx(1),m2);x0=t2;}
{int t1=sx(b>>32);x1=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=x1;u32 t2=r4;r4=wrap(r4,1,0x1f);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{int t1=X[atx(r5)];u32 t2=r2;int t3=Y[aty(t2)];r2=agu(r2,-sx(1),m2);x0=t1;b=(i64)(t3)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(1),m2);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{a=((i64)x1<<32);x0=773;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=wrap(r,-0xe,0x1f);}X[tox(t2)]=t1;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);r4=wrap(r4,1,0x1f);{u64 q=((i64)y0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t2;Y[toy(r2)]=t3;}
{int t1=X[atx(r0)];x0=t1;}
{int t1=X[0xb];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t1;}
{int t1=sx(n5);r5=(t1)&0xffffff;}
{int t1=sx(a>>32);u32 t2=r0;r0=wrap(r0,(int)n0,0x1f);set1(a,(int)(a>>32)&(x1));fz=sx(a>>32);fv=0;Y[toy(t2)]=t1;}
{int t1=sx(a>>32);u32 t2=r0;r0=wrap(r0,1,0x1f);X[tox(t2)]=t1;}
{int t1=sx(a>>32);a=(i64)(t1)<<32;}
{r0=wrap(r0,1,0x1f);{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0){SPILL;S.call(r1,13);return;}
goto L310;
L310:;{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r0=wrap(r0,-1,0x1f);r4=wrap(r4,-1,0x1f);x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r0=wrap(r0,-1,0x1f);r4=wrap(r4,-1,0x1f);x0=t2;y0=t4;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=wrap(r0,-(int)n0,0x1f);b=(i64)(t2)<<32;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=wrap(r0,(int)n0,0x1f);y0=t2;}
{int t1=X[0xb];set1(a,(int)(a>>32)^(y0));fz=sx(a>>32);fv=0;x0=t1;}
{r3=modu(r3,-sx(n3),0x17);set1(b,(int)(b>>32)&(x0));fz=sx(b>>32);fv=0;}
{int t1=X[0xc];{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;y0=t1;}
{{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=713;}
{int t1=sx(r5);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;n5=(t1)&0xffffff;}
{int t1=sx(r3);{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r2=(t1)&0xffffff;}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=wrap(r,-0xd,0x1f);}X[tox(t2)]=t1;}
{int t1=sx(a>>32);r5=(t1)&0xffffff;}
{r3=modu(r3,sx(n3),0x17);}
{r2=agu(r2,sx(1),m2);}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=sx(b>>32);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x1=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;b=(i64)(t4)<<32;}
{int t1=x1;u32 t2=r4;int t3=lim(a);u32 t4=r2;r4=wrap(r4,1,0x1f);r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r2;r4=wrap(r4,1,0x1f);r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{int t1=X[atx(r5)];u32 t2=r2;int t3=Y[aty(t2)];r2=agu(r2,-sx(1),m2);x0=t1;b=(i64)(t3)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(1),m2);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{int t1=sx(n5);a=((i64)x1<<32);r5=(t1)&0xffffff;}
{int t1=sx(r4);r0=(t1)&0xffffff;}
{int t1=lim(b);{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;Y[toy(r2)]=t1;}
if(fz!=0){SPILL;S.call(r1,13);return;}
goto L2d4;
}
#undef SPILL
#undef FILL
#define SPILL S.r1=r1;S.r4=r4;S.m1=m1;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL r1=S.r1;r4=S.r4;m1=S.m1;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2c6(State& S){
u32 r1=S.r1;u32 r4=S.r4;u32 m1=S.m1;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{u32 t1=r4;{u32&r=t1;r=(r-0x7)&0xffffff;}int t2=X[atx(t1)];r1=(t2)&0xffffff;}
SPILL;S.call(r1,0);return;
}
#undef SPILL
#undef FILL
#define SPILL S.r1=r1;S.r4=r4;S.m1=m1;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL r1=S.r1;r4=S.r4;m1=S.m1;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2c6_1(State& S){
u32 r1=S.r1;u32 r4=S.r4;u32 m1=S.m1;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{u32 t1=r4;{u32&r=t1;r=(r-0x7)&0xffffff;}int t2=X[atx(t1)];r1=(t2)&0xffffff;}
SPILL;S.call(r1,1);return;
}
#undef SPILL
#undef FILL
#define SPILL S.r1=r1;S.r4=r4;S.m1=m1;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL r1=S.r1;r4=S.r4;m1=S.m1;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2c6_2(State& S){
u32 r1=S.r1;u32 r4=S.r4;u32 m1=S.m1;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{u32 t1=r4;{u32&r=t1;r=modu(r,-sx(0x7),0x17);}int t2=X[atx(t1)];r1=(t2)&0xffffff;}
SPILL;S.call(r1,2);return;
}
#undef SPILL
#undef FILL
#define SPILL S.r1=r1;S.r4=r4;S.m1=m1;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL r1=S.r1;r4=S.r4;m1=S.m1;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2c6_3(State& S){
u32 r1=S.r1;u32 r4=S.r4;u32 m1=S.m1;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{u32 t1=r4;{u32&r=t1;r=(r-0x7)&0xffffff;}int t2=X[atx(t1)];r1=(t2)&0xffffff;}
SPILL;S.call(r1,3);return;
}
#undef SPILL
#undef FILL
#define SPILL S.r1=r1;S.r4=r4;S.m1=m1;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL r1=S.r1;r4=S.r4;m1=S.m1;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2c6_4(State& S){
u32 r1=S.r1;u32 r4=S.r4;u32 m1=S.m1;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{u32 t1=r4;{u32&r=t1;r=wrap(r,-0x7,0x1f);}int t2=X[atx(t1)];r1=(t2)&0xffffff;}
SPILL;S.call(r1,4);return;
}
#undef SPILL
#undef FILL
#define SPILL S.r1=r1;S.r4=r4;S.m1=m1;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL r1=S.r1;r4=S.r4;m1=S.m1;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2c6_5(State& S){
u32 r1=S.r1;u32 r4=S.r4;u32 m1=S.m1;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{u32 t1=r4;{u32&r=t1;r=(r-0x7)&0xffffff;}int t2=X[atx(t1)];r1=(t2)&0xffffff;}
SPILL;S.call(r1,5);return;
}
#undef SPILL
#undef FILL
#define SPILL S.r1=r1;S.r4=r4;S.m1=m1;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL r1=S.r1;r4=S.r4;m1=S.m1;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2c6_6(State& S){
u32 r1=S.r1;u32 r4=S.r4;u32 m1=S.m1;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{u32 t1=r4;{u32&r=t1;r=wrap(r,-0x7,0xf);}int t2=X[atx(t1)];r1=(t2)&0xffffff;}
SPILL;S.call(r1,6);return;
}
#undef SPILL
#undef FILL
#define SPILL S.r1=r1;S.r4=r4;S.m1=m1;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL r1=S.r1;r4=S.r4;m1=S.m1;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2c6_9(State& S){
u32 r1=S.r1;u32 r4=S.r4;u32 m1=S.m1;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{u32 t1=r4;{u32&r=t1;r=(r-0x7)&0xffffff;}int t2=X[atx(t1)];r1=(t2)&0xffffff;}
SPILL;S.call(r1,9);return;
}
#undef SPILL
#undef FILL
#define SPILL S.r1=r1;S.r4=r4;S.m1=m1;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL r1=S.r1;r4=S.r4;m1=S.m1;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2c6_10(State& S){
u32 r1=S.r1;u32 r4=S.r4;u32 m1=S.m1;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{u32 t1=r4;{u32&r=t1;r=(r-0x7)&0xffffff;}int t2=X[atx(t1)];r1=(t2)&0xffffff;}
SPILL;S.call(r1,10);return;
}
#undef SPILL
#undef FILL
#define SPILL S.r1=r1;S.r4=r4;S.m1=m1;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL r1=S.r1;r4=S.r4;m1=S.m1;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2c6_11(State& S){
u32 r1=S.r1;u32 r4=S.r4;u32 m1=S.m1;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{u32 t1=r4;{u32&r=t1;r=modu(r,-sx(0x7),0x17);}int t2=X[atx(t1)];r1=(t2)&0xffffff;}
SPILL;S.call(r1,11);return;
}
#undef SPILL
#undef FILL
#define SPILL S.r1=r1;S.r4=r4;S.m1=m1;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL r1=S.r1;r4=S.r4;m1=S.m1;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2c6_12(State& S){
u32 r1=S.r1;u32 r4=S.r4;u32 m1=S.m1;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{u32 t1=r4;{u32&r=t1;r=wrap(r,-0x7,0xf);}int t2=X[atx(t1)];r1=(t2)&0xffffff;}
SPILL;S.call(r1,12);return;
}
#undef SPILL
#undef FILL
#define SPILL S.r1=r1;S.r4=r4;S.m1=m1;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL r1=S.r1;r4=S.r4;m1=S.m1;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2c6_13(State& S){
u32 r1=S.r1;u32 r4=S.r4;u32 m1=S.m1;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.Y;
{u32 t1=r4;{u32&r=t1;r=wrap(r,-0x7,0x1f);}int t2=X[atx(t1)];r1=(t2)&0xffffff;}
SPILL;S.call(r1,13);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n2=n2;S.n3=n3;S.n4=n4;S.n5=n5;S.n7=n7;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n2=S.n2;n3=S.n3;n4=S.n4;n5=S.n5;n7=S.n7;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2c9(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n2=S.n2;u32 n3=S.n3;u32 n4=S.n4;u32 n5=S.n5;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int spins=0;int*const X=S.X;int*const Y=S.Y;
{u32 t1=r4;int t2=X[atx(t1)];int t3=Y[aty(r3)];r4=(r4+n4)&0xffffff;x1=t2;b=(i64)(t3)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r0=(r0+1)&0xffffff;x0=t2;y0=t4;}
{int t1=X[atx(r5)];int t2=Y[aty(r0)];fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;x0=t1;a=(i64)(t2)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=Y[aty(r3)];r4=(r4+1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{int t1=lim(b);u32 t2=r4;r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;X[tox(t2)]=t1;}
{int t1=X[atx(r0)];r1=(t1)&0xffffff;}
{int t1=lim(b);u32 t2=r7;int t3=lim(a);u32 t4=r0;r7=(r7+n7)&0xffffff;r0=(r0+1)&0xffffff;b=0;fz=fe=0;fv=0;X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+n0)&0xffffff;r5=(t2)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r3;r4=(r4+1)&0xffffff;r3=(r3+n3)&0xffffff;a=(i64)(t2)<<32;Y[toy(t4)]=t3;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=(r4+1)&0xffffff;r0=(r0+n0)&0xffffff;{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x0=t2;y0=t4;}
if(fz!=0){SPILL;S.call(r1,0);return;}
L2d4:;if(++spins>64){SPILL;S.trap(0x2d4);S.call(r1,0);return;}{r4=(r4-1)&0xffffff;b=0;fz=fe=0;fv=0;}
{r4=(r4-1)&0xffffff;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4-n4)&0xffffff;x0=t2;}
{r3=(r3-n3)&0xffffff;set1(a,(int)(a>>32)^(x0));fz=sx(a>>32);fv=0;}
{int t1=x0;X[0xf]=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+1)&0xffffff;{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4-1)&0xffffff;{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r1=(t2)&0xffffff;}
{int t1=X[0xc];{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=t1;}
{int t1=y0;int t2=lim(b);u32 t3=r4;r4=(r4+n4)&0xffffff;{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t1)<<32;Y[toy(t3)]=t2;}
{r0=(r0-n0)&0xffffff;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0-1)&0xffffff;y0=t2;}
{int t1=sx(r5);n5=(t1)&0xffffff;}
{int t1=sx(a>>32);{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r5=(t1)&0xffffff;}
{int t1=X[0xe];a=(i64)(t1)<<32;}
{int t1=sx(r3);if(a>=b){b=a;fc=0;}else fc=1;r2=(t1)&0xffffff;}
{r3=(r3+n3)&0xffffff;}
{int t1=lim(b);y0=t1;}
{int t1=lim(b);u32 t2=r0;r0=(r0-1)&0xffffff;{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2+1)&0xffffff;x0=t2;}
{int t1=sx(b>>32);x1=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2+1)&0xffffff;x0=t2;a=(i64)(t4)<<32;}
{int t1=x1;u32 t2=r4;r4=(r4+1)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{int t1=X[atx(r5)];u32 t2=r2;int t3=Y[aty(t2)];r2=(r2-1)&0xffffff;x0=t1;b=(i64)(t3)<<32;}
{int t1=lim(a);u32 t2=r2;r2=(r2+1)&0xffffff;{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{a=((i64)x1<<32);x0=773;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r-0xe)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);r4=(r4+1)&0xffffff;{u64 q=((i64)y0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t2;Y[toy(r2)]=t3;}
{int t1=X[atx(r0)];x0=t1;}
{int t1=X[0xb];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t1;}
{int t1=sx(n5);r5=(t1)&0xffffff;}
{int t1=sx(a>>32);u32 t2=r0;r0=(r0+n0)&0xffffff;set1(a,(int)(a>>32)&(x1));fz=sx(a>>32);fv=0;Y[toy(t2)]=t1;}
{int t1=sx(a>>32);u32 t2=r0;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=sx(a>>32);a=(i64)(t1)<<32;}
{r0=(r0+1)&0xffffff;{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0){SPILL;S.call(r1,0);return;}
goto L310;
L310:;{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r0=(r0-1)&0xffffff;r4=(r4-1)&0xffffff;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r0=(r0-1)&0xffffff;r4=(r4-1)&0xffffff;x0=t2;y0=t4;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0-n0)&0xffffff;b=(i64)(t2)<<32;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+n0)&0xffffff;y0=t2;}
{int t1=X[0xb];set1(a,(int)(a>>32)^(y0));fz=sx(a>>32);fv=0;x0=t1;}
{r3=(r3-n3)&0xffffff;set1(b,(int)(b>>32)&(x0));fz=sx(b>>32);fv=0;}
{int t1=X[0xc];{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;y0=t1;}
{{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=713;}
{int t1=sx(r5);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;n5=(t1)&0xffffff;}
{int t1=sx(r3);{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r2=(t1)&0xffffff;}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=(r-0xd)&0xffffff;}X[tox(t2)]=t1;}
{int t1=sx(a>>32);r5=(t1)&0xffffff;}
{r3=(r3+n3)&0xffffff;}
{r2=(r2+1)&0xffffff;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2+1)&0xffffff;x0=t2;a=(i64)(t4)<<32;}
{int t1=sx(b>>32);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x1=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;x0=t2;b=(i64)(t4)<<32;}
{int t1=x1;u32 t2=r4;int t3=lim(a);u32 t4=r2;r4=(r4+1)&0xffffff;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;x0=t2;a=(i64)(t4)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r2;r4=(r4+1)&0xffffff;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{int t1=X[atx(r5)];u32 t2=r2;int t3=Y[aty(t2)];r2=(r2-1)&0xffffff;x0=t1;b=(i64)(t3)<<32;}
{int t1=lim(a);u32 t2=r2;r2=(r2+1)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{int t1=sx(n5);a=((i64)x1<<32);r5=(t1)&0xffffff;}
{int t1=sx(r4);r0=(t1)&0xffffff;}
{int t1=lim(b);{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;Y[toy(r2)]=t1;}
if(fz!=0){SPILL;S.call(r1,0);return;}
goto L2d4;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n2=n2;S.n3=n3;S.n4=n4;S.n5=n5;S.n7=n7;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n2=S.n2;n3=S.n3;n4=S.n4;n5=S.n5;n7=S.n7;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2c9_1(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n2=S.n2;u32 n3=S.n3;u32 n4=S.n4;u32 n5=S.n5;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int spins=0;int*const X=S.X;int*const Y=S.Y;
{u32 t1=r4;int t2=X[atx(t1)];int t3=Y[aty(r3)];r4=(r4+n4)&0xffffff;x1=t2;b=(i64)(t3)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r0=(r0+1)&0xffffff;x0=t2;y0=t4;}
{int t1=X[atx(r5)];int t2=Y[aty(r0)];fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;x0=t1;a=(i64)(t2)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=Y[aty(r3)];r4=(r4+1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{int t1=lim(b);u32 t2=r4;r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;X[tox(t2)]=t1;}
{int t1=X[atx(r0)];r1=(t1)&0xffffff;}
{int t1=lim(b);u32 t2=r7;int t3=lim(a);u32 t4=r0;r7=(r7+n7)&0xffffff;r0=(r0+1)&0xffffff;b=0;fz=fe=0;fv=0;X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+n0)&0xffffff;r5=(t2)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r3;r4=(r4+1)&0xffffff;r3=(r3+n3)&0xffffff;a=(i64)(t2)<<32;Y[toy(t4)]=t3;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=(r4+1)&0xffffff;r0=(r0+n0)&0xffffff;{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x0=t2;y0=t4;}
if(fz!=0){SPILL;S.call(r1,1);return;}
L2d4:;if(++spins>64){SPILL;S.trap(0x2d4);S.call(r1,1);return;}{r4=(r4-1)&0xffffff;b=0;fz=fe=0;fv=0;}
{r4=(r4-1)&0xffffff;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4-n4)&0xffffff;x0=t2;}
{r3=(r3-n3)&0xffffff;set1(a,(int)(a>>32)^(x0));fz=sx(a>>32);fv=0;}
{int t1=x0;X[0xf]=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+1)&0xffffff;{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4-1)&0xffffff;{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r1=(t2)&0xffffff;}
{int t1=X[0xc];{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=t1;}
{int t1=y0;int t2=lim(b);u32 t3=r4;r4=(r4+n4)&0xffffff;{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t1)<<32;Y[toy(t3)]=t2;}
{r0=(r0-n0)&0xffffff;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0-1)&0xffffff;y0=t2;}
{int t1=sx(r5);n5=(t1)&0xffffff;}
{int t1=sx(a>>32);{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r5=(t1)&0xffffff;}
{int t1=X[0xe];a=(i64)(t1)<<32;}
{int t1=sx(r3);if(a>=b){b=a;fc=0;}else fc=1;r2=(t1)&0xffffff;}
{r3=(r3+n3)&0xffffff;}
{int t1=lim(b);y0=t1;}
{int t1=lim(b);u32 t2=r0;r0=(r0-1)&0xffffff;{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r2;int t2=X[atx(t1)];r2=agu(r2,sx(1),m2);x0=t2;}
{int t1=sx(b>>32);x1=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=x1;u32 t2=r4;r4=(r4+1)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{int t1=X[atx(r5)];u32 t2=r2;int t3=Y[aty(t2)];r2=agu(r2,-sx(1),m2);x0=t1;b=(i64)(t3)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(1),m2);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{a=((i64)x1<<32);x0=773;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r-0xe)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);r4=(r4+1)&0xffffff;{u64 q=((i64)y0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t2;Y[toy(r2)]=t3;}
{int t1=X[atx(r0)];x0=t1;}
{int t1=X[0xb];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t1;}
{int t1=sx(n5);r5=(t1)&0xffffff;}
{int t1=sx(a>>32);u32 t2=r0;r0=(r0+n0)&0xffffff;set1(a,(int)(a>>32)&(x1));fz=sx(a>>32);fv=0;Y[toy(t2)]=t1;}
{int t1=sx(a>>32);u32 t2=r0;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=sx(a>>32);a=(i64)(t1)<<32;}
{r0=(r0+1)&0xffffff;{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0){SPILL;S.call(r1,1);return;}
goto L310;
L310:;{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r0=(r0-1)&0xffffff;r4=(r4-1)&0xffffff;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r0=(r0-1)&0xffffff;r4=(r4-1)&0xffffff;x0=t2;y0=t4;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0-n0)&0xffffff;b=(i64)(t2)<<32;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+n0)&0xffffff;y0=t2;}
{int t1=X[0xb];set1(a,(int)(a>>32)^(y0));fz=sx(a>>32);fv=0;x0=t1;}
{r3=(r3-n3)&0xffffff;set1(b,(int)(b>>32)&(x0));fz=sx(b>>32);fv=0;}
{int t1=X[0xc];{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;y0=t1;}
{{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=713;}
{int t1=sx(r5);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;n5=(t1)&0xffffff;}
{int t1=sx(r3);{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r2=(t1)&0xffffff;}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=(r-0xd)&0xffffff;}X[tox(t2)]=t1;}
{int t1=sx(a>>32);r5=(t1)&0xffffff;}
{r3=(r3+n3)&0xffffff;}
{r2=agu(r2,sx(1),m2);}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=sx(b>>32);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x1=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;b=(i64)(t4)<<32;}
{int t1=x1;u32 t2=r4;int t3=lim(a);u32 t4=r2;r4=(r4+1)&0xffffff;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r2;r4=(r4+1)&0xffffff;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{int t1=X[atx(r5)];u32 t2=r2;int t3=Y[aty(t2)];r2=agu(r2,-sx(1),m2);x0=t1;b=(i64)(t3)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(1),m2);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{int t1=sx(n5);a=((i64)x1<<32);r5=(t1)&0xffffff;}
{int t1=sx(r4);r0=(t1)&0xffffff;}
{int t1=lim(b);{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;Y[toy(r2)]=t1;}
if(fz!=0){SPILL;S.call(r1,1);return;}
goto L2d4;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n2=n2;S.n3=n3;S.n4=n4;S.n5=n5;S.n7=n7;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n2=S.n2;n3=S.n3;n4=S.n4;n5=S.n5;n7=S.n7;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2c9_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n2=S.n2;u32 n3=S.n3;u32 n4=S.n4;u32 n5=S.n5;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int spins=0;int*const X=S.X;int*const Y=S.Y;
{u32 t1=r4;int t2=X[atx(t1)];int t3=Y[aty(r3)];r4=modu(r4,sx(n4),0x17);x1=t2;b=(i64)(t3)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=modu(r4,-sx(1),0x17);r0=modu(r0,sx(1),0x17);x0=t2;y0=t4;}
{int t1=X[atx(r5)];int t2=Y[aty(r0)];fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;x0=t1;a=(i64)(t2)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=Y[aty(r3)];r4=modu(r4,sx(1),0x17);fv=__builtin_sub_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{int t1=lim(b);u32 t2=r4;r4=modu(r4,sx(1),0x17);fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;X[tox(t2)]=t1;}
{int t1=X[atx(r0)];r1=(t1)&0xffffff;}
{int t1=lim(b);u32 t2=r7;int t3=lim(a);u32 t4=r0;r7=wrap(r7,(int)n7,0x1f);r0=modu(r0,sx(1),0x17);b=0;fz=fe=0;fv=0;X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=modu(r0,sx(n0),0x17);r5=(t2)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r3;r4=modu(r4,sx(1),0x17);r3=wrap(r3,(int)n3,0xf);a=(i64)(t2)<<32;Y[toy(t4)]=t3;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=modu(r4,sx(1),0x17);r0=modu(r0,sx(n0),0x17);{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x0=t2;y0=t4;}
if(fz!=0){SPILL;S.call(r1,2);return;}
L2d4:;if(++spins>64){SPILL;S.trap(0x2d4);S.call(r1,2);return;}{r4=modu(r4,-sx(1),0x17);b=0;fz=fe=0;fv=0;}
{r4=modu(r4,-sx(1),0x17);}
{u32 t1=r4;int t2=Y[aty(t1)];r4=modu(r4,-sx(n4),0x17);x0=t2;}
{r3=wrap(r3,-(int)n3,0xf);set1(a,(int)(a>>32)^(x0));fz=sx(a>>32);fv=0;}
{int t1=x0;X[0xf]=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=modu(r4,sx(1),0x17);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];r4=modu(r4,-sx(1),0x17);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r1=(t2)&0xffffff;}
{int t1=X[0xc];{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=t1;}
{int t1=y0;int t2=lim(b);u32 t3=r4;r4=modu(r4,sx(n4),0x17);{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t1)<<32;Y[toy(t3)]=t2;}
{r0=modu(r0,-sx(n0),0x17);}
{u32 t1=r0;int t2=Y[aty(t1)];r0=modu(r0,-sx(1),0x17);y0=t2;}
{int t1=sx(r5);n5=(t1)&0xffffff;}
{int t1=sx(a>>32);{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r5=(t1)&0xffffff;}
{int t1=X[0xe];a=(i64)(t1)<<32;}
{int t1=sx(r3);if(a>=b){b=a;fc=0;}else fc=1;r2=(t1)&0xffffff;}
{r3=wrap(r3,(int)n3,0xf);}
{int t1=lim(b);y0=t1;}
{int t1=lim(b);u32 t2=r0;r0=modu(r0,-sx(1),0x17);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r2;int t2=X[atx(t1)];r2=wrap(r2,1,0x7);x0=t2;}
{int t1=sx(b>>32);x1=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,1,0x7);x0=t2;a=(i64)(t4)<<32;}
{int t1=x1;u32 t2=r4;r4=modu(r4,sx(1),0x17);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{int t1=X[atx(r5)];u32 t2=r2;int t3=Y[aty(t2)];r2=wrap(r2,-1,0x7);x0=t1;b=(i64)(t3)<<32;}
{int t1=lim(a);u32 t2=r2;r2=wrap(r2,1,0x7);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{a=((i64)x1<<32);x0=773;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=modu(r,-sx(0xe),0x17);}X[tox(t2)]=t1;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);r4=modu(r4,sx(1),0x17);{u64 q=((i64)y0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t2;Y[toy(r2)]=t3;}
{int t1=X[atx(r0)];x0=t1;}
{int t1=X[0xb];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t1;}
{int t1=sx(n5);r5=(t1)&0xffffff;}
{int t1=sx(a>>32);u32 t2=r0;r0=modu(r0,sx(n0),0x17);set1(a,(int)(a>>32)&(x1));fz=sx(a>>32);fv=0;Y[toy(t2)]=t1;}
{int t1=sx(a>>32);u32 t2=r0;r0=modu(r0,sx(1),0x17);X[tox(t2)]=t1;}
{int t1=sx(a>>32);a=(i64)(t1)<<32;}
{r0=modu(r0,sx(1),0x17);{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0){SPILL;S.call(r1,2);return;}
goto L310;
L310:;{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r0=modu(r0,-sx(1),0x17);r4=modu(r4,-sx(1),0x17);x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r0=modu(r0,-sx(1),0x17);r4=modu(r4,-sx(1),0x17);x0=t2;y0=t4;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=modu(r0,-sx(n0),0x17);b=(i64)(t2)<<32;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=modu(r0,sx(n0),0x17);y0=t2;}
{int t1=X[0xb];set1(a,(int)(a>>32)^(y0));fz=sx(a>>32);fv=0;x0=t1;}
{r3=wrap(r3,-(int)n3,0xf);set1(b,(int)(b>>32)&(x0));fz=sx(b>>32);fv=0;}
{int t1=X[0xc];{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;y0=t1;}
{{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=713;}
{int t1=sx(r5);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;n5=(t1)&0xffffff;}
{int t1=sx(r3);{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r2=(t1)&0xffffff;}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=modu(r,-sx(0xd),0x17);}X[tox(t2)]=t1;}
{int t1=sx(a>>32);r5=(t1)&0xffffff;}
{r3=wrap(r3,(int)n3,0xf);}
{r2=wrap(r2,1,0x7);}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,1,0x7);x0=t2;a=(i64)(t4)<<32;}
{int t1=sx(b>>32);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x1=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);x0=t2;b=(i64)(t4)<<32;}
{int t1=x1;u32 t2=r4;int t3=lim(a);u32 t4=r2;r4=modu(r4,sx(1),0x17);r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);x0=t2;a=(i64)(t4)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r2;r4=modu(r4,sx(1),0x17);r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{int t1=X[atx(r5)];u32 t2=r2;int t3=Y[aty(t2)];r2=wrap(r2,-1,0x7);x0=t1;b=(i64)(t3)<<32;}
{int t1=lim(a);u32 t2=r2;r2=wrap(r2,1,0x7);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{int t1=sx(n5);a=((i64)x1<<32);r5=(t1)&0xffffff;}
{int t1=sx(r4);r0=(t1)&0xffffff;}
{int t1=lim(b);{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;Y[toy(r2)]=t1;}
if(fz!=0){SPILL;S.call(r1,2);return;}
goto L2d4;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n2=n2;S.n3=n3;S.n4=n4;S.n5=n5;S.n7=n7;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n2=S.n2;n3=S.n3;n4=S.n4;n5=S.n5;n7=S.n7;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2c9_3(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n2=S.n2;u32 n3=S.n3;u32 n4=S.n4;u32 n5=S.n5;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int spins=0;int*const X=S.X;int*const Y=S.Y;
{u32 t1=r4;int t2=X[atx(t1)];int t3=Y[aty(r3)];r4=(r4+n4)&0xffffff;x1=t2;b=(i64)(t3)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r0=(r0+1)&0xffffff;x0=t2;y0=t4;}
{int t1=X[atx(r5)];int t2=Y[aty(r0)];fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;x0=t1;a=(i64)(t2)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=Y[aty(r3)];r4=(r4+1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{int t1=lim(b);u32 t2=r4;r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;X[tox(t2)]=t1;}
{int t1=X[atx(r0)];r1=(t1)&0xffffff;}
{int t1=lim(b);u32 t2=r7;int t3=lim(a);u32 t4=r0;r7=(r7+n7)&0xffffff;r0=(r0+1)&0xffffff;b=0;fz=fe=0;fv=0;X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+n0)&0xffffff;r5=(t2)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r3;r4=(r4+1)&0xffffff;r3=wrap(r3,(int)n3,0xf);a=(i64)(t2)<<32;Y[toy(t4)]=t3;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=(r4+1)&0xffffff;r0=(r0+n0)&0xffffff;{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x0=t2;y0=t4;}
if(fz!=0){SPILL;S.call(r1,3);return;}
L2d4:;if(++spins>64){SPILL;S.trap(0x2d4);S.call(r1,3);return;}{r4=(r4-1)&0xffffff;b=0;fz=fe=0;fv=0;}
{r4=(r4-1)&0xffffff;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4-n4)&0xffffff;x0=t2;}
{r3=wrap(r3,-(int)n3,0xf);set1(a,(int)(a>>32)^(x0));fz=sx(a>>32);fv=0;}
{int t1=x0;X[0xf]=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+1)&0xffffff;{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4-1)&0xffffff;{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r1=(t2)&0xffffff;}
{int t1=X[0xc];{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=t1;}
{int t1=y0;int t2=lim(b);u32 t3=r4;r4=(r4+n4)&0xffffff;{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t1)<<32;Y[toy(t3)]=t2;}
{r0=(r0-n0)&0xffffff;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0-1)&0xffffff;y0=t2;}
{int t1=sx(r5);n5=(t1)&0xffffff;}
{int t1=sx(a>>32);{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r5=(t1)&0xffffff;}
{int t1=X[0xe];a=(i64)(t1)<<32;}
{int t1=sx(r3);if(a>=b){b=a;fc=0;}else fc=1;r2=(t1)&0xffffff;}
{r3=wrap(r3,(int)n3,0xf);}
{int t1=lim(b);y0=t1;}
{int t1=lim(b);u32 t2=r0;r0=(r0-1)&0xffffff;{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2+1)&0xffffff;x0=t2;}
{int t1=sx(b>>32);x1=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2+1)&0xffffff;x0=t2;a=(i64)(t4)<<32;}
{int t1=x1;u32 t2=r4;r4=(r4+1)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{int t1=X[atx(r5)];u32 t2=r2;int t3=Y[aty(t2)];r2=(r2-1)&0xffffff;x0=t1;b=(i64)(t3)<<32;}
{int t1=lim(a);u32 t2=r2;r2=(r2+1)&0xffffff;{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{a=((i64)x1<<32);x0=773;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r-0xe)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);r4=(r4+1)&0xffffff;{u64 q=((i64)y0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t2;Y[toy(r2)]=t3;}
{int t1=X[atx(r0)];x0=t1;}
{int t1=X[0xb];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t1;}
{int t1=sx(n5);r5=(t1)&0xffffff;}
{int t1=sx(a>>32);u32 t2=r0;r0=(r0+n0)&0xffffff;set1(a,(int)(a>>32)&(x1));fz=sx(a>>32);fv=0;Y[toy(t2)]=t1;}
{int t1=sx(a>>32);u32 t2=r0;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=sx(a>>32);a=(i64)(t1)<<32;}
{r0=(r0+1)&0xffffff;{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0){SPILL;S.call(r1,3);return;}
goto L310;
L310:;{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r0=(r0-1)&0xffffff;r4=(r4-1)&0xffffff;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r0=(r0-1)&0xffffff;r4=(r4-1)&0xffffff;x0=t2;y0=t4;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0-n0)&0xffffff;b=(i64)(t2)<<32;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+n0)&0xffffff;y0=t2;}
{int t1=X[0xb];set1(a,(int)(a>>32)^(y0));fz=sx(a>>32);fv=0;x0=t1;}
{r3=wrap(r3,-(int)n3,0xf);set1(b,(int)(b>>32)&(x0));fz=sx(b>>32);fv=0;}
{int t1=X[0xc];{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;y0=t1;}
{{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=713;}
{int t1=sx(r5);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;n5=(t1)&0xffffff;}
{int t1=sx(r3);{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r2=(t1)&0xffffff;}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=(r-0xd)&0xffffff;}X[tox(t2)]=t1;}
{int t1=sx(a>>32);r5=(t1)&0xffffff;}
{r3=wrap(r3,(int)n3,0xf);}
{r2=(r2+1)&0xffffff;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2+1)&0xffffff;x0=t2;a=(i64)(t4)<<32;}
{int t1=sx(b>>32);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x1=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;x0=t2;b=(i64)(t4)<<32;}
{int t1=x1;u32 t2=r4;int t3=lim(a);u32 t4=r2;r4=(r4+1)&0xffffff;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;x0=t2;a=(i64)(t4)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r2;r4=(r4+1)&0xffffff;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{int t1=X[atx(r5)];u32 t2=r2;int t3=Y[aty(t2)];r2=(r2-1)&0xffffff;x0=t1;b=(i64)(t3)<<32;}
{int t1=lim(a);u32 t2=r2;r2=(r2+1)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{int t1=sx(n5);a=((i64)x1<<32);r5=(t1)&0xffffff;}
{int t1=sx(r4);r0=(t1)&0xffffff;}
{int t1=lim(b);{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;Y[toy(r2)]=t1;}
if(fz!=0){SPILL;S.call(r1,3);return;}
goto L2d4;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n2=n2;S.n3=n3;S.n4=n4;S.n5=n5;S.n7=n7;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n2=S.n2;n3=S.n3;n4=S.n4;n5=S.n5;n7=S.n7;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2c9_4(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n2=S.n2;u32 n3=S.n3;u32 n4=S.n4;u32 n5=S.n5;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int spins=0;int*const X=S.X;int*const Y=S.Y;
{u32 t1=r4;int t2=X[atx(t1)];int t3=Y[aty(r3)];r4=wrap(r4,(int)n4,0x1f);x1=t2;b=(i64)(t3)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=wrap(r4,-1,0x1f);r0=wrap(r0,1,0x1f);x0=t2;y0=t4;}
{int t1=X[atx(r5)];int t2=Y[aty(r0)];fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;x0=t1;a=(i64)(t2)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=Y[aty(r3)];r4=wrap(r4,1,0x1f);fv=__builtin_sub_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{int t1=lim(b);u32 t2=r4;r4=wrap(r4,1,0x1f);fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;X[tox(t2)]=t1;}
{int t1=X[atx(r0)];r1=(t1)&0xffffff;}
{int t1=lim(b);u32 t2=r7;int t3=lim(a);u32 t4=r0;r7=modu(r7,sx(n7),0x2f);r0=wrap(r0,1,0x1f);b=0;fz=fe=0;fv=0;X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=wrap(r0,(int)n0,0x1f);r5=(t2)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r3;r4=wrap(r4,1,0x1f);r3=modu(r3,sx(n3),0x17);a=(i64)(t2)<<32;Y[toy(t4)]=t3;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=wrap(r4,1,0x1f);r0=wrap(r0,(int)n0,0x1f);{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x0=t2;y0=t4;}
if(fz!=0){SPILL;S.call(r1,4);return;}
L2d4:;if(++spins>64){SPILL;S.trap(0x2d4);S.call(r1,4);return;}{r4=wrap(r4,-1,0x1f);b=0;fz=fe=0;fv=0;}
{r4=wrap(r4,-1,0x1f);}
{u32 t1=r4;int t2=Y[aty(t1)];r4=wrap(r4,-(int)n4,0x1f);x0=t2;}
{r3=modu(r3,-sx(n3),0x17);set1(a,(int)(a>>32)^(x0));fz=sx(a>>32);fv=0;}
{int t1=x0;X[0xf]=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=wrap(r4,1,0x1f);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];r4=wrap(r4,-1,0x1f);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r1=(t2)&0xffffff;}
{int t1=X[0xc];{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=t1;}
{int t1=y0;int t2=lim(b);u32 t3=r4;r4=wrap(r4,(int)n4,0x1f);{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t1)<<32;Y[toy(t3)]=t2;}
{r0=wrap(r0,-(int)n0,0x1f);}
{u32 t1=r0;int t2=Y[aty(t1)];r0=wrap(r0,-1,0x1f);y0=t2;}
{int t1=sx(r5);n5=(t1)&0xffffff;}
{int t1=sx(a>>32);{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r5=(t1)&0xffffff;}
{int t1=X[0xe];a=(i64)(t1)<<32;}
{int t1=sx(r3);if(a>=b){b=a;fc=0;}else fc=1;r2=(t1)&0xffffff;}
{r3=modu(r3,sx(n3),0x17);}
{int t1=lim(b);y0=t1;}
{int t1=lim(b);u32 t2=r0;r0=wrap(r0,-1,0x1f);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r2;int t2=X[atx(t1)];r2=wrap(r2,1,0x7);x0=t2;}
{int t1=sx(b>>32);x1=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,1,0x7);x0=t2;a=(i64)(t4)<<32;}
{int t1=x1;u32 t2=r4;r4=wrap(r4,1,0x1f);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{int t1=X[atx(r5)];u32 t2=r2;int t3=Y[aty(t2)];r2=wrap(r2,-1,0x7);x0=t1;b=(i64)(t3)<<32;}
{int t1=lim(a);u32 t2=r2;r2=wrap(r2,1,0x7);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{a=((i64)x1<<32);x0=773;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=wrap(r,-0xe,0x1f);}X[tox(t2)]=t1;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);r4=wrap(r4,1,0x1f);{u64 q=((i64)y0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t2;Y[toy(r2)]=t3;}
{int t1=X[atx(r0)];x0=t1;}
{int t1=X[0xb];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t1;}
{int t1=sx(n5);r5=(t1)&0xffffff;}
{int t1=sx(a>>32);u32 t2=r0;r0=wrap(r0,(int)n0,0x1f);set1(a,(int)(a>>32)&(x1));fz=sx(a>>32);fv=0;Y[toy(t2)]=t1;}
{int t1=sx(a>>32);u32 t2=r0;r0=wrap(r0,1,0x1f);X[tox(t2)]=t1;}
{int t1=sx(a>>32);a=(i64)(t1)<<32;}
{r0=wrap(r0,1,0x1f);{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0){SPILL;S.call(r1,4);return;}
goto L310;
L310:;{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r0=wrap(r0,-1,0x1f);r4=wrap(r4,-1,0x1f);x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r0=wrap(r0,-1,0x1f);r4=wrap(r4,-1,0x1f);x0=t2;y0=t4;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=wrap(r0,-(int)n0,0x1f);b=(i64)(t2)<<32;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=wrap(r0,(int)n0,0x1f);y0=t2;}
{int t1=X[0xb];set1(a,(int)(a>>32)^(y0));fz=sx(a>>32);fv=0;x0=t1;}
{r3=modu(r3,-sx(n3),0x17);set1(b,(int)(b>>32)&(x0));fz=sx(b>>32);fv=0;}
{int t1=X[0xc];{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;y0=t1;}
{{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=713;}
{int t1=sx(r5);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;n5=(t1)&0xffffff;}
{int t1=sx(r3);{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r2=(t1)&0xffffff;}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=wrap(r,-0xd,0x1f);}X[tox(t2)]=t1;}
{int t1=sx(a>>32);r5=(t1)&0xffffff;}
{r3=modu(r3,sx(n3),0x17);}
{r2=wrap(r2,1,0x7);}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,1,0x7);x0=t2;a=(i64)(t4)<<32;}
{int t1=sx(b>>32);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x1=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);x0=t2;b=(i64)(t4)<<32;}
{int t1=x1;u32 t2=r4;int t3=lim(a);u32 t4=r2;r4=wrap(r4,1,0x1f);r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);x0=t2;a=(i64)(t4)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r2;r4=wrap(r4,1,0x1f);r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{int t1=X[atx(r5)];u32 t2=r2;int t3=Y[aty(t2)];r2=wrap(r2,-1,0x7);x0=t1;b=(i64)(t3)<<32;}
{int t1=lim(a);u32 t2=r2;r2=wrap(r2,1,0x7);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{int t1=sx(n5);a=((i64)x1<<32);r5=(t1)&0xffffff;}
{int t1=sx(r4);r0=(t1)&0xffffff;}
{int t1=lim(b);{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;Y[toy(r2)]=t1;}
if(fz!=0){SPILL;S.call(r1,4);return;}
goto L2d4;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n2=n2;S.n3=n3;S.n4=n4;S.n5=n5;S.n7=n7;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n2=S.n2;n3=S.n3;n4=S.n4;n5=S.n5;n7=S.n7;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2c9_5(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n2=S.n2;u32 n3=S.n3;u32 n4=S.n4;u32 n5=S.n5;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int spins=0;int*const X=S.X;int*const Y=S.Y;
{u32 t1=r4;int t2=X[atx(t1)];int t3=Y[aty(r3)];r4=(r4+n4)&0xffffff;x1=t2;b=(i64)(t3)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r0=(r0+1)&0xffffff;x0=t2;y0=t4;}
{int t1=X[atx(r5)];int t2=Y[aty(r0)];fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;x0=t1;a=(i64)(t2)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=Y[aty(r3)];r4=(r4+1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{int t1=lim(b);u32 t2=r4;r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;X[tox(t2)]=t1;}
{int t1=X[atx(r0)];r1=(t1)&0xffffff;}
{int t1=lim(b);u32 t2=r7;int t3=lim(a);u32 t4=r0;r7=(r7+n7)&0xffffff;r0=(r0+1)&0xffffff;b=0;fz=fe=0;fv=0;X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+n0)&0xffffff;r5=(t2)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r3;r4=(r4+1)&0xffffff;r3=modu(r3,sx(n3),0x17);a=(i64)(t2)<<32;Y[toy(t4)]=t3;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=(r4+1)&0xffffff;r0=(r0+n0)&0xffffff;{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x0=t2;y0=t4;}
if(fz!=0){SPILL;S.call(r1,5);return;}
L2d4:;if(++spins>64){SPILL;S.trap(0x2d4);S.call(r1,5);return;}{r4=(r4-1)&0xffffff;b=0;fz=fe=0;fv=0;}
{r4=(r4-1)&0xffffff;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4-n4)&0xffffff;x0=t2;}
{r3=modu(r3,-sx(n3),0x17);set1(a,(int)(a>>32)^(x0));fz=sx(a>>32);fv=0;}
{int t1=x0;X[0xf]=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+1)&0xffffff;{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4-1)&0xffffff;{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r1=(t2)&0xffffff;}
{int t1=X[0xc];{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=t1;}
{int t1=y0;int t2=lim(b);u32 t3=r4;r4=(r4+n4)&0xffffff;{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t1)<<32;Y[toy(t3)]=t2;}
{r0=(r0-n0)&0xffffff;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0-1)&0xffffff;y0=t2;}
{int t1=sx(r5);n5=(t1)&0xffffff;}
{int t1=sx(a>>32);{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r5=(t1)&0xffffff;}
{int t1=X[0xe];a=(i64)(t1)<<32;}
{int t1=sx(r3);if(a>=b){b=a;fc=0;}else fc=1;r2=(t1)&0xffffff;}
{r3=modu(r3,sx(n3),0x17);}
{int t1=lim(b);y0=t1;}
{int t1=lim(b);u32 t2=r0;r0=(r0-1)&0xffffff;{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2+1)&0xffffff;x0=t2;}
{int t1=sx(b>>32);x1=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2+1)&0xffffff;x0=t2;a=(i64)(t4)<<32;}
{int t1=x1;u32 t2=r4;r4=(r4+1)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{int t1=X[atx(r5)];u32 t2=r2;int t3=Y[aty(t2)];r2=(r2-1)&0xffffff;x0=t1;b=(i64)(t3)<<32;}
{int t1=lim(a);u32 t2=r2;r2=(r2+1)&0xffffff;{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{a=((i64)x1<<32);x0=773;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r-0xe)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);r4=(r4+1)&0xffffff;{u64 q=((i64)y0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t2;Y[toy(r2)]=t3;}
{int t1=X[atx(r0)];x0=t1;}
{int t1=X[0xb];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t1;}
{int t1=sx(n5);r5=(t1)&0xffffff;}
{int t1=sx(a>>32);u32 t2=r0;r0=(r0+n0)&0xffffff;set1(a,(int)(a>>32)&(x1));fz=sx(a>>32);fv=0;Y[toy(t2)]=t1;}
{int t1=sx(a>>32);u32 t2=r0;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=sx(a>>32);a=(i64)(t1)<<32;}
{r0=(r0+1)&0xffffff;{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0){SPILL;S.call(r1,5);return;}
goto L310;
L310:;{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r0=(r0-1)&0xffffff;r4=(r4-1)&0xffffff;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r0=(r0-1)&0xffffff;r4=(r4-1)&0xffffff;x0=t2;y0=t4;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0-n0)&0xffffff;b=(i64)(t2)<<32;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+n0)&0xffffff;y0=t2;}
{int t1=X[0xb];set1(a,(int)(a>>32)^(y0));fz=sx(a>>32);fv=0;x0=t1;}
{r3=modu(r3,-sx(n3),0x17);set1(b,(int)(b>>32)&(x0));fz=sx(b>>32);fv=0;}
{int t1=X[0xc];{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;y0=t1;}
{{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=713;}
{int t1=sx(r5);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;n5=(t1)&0xffffff;}
{int t1=sx(r3);{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r2=(t1)&0xffffff;}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=(r-0xd)&0xffffff;}X[tox(t2)]=t1;}
{int t1=sx(a>>32);r5=(t1)&0xffffff;}
{r3=modu(r3,sx(n3),0x17);}
{r2=(r2+1)&0xffffff;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2+1)&0xffffff;x0=t2;a=(i64)(t4)<<32;}
{int t1=sx(b>>32);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x1=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;x0=t2;b=(i64)(t4)<<32;}
{int t1=x1;u32 t2=r4;int t3=lim(a);u32 t4=r2;r4=(r4+1)&0xffffff;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;x0=t2;a=(i64)(t4)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r2;r4=(r4+1)&0xffffff;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{int t1=X[atx(r5)];u32 t2=r2;int t3=Y[aty(t2)];r2=(r2-1)&0xffffff;x0=t1;b=(i64)(t3)<<32;}
{int t1=lim(a);u32 t2=r2;r2=(r2+1)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{int t1=sx(n5);a=((i64)x1<<32);r5=(t1)&0xffffff;}
{int t1=sx(r4);r0=(t1)&0xffffff;}
{int t1=lim(b);{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;Y[toy(r2)]=t1;}
if(fz!=0){SPILL;S.call(r1,5);return;}
goto L2d4;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n2=n2;S.n3=n3;S.n4=n4;S.n5=n5;S.n7=n7;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n2=S.n2;n3=S.n3;n4=S.n4;n5=S.n5;n7=S.n7;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2c9_6(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n2=S.n2;u32 n3=S.n3;u32 n4=S.n4;u32 n5=S.n5;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int spins=0;int*const X=S.X;int*const Y=S.Y;
{u32 t1=r4;int t2=X[atx(t1)];int t3=Y[aty(r3)];r4=wrap(r4,(int)n4,0xf);x1=t2;b=(i64)(t3)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=wrap(r4,-1,0xf);r0=wrap(r0,1,0xf);x0=t2;y0=t4;}
{int t1=X[atx(r5)];int t2=Y[aty(r0)];fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;x0=t1;a=(i64)(t2)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=Y[aty(r3)];r4=wrap(r4,1,0xf);fv=__builtin_sub_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{int t1=lim(b);u32 t2=r4;r4=wrap(r4,1,0xf);fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;X[tox(t2)]=t1;}
{int t1=X[atx(r0)];r1=(t1)&0xffffff;}
{int t1=lim(b);u32 t2=r7;int t3=lim(a);u32 t4=r0;r7=(r7+n7)&0xffffff;r0=wrap(r0,1,0xf);b=0;fz=fe=0;fv=0;X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=wrap(r0,(int)n0,0xf);r5=(t2)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r3;r4=wrap(r4,1,0xf);r3=wrap(r3,(int)n3,0x7);a=(i64)(t2)<<32;Y[toy(t4)]=t3;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=wrap(r4,1,0xf);r0=wrap(r0,(int)n0,0xf);{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x0=t2;y0=t4;}
if(fz!=0){SPILL;S.call(r1,6);return;}
L2d4:;if(++spins>64){SPILL;S.trap(0x2d4);S.call(r1,6);return;}{r4=wrap(r4,-1,0xf);b=0;fz=fe=0;fv=0;}
{r4=wrap(r4,-1,0xf);}
{u32 t1=r4;int t2=Y[aty(t1)];r4=wrap(r4,-(int)n4,0xf);x0=t2;}
{r3=wrap(r3,-(int)n3,0x7);set1(a,(int)(a>>32)^(x0));fz=sx(a>>32);fv=0;}
{int t1=x0;X[0xf]=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=wrap(r4,1,0xf);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];r4=wrap(r4,-1,0xf);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r1=(t2)&0xffffff;}
{int t1=X[0xc];{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=t1;}
{int t1=y0;int t2=lim(b);u32 t3=r4;r4=wrap(r4,(int)n4,0xf);{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t1)<<32;Y[toy(t3)]=t2;}
{r0=wrap(r0,-(int)n0,0xf);}
{u32 t1=r0;int t2=Y[aty(t1)];r0=wrap(r0,-1,0xf);y0=t2;}
{int t1=sx(r5);n5=(t1)&0xffffff;}
{int t1=sx(a>>32);{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r5=(t1)&0xffffff;}
{int t1=X[0xe];a=(i64)(t1)<<32;}
{int t1=sx(r3);if(a>=b){b=a;fc=0;}else fc=1;r2=(t1)&0xffffff;}
{r3=wrap(r3,(int)n3,0x7);}
{int t1=lim(b);y0=t1;}
{int t1=lim(b);u32 t2=r0;r0=wrap(r0,-1,0xf);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r2;int t2=X[atx(t1)];r2=wrap(r2,1,0x7);x0=t2;}
{int t1=sx(b>>32);x1=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,1,0x7);x0=t2;a=(i64)(t4)<<32;}
{int t1=x1;u32 t2=r4;r4=wrap(r4,1,0xf);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{int t1=X[atx(r5)];u32 t2=r2;int t3=Y[aty(t2)];r2=wrap(r2,-1,0x7);x0=t1;b=(i64)(t3)<<32;}
{int t1=lim(a);u32 t2=r2;r2=wrap(r2,1,0x7);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{a=((i64)x1<<32);x0=773;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=wrap(r,-0xe,0xf);}X[tox(t2)]=t1;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);r4=wrap(r4,1,0xf);{u64 q=((i64)y0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t2;Y[toy(r2)]=t3;}
{int t1=X[atx(r0)];x0=t1;}
{int t1=X[0xb];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t1;}
{int t1=sx(n5);r5=(t1)&0xffffff;}
{int t1=sx(a>>32);u32 t2=r0;r0=wrap(r0,(int)n0,0xf);set1(a,(int)(a>>32)&(x1));fz=sx(a>>32);fv=0;Y[toy(t2)]=t1;}
{int t1=sx(a>>32);u32 t2=r0;r0=wrap(r0,1,0xf);X[tox(t2)]=t1;}
{int t1=sx(a>>32);a=(i64)(t1)<<32;}
{r0=wrap(r0,1,0xf);{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0){SPILL;S.call(r1,6);return;}
goto L310;
L310:;{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r0=wrap(r0,-1,0xf);r4=wrap(r4,-1,0xf);x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r0=wrap(r0,-1,0xf);r4=wrap(r4,-1,0xf);x0=t2;y0=t4;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=wrap(r0,-(int)n0,0xf);b=(i64)(t2)<<32;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=wrap(r0,(int)n0,0xf);y0=t2;}
{int t1=X[0xb];set1(a,(int)(a>>32)^(y0));fz=sx(a>>32);fv=0;x0=t1;}
{r3=wrap(r3,-(int)n3,0x7);set1(b,(int)(b>>32)&(x0));fz=sx(b>>32);fv=0;}
{int t1=X[0xc];{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;y0=t1;}
{{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=713;}
{int t1=sx(r5);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;n5=(t1)&0xffffff;}
{int t1=sx(r3);{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r2=(t1)&0xffffff;}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=wrap(r,-0xd,0xf);}X[tox(t2)]=t1;}
{int t1=sx(a>>32);r5=(t1)&0xffffff;}
{r3=wrap(r3,(int)n3,0x7);}
{r2=wrap(r2,1,0x7);}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,1,0x7);x0=t2;a=(i64)(t4)<<32;}
{int t1=sx(b>>32);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x1=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);x0=t2;b=(i64)(t4)<<32;}
{int t1=x1;u32 t2=r4;int t3=lim(a);u32 t4=r2;r4=wrap(r4,1,0xf);r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);x0=t2;a=(i64)(t4)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r2;r4=wrap(r4,1,0xf);r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{int t1=X[atx(r5)];u32 t2=r2;int t3=Y[aty(t2)];r2=wrap(r2,-1,0x7);x0=t1;b=(i64)(t3)<<32;}
{int t1=lim(a);u32 t2=r2;r2=wrap(r2,1,0x7);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{int t1=sx(n5);a=((i64)x1<<32);r5=(t1)&0xffffff;}
{int t1=sx(r4);r0=(t1)&0xffffff;}
{int t1=lim(b);{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;Y[toy(r2)]=t1;}
if(fz!=0){SPILL;S.call(r1,6);return;}
goto L2d4;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n2=n2;S.n3=n3;S.n4=n4;S.n5=n5;S.n7=n7;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n2=S.n2;n3=S.n3;n4=S.n4;n5=S.n5;n7=S.n7;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2c9_9(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n2=S.n2;u32 n3=S.n3;u32 n4=S.n4;u32 n5=S.n5;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int spins=0;int*const X=S.X;int*const Y=S.Y;
{u32 t1=r4;int t2=X[atx(t1)];int t3=Y[aty(r3)];r4=(r4+n4)&0xffffff;x1=t2;b=(i64)(t3)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r0=(r0+1)&0xffffff;x0=t2;y0=t4;}
{int t1=X[atx(r5)];int t2=Y[aty(r0)];fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;x0=t1;a=(i64)(t2)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=Y[aty(r3)];r4=(r4+1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{int t1=lim(b);u32 t2=r4;r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;X[tox(t2)]=t1;}
{int t1=X[atx(r0)];r1=(t1)&0xffffff;}
{int t1=lim(b);u32 t2=r7;int t3=lim(a);u32 t4=r0;r7=(r7+n7)&0xffffff;r0=(r0+1)&0xffffff;b=0;fz=fe=0;fv=0;X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+n0)&0xffffff;r5=(t2)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r3;r4=(r4+1)&0xffffff;r3=modu(r3,sx(n3),0x17);a=(i64)(t2)<<32;Y[toy(t4)]=t3;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=(r4+1)&0xffffff;r0=(r0+n0)&0xffffff;{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x0=t2;y0=t4;}
if(fz!=0){SPILL;S.call(r1,9);return;}
L2d4:;if(++spins>64){SPILL;S.trap(0x2d4);S.call(r1,9);return;}{r4=(r4-1)&0xffffff;b=0;fz=fe=0;fv=0;}
{r4=(r4-1)&0xffffff;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4-n4)&0xffffff;x0=t2;}
{r3=modu(r3,-sx(n3),0x17);set1(a,(int)(a>>32)^(x0));fz=sx(a>>32);fv=0;}
{int t1=x0;X[0xf]=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+1)&0xffffff;{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4-1)&0xffffff;{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r1=(t2)&0xffffff;}
{int t1=X[0xc];{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=t1;}
{int t1=y0;int t2=lim(b);u32 t3=r4;r4=(r4+n4)&0xffffff;{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t1)<<32;Y[toy(t3)]=t2;}
{r0=(r0-n0)&0xffffff;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0-1)&0xffffff;y0=t2;}
{int t1=sx(r5);n5=(t1)&0xffffff;}
{int t1=sx(a>>32);{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r5=(t1)&0xffffff;}
{int t1=X[0xe];a=(i64)(t1)<<32;}
{int t1=sx(r3);if(a>=b){b=a;fc=0;}else fc=1;r2=(t1)&0xffffff;}
{r3=modu(r3,sx(n3),0x17);}
{int t1=lim(b);y0=t1;}
{int t1=lim(b);u32 t2=r0;r0=(r0-1)&0xffffff;{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r2;int t2=X[atx(t1)];r2=agu(r2,sx(1),m2);x0=t2;}
{int t1=sx(b>>32);x1=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=x1;u32 t2=r4;r4=(r4+1)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{int t1=X[atx(r5)];u32 t2=r2;int t3=Y[aty(t2)];r2=agu(r2,-sx(1),m2);x0=t1;b=(i64)(t3)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(1),m2);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{a=((i64)x1<<32);x0=773;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r-0xe)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);r4=(r4+1)&0xffffff;{u64 q=((i64)y0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t2;Y[toy(r2)]=t3;}
{int t1=X[atx(r0)];x0=t1;}
{int t1=X[0xb];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t1;}
{int t1=sx(n5);r5=(t1)&0xffffff;}
{int t1=sx(a>>32);u32 t2=r0;r0=(r0+n0)&0xffffff;set1(a,(int)(a>>32)&(x1));fz=sx(a>>32);fv=0;Y[toy(t2)]=t1;}
{int t1=sx(a>>32);u32 t2=r0;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=sx(a>>32);a=(i64)(t1)<<32;}
{r0=(r0+1)&0xffffff;{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0){SPILL;S.call(r1,9);return;}
goto L310;
L310:;{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r0=(r0-1)&0xffffff;r4=(r4-1)&0xffffff;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r0=(r0-1)&0xffffff;r4=(r4-1)&0xffffff;x0=t2;y0=t4;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0-n0)&0xffffff;b=(i64)(t2)<<32;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+n0)&0xffffff;y0=t2;}
{int t1=X[0xb];set1(a,(int)(a>>32)^(y0));fz=sx(a>>32);fv=0;x0=t1;}
{r3=modu(r3,-sx(n3),0x17);set1(b,(int)(b>>32)&(x0));fz=sx(b>>32);fv=0;}
{int t1=X[0xc];{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;y0=t1;}
{{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=713;}
{int t1=sx(r5);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;n5=(t1)&0xffffff;}
{int t1=sx(r3);{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r2=(t1)&0xffffff;}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=(r-0xd)&0xffffff;}X[tox(t2)]=t1;}
{int t1=sx(a>>32);r5=(t1)&0xffffff;}
{r3=modu(r3,sx(n3),0x17);}
{r2=agu(r2,sx(1),m2);}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=sx(b>>32);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x1=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;b=(i64)(t4)<<32;}
{int t1=x1;u32 t2=r4;int t3=lim(a);u32 t4=r2;r4=(r4+1)&0xffffff;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r2;r4=(r4+1)&0xffffff;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{int t1=X[atx(r5)];u32 t2=r2;int t3=Y[aty(t2)];r2=agu(r2,-sx(1),m2);x0=t1;b=(i64)(t3)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(1),m2);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{int t1=sx(n5);a=((i64)x1<<32);r5=(t1)&0xffffff;}
{int t1=sx(r4);r0=(t1)&0xffffff;}
{int t1=lim(b);{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;Y[toy(r2)]=t1;}
if(fz!=0){SPILL;S.call(r1,9);return;}
goto L2d4;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n2=n2;S.n3=n3;S.n4=n4;S.n5=n5;S.n7=n7;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n2=S.n2;n3=S.n3;n4=S.n4;n5=S.n5;n7=S.n7;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2c9_10(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n2=S.n2;u32 n3=S.n3;u32 n4=S.n4;u32 n5=S.n5;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int spins=0;int*const X=S.X;int*const Y=S.Y;
{u32 t1=r4;int t2=X[atx(t1)];int t3=Y[aty(r3)];r4=(r4+n4)&0xffffff;x1=t2;b=(i64)(t3)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r0=(r0+1)&0xffffff;x0=t2;y0=t4;}
{int t1=X[atx(r5)];int t2=Y[aty(r0)];fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;x0=t1;a=(i64)(t2)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=Y[aty(r3)];r4=(r4+1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{int t1=lim(b);u32 t2=r4;r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;X[tox(t2)]=t1;}
{int t1=X[atx(r0)];r1=(t1)&0xffffff;}
{int t1=lim(b);u32 t2=r7;int t3=lim(a);u32 t4=r0;r7=(r7+n7)&0xffffff;r0=(r0+1)&0xffffff;b=0;fz=fe=0;fv=0;X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+n0)&0xffffff;r5=(t2)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r3;r4=(r4+1)&0xffffff;r3=wrap(r3,(int)n3,0xf);a=(i64)(t2)<<32;Y[toy(t4)]=t3;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=(r4+1)&0xffffff;r0=(r0+n0)&0xffffff;{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x0=t2;y0=t4;}
if(fz!=0){SPILL;S.call(r1,10);return;}
L2d4:;if(++spins>64){SPILL;S.trap(0x2d4);S.call(r1,10);return;}{r4=(r4-1)&0xffffff;b=0;fz=fe=0;fv=0;}
{r4=(r4-1)&0xffffff;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4-n4)&0xffffff;x0=t2;}
{r3=wrap(r3,-(int)n3,0xf);set1(a,(int)(a>>32)^(x0));fz=sx(a>>32);fv=0;}
{int t1=x0;X[0xf]=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+1)&0xffffff;{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4-1)&0xffffff;{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r1=(t2)&0xffffff;}
{int t1=X[0xc];{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=t1;}
{int t1=y0;int t2=lim(b);u32 t3=r4;r4=(r4+n4)&0xffffff;{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t1)<<32;Y[toy(t3)]=t2;}
{r0=(r0-n0)&0xffffff;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0-1)&0xffffff;y0=t2;}
{int t1=sx(r5);n5=(t1)&0xffffff;}
{int t1=sx(a>>32);{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r5=(t1)&0xffffff;}
{int t1=X[0xe];a=(i64)(t1)<<32;}
{int t1=sx(r3);if(a>=b){b=a;fc=0;}else fc=1;r2=(t1)&0xffffff;}
{r3=wrap(r3,(int)n3,0xf);}
{int t1=lim(b);y0=t1;}
{int t1=lim(b);u32 t2=r0;r0=(r0-1)&0xffffff;{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r2;int t2=X[atx(t1)];r2=agu(r2,sx(1),m2);x0=t2;}
{int t1=sx(b>>32);x1=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=x1;u32 t2=r4;r4=(r4+1)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{int t1=X[atx(r5)];u32 t2=r2;int t3=Y[aty(t2)];r2=agu(r2,-sx(1),m2);x0=t1;b=(i64)(t3)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(1),m2);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{a=((i64)x1<<32);x0=773;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r-0xe)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);r4=(r4+1)&0xffffff;{u64 q=((i64)y0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t2;Y[toy(r2)]=t3;}
{int t1=X[atx(r0)];x0=t1;}
{int t1=X[0xb];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t1;}
{int t1=sx(n5);r5=(t1)&0xffffff;}
{int t1=sx(a>>32);u32 t2=r0;r0=(r0+n0)&0xffffff;set1(a,(int)(a>>32)&(x1));fz=sx(a>>32);fv=0;Y[toy(t2)]=t1;}
{int t1=sx(a>>32);u32 t2=r0;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=sx(a>>32);a=(i64)(t1)<<32;}
{r0=(r0+1)&0xffffff;{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0){SPILL;S.call(r1,10);return;}
goto L310;
L310:;{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r0=(r0-1)&0xffffff;r4=(r4-1)&0xffffff;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r0=(r0-1)&0xffffff;r4=(r4-1)&0xffffff;x0=t2;y0=t4;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0-n0)&0xffffff;b=(i64)(t2)<<32;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+n0)&0xffffff;y0=t2;}
{int t1=X[0xb];set1(a,(int)(a>>32)^(y0));fz=sx(a>>32);fv=0;x0=t1;}
{r3=wrap(r3,-(int)n3,0xf);set1(b,(int)(b>>32)&(x0));fz=sx(b>>32);fv=0;}
{int t1=X[0xc];{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;y0=t1;}
{{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=713;}
{int t1=sx(r5);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;n5=(t1)&0xffffff;}
{int t1=sx(r3);{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r2=(t1)&0xffffff;}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=(r-0xd)&0xffffff;}X[tox(t2)]=t1;}
{int t1=sx(a>>32);r5=(t1)&0xffffff;}
{r3=wrap(r3,(int)n3,0xf);}
{r2=agu(r2,sx(1),m2);}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=sx(b>>32);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x1=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;b=(i64)(t4)<<32;}
{int t1=x1;u32 t2=r4;int t3=lim(a);u32 t4=r2;r4=(r4+1)&0xffffff;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r2;r4=(r4+1)&0xffffff;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{int t1=X[atx(r5)];u32 t2=r2;int t3=Y[aty(t2)];r2=agu(r2,-sx(1),m2);x0=t1;b=(i64)(t3)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(1),m2);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{int t1=sx(n5);a=((i64)x1<<32);r5=(t1)&0xffffff;}
{int t1=sx(r4);r0=(t1)&0xffffff;}
{int t1=lim(b);{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;Y[toy(r2)]=t1;}
if(fz!=0){SPILL;S.call(r1,10);return;}
goto L2d4;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n2=n2;S.n3=n3;S.n4=n4;S.n5=n5;S.n7=n7;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n2=S.n2;n3=S.n3;n4=S.n4;n5=S.n5;n7=S.n7;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2c9_11(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n2=S.n2;u32 n3=S.n3;u32 n4=S.n4;u32 n5=S.n5;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int spins=0;int*const X=S.X;int*const Y=S.Y;
{u32 t1=r4;int t2=X[atx(t1)];int t3=Y[aty(r3)];r4=modu(r4,sx(n4),0x17);x1=t2;b=(i64)(t3)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=modu(r4,-sx(1),0x17);r0=modu(r0,sx(1),0x17);x0=t2;y0=t4;}
{int t1=X[atx(r5)];int t2=Y[aty(r0)];fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;x0=t1;a=(i64)(t2)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=Y[aty(r3)];r4=modu(r4,sx(1),0x17);fv=__builtin_sub_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{int t1=lim(b);u32 t2=r4;r4=modu(r4,sx(1),0x17);fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;X[tox(t2)]=t1;}
{int t1=X[atx(r0)];r1=(t1)&0xffffff;}
{int t1=lim(b);u32 t2=r7;int t3=lim(a);u32 t4=r0;r7=wrap(r7,(int)n7,0x1f);r0=modu(r0,sx(1),0x17);b=0;fz=fe=0;fv=0;X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=modu(r0,sx(n0),0x17);r5=(t2)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r3;r4=modu(r4,sx(1),0x17);r3=wrap(r3,(int)n3,0xf);a=(i64)(t2)<<32;Y[toy(t4)]=t3;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=modu(r4,sx(1),0x17);r0=modu(r0,sx(n0),0x17);{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x0=t2;y0=t4;}
if(fz!=0){SPILL;S.call(r1,11);return;}
L2d4:;if(++spins>64){SPILL;S.trap(0x2d4);S.call(r1,11);return;}{r4=modu(r4,-sx(1),0x17);b=0;fz=fe=0;fv=0;}
{r4=modu(r4,-sx(1),0x17);}
{u32 t1=r4;int t2=Y[aty(t1)];r4=modu(r4,-sx(n4),0x17);x0=t2;}
{r3=wrap(r3,-(int)n3,0xf);set1(a,(int)(a>>32)^(x0));fz=sx(a>>32);fv=0;}
{int t1=x0;X[0xf]=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=modu(r4,sx(1),0x17);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];r4=modu(r4,-sx(1),0x17);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r1=(t2)&0xffffff;}
{int t1=X[0xc];{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=t1;}
{int t1=y0;int t2=lim(b);u32 t3=r4;r4=modu(r4,sx(n4),0x17);{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t1)<<32;Y[toy(t3)]=t2;}
{r0=modu(r0,-sx(n0),0x17);}
{u32 t1=r0;int t2=Y[aty(t1)];r0=modu(r0,-sx(1),0x17);y0=t2;}
{int t1=sx(r5);n5=(t1)&0xffffff;}
{int t1=sx(a>>32);{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r5=(t1)&0xffffff;}
{int t1=X[0xe];a=(i64)(t1)<<32;}
{int t1=sx(r3);if(a>=b){b=a;fc=0;}else fc=1;r2=(t1)&0xffffff;}
{r3=wrap(r3,(int)n3,0xf);}
{int t1=lim(b);y0=t1;}
{int t1=lim(b);u32 t2=r0;r0=modu(r0,-sx(1),0x17);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r2;int t2=X[atx(t1)];r2=agu(r2,sx(1),m2);x0=t2;}
{int t1=sx(b>>32);x1=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=x1;u32 t2=r4;r4=modu(r4,sx(1),0x17);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{int t1=X[atx(r5)];u32 t2=r2;int t3=Y[aty(t2)];r2=agu(r2,-sx(1),m2);x0=t1;b=(i64)(t3)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(1),m2);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{a=((i64)x1<<32);x0=773;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=modu(r,-sx(0xe),0x17);}X[tox(t2)]=t1;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);r4=modu(r4,sx(1),0x17);{u64 q=((i64)y0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t2;Y[toy(r2)]=t3;}
{int t1=X[atx(r0)];x0=t1;}
{int t1=X[0xb];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t1;}
{int t1=sx(n5);r5=(t1)&0xffffff;}
{int t1=sx(a>>32);u32 t2=r0;r0=modu(r0,sx(n0),0x17);set1(a,(int)(a>>32)&(x1));fz=sx(a>>32);fv=0;Y[toy(t2)]=t1;}
{int t1=sx(a>>32);u32 t2=r0;r0=modu(r0,sx(1),0x17);X[tox(t2)]=t1;}
{int t1=sx(a>>32);a=(i64)(t1)<<32;}
{r0=modu(r0,sx(1),0x17);{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0){SPILL;S.call(r1,11);return;}
goto L310;
L310:;{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r0=modu(r0,-sx(1),0x17);r4=modu(r4,-sx(1),0x17);x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r0=modu(r0,-sx(1),0x17);r4=modu(r4,-sx(1),0x17);x0=t2;y0=t4;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=modu(r0,-sx(n0),0x17);b=(i64)(t2)<<32;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=modu(r0,sx(n0),0x17);y0=t2;}
{int t1=X[0xb];set1(a,(int)(a>>32)^(y0));fz=sx(a>>32);fv=0;x0=t1;}
{r3=wrap(r3,-(int)n3,0xf);set1(b,(int)(b>>32)&(x0));fz=sx(b>>32);fv=0;}
{int t1=X[0xc];{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;y0=t1;}
{{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=713;}
{int t1=sx(r5);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;n5=(t1)&0xffffff;}
{int t1=sx(r3);{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r2=(t1)&0xffffff;}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=modu(r,-sx(0xd),0x17);}X[tox(t2)]=t1;}
{int t1=sx(a>>32);r5=(t1)&0xffffff;}
{r3=wrap(r3,(int)n3,0xf);}
{r2=agu(r2,sx(1),m2);}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=sx(b>>32);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x1=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;b=(i64)(t4)<<32;}
{int t1=x1;u32 t2=r4;int t3=lim(a);u32 t4=r2;r4=modu(r4,sx(1),0x17);r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r2;r4=modu(r4,sx(1),0x17);r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{int t1=X[atx(r5)];u32 t2=r2;int t3=Y[aty(t2)];r2=agu(r2,-sx(1),m2);x0=t1;b=(i64)(t3)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(1),m2);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{int t1=sx(n5);a=((i64)x1<<32);r5=(t1)&0xffffff;}
{int t1=sx(r4);r0=(t1)&0xffffff;}
{int t1=lim(b);{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;Y[toy(r2)]=t1;}
if(fz!=0){SPILL;S.call(r1,11);return;}
goto L2d4;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n2=n2;S.n3=n3;S.n4=n4;S.n5=n5;S.n7=n7;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n2=S.n2;n3=S.n3;n4=S.n4;n5=S.n5;n7=S.n7;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2c9_12(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n2=S.n2;u32 n3=S.n3;u32 n4=S.n4;u32 n5=S.n5;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int spins=0;int*const X=S.X;int*const Y=S.Y;
{u32 t1=r4;int t2=X[atx(t1)];int t3=Y[aty(r3)];r4=wrap(r4,(int)n4,0xf);x1=t2;b=(i64)(t3)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=wrap(r4,-1,0xf);r0=wrap(r0,1,0xf);x0=t2;y0=t4;}
{int t1=X[atx(r5)];int t2=Y[aty(r0)];fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;x0=t1;a=(i64)(t2)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=Y[aty(r3)];r4=wrap(r4,1,0xf);fv=__builtin_sub_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{int t1=lim(b);u32 t2=r4;r4=wrap(r4,1,0xf);fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;X[tox(t2)]=t1;}
{int t1=X[atx(r0)];r1=(t1)&0xffffff;}
{int t1=lim(b);u32 t2=r7;int t3=lim(a);u32 t4=r0;r7=(r7+n7)&0xffffff;r0=wrap(r0,1,0xf);b=0;fz=fe=0;fv=0;X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=wrap(r0,(int)n0,0xf);r5=(t2)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r3;r4=wrap(r4,1,0xf);r3=wrap(r3,(int)n3,0x7);a=(i64)(t2)<<32;Y[toy(t4)]=t3;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=wrap(r4,1,0xf);r0=wrap(r0,(int)n0,0xf);{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x0=t2;y0=t4;}
if(fz!=0){SPILL;S.call(r1,12);return;}
L2d4:;if(++spins>64){SPILL;S.trap(0x2d4);S.call(r1,12);return;}{r4=wrap(r4,-1,0xf);b=0;fz=fe=0;fv=0;}
{r4=wrap(r4,-1,0xf);}
{u32 t1=r4;int t2=Y[aty(t1)];r4=wrap(r4,-(int)n4,0xf);x0=t2;}
{r3=wrap(r3,-(int)n3,0x7);set1(a,(int)(a>>32)^(x0));fz=sx(a>>32);fv=0;}
{int t1=x0;X[0xf]=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=wrap(r4,1,0xf);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];r4=wrap(r4,-1,0xf);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r1=(t2)&0xffffff;}
{int t1=X[0xc];{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=t1;}
{int t1=y0;int t2=lim(b);u32 t3=r4;r4=wrap(r4,(int)n4,0xf);{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t1)<<32;Y[toy(t3)]=t2;}
{r0=wrap(r0,-(int)n0,0xf);}
{u32 t1=r0;int t2=Y[aty(t1)];r0=wrap(r0,-1,0xf);y0=t2;}
{int t1=sx(r5);n5=(t1)&0xffffff;}
{int t1=sx(a>>32);{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r5=(t1)&0xffffff;}
{int t1=X[0xe];a=(i64)(t1)<<32;}
{int t1=sx(r3);if(a>=b){b=a;fc=0;}else fc=1;r2=(t1)&0xffffff;}
{r3=wrap(r3,(int)n3,0x7);}
{int t1=lim(b);y0=t1;}
{int t1=lim(b);u32 t2=r0;r0=wrap(r0,-1,0xf);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r2;int t2=X[atx(t1)];r2=agu(r2,sx(1),m2);x0=t2;}
{int t1=sx(b>>32);x1=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=x1;u32 t2=r4;r4=wrap(r4,1,0xf);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{int t1=X[atx(r5)];u32 t2=r2;int t3=Y[aty(t2)];r2=agu(r2,-sx(1),m2);x0=t1;b=(i64)(t3)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(1),m2);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{a=((i64)x1<<32);x0=773;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=wrap(r,-0xe,0xf);}X[tox(t2)]=t1;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);r4=wrap(r4,1,0xf);{u64 q=((i64)y0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t2;Y[toy(r2)]=t3;}
{int t1=X[atx(r0)];x0=t1;}
{int t1=X[0xb];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t1;}
{int t1=sx(n5);r5=(t1)&0xffffff;}
{int t1=sx(a>>32);u32 t2=r0;r0=wrap(r0,(int)n0,0xf);set1(a,(int)(a>>32)&(x1));fz=sx(a>>32);fv=0;Y[toy(t2)]=t1;}
{int t1=sx(a>>32);u32 t2=r0;r0=wrap(r0,1,0xf);X[tox(t2)]=t1;}
{int t1=sx(a>>32);a=(i64)(t1)<<32;}
{r0=wrap(r0,1,0xf);{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0){SPILL;S.call(r1,12);return;}
goto L310;
L310:;{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r0=wrap(r0,-1,0xf);r4=wrap(r4,-1,0xf);x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r0=wrap(r0,-1,0xf);r4=wrap(r4,-1,0xf);x0=t2;y0=t4;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=wrap(r0,-(int)n0,0xf);b=(i64)(t2)<<32;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=wrap(r0,(int)n0,0xf);y0=t2;}
{int t1=X[0xb];set1(a,(int)(a>>32)^(y0));fz=sx(a>>32);fv=0;x0=t1;}
{r3=wrap(r3,-(int)n3,0x7);set1(b,(int)(b>>32)&(x0));fz=sx(b>>32);fv=0;}
{int t1=X[0xc];{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;y0=t1;}
{{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=713;}
{int t1=sx(r5);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;n5=(t1)&0xffffff;}
{int t1=sx(r3);{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r2=(t1)&0xffffff;}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=wrap(r,-0xd,0xf);}X[tox(t2)]=t1;}
{int t1=sx(a>>32);r5=(t1)&0xffffff;}
{r3=wrap(r3,(int)n3,0x7);}
{r2=agu(r2,sx(1),m2);}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=sx(b>>32);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x1=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;b=(i64)(t4)<<32;}
{int t1=x1;u32 t2=r4;int t3=lim(a);u32 t4=r2;r4=wrap(r4,1,0xf);r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r2;r4=wrap(r4,1,0xf);r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{int t1=X[atx(r5)];u32 t2=r2;int t3=Y[aty(t2)];r2=agu(r2,-sx(1),m2);x0=t1;b=(i64)(t3)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(1),m2);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{int t1=sx(n5);a=((i64)x1<<32);r5=(t1)&0xffffff;}
{int t1=sx(r4);r0=(t1)&0xffffff;}
{int t1=lim(b);{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;Y[toy(r2)]=t1;}
if(fz!=0){SPILL;S.call(r1,12);return;}
goto L2d4;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n2=n2;S.n3=n3;S.n4=n4;S.n5=n5;S.n7=n7;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n2=S.n2;n3=S.n3;n4=S.n4;n5=S.n5;n7=S.n7;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2c9_13(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n2=S.n2;u32 n3=S.n3;u32 n4=S.n4;u32 n5=S.n5;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int spins=0;int*const X=S.X;int*const Y=S.Y;
{u32 t1=r4;int t2=X[atx(t1)];int t3=Y[aty(r3)];r4=wrap(r4,(int)n4,0x1f);x1=t2;b=(i64)(t3)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=wrap(r4,-1,0x1f);r0=wrap(r0,1,0x1f);x0=t2;y0=t4;}
{int t1=X[atx(r5)];int t2=Y[aty(r0)];fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;x0=t1;a=(i64)(t2)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=Y[aty(r3)];r4=wrap(r4,1,0x1f);fv=__builtin_sub_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{int t1=lim(b);u32 t2=r4;r4=wrap(r4,1,0x1f);fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;X[tox(t2)]=t1;}
{int t1=X[atx(r0)];r1=(t1)&0xffffff;}
{int t1=lim(b);u32 t2=r7;int t3=lim(a);u32 t4=r0;r7=modu(r7,sx(n7),0x2f);r0=wrap(r0,1,0x1f);b=0;fz=fe=0;fv=0;X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=wrap(r0,(int)n0,0x1f);r5=(t2)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r3;r4=wrap(r4,1,0x1f);r3=modu(r3,sx(n3),0x17);a=(i64)(t2)<<32;Y[toy(t4)]=t3;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=wrap(r4,1,0x1f);r0=wrap(r0,(int)n0,0x1f);{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x0=t2;y0=t4;}
if(fz!=0){SPILL;S.call(r1,13);return;}
L2d4:;if(++spins>64){SPILL;S.trap(0x2d4);S.call(r1,13);return;}{r4=wrap(r4,-1,0x1f);b=0;fz=fe=0;fv=0;}
{r4=wrap(r4,-1,0x1f);}
{u32 t1=r4;int t2=Y[aty(t1)];r4=wrap(r4,-(int)n4,0x1f);x0=t2;}
{r3=modu(r3,-sx(n3),0x17);set1(a,(int)(a>>32)^(x0));fz=sx(a>>32);fv=0;}
{int t1=x0;X[0xf]=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=wrap(r4,1,0x1f);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];r4=wrap(r4,-1,0x1f);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r1=(t2)&0xffffff;}
{int t1=X[0xc];{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=t1;}
{int t1=y0;int t2=lim(b);u32 t3=r4;r4=wrap(r4,(int)n4,0x1f);{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t1)<<32;Y[toy(t3)]=t2;}
{r0=wrap(r0,-(int)n0,0x1f);}
{u32 t1=r0;int t2=Y[aty(t1)];r0=wrap(r0,-1,0x1f);y0=t2;}
{int t1=sx(r5);n5=(t1)&0xffffff;}
{int t1=sx(a>>32);{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r5=(t1)&0xffffff;}
{int t1=X[0xe];a=(i64)(t1)<<32;}
{int t1=sx(r3);if(a>=b){b=a;fc=0;}else fc=1;r2=(t1)&0xffffff;}
{r3=modu(r3,sx(n3),0x17);}
{int t1=lim(b);y0=t1;}
{int t1=lim(b);u32 t2=r0;r0=wrap(r0,-1,0x1f);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r2;int t2=X[atx(t1)];r2=agu(r2,sx(1),m2);x0=t2;}
{int t1=sx(b>>32);x1=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=x1;u32 t2=r4;r4=wrap(r4,1,0x1f);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{int t1=X[atx(r5)];u32 t2=r2;int t3=Y[aty(t2)];r2=agu(r2,-sx(1),m2);x0=t1;b=(i64)(t3)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(1),m2);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{a=((i64)x1<<32);x0=773;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=wrap(r,-0xe,0x1f);}X[tox(t2)]=t1;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);r4=wrap(r4,1,0x1f);{u64 q=((i64)y0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t2;Y[toy(r2)]=t3;}
{int t1=X[atx(r0)];x0=t1;}
{int t1=X[0xb];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t1;}
{int t1=sx(n5);r5=(t1)&0xffffff;}
{int t1=sx(a>>32);u32 t2=r0;r0=wrap(r0,(int)n0,0x1f);set1(a,(int)(a>>32)&(x1));fz=sx(a>>32);fv=0;Y[toy(t2)]=t1;}
{int t1=sx(a>>32);u32 t2=r0;r0=wrap(r0,1,0x1f);X[tox(t2)]=t1;}
{int t1=sx(a>>32);a=(i64)(t1)<<32;}
{r0=wrap(r0,1,0x1f);{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0){SPILL;S.call(r1,13);return;}
goto L310;
L310:;{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r0=wrap(r0,-1,0x1f);r4=wrap(r4,-1,0x1f);x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r0=wrap(r0,-1,0x1f);r4=wrap(r4,-1,0x1f);x0=t2;y0=t4;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=wrap(r0,-(int)n0,0x1f);b=(i64)(t2)<<32;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=wrap(r0,(int)n0,0x1f);y0=t2;}
{int t1=X[0xb];set1(a,(int)(a>>32)^(y0));fz=sx(a>>32);fv=0;x0=t1;}
{r3=modu(r3,-sx(n3),0x17);set1(b,(int)(b>>32)&(x0));fz=sx(b>>32);fv=0;}
{int t1=X[0xc];{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;y0=t1;}
{{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=713;}
{int t1=sx(r5);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;n5=(t1)&0xffffff;}
{int t1=sx(r3);{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r2=(t1)&0xffffff;}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=wrap(r,-0xd,0x1f);}X[tox(t2)]=t1;}
{int t1=sx(a>>32);r5=(t1)&0xffffff;}
{r3=modu(r3,sx(n3),0x17);}
{r2=agu(r2,sx(1),m2);}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=sx(b>>32);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x1=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;b=(i64)(t4)<<32;}
{int t1=x1;u32 t2=r4;int t3=lim(a);u32 t4=r2;r4=wrap(r4,1,0x1f);r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r2;r4=wrap(r4,1,0x1f);r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{int t1=X[atx(r5)];u32 t2=r2;int t3=Y[aty(t2)];r2=agu(r2,-sx(1),m2);x0=t1;b=(i64)(t3)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(1),m2);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{int t1=sx(n5);a=((i64)x1<<32);r5=(t1)&0xffffff;}
{int t1=sx(r4);r0=(t1)&0xffffff;}
{int t1=lim(b);{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;Y[toy(r2)]=t1;}
if(fz!=0){SPILL;S.call(r1,13);return;}
goto L2d4;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.n0=n0;S.n2=n2;S.n3=n3;S.n4=n4;S.n5=n5;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;n0=S.n0;n2=S.n2;n3=S.n3;n4=S.n4;n5=S.n5;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2ff(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 n0=S.n0;u32 n2=S.n2;u32 n3=S.n3;u32 n4=S.n4;u32 n5=S.n5;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int spins=0;int*const X=S.X;int*const Y=S.Y;
goto L2ff;
L2d4:;if(++spins>64){SPILL;S.trap(0x2d4);S.call(r1,0);return;}{r4=(r4-1)&0xffffff;b=0;fz=fe=0;fv=0;}
{r4=(r4-1)&0xffffff;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4-n4)&0xffffff;x0=t2;}
{r3=(r3-n3)&0xffffff;set1(a,(int)(a>>32)^(x0));fz=sx(a>>32);fv=0;}
{int t1=x0;X[0xf]=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+1)&0xffffff;{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4-1)&0xffffff;{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r1=(t2)&0xffffff;}
{int t1=X[0xc];{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=t1;}
{int t1=y0;int t2=lim(b);u32 t3=r4;r4=(r4+n4)&0xffffff;{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t1)<<32;Y[toy(t3)]=t2;}
{r0=(r0-n0)&0xffffff;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0-1)&0xffffff;y0=t2;}
{int t1=sx(r5);n5=(t1)&0xffffff;}
{int t1=sx(a>>32);{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r5=(t1)&0xffffff;}
{int t1=X[0xe];a=(i64)(t1)<<32;}
{int t1=sx(r3);if(a>=b){b=a;fc=0;}else fc=1;r2=(t1)&0xffffff;}
{r3=(r3+n3)&0xffffff;}
{int t1=lim(b);y0=t1;}
{int t1=lim(b);u32 t2=r0;r0=(r0-1)&0xffffff;{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2+1)&0xffffff;x0=t2;}
{int t1=sx(b>>32);x1=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2+1)&0xffffff;x0=t2;a=(i64)(t4)<<32;}
{int t1=x1;u32 t2=r4;r4=(r4+1)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{int t1=X[atx(r5)];u32 t2=r2;int t3=Y[aty(t2)];r2=(r2-1)&0xffffff;x0=t1;b=(i64)(t3)<<32;}
{int t1=lim(a);u32 t2=r2;r2=(r2+1)&0xffffff;{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{a=((i64)x1<<32);x0=773;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r-0xe)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);r4=(r4+1)&0xffffff;{u64 q=((i64)y0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t2;Y[toy(r2)]=t3;}
{int t1=X[atx(r0)];x0=t1;}
{int t1=X[0xb];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t1;}
{int t1=sx(n5);r5=(t1)&0xffffff;}
L2ff:;{int t1=sx(a>>32);u32 t2=r0;r0=(r0+n0)&0xffffff;set1(a,(int)(a>>32)&(x1));fz=sx(a>>32);fv=0;Y[toy(t2)]=t1;}
{int t1=sx(a>>32);u32 t2=r0;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=sx(a>>32);a=(i64)(t1)<<32;}
{r0=(r0+1)&0xffffff;{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0){SPILL;S.call(r1,0);return;}
goto L310;
L310:;{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r0=(r0-1)&0xffffff;r4=(r4-1)&0xffffff;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r0=(r0-1)&0xffffff;r4=(r4-1)&0xffffff;x0=t2;y0=t4;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0-n0)&0xffffff;b=(i64)(t2)<<32;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+n0)&0xffffff;y0=t2;}
{int t1=X[0xb];set1(a,(int)(a>>32)^(y0));fz=sx(a>>32);fv=0;x0=t1;}
{r3=(r3-n3)&0xffffff;set1(b,(int)(b>>32)&(x0));fz=sx(b>>32);fv=0;}
{int t1=X[0xc];{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;y0=t1;}
{{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=713;}
{int t1=sx(r5);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;n5=(t1)&0xffffff;}
{int t1=sx(r3);{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r2=(t1)&0xffffff;}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=(r-0xd)&0xffffff;}X[tox(t2)]=t1;}
{int t1=sx(a>>32);r5=(t1)&0xffffff;}
{r3=(r3+n3)&0xffffff;}
{r2=(r2+1)&0xffffff;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2+1)&0xffffff;x0=t2;a=(i64)(t4)<<32;}
{int t1=sx(b>>32);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x1=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;x0=t2;b=(i64)(t4)<<32;}
{int t1=x1;u32 t2=r4;int t3=lim(a);u32 t4=r2;r4=(r4+1)&0xffffff;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;x0=t2;a=(i64)(t4)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r2;r4=(r4+1)&0xffffff;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{int t1=X[atx(r5)];u32 t2=r2;int t3=Y[aty(t2)];r2=(r2-1)&0xffffff;x0=t1;b=(i64)(t3)<<32;}
{int t1=lim(a);u32 t2=r2;r2=(r2+1)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{int t1=sx(n5);a=((i64)x1<<32);r5=(t1)&0xffffff;}
{int t1=sx(r4);r0=(t1)&0xffffff;}
{int t1=lim(b);{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;Y[toy(r2)]=t1;}
if(fz!=0){SPILL;S.call(r1,0);return;}
goto L2d4;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.n0=n0;S.n2=n2;S.n3=n3;S.n4=n4;S.n5=n5;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;n0=S.n0;n2=S.n2;n3=S.n3;n4=S.n4;n5=S.n5;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2ff_1(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 n0=S.n0;u32 n2=S.n2;u32 n3=S.n3;u32 n4=S.n4;u32 n5=S.n5;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int spins=0;int*const X=S.X;int*const Y=S.Y;
goto L2ff;
L2d4:;if(++spins>64){SPILL;S.trap(0x2d4);S.call(r1,1);return;}{r4=(r4-1)&0xffffff;b=0;fz=fe=0;fv=0;}
{r4=(r4-1)&0xffffff;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4-n4)&0xffffff;x0=t2;}
{r3=(r3-n3)&0xffffff;set1(a,(int)(a>>32)^(x0));fz=sx(a>>32);fv=0;}
{int t1=x0;X[0xf]=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+1)&0xffffff;{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4-1)&0xffffff;{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r1=(t2)&0xffffff;}
{int t1=X[0xc];{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=t1;}
{int t1=y0;int t2=lim(b);u32 t3=r4;r4=(r4+n4)&0xffffff;{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t1)<<32;Y[toy(t3)]=t2;}
{r0=(r0-n0)&0xffffff;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0-1)&0xffffff;y0=t2;}
{int t1=sx(r5);n5=(t1)&0xffffff;}
{int t1=sx(a>>32);{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r5=(t1)&0xffffff;}
{int t1=X[0xe];a=(i64)(t1)<<32;}
{int t1=sx(r3);if(a>=b){b=a;fc=0;}else fc=1;r2=(t1)&0xffffff;}
{r3=(r3+n3)&0xffffff;}
{int t1=lim(b);y0=t1;}
{int t1=lim(b);u32 t2=r0;r0=(r0-1)&0xffffff;{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r2;int t2=X[atx(t1)];r2=agu(r2,sx(1),m2);x0=t2;}
{int t1=sx(b>>32);x1=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=x1;u32 t2=r4;r4=(r4+1)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{int t1=X[atx(r5)];u32 t2=r2;int t3=Y[aty(t2)];r2=agu(r2,-sx(1),m2);x0=t1;b=(i64)(t3)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(1),m2);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{a=((i64)x1<<32);x0=773;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r-0xe)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);r4=(r4+1)&0xffffff;{u64 q=((i64)y0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t2;Y[toy(r2)]=t3;}
{int t1=X[atx(r0)];x0=t1;}
{int t1=X[0xb];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t1;}
{int t1=sx(n5);r5=(t1)&0xffffff;}
L2ff:;{int t1=sx(a>>32);u32 t2=r0;r0=(r0+n0)&0xffffff;set1(a,(int)(a>>32)&(x1));fz=sx(a>>32);fv=0;Y[toy(t2)]=t1;}
{int t1=sx(a>>32);u32 t2=r0;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=sx(a>>32);a=(i64)(t1)<<32;}
{r0=(r0+1)&0xffffff;{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0){SPILL;S.call(r1,1);return;}
goto L310;
L310:;{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r0=(r0-1)&0xffffff;r4=(r4-1)&0xffffff;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r0=(r0-1)&0xffffff;r4=(r4-1)&0xffffff;x0=t2;y0=t4;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0-n0)&0xffffff;b=(i64)(t2)<<32;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+n0)&0xffffff;y0=t2;}
{int t1=X[0xb];set1(a,(int)(a>>32)^(y0));fz=sx(a>>32);fv=0;x0=t1;}
{r3=(r3-n3)&0xffffff;set1(b,(int)(b>>32)&(x0));fz=sx(b>>32);fv=0;}
{int t1=X[0xc];{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;y0=t1;}
{{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=713;}
{int t1=sx(r5);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;n5=(t1)&0xffffff;}
{int t1=sx(r3);{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r2=(t1)&0xffffff;}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=(r-0xd)&0xffffff;}X[tox(t2)]=t1;}
{int t1=sx(a>>32);r5=(t1)&0xffffff;}
{r3=(r3+n3)&0xffffff;}
{r2=agu(r2,sx(1),m2);}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=sx(b>>32);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x1=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;b=(i64)(t4)<<32;}
{int t1=x1;u32 t2=r4;int t3=lim(a);u32 t4=r2;r4=(r4+1)&0xffffff;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r2;r4=(r4+1)&0xffffff;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{int t1=X[atx(r5)];u32 t2=r2;int t3=Y[aty(t2)];r2=agu(r2,-sx(1),m2);x0=t1;b=(i64)(t3)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(1),m2);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{int t1=sx(n5);a=((i64)x1<<32);r5=(t1)&0xffffff;}
{int t1=sx(r4);r0=(t1)&0xffffff;}
{int t1=lim(b);{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;Y[toy(r2)]=t1;}
if(fz!=0){SPILL;S.call(r1,1);return;}
goto L2d4;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.n0=n0;S.n2=n2;S.n3=n3;S.n4=n4;S.n5=n5;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;n0=S.n0;n2=S.n2;n3=S.n3;n4=S.n4;n5=S.n5;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2ff_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 n0=S.n0;u32 n2=S.n2;u32 n3=S.n3;u32 n4=S.n4;u32 n5=S.n5;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int spins=0;int*const X=S.X;int*const Y=S.Y;
goto L2ff;
L2d4:;if(++spins>64){SPILL;S.trap(0x2d4);S.call(r1,2);return;}{r4=modu(r4,-sx(1),0x17);b=0;fz=fe=0;fv=0;}
{r4=modu(r4,-sx(1),0x17);}
{u32 t1=r4;int t2=Y[aty(t1)];r4=modu(r4,-sx(n4),0x17);x0=t2;}
{r3=wrap(r3,-(int)n3,0xf);set1(a,(int)(a>>32)^(x0));fz=sx(a>>32);fv=0;}
{int t1=x0;X[0xf]=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=modu(r4,sx(1),0x17);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];r4=modu(r4,-sx(1),0x17);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r1=(t2)&0xffffff;}
{int t1=X[0xc];{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=t1;}
{int t1=y0;int t2=lim(b);u32 t3=r4;r4=modu(r4,sx(n4),0x17);{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t1)<<32;Y[toy(t3)]=t2;}
{r0=modu(r0,-sx(n0),0x17);}
{u32 t1=r0;int t2=Y[aty(t1)];r0=modu(r0,-sx(1),0x17);y0=t2;}
{int t1=sx(r5);n5=(t1)&0xffffff;}
{int t1=sx(a>>32);{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r5=(t1)&0xffffff;}
{int t1=X[0xe];a=(i64)(t1)<<32;}
{int t1=sx(r3);if(a>=b){b=a;fc=0;}else fc=1;r2=(t1)&0xffffff;}
{r3=wrap(r3,(int)n3,0xf);}
{int t1=lim(b);y0=t1;}
{int t1=lim(b);u32 t2=r0;r0=modu(r0,-sx(1),0x17);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r2;int t2=X[atx(t1)];r2=wrap(r2,1,0x7);x0=t2;}
{int t1=sx(b>>32);x1=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,1,0x7);x0=t2;a=(i64)(t4)<<32;}
{int t1=x1;u32 t2=r4;r4=modu(r4,sx(1),0x17);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{int t1=X[atx(r5)];u32 t2=r2;int t3=Y[aty(t2)];r2=wrap(r2,-1,0x7);x0=t1;b=(i64)(t3)<<32;}
{int t1=lim(a);u32 t2=r2;r2=wrap(r2,1,0x7);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{a=((i64)x1<<32);x0=773;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=modu(r,-sx(0xe),0x17);}X[tox(t2)]=t1;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);r4=modu(r4,sx(1),0x17);{u64 q=((i64)y0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t2;Y[toy(r2)]=t3;}
{int t1=X[atx(r0)];x0=t1;}
{int t1=X[0xb];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t1;}
{int t1=sx(n5);r5=(t1)&0xffffff;}
L2ff:;{int t1=sx(a>>32);u32 t2=r0;r0=modu(r0,sx(n0),0x17);set1(a,(int)(a>>32)&(x1));fz=sx(a>>32);fv=0;Y[toy(t2)]=t1;}
{int t1=sx(a>>32);u32 t2=r0;r0=modu(r0,sx(1),0x17);X[tox(t2)]=t1;}
{int t1=sx(a>>32);a=(i64)(t1)<<32;}
{r0=modu(r0,sx(1),0x17);{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0){SPILL;S.call(r1,2);return;}
goto L310;
L310:;{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r0=modu(r0,-sx(1),0x17);r4=modu(r4,-sx(1),0x17);x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r0=modu(r0,-sx(1),0x17);r4=modu(r4,-sx(1),0x17);x0=t2;y0=t4;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=modu(r0,-sx(n0),0x17);b=(i64)(t2)<<32;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=modu(r0,sx(n0),0x17);y0=t2;}
{int t1=X[0xb];set1(a,(int)(a>>32)^(y0));fz=sx(a>>32);fv=0;x0=t1;}
{r3=wrap(r3,-(int)n3,0xf);set1(b,(int)(b>>32)&(x0));fz=sx(b>>32);fv=0;}
{int t1=X[0xc];{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;y0=t1;}
{{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=713;}
{int t1=sx(r5);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;n5=(t1)&0xffffff;}
{int t1=sx(r3);{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r2=(t1)&0xffffff;}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=modu(r,-sx(0xd),0x17);}X[tox(t2)]=t1;}
{int t1=sx(a>>32);r5=(t1)&0xffffff;}
{r3=wrap(r3,(int)n3,0xf);}
{r2=wrap(r2,1,0x7);}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,1,0x7);x0=t2;a=(i64)(t4)<<32;}
{int t1=sx(b>>32);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x1=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);x0=t2;b=(i64)(t4)<<32;}
{int t1=x1;u32 t2=r4;int t3=lim(a);u32 t4=r2;r4=modu(r4,sx(1),0x17);r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);x0=t2;a=(i64)(t4)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r2;r4=modu(r4,sx(1),0x17);r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{int t1=X[atx(r5)];u32 t2=r2;int t3=Y[aty(t2)];r2=wrap(r2,-1,0x7);x0=t1;b=(i64)(t3)<<32;}
{int t1=lim(a);u32 t2=r2;r2=wrap(r2,1,0x7);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{int t1=sx(n5);a=((i64)x1<<32);r5=(t1)&0xffffff;}
{int t1=sx(r4);r0=(t1)&0xffffff;}
{int t1=lim(b);{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;Y[toy(r2)]=t1;}
if(fz!=0){SPILL;S.call(r1,2);return;}
goto L2d4;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.n0=n0;S.n2=n2;S.n3=n3;S.n4=n4;S.n5=n5;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;n0=S.n0;n2=S.n2;n3=S.n3;n4=S.n4;n5=S.n5;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2ff_3(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 n0=S.n0;u32 n2=S.n2;u32 n3=S.n3;u32 n4=S.n4;u32 n5=S.n5;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int spins=0;int*const X=S.X;int*const Y=S.Y;
goto L2ff;
L2d4:;if(++spins>64){SPILL;S.trap(0x2d4);S.call(r1,3);return;}{r4=(r4-1)&0xffffff;b=0;fz=fe=0;fv=0;}
{r4=(r4-1)&0xffffff;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4-n4)&0xffffff;x0=t2;}
{r3=wrap(r3,-(int)n3,0xf);set1(a,(int)(a>>32)^(x0));fz=sx(a>>32);fv=0;}
{int t1=x0;X[0xf]=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+1)&0xffffff;{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4-1)&0xffffff;{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r1=(t2)&0xffffff;}
{int t1=X[0xc];{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=t1;}
{int t1=y0;int t2=lim(b);u32 t3=r4;r4=(r4+n4)&0xffffff;{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t1)<<32;Y[toy(t3)]=t2;}
{r0=(r0-n0)&0xffffff;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0-1)&0xffffff;y0=t2;}
{int t1=sx(r5);n5=(t1)&0xffffff;}
{int t1=sx(a>>32);{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r5=(t1)&0xffffff;}
{int t1=X[0xe];a=(i64)(t1)<<32;}
{int t1=sx(r3);if(a>=b){b=a;fc=0;}else fc=1;r2=(t1)&0xffffff;}
{r3=wrap(r3,(int)n3,0xf);}
{int t1=lim(b);y0=t1;}
{int t1=lim(b);u32 t2=r0;r0=(r0-1)&0xffffff;{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2+1)&0xffffff;x0=t2;}
{int t1=sx(b>>32);x1=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2+1)&0xffffff;x0=t2;a=(i64)(t4)<<32;}
{int t1=x1;u32 t2=r4;r4=(r4+1)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{int t1=X[atx(r5)];u32 t2=r2;int t3=Y[aty(t2)];r2=(r2-1)&0xffffff;x0=t1;b=(i64)(t3)<<32;}
{int t1=lim(a);u32 t2=r2;r2=(r2+1)&0xffffff;{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{a=((i64)x1<<32);x0=773;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r-0xe)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);r4=(r4+1)&0xffffff;{u64 q=((i64)y0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t2;Y[toy(r2)]=t3;}
{int t1=X[atx(r0)];x0=t1;}
{int t1=X[0xb];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t1;}
{int t1=sx(n5);r5=(t1)&0xffffff;}
L2ff:;{int t1=sx(a>>32);u32 t2=r0;r0=(r0+n0)&0xffffff;set1(a,(int)(a>>32)&(x1));fz=sx(a>>32);fv=0;Y[toy(t2)]=t1;}
{int t1=sx(a>>32);u32 t2=r0;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=sx(a>>32);a=(i64)(t1)<<32;}
{r0=(r0+1)&0xffffff;{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0){SPILL;S.call(r1,3);return;}
goto L310;
L310:;{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r0=(r0-1)&0xffffff;r4=(r4-1)&0xffffff;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r0=(r0-1)&0xffffff;r4=(r4-1)&0xffffff;x0=t2;y0=t4;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0-n0)&0xffffff;b=(i64)(t2)<<32;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+n0)&0xffffff;y0=t2;}
{int t1=X[0xb];set1(a,(int)(a>>32)^(y0));fz=sx(a>>32);fv=0;x0=t1;}
{r3=wrap(r3,-(int)n3,0xf);set1(b,(int)(b>>32)&(x0));fz=sx(b>>32);fv=0;}
{int t1=X[0xc];{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;y0=t1;}
{{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=713;}
{int t1=sx(r5);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;n5=(t1)&0xffffff;}
{int t1=sx(r3);{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r2=(t1)&0xffffff;}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=(r-0xd)&0xffffff;}X[tox(t2)]=t1;}
{int t1=sx(a>>32);r5=(t1)&0xffffff;}
{r3=wrap(r3,(int)n3,0xf);}
{r2=(r2+1)&0xffffff;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2+1)&0xffffff;x0=t2;a=(i64)(t4)<<32;}
{int t1=sx(b>>32);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x1=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;x0=t2;b=(i64)(t4)<<32;}
{int t1=x1;u32 t2=r4;int t3=lim(a);u32 t4=r2;r4=(r4+1)&0xffffff;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;x0=t2;a=(i64)(t4)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r2;r4=(r4+1)&0xffffff;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{int t1=X[atx(r5)];u32 t2=r2;int t3=Y[aty(t2)];r2=(r2-1)&0xffffff;x0=t1;b=(i64)(t3)<<32;}
{int t1=lim(a);u32 t2=r2;r2=(r2+1)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{int t1=sx(n5);a=((i64)x1<<32);r5=(t1)&0xffffff;}
{int t1=sx(r4);r0=(t1)&0xffffff;}
{int t1=lim(b);{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;Y[toy(r2)]=t1;}
if(fz!=0){SPILL;S.call(r1,3);return;}
goto L2d4;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.n0=n0;S.n2=n2;S.n3=n3;S.n4=n4;S.n5=n5;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;n0=S.n0;n2=S.n2;n3=S.n3;n4=S.n4;n5=S.n5;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2ff_4(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 n0=S.n0;u32 n2=S.n2;u32 n3=S.n3;u32 n4=S.n4;u32 n5=S.n5;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int spins=0;int*const X=S.X;int*const Y=S.Y;
goto L2ff;
L2d4:;if(++spins>64){SPILL;S.trap(0x2d4);S.call(r1,4);return;}{r4=wrap(r4,-1,0x1f);b=0;fz=fe=0;fv=0;}
{r4=wrap(r4,-1,0x1f);}
{u32 t1=r4;int t2=Y[aty(t1)];r4=wrap(r4,-(int)n4,0x1f);x0=t2;}
{r3=modu(r3,-sx(n3),0x17);set1(a,(int)(a>>32)^(x0));fz=sx(a>>32);fv=0;}
{int t1=x0;X[0xf]=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=wrap(r4,1,0x1f);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];r4=wrap(r4,-1,0x1f);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r1=(t2)&0xffffff;}
{int t1=X[0xc];{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=t1;}
{int t1=y0;int t2=lim(b);u32 t3=r4;r4=wrap(r4,(int)n4,0x1f);{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t1)<<32;Y[toy(t3)]=t2;}
{r0=wrap(r0,-(int)n0,0x1f);}
{u32 t1=r0;int t2=Y[aty(t1)];r0=wrap(r0,-1,0x1f);y0=t2;}
{int t1=sx(r5);n5=(t1)&0xffffff;}
{int t1=sx(a>>32);{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r5=(t1)&0xffffff;}
{int t1=X[0xe];a=(i64)(t1)<<32;}
{int t1=sx(r3);if(a>=b){b=a;fc=0;}else fc=1;r2=(t1)&0xffffff;}
{r3=modu(r3,sx(n3),0x17);}
{int t1=lim(b);y0=t1;}
{int t1=lim(b);u32 t2=r0;r0=wrap(r0,-1,0x1f);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r2;int t2=X[atx(t1)];r2=wrap(r2,1,0x7);x0=t2;}
{int t1=sx(b>>32);x1=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,1,0x7);x0=t2;a=(i64)(t4)<<32;}
{int t1=x1;u32 t2=r4;r4=wrap(r4,1,0x1f);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{int t1=X[atx(r5)];u32 t2=r2;int t3=Y[aty(t2)];r2=wrap(r2,-1,0x7);x0=t1;b=(i64)(t3)<<32;}
{int t1=lim(a);u32 t2=r2;r2=wrap(r2,1,0x7);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{a=((i64)x1<<32);x0=773;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=wrap(r,-0xe,0x1f);}X[tox(t2)]=t1;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);r4=wrap(r4,1,0x1f);{u64 q=((i64)y0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t2;Y[toy(r2)]=t3;}
{int t1=X[atx(r0)];x0=t1;}
{int t1=X[0xb];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t1;}
{int t1=sx(n5);r5=(t1)&0xffffff;}
L2ff:;{int t1=sx(a>>32);u32 t2=r0;r0=wrap(r0,(int)n0,0x1f);set1(a,(int)(a>>32)&(x1));fz=sx(a>>32);fv=0;Y[toy(t2)]=t1;}
{int t1=sx(a>>32);u32 t2=r0;r0=wrap(r0,1,0x1f);X[tox(t2)]=t1;}
{int t1=sx(a>>32);a=(i64)(t1)<<32;}
{r0=wrap(r0,1,0x1f);{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0){SPILL;S.call(r1,4);return;}
goto L310;
L310:;{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r0=wrap(r0,-1,0x1f);r4=wrap(r4,-1,0x1f);x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r0=wrap(r0,-1,0x1f);r4=wrap(r4,-1,0x1f);x0=t2;y0=t4;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=wrap(r0,-(int)n0,0x1f);b=(i64)(t2)<<32;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=wrap(r0,(int)n0,0x1f);y0=t2;}
{int t1=X[0xb];set1(a,(int)(a>>32)^(y0));fz=sx(a>>32);fv=0;x0=t1;}
{r3=modu(r3,-sx(n3),0x17);set1(b,(int)(b>>32)&(x0));fz=sx(b>>32);fv=0;}
{int t1=X[0xc];{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;y0=t1;}
{{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=713;}
{int t1=sx(r5);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;n5=(t1)&0xffffff;}
{int t1=sx(r3);{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r2=(t1)&0xffffff;}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=wrap(r,-0xd,0x1f);}X[tox(t2)]=t1;}
{int t1=sx(a>>32);r5=(t1)&0xffffff;}
{r3=modu(r3,sx(n3),0x17);}
{r2=wrap(r2,1,0x7);}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,1,0x7);x0=t2;a=(i64)(t4)<<32;}
{int t1=sx(b>>32);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x1=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);x0=t2;b=(i64)(t4)<<32;}
{int t1=x1;u32 t2=r4;int t3=lim(a);u32 t4=r2;r4=wrap(r4,1,0x1f);r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);x0=t2;a=(i64)(t4)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r2;r4=wrap(r4,1,0x1f);r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{int t1=X[atx(r5)];u32 t2=r2;int t3=Y[aty(t2)];r2=wrap(r2,-1,0x7);x0=t1;b=(i64)(t3)<<32;}
{int t1=lim(a);u32 t2=r2;r2=wrap(r2,1,0x7);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{int t1=sx(n5);a=((i64)x1<<32);r5=(t1)&0xffffff;}
{int t1=sx(r4);r0=(t1)&0xffffff;}
{int t1=lim(b);{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;Y[toy(r2)]=t1;}
if(fz!=0){SPILL;S.call(r1,4);return;}
goto L2d4;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.n0=n0;S.n2=n2;S.n3=n3;S.n4=n4;S.n5=n5;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;n0=S.n0;n2=S.n2;n3=S.n3;n4=S.n4;n5=S.n5;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2ff_5(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 n0=S.n0;u32 n2=S.n2;u32 n3=S.n3;u32 n4=S.n4;u32 n5=S.n5;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int spins=0;int*const X=S.X;int*const Y=S.Y;
goto L2ff;
L2d4:;if(++spins>64){SPILL;S.trap(0x2d4);S.call(r1,5);return;}{r4=(r4-1)&0xffffff;b=0;fz=fe=0;fv=0;}
{r4=(r4-1)&0xffffff;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4-n4)&0xffffff;x0=t2;}
{r3=modu(r3,-sx(n3),0x17);set1(a,(int)(a>>32)^(x0));fz=sx(a>>32);fv=0;}
{int t1=x0;X[0xf]=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+1)&0xffffff;{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4-1)&0xffffff;{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r1=(t2)&0xffffff;}
{int t1=X[0xc];{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=t1;}
{int t1=y0;int t2=lim(b);u32 t3=r4;r4=(r4+n4)&0xffffff;{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t1)<<32;Y[toy(t3)]=t2;}
{r0=(r0-n0)&0xffffff;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0-1)&0xffffff;y0=t2;}
{int t1=sx(r5);n5=(t1)&0xffffff;}
{int t1=sx(a>>32);{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r5=(t1)&0xffffff;}
{int t1=X[0xe];a=(i64)(t1)<<32;}
{int t1=sx(r3);if(a>=b){b=a;fc=0;}else fc=1;r2=(t1)&0xffffff;}
{r3=modu(r3,sx(n3),0x17);}
{int t1=lim(b);y0=t1;}
{int t1=lim(b);u32 t2=r0;r0=(r0-1)&0xffffff;{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2+1)&0xffffff;x0=t2;}
{int t1=sx(b>>32);x1=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2+1)&0xffffff;x0=t2;a=(i64)(t4)<<32;}
{int t1=x1;u32 t2=r4;r4=(r4+1)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{int t1=X[atx(r5)];u32 t2=r2;int t3=Y[aty(t2)];r2=(r2-1)&0xffffff;x0=t1;b=(i64)(t3)<<32;}
{int t1=lim(a);u32 t2=r2;r2=(r2+1)&0xffffff;{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{a=((i64)x1<<32);x0=773;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r-0xe)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);r4=(r4+1)&0xffffff;{u64 q=((i64)y0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t2;Y[toy(r2)]=t3;}
{int t1=X[atx(r0)];x0=t1;}
{int t1=X[0xb];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t1;}
{int t1=sx(n5);r5=(t1)&0xffffff;}
L2ff:;{int t1=sx(a>>32);u32 t2=r0;r0=(r0+n0)&0xffffff;set1(a,(int)(a>>32)&(x1));fz=sx(a>>32);fv=0;Y[toy(t2)]=t1;}
{int t1=sx(a>>32);u32 t2=r0;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=sx(a>>32);a=(i64)(t1)<<32;}
{r0=(r0+1)&0xffffff;{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0){SPILL;S.call(r1,5);return;}
goto L310;
L310:;{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r0=(r0-1)&0xffffff;r4=(r4-1)&0xffffff;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r0=(r0-1)&0xffffff;r4=(r4-1)&0xffffff;x0=t2;y0=t4;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0-n0)&0xffffff;b=(i64)(t2)<<32;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+n0)&0xffffff;y0=t2;}
{int t1=X[0xb];set1(a,(int)(a>>32)^(y0));fz=sx(a>>32);fv=0;x0=t1;}
{r3=modu(r3,-sx(n3),0x17);set1(b,(int)(b>>32)&(x0));fz=sx(b>>32);fv=0;}
{int t1=X[0xc];{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;y0=t1;}
{{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=713;}
{int t1=sx(r5);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;n5=(t1)&0xffffff;}
{int t1=sx(r3);{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r2=(t1)&0xffffff;}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=(r-0xd)&0xffffff;}X[tox(t2)]=t1;}
{int t1=sx(a>>32);r5=(t1)&0xffffff;}
{r3=modu(r3,sx(n3),0x17);}
{r2=(r2+1)&0xffffff;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2+1)&0xffffff;x0=t2;a=(i64)(t4)<<32;}
{int t1=sx(b>>32);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x1=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;x0=t2;b=(i64)(t4)<<32;}
{int t1=x1;u32 t2=r4;int t3=lim(a);u32 t4=r2;r4=(r4+1)&0xffffff;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;x0=t2;a=(i64)(t4)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r2;r4=(r4+1)&0xffffff;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{int t1=X[atx(r5)];u32 t2=r2;int t3=Y[aty(t2)];r2=(r2-1)&0xffffff;x0=t1;b=(i64)(t3)<<32;}
{int t1=lim(a);u32 t2=r2;r2=(r2+1)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{int t1=sx(n5);a=((i64)x1<<32);r5=(t1)&0xffffff;}
{int t1=sx(r4);r0=(t1)&0xffffff;}
{int t1=lim(b);{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;Y[toy(r2)]=t1;}
if(fz!=0){SPILL;S.call(r1,5);return;}
goto L2d4;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.n0=n0;S.n2=n2;S.n3=n3;S.n4=n4;S.n5=n5;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;n0=S.n0;n2=S.n2;n3=S.n3;n4=S.n4;n5=S.n5;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2ff_6(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 n0=S.n0;u32 n2=S.n2;u32 n3=S.n3;u32 n4=S.n4;u32 n5=S.n5;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int spins=0;int*const X=S.X;int*const Y=S.Y;
goto L2ff;
L2d4:;if(++spins>64){SPILL;S.trap(0x2d4);S.call(r1,6);return;}{r4=wrap(r4,-1,0xf);b=0;fz=fe=0;fv=0;}
{r4=wrap(r4,-1,0xf);}
{u32 t1=r4;int t2=Y[aty(t1)];r4=wrap(r4,-(int)n4,0xf);x0=t2;}
{r3=wrap(r3,-(int)n3,0x7);set1(a,(int)(a>>32)^(x0));fz=sx(a>>32);fv=0;}
{int t1=x0;X[0xf]=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=wrap(r4,1,0xf);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];r4=wrap(r4,-1,0xf);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r1=(t2)&0xffffff;}
{int t1=X[0xc];{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=t1;}
{int t1=y0;int t2=lim(b);u32 t3=r4;r4=wrap(r4,(int)n4,0xf);{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t1)<<32;Y[toy(t3)]=t2;}
{r0=wrap(r0,-(int)n0,0xf);}
{u32 t1=r0;int t2=Y[aty(t1)];r0=wrap(r0,-1,0xf);y0=t2;}
{int t1=sx(r5);n5=(t1)&0xffffff;}
{int t1=sx(a>>32);{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r5=(t1)&0xffffff;}
{int t1=X[0xe];a=(i64)(t1)<<32;}
{int t1=sx(r3);if(a>=b){b=a;fc=0;}else fc=1;r2=(t1)&0xffffff;}
{r3=wrap(r3,(int)n3,0x7);}
{int t1=lim(b);y0=t1;}
{int t1=lim(b);u32 t2=r0;r0=wrap(r0,-1,0xf);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r2;int t2=X[atx(t1)];r2=wrap(r2,1,0x7);x0=t2;}
{int t1=sx(b>>32);x1=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,1,0x7);x0=t2;a=(i64)(t4)<<32;}
{int t1=x1;u32 t2=r4;r4=wrap(r4,1,0xf);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{int t1=X[atx(r5)];u32 t2=r2;int t3=Y[aty(t2)];r2=wrap(r2,-1,0x7);x0=t1;b=(i64)(t3)<<32;}
{int t1=lim(a);u32 t2=r2;r2=wrap(r2,1,0x7);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{a=((i64)x1<<32);x0=773;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=wrap(r,-0xe,0xf);}X[tox(t2)]=t1;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);r4=wrap(r4,1,0xf);{u64 q=((i64)y0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t2;Y[toy(r2)]=t3;}
{int t1=X[atx(r0)];x0=t1;}
{int t1=X[0xb];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t1;}
{int t1=sx(n5);r5=(t1)&0xffffff;}
L2ff:;{int t1=sx(a>>32);u32 t2=r0;r0=wrap(r0,(int)n0,0xf);set1(a,(int)(a>>32)&(x1));fz=sx(a>>32);fv=0;Y[toy(t2)]=t1;}
{int t1=sx(a>>32);u32 t2=r0;r0=wrap(r0,1,0xf);X[tox(t2)]=t1;}
{int t1=sx(a>>32);a=(i64)(t1)<<32;}
{r0=wrap(r0,1,0xf);{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0){SPILL;S.call(r1,6);return;}
goto L310;
L310:;{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r0=wrap(r0,-1,0xf);r4=wrap(r4,-1,0xf);x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r0=wrap(r0,-1,0xf);r4=wrap(r4,-1,0xf);x0=t2;y0=t4;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=wrap(r0,-(int)n0,0xf);b=(i64)(t2)<<32;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=wrap(r0,(int)n0,0xf);y0=t2;}
{int t1=X[0xb];set1(a,(int)(a>>32)^(y0));fz=sx(a>>32);fv=0;x0=t1;}
{r3=wrap(r3,-(int)n3,0x7);set1(b,(int)(b>>32)&(x0));fz=sx(b>>32);fv=0;}
{int t1=X[0xc];{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;y0=t1;}
{{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=713;}
{int t1=sx(r5);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;n5=(t1)&0xffffff;}
{int t1=sx(r3);{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r2=(t1)&0xffffff;}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=wrap(r,-0xd,0xf);}X[tox(t2)]=t1;}
{int t1=sx(a>>32);r5=(t1)&0xffffff;}
{r3=wrap(r3,(int)n3,0x7);}
{r2=wrap(r2,1,0x7);}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,1,0x7);x0=t2;a=(i64)(t4)<<32;}
{int t1=sx(b>>32);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x1=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);x0=t2;b=(i64)(t4)<<32;}
{int t1=x1;u32 t2=r4;int t3=lim(a);u32 t4=r2;r4=wrap(r4,1,0xf);r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);x0=t2;a=(i64)(t4)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r2;r4=wrap(r4,1,0xf);r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{int t1=X[atx(r5)];u32 t2=r2;int t3=Y[aty(t2)];r2=wrap(r2,-1,0x7);x0=t1;b=(i64)(t3)<<32;}
{int t1=lim(a);u32 t2=r2;r2=wrap(r2,1,0x7);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{int t1=sx(n5);a=((i64)x1<<32);r5=(t1)&0xffffff;}
{int t1=sx(r4);r0=(t1)&0xffffff;}
{int t1=lim(b);{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;Y[toy(r2)]=t1;}
if(fz!=0){SPILL;S.call(r1,6);return;}
goto L2d4;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.n0=n0;S.n2=n2;S.n3=n3;S.n4=n4;S.n5=n5;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;n0=S.n0;n2=S.n2;n3=S.n3;n4=S.n4;n5=S.n5;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2ff_9(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 n0=S.n0;u32 n2=S.n2;u32 n3=S.n3;u32 n4=S.n4;u32 n5=S.n5;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int spins=0;int*const X=S.X;int*const Y=S.Y;
goto L2ff;
L2d4:;if(++spins>64){SPILL;S.trap(0x2d4);S.call(r1,9);return;}{r4=(r4-1)&0xffffff;b=0;fz=fe=0;fv=0;}
{r4=(r4-1)&0xffffff;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4-n4)&0xffffff;x0=t2;}
{r3=modu(r3,-sx(n3),0x17);set1(a,(int)(a>>32)^(x0));fz=sx(a>>32);fv=0;}
{int t1=x0;X[0xf]=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+1)&0xffffff;{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4-1)&0xffffff;{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r1=(t2)&0xffffff;}
{int t1=X[0xc];{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=t1;}
{int t1=y0;int t2=lim(b);u32 t3=r4;r4=(r4+n4)&0xffffff;{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t1)<<32;Y[toy(t3)]=t2;}
{r0=(r0-n0)&0xffffff;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0-1)&0xffffff;y0=t2;}
{int t1=sx(r5);n5=(t1)&0xffffff;}
{int t1=sx(a>>32);{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r5=(t1)&0xffffff;}
{int t1=X[0xe];a=(i64)(t1)<<32;}
{int t1=sx(r3);if(a>=b){b=a;fc=0;}else fc=1;r2=(t1)&0xffffff;}
{r3=modu(r3,sx(n3),0x17);}
{int t1=lim(b);y0=t1;}
{int t1=lim(b);u32 t2=r0;r0=(r0-1)&0xffffff;{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r2;int t2=X[atx(t1)];r2=agu(r2,sx(1),m2);x0=t2;}
{int t1=sx(b>>32);x1=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=x1;u32 t2=r4;r4=(r4+1)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{int t1=X[atx(r5)];u32 t2=r2;int t3=Y[aty(t2)];r2=agu(r2,-sx(1),m2);x0=t1;b=(i64)(t3)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(1),m2);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{a=((i64)x1<<32);x0=773;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r-0xe)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);r4=(r4+1)&0xffffff;{u64 q=((i64)y0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t2;Y[toy(r2)]=t3;}
{int t1=X[atx(r0)];x0=t1;}
{int t1=X[0xb];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t1;}
{int t1=sx(n5);r5=(t1)&0xffffff;}
L2ff:;{int t1=sx(a>>32);u32 t2=r0;r0=(r0+n0)&0xffffff;set1(a,(int)(a>>32)&(x1));fz=sx(a>>32);fv=0;Y[toy(t2)]=t1;}
{int t1=sx(a>>32);u32 t2=r0;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=sx(a>>32);a=(i64)(t1)<<32;}
{r0=(r0+1)&0xffffff;{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0){SPILL;S.call(r1,9);return;}
goto L310;
L310:;{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r0=(r0-1)&0xffffff;r4=(r4-1)&0xffffff;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r0=(r0-1)&0xffffff;r4=(r4-1)&0xffffff;x0=t2;y0=t4;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0-n0)&0xffffff;b=(i64)(t2)<<32;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+n0)&0xffffff;y0=t2;}
{int t1=X[0xb];set1(a,(int)(a>>32)^(y0));fz=sx(a>>32);fv=0;x0=t1;}
{r3=modu(r3,-sx(n3),0x17);set1(b,(int)(b>>32)&(x0));fz=sx(b>>32);fv=0;}
{int t1=X[0xc];{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;y0=t1;}
{{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=713;}
{int t1=sx(r5);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;n5=(t1)&0xffffff;}
{int t1=sx(r3);{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r2=(t1)&0xffffff;}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=(r-0xd)&0xffffff;}X[tox(t2)]=t1;}
{int t1=sx(a>>32);r5=(t1)&0xffffff;}
{r3=modu(r3,sx(n3),0x17);}
{r2=agu(r2,sx(1),m2);}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=sx(b>>32);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x1=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;b=(i64)(t4)<<32;}
{int t1=x1;u32 t2=r4;int t3=lim(a);u32 t4=r2;r4=(r4+1)&0xffffff;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r2;r4=(r4+1)&0xffffff;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{int t1=X[atx(r5)];u32 t2=r2;int t3=Y[aty(t2)];r2=agu(r2,-sx(1),m2);x0=t1;b=(i64)(t3)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(1),m2);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{int t1=sx(n5);a=((i64)x1<<32);r5=(t1)&0xffffff;}
{int t1=sx(r4);r0=(t1)&0xffffff;}
{int t1=lim(b);{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;Y[toy(r2)]=t1;}
if(fz!=0){SPILL;S.call(r1,9);return;}
goto L2d4;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.n0=n0;S.n2=n2;S.n3=n3;S.n4=n4;S.n5=n5;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;n0=S.n0;n2=S.n2;n3=S.n3;n4=S.n4;n5=S.n5;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2ff_10(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 n0=S.n0;u32 n2=S.n2;u32 n3=S.n3;u32 n4=S.n4;u32 n5=S.n5;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int spins=0;int*const X=S.X;int*const Y=S.Y;
goto L2ff;
L2d4:;if(++spins>64){SPILL;S.trap(0x2d4);S.call(r1,10);return;}{r4=(r4-1)&0xffffff;b=0;fz=fe=0;fv=0;}
{r4=(r4-1)&0xffffff;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4-n4)&0xffffff;x0=t2;}
{r3=wrap(r3,-(int)n3,0xf);set1(a,(int)(a>>32)^(x0));fz=sx(a>>32);fv=0;}
{int t1=x0;X[0xf]=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+1)&0xffffff;{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4-1)&0xffffff;{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r1=(t2)&0xffffff;}
{int t1=X[0xc];{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=t1;}
{int t1=y0;int t2=lim(b);u32 t3=r4;r4=(r4+n4)&0xffffff;{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t1)<<32;Y[toy(t3)]=t2;}
{r0=(r0-n0)&0xffffff;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0-1)&0xffffff;y0=t2;}
{int t1=sx(r5);n5=(t1)&0xffffff;}
{int t1=sx(a>>32);{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r5=(t1)&0xffffff;}
{int t1=X[0xe];a=(i64)(t1)<<32;}
{int t1=sx(r3);if(a>=b){b=a;fc=0;}else fc=1;r2=(t1)&0xffffff;}
{r3=wrap(r3,(int)n3,0xf);}
{int t1=lim(b);y0=t1;}
{int t1=lim(b);u32 t2=r0;r0=(r0-1)&0xffffff;{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r2;int t2=X[atx(t1)];r2=agu(r2,sx(1),m2);x0=t2;}
{int t1=sx(b>>32);x1=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=x1;u32 t2=r4;r4=(r4+1)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{int t1=X[atx(r5)];u32 t2=r2;int t3=Y[aty(t2)];r2=agu(r2,-sx(1),m2);x0=t1;b=(i64)(t3)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(1),m2);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{a=((i64)x1<<32);x0=773;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r-0xe)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);r4=(r4+1)&0xffffff;{u64 q=((i64)y0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t2;Y[toy(r2)]=t3;}
{int t1=X[atx(r0)];x0=t1;}
{int t1=X[0xb];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t1;}
{int t1=sx(n5);r5=(t1)&0xffffff;}
L2ff:;{int t1=sx(a>>32);u32 t2=r0;r0=(r0+n0)&0xffffff;set1(a,(int)(a>>32)&(x1));fz=sx(a>>32);fv=0;Y[toy(t2)]=t1;}
{int t1=sx(a>>32);u32 t2=r0;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=sx(a>>32);a=(i64)(t1)<<32;}
{r0=(r0+1)&0xffffff;{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0){SPILL;S.call(r1,10);return;}
goto L310;
L310:;{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r0=(r0-1)&0xffffff;r4=(r4-1)&0xffffff;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r0=(r0-1)&0xffffff;r4=(r4-1)&0xffffff;x0=t2;y0=t4;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0-n0)&0xffffff;b=(i64)(t2)<<32;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+n0)&0xffffff;y0=t2;}
{int t1=X[0xb];set1(a,(int)(a>>32)^(y0));fz=sx(a>>32);fv=0;x0=t1;}
{r3=wrap(r3,-(int)n3,0xf);set1(b,(int)(b>>32)&(x0));fz=sx(b>>32);fv=0;}
{int t1=X[0xc];{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;y0=t1;}
{{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=713;}
{int t1=sx(r5);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;n5=(t1)&0xffffff;}
{int t1=sx(r3);{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r2=(t1)&0xffffff;}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=(r-0xd)&0xffffff;}X[tox(t2)]=t1;}
{int t1=sx(a>>32);r5=(t1)&0xffffff;}
{r3=wrap(r3,(int)n3,0xf);}
{r2=agu(r2,sx(1),m2);}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=sx(b>>32);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x1=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;b=(i64)(t4)<<32;}
{int t1=x1;u32 t2=r4;int t3=lim(a);u32 t4=r2;r4=(r4+1)&0xffffff;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r2;r4=(r4+1)&0xffffff;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{int t1=X[atx(r5)];u32 t2=r2;int t3=Y[aty(t2)];r2=agu(r2,-sx(1),m2);x0=t1;b=(i64)(t3)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(1),m2);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{int t1=sx(n5);a=((i64)x1<<32);r5=(t1)&0xffffff;}
{int t1=sx(r4);r0=(t1)&0xffffff;}
{int t1=lim(b);{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;Y[toy(r2)]=t1;}
if(fz!=0){SPILL;S.call(r1,10);return;}
goto L2d4;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.n0=n0;S.n2=n2;S.n3=n3;S.n4=n4;S.n5=n5;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;n0=S.n0;n2=S.n2;n3=S.n3;n4=S.n4;n5=S.n5;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2ff_11(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 n0=S.n0;u32 n2=S.n2;u32 n3=S.n3;u32 n4=S.n4;u32 n5=S.n5;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int spins=0;int*const X=S.X;int*const Y=S.Y;
goto L2ff;
L2d4:;if(++spins>64){SPILL;S.trap(0x2d4);S.call(r1,11);return;}{r4=modu(r4,-sx(1),0x17);b=0;fz=fe=0;fv=0;}
{r4=modu(r4,-sx(1),0x17);}
{u32 t1=r4;int t2=Y[aty(t1)];r4=modu(r4,-sx(n4),0x17);x0=t2;}
{r3=wrap(r3,-(int)n3,0xf);set1(a,(int)(a>>32)^(x0));fz=sx(a>>32);fv=0;}
{int t1=x0;X[0xf]=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=modu(r4,sx(1),0x17);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];r4=modu(r4,-sx(1),0x17);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r1=(t2)&0xffffff;}
{int t1=X[0xc];{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=t1;}
{int t1=y0;int t2=lim(b);u32 t3=r4;r4=modu(r4,sx(n4),0x17);{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t1)<<32;Y[toy(t3)]=t2;}
{r0=modu(r0,-sx(n0),0x17);}
{u32 t1=r0;int t2=Y[aty(t1)];r0=modu(r0,-sx(1),0x17);y0=t2;}
{int t1=sx(r5);n5=(t1)&0xffffff;}
{int t1=sx(a>>32);{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r5=(t1)&0xffffff;}
{int t1=X[0xe];a=(i64)(t1)<<32;}
{int t1=sx(r3);if(a>=b){b=a;fc=0;}else fc=1;r2=(t1)&0xffffff;}
{r3=wrap(r3,(int)n3,0xf);}
{int t1=lim(b);y0=t1;}
{int t1=lim(b);u32 t2=r0;r0=modu(r0,-sx(1),0x17);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r2;int t2=X[atx(t1)];r2=agu(r2,sx(1),m2);x0=t2;}
{int t1=sx(b>>32);x1=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=x1;u32 t2=r4;r4=modu(r4,sx(1),0x17);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{int t1=X[atx(r5)];u32 t2=r2;int t3=Y[aty(t2)];r2=agu(r2,-sx(1),m2);x0=t1;b=(i64)(t3)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(1),m2);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{a=((i64)x1<<32);x0=773;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=modu(r,-sx(0xe),0x17);}X[tox(t2)]=t1;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);r4=modu(r4,sx(1),0x17);{u64 q=((i64)y0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t2;Y[toy(r2)]=t3;}
{int t1=X[atx(r0)];x0=t1;}
{int t1=X[0xb];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t1;}
{int t1=sx(n5);r5=(t1)&0xffffff;}
L2ff:;{int t1=sx(a>>32);u32 t2=r0;r0=modu(r0,sx(n0),0x17);set1(a,(int)(a>>32)&(x1));fz=sx(a>>32);fv=0;Y[toy(t2)]=t1;}
{int t1=sx(a>>32);u32 t2=r0;r0=modu(r0,sx(1),0x17);X[tox(t2)]=t1;}
{int t1=sx(a>>32);a=(i64)(t1)<<32;}
{r0=modu(r0,sx(1),0x17);{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0){SPILL;S.call(r1,11);return;}
goto L310;
L310:;{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r0=modu(r0,-sx(1),0x17);r4=modu(r4,-sx(1),0x17);x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r0=modu(r0,-sx(1),0x17);r4=modu(r4,-sx(1),0x17);x0=t2;y0=t4;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=modu(r0,-sx(n0),0x17);b=(i64)(t2)<<32;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=modu(r0,sx(n0),0x17);y0=t2;}
{int t1=X[0xb];set1(a,(int)(a>>32)^(y0));fz=sx(a>>32);fv=0;x0=t1;}
{r3=wrap(r3,-(int)n3,0xf);set1(b,(int)(b>>32)&(x0));fz=sx(b>>32);fv=0;}
{int t1=X[0xc];{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;y0=t1;}
{{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=713;}
{int t1=sx(r5);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;n5=(t1)&0xffffff;}
{int t1=sx(r3);{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r2=(t1)&0xffffff;}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=modu(r,-sx(0xd),0x17);}X[tox(t2)]=t1;}
{int t1=sx(a>>32);r5=(t1)&0xffffff;}
{r3=wrap(r3,(int)n3,0xf);}
{r2=agu(r2,sx(1),m2);}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=sx(b>>32);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x1=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;b=(i64)(t4)<<32;}
{int t1=x1;u32 t2=r4;int t3=lim(a);u32 t4=r2;r4=modu(r4,sx(1),0x17);r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r2;r4=modu(r4,sx(1),0x17);r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{int t1=X[atx(r5)];u32 t2=r2;int t3=Y[aty(t2)];r2=agu(r2,-sx(1),m2);x0=t1;b=(i64)(t3)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(1),m2);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{int t1=sx(n5);a=((i64)x1<<32);r5=(t1)&0xffffff;}
{int t1=sx(r4);r0=(t1)&0xffffff;}
{int t1=lim(b);{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;Y[toy(r2)]=t1;}
if(fz!=0){SPILL;S.call(r1,11);return;}
goto L2d4;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.n0=n0;S.n2=n2;S.n3=n3;S.n4=n4;S.n5=n5;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;n0=S.n0;n2=S.n2;n3=S.n3;n4=S.n4;n5=S.n5;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2ff_12(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 n0=S.n0;u32 n2=S.n2;u32 n3=S.n3;u32 n4=S.n4;u32 n5=S.n5;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int spins=0;int*const X=S.X;int*const Y=S.Y;
goto L2ff;
L2d4:;if(++spins>64){SPILL;S.trap(0x2d4);S.call(r1,12);return;}{r4=wrap(r4,-1,0xf);b=0;fz=fe=0;fv=0;}
{r4=wrap(r4,-1,0xf);}
{u32 t1=r4;int t2=Y[aty(t1)];r4=wrap(r4,-(int)n4,0xf);x0=t2;}
{r3=wrap(r3,-(int)n3,0x7);set1(a,(int)(a>>32)^(x0));fz=sx(a>>32);fv=0;}
{int t1=x0;X[0xf]=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=wrap(r4,1,0xf);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];r4=wrap(r4,-1,0xf);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r1=(t2)&0xffffff;}
{int t1=X[0xc];{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=t1;}
{int t1=y0;int t2=lim(b);u32 t3=r4;r4=wrap(r4,(int)n4,0xf);{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t1)<<32;Y[toy(t3)]=t2;}
{r0=wrap(r0,-(int)n0,0xf);}
{u32 t1=r0;int t2=Y[aty(t1)];r0=wrap(r0,-1,0xf);y0=t2;}
{int t1=sx(r5);n5=(t1)&0xffffff;}
{int t1=sx(a>>32);{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r5=(t1)&0xffffff;}
{int t1=X[0xe];a=(i64)(t1)<<32;}
{int t1=sx(r3);if(a>=b){b=a;fc=0;}else fc=1;r2=(t1)&0xffffff;}
{r3=wrap(r3,(int)n3,0x7);}
{int t1=lim(b);y0=t1;}
{int t1=lim(b);u32 t2=r0;r0=wrap(r0,-1,0xf);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r2;int t2=X[atx(t1)];r2=agu(r2,sx(1),m2);x0=t2;}
{int t1=sx(b>>32);x1=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=x1;u32 t2=r4;r4=wrap(r4,1,0xf);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{int t1=X[atx(r5)];u32 t2=r2;int t3=Y[aty(t2)];r2=agu(r2,-sx(1),m2);x0=t1;b=(i64)(t3)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(1),m2);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{a=((i64)x1<<32);x0=773;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=wrap(r,-0xe,0xf);}X[tox(t2)]=t1;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);r4=wrap(r4,1,0xf);{u64 q=((i64)y0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t2;Y[toy(r2)]=t3;}
{int t1=X[atx(r0)];x0=t1;}
{int t1=X[0xb];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t1;}
{int t1=sx(n5);r5=(t1)&0xffffff;}
L2ff:;{int t1=sx(a>>32);u32 t2=r0;r0=wrap(r0,(int)n0,0xf);set1(a,(int)(a>>32)&(x1));fz=sx(a>>32);fv=0;Y[toy(t2)]=t1;}
{int t1=sx(a>>32);u32 t2=r0;r0=wrap(r0,1,0xf);X[tox(t2)]=t1;}
{int t1=sx(a>>32);a=(i64)(t1)<<32;}
{r0=wrap(r0,1,0xf);{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0){SPILL;S.call(r1,12);return;}
goto L310;
L310:;{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r0=wrap(r0,-1,0xf);r4=wrap(r4,-1,0xf);x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r0=wrap(r0,-1,0xf);r4=wrap(r4,-1,0xf);x0=t2;y0=t4;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=wrap(r0,-(int)n0,0xf);b=(i64)(t2)<<32;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=wrap(r0,(int)n0,0xf);y0=t2;}
{int t1=X[0xb];set1(a,(int)(a>>32)^(y0));fz=sx(a>>32);fv=0;x0=t1;}
{r3=wrap(r3,-(int)n3,0x7);set1(b,(int)(b>>32)&(x0));fz=sx(b>>32);fv=0;}
{int t1=X[0xc];{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;y0=t1;}
{{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=713;}
{int t1=sx(r5);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;n5=(t1)&0xffffff;}
{int t1=sx(r3);{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r2=(t1)&0xffffff;}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=wrap(r,-0xd,0xf);}X[tox(t2)]=t1;}
{int t1=sx(a>>32);r5=(t1)&0xffffff;}
{r3=wrap(r3,(int)n3,0x7);}
{r2=agu(r2,sx(1),m2);}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=sx(b>>32);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x1=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;b=(i64)(t4)<<32;}
{int t1=x1;u32 t2=r4;int t3=lim(a);u32 t4=r2;r4=wrap(r4,1,0xf);r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r2;r4=wrap(r4,1,0xf);r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{int t1=X[atx(r5)];u32 t2=r2;int t3=Y[aty(t2)];r2=agu(r2,-sx(1),m2);x0=t1;b=(i64)(t3)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(1),m2);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{int t1=sx(n5);a=((i64)x1<<32);r5=(t1)&0xffffff;}
{int t1=sx(r4);r0=(t1)&0xffffff;}
{int t1=lim(b);{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;Y[toy(r2)]=t1;}
if(fz!=0){SPILL;S.call(r1,12);return;}
goto L2d4;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.n0=n0;S.n2=n2;S.n3=n3;S.n4=n4;S.n5=n5;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;n0=S.n0;n2=S.n2;n3=S.n3;n4=S.n4;n5=S.n5;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2ff_13(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 n0=S.n0;u32 n2=S.n2;u32 n3=S.n3;u32 n4=S.n4;u32 n5=S.n5;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int spins=0;int*const X=S.X;int*const Y=S.Y;
goto L2ff;
L2d4:;if(++spins>64){SPILL;S.trap(0x2d4);S.call(r1,13);return;}{r4=wrap(r4,-1,0x1f);b=0;fz=fe=0;fv=0;}
{r4=wrap(r4,-1,0x1f);}
{u32 t1=r4;int t2=Y[aty(t1)];r4=wrap(r4,-(int)n4,0x1f);x0=t2;}
{r3=modu(r3,-sx(n3),0x17);set1(a,(int)(a>>32)^(x0));fz=sx(a>>32);fv=0;}
{int t1=x0;X[0xf]=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=wrap(r4,1,0x1f);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];r4=wrap(r4,-1,0x1f);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r1=(t2)&0xffffff;}
{int t1=X[0xc];{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=t1;}
{int t1=y0;int t2=lim(b);u32 t3=r4;r4=wrap(r4,(int)n4,0x1f);{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t1)<<32;Y[toy(t3)]=t2;}
{r0=wrap(r0,-(int)n0,0x1f);}
{u32 t1=r0;int t2=Y[aty(t1)];r0=wrap(r0,-1,0x1f);y0=t2;}
{int t1=sx(r5);n5=(t1)&0xffffff;}
{int t1=sx(a>>32);{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r5=(t1)&0xffffff;}
{int t1=X[0xe];a=(i64)(t1)<<32;}
{int t1=sx(r3);if(a>=b){b=a;fc=0;}else fc=1;r2=(t1)&0xffffff;}
{r3=modu(r3,sx(n3),0x17);}
{int t1=lim(b);y0=t1;}
{int t1=lim(b);u32 t2=r0;r0=wrap(r0,-1,0x1f);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r2;int t2=X[atx(t1)];r2=agu(r2,sx(1),m2);x0=t2;}
{int t1=sx(b>>32);x1=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=x1;u32 t2=r4;r4=wrap(r4,1,0x1f);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{int t1=X[atx(r5)];u32 t2=r2;int t3=Y[aty(t2)];r2=agu(r2,-sx(1),m2);x0=t1;b=(i64)(t3)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(1),m2);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{a=((i64)x1<<32);x0=773;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=wrap(r,-0xe,0x1f);}X[tox(t2)]=t1;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);r4=wrap(r4,1,0x1f);{u64 q=((i64)y0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t2;Y[toy(r2)]=t3;}
{int t1=X[atx(r0)];x0=t1;}
{int t1=X[0xb];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t1;}
{int t1=sx(n5);r5=(t1)&0xffffff;}
L2ff:;{int t1=sx(a>>32);u32 t2=r0;r0=wrap(r0,(int)n0,0x1f);set1(a,(int)(a>>32)&(x1));fz=sx(a>>32);fv=0;Y[toy(t2)]=t1;}
{int t1=sx(a>>32);u32 t2=r0;r0=wrap(r0,1,0x1f);X[tox(t2)]=t1;}
{int t1=sx(a>>32);a=(i64)(t1)<<32;}
{r0=wrap(r0,1,0x1f);{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0){SPILL;S.call(r1,13);return;}
goto L310;
L310:;{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r0=wrap(r0,-1,0x1f);r4=wrap(r4,-1,0x1f);x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r0=wrap(r0,-1,0x1f);r4=wrap(r4,-1,0x1f);x0=t2;y0=t4;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=wrap(r0,-(int)n0,0x1f);b=(i64)(t2)<<32;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=wrap(r0,(int)n0,0x1f);y0=t2;}
{int t1=X[0xb];set1(a,(int)(a>>32)^(y0));fz=sx(a>>32);fv=0;x0=t1;}
{r3=modu(r3,-sx(n3),0x17);set1(b,(int)(b>>32)&(x0));fz=sx(b>>32);fv=0;}
{int t1=X[0xc];{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;y0=t1;}
{{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=713;}
{int t1=sx(r5);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;n5=(t1)&0xffffff;}
{int t1=sx(r3);{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r2=(t1)&0xffffff;}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=wrap(r,-0xd,0x1f);}X[tox(t2)]=t1;}
{int t1=sx(a>>32);r5=(t1)&0xffffff;}
{r3=modu(r3,sx(n3),0x17);}
{r2=agu(r2,sx(1),m2);}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=sx(b>>32);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x1=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;b=(i64)(t4)<<32;}
{int t1=x1;u32 t2=r4;int t3=lim(a);u32 t4=r2;r4=wrap(r4,1,0x1f);r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r2;r4=wrap(r4,1,0x1f);r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{int t1=X[atx(r5)];u32 t2=r2;int t3=Y[aty(t2)];r2=agu(r2,-sx(1),m2);x0=t1;b=(i64)(t3)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(1),m2);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{int t1=sx(n5);a=((i64)x1<<32);r5=(t1)&0xffffff;}
{int t1=sx(r4);r0=(t1)&0xffffff;}
{int t1=lim(b);{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;Y[toy(r2)]=t1;}
if(fz!=0){SPILL;S.call(r1,13);return;}
goto L2d4;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.n0=n0;S.n2=n2;S.n3=n3;S.n4=n4;S.n5=n5;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;n0=S.n0;n2=S.n2;n3=S.n3;n4=S.n4;n5=S.n5;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_300(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 n0=S.n0;u32 n2=S.n2;u32 n3=S.n3;u32 n4=S.n4;u32 n5=S.n5;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int spins=0;int*const X=S.X;int*const Y=S.Y;
goto L300;
L2d4:;if(++spins>64){SPILL;S.trap(0x2d4);S.call(r1,0);return;}{r4=(r4-1)&0xffffff;b=0;fz=fe=0;fv=0;}
{r4=(r4-1)&0xffffff;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4-n4)&0xffffff;x0=t2;}
{r3=(r3-n3)&0xffffff;set1(a,(int)(a>>32)^(x0));fz=sx(a>>32);fv=0;}
{int t1=x0;X[0xf]=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+1)&0xffffff;{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4-1)&0xffffff;{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r1=(t2)&0xffffff;}
{int t1=X[0xc];{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=t1;}
{int t1=y0;int t2=lim(b);u32 t3=r4;r4=(r4+n4)&0xffffff;{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t1)<<32;Y[toy(t3)]=t2;}
{r0=(r0-n0)&0xffffff;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0-1)&0xffffff;y0=t2;}
{int t1=sx(r5);n5=(t1)&0xffffff;}
{int t1=sx(a>>32);{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r5=(t1)&0xffffff;}
{int t1=X[0xe];a=(i64)(t1)<<32;}
{int t1=sx(r3);if(a>=b){b=a;fc=0;}else fc=1;r2=(t1)&0xffffff;}
{r3=(r3+n3)&0xffffff;}
{int t1=lim(b);y0=t1;}
{int t1=lim(b);u32 t2=r0;r0=(r0-1)&0xffffff;{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2+1)&0xffffff;x0=t2;}
{int t1=sx(b>>32);x1=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2+1)&0xffffff;x0=t2;a=(i64)(t4)<<32;}
{int t1=x1;u32 t2=r4;r4=(r4+1)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{int t1=X[atx(r5)];u32 t2=r2;int t3=Y[aty(t2)];r2=(r2-1)&0xffffff;x0=t1;b=(i64)(t3)<<32;}
{int t1=lim(a);u32 t2=r2;r2=(r2+1)&0xffffff;{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{a=((i64)x1<<32);x0=773;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r-0xe)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);r4=(r4+1)&0xffffff;{u64 q=((i64)y0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t2;Y[toy(r2)]=t3;}
{int t1=X[atx(r0)];x0=t1;}
{int t1=X[0xb];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t1;}
{int t1=sx(n5);r5=(t1)&0xffffff;}
{int t1=sx(a>>32);u32 t2=r0;r0=(r0+n0)&0xffffff;set1(a,(int)(a>>32)&(x1));fz=sx(a>>32);fv=0;Y[toy(t2)]=t1;}
L300:;{int t1=sx(a>>32);u32 t2=r0;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=sx(a>>32);a=(i64)(t1)<<32;}
{r0=(r0+1)&0xffffff;{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0){SPILL;S.call(r1,0);return;}
goto L310;
L310:;{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r0=(r0-1)&0xffffff;r4=(r4-1)&0xffffff;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r0=(r0-1)&0xffffff;r4=(r4-1)&0xffffff;x0=t2;y0=t4;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0-n0)&0xffffff;b=(i64)(t2)<<32;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+n0)&0xffffff;y0=t2;}
{int t1=X[0xb];set1(a,(int)(a>>32)^(y0));fz=sx(a>>32);fv=0;x0=t1;}
{r3=(r3-n3)&0xffffff;set1(b,(int)(b>>32)&(x0));fz=sx(b>>32);fv=0;}
{int t1=X[0xc];{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;y0=t1;}
{{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=713;}
{int t1=sx(r5);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;n5=(t1)&0xffffff;}
{int t1=sx(r3);{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r2=(t1)&0xffffff;}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=(r-0xd)&0xffffff;}X[tox(t2)]=t1;}
{int t1=sx(a>>32);r5=(t1)&0xffffff;}
{r3=(r3+n3)&0xffffff;}
{r2=(r2+1)&0xffffff;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2+1)&0xffffff;x0=t2;a=(i64)(t4)<<32;}
{int t1=sx(b>>32);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x1=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;x0=t2;b=(i64)(t4)<<32;}
{int t1=x1;u32 t2=r4;int t3=lim(a);u32 t4=r2;r4=(r4+1)&0xffffff;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;x0=t2;a=(i64)(t4)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r2;r4=(r4+1)&0xffffff;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{int t1=X[atx(r5)];u32 t2=r2;int t3=Y[aty(t2)];r2=(r2-1)&0xffffff;x0=t1;b=(i64)(t3)<<32;}
{int t1=lim(a);u32 t2=r2;r2=(r2+1)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{int t1=sx(n5);a=((i64)x1<<32);r5=(t1)&0xffffff;}
{int t1=sx(r4);r0=(t1)&0xffffff;}
{int t1=lim(b);{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;Y[toy(r2)]=t1;}
if(fz!=0){SPILL;S.call(r1,0);return;}
goto L2d4;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.n0=n0;S.n2=n2;S.n3=n3;S.n4=n4;S.n5=n5;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;n0=S.n0;n2=S.n2;n3=S.n3;n4=S.n4;n5=S.n5;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_300_1(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 n0=S.n0;u32 n2=S.n2;u32 n3=S.n3;u32 n4=S.n4;u32 n5=S.n5;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int spins=0;int*const X=S.X;int*const Y=S.Y;
goto L300;
L2d4:;if(++spins>64){SPILL;S.trap(0x2d4);S.call(r1,1);return;}{r4=(r4-1)&0xffffff;b=0;fz=fe=0;fv=0;}
{r4=(r4-1)&0xffffff;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4-n4)&0xffffff;x0=t2;}
{r3=(r3-n3)&0xffffff;set1(a,(int)(a>>32)^(x0));fz=sx(a>>32);fv=0;}
{int t1=x0;X[0xf]=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+1)&0xffffff;{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4-1)&0xffffff;{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r1=(t2)&0xffffff;}
{int t1=X[0xc];{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=t1;}
{int t1=y0;int t2=lim(b);u32 t3=r4;r4=(r4+n4)&0xffffff;{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t1)<<32;Y[toy(t3)]=t2;}
{r0=(r0-n0)&0xffffff;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0-1)&0xffffff;y0=t2;}
{int t1=sx(r5);n5=(t1)&0xffffff;}
{int t1=sx(a>>32);{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r5=(t1)&0xffffff;}
{int t1=X[0xe];a=(i64)(t1)<<32;}
{int t1=sx(r3);if(a>=b){b=a;fc=0;}else fc=1;r2=(t1)&0xffffff;}
{r3=(r3+n3)&0xffffff;}
{int t1=lim(b);y0=t1;}
{int t1=lim(b);u32 t2=r0;r0=(r0-1)&0xffffff;{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r2;int t2=X[atx(t1)];r2=agu(r2,sx(1),m2);x0=t2;}
{int t1=sx(b>>32);x1=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=x1;u32 t2=r4;r4=(r4+1)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{int t1=X[atx(r5)];u32 t2=r2;int t3=Y[aty(t2)];r2=agu(r2,-sx(1),m2);x0=t1;b=(i64)(t3)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(1),m2);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{a=((i64)x1<<32);x0=773;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r-0xe)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);r4=(r4+1)&0xffffff;{u64 q=((i64)y0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t2;Y[toy(r2)]=t3;}
{int t1=X[atx(r0)];x0=t1;}
{int t1=X[0xb];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t1;}
{int t1=sx(n5);r5=(t1)&0xffffff;}
{int t1=sx(a>>32);u32 t2=r0;r0=(r0+n0)&0xffffff;set1(a,(int)(a>>32)&(x1));fz=sx(a>>32);fv=0;Y[toy(t2)]=t1;}
L300:;{int t1=sx(a>>32);u32 t2=r0;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=sx(a>>32);a=(i64)(t1)<<32;}
{r0=(r0+1)&0xffffff;{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0){SPILL;S.call(r1,1);return;}
goto L310;
L310:;{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r0=(r0-1)&0xffffff;r4=(r4-1)&0xffffff;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r0=(r0-1)&0xffffff;r4=(r4-1)&0xffffff;x0=t2;y0=t4;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0-n0)&0xffffff;b=(i64)(t2)<<32;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+n0)&0xffffff;y0=t2;}
{int t1=X[0xb];set1(a,(int)(a>>32)^(y0));fz=sx(a>>32);fv=0;x0=t1;}
{r3=(r3-n3)&0xffffff;set1(b,(int)(b>>32)&(x0));fz=sx(b>>32);fv=0;}
{int t1=X[0xc];{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;y0=t1;}
{{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=713;}
{int t1=sx(r5);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;n5=(t1)&0xffffff;}
{int t1=sx(r3);{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r2=(t1)&0xffffff;}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=(r-0xd)&0xffffff;}X[tox(t2)]=t1;}
{int t1=sx(a>>32);r5=(t1)&0xffffff;}
{r3=(r3+n3)&0xffffff;}
{r2=agu(r2,sx(1),m2);}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=sx(b>>32);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x1=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;b=(i64)(t4)<<32;}
{int t1=x1;u32 t2=r4;int t3=lim(a);u32 t4=r2;r4=(r4+1)&0xffffff;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r2;r4=(r4+1)&0xffffff;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{int t1=X[atx(r5)];u32 t2=r2;int t3=Y[aty(t2)];r2=agu(r2,-sx(1),m2);x0=t1;b=(i64)(t3)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(1),m2);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{int t1=sx(n5);a=((i64)x1<<32);r5=(t1)&0xffffff;}
{int t1=sx(r4);r0=(t1)&0xffffff;}
{int t1=lim(b);{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;Y[toy(r2)]=t1;}
if(fz!=0){SPILL;S.call(r1,1);return;}
goto L2d4;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.n0=n0;S.n2=n2;S.n3=n3;S.n4=n4;S.n5=n5;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;n0=S.n0;n2=S.n2;n3=S.n3;n4=S.n4;n5=S.n5;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_300_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 n0=S.n0;u32 n2=S.n2;u32 n3=S.n3;u32 n4=S.n4;u32 n5=S.n5;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int spins=0;int*const X=S.X;int*const Y=S.Y;
goto L300;
L2d4:;if(++spins>64){SPILL;S.trap(0x2d4);S.call(r1,2);return;}{r4=modu(r4,-sx(1),0x17);b=0;fz=fe=0;fv=0;}
{r4=modu(r4,-sx(1),0x17);}
{u32 t1=r4;int t2=Y[aty(t1)];r4=modu(r4,-sx(n4),0x17);x0=t2;}
{r3=wrap(r3,-(int)n3,0xf);set1(a,(int)(a>>32)^(x0));fz=sx(a>>32);fv=0;}
{int t1=x0;X[0xf]=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=modu(r4,sx(1),0x17);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];r4=modu(r4,-sx(1),0x17);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r1=(t2)&0xffffff;}
{int t1=X[0xc];{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=t1;}
{int t1=y0;int t2=lim(b);u32 t3=r4;r4=modu(r4,sx(n4),0x17);{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t1)<<32;Y[toy(t3)]=t2;}
{r0=modu(r0,-sx(n0),0x17);}
{u32 t1=r0;int t2=Y[aty(t1)];r0=modu(r0,-sx(1),0x17);y0=t2;}
{int t1=sx(r5);n5=(t1)&0xffffff;}
{int t1=sx(a>>32);{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r5=(t1)&0xffffff;}
{int t1=X[0xe];a=(i64)(t1)<<32;}
{int t1=sx(r3);if(a>=b){b=a;fc=0;}else fc=1;r2=(t1)&0xffffff;}
{r3=wrap(r3,(int)n3,0xf);}
{int t1=lim(b);y0=t1;}
{int t1=lim(b);u32 t2=r0;r0=modu(r0,-sx(1),0x17);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r2;int t2=X[atx(t1)];r2=wrap(r2,1,0x7);x0=t2;}
{int t1=sx(b>>32);x1=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,1,0x7);x0=t2;a=(i64)(t4)<<32;}
{int t1=x1;u32 t2=r4;r4=modu(r4,sx(1),0x17);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{int t1=X[atx(r5)];u32 t2=r2;int t3=Y[aty(t2)];r2=wrap(r2,-1,0x7);x0=t1;b=(i64)(t3)<<32;}
{int t1=lim(a);u32 t2=r2;r2=wrap(r2,1,0x7);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{a=((i64)x1<<32);x0=773;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=modu(r,-sx(0xe),0x17);}X[tox(t2)]=t1;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);r4=modu(r4,sx(1),0x17);{u64 q=((i64)y0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t2;Y[toy(r2)]=t3;}
{int t1=X[atx(r0)];x0=t1;}
{int t1=X[0xb];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t1;}
{int t1=sx(n5);r5=(t1)&0xffffff;}
{int t1=sx(a>>32);u32 t2=r0;r0=modu(r0,sx(n0),0x17);set1(a,(int)(a>>32)&(x1));fz=sx(a>>32);fv=0;Y[toy(t2)]=t1;}
L300:;{int t1=sx(a>>32);u32 t2=r0;r0=modu(r0,sx(1),0x17);X[tox(t2)]=t1;}
{int t1=sx(a>>32);a=(i64)(t1)<<32;}
{r0=modu(r0,sx(1),0x17);{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0){SPILL;S.call(r1,2);return;}
goto L310;
L310:;{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r0=modu(r0,-sx(1),0x17);r4=modu(r4,-sx(1),0x17);x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r0=modu(r0,-sx(1),0x17);r4=modu(r4,-sx(1),0x17);x0=t2;y0=t4;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=modu(r0,-sx(n0),0x17);b=(i64)(t2)<<32;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=modu(r0,sx(n0),0x17);y0=t2;}
{int t1=X[0xb];set1(a,(int)(a>>32)^(y0));fz=sx(a>>32);fv=0;x0=t1;}
{r3=wrap(r3,-(int)n3,0xf);set1(b,(int)(b>>32)&(x0));fz=sx(b>>32);fv=0;}
{int t1=X[0xc];{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;y0=t1;}
{{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=713;}
{int t1=sx(r5);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;n5=(t1)&0xffffff;}
{int t1=sx(r3);{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r2=(t1)&0xffffff;}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=modu(r,-sx(0xd),0x17);}X[tox(t2)]=t1;}
{int t1=sx(a>>32);r5=(t1)&0xffffff;}
{r3=wrap(r3,(int)n3,0xf);}
{r2=wrap(r2,1,0x7);}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,1,0x7);x0=t2;a=(i64)(t4)<<32;}
{int t1=sx(b>>32);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x1=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);x0=t2;b=(i64)(t4)<<32;}
{int t1=x1;u32 t2=r4;int t3=lim(a);u32 t4=r2;r4=modu(r4,sx(1),0x17);r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);x0=t2;a=(i64)(t4)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r2;r4=modu(r4,sx(1),0x17);r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{int t1=X[atx(r5)];u32 t2=r2;int t3=Y[aty(t2)];r2=wrap(r2,-1,0x7);x0=t1;b=(i64)(t3)<<32;}
{int t1=lim(a);u32 t2=r2;r2=wrap(r2,1,0x7);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{int t1=sx(n5);a=((i64)x1<<32);r5=(t1)&0xffffff;}
{int t1=sx(r4);r0=(t1)&0xffffff;}
{int t1=lim(b);{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;Y[toy(r2)]=t1;}
if(fz!=0){SPILL;S.call(r1,2);return;}
goto L2d4;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.n0=n0;S.n2=n2;S.n3=n3;S.n4=n4;S.n5=n5;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;n0=S.n0;n2=S.n2;n3=S.n3;n4=S.n4;n5=S.n5;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_300_3(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 n0=S.n0;u32 n2=S.n2;u32 n3=S.n3;u32 n4=S.n4;u32 n5=S.n5;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int spins=0;int*const X=S.X;int*const Y=S.Y;
goto L300;
L2d4:;if(++spins>64){SPILL;S.trap(0x2d4);S.call(r1,3);return;}{r4=(r4-1)&0xffffff;b=0;fz=fe=0;fv=0;}
{r4=(r4-1)&0xffffff;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4-n4)&0xffffff;x0=t2;}
{r3=wrap(r3,-(int)n3,0xf);set1(a,(int)(a>>32)^(x0));fz=sx(a>>32);fv=0;}
{int t1=x0;X[0xf]=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+1)&0xffffff;{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4-1)&0xffffff;{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r1=(t2)&0xffffff;}
{int t1=X[0xc];{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=t1;}
{int t1=y0;int t2=lim(b);u32 t3=r4;r4=(r4+n4)&0xffffff;{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t1)<<32;Y[toy(t3)]=t2;}
{r0=(r0-n0)&0xffffff;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0-1)&0xffffff;y0=t2;}
{int t1=sx(r5);n5=(t1)&0xffffff;}
{int t1=sx(a>>32);{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r5=(t1)&0xffffff;}
{int t1=X[0xe];a=(i64)(t1)<<32;}
{int t1=sx(r3);if(a>=b){b=a;fc=0;}else fc=1;r2=(t1)&0xffffff;}
{r3=wrap(r3,(int)n3,0xf);}
{int t1=lim(b);y0=t1;}
{int t1=lim(b);u32 t2=r0;r0=(r0-1)&0xffffff;{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2+1)&0xffffff;x0=t2;}
{int t1=sx(b>>32);x1=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2+1)&0xffffff;x0=t2;a=(i64)(t4)<<32;}
{int t1=x1;u32 t2=r4;r4=(r4+1)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{int t1=X[atx(r5)];u32 t2=r2;int t3=Y[aty(t2)];r2=(r2-1)&0xffffff;x0=t1;b=(i64)(t3)<<32;}
{int t1=lim(a);u32 t2=r2;r2=(r2+1)&0xffffff;{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{a=((i64)x1<<32);x0=773;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r-0xe)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);r4=(r4+1)&0xffffff;{u64 q=((i64)y0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t2;Y[toy(r2)]=t3;}
{int t1=X[atx(r0)];x0=t1;}
{int t1=X[0xb];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t1;}
{int t1=sx(n5);r5=(t1)&0xffffff;}
{int t1=sx(a>>32);u32 t2=r0;r0=(r0+n0)&0xffffff;set1(a,(int)(a>>32)&(x1));fz=sx(a>>32);fv=0;Y[toy(t2)]=t1;}
L300:;{int t1=sx(a>>32);u32 t2=r0;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=sx(a>>32);a=(i64)(t1)<<32;}
{r0=(r0+1)&0xffffff;{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0){SPILL;S.call(r1,3);return;}
goto L310;
L310:;{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r0=(r0-1)&0xffffff;r4=(r4-1)&0xffffff;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r0=(r0-1)&0xffffff;r4=(r4-1)&0xffffff;x0=t2;y0=t4;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0-n0)&0xffffff;b=(i64)(t2)<<32;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+n0)&0xffffff;y0=t2;}
{int t1=X[0xb];set1(a,(int)(a>>32)^(y0));fz=sx(a>>32);fv=0;x0=t1;}
{r3=wrap(r3,-(int)n3,0xf);set1(b,(int)(b>>32)&(x0));fz=sx(b>>32);fv=0;}
{int t1=X[0xc];{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;y0=t1;}
{{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=713;}
{int t1=sx(r5);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;n5=(t1)&0xffffff;}
{int t1=sx(r3);{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r2=(t1)&0xffffff;}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=(r-0xd)&0xffffff;}X[tox(t2)]=t1;}
{int t1=sx(a>>32);r5=(t1)&0xffffff;}
{r3=wrap(r3,(int)n3,0xf);}
{r2=(r2+1)&0xffffff;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2+1)&0xffffff;x0=t2;a=(i64)(t4)<<32;}
{int t1=sx(b>>32);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x1=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;x0=t2;b=(i64)(t4)<<32;}
{int t1=x1;u32 t2=r4;int t3=lim(a);u32 t4=r2;r4=(r4+1)&0xffffff;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;x0=t2;a=(i64)(t4)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r2;r4=(r4+1)&0xffffff;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{int t1=X[atx(r5)];u32 t2=r2;int t3=Y[aty(t2)];r2=(r2-1)&0xffffff;x0=t1;b=(i64)(t3)<<32;}
{int t1=lim(a);u32 t2=r2;r2=(r2+1)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{int t1=sx(n5);a=((i64)x1<<32);r5=(t1)&0xffffff;}
{int t1=sx(r4);r0=(t1)&0xffffff;}
{int t1=lim(b);{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;Y[toy(r2)]=t1;}
if(fz!=0){SPILL;S.call(r1,3);return;}
goto L2d4;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.n0=n0;S.n2=n2;S.n3=n3;S.n4=n4;S.n5=n5;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;n0=S.n0;n2=S.n2;n3=S.n3;n4=S.n4;n5=S.n5;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_300_4(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 n0=S.n0;u32 n2=S.n2;u32 n3=S.n3;u32 n4=S.n4;u32 n5=S.n5;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int spins=0;int*const X=S.X;int*const Y=S.Y;
goto L300;
L2d4:;if(++spins>64){SPILL;S.trap(0x2d4);S.call(r1,4);return;}{r4=wrap(r4,-1,0x1f);b=0;fz=fe=0;fv=0;}
{r4=wrap(r4,-1,0x1f);}
{u32 t1=r4;int t2=Y[aty(t1)];r4=wrap(r4,-(int)n4,0x1f);x0=t2;}
{r3=modu(r3,-sx(n3),0x17);set1(a,(int)(a>>32)^(x0));fz=sx(a>>32);fv=0;}
{int t1=x0;X[0xf]=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=wrap(r4,1,0x1f);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];r4=wrap(r4,-1,0x1f);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r1=(t2)&0xffffff;}
{int t1=X[0xc];{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=t1;}
{int t1=y0;int t2=lim(b);u32 t3=r4;r4=wrap(r4,(int)n4,0x1f);{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t1)<<32;Y[toy(t3)]=t2;}
{r0=wrap(r0,-(int)n0,0x1f);}
{u32 t1=r0;int t2=Y[aty(t1)];r0=wrap(r0,-1,0x1f);y0=t2;}
{int t1=sx(r5);n5=(t1)&0xffffff;}
{int t1=sx(a>>32);{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r5=(t1)&0xffffff;}
{int t1=X[0xe];a=(i64)(t1)<<32;}
{int t1=sx(r3);if(a>=b){b=a;fc=0;}else fc=1;r2=(t1)&0xffffff;}
{r3=modu(r3,sx(n3),0x17);}
{int t1=lim(b);y0=t1;}
{int t1=lim(b);u32 t2=r0;r0=wrap(r0,-1,0x1f);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r2;int t2=X[atx(t1)];r2=wrap(r2,1,0x7);x0=t2;}
{int t1=sx(b>>32);x1=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,1,0x7);x0=t2;a=(i64)(t4)<<32;}
{int t1=x1;u32 t2=r4;r4=wrap(r4,1,0x1f);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{int t1=X[atx(r5)];u32 t2=r2;int t3=Y[aty(t2)];r2=wrap(r2,-1,0x7);x0=t1;b=(i64)(t3)<<32;}
{int t1=lim(a);u32 t2=r2;r2=wrap(r2,1,0x7);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{a=((i64)x1<<32);x0=773;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=wrap(r,-0xe,0x1f);}X[tox(t2)]=t1;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);r4=wrap(r4,1,0x1f);{u64 q=((i64)y0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t2;Y[toy(r2)]=t3;}
{int t1=X[atx(r0)];x0=t1;}
{int t1=X[0xb];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t1;}
{int t1=sx(n5);r5=(t1)&0xffffff;}
{int t1=sx(a>>32);u32 t2=r0;r0=wrap(r0,(int)n0,0x1f);set1(a,(int)(a>>32)&(x1));fz=sx(a>>32);fv=0;Y[toy(t2)]=t1;}
L300:;{int t1=sx(a>>32);u32 t2=r0;r0=wrap(r0,1,0x1f);X[tox(t2)]=t1;}
{int t1=sx(a>>32);a=(i64)(t1)<<32;}
{r0=wrap(r0,1,0x1f);{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0){SPILL;S.call(r1,4);return;}
goto L310;
L310:;{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r0=wrap(r0,-1,0x1f);r4=wrap(r4,-1,0x1f);x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r0=wrap(r0,-1,0x1f);r4=wrap(r4,-1,0x1f);x0=t2;y0=t4;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=wrap(r0,-(int)n0,0x1f);b=(i64)(t2)<<32;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=wrap(r0,(int)n0,0x1f);y0=t2;}
{int t1=X[0xb];set1(a,(int)(a>>32)^(y0));fz=sx(a>>32);fv=0;x0=t1;}
{r3=modu(r3,-sx(n3),0x17);set1(b,(int)(b>>32)&(x0));fz=sx(b>>32);fv=0;}
{int t1=X[0xc];{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;y0=t1;}
{{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=713;}
{int t1=sx(r5);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;n5=(t1)&0xffffff;}
{int t1=sx(r3);{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r2=(t1)&0xffffff;}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=wrap(r,-0xd,0x1f);}X[tox(t2)]=t1;}
{int t1=sx(a>>32);r5=(t1)&0xffffff;}
{r3=modu(r3,sx(n3),0x17);}
{r2=wrap(r2,1,0x7);}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,1,0x7);x0=t2;a=(i64)(t4)<<32;}
{int t1=sx(b>>32);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x1=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);x0=t2;b=(i64)(t4)<<32;}
{int t1=x1;u32 t2=r4;int t3=lim(a);u32 t4=r2;r4=wrap(r4,1,0x1f);r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);x0=t2;a=(i64)(t4)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r2;r4=wrap(r4,1,0x1f);r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{int t1=X[atx(r5)];u32 t2=r2;int t3=Y[aty(t2)];r2=wrap(r2,-1,0x7);x0=t1;b=(i64)(t3)<<32;}
{int t1=lim(a);u32 t2=r2;r2=wrap(r2,1,0x7);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{int t1=sx(n5);a=((i64)x1<<32);r5=(t1)&0xffffff;}
{int t1=sx(r4);r0=(t1)&0xffffff;}
{int t1=lim(b);{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;Y[toy(r2)]=t1;}
if(fz!=0){SPILL;S.call(r1,4);return;}
goto L2d4;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.n0=n0;S.n2=n2;S.n3=n3;S.n4=n4;S.n5=n5;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;n0=S.n0;n2=S.n2;n3=S.n3;n4=S.n4;n5=S.n5;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_300_5(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 n0=S.n0;u32 n2=S.n2;u32 n3=S.n3;u32 n4=S.n4;u32 n5=S.n5;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int spins=0;int*const X=S.X;int*const Y=S.Y;
goto L300;
L2d4:;if(++spins>64){SPILL;S.trap(0x2d4);S.call(r1,5);return;}{r4=(r4-1)&0xffffff;b=0;fz=fe=0;fv=0;}
{r4=(r4-1)&0xffffff;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4-n4)&0xffffff;x0=t2;}
{r3=modu(r3,-sx(n3),0x17);set1(a,(int)(a>>32)^(x0));fz=sx(a>>32);fv=0;}
{int t1=x0;X[0xf]=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+1)&0xffffff;{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4-1)&0xffffff;{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r1=(t2)&0xffffff;}
{int t1=X[0xc];{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=t1;}
{int t1=y0;int t2=lim(b);u32 t3=r4;r4=(r4+n4)&0xffffff;{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t1)<<32;Y[toy(t3)]=t2;}
{r0=(r0-n0)&0xffffff;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0-1)&0xffffff;y0=t2;}
{int t1=sx(r5);n5=(t1)&0xffffff;}
{int t1=sx(a>>32);{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r5=(t1)&0xffffff;}
{int t1=X[0xe];a=(i64)(t1)<<32;}
{int t1=sx(r3);if(a>=b){b=a;fc=0;}else fc=1;r2=(t1)&0xffffff;}
{r3=modu(r3,sx(n3),0x17);}
{int t1=lim(b);y0=t1;}
{int t1=lim(b);u32 t2=r0;r0=(r0-1)&0xffffff;{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2+1)&0xffffff;x0=t2;}
{int t1=sx(b>>32);x1=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2+1)&0xffffff;x0=t2;a=(i64)(t4)<<32;}
{int t1=x1;u32 t2=r4;r4=(r4+1)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{int t1=X[atx(r5)];u32 t2=r2;int t3=Y[aty(t2)];r2=(r2-1)&0xffffff;x0=t1;b=(i64)(t3)<<32;}
{int t1=lim(a);u32 t2=r2;r2=(r2+1)&0xffffff;{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{a=((i64)x1<<32);x0=773;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r-0xe)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);r4=(r4+1)&0xffffff;{u64 q=((i64)y0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t2;Y[toy(r2)]=t3;}
{int t1=X[atx(r0)];x0=t1;}
{int t1=X[0xb];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t1;}
{int t1=sx(n5);r5=(t1)&0xffffff;}
{int t1=sx(a>>32);u32 t2=r0;r0=(r0+n0)&0xffffff;set1(a,(int)(a>>32)&(x1));fz=sx(a>>32);fv=0;Y[toy(t2)]=t1;}
L300:;{int t1=sx(a>>32);u32 t2=r0;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=sx(a>>32);a=(i64)(t1)<<32;}
{r0=(r0+1)&0xffffff;{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0){SPILL;S.call(r1,5);return;}
goto L310;
L310:;{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r0=(r0-1)&0xffffff;r4=(r4-1)&0xffffff;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r0=(r0-1)&0xffffff;r4=(r4-1)&0xffffff;x0=t2;y0=t4;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0-n0)&0xffffff;b=(i64)(t2)<<32;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+n0)&0xffffff;y0=t2;}
{int t1=X[0xb];set1(a,(int)(a>>32)^(y0));fz=sx(a>>32);fv=0;x0=t1;}
{r3=modu(r3,-sx(n3),0x17);set1(b,(int)(b>>32)&(x0));fz=sx(b>>32);fv=0;}
{int t1=X[0xc];{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;y0=t1;}
{{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=713;}
{int t1=sx(r5);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;n5=(t1)&0xffffff;}
{int t1=sx(r3);{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r2=(t1)&0xffffff;}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=(r-0xd)&0xffffff;}X[tox(t2)]=t1;}
{int t1=sx(a>>32);r5=(t1)&0xffffff;}
{r3=modu(r3,sx(n3),0x17);}
{r2=(r2+1)&0xffffff;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2+1)&0xffffff;x0=t2;a=(i64)(t4)<<32;}
{int t1=sx(b>>32);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x1=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;x0=t2;b=(i64)(t4)<<32;}
{int t1=x1;u32 t2=r4;int t3=lim(a);u32 t4=r2;r4=(r4+1)&0xffffff;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;x0=t2;a=(i64)(t4)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r2;r4=(r4+1)&0xffffff;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{int t1=X[atx(r5)];u32 t2=r2;int t3=Y[aty(t2)];r2=(r2-1)&0xffffff;x0=t1;b=(i64)(t3)<<32;}
{int t1=lim(a);u32 t2=r2;r2=(r2+1)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{int t1=sx(n5);a=((i64)x1<<32);r5=(t1)&0xffffff;}
{int t1=sx(r4);r0=(t1)&0xffffff;}
{int t1=lim(b);{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;Y[toy(r2)]=t1;}
if(fz!=0){SPILL;S.call(r1,5);return;}
goto L2d4;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.n0=n0;S.n2=n2;S.n3=n3;S.n4=n4;S.n5=n5;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;n0=S.n0;n2=S.n2;n3=S.n3;n4=S.n4;n5=S.n5;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_300_6(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 n0=S.n0;u32 n2=S.n2;u32 n3=S.n3;u32 n4=S.n4;u32 n5=S.n5;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int spins=0;int*const X=S.X;int*const Y=S.Y;
goto L300;
L2d4:;if(++spins>64){SPILL;S.trap(0x2d4);S.call(r1,6);return;}{r4=wrap(r4,-1,0xf);b=0;fz=fe=0;fv=0;}
{r4=wrap(r4,-1,0xf);}
{u32 t1=r4;int t2=Y[aty(t1)];r4=wrap(r4,-(int)n4,0xf);x0=t2;}
{r3=wrap(r3,-(int)n3,0x7);set1(a,(int)(a>>32)^(x0));fz=sx(a>>32);fv=0;}
{int t1=x0;X[0xf]=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=wrap(r4,1,0xf);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];r4=wrap(r4,-1,0xf);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r1=(t2)&0xffffff;}
{int t1=X[0xc];{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=t1;}
{int t1=y0;int t2=lim(b);u32 t3=r4;r4=wrap(r4,(int)n4,0xf);{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t1)<<32;Y[toy(t3)]=t2;}
{r0=wrap(r0,-(int)n0,0xf);}
{u32 t1=r0;int t2=Y[aty(t1)];r0=wrap(r0,-1,0xf);y0=t2;}
{int t1=sx(r5);n5=(t1)&0xffffff;}
{int t1=sx(a>>32);{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r5=(t1)&0xffffff;}
{int t1=X[0xe];a=(i64)(t1)<<32;}
{int t1=sx(r3);if(a>=b){b=a;fc=0;}else fc=1;r2=(t1)&0xffffff;}
{r3=wrap(r3,(int)n3,0x7);}
{int t1=lim(b);y0=t1;}
{int t1=lim(b);u32 t2=r0;r0=wrap(r0,-1,0xf);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r2;int t2=X[atx(t1)];r2=wrap(r2,1,0x7);x0=t2;}
{int t1=sx(b>>32);x1=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,1,0x7);x0=t2;a=(i64)(t4)<<32;}
{int t1=x1;u32 t2=r4;r4=wrap(r4,1,0xf);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{int t1=X[atx(r5)];u32 t2=r2;int t3=Y[aty(t2)];r2=wrap(r2,-1,0x7);x0=t1;b=(i64)(t3)<<32;}
{int t1=lim(a);u32 t2=r2;r2=wrap(r2,1,0x7);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{a=((i64)x1<<32);x0=773;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=wrap(r,-0xe,0xf);}X[tox(t2)]=t1;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);r4=wrap(r4,1,0xf);{u64 q=((i64)y0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t2;Y[toy(r2)]=t3;}
{int t1=X[atx(r0)];x0=t1;}
{int t1=X[0xb];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t1;}
{int t1=sx(n5);r5=(t1)&0xffffff;}
{int t1=sx(a>>32);u32 t2=r0;r0=wrap(r0,(int)n0,0xf);set1(a,(int)(a>>32)&(x1));fz=sx(a>>32);fv=0;Y[toy(t2)]=t1;}
L300:;{int t1=sx(a>>32);u32 t2=r0;r0=wrap(r0,1,0xf);X[tox(t2)]=t1;}
{int t1=sx(a>>32);a=(i64)(t1)<<32;}
{r0=wrap(r0,1,0xf);{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0){SPILL;S.call(r1,6);return;}
goto L310;
L310:;{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r0=wrap(r0,-1,0xf);r4=wrap(r4,-1,0xf);x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r0=wrap(r0,-1,0xf);r4=wrap(r4,-1,0xf);x0=t2;y0=t4;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=wrap(r0,-(int)n0,0xf);b=(i64)(t2)<<32;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=wrap(r0,(int)n0,0xf);y0=t2;}
{int t1=X[0xb];set1(a,(int)(a>>32)^(y0));fz=sx(a>>32);fv=0;x0=t1;}
{r3=wrap(r3,-(int)n3,0x7);set1(b,(int)(b>>32)&(x0));fz=sx(b>>32);fv=0;}
{int t1=X[0xc];{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;y0=t1;}
{{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=713;}
{int t1=sx(r5);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;n5=(t1)&0xffffff;}
{int t1=sx(r3);{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r2=(t1)&0xffffff;}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=wrap(r,-0xd,0xf);}X[tox(t2)]=t1;}
{int t1=sx(a>>32);r5=(t1)&0xffffff;}
{r3=wrap(r3,(int)n3,0x7);}
{r2=wrap(r2,1,0x7);}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,1,0x7);x0=t2;a=(i64)(t4)<<32;}
{int t1=sx(b>>32);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x1=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);x0=t2;b=(i64)(t4)<<32;}
{int t1=x1;u32 t2=r4;int t3=lim(a);u32 t4=r2;r4=wrap(r4,1,0xf);r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);x0=t2;a=(i64)(t4)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r2;r4=wrap(r4,1,0xf);r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{int t1=X[atx(r5)];u32 t2=r2;int t3=Y[aty(t2)];r2=wrap(r2,-1,0x7);x0=t1;b=(i64)(t3)<<32;}
{int t1=lim(a);u32 t2=r2;r2=wrap(r2,1,0x7);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{int t1=sx(n5);a=((i64)x1<<32);r5=(t1)&0xffffff;}
{int t1=sx(r4);r0=(t1)&0xffffff;}
{int t1=lim(b);{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;Y[toy(r2)]=t1;}
if(fz!=0){SPILL;S.call(r1,6);return;}
goto L2d4;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.n0=n0;S.n2=n2;S.n3=n3;S.n4=n4;S.n5=n5;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;n0=S.n0;n2=S.n2;n3=S.n3;n4=S.n4;n5=S.n5;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_300_9(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 n0=S.n0;u32 n2=S.n2;u32 n3=S.n3;u32 n4=S.n4;u32 n5=S.n5;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int spins=0;int*const X=S.X;int*const Y=S.Y;
goto L300;
L2d4:;if(++spins>64){SPILL;S.trap(0x2d4);S.call(r1,9);return;}{r4=(r4-1)&0xffffff;b=0;fz=fe=0;fv=0;}
{r4=(r4-1)&0xffffff;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4-n4)&0xffffff;x0=t2;}
{r3=modu(r3,-sx(n3),0x17);set1(a,(int)(a>>32)^(x0));fz=sx(a>>32);fv=0;}
{int t1=x0;X[0xf]=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+1)&0xffffff;{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4-1)&0xffffff;{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r1=(t2)&0xffffff;}
{int t1=X[0xc];{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=t1;}
{int t1=y0;int t2=lim(b);u32 t3=r4;r4=(r4+n4)&0xffffff;{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t1)<<32;Y[toy(t3)]=t2;}
{r0=(r0-n0)&0xffffff;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0-1)&0xffffff;y0=t2;}
{int t1=sx(r5);n5=(t1)&0xffffff;}
{int t1=sx(a>>32);{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r5=(t1)&0xffffff;}
{int t1=X[0xe];a=(i64)(t1)<<32;}
{int t1=sx(r3);if(a>=b){b=a;fc=0;}else fc=1;r2=(t1)&0xffffff;}
{r3=modu(r3,sx(n3),0x17);}
{int t1=lim(b);y0=t1;}
{int t1=lim(b);u32 t2=r0;r0=(r0-1)&0xffffff;{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r2;int t2=X[atx(t1)];r2=agu(r2,sx(1),m2);x0=t2;}
{int t1=sx(b>>32);x1=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=x1;u32 t2=r4;r4=(r4+1)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{int t1=X[atx(r5)];u32 t2=r2;int t3=Y[aty(t2)];r2=agu(r2,-sx(1),m2);x0=t1;b=(i64)(t3)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(1),m2);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{a=((i64)x1<<32);x0=773;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r-0xe)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);r4=(r4+1)&0xffffff;{u64 q=((i64)y0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t2;Y[toy(r2)]=t3;}
{int t1=X[atx(r0)];x0=t1;}
{int t1=X[0xb];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t1;}
{int t1=sx(n5);r5=(t1)&0xffffff;}
{int t1=sx(a>>32);u32 t2=r0;r0=(r0+n0)&0xffffff;set1(a,(int)(a>>32)&(x1));fz=sx(a>>32);fv=0;Y[toy(t2)]=t1;}
L300:;{int t1=sx(a>>32);u32 t2=r0;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=sx(a>>32);a=(i64)(t1)<<32;}
{r0=(r0+1)&0xffffff;{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0){SPILL;S.call(r1,9);return;}
goto L310;
L310:;{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r0=(r0-1)&0xffffff;r4=(r4-1)&0xffffff;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r0=(r0-1)&0xffffff;r4=(r4-1)&0xffffff;x0=t2;y0=t4;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0-n0)&0xffffff;b=(i64)(t2)<<32;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+n0)&0xffffff;y0=t2;}
{int t1=X[0xb];set1(a,(int)(a>>32)^(y0));fz=sx(a>>32);fv=0;x0=t1;}
{r3=modu(r3,-sx(n3),0x17);set1(b,(int)(b>>32)&(x0));fz=sx(b>>32);fv=0;}
{int t1=X[0xc];{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;y0=t1;}
{{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=713;}
{int t1=sx(r5);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;n5=(t1)&0xffffff;}
{int t1=sx(r3);{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r2=(t1)&0xffffff;}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=(r-0xd)&0xffffff;}X[tox(t2)]=t1;}
{int t1=sx(a>>32);r5=(t1)&0xffffff;}
{r3=modu(r3,sx(n3),0x17);}
{r2=agu(r2,sx(1),m2);}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=sx(b>>32);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x1=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;b=(i64)(t4)<<32;}
{int t1=x1;u32 t2=r4;int t3=lim(a);u32 t4=r2;r4=(r4+1)&0xffffff;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r2;r4=(r4+1)&0xffffff;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{int t1=X[atx(r5)];u32 t2=r2;int t3=Y[aty(t2)];r2=agu(r2,-sx(1),m2);x0=t1;b=(i64)(t3)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(1),m2);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{int t1=sx(n5);a=((i64)x1<<32);r5=(t1)&0xffffff;}
{int t1=sx(r4);r0=(t1)&0xffffff;}
{int t1=lim(b);{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;Y[toy(r2)]=t1;}
if(fz!=0){SPILL;S.call(r1,9);return;}
goto L2d4;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.n0=n0;S.n2=n2;S.n3=n3;S.n4=n4;S.n5=n5;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;n0=S.n0;n2=S.n2;n3=S.n3;n4=S.n4;n5=S.n5;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_300_10(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 n0=S.n0;u32 n2=S.n2;u32 n3=S.n3;u32 n4=S.n4;u32 n5=S.n5;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int spins=0;int*const X=S.X;int*const Y=S.Y;
goto L300;
L2d4:;if(++spins>64){SPILL;S.trap(0x2d4);S.call(r1,10);return;}{r4=(r4-1)&0xffffff;b=0;fz=fe=0;fv=0;}
{r4=(r4-1)&0xffffff;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4-n4)&0xffffff;x0=t2;}
{r3=wrap(r3,-(int)n3,0xf);set1(a,(int)(a>>32)^(x0));fz=sx(a>>32);fv=0;}
{int t1=x0;X[0xf]=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+1)&0xffffff;{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4-1)&0xffffff;{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r1=(t2)&0xffffff;}
{int t1=X[0xc];{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=t1;}
{int t1=y0;int t2=lim(b);u32 t3=r4;r4=(r4+n4)&0xffffff;{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t1)<<32;Y[toy(t3)]=t2;}
{r0=(r0-n0)&0xffffff;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0-1)&0xffffff;y0=t2;}
{int t1=sx(r5);n5=(t1)&0xffffff;}
{int t1=sx(a>>32);{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r5=(t1)&0xffffff;}
{int t1=X[0xe];a=(i64)(t1)<<32;}
{int t1=sx(r3);if(a>=b){b=a;fc=0;}else fc=1;r2=(t1)&0xffffff;}
{r3=wrap(r3,(int)n3,0xf);}
{int t1=lim(b);y0=t1;}
{int t1=lim(b);u32 t2=r0;r0=(r0-1)&0xffffff;{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r2;int t2=X[atx(t1)];r2=agu(r2,sx(1),m2);x0=t2;}
{int t1=sx(b>>32);x1=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=x1;u32 t2=r4;r4=(r4+1)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{int t1=X[atx(r5)];u32 t2=r2;int t3=Y[aty(t2)];r2=agu(r2,-sx(1),m2);x0=t1;b=(i64)(t3)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(1),m2);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{a=((i64)x1<<32);x0=773;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r-0xe)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);r4=(r4+1)&0xffffff;{u64 q=((i64)y0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t2;Y[toy(r2)]=t3;}
{int t1=X[atx(r0)];x0=t1;}
{int t1=X[0xb];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t1;}
{int t1=sx(n5);r5=(t1)&0xffffff;}
{int t1=sx(a>>32);u32 t2=r0;r0=(r0+n0)&0xffffff;set1(a,(int)(a>>32)&(x1));fz=sx(a>>32);fv=0;Y[toy(t2)]=t1;}
L300:;{int t1=sx(a>>32);u32 t2=r0;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=sx(a>>32);a=(i64)(t1)<<32;}
{r0=(r0+1)&0xffffff;{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0){SPILL;S.call(r1,10);return;}
goto L310;
L310:;{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r0=(r0-1)&0xffffff;r4=(r4-1)&0xffffff;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r0=(r0-1)&0xffffff;r4=(r4-1)&0xffffff;x0=t2;y0=t4;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0-n0)&0xffffff;b=(i64)(t2)<<32;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+n0)&0xffffff;y0=t2;}
{int t1=X[0xb];set1(a,(int)(a>>32)^(y0));fz=sx(a>>32);fv=0;x0=t1;}
{r3=wrap(r3,-(int)n3,0xf);set1(b,(int)(b>>32)&(x0));fz=sx(b>>32);fv=0;}
{int t1=X[0xc];{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;y0=t1;}
{{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=713;}
{int t1=sx(r5);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;n5=(t1)&0xffffff;}
{int t1=sx(r3);{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r2=(t1)&0xffffff;}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=(r-0xd)&0xffffff;}X[tox(t2)]=t1;}
{int t1=sx(a>>32);r5=(t1)&0xffffff;}
{r3=wrap(r3,(int)n3,0xf);}
{r2=agu(r2,sx(1),m2);}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=sx(b>>32);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x1=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;b=(i64)(t4)<<32;}
{int t1=x1;u32 t2=r4;int t3=lim(a);u32 t4=r2;r4=(r4+1)&0xffffff;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r2;r4=(r4+1)&0xffffff;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{int t1=X[atx(r5)];u32 t2=r2;int t3=Y[aty(t2)];r2=agu(r2,-sx(1),m2);x0=t1;b=(i64)(t3)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(1),m2);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{int t1=sx(n5);a=((i64)x1<<32);r5=(t1)&0xffffff;}
{int t1=sx(r4);r0=(t1)&0xffffff;}
{int t1=lim(b);{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;Y[toy(r2)]=t1;}
if(fz!=0){SPILL;S.call(r1,10);return;}
goto L2d4;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.n0=n0;S.n2=n2;S.n3=n3;S.n4=n4;S.n5=n5;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;n0=S.n0;n2=S.n2;n3=S.n3;n4=S.n4;n5=S.n5;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_300_11(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 n0=S.n0;u32 n2=S.n2;u32 n3=S.n3;u32 n4=S.n4;u32 n5=S.n5;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int spins=0;int*const X=S.X;int*const Y=S.Y;
goto L300;
L2d4:;if(++spins>64){SPILL;S.trap(0x2d4);S.call(r1,11);return;}{r4=modu(r4,-sx(1),0x17);b=0;fz=fe=0;fv=0;}
{r4=modu(r4,-sx(1),0x17);}
{u32 t1=r4;int t2=Y[aty(t1)];r4=modu(r4,-sx(n4),0x17);x0=t2;}
{r3=wrap(r3,-(int)n3,0xf);set1(a,(int)(a>>32)^(x0));fz=sx(a>>32);fv=0;}
{int t1=x0;X[0xf]=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=modu(r4,sx(1),0x17);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];r4=modu(r4,-sx(1),0x17);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r1=(t2)&0xffffff;}
{int t1=X[0xc];{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=t1;}
{int t1=y0;int t2=lim(b);u32 t3=r4;r4=modu(r4,sx(n4),0x17);{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t1)<<32;Y[toy(t3)]=t2;}
{r0=modu(r0,-sx(n0),0x17);}
{u32 t1=r0;int t2=Y[aty(t1)];r0=modu(r0,-sx(1),0x17);y0=t2;}
{int t1=sx(r5);n5=(t1)&0xffffff;}
{int t1=sx(a>>32);{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r5=(t1)&0xffffff;}
{int t1=X[0xe];a=(i64)(t1)<<32;}
{int t1=sx(r3);if(a>=b){b=a;fc=0;}else fc=1;r2=(t1)&0xffffff;}
{r3=wrap(r3,(int)n3,0xf);}
{int t1=lim(b);y0=t1;}
{int t1=lim(b);u32 t2=r0;r0=modu(r0,-sx(1),0x17);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r2;int t2=X[atx(t1)];r2=agu(r2,sx(1),m2);x0=t2;}
{int t1=sx(b>>32);x1=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=x1;u32 t2=r4;r4=modu(r4,sx(1),0x17);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{int t1=X[atx(r5)];u32 t2=r2;int t3=Y[aty(t2)];r2=agu(r2,-sx(1),m2);x0=t1;b=(i64)(t3)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(1),m2);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{a=((i64)x1<<32);x0=773;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=modu(r,-sx(0xe),0x17);}X[tox(t2)]=t1;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);r4=modu(r4,sx(1),0x17);{u64 q=((i64)y0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t2;Y[toy(r2)]=t3;}
{int t1=X[atx(r0)];x0=t1;}
{int t1=X[0xb];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t1;}
{int t1=sx(n5);r5=(t1)&0xffffff;}
{int t1=sx(a>>32);u32 t2=r0;r0=modu(r0,sx(n0),0x17);set1(a,(int)(a>>32)&(x1));fz=sx(a>>32);fv=0;Y[toy(t2)]=t1;}
L300:;{int t1=sx(a>>32);u32 t2=r0;r0=modu(r0,sx(1),0x17);X[tox(t2)]=t1;}
{int t1=sx(a>>32);a=(i64)(t1)<<32;}
{r0=modu(r0,sx(1),0x17);{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0){SPILL;S.call(r1,11);return;}
goto L310;
L310:;{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r0=modu(r0,-sx(1),0x17);r4=modu(r4,-sx(1),0x17);x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r0=modu(r0,-sx(1),0x17);r4=modu(r4,-sx(1),0x17);x0=t2;y0=t4;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=modu(r0,-sx(n0),0x17);b=(i64)(t2)<<32;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=modu(r0,sx(n0),0x17);y0=t2;}
{int t1=X[0xb];set1(a,(int)(a>>32)^(y0));fz=sx(a>>32);fv=0;x0=t1;}
{r3=wrap(r3,-(int)n3,0xf);set1(b,(int)(b>>32)&(x0));fz=sx(b>>32);fv=0;}
{int t1=X[0xc];{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;y0=t1;}
{{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=713;}
{int t1=sx(r5);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;n5=(t1)&0xffffff;}
{int t1=sx(r3);{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r2=(t1)&0xffffff;}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=modu(r,-sx(0xd),0x17);}X[tox(t2)]=t1;}
{int t1=sx(a>>32);r5=(t1)&0xffffff;}
{r3=wrap(r3,(int)n3,0xf);}
{r2=agu(r2,sx(1),m2);}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=sx(b>>32);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x1=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;b=(i64)(t4)<<32;}
{int t1=x1;u32 t2=r4;int t3=lim(a);u32 t4=r2;r4=modu(r4,sx(1),0x17);r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r2;r4=modu(r4,sx(1),0x17);r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{int t1=X[atx(r5)];u32 t2=r2;int t3=Y[aty(t2)];r2=agu(r2,-sx(1),m2);x0=t1;b=(i64)(t3)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(1),m2);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{int t1=sx(n5);a=((i64)x1<<32);r5=(t1)&0xffffff;}
{int t1=sx(r4);r0=(t1)&0xffffff;}
{int t1=lim(b);{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;Y[toy(r2)]=t1;}
if(fz!=0){SPILL;S.call(r1,11);return;}
goto L2d4;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.n0=n0;S.n2=n2;S.n3=n3;S.n4=n4;S.n5=n5;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;n0=S.n0;n2=S.n2;n3=S.n3;n4=S.n4;n5=S.n5;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_300_12(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 n0=S.n0;u32 n2=S.n2;u32 n3=S.n3;u32 n4=S.n4;u32 n5=S.n5;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int spins=0;int*const X=S.X;int*const Y=S.Y;
goto L300;
L2d4:;if(++spins>64){SPILL;S.trap(0x2d4);S.call(r1,12);return;}{r4=wrap(r4,-1,0xf);b=0;fz=fe=0;fv=0;}
{r4=wrap(r4,-1,0xf);}
{u32 t1=r4;int t2=Y[aty(t1)];r4=wrap(r4,-(int)n4,0xf);x0=t2;}
{r3=wrap(r3,-(int)n3,0x7);set1(a,(int)(a>>32)^(x0));fz=sx(a>>32);fv=0;}
{int t1=x0;X[0xf]=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=wrap(r4,1,0xf);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];r4=wrap(r4,-1,0xf);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r1=(t2)&0xffffff;}
{int t1=X[0xc];{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=t1;}
{int t1=y0;int t2=lim(b);u32 t3=r4;r4=wrap(r4,(int)n4,0xf);{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t1)<<32;Y[toy(t3)]=t2;}
{r0=wrap(r0,-(int)n0,0xf);}
{u32 t1=r0;int t2=Y[aty(t1)];r0=wrap(r0,-1,0xf);y0=t2;}
{int t1=sx(r5);n5=(t1)&0xffffff;}
{int t1=sx(a>>32);{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r5=(t1)&0xffffff;}
{int t1=X[0xe];a=(i64)(t1)<<32;}
{int t1=sx(r3);if(a>=b){b=a;fc=0;}else fc=1;r2=(t1)&0xffffff;}
{r3=wrap(r3,(int)n3,0x7);}
{int t1=lim(b);y0=t1;}
{int t1=lim(b);u32 t2=r0;r0=wrap(r0,-1,0xf);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r2;int t2=X[atx(t1)];r2=agu(r2,sx(1),m2);x0=t2;}
{int t1=sx(b>>32);x1=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=x1;u32 t2=r4;r4=wrap(r4,1,0xf);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{int t1=X[atx(r5)];u32 t2=r2;int t3=Y[aty(t2)];r2=agu(r2,-sx(1),m2);x0=t1;b=(i64)(t3)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(1),m2);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{a=((i64)x1<<32);x0=773;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=wrap(r,-0xe,0xf);}X[tox(t2)]=t1;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);r4=wrap(r4,1,0xf);{u64 q=((i64)y0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t2;Y[toy(r2)]=t3;}
{int t1=X[atx(r0)];x0=t1;}
{int t1=X[0xb];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t1;}
{int t1=sx(n5);r5=(t1)&0xffffff;}
{int t1=sx(a>>32);u32 t2=r0;r0=wrap(r0,(int)n0,0xf);set1(a,(int)(a>>32)&(x1));fz=sx(a>>32);fv=0;Y[toy(t2)]=t1;}
L300:;{int t1=sx(a>>32);u32 t2=r0;r0=wrap(r0,1,0xf);X[tox(t2)]=t1;}
{int t1=sx(a>>32);a=(i64)(t1)<<32;}
{r0=wrap(r0,1,0xf);{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0){SPILL;S.call(r1,12);return;}
goto L310;
L310:;{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r0=wrap(r0,-1,0xf);r4=wrap(r4,-1,0xf);x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r0=wrap(r0,-1,0xf);r4=wrap(r4,-1,0xf);x0=t2;y0=t4;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=wrap(r0,-(int)n0,0xf);b=(i64)(t2)<<32;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=wrap(r0,(int)n0,0xf);y0=t2;}
{int t1=X[0xb];set1(a,(int)(a>>32)^(y0));fz=sx(a>>32);fv=0;x0=t1;}
{r3=wrap(r3,-(int)n3,0x7);set1(b,(int)(b>>32)&(x0));fz=sx(b>>32);fv=0;}
{int t1=X[0xc];{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;y0=t1;}
{{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=713;}
{int t1=sx(r5);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;n5=(t1)&0xffffff;}
{int t1=sx(r3);{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r2=(t1)&0xffffff;}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=wrap(r,-0xd,0xf);}X[tox(t2)]=t1;}
{int t1=sx(a>>32);r5=(t1)&0xffffff;}
{r3=wrap(r3,(int)n3,0x7);}
{r2=agu(r2,sx(1),m2);}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=sx(b>>32);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x1=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;b=(i64)(t4)<<32;}
{int t1=x1;u32 t2=r4;int t3=lim(a);u32 t4=r2;r4=wrap(r4,1,0xf);r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r2;r4=wrap(r4,1,0xf);r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{int t1=X[atx(r5)];u32 t2=r2;int t3=Y[aty(t2)];r2=agu(r2,-sx(1),m2);x0=t1;b=(i64)(t3)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(1),m2);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{int t1=sx(n5);a=((i64)x1<<32);r5=(t1)&0xffffff;}
{int t1=sx(r4);r0=(t1)&0xffffff;}
{int t1=lim(b);{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;Y[toy(r2)]=t1;}
if(fz!=0){SPILL;S.call(r1,12);return;}
goto L2d4;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.n0=n0;S.n2=n2;S.n3=n3;S.n4=n4;S.n5=n5;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;n0=S.n0;n2=S.n2;n3=S.n3;n4=S.n4;n5=S.n5;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_300_13(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 n0=S.n0;u32 n2=S.n2;u32 n3=S.n3;u32 n4=S.n4;u32 n5=S.n5;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int spins=0;int*const X=S.X;int*const Y=S.Y;
goto L300;
L2d4:;if(++spins>64){SPILL;S.trap(0x2d4);S.call(r1,13);return;}{r4=wrap(r4,-1,0x1f);b=0;fz=fe=0;fv=0;}
{r4=wrap(r4,-1,0x1f);}
{u32 t1=r4;int t2=Y[aty(t1)];r4=wrap(r4,-(int)n4,0x1f);x0=t2;}
{r3=modu(r3,-sx(n3),0x17);set1(a,(int)(a>>32)^(x0));fz=sx(a>>32);fv=0;}
{int t1=x0;X[0xf]=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=wrap(r4,1,0x1f);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];r4=wrap(r4,-1,0x1f);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r1=(t2)&0xffffff;}
{int t1=X[0xc];{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=t1;}
{int t1=y0;int t2=lim(b);u32 t3=r4;r4=wrap(r4,(int)n4,0x1f);{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t1)<<32;Y[toy(t3)]=t2;}
{r0=wrap(r0,-(int)n0,0x1f);}
{u32 t1=r0;int t2=Y[aty(t1)];r0=wrap(r0,-1,0x1f);y0=t2;}
{int t1=sx(r5);n5=(t1)&0xffffff;}
{int t1=sx(a>>32);{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r5=(t1)&0xffffff;}
{int t1=X[0xe];a=(i64)(t1)<<32;}
{int t1=sx(r3);if(a>=b){b=a;fc=0;}else fc=1;r2=(t1)&0xffffff;}
{r3=modu(r3,sx(n3),0x17);}
{int t1=lim(b);y0=t1;}
{int t1=lim(b);u32 t2=r0;r0=wrap(r0,-1,0x1f);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r2;int t2=X[atx(t1)];r2=agu(r2,sx(1),m2);x0=t2;}
{int t1=sx(b>>32);x1=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=x1;u32 t2=r4;r4=wrap(r4,1,0x1f);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{int t1=X[atx(r5)];u32 t2=r2;int t3=Y[aty(t2)];r2=agu(r2,-sx(1),m2);x0=t1;b=(i64)(t3)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(1),m2);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{a=((i64)x1<<32);x0=773;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=wrap(r,-0xe,0x1f);}X[tox(t2)]=t1;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);r4=wrap(r4,1,0x1f);{u64 q=((i64)y0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t2;Y[toy(r2)]=t3;}
{int t1=X[atx(r0)];x0=t1;}
{int t1=X[0xb];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t1;}
{int t1=sx(n5);r5=(t1)&0xffffff;}
{int t1=sx(a>>32);u32 t2=r0;r0=wrap(r0,(int)n0,0x1f);set1(a,(int)(a>>32)&(x1));fz=sx(a>>32);fv=0;Y[toy(t2)]=t1;}
L300:;{int t1=sx(a>>32);u32 t2=r0;r0=wrap(r0,1,0x1f);X[tox(t2)]=t1;}
{int t1=sx(a>>32);a=(i64)(t1)<<32;}
{r0=wrap(r0,1,0x1f);{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0){SPILL;S.call(r1,13);return;}
goto L310;
L310:;{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r0=wrap(r0,-1,0x1f);r4=wrap(r4,-1,0x1f);x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r0=wrap(r0,-1,0x1f);r4=wrap(r4,-1,0x1f);x0=t2;y0=t4;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=wrap(r0,-(int)n0,0x1f);b=(i64)(t2)<<32;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=wrap(r0,(int)n0,0x1f);y0=t2;}
{int t1=X[0xb];set1(a,(int)(a>>32)^(y0));fz=sx(a>>32);fv=0;x0=t1;}
{r3=modu(r3,-sx(n3),0x17);set1(b,(int)(b>>32)&(x0));fz=sx(b>>32);fv=0;}
{int t1=X[0xc];{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;y0=t1;}
{{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=713;}
{int t1=sx(r5);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;n5=(t1)&0xffffff;}
{int t1=sx(r3);{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r2=(t1)&0xffffff;}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=wrap(r,-0xd,0x1f);}X[tox(t2)]=t1;}
{int t1=sx(a>>32);r5=(t1)&0xffffff;}
{r3=modu(r3,sx(n3),0x17);}
{r2=agu(r2,sx(1),m2);}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=sx(b>>32);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x1=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;b=(i64)(t4)<<32;}
{int t1=x1;u32 t2=r4;int t3=lim(a);u32 t4=r2;r4=wrap(r4,1,0x1f);r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r2;r4=wrap(r4,1,0x1f);r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{int t1=X[atx(r5)];u32 t2=r2;int t3=Y[aty(t2)];r2=agu(r2,-sx(1),m2);x0=t1;b=(i64)(t3)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(1),m2);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{int t1=sx(n5);a=((i64)x1<<32);r5=(t1)&0xffffff;}
{int t1=sx(r4);r0=(t1)&0xffffff;}
{int t1=lim(b);{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;Y[toy(r2)]=t1;}
if(fz!=0){SPILL;S.call(r1,13);return;}
goto L2d4;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n2=n2;S.n3=n3;S.n4=n4;S.n5=n5;S.n7=n7;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n2=S.n2;n3=S.n3;n4=S.n4;n5=S.n5;n7=S.n7;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_305(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n2=S.n2;u32 n3=S.n3;u32 n4=S.n4;u32 n5=S.n5;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int spins=0;int*const X=S.X;int*const Y=S.Y;
goto L305;
L2d4:;if(++spins>64){SPILL;S.trap(0x2d4);S.call(r1,0);return;}{r4=(r4-1)&0xffffff;b=0;fz=fe=0;fv=0;}
{r4=(r4-1)&0xffffff;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4-n4)&0xffffff;x0=t2;}
{r3=(r3-n3)&0xffffff;set1(a,(int)(a>>32)^(x0));fz=sx(a>>32);fv=0;}
{int t1=x0;X[0xf]=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+1)&0xffffff;{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4-1)&0xffffff;{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r1=(t2)&0xffffff;}
{int t1=X[0xc];{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=t1;}
{int t1=y0;int t2=lim(b);u32 t3=r4;r4=(r4+n4)&0xffffff;{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t1)<<32;Y[toy(t3)]=t2;}
{r0=(r0-n0)&0xffffff;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0-1)&0xffffff;y0=t2;}
{int t1=sx(r5);n5=(t1)&0xffffff;}
{int t1=sx(a>>32);{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r5=(t1)&0xffffff;}
{int t1=X[0xe];a=(i64)(t1)<<32;}
{int t1=sx(r3);if(a>=b){b=a;fc=0;}else fc=1;r2=(t1)&0xffffff;}
{r3=(r3+n3)&0xffffff;}
{int t1=lim(b);y0=t1;}
{int t1=lim(b);u32 t2=r0;r0=(r0-1)&0xffffff;{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2+1)&0xffffff;x0=t2;}
{int t1=sx(b>>32);x1=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2+1)&0xffffff;x0=t2;a=(i64)(t4)<<32;}
{int t1=x1;u32 t2=r4;r4=(r4+1)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{int t1=X[atx(r5)];u32 t2=r2;int t3=Y[aty(t2)];r2=(r2-1)&0xffffff;x0=t1;b=(i64)(t3)<<32;}
{int t1=lim(a);u32 t2=r2;r2=(r2+1)&0xffffff;{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{a=((i64)x1<<32);x0=773;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r-0xe)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);r4=(r4+1)&0xffffff;{u64 q=((i64)y0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t2;Y[toy(r2)]=t3;}
{int t1=X[atx(r0)];x0=t1;}
{int t1=X[0xb];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t1;}
{int t1=sx(n5);r5=(t1)&0xffffff;}
{int t1=sx(a>>32);u32 t2=r0;r0=(r0+n0)&0xffffff;set1(a,(int)(a>>32)&(x1));fz=sx(a>>32);fv=0;Y[toy(t2)]=t1;}
{int t1=sx(a>>32);u32 t2=r0;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=sx(a>>32);a=(i64)(t1)<<32;}
{r0=(r0+1)&0xffffff;{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0){SPILL;S.call(r1,0);return;}
goto L310;
L305:;{u32 t1=r4;int t2=X[atx(t1)];int t3=Y[aty(r3)];r4=(r4+n4)&0xffffff;x1=t2;b=(i64)(t3)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r0=(r0+1)&0xffffff;x0=t2;y0=t4;}
{int t1=X[atx(r5)];int t2=Y[aty(r0)];fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;x0=t1;a=(i64)(t2)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=Y[aty(r3)];r4=(r4+1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{int t1=lim(b);u32 t2=r4;r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;X[tox(t2)]=t1;}
{int t1=X[atx(r0)];r1=(t1)&0xffffff;}
{int t1=lim(b);u32 t2=r7;int t3=lim(a);u32 t4=r0;r7=(r7+n7)&0xffffff;r0=(r0+1)&0xffffff;b=0;fz=fe=0;fv=0;X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+n0)&0xffffff;r5=(t2)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r3;r4=(r4+1)&0xffffff;r3=(r3+n3)&0xffffff;a=(i64)(t2)<<32;Y[toy(t4)]=t3;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=(r4+1)&0xffffff;r0=(r0+n0)&0xffffff;{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x0=t2;y0=t4;}
if(fz!=0){SPILL;S.call(r1,0);return;}
L310:;{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r0=(r0-1)&0xffffff;r4=(r4-1)&0xffffff;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r0=(r0-1)&0xffffff;r4=(r4-1)&0xffffff;x0=t2;y0=t4;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0-n0)&0xffffff;b=(i64)(t2)<<32;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+n0)&0xffffff;y0=t2;}
{int t1=X[0xb];set1(a,(int)(a>>32)^(y0));fz=sx(a>>32);fv=0;x0=t1;}
{r3=(r3-n3)&0xffffff;set1(b,(int)(b>>32)&(x0));fz=sx(b>>32);fv=0;}
{int t1=X[0xc];{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;y0=t1;}
{{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=713;}
{int t1=sx(r5);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;n5=(t1)&0xffffff;}
{int t1=sx(r3);{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r2=(t1)&0xffffff;}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=(r-0xd)&0xffffff;}X[tox(t2)]=t1;}
{int t1=sx(a>>32);r5=(t1)&0xffffff;}
{r3=(r3+n3)&0xffffff;}
{r2=(r2+1)&0xffffff;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2+1)&0xffffff;x0=t2;a=(i64)(t4)<<32;}
{int t1=sx(b>>32);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x1=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;x0=t2;b=(i64)(t4)<<32;}
{int t1=x1;u32 t2=r4;int t3=lim(a);u32 t4=r2;r4=(r4+1)&0xffffff;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;x0=t2;a=(i64)(t4)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r2;r4=(r4+1)&0xffffff;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{int t1=X[atx(r5)];u32 t2=r2;int t3=Y[aty(t2)];r2=(r2-1)&0xffffff;x0=t1;b=(i64)(t3)<<32;}
{int t1=lim(a);u32 t2=r2;r2=(r2+1)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{int t1=sx(n5);a=((i64)x1<<32);r5=(t1)&0xffffff;}
{int t1=sx(r4);r0=(t1)&0xffffff;}
{int t1=lim(b);{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;Y[toy(r2)]=t1;}
if(fz!=0){SPILL;S.call(r1,0);return;}
goto L2d4;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n2=n2;S.n3=n3;S.n4=n4;S.n5=n5;S.n7=n7;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n2=S.n2;n3=S.n3;n4=S.n4;n5=S.n5;n7=S.n7;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_305_1(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n2=S.n2;u32 n3=S.n3;u32 n4=S.n4;u32 n5=S.n5;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int spins=0;int*const X=S.X;int*const Y=S.Y;
goto L305;
L2d4:;if(++spins>64){SPILL;S.trap(0x2d4);S.call(r1,1);return;}{r4=(r4-1)&0xffffff;b=0;fz=fe=0;fv=0;}
{r4=(r4-1)&0xffffff;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4-n4)&0xffffff;x0=t2;}
{r3=(r3-n3)&0xffffff;set1(a,(int)(a>>32)^(x0));fz=sx(a>>32);fv=0;}
{int t1=x0;X[0xf]=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+1)&0xffffff;{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4-1)&0xffffff;{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r1=(t2)&0xffffff;}
{int t1=X[0xc];{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=t1;}
{int t1=y0;int t2=lim(b);u32 t3=r4;r4=(r4+n4)&0xffffff;{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t1)<<32;Y[toy(t3)]=t2;}
{r0=(r0-n0)&0xffffff;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0-1)&0xffffff;y0=t2;}
{int t1=sx(r5);n5=(t1)&0xffffff;}
{int t1=sx(a>>32);{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r5=(t1)&0xffffff;}
{int t1=X[0xe];a=(i64)(t1)<<32;}
{int t1=sx(r3);if(a>=b){b=a;fc=0;}else fc=1;r2=(t1)&0xffffff;}
{r3=(r3+n3)&0xffffff;}
{int t1=lim(b);y0=t1;}
{int t1=lim(b);u32 t2=r0;r0=(r0-1)&0xffffff;{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r2;int t2=X[atx(t1)];r2=agu(r2,sx(1),m2);x0=t2;}
{int t1=sx(b>>32);x1=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=x1;u32 t2=r4;r4=(r4+1)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{int t1=X[atx(r5)];u32 t2=r2;int t3=Y[aty(t2)];r2=agu(r2,-sx(1),m2);x0=t1;b=(i64)(t3)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(1),m2);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{a=((i64)x1<<32);x0=773;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r-0xe)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);r4=(r4+1)&0xffffff;{u64 q=((i64)y0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t2;Y[toy(r2)]=t3;}
{int t1=X[atx(r0)];x0=t1;}
{int t1=X[0xb];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t1;}
{int t1=sx(n5);r5=(t1)&0xffffff;}
{int t1=sx(a>>32);u32 t2=r0;r0=(r0+n0)&0xffffff;set1(a,(int)(a>>32)&(x1));fz=sx(a>>32);fv=0;Y[toy(t2)]=t1;}
{int t1=sx(a>>32);u32 t2=r0;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=sx(a>>32);a=(i64)(t1)<<32;}
{r0=(r0+1)&0xffffff;{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0){SPILL;S.call(r1,1);return;}
goto L310;
L305:;{u32 t1=r4;int t2=X[atx(t1)];int t3=Y[aty(r3)];r4=(r4+n4)&0xffffff;x1=t2;b=(i64)(t3)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r0=(r0+1)&0xffffff;x0=t2;y0=t4;}
{int t1=X[atx(r5)];int t2=Y[aty(r0)];fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;x0=t1;a=(i64)(t2)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=Y[aty(r3)];r4=(r4+1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{int t1=lim(b);u32 t2=r4;r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;X[tox(t2)]=t1;}
{int t1=X[atx(r0)];r1=(t1)&0xffffff;}
{int t1=lim(b);u32 t2=r7;int t3=lim(a);u32 t4=r0;r7=(r7+n7)&0xffffff;r0=(r0+1)&0xffffff;b=0;fz=fe=0;fv=0;X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+n0)&0xffffff;r5=(t2)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r3;r4=(r4+1)&0xffffff;r3=(r3+n3)&0xffffff;a=(i64)(t2)<<32;Y[toy(t4)]=t3;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=(r4+1)&0xffffff;r0=(r0+n0)&0xffffff;{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x0=t2;y0=t4;}
if(fz!=0){SPILL;S.call(r1,1);return;}
L310:;{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r0=(r0-1)&0xffffff;r4=(r4-1)&0xffffff;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r0=(r0-1)&0xffffff;r4=(r4-1)&0xffffff;x0=t2;y0=t4;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0-n0)&0xffffff;b=(i64)(t2)<<32;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+n0)&0xffffff;y0=t2;}
{int t1=X[0xb];set1(a,(int)(a>>32)^(y0));fz=sx(a>>32);fv=0;x0=t1;}
{r3=(r3-n3)&0xffffff;set1(b,(int)(b>>32)&(x0));fz=sx(b>>32);fv=0;}
{int t1=X[0xc];{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;y0=t1;}
{{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=713;}
{int t1=sx(r5);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;n5=(t1)&0xffffff;}
{int t1=sx(r3);{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r2=(t1)&0xffffff;}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=(r-0xd)&0xffffff;}X[tox(t2)]=t1;}
{int t1=sx(a>>32);r5=(t1)&0xffffff;}
{r3=(r3+n3)&0xffffff;}
{r2=agu(r2,sx(1),m2);}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=sx(b>>32);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x1=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;b=(i64)(t4)<<32;}
{int t1=x1;u32 t2=r4;int t3=lim(a);u32 t4=r2;r4=(r4+1)&0xffffff;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r2;r4=(r4+1)&0xffffff;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{int t1=X[atx(r5)];u32 t2=r2;int t3=Y[aty(t2)];r2=agu(r2,-sx(1),m2);x0=t1;b=(i64)(t3)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(1),m2);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{int t1=sx(n5);a=((i64)x1<<32);r5=(t1)&0xffffff;}
{int t1=sx(r4);r0=(t1)&0xffffff;}
{int t1=lim(b);{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;Y[toy(r2)]=t1;}
if(fz!=0){SPILL;S.call(r1,1);return;}
goto L2d4;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n2=n2;S.n3=n3;S.n4=n4;S.n5=n5;S.n7=n7;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n2=S.n2;n3=S.n3;n4=S.n4;n5=S.n5;n7=S.n7;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_305_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n2=S.n2;u32 n3=S.n3;u32 n4=S.n4;u32 n5=S.n5;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int spins=0;int*const X=S.X;int*const Y=S.Y;
goto L305;
L2d4:;if(++spins>64){SPILL;S.trap(0x2d4);S.call(r1,2);return;}{r4=modu(r4,-sx(1),0x17);b=0;fz=fe=0;fv=0;}
{r4=modu(r4,-sx(1),0x17);}
{u32 t1=r4;int t2=Y[aty(t1)];r4=modu(r4,-sx(n4),0x17);x0=t2;}
{r3=wrap(r3,-(int)n3,0xf);set1(a,(int)(a>>32)^(x0));fz=sx(a>>32);fv=0;}
{int t1=x0;X[0xf]=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=modu(r4,sx(1),0x17);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];r4=modu(r4,-sx(1),0x17);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r1=(t2)&0xffffff;}
{int t1=X[0xc];{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=t1;}
{int t1=y0;int t2=lim(b);u32 t3=r4;r4=modu(r4,sx(n4),0x17);{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t1)<<32;Y[toy(t3)]=t2;}
{r0=modu(r0,-sx(n0),0x17);}
{u32 t1=r0;int t2=Y[aty(t1)];r0=modu(r0,-sx(1),0x17);y0=t2;}
{int t1=sx(r5);n5=(t1)&0xffffff;}
{int t1=sx(a>>32);{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r5=(t1)&0xffffff;}
{int t1=X[0xe];a=(i64)(t1)<<32;}
{int t1=sx(r3);if(a>=b){b=a;fc=0;}else fc=1;r2=(t1)&0xffffff;}
{r3=wrap(r3,(int)n3,0xf);}
{int t1=lim(b);y0=t1;}
{int t1=lim(b);u32 t2=r0;r0=modu(r0,-sx(1),0x17);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r2;int t2=X[atx(t1)];r2=wrap(r2,1,0x7);x0=t2;}
{int t1=sx(b>>32);x1=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,1,0x7);x0=t2;a=(i64)(t4)<<32;}
{int t1=x1;u32 t2=r4;r4=modu(r4,sx(1),0x17);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{int t1=X[atx(r5)];u32 t2=r2;int t3=Y[aty(t2)];r2=wrap(r2,-1,0x7);x0=t1;b=(i64)(t3)<<32;}
{int t1=lim(a);u32 t2=r2;r2=wrap(r2,1,0x7);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{a=((i64)x1<<32);x0=773;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=modu(r,-sx(0xe),0x17);}X[tox(t2)]=t1;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);r4=modu(r4,sx(1),0x17);{u64 q=((i64)y0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t2;Y[toy(r2)]=t3;}
{int t1=X[atx(r0)];x0=t1;}
{int t1=X[0xb];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t1;}
{int t1=sx(n5);r5=(t1)&0xffffff;}
{int t1=sx(a>>32);u32 t2=r0;r0=modu(r0,sx(n0),0x17);set1(a,(int)(a>>32)&(x1));fz=sx(a>>32);fv=0;Y[toy(t2)]=t1;}
{int t1=sx(a>>32);u32 t2=r0;r0=modu(r0,sx(1),0x17);X[tox(t2)]=t1;}
{int t1=sx(a>>32);a=(i64)(t1)<<32;}
{r0=modu(r0,sx(1),0x17);{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0){SPILL;S.call(r1,2);return;}
goto L310;
L305:;{u32 t1=r4;int t2=X[atx(t1)];int t3=Y[aty(r3)];r4=modu(r4,sx(n4),0x17);x1=t2;b=(i64)(t3)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=modu(r4,-sx(1),0x17);r0=modu(r0,sx(1),0x17);x0=t2;y0=t4;}
{int t1=X[atx(r5)];int t2=Y[aty(r0)];fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;x0=t1;a=(i64)(t2)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=Y[aty(r3)];r4=modu(r4,sx(1),0x17);fv=__builtin_sub_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{int t1=lim(b);u32 t2=r4;r4=modu(r4,sx(1),0x17);fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;X[tox(t2)]=t1;}
{int t1=X[atx(r0)];r1=(t1)&0xffffff;}
{int t1=lim(b);u32 t2=r7;int t3=lim(a);u32 t4=r0;r7=wrap(r7,(int)n7,0x1f);r0=modu(r0,sx(1),0x17);b=0;fz=fe=0;fv=0;X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=modu(r0,sx(n0),0x17);r5=(t2)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r3;r4=modu(r4,sx(1),0x17);r3=wrap(r3,(int)n3,0xf);a=(i64)(t2)<<32;Y[toy(t4)]=t3;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=modu(r4,sx(1),0x17);r0=modu(r0,sx(n0),0x17);{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x0=t2;y0=t4;}
if(fz!=0){SPILL;S.call(r1,2);return;}
L310:;{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r0=modu(r0,-sx(1),0x17);r4=modu(r4,-sx(1),0x17);x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r0=modu(r0,-sx(1),0x17);r4=modu(r4,-sx(1),0x17);x0=t2;y0=t4;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=modu(r0,-sx(n0),0x17);b=(i64)(t2)<<32;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=modu(r0,sx(n0),0x17);y0=t2;}
{int t1=X[0xb];set1(a,(int)(a>>32)^(y0));fz=sx(a>>32);fv=0;x0=t1;}
{r3=wrap(r3,-(int)n3,0xf);set1(b,(int)(b>>32)&(x0));fz=sx(b>>32);fv=0;}
{int t1=X[0xc];{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;y0=t1;}
{{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=713;}
{int t1=sx(r5);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;n5=(t1)&0xffffff;}
{int t1=sx(r3);{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r2=(t1)&0xffffff;}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=modu(r,-sx(0xd),0x17);}X[tox(t2)]=t1;}
{int t1=sx(a>>32);r5=(t1)&0xffffff;}
{r3=wrap(r3,(int)n3,0xf);}
{r2=wrap(r2,1,0x7);}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,1,0x7);x0=t2;a=(i64)(t4)<<32;}
{int t1=sx(b>>32);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x1=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);x0=t2;b=(i64)(t4)<<32;}
{int t1=x1;u32 t2=r4;int t3=lim(a);u32 t4=r2;r4=modu(r4,sx(1),0x17);r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);x0=t2;a=(i64)(t4)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r2;r4=modu(r4,sx(1),0x17);r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{int t1=X[atx(r5)];u32 t2=r2;int t3=Y[aty(t2)];r2=wrap(r2,-1,0x7);x0=t1;b=(i64)(t3)<<32;}
{int t1=lim(a);u32 t2=r2;r2=wrap(r2,1,0x7);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{int t1=sx(n5);a=((i64)x1<<32);r5=(t1)&0xffffff;}
{int t1=sx(r4);r0=(t1)&0xffffff;}
{int t1=lim(b);{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;Y[toy(r2)]=t1;}
if(fz!=0){SPILL;S.call(r1,2);return;}
goto L2d4;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n2=n2;S.n3=n3;S.n4=n4;S.n5=n5;S.n7=n7;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n2=S.n2;n3=S.n3;n4=S.n4;n5=S.n5;n7=S.n7;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_305_3(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n2=S.n2;u32 n3=S.n3;u32 n4=S.n4;u32 n5=S.n5;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int spins=0;int*const X=S.X;int*const Y=S.Y;
goto L305;
L2d4:;if(++spins>64){SPILL;S.trap(0x2d4);S.call(r1,3);return;}{r4=(r4-1)&0xffffff;b=0;fz=fe=0;fv=0;}
{r4=(r4-1)&0xffffff;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4-n4)&0xffffff;x0=t2;}
{r3=wrap(r3,-(int)n3,0xf);set1(a,(int)(a>>32)^(x0));fz=sx(a>>32);fv=0;}
{int t1=x0;X[0xf]=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+1)&0xffffff;{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4-1)&0xffffff;{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r1=(t2)&0xffffff;}
{int t1=X[0xc];{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=t1;}
{int t1=y0;int t2=lim(b);u32 t3=r4;r4=(r4+n4)&0xffffff;{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t1)<<32;Y[toy(t3)]=t2;}
{r0=(r0-n0)&0xffffff;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0-1)&0xffffff;y0=t2;}
{int t1=sx(r5);n5=(t1)&0xffffff;}
{int t1=sx(a>>32);{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r5=(t1)&0xffffff;}
{int t1=X[0xe];a=(i64)(t1)<<32;}
{int t1=sx(r3);if(a>=b){b=a;fc=0;}else fc=1;r2=(t1)&0xffffff;}
{r3=wrap(r3,(int)n3,0xf);}
{int t1=lim(b);y0=t1;}
{int t1=lim(b);u32 t2=r0;r0=(r0-1)&0xffffff;{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2+1)&0xffffff;x0=t2;}
{int t1=sx(b>>32);x1=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2+1)&0xffffff;x0=t2;a=(i64)(t4)<<32;}
{int t1=x1;u32 t2=r4;r4=(r4+1)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{int t1=X[atx(r5)];u32 t2=r2;int t3=Y[aty(t2)];r2=(r2-1)&0xffffff;x0=t1;b=(i64)(t3)<<32;}
{int t1=lim(a);u32 t2=r2;r2=(r2+1)&0xffffff;{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{a=((i64)x1<<32);x0=773;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r-0xe)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);r4=(r4+1)&0xffffff;{u64 q=((i64)y0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t2;Y[toy(r2)]=t3;}
{int t1=X[atx(r0)];x0=t1;}
{int t1=X[0xb];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t1;}
{int t1=sx(n5);r5=(t1)&0xffffff;}
{int t1=sx(a>>32);u32 t2=r0;r0=(r0+n0)&0xffffff;set1(a,(int)(a>>32)&(x1));fz=sx(a>>32);fv=0;Y[toy(t2)]=t1;}
{int t1=sx(a>>32);u32 t2=r0;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=sx(a>>32);a=(i64)(t1)<<32;}
{r0=(r0+1)&0xffffff;{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0){SPILL;S.call(r1,3);return;}
goto L310;
L305:;{u32 t1=r4;int t2=X[atx(t1)];int t3=Y[aty(r3)];r4=(r4+n4)&0xffffff;x1=t2;b=(i64)(t3)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r0=(r0+1)&0xffffff;x0=t2;y0=t4;}
{int t1=X[atx(r5)];int t2=Y[aty(r0)];fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;x0=t1;a=(i64)(t2)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=Y[aty(r3)];r4=(r4+1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{int t1=lim(b);u32 t2=r4;r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;X[tox(t2)]=t1;}
{int t1=X[atx(r0)];r1=(t1)&0xffffff;}
{int t1=lim(b);u32 t2=r7;int t3=lim(a);u32 t4=r0;r7=(r7+n7)&0xffffff;r0=(r0+1)&0xffffff;b=0;fz=fe=0;fv=0;X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+n0)&0xffffff;r5=(t2)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r3;r4=(r4+1)&0xffffff;r3=wrap(r3,(int)n3,0xf);a=(i64)(t2)<<32;Y[toy(t4)]=t3;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=(r4+1)&0xffffff;r0=(r0+n0)&0xffffff;{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x0=t2;y0=t4;}
if(fz!=0){SPILL;S.call(r1,3);return;}
L310:;{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r0=(r0-1)&0xffffff;r4=(r4-1)&0xffffff;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r0=(r0-1)&0xffffff;r4=(r4-1)&0xffffff;x0=t2;y0=t4;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0-n0)&0xffffff;b=(i64)(t2)<<32;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+n0)&0xffffff;y0=t2;}
{int t1=X[0xb];set1(a,(int)(a>>32)^(y0));fz=sx(a>>32);fv=0;x0=t1;}
{r3=wrap(r3,-(int)n3,0xf);set1(b,(int)(b>>32)&(x0));fz=sx(b>>32);fv=0;}
{int t1=X[0xc];{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;y0=t1;}
{{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=713;}
{int t1=sx(r5);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;n5=(t1)&0xffffff;}
{int t1=sx(r3);{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r2=(t1)&0xffffff;}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=(r-0xd)&0xffffff;}X[tox(t2)]=t1;}
{int t1=sx(a>>32);r5=(t1)&0xffffff;}
{r3=wrap(r3,(int)n3,0xf);}
{r2=(r2+1)&0xffffff;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2+1)&0xffffff;x0=t2;a=(i64)(t4)<<32;}
{int t1=sx(b>>32);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x1=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;x0=t2;b=(i64)(t4)<<32;}
{int t1=x1;u32 t2=r4;int t3=lim(a);u32 t4=r2;r4=(r4+1)&0xffffff;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;x0=t2;a=(i64)(t4)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r2;r4=(r4+1)&0xffffff;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{int t1=X[atx(r5)];u32 t2=r2;int t3=Y[aty(t2)];r2=(r2-1)&0xffffff;x0=t1;b=(i64)(t3)<<32;}
{int t1=lim(a);u32 t2=r2;r2=(r2+1)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{int t1=sx(n5);a=((i64)x1<<32);r5=(t1)&0xffffff;}
{int t1=sx(r4);r0=(t1)&0xffffff;}
{int t1=lim(b);{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;Y[toy(r2)]=t1;}
if(fz!=0){SPILL;S.call(r1,3);return;}
goto L2d4;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n2=n2;S.n3=n3;S.n4=n4;S.n5=n5;S.n7=n7;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n2=S.n2;n3=S.n3;n4=S.n4;n5=S.n5;n7=S.n7;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_305_4(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n2=S.n2;u32 n3=S.n3;u32 n4=S.n4;u32 n5=S.n5;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int spins=0;int*const X=S.X;int*const Y=S.Y;
goto L305;
L2d4:;if(++spins>64){SPILL;S.trap(0x2d4);S.call(r1,4);return;}{r4=wrap(r4,-1,0x1f);b=0;fz=fe=0;fv=0;}
{r4=wrap(r4,-1,0x1f);}
{u32 t1=r4;int t2=Y[aty(t1)];r4=wrap(r4,-(int)n4,0x1f);x0=t2;}
{r3=modu(r3,-sx(n3),0x17);set1(a,(int)(a>>32)^(x0));fz=sx(a>>32);fv=0;}
{int t1=x0;X[0xf]=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=wrap(r4,1,0x1f);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];r4=wrap(r4,-1,0x1f);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r1=(t2)&0xffffff;}
{int t1=X[0xc];{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=t1;}
{int t1=y0;int t2=lim(b);u32 t3=r4;r4=wrap(r4,(int)n4,0x1f);{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t1)<<32;Y[toy(t3)]=t2;}
{r0=wrap(r0,-(int)n0,0x1f);}
{u32 t1=r0;int t2=Y[aty(t1)];r0=wrap(r0,-1,0x1f);y0=t2;}
{int t1=sx(r5);n5=(t1)&0xffffff;}
{int t1=sx(a>>32);{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r5=(t1)&0xffffff;}
{int t1=X[0xe];a=(i64)(t1)<<32;}
{int t1=sx(r3);if(a>=b){b=a;fc=0;}else fc=1;r2=(t1)&0xffffff;}
{r3=modu(r3,sx(n3),0x17);}
{int t1=lim(b);y0=t1;}
{int t1=lim(b);u32 t2=r0;r0=wrap(r0,-1,0x1f);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r2;int t2=X[atx(t1)];r2=wrap(r2,1,0x7);x0=t2;}
{int t1=sx(b>>32);x1=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,1,0x7);x0=t2;a=(i64)(t4)<<32;}
{int t1=x1;u32 t2=r4;r4=wrap(r4,1,0x1f);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{int t1=X[atx(r5)];u32 t2=r2;int t3=Y[aty(t2)];r2=wrap(r2,-1,0x7);x0=t1;b=(i64)(t3)<<32;}
{int t1=lim(a);u32 t2=r2;r2=wrap(r2,1,0x7);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{a=((i64)x1<<32);x0=773;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=wrap(r,-0xe,0x1f);}X[tox(t2)]=t1;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);r4=wrap(r4,1,0x1f);{u64 q=((i64)y0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t2;Y[toy(r2)]=t3;}
{int t1=X[atx(r0)];x0=t1;}
{int t1=X[0xb];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t1;}
{int t1=sx(n5);r5=(t1)&0xffffff;}
{int t1=sx(a>>32);u32 t2=r0;r0=wrap(r0,(int)n0,0x1f);set1(a,(int)(a>>32)&(x1));fz=sx(a>>32);fv=0;Y[toy(t2)]=t1;}
{int t1=sx(a>>32);u32 t2=r0;r0=wrap(r0,1,0x1f);X[tox(t2)]=t1;}
{int t1=sx(a>>32);a=(i64)(t1)<<32;}
{r0=wrap(r0,1,0x1f);{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0){SPILL;S.call(r1,4);return;}
goto L310;
L305:;{u32 t1=r4;int t2=X[atx(t1)];int t3=Y[aty(r3)];r4=wrap(r4,(int)n4,0x1f);x1=t2;b=(i64)(t3)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=wrap(r4,-1,0x1f);r0=wrap(r0,1,0x1f);x0=t2;y0=t4;}
{int t1=X[atx(r5)];int t2=Y[aty(r0)];fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;x0=t1;a=(i64)(t2)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=Y[aty(r3)];r4=wrap(r4,1,0x1f);fv=__builtin_sub_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{int t1=lim(b);u32 t2=r4;r4=wrap(r4,1,0x1f);fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;X[tox(t2)]=t1;}
{int t1=X[atx(r0)];r1=(t1)&0xffffff;}
{int t1=lim(b);u32 t2=r7;int t3=lim(a);u32 t4=r0;r7=modu(r7,sx(n7),0x2f);r0=wrap(r0,1,0x1f);b=0;fz=fe=0;fv=0;X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=wrap(r0,(int)n0,0x1f);r5=(t2)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r3;r4=wrap(r4,1,0x1f);r3=modu(r3,sx(n3),0x17);a=(i64)(t2)<<32;Y[toy(t4)]=t3;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=wrap(r4,1,0x1f);r0=wrap(r0,(int)n0,0x1f);{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x0=t2;y0=t4;}
if(fz!=0){SPILL;S.call(r1,4);return;}
L310:;{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r0=wrap(r0,-1,0x1f);r4=wrap(r4,-1,0x1f);x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r0=wrap(r0,-1,0x1f);r4=wrap(r4,-1,0x1f);x0=t2;y0=t4;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=wrap(r0,-(int)n0,0x1f);b=(i64)(t2)<<32;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=wrap(r0,(int)n0,0x1f);y0=t2;}
{int t1=X[0xb];set1(a,(int)(a>>32)^(y0));fz=sx(a>>32);fv=0;x0=t1;}
{r3=modu(r3,-sx(n3),0x17);set1(b,(int)(b>>32)&(x0));fz=sx(b>>32);fv=0;}
{int t1=X[0xc];{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;y0=t1;}
{{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=713;}
{int t1=sx(r5);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;n5=(t1)&0xffffff;}
{int t1=sx(r3);{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r2=(t1)&0xffffff;}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=wrap(r,-0xd,0x1f);}X[tox(t2)]=t1;}
{int t1=sx(a>>32);r5=(t1)&0xffffff;}
{r3=modu(r3,sx(n3),0x17);}
{r2=wrap(r2,1,0x7);}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,1,0x7);x0=t2;a=(i64)(t4)<<32;}
{int t1=sx(b>>32);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x1=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);x0=t2;b=(i64)(t4)<<32;}
{int t1=x1;u32 t2=r4;int t3=lim(a);u32 t4=r2;r4=wrap(r4,1,0x1f);r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);x0=t2;a=(i64)(t4)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r2;r4=wrap(r4,1,0x1f);r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{int t1=X[atx(r5)];u32 t2=r2;int t3=Y[aty(t2)];r2=wrap(r2,-1,0x7);x0=t1;b=(i64)(t3)<<32;}
{int t1=lim(a);u32 t2=r2;r2=wrap(r2,1,0x7);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{int t1=sx(n5);a=((i64)x1<<32);r5=(t1)&0xffffff;}
{int t1=sx(r4);r0=(t1)&0xffffff;}
{int t1=lim(b);{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;Y[toy(r2)]=t1;}
if(fz!=0){SPILL;S.call(r1,4);return;}
goto L2d4;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n2=n2;S.n3=n3;S.n4=n4;S.n5=n5;S.n7=n7;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n2=S.n2;n3=S.n3;n4=S.n4;n5=S.n5;n7=S.n7;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_305_5(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n2=S.n2;u32 n3=S.n3;u32 n4=S.n4;u32 n5=S.n5;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int spins=0;int*const X=S.X;int*const Y=S.Y;
goto L305;
L2d4:;if(++spins>64){SPILL;S.trap(0x2d4);S.call(r1,5);return;}{r4=(r4-1)&0xffffff;b=0;fz=fe=0;fv=0;}
{r4=(r4-1)&0xffffff;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4-n4)&0xffffff;x0=t2;}
{r3=modu(r3,-sx(n3),0x17);set1(a,(int)(a>>32)^(x0));fz=sx(a>>32);fv=0;}
{int t1=x0;X[0xf]=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+1)&0xffffff;{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4-1)&0xffffff;{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r1=(t2)&0xffffff;}
{int t1=X[0xc];{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=t1;}
{int t1=y0;int t2=lim(b);u32 t3=r4;r4=(r4+n4)&0xffffff;{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t1)<<32;Y[toy(t3)]=t2;}
{r0=(r0-n0)&0xffffff;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0-1)&0xffffff;y0=t2;}
{int t1=sx(r5);n5=(t1)&0xffffff;}
{int t1=sx(a>>32);{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r5=(t1)&0xffffff;}
{int t1=X[0xe];a=(i64)(t1)<<32;}
{int t1=sx(r3);if(a>=b){b=a;fc=0;}else fc=1;r2=(t1)&0xffffff;}
{r3=modu(r3,sx(n3),0x17);}
{int t1=lim(b);y0=t1;}
{int t1=lim(b);u32 t2=r0;r0=(r0-1)&0xffffff;{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2+1)&0xffffff;x0=t2;}
{int t1=sx(b>>32);x1=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2+1)&0xffffff;x0=t2;a=(i64)(t4)<<32;}
{int t1=x1;u32 t2=r4;r4=(r4+1)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{int t1=X[atx(r5)];u32 t2=r2;int t3=Y[aty(t2)];r2=(r2-1)&0xffffff;x0=t1;b=(i64)(t3)<<32;}
{int t1=lim(a);u32 t2=r2;r2=(r2+1)&0xffffff;{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{a=((i64)x1<<32);x0=773;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r-0xe)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);r4=(r4+1)&0xffffff;{u64 q=((i64)y0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t2;Y[toy(r2)]=t3;}
{int t1=X[atx(r0)];x0=t1;}
{int t1=X[0xb];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t1;}
{int t1=sx(n5);r5=(t1)&0xffffff;}
{int t1=sx(a>>32);u32 t2=r0;r0=(r0+n0)&0xffffff;set1(a,(int)(a>>32)&(x1));fz=sx(a>>32);fv=0;Y[toy(t2)]=t1;}
{int t1=sx(a>>32);u32 t2=r0;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=sx(a>>32);a=(i64)(t1)<<32;}
{r0=(r0+1)&0xffffff;{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0){SPILL;S.call(r1,5);return;}
goto L310;
L305:;{u32 t1=r4;int t2=X[atx(t1)];int t3=Y[aty(r3)];r4=(r4+n4)&0xffffff;x1=t2;b=(i64)(t3)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r0=(r0+1)&0xffffff;x0=t2;y0=t4;}
{int t1=X[atx(r5)];int t2=Y[aty(r0)];fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;x0=t1;a=(i64)(t2)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=Y[aty(r3)];r4=(r4+1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{int t1=lim(b);u32 t2=r4;r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;X[tox(t2)]=t1;}
{int t1=X[atx(r0)];r1=(t1)&0xffffff;}
{int t1=lim(b);u32 t2=r7;int t3=lim(a);u32 t4=r0;r7=(r7+n7)&0xffffff;r0=(r0+1)&0xffffff;b=0;fz=fe=0;fv=0;X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+n0)&0xffffff;r5=(t2)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r3;r4=(r4+1)&0xffffff;r3=modu(r3,sx(n3),0x17);a=(i64)(t2)<<32;Y[toy(t4)]=t3;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=(r4+1)&0xffffff;r0=(r0+n0)&0xffffff;{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x0=t2;y0=t4;}
if(fz!=0){SPILL;S.call(r1,5);return;}
L310:;{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r0=(r0-1)&0xffffff;r4=(r4-1)&0xffffff;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r0=(r0-1)&0xffffff;r4=(r4-1)&0xffffff;x0=t2;y0=t4;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0-n0)&0xffffff;b=(i64)(t2)<<32;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+n0)&0xffffff;y0=t2;}
{int t1=X[0xb];set1(a,(int)(a>>32)^(y0));fz=sx(a>>32);fv=0;x0=t1;}
{r3=modu(r3,-sx(n3),0x17);set1(b,(int)(b>>32)&(x0));fz=sx(b>>32);fv=0;}
{int t1=X[0xc];{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;y0=t1;}
{{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=713;}
{int t1=sx(r5);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;n5=(t1)&0xffffff;}
{int t1=sx(r3);{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r2=(t1)&0xffffff;}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=(r-0xd)&0xffffff;}X[tox(t2)]=t1;}
{int t1=sx(a>>32);r5=(t1)&0xffffff;}
{r3=modu(r3,sx(n3),0x17);}
{r2=(r2+1)&0xffffff;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2+1)&0xffffff;x0=t2;a=(i64)(t4)<<32;}
{int t1=sx(b>>32);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x1=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;x0=t2;b=(i64)(t4)<<32;}
{int t1=x1;u32 t2=r4;int t3=lim(a);u32 t4=r2;r4=(r4+1)&0xffffff;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;x0=t2;a=(i64)(t4)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r2;r4=(r4+1)&0xffffff;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=(r2-1)&0xffffff;x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{int t1=X[atx(r5)];u32 t2=r2;int t3=Y[aty(t2)];r2=(r2-1)&0xffffff;x0=t1;b=(i64)(t3)<<32;}
{int t1=lim(a);u32 t2=r2;r2=(r2+1)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{int t1=sx(n5);a=((i64)x1<<32);r5=(t1)&0xffffff;}
{int t1=sx(r4);r0=(t1)&0xffffff;}
{int t1=lim(b);{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;Y[toy(r2)]=t1;}
if(fz!=0){SPILL;S.call(r1,5);return;}
goto L2d4;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n2=n2;S.n3=n3;S.n4=n4;S.n5=n5;S.n7=n7;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n2=S.n2;n3=S.n3;n4=S.n4;n5=S.n5;n7=S.n7;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_305_6(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n2=S.n2;u32 n3=S.n3;u32 n4=S.n4;u32 n5=S.n5;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int spins=0;int*const X=S.X;int*const Y=S.Y;
goto L305;
L2d4:;if(++spins>64){SPILL;S.trap(0x2d4);S.call(r1,6);return;}{r4=wrap(r4,-1,0xf);b=0;fz=fe=0;fv=0;}
{r4=wrap(r4,-1,0xf);}
{u32 t1=r4;int t2=Y[aty(t1)];r4=wrap(r4,-(int)n4,0xf);x0=t2;}
{r3=wrap(r3,-(int)n3,0x7);set1(a,(int)(a>>32)^(x0));fz=sx(a>>32);fv=0;}
{int t1=x0;X[0xf]=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=wrap(r4,1,0xf);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];r4=wrap(r4,-1,0xf);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r1=(t2)&0xffffff;}
{int t1=X[0xc];{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=t1;}
{int t1=y0;int t2=lim(b);u32 t3=r4;r4=wrap(r4,(int)n4,0xf);{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t1)<<32;Y[toy(t3)]=t2;}
{r0=wrap(r0,-(int)n0,0xf);}
{u32 t1=r0;int t2=Y[aty(t1)];r0=wrap(r0,-1,0xf);y0=t2;}
{int t1=sx(r5);n5=(t1)&0xffffff;}
{int t1=sx(a>>32);{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r5=(t1)&0xffffff;}
{int t1=X[0xe];a=(i64)(t1)<<32;}
{int t1=sx(r3);if(a>=b){b=a;fc=0;}else fc=1;r2=(t1)&0xffffff;}
{r3=wrap(r3,(int)n3,0x7);}
{int t1=lim(b);y0=t1;}
{int t1=lim(b);u32 t2=r0;r0=wrap(r0,-1,0xf);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r2;int t2=X[atx(t1)];r2=wrap(r2,1,0x7);x0=t2;}
{int t1=sx(b>>32);x1=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,1,0x7);x0=t2;a=(i64)(t4)<<32;}
{int t1=x1;u32 t2=r4;r4=wrap(r4,1,0xf);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{int t1=X[atx(r5)];u32 t2=r2;int t3=Y[aty(t2)];r2=wrap(r2,-1,0x7);x0=t1;b=(i64)(t3)<<32;}
{int t1=lim(a);u32 t2=r2;r2=wrap(r2,1,0x7);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{a=((i64)x1<<32);x0=773;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=wrap(r,-0xe,0xf);}X[tox(t2)]=t1;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);r4=wrap(r4,1,0xf);{u64 q=((i64)y0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t2;Y[toy(r2)]=t3;}
{int t1=X[atx(r0)];x0=t1;}
{int t1=X[0xb];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t1;}
{int t1=sx(n5);r5=(t1)&0xffffff;}
{int t1=sx(a>>32);u32 t2=r0;r0=wrap(r0,(int)n0,0xf);set1(a,(int)(a>>32)&(x1));fz=sx(a>>32);fv=0;Y[toy(t2)]=t1;}
{int t1=sx(a>>32);u32 t2=r0;r0=wrap(r0,1,0xf);X[tox(t2)]=t1;}
{int t1=sx(a>>32);a=(i64)(t1)<<32;}
{r0=wrap(r0,1,0xf);{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0){SPILL;S.call(r1,6);return;}
goto L310;
L305:;{u32 t1=r4;int t2=X[atx(t1)];int t3=Y[aty(r3)];r4=wrap(r4,(int)n4,0xf);x1=t2;b=(i64)(t3)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=wrap(r4,-1,0xf);r0=wrap(r0,1,0xf);x0=t2;y0=t4;}
{int t1=X[atx(r5)];int t2=Y[aty(r0)];fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;x0=t1;a=(i64)(t2)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=Y[aty(r3)];r4=wrap(r4,1,0xf);fv=__builtin_sub_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{int t1=lim(b);u32 t2=r4;r4=wrap(r4,1,0xf);fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;X[tox(t2)]=t1;}
{int t1=X[atx(r0)];r1=(t1)&0xffffff;}
{int t1=lim(b);u32 t2=r7;int t3=lim(a);u32 t4=r0;r7=(r7+n7)&0xffffff;r0=wrap(r0,1,0xf);b=0;fz=fe=0;fv=0;X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=wrap(r0,(int)n0,0xf);r5=(t2)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r3;r4=wrap(r4,1,0xf);r3=wrap(r3,(int)n3,0x7);a=(i64)(t2)<<32;Y[toy(t4)]=t3;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=wrap(r4,1,0xf);r0=wrap(r0,(int)n0,0xf);{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x0=t2;y0=t4;}
if(fz!=0){SPILL;S.call(r1,6);return;}
L310:;{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r0=wrap(r0,-1,0xf);r4=wrap(r4,-1,0xf);x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r0=wrap(r0,-1,0xf);r4=wrap(r4,-1,0xf);x0=t2;y0=t4;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=wrap(r0,-(int)n0,0xf);b=(i64)(t2)<<32;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=wrap(r0,(int)n0,0xf);y0=t2;}
{int t1=X[0xb];set1(a,(int)(a>>32)^(y0));fz=sx(a>>32);fv=0;x0=t1;}
{r3=wrap(r3,-(int)n3,0x7);set1(b,(int)(b>>32)&(x0));fz=sx(b>>32);fv=0;}
{int t1=X[0xc];{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;y0=t1;}
{{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=713;}
{int t1=sx(r5);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;n5=(t1)&0xffffff;}
{int t1=sx(r3);{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r2=(t1)&0xffffff;}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=wrap(r,-0xd,0xf);}X[tox(t2)]=t1;}
{int t1=sx(a>>32);r5=(t1)&0xffffff;}
{r3=wrap(r3,(int)n3,0x7);}
{r2=wrap(r2,1,0x7);}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,1,0x7);x0=t2;a=(i64)(t4)<<32;}
{int t1=sx(b>>32);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x1=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);x0=t2;b=(i64)(t4)<<32;}
{int t1=x1;u32 t2=r4;int t3=lim(a);u32 t4=r2;r4=wrap(r4,1,0xf);r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);x0=t2;a=(i64)(t4)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r2;r4=wrap(r4,1,0xf);r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=wrap(r2,-1,0x7);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=wrap(r2,(int)n2,0x7);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{int t1=X[atx(r5)];u32 t2=r2;int t3=Y[aty(t2)];r2=wrap(r2,-1,0x7);x0=t1;b=(i64)(t3)<<32;}
{int t1=lim(a);u32 t2=r2;r2=wrap(r2,1,0x7);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{int t1=sx(n5);a=((i64)x1<<32);r5=(t1)&0xffffff;}
{int t1=sx(r4);r0=(t1)&0xffffff;}
{int t1=lim(b);{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;Y[toy(r2)]=t1;}
if(fz!=0){SPILL;S.call(r1,6);return;}
goto L2d4;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n2=n2;S.n3=n3;S.n4=n4;S.n5=n5;S.n7=n7;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n2=S.n2;n3=S.n3;n4=S.n4;n5=S.n5;n7=S.n7;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_305_9(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n2=S.n2;u32 n3=S.n3;u32 n4=S.n4;u32 n5=S.n5;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int spins=0;int*const X=S.X;int*const Y=S.Y;
goto L305;
L2d4:;if(++spins>64){SPILL;S.trap(0x2d4);S.call(r1,9);return;}{r4=(r4-1)&0xffffff;b=0;fz=fe=0;fv=0;}
{r4=(r4-1)&0xffffff;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4-n4)&0xffffff;x0=t2;}
{r3=modu(r3,-sx(n3),0x17);set1(a,(int)(a>>32)^(x0));fz=sx(a>>32);fv=0;}
{int t1=x0;X[0xf]=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+1)&0xffffff;{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4-1)&0xffffff;{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r1=(t2)&0xffffff;}
{int t1=X[0xc];{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=t1;}
{int t1=y0;int t2=lim(b);u32 t3=r4;r4=(r4+n4)&0xffffff;{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t1)<<32;Y[toy(t3)]=t2;}
{r0=(r0-n0)&0xffffff;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0-1)&0xffffff;y0=t2;}
{int t1=sx(r5);n5=(t1)&0xffffff;}
{int t1=sx(a>>32);{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r5=(t1)&0xffffff;}
{int t1=X[0xe];a=(i64)(t1)<<32;}
{int t1=sx(r3);if(a>=b){b=a;fc=0;}else fc=1;r2=(t1)&0xffffff;}
{r3=modu(r3,sx(n3),0x17);}
{int t1=lim(b);y0=t1;}
{int t1=lim(b);u32 t2=r0;r0=(r0-1)&0xffffff;{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r2;int t2=X[atx(t1)];r2=agu(r2,sx(1),m2);x0=t2;}
{int t1=sx(b>>32);x1=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=x1;u32 t2=r4;r4=(r4+1)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{int t1=X[atx(r5)];u32 t2=r2;int t3=Y[aty(t2)];r2=agu(r2,-sx(1),m2);x0=t1;b=(i64)(t3)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(1),m2);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{a=((i64)x1<<32);x0=773;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r-0xe)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);r4=(r4+1)&0xffffff;{u64 q=((i64)y0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t2;Y[toy(r2)]=t3;}
{int t1=X[atx(r0)];x0=t1;}
{int t1=X[0xb];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t1;}
{int t1=sx(n5);r5=(t1)&0xffffff;}
{int t1=sx(a>>32);u32 t2=r0;r0=(r0+n0)&0xffffff;set1(a,(int)(a>>32)&(x1));fz=sx(a>>32);fv=0;Y[toy(t2)]=t1;}
{int t1=sx(a>>32);u32 t2=r0;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=sx(a>>32);a=(i64)(t1)<<32;}
{r0=(r0+1)&0xffffff;{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0){SPILL;S.call(r1,9);return;}
goto L310;
L305:;{u32 t1=r4;int t2=X[atx(t1)];int t3=Y[aty(r3)];r4=(r4+n4)&0xffffff;x1=t2;b=(i64)(t3)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r0=(r0+1)&0xffffff;x0=t2;y0=t4;}
{int t1=X[atx(r5)];int t2=Y[aty(r0)];fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;x0=t1;a=(i64)(t2)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=Y[aty(r3)];r4=(r4+1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{int t1=lim(b);u32 t2=r4;r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;X[tox(t2)]=t1;}
{int t1=X[atx(r0)];r1=(t1)&0xffffff;}
{int t1=lim(b);u32 t2=r7;int t3=lim(a);u32 t4=r0;r7=(r7+n7)&0xffffff;r0=(r0+1)&0xffffff;b=0;fz=fe=0;fv=0;X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+n0)&0xffffff;r5=(t2)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r3;r4=(r4+1)&0xffffff;r3=modu(r3,sx(n3),0x17);a=(i64)(t2)<<32;Y[toy(t4)]=t3;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=(r4+1)&0xffffff;r0=(r0+n0)&0xffffff;{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x0=t2;y0=t4;}
if(fz!=0){SPILL;S.call(r1,9);return;}
L310:;{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r0=(r0-1)&0xffffff;r4=(r4-1)&0xffffff;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r0=(r0-1)&0xffffff;r4=(r4-1)&0xffffff;x0=t2;y0=t4;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0-n0)&0xffffff;b=(i64)(t2)<<32;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+n0)&0xffffff;y0=t2;}
{int t1=X[0xb];set1(a,(int)(a>>32)^(y0));fz=sx(a>>32);fv=0;x0=t1;}
{r3=modu(r3,-sx(n3),0x17);set1(b,(int)(b>>32)&(x0));fz=sx(b>>32);fv=0;}
{int t1=X[0xc];{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;y0=t1;}
{{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=713;}
{int t1=sx(r5);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;n5=(t1)&0xffffff;}
{int t1=sx(r3);{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r2=(t1)&0xffffff;}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=(r-0xd)&0xffffff;}X[tox(t2)]=t1;}
{int t1=sx(a>>32);r5=(t1)&0xffffff;}
{r3=modu(r3,sx(n3),0x17);}
{r2=agu(r2,sx(1),m2);}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=sx(b>>32);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x1=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;b=(i64)(t4)<<32;}
{int t1=x1;u32 t2=r4;int t3=lim(a);u32 t4=r2;r4=(r4+1)&0xffffff;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r2;r4=(r4+1)&0xffffff;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{int t1=X[atx(r5)];u32 t2=r2;int t3=Y[aty(t2)];r2=agu(r2,-sx(1),m2);x0=t1;b=(i64)(t3)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(1),m2);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{int t1=sx(n5);a=((i64)x1<<32);r5=(t1)&0xffffff;}
{int t1=sx(r4);r0=(t1)&0xffffff;}
{int t1=lim(b);{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;Y[toy(r2)]=t1;}
if(fz!=0){SPILL;S.call(r1,9);return;}
goto L2d4;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r7=r7;S.n0=n0;S.n2=n2;S.n3=n3;S.n4=n4;S.n5=n5;S.n7=n7;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m7=m7;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r7=S.r7;n0=S.n0;n2=S.n2;n3=S.n3;n4=S.n4;n5=S.n5;n7=S.n7;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m7=S.m7;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_305_10(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r7=S.r7;u32 n0=S.n0;u32 n2=S.n2;u32 n3=S.n3;u32 n4=S.n4;u32 n5=S.n5;u32 n7=S.n7;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m7=S.m7;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int spins=0;int*const X=S.X;int*const Y=S.Y;
goto L305;
L2d4:;if(++spins>64){SPILL;S.trap(0x2d4);S.call(r1,10);return;}{r4=(r4-1)&0xffffff;b=0;fz=fe=0;fv=0;}
{r4=(r4-1)&0xffffff;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4-n4)&0xffffff;x0=t2;}
{r3=wrap(r3,-(int)n3,0xf);set1(a,(int)(a>>32)^(x0));fz=sx(a>>32);fv=0;}
{int t1=x0;X[0xf]=t1;}
{u32 t1=r4;int t2=Y[aty(t1)];r4=(r4+1)&0xffffff;{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;y0=t2;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4-1)&0xffffff;{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r1=(t2)&0xffffff;}
{int t1=X[0xc];{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=t1;}
{int t1=y0;int t2=lim(b);u32 t3=r4;r4=(r4+n4)&0xffffff;{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t1)<<32;Y[toy(t3)]=t2;}
{r0=(r0-n0)&0xffffff;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0-1)&0xffffff;y0=t2;}
{int t1=sx(r5);n5=(t1)&0xffffff;}
{int t1=sx(a>>32);{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r5=(t1)&0xffffff;}
{int t1=X[0xe];a=(i64)(t1)<<32;}
{int t1=sx(r3);if(a>=b){b=a;fc=0;}else fc=1;r2=(t1)&0xffffff;}
{r3=wrap(r3,(int)n3,0xf);}
{int t1=lim(b);y0=t1;}
{int t1=lim(b);u32 t2=r0;r0=(r0-1)&0xffffff;{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r2;int t2=X[atx(t1)];r2=agu(r2,sx(1),m2);x0=t2;}
{int t1=sx(b>>32);x1=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=x1;u32 t2=r4;r4=(r4+1)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{int t1=X[atx(r5)];u32 t2=r2;int t3=Y[aty(t2)];r2=agu(r2,-sx(1),m2);x0=t1;b=(i64)(t3)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(1),m2);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{a=((i64)x1<<32);x0=773;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r-0xe)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);r4=(r4+1)&0xffffff;{u64 q=((i64)y0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t2;Y[toy(r2)]=t3;}
{int t1=X[atx(r0)];x0=t1;}
{int t1=X[0xb];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t1;}
{int t1=sx(n5);r5=(t1)&0xffffff;}
{int t1=sx(a>>32);u32 t2=r0;r0=(r0+n0)&0xffffff;set1(a,(int)(a>>32)&(x1));fz=sx(a>>32);fv=0;Y[toy(t2)]=t1;}
{int t1=sx(a>>32);u32 t2=r0;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=sx(a>>32);a=(i64)(t1)<<32;}
{r0=(r0+1)&0xffffff;{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0){SPILL;S.call(r1,10);return;}
goto L310;
L305:;{u32 t1=r4;int t2=X[atx(t1)];int t3=Y[aty(r3)];r4=(r4+n4)&0xffffff;x1=t2;b=(i64)(t3)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=(r4-1)&0xffffff;r0=(r0+1)&0xffffff;x0=t2;y0=t4;}
{int t1=X[atx(r5)];int t2=Y[aty(r0)];fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;x0=t1;a=(i64)(t2)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=Y[aty(r3)];r4=(r4+1)&0xffffff;fv=__builtin_sub_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{int t1=lim(b);u32 t2=r4;r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;X[tox(t2)]=t1;}
{int t1=X[atx(r0)];r1=(t1)&0xffffff;}
{int t1=lim(b);u32 t2=r7;int t3=lim(a);u32 t4=r0;r7=(r7+n7)&0xffffff;r0=(r0+1)&0xffffff;b=0;fz=fe=0;fv=0;X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+n0)&0xffffff;r5=(t2)&0xffffff;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r3;r4=(r4+1)&0xffffff;r3=wrap(r3,(int)n3,0xf);a=(i64)(t2)<<32;Y[toy(t4)]=t3;}
{u32 t1=r4;int t2=X[atx(t1)];u32 t3=r0;int t4=Y[aty(t3)];r4=(r4+1)&0xffffff;r0=(r0+n0)&0xffffff;{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x0=t2;y0=t4;}
if(fz!=0){SPILL;S.call(r1,10);return;}
L310:;{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r0=(r0-1)&0xffffff;r4=(r4-1)&0xffffff;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=Y[aty(t3)];r0=(r0-1)&0xffffff;r4=(r4-1)&0xffffff;x0=t2;y0=t4;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0-n0)&0xffffff;b=(i64)(t2)<<32;}
{u32 t1=r0;int t2=Y[aty(t1)];r0=(r0+n0)&0xffffff;y0=t2;}
{int t1=X[0xb];set1(a,(int)(a>>32)^(y0));fz=sx(a>>32);fv=0;x0=t1;}
{r3=wrap(r3,-(int)n3,0xf);set1(b,(int)(b>>32)&(x0));fz=sx(b>>32);fv=0;}
{int t1=X[0xc];{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;y0=t1;}
{{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;x1=713;}
{int t1=sx(r5);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;n5=(t1)&0xffffff;}
{int t1=sx(r3);{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;r2=(t1)&0xffffff;}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=(r-0xd)&0xffffff;}X[tox(t2)]=t1;}
{int t1=sx(a>>32);r5=(t1)&0xffffff;}
{r3=wrap(r3,(int)n3,0xf);}
{r2=agu(r2,sx(1),m2);}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=sx(b>>32);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x1=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;b=(i64)(t4)<<32;}
{int t1=x1;u32 t2=r4;int t3=lim(a);u32 t4=r2;r4=(r4+1)&0xffffff;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;X[tox(t2)]=t1;Y[toy(t4)]=t3;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{u32 t1=r4;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r2;r4=(r4+1)&0xffffff;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t2;Y[toy(t4)]=t3;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;b=(i64)(t4)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[atx(t1)];u32 t3=r2;int t4=Y[aty(t3)];r5=(r5+1)&0xffffff;r2=agu(r2,-sx(1),m2);x0=t2;a=(i64)(t4)<<32;}
{int t1=lim(b);u32 t2=r2;r2=agu(r2,sx(n2),m2);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;Y[toy(t2)]=t1;}
{int t1=X[atx(r5)];u32 t2=r2;int t3=Y[aty(t2)];r2=agu(r2,-sx(1),m2);x0=t1;b=(i64)(t3)<<32;}
{int t1=lim(a);u32 t2=r2;r2=agu(r2,sx(1),m2);{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;Y[toy(t2)]=t1;}
{int t1=sx(n5);a=((i64)x1<<32);r5=(t1)&0xffffff;}
{int t1=sx(r4);r0=(t1)&0xffffff;}
{int t1=lim(b);{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;Y[toy(r2)]=t1;}
if(fz!=0){SPILL;S.call(r1,10);return;}
goto L2d4;
}
#undef SPILL
#undef FILL
}
