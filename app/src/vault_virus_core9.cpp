// SPDX-License-Identifier: GPL-3.0-or-later
// The Virus C's own synthesis program, translated from its DSP56362 code by ~/tools/virus_re/gen/gen.py. Never edited by hand.
#include "vault_virus_core.hpp"
namespace virus {
#define SPILL S.a=a;S.m0=m0;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;m0=S.m0;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2c19a_2(State& S){
i64 a=S.a;u32 m0=S.m0;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L2c19a;
L2c02e:;SPILL;return;
L2c038:;{SPILL;f_2c03d(S);FILL;}
{int t1=lim(a);X[0x2c02c]=t1;}
{SPILL;return;}
L2c19a:;{int t1=sx(m0);m6=(t1)&0xffffff;}
goto L2c038;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.y0=y0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;y0=S.y0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2c19d_2(State& S){
i64 a=S.a;int x0=S.x0;int y0=S.y0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{SPILL;f_2c03d(S);FILL;}
{int t1=lim(a);x0=t1;}
{y0=1024;}
{a=((i64)y0*x0<<9);fv=0;fz=fe=a;}
{{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{{u64 q=((i64)y0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}

{int t1=lim(a);X[0x2ed2a]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.y0=y0;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.r6=r6;S.n0=n0;S.m0=m0;S.m1=m1;S.m2=m2;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;y0=S.y0;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;r6=S.r6;n0=S.n0;m0=S.m0;m1=S.m1;m2=S.m2;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2c1a9_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int y0=S.y0;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 r6=S.r6;u32 n0=S.n0;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc2c200=0;
goto L2c1a9;
L2c02e:;SPILL;return;
L2c038:;{SPILL;f_2c03d(S);FILL;}
{int t1=lim(a);X[0x2c02c]=t1;}
{SPILL;return;}
L2c19a:;{int t1=sx(m0);m6=(t1)&0xffffff;}
goto L2c038;
L2c1a9:;{S.ret=0x2c1ab;SPILL;f_2bb89_2(S);if(S.skip){S.skip=0;return;}FILL;}
{S.ret=0x2c1ac;SPILL;f_100_2(S);if(S.skip){S.skip=0;return;}FILL;}
{SPILL;f_280a9_1(S);FILL;}
{SPILL;f_28d7f_2(S);FILL;}
{SPILL;f_28e60_2(S);FILL;}
{S.ret=0x2c1b4;SPILL;f_29269_2(S);if(S.skip){S.skip=0;return;}FILL;}
{SPILL;f_2841e_1(S);FILL;}
{SPILL;f_dc5_2(S);FILL;}
{SPILL;f_282c1_2(S);FILL;}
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
for(int q=128;q>0;q--){{u32 t1=r6;i64 qt2=lim48(a,0);int t2=(int)(qt2>>24),t3=sx(qt2);r6=agu(r6,sx(1),m6);X[tox(t1)]=t2;X[toy(t1)]=t3;}}
L2c1da:;{r6=(2816)&0xffffff;}
{int t1=sx(r1);X[0x1]=t1;}
{int t1=sx(r4);Y[0x1]=t1;}
{SPILL;f_d54_2(S);FILL;}
{int t1=X[0x1];r1=(t1)&0xffffff;}
{int t1=Y[0x1];r4=(t1)&0xffffff;}
{SPILL;f_29731_2(S);FILL;}
{int t1=X[0x1];r1=(t1)&0xffffff;}
{int t1=Y[0x1];r4=(t1)&0xffffff;}
{SPILL;f_2c462_2(S);FILL;}
{x0=0;}
{int t1=x0;X[0x2df91]=t1;}
{u32 t1=r1;{u32&r=t1;r=(r-0x40)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{fz=fe=a;fv=0;x0=0;}
if(fz==0)goto L2c1c0;
{int t1=x0;u32 t2=r1;{u32&r=t2;r=(r-0x40)&0xffffff;}X[tox(t2)]=t1;}
{SPILL;f_d49_1(S);FILL;}
{int t1=X[0x1];r1=(t1)&0xffffff;}
{int t1=Y[0x1];r4=(t1)&0xffffff;}
{SPILL;f_29845_2(S);FILL;}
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
L2c246:;{SPILL;f_2b0ba_2(S);FILL;}
{SPILL;f_29804_1(S);FILL;}
{S.ret=0x2c24b;SPILL;f_15d_2(S);if(S.skip){S.skip=0;return;}FILL;}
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
#define SPILL S.a=a;S.b=b;S.r0=r0;S.r1=r1;S.r4=r4;S.n0=n0;S.m0=m0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;r0=S.r0;r1=S.r1;r4=S.r4;n0=S.n0;m0=S.m0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2c2b1_1(State& S){
i64 a=S.a;i64 b=S.b;u32 r0=S.r0;u32 r1=S.r1;u32 r4=S.r4;u32 n0=S.n0;u32 m0=S.m0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{n0=(7)&0xffffff;}
{int t1=X[0x3];r0=(t1)&0xffffff;}
{int t1=X[0x1];r1=(t1)&0xffffff;}
{int t1=Y[0x1];r4=(t1)&0xffffff;}

{r0=(r0+n0)&0xffffff;}
{SPILL;f_1c8_1(S);FILL;}
{int t1=lim(a);Y[0x8]=t1;}
{int t1=X[0x1];r1=(t1)&0xffffff;}
{int t1=Y[0x1];r4=(t1)&0xffffff;}
{SPILL;f_1c3_1(S);FILL;}
{int t1=lim(a);Y[0x9]=t1;}
{int t1=X[0x1];r1=(t1)&0xffffff;}
{int t1=Y[0x1];r4=(t1)&0xffffff;}
{S.ret=0x2c2c0;SPILL;f_281_1(S);if(S.skip){S.skip=0;return;}FILL;}
{int t1=lim(a);Y[0xa]=t1;}
{int t1=X[0x1];r1=(t1)&0xffffff;}
{int t1=Y[0x1];r4=(t1)&0xffffff;}
{S.ret=0x2c2c4;SPILL;f_288_1(S);if(S.skip){S.skip=0;return;}FILL;}
{int t1=lim(a);Y[0xb]=t1;}
{int t1=X[0x1];r1=(t1)&0xffffff;}
{int t1=Y[0x1];r4=(t1)&0xffffff;}
{SPILL;f_28f_1(S);FILL;}
{int t1=lim(a);Y[0xc]=t1;}
{int t1=X[0x1];r1=(t1)&0xffffff;}
{int t1=Y[0x1];r4=(t1)&0xffffff;}
{SPILL;f_e2e_1(S);FILL;}
{int t1=X[0x1];r1=(t1)&0xffffff;}
{int t1=Y[0x1];r4=(t1)&0xffffff;}
{SPILL;f_2a7_1(S);FILL;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.r0=r0;S.r1=r1;S.r4=r4;S.n0=n0;S.m0=m0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;r0=S.r0;r1=S.r1;r4=S.r4;n0=S.n0;m0=S.m0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2c2b1_2(State& S){
i64 a=S.a;i64 b=S.b;u32 r0=S.r0;u32 r1=S.r1;u32 r4=S.r4;u32 n0=S.n0;u32 m0=S.m0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{n0=(7)&0xffffff;}
{int t1=X[0x3];r0=(t1)&0xffffff;}
{int t1=X[0x1];r1=(t1)&0xffffff;}
{int t1=Y[0x1];r4=(t1)&0xffffff;}

{r0=(r0+n0)&0xffffff;}
{SPILL;f_1c8_1(S);FILL;}
{int t1=lim(a);Y[0x8]=t1;}
{int t1=X[0x1];r1=(t1)&0xffffff;}
{int t1=Y[0x1];r4=(t1)&0xffffff;}
{SPILL;f_1c3_1(S);FILL;}
{int t1=lim(a);Y[0x9]=t1;}
{int t1=X[0x1];r1=(t1)&0xffffff;}
{int t1=Y[0x1];r4=(t1)&0xffffff;}
{S.ret=0x2c2c0;SPILL;f_281_2(S);if(S.skip){S.skip=0;return;}FILL;}
{int t1=lim(a);Y[0xa]=t1;}
{int t1=X[0x1];r1=(t1)&0xffffff;}
{int t1=Y[0x1];r4=(t1)&0xffffff;}
{S.ret=0x2c2c4;SPILL;f_288_2(S);if(S.skip){S.skip=0;return;}FILL;}
{int t1=lim(a);Y[0xb]=t1;}
{int t1=X[0x1];r1=(t1)&0xffffff;}
{int t1=Y[0x1];r4=(t1)&0xffffff;}
{SPILL;f_28f_2(S);FILL;}
{int t1=lim(a);Y[0xc]=t1;}
{int t1=X[0x1];r1=(t1)&0xffffff;}
{int t1=Y[0x1];r4=(t1)&0xffffff;}
{SPILL;f_e2e_2(S);FILL;}
{int t1=X[0x1];r1=(t1)&0xffffff;}
{int t1=Y[0x1];r4=(t1)&0xffffff;}
{SPILL;f_2a7_2(S);FILL;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r4=r4;S.r5=r5;S.n0=n0;S.m0=m0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r4=S.r4;r5=S.r5;n0=S.n0;m0=S.m0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2c2d1_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r4=S.r4;u32 r5=S.r5;u32 n0=S.n0;u32 m0=S.m0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{int t1=sx(r1);X[0x1]=t1;}
{int t1=sx(r4);Y[0x1]=t1;}
{int t1=sx(r0);X[0x3]=t1;}
{int t1=y1,t2=y0;X[0x4]=t1;Y[0x4]=t2;}
{u32 t1=r0;{u32&r=t1;r=(r+0x0)&0xffffff;}int t2=X[atx(t1)];r5=(t2)&0xffffff;}
{int t1=sx(r5);Y[0x3]=t1;}
{u32 t1=r0;{u32&r=t1;r=(r+0x6)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{int t1=x0;X[0x2cc1e]=t1;}
{SPILL;f_293fc_1(S);FILL;}
{int t1=X[0x1];r1=(t1)&0xffffff;}
{int t1=Y[0x1];r4=(t1)&0xffffff;}
{int t1=X[0x3];r0=(t1)&0xffffff;}
{int t1=X[0x4],t2=Y[0x4];y1=t1;y0=t2;}
{n0=(13)&0xffffff;}
{SPILL;f_285_2(S);FILL;}
{int t1=lim(a);Y[0xa]=t1;}
{n0=(16)&0xffffff;}
{SPILL;f_28c_2(S);FILL;}
{int t1=lim(a);Y[0xb]=t1;}
{n0=(19)&0xffffff;}
{SPILL;f_2a2_2(S);FILL;}
{int t1=lim(a);Y[0xc]=t1;}
{x0=0;}
{int t1=x0;Y[0x8]=t1;}
{int t1=x0;Y[0x9]=t1;}
{SPILL;f_e2e_2(S);FILL;}
{int t1=X[0x1];r1=(t1)&0xffffff;}
{int t1=Y[0x1];r4=(t1)&0xffffff;}
{int t1=X[0x3];r0=(t1)&0xffffff;}
{int t1=X[0x4],t2=Y[0x4];y1=t1;y0=t2;}
{SPILL;f_28442_1(S);FILL;}
{int t1=X[0x3];r0=(t1)&0xffffff;}
{SPILL;f_29b8e_1(S);FILL;}
{int t1=Y[0x3];r0=(t1)&0xffffff;}
{SPILL;f_2a1cc_1(S);FILL;}
{int t1=X[0x3];r0=(t1)&0xffffff;}
{SPILL;f_2993f_1(S);FILL;}
{SPILL;f_2a238_1(S);FILL;}
{SPILL;f_29aad_1(S);FILL;}
{n0=(7)&0xffffff;}
{SPILL;f_29474_1(S);FILL;}
{n0=(10)&0xffffff;}
{SPILL;f_29481_1(S);FILL;}
{SPILL;f_2975e_2(S);FILL;}
{SPILL;f_29766_2(S);FILL;}
{SPILL;f_2b02f_2(S);FILL;}
{SPILL;f_2ae95_2(S);FILL;}
{int t1=X[0x3];r0=(t1)&0xffffff;}
{int t1=X[0x4],t2=Y[0x4];y1=t1;y0=t2;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.b=b;S.r0=r0;S.r1=r1;S.r2=r2;S.m0=m0;S.m1=m1;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL b=S.b;r0=S.r0;r1=S.r1;r2=S.r2;m0=S.m0;m1=S.m1;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2c312_2(State& S){
i64 b=S.b;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 m0=S.m0;u32 m1=S.m1;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{u32 t1=r1;{u32&r=t1;r=(r-0x34)&0xffffff;}r2=((int)t1)&0xffffff;}
{int t1=sx(r2);u32 t2=r0;{u32&r=t2;r=(r+0x8)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r1;{u32&r=t1;r=(r-0x2e)&0xffffff;}r2=((int)t1)&0xffffff;}
{int t1=sx(r2);u32 t2=r0;{u32&r=t2;r=(r+0xb)&0xffffff;}X[tox(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2c39d_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;


SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2c39e_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;

SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.r2=r2;S.m2=m2;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;r2=S.r2;m2=S.m2;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2c3a0_2(State& S){
i64 a=S.a;u32 r2=S.r2;u32 m2=S.m2;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{int t1=lim(a);X[tox(r2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.r1=r1;S.r2=r2;S.m2=m2;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;r1=S.r1;r2=S.r2;m2=S.m2;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2c3a2_2(State& S){
i64 a=S.a;u32 r1=S.r1;u32 r2=S.r2;u32 m2=S.m2;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;

{S.ret=0x2c3a4;SPILL;f_db0_2(S);if(S.skip){S.skip=0;return;}FILL;}
{int t1=sx(r1);X[0x2c98d]=t1;}
{int t1=lim(a);X[tox(r2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.r1=r1;S.r2=r2;S.m2=m2;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;r1=S.r1;r2=S.r2;m2=S.m2;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2c3a3_2(State& S){
i64 a=S.a;u32 r1=S.r1;u32 r2=S.r2;u32 m2=S.m2;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{S.ret=0x2c3a4;SPILL;f_db0_2(S);if(S.skip){S.skip=0;return;}FILL;}
{int t1=sx(r1);X[0x2c98d]=t1;}
{int t1=lim(a);X[tox(r2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.n0=n0;S.n1=n1;S.n5=n5;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;n0=S.n0;n1=S.n1;n5=S.n5;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2c3a8_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 n0=S.n0;u32 n1=S.n1;u32 n5=S.n5;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc2c409=0;int lcea0=0;int lc2c3b3=0;
goto L2c3a8;
L128:;SPILL;return;
Le72:;{a=0;fz=fe=0;fv=0;r0=(192710)&0xffffff;}
for(int q=11;q>0;q--){{int t1=lim(a);u32 t2=r0;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;}}
{a=((i64)y0<<32);x0=8257536;}
{set1(a,(int)(a>>32)&(-1024));fz=sx(a>>32);fv=0;}
{int t1=sx(r1);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;X[0x5]=t1;}
if((fz<0)==fv){i64 z=fz,e=fe;int v=fv,c=fc;{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
{int t1=sx(r4);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[0x5]=t1;}
{int t1=y0;X[0x6]=t1;}
{int t1=lim(a);Y[0x6]=t1;}
{int t1=sx(r2);a=(i64)(t1)<<32;}
{int t1=sx(r2);Y[0x943]=t1;}
{u32 t1=r1;{u32&r=t1;r=(r+0x72)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0){SPILL;f_2c4d6_2(S);FILL;}
{u32 t1=r1;{u32&r=t1;r=(r+0x74)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0){SPILL;f_2c4e4_2(S);FILL;}
{u32 t1=r1;{u32&r=t1;r=(r+0x76)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0){SPILL;f_2c4f4_2(S);FILL;}
{u32 t1=r1;{u32&r=t1;r=(r+0x7a)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0){SPILL;f_2c522_2(S);FILL;}
{u32 t1=r1;{u32&r=t1;r=(r+0x7c)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0){SPILL;f_2c530_2(S);FILL;}
{u32 t1=r1;{u32&r=t1;r=(r+0x7e)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0){SPILL;f_2c53e_2(S);FILL;}
{n1=(2)&0xffffff;}
lcea0=11;if(!lcea0)goto Lea9;
Lea2:;{u32 t1=r1;{u32&r=t1;r=(r+0x8b)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0)goto Lea8;
lcea0=1;
goto Leb2;
Lea8:;{r1=(r1+n1)&0xffffff;} Eea0:if(--lcea0>0)goto Lea2;
Lea9:;{int t1=Y[0x943];r2=(t1)&0xffffff;}
{int t1=X[0x5];r1=(t1)&0xffffff;}
{int t1=Y[0x5];r4=(t1)&0xffffff;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2-1)&0xffffff;r0=(t2)&0xffffff;}

{int t1=X[0x6];y0=t1;}
{int t1=y0;b=0;fz=fe=0;fv=0;a=(i64)(t1)<<32;}
SPILL;S.call(r0,2);return;
Leb2:;{SPILL;f_119(S);FILL;}
{u32 t1=r1;{u32&r=t1;r=(r+0x8b)&0xffffff;}int t2=X[atx(t1)];r2=(t2)&0xffffff;}
{u32 t1=r1;{u32&r=t1;r=(r+0x8c)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{u32 t1=r4;{u32&r=t1;r=(r+0x8b)&0xffffff;}int t2=X[aty(t1)];y1=t2;}
{int t1=Y[0x6];y0=t1;}
{fv=__builtin_sub_overflow(a,((i64)y1*1048576<<9),&a);fz=fe=a;}
{fv=__builtin_add_overflow(a,((i64)y0*1048576<<9),&a);fz=fe=a;a=rnd(a,0);fz=fe=a;}
{int t1=y0;u32 t2=r4;{u32&r=t2;r=(r+0x8b)&0xffffff;}X[toy(t2)]=t1;}
{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r+0x8c)&0xffffff;}X[tox(t2)]=t1;}
{{i64 s=a;int n=3;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2-1)&0xffffff;r0=(t2)&0xffffff;}
{int t1=lim(a);y0=t1;}
{int t1=X[0x5];r1=(t1)&0xffffff;}
{int t1=Y[0x5];r4=(t1)&0xffffff;}
SPILL;S.call(r0,2);return;
L2c3a8:;{a=(i64)(191796)<<32;}
{fv=__builtin_add_overflow(a,((i64)y1*256<<9),&a);fz=fe=a;}
{int t1=X[0x2eff0];b=(i64)(t1)<<32;}
{int t1=lim(a);fz=fe=b;fv=0;r2=(t1)&0xffffff;}
if(fz!=0)goto L2c3f4;
{r5=(192695)&0xffffff;}
{r2=(r2+1)&0xffffff;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2-1)&0xffffff;x1=t2;}
lc2c3b3=6;if(!lc2c3b3)goto L2c3bb;
L2c3b5:;{u32 t1=r5;int t2=X[atx(t1)];r5=(r5+1)&0xffffff;a=(i64)(t2)<<32;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0)goto L2c3ba;
lc2c3b3=1;
goto L2c3f4;
L2c3ba:; E2c3b3:if(--lc2c3b3>0)goto L2c3b5;
L2c3bb:;SPILL;return;
L2c3f4:;{u32 t1=r4;{u32&r=t1;r=(r-0x3f)&0xffffff;}int t2=X[aty(t1)];b=(i64)(t2)<<32;}
{fz=fe=b;fv=0;}
if(fz==0)goto L128;
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2+1)&0xffffff;y1=t2;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2-1)&0xffffff;r0=(t2)&0xffffff;}
{int t1=y0;u32 t2=r2;r2=(r2+1)&0xffffff;a=((i64)y0<<32);X[tox(t2)]=t1;}


{int t1=S.program(r0);b=(i64)(t1)<<32;}
{int t1=sx(r2);fz=fe=b;fv=0;x1=t1;}
if(fz==0)goto Le72;
{u32 t1=r1;{u32&r=t1;r=(r+0x70)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{fz=fe=b;fv=0;}
if(fz==0)goto Le72;
{r0=(247948)&0xffffff;}
{n0=(7)&0xffffff;}
{r5=(0)&0xffffff;}
{n5=(2)&0xffffff;}
{b=(i64)(8323072)<<32;}
lc2c409=16;if(!lc2c409)goto L2c41a;
L2c40b:;{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;a=(i64)(t2)<<32;}
{int t1=sx(r1);fz=fe=a;fv=0;x0=t1;}
if(fz==0){SPILL;f_2c456_2(S);FILL;}
{r0=(r0+1)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;a=(i64)(t2)<<32;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0-1)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;a=(i64)(t2)<<32;}
{r0=(r0-1)&0xffffff;}
{r0=(r0-1)&0xffffff;}
if(fz!=0)goto L2c419;
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0)goto L2c419;
lc2c409=1;
{int t1=sx(r0);r5=(t1)&0xffffff;}
goto L2c424;
L2c419:;{r0=(r0+n0)&0xffffff;} E2c409:if(--lc2c409>0)goto L2c40b;
L2c41a:;{int t1=sx(r5);a=(i64)(t1)<<32;}
{int t1=y0;fz=fe=a;fv=0;a=(i64)(t1)<<32;}
if(fz==0)goto Le72;
{r5=(r5+1)&0xffffff;}
{int t1=sx(r1);u32 t2=r5;r5=(r5+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=sx(r2);u32 t2=r5;r5=(r5+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=y0;u32 t2=r5;r5=(r5+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=y0;u32 t2=r5;r5=(r5-n5)&0xffffff;X[tox(t2)]=t1;}
{r5=(r5-n5)&0xffffff;}
{r5=(r5-1)&0xffffff;}
L2c424:;{int t1=X[atx(r5)];a=(i64)(t1)<<32;}
{int t1=X[0x2f0bd];set0(b,t1);}
{b=(i64)((u64)b+256);fc=b==0;fv=b==INT64_MIN;fz=fe=b;}
{int t1=sx(r5);u32 t2=r5;r5=(r5+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=sx(b>>8);u32 t2=r5;r5=(r5+n5)&0xffffff;X[tox(t2)]=t1;}
{int t1=sx(b>>8);X[0x2f0bd]=t1;}
{u32 t1=r1;{u32&r=t1;r=(r+0x70)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{{u64 q=((i64)262144<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz<0)==fv)goto L2c45b;
{r5=(r5+1)&0xffffff;}
{int t1=X[atx(r5)];fz=fe=a;fv=0;x0=t1;}
if(fz!=0)goto L2c443;
{a=((i64)y0<<32);}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x1=131072;}
{{u64 q=mag(((i64)x1<<32)),p=mag(a);fc=q>p;fz=fe=(i64)(p-q);}fv=0;}
if((fz==0||(fz<0)!=fv))goto L2c443;
{u32 t1=r1;{u32&r=t1;r=(r+0x70)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{{u64 q=((i64)131072<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if(fz!=0)goto L2c443;
{a=((i64)y0<<32);x1=768;}
{{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}

{int t1=lim(a);x0=t1;}
{int t1=x0;X[tox(r5)]=t1;}
L2c443:;{r5=(r5+1)&0xffffff;a=((i64)y0<<32);}
{int t1=y0;u32 t2=r5;r5=(r5-1)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;X[tox(t2)]=t1;}
{y1=655360;}
{int t1=lim(a);fv=a==INT64_MIN;a=mag(a);fz=fe=a;x0=t1;}
{int t1=X[0x2f0c0];b=(i64)(t1)<<32;}
{{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz!=0&&(fz<0)==fv)){a=((i64)y1<<32);}
{{u64 q=b;fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)!=fv){a=b;}
{SPILL;f_2c4b5_2(S);FILL;}
{int t1=x1;X[0x2f0bf]=t1;}
{int t1=lim(a);y0=t1;}
{a=((i64)y0*x0<<9);fv=0;fz=fe=a;}
{{i64 s=a;int n=6;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{u32 t1=r5;int t2=X[aty(t1)];r5=(r5+n5)&0xffffff;y0=t2;}
{int t1=lim(a);a=((i64)y0<<32);X[toy(r5)]=t1;}
goto Le72;
L2c45b:;{r5=(r5+1)&0xffffff;a=0;fz=fe=0;fv=0;}
{r5=(r5+1)&0xffffff;}
{int t1=y0;u32 t2=r5;r5=(r5+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=lim(a);u32 t2=r5;r5=(r5-n5)&0xffffff;X[tox(t2)]=t1;}
{int t1=X[atx(r5)];y0=t1;}
{a=((i64)y0<<32);}
goto Le72;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.n0=n0;S.n1=n1;S.n5=n5;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;n0=S.n0;n1=S.n1;n5=S.n5;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2c3bc_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 n0=S.n0;u32 n1=S.n1;u32 n5=S.n5;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc2c409=0;int lcea0=0;
goto L2c3bc;
L128:;SPILL;return;
Le72:;{a=0;fz=fe=0;fv=0;r0=(192710)&0xffffff;}
for(int q=11;q>0;q--){{int t1=lim(a);u32 t2=r0;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;}}
{a=((i64)y0<<32);x0=8257536;}
{set1(a,(int)(a>>32)&(-1024));fz=sx(a>>32);fv=0;}
{int t1=sx(r1);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;X[0x5]=t1;}
if((fz<0)==fv){i64 z=fz,e=fe;int v=fv,c=fc;{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
{int t1=sx(r4);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[0x5]=t1;}
{int t1=y0;X[0x6]=t1;}
{int t1=lim(a);Y[0x6]=t1;}
{int t1=sx(r2);a=(i64)(t1)<<32;}
{int t1=sx(r2);Y[0x943]=t1;}
{u32 t1=r1;{u32&r=t1;r=(r+0x72)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0){SPILL;f_2c4d6_2(S);FILL;}
{u32 t1=r1;{u32&r=t1;r=(r+0x74)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0){SPILL;f_2c4e4_2(S);FILL;}
{u32 t1=r1;{u32&r=t1;r=(r+0x76)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0){SPILL;f_2c4f4_2(S);FILL;}
{u32 t1=r1;{u32&r=t1;r=(r+0x7a)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0){SPILL;f_2c522_2(S);FILL;}
{u32 t1=r1;{u32&r=t1;r=(r+0x7c)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0){SPILL;f_2c530_2(S);FILL;}
{u32 t1=r1;{u32&r=t1;r=(r+0x7e)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0){SPILL;f_2c53e_2(S);FILL;}
{n1=(2)&0xffffff;}
lcea0=11;if(!lcea0)goto Lea9;
Lea2:;{u32 t1=r1;{u32&r=t1;r=(r+0x8b)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0)goto Lea8;
lcea0=1;
goto Leb2;
Lea8:;{r1=(r1+n1)&0xffffff;} Eea0:if(--lcea0>0)goto Lea2;
Lea9:;{int t1=Y[0x943];r2=(t1)&0xffffff;}
{int t1=X[0x5];r1=(t1)&0xffffff;}
{int t1=Y[0x5];r4=(t1)&0xffffff;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2-1)&0xffffff;r0=(t2)&0xffffff;}

{int t1=X[0x6];y0=t1;}
{int t1=y0;b=0;fz=fe=0;fv=0;a=(i64)(t1)<<32;}
SPILL;S.call(r0,2);return;
Leb2:;{SPILL;f_119(S);FILL;}
{u32 t1=r1;{u32&r=t1;r=(r+0x8b)&0xffffff;}int t2=X[atx(t1)];r2=(t2)&0xffffff;}
{u32 t1=r1;{u32&r=t1;r=(r+0x8c)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{u32 t1=r4;{u32&r=t1;r=(r+0x8b)&0xffffff;}int t2=X[aty(t1)];y1=t2;}
{int t1=Y[0x6];y0=t1;}
{fv=__builtin_sub_overflow(a,((i64)y1*1048576<<9),&a);fz=fe=a;}
{fv=__builtin_add_overflow(a,((i64)y0*1048576<<9),&a);fz=fe=a;a=rnd(a,0);fz=fe=a;}
{int t1=y0;u32 t2=r4;{u32&r=t2;r=(r+0x8b)&0xffffff;}X[toy(t2)]=t1;}
{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r+0x8c)&0xffffff;}X[tox(t2)]=t1;}
{{i64 s=a;int n=3;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2-1)&0xffffff;r0=(t2)&0xffffff;}
{int t1=lim(a);y0=t1;}
{int t1=X[0x5];r1=(t1)&0xffffff;}
{int t1=Y[0x5];r4=(t1)&0xffffff;}
SPILL;S.call(r0,2);return;
L2c3bc:;{a=(i64)(192052)<<32;}
{fv=__builtin_add_overflow(a,((i64)y1*256<<9),&a);fz=fe=a;}
{int t1=X[0x2eff2];b=(i64)(t1)<<32;}
{int t1=lim(a);fz=fe=b;fv=0;r2=(t1)&0xffffff;}
if(fz!=0)goto L2c3f4;
SPILL;return;
L2c3f4:;{u32 t1=r4;{u32&r=t1;r=(r-0x3f)&0xffffff;}int t2=X[aty(t1)];b=(i64)(t2)<<32;}
{fz=fe=b;fv=0;}
if(fz==0)goto L128;
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2+1)&0xffffff;y1=t2;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2-1)&0xffffff;r0=(t2)&0xffffff;}
{int t1=y0;u32 t2=r2;r2=(r2+1)&0xffffff;a=((i64)y0<<32);X[tox(t2)]=t1;}


{int t1=S.program(r0);b=(i64)(t1)<<32;}
{int t1=sx(r2);fz=fe=b;fv=0;x1=t1;}
if(fz==0)goto Le72;
{u32 t1=r1;{u32&r=t1;r=(r+0x70)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{fz=fe=b;fv=0;}
if(fz==0)goto Le72;
{r0=(247948)&0xffffff;}
{n0=(7)&0xffffff;}
{r5=(0)&0xffffff;}
{n5=(2)&0xffffff;}
{b=(i64)(8323072)<<32;}
lc2c409=16;if(!lc2c409)goto L2c41a;
L2c40b:;{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;a=(i64)(t2)<<32;}
{int t1=sx(r1);fz=fe=a;fv=0;x0=t1;}
if(fz==0){SPILL;f_2c456_2(S);FILL;}
{r0=(r0+1)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;a=(i64)(t2)<<32;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0-1)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;a=(i64)(t2)<<32;}
{r0=(r0-1)&0xffffff;}
{r0=(r0-1)&0xffffff;}
if(fz!=0)goto L2c419;
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0)goto L2c419;
lc2c409=1;
{int t1=sx(r0);r5=(t1)&0xffffff;}
goto L2c424;
L2c419:;{r0=(r0+n0)&0xffffff;} E2c409:if(--lc2c409>0)goto L2c40b;
L2c41a:;{int t1=sx(r5);a=(i64)(t1)<<32;}
{int t1=y0;fz=fe=a;fv=0;a=(i64)(t1)<<32;}
if(fz==0)goto Le72;
{r5=(r5+1)&0xffffff;}
{int t1=sx(r1);u32 t2=r5;r5=(r5+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=sx(r2);u32 t2=r5;r5=(r5+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=y0;u32 t2=r5;r5=(r5+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=y0;u32 t2=r5;r5=(r5-n5)&0xffffff;X[tox(t2)]=t1;}
{r5=(r5-n5)&0xffffff;}
{r5=(r5-1)&0xffffff;}
L2c424:;{int t1=X[atx(r5)];a=(i64)(t1)<<32;}
{int t1=X[0x2f0bd];set0(b,t1);}
{b=(i64)((u64)b+256);fc=b==0;fv=b==INT64_MIN;fz=fe=b;}
{int t1=sx(r5);u32 t2=r5;r5=(r5+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=sx(b>>8);u32 t2=r5;r5=(r5+n5)&0xffffff;X[tox(t2)]=t1;}
{int t1=sx(b>>8);X[0x2f0bd]=t1;}
{u32 t1=r1;{u32&r=t1;r=(r+0x70)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{{u64 q=((i64)262144<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz<0)==fv)goto L2c45b;
{r5=(r5+1)&0xffffff;}
{int t1=X[atx(r5)];fz=fe=a;fv=0;x0=t1;}
if(fz!=0)goto L2c443;
{a=((i64)y0<<32);}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x1=131072;}
{{u64 q=mag(((i64)x1<<32)),p=mag(a);fc=q>p;fz=fe=(i64)(p-q);}fv=0;}
if((fz==0||(fz<0)!=fv))goto L2c443;
{u32 t1=r1;{u32&r=t1;r=(r+0x70)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{{u64 q=((i64)131072<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if(fz!=0)goto L2c443;
{a=((i64)y0<<32);x1=768;}
{{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}

{int t1=lim(a);x0=t1;}
{int t1=x0;X[tox(r5)]=t1;}
L2c443:;{r5=(r5+1)&0xffffff;a=((i64)y0<<32);}
{int t1=y0;u32 t2=r5;r5=(r5-1)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;X[tox(t2)]=t1;}
{y1=655360;}
{int t1=lim(a);fv=a==INT64_MIN;a=mag(a);fz=fe=a;x0=t1;}
{int t1=X[0x2f0c0];b=(i64)(t1)<<32;}
{{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz!=0&&(fz<0)==fv)){a=((i64)y1<<32);}
{{u64 q=b;fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)!=fv){a=b;}
{SPILL;f_2c4b5_2(S);FILL;}
{int t1=x1;X[0x2f0bf]=t1;}
{int t1=lim(a);y0=t1;}
{a=((i64)y0*x0<<9);fv=0;fz=fe=a;}
{{i64 s=a;int n=6;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{u32 t1=r5;int t2=X[aty(t1)];r5=(r5+n5)&0xffffff;y0=t2;}
{int t1=lim(a);a=((i64)y0<<32);X[toy(r5)]=t1;}
goto Le72;
L2c45b:;{r5=(r5+1)&0xffffff;a=0;fz=fe=0;fv=0;}
{r5=(r5+1)&0xffffff;}
{int t1=y0;u32 t2=r5;r5=(r5+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=lim(a);u32 t2=r5;r5=(r5-n5)&0xffffff;X[tox(t2)]=t1;}
{int t1=X[atx(r5)];y0=t1;}
{a=((i64)y0<<32);}
goto Le72;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.n0=n0;S.n1=n1;S.n5=n5;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;n0=S.n0;n1=S.n1;n5=S.n5;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2c3c4_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 n0=S.n0;u32 n1=S.n1;u32 n5=S.n5;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc2c409=0;int lcea0=0;
goto L2c3c4;
L128:;SPILL;return;
Le72:;{a=0;fz=fe=0;fv=0;r0=(192710)&0xffffff;}
for(int q=11;q>0;q--){{int t1=lim(a);u32 t2=r0;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;}}
{a=((i64)y0<<32);x0=8257536;}
{set1(a,(int)(a>>32)&(-1024));fz=sx(a>>32);fv=0;}
{int t1=sx(r1);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;X[0x5]=t1;}
if((fz<0)==fv){i64 z=fz,e=fe;int v=fv,c=fc;{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
{int t1=sx(r4);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[0x5]=t1;}
{int t1=y0;X[0x6]=t1;}
{int t1=lim(a);Y[0x6]=t1;}
{int t1=sx(r2);a=(i64)(t1)<<32;}
{int t1=sx(r2);Y[0x943]=t1;}
{u32 t1=r1;{u32&r=t1;r=(r+0x72)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0){SPILL;f_2c4d6_2(S);FILL;}
{u32 t1=r1;{u32&r=t1;r=(r+0x74)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0){SPILL;f_2c4e4_2(S);FILL;}
{u32 t1=r1;{u32&r=t1;r=(r+0x76)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0){SPILL;f_2c4f4_2(S);FILL;}
{u32 t1=r1;{u32&r=t1;r=(r+0x7a)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0){SPILL;f_2c522_2(S);FILL;}
{u32 t1=r1;{u32&r=t1;r=(r+0x7c)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0){SPILL;f_2c530_2(S);FILL;}
{u32 t1=r1;{u32&r=t1;r=(r+0x7e)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0){SPILL;f_2c53e_2(S);FILL;}
{n1=(2)&0xffffff;}
lcea0=11;if(!lcea0)goto Lea9;
Lea2:;{u32 t1=r1;{u32&r=t1;r=(r+0x8b)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0)goto Lea8;
lcea0=1;
goto Leb2;
Lea8:;{r1=(r1+n1)&0xffffff;} Eea0:if(--lcea0>0)goto Lea2;
Lea9:;{int t1=Y[0x943];r2=(t1)&0xffffff;}
{int t1=X[0x5];r1=(t1)&0xffffff;}
{int t1=Y[0x5];r4=(t1)&0xffffff;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2-1)&0xffffff;r0=(t2)&0xffffff;}

{int t1=X[0x6];y0=t1;}
{int t1=y0;b=0;fz=fe=0;fv=0;a=(i64)(t1)<<32;}
SPILL;S.call(r0,2);return;
Leb2:;{SPILL;f_119(S);FILL;}
{u32 t1=r1;{u32&r=t1;r=(r+0x8b)&0xffffff;}int t2=X[atx(t1)];r2=(t2)&0xffffff;}
{u32 t1=r1;{u32&r=t1;r=(r+0x8c)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{u32 t1=r4;{u32&r=t1;r=(r+0x8b)&0xffffff;}int t2=X[aty(t1)];y1=t2;}
{int t1=Y[0x6];y0=t1;}
{fv=__builtin_sub_overflow(a,((i64)y1*1048576<<9),&a);fz=fe=a;}
{fv=__builtin_add_overflow(a,((i64)y0*1048576<<9),&a);fz=fe=a;a=rnd(a,0);fz=fe=a;}
{int t1=y0;u32 t2=r4;{u32&r=t2;r=(r+0x8b)&0xffffff;}X[toy(t2)]=t1;}
{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r+0x8c)&0xffffff;}X[tox(t2)]=t1;}
{{i64 s=a;int n=3;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2-1)&0xffffff;r0=(t2)&0xffffff;}
{int t1=lim(a);y0=t1;}
{int t1=X[0x5];r1=(t1)&0xffffff;}
{int t1=Y[0x5];r4=(t1)&0xffffff;}
SPILL;S.call(r0,2);return;
L2c3c4:;{r2=(191792)&0xffffff;}
goto L2c3f4;
L2c3f4:;{u32 t1=r4;{u32&r=t1;r=(r-0x3f)&0xffffff;}int t2=X[aty(t1)];b=(i64)(t2)<<32;}
{fz=fe=b;fv=0;}
if(fz==0)goto L128;
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2+1)&0xffffff;y1=t2;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2-1)&0xffffff;r0=(t2)&0xffffff;}
{int t1=y0;u32 t2=r2;r2=(r2+1)&0xffffff;a=((i64)y0<<32);X[tox(t2)]=t1;}


{int t1=S.program(r0);b=(i64)(t1)<<32;}
{int t1=sx(r2);fz=fe=b;fv=0;x1=t1;}
if(fz==0)goto Le72;
{u32 t1=r1;{u32&r=t1;r=(r+0x70)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{fz=fe=b;fv=0;}
if(fz==0)goto Le72;
{r0=(247948)&0xffffff;}
{n0=(7)&0xffffff;}
{r5=(0)&0xffffff;}
{n5=(2)&0xffffff;}
{b=(i64)(8323072)<<32;}
lc2c409=16;if(!lc2c409)goto L2c41a;
L2c40b:;{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;a=(i64)(t2)<<32;}
{int t1=sx(r1);fz=fe=a;fv=0;x0=t1;}
if(fz==0){SPILL;f_2c456_2(S);FILL;}
{r0=(r0+1)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;a=(i64)(t2)<<32;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0-1)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;a=(i64)(t2)<<32;}
{r0=(r0-1)&0xffffff;}
{r0=(r0-1)&0xffffff;}
if(fz!=0)goto L2c419;
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0)goto L2c419;
lc2c409=1;
{int t1=sx(r0);r5=(t1)&0xffffff;}
goto L2c424;
L2c419:;{r0=(r0+n0)&0xffffff;} E2c409:if(--lc2c409>0)goto L2c40b;
L2c41a:;{int t1=sx(r5);a=(i64)(t1)<<32;}
{int t1=y0;fz=fe=a;fv=0;a=(i64)(t1)<<32;}
if(fz==0)goto Le72;
{r5=(r5+1)&0xffffff;}
{int t1=sx(r1);u32 t2=r5;r5=(r5+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=sx(r2);u32 t2=r5;r5=(r5+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=y0;u32 t2=r5;r5=(r5+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=y0;u32 t2=r5;r5=(r5-n5)&0xffffff;X[tox(t2)]=t1;}
{r5=(r5-n5)&0xffffff;}
{r5=(r5-1)&0xffffff;}
L2c424:;{int t1=X[atx(r5)];a=(i64)(t1)<<32;}
{int t1=X[0x2f0bd];set0(b,t1);}
{b=(i64)((u64)b+256);fc=b==0;fv=b==INT64_MIN;fz=fe=b;}
{int t1=sx(r5);u32 t2=r5;r5=(r5+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=sx(b>>8);u32 t2=r5;r5=(r5+n5)&0xffffff;X[tox(t2)]=t1;}
{int t1=sx(b>>8);X[0x2f0bd]=t1;}
{u32 t1=r1;{u32&r=t1;r=(r+0x70)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{{u64 q=((i64)262144<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz<0)==fv)goto L2c45b;
{r5=(r5+1)&0xffffff;}
{int t1=X[atx(r5)];fz=fe=a;fv=0;x0=t1;}
if(fz!=0)goto L2c443;
{a=((i64)y0<<32);}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x1=131072;}
{{u64 q=mag(((i64)x1<<32)),p=mag(a);fc=q>p;fz=fe=(i64)(p-q);}fv=0;}
if((fz==0||(fz<0)!=fv))goto L2c443;
{u32 t1=r1;{u32&r=t1;r=(r+0x70)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{{u64 q=((i64)131072<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if(fz!=0)goto L2c443;
{a=((i64)y0<<32);x1=768;}
{{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}

{int t1=lim(a);x0=t1;}
{int t1=x0;X[tox(r5)]=t1;}
L2c443:;{r5=(r5+1)&0xffffff;a=((i64)y0<<32);}
{int t1=y0;u32 t2=r5;r5=(r5-1)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;X[tox(t2)]=t1;}
{y1=655360;}
{int t1=lim(a);fv=a==INT64_MIN;a=mag(a);fz=fe=a;x0=t1;}
{int t1=X[0x2f0c0];b=(i64)(t1)<<32;}
{{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz!=0&&(fz<0)==fv)){a=((i64)y1<<32);}
{{u64 q=b;fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)!=fv){a=b;}
{SPILL;f_2c4b5_2(S);FILL;}
{int t1=x1;X[0x2f0bf]=t1;}
{int t1=lim(a);y0=t1;}
{a=((i64)y0*x0<<9);fv=0;fz=fe=a;}
{{i64 s=a;int n=6;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{u32 t1=r5;int t2=X[aty(t1)];r5=(r5+n5)&0xffffff;y0=t2;}
{int t1=lim(a);a=((i64)y0<<32);X[toy(r5)]=t1;}
goto Le72;
L2c45b:;{r5=(r5+1)&0xffffff;a=0;fz=fe=0;fv=0;}
{r5=(r5+1)&0xffffff;}
{int t1=y0;u32 t2=r5;r5=(r5+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=lim(a);u32 t2=r5;r5=(r5-n5)&0xffffff;X[tox(t2)]=t1;}
{int t1=X[atx(r5)];y0=t1;}
{a=((i64)y0<<32);}
goto Le72;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.n0=n0;S.n1=n1;S.n5=n5;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;n0=S.n0;n1=S.n1;n5=S.n5;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2c3c7_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 n0=S.n0;u32 n1=S.n1;u32 n5=S.n5;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc2c409=0;int lcea0=0;
goto L2c3c7;
L128:;SPILL;return;
Le72:;{a=0;fz=fe=0;fv=0;r0=(192710)&0xffffff;}
for(int q=11;q>0;q--){{int t1=lim(a);u32 t2=r0;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;}}
{a=((i64)y0<<32);x0=8257536;}
{set1(a,(int)(a>>32)&(-1024));fz=sx(a>>32);fv=0;}
{int t1=sx(r1);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;X[0x5]=t1;}
if((fz<0)==fv){i64 z=fz,e=fe;int v=fv,c=fc;{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
{int t1=sx(r4);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[0x5]=t1;}
{int t1=y0;X[0x6]=t1;}
{int t1=lim(a);Y[0x6]=t1;}
{int t1=sx(r2);a=(i64)(t1)<<32;}
{int t1=sx(r2);Y[0x943]=t1;}
{u32 t1=r1;{u32&r=t1;r=(r+0x72)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0){SPILL;f_2c4d6_2(S);FILL;}
{u32 t1=r1;{u32&r=t1;r=(r+0x74)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0){SPILL;f_2c4e4_2(S);FILL;}
{u32 t1=r1;{u32&r=t1;r=(r+0x76)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0){SPILL;f_2c4f4_2(S);FILL;}
{u32 t1=r1;{u32&r=t1;r=(r+0x7a)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0){SPILL;f_2c522_2(S);FILL;}
{u32 t1=r1;{u32&r=t1;r=(r+0x7c)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0){SPILL;f_2c530_2(S);FILL;}
{u32 t1=r1;{u32&r=t1;r=(r+0x7e)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0){SPILL;f_2c53e_2(S);FILL;}
{n1=(2)&0xffffff;}
lcea0=11;if(!lcea0)goto Lea9;
Lea2:;{u32 t1=r1;{u32&r=t1;r=(r+0x8b)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0)goto Lea8;
lcea0=1;
goto Leb2;
Lea8:;{r1=(r1+n1)&0xffffff;} Eea0:if(--lcea0>0)goto Lea2;
Lea9:;{int t1=Y[0x943];r2=(t1)&0xffffff;}
{int t1=X[0x5];r1=(t1)&0xffffff;}
{int t1=Y[0x5];r4=(t1)&0xffffff;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2-1)&0xffffff;r0=(t2)&0xffffff;}

{int t1=X[0x6];y0=t1;}
{int t1=y0;b=0;fz=fe=0;fv=0;a=(i64)(t1)<<32;}
SPILL;S.call(r0,2);return;
Leb2:;{SPILL;f_119(S);FILL;}
{u32 t1=r1;{u32&r=t1;r=(r+0x8b)&0xffffff;}int t2=X[atx(t1)];r2=(t2)&0xffffff;}
{u32 t1=r1;{u32&r=t1;r=(r+0x8c)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{u32 t1=r4;{u32&r=t1;r=(r+0x8b)&0xffffff;}int t2=X[aty(t1)];y1=t2;}
{int t1=Y[0x6];y0=t1;}
{fv=__builtin_sub_overflow(a,((i64)y1*1048576<<9),&a);fz=fe=a;}
{fv=__builtin_add_overflow(a,((i64)y0*1048576<<9),&a);fz=fe=a;a=rnd(a,0);fz=fe=a;}
{int t1=y0;u32 t2=r4;{u32&r=t2;r=(r+0x8b)&0xffffff;}X[toy(t2)]=t1;}
{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r+0x8c)&0xffffff;}X[tox(t2)]=t1;}
{{i64 s=a;int n=3;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2-1)&0xffffff;r0=(t2)&0xffffff;}
{int t1=lim(a);y0=t1;}
{int t1=X[0x5];r1=(t1)&0xffffff;}
{int t1=Y[0x5];r4=(t1)&0xffffff;}
SPILL;S.call(r0,2);return;
L2c3c7:;{x0=-4194304;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{fv=__builtin_add_overflow(a,((i64)y1*65536<<9),&a);fz=fe=a;}
{{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{r2=(191794)&0xffffff;}
{int t1=lim(a);y0=t1;}
goto L2c3f4;
L2c3f4:;{u32 t1=r4;{u32&r=t1;r=(r-0x3f)&0xffffff;}int t2=X[aty(t1)];b=(i64)(t2)<<32;}
{fz=fe=b;fv=0;}
if(fz==0)goto L128;
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2+1)&0xffffff;y1=t2;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2-1)&0xffffff;r0=(t2)&0xffffff;}
{int t1=y0;u32 t2=r2;r2=(r2+1)&0xffffff;a=((i64)y0<<32);X[tox(t2)]=t1;}


{int t1=S.program(r0);b=(i64)(t1)<<32;}
{int t1=sx(r2);fz=fe=b;fv=0;x1=t1;}
if(fz==0)goto Le72;
{u32 t1=r1;{u32&r=t1;r=(r+0x70)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{fz=fe=b;fv=0;}
if(fz==0)goto Le72;
{r0=(247948)&0xffffff;}
{n0=(7)&0xffffff;}
{r5=(0)&0xffffff;}
{n5=(2)&0xffffff;}
{b=(i64)(8323072)<<32;}
lc2c409=16;if(!lc2c409)goto L2c41a;
L2c40b:;{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;a=(i64)(t2)<<32;}
{int t1=sx(r1);fz=fe=a;fv=0;x0=t1;}
if(fz==0){SPILL;f_2c456_2(S);FILL;}
{r0=(r0+1)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;a=(i64)(t2)<<32;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0-1)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;a=(i64)(t2)<<32;}
{r0=(r0-1)&0xffffff;}
{r0=(r0-1)&0xffffff;}
if(fz!=0)goto L2c419;
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0)goto L2c419;
lc2c409=1;
{int t1=sx(r0);r5=(t1)&0xffffff;}
goto L2c424;
L2c419:;{r0=(r0+n0)&0xffffff;} E2c409:if(--lc2c409>0)goto L2c40b;
L2c41a:;{int t1=sx(r5);a=(i64)(t1)<<32;}
{int t1=y0;fz=fe=a;fv=0;a=(i64)(t1)<<32;}
if(fz==0)goto Le72;
{r5=(r5+1)&0xffffff;}
{int t1=sx(r1);u32 t2=r5;r5=(r5+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=sx(r2);u32 t2=r5;r5=(r5+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=y0;u32 t2=r5;r5=(r5+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=y0;u32 t2=r5;r5=(r5-n5)&0xffffff;X[tox(t2)]=t1;}
{r5=(r5-n5)&0xffffff;}
{r5=(r5-1)&0xffffff;}
L2c424:;{int t1=X[atx(r5)];a=(i64)(t1)<<32;}
{int t1=X[0x2f0bd];set0(b,t1);}
{b=(i64)((u64)b+256);fc=b==0;fv=b==INT64_MIN;fz=fe=b;}
{int t1=sx(r5);u32 t2=r5;r5=(r5+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=sx(b>>8);u32 t2=r5;r5=(r5+n5)&0xffffff;X[tox(t2)]=t1;}
{int t1=sx(b>>8);X[0x2f0bd]=t1;}
{u32 t1=r1;{u32&r=t1;r=(r+0x70)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{{u64 q=((i64)262144<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz<0)==fv)goto L2c45b;
{r5=(r5+1)&0xffffff;}
{int t1=X[atx(r5)];fz=fe=a;fv=0;x0=t1;}
if(fz!=0)goto L2c443;
{a=((i64)y0<<32);}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x1=131072;}
{{u64 q=mag(((i64)x1<<32)),p=mag(a);fc=q>p;fz=fe=(i64)(p-q);}fv=0;}
if((fz==0||(fz<0)!=fv))goto L2c443;
{u32 t1=r1;{u32&r=t1;r=(r+0x70)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{{u64 q=((i64)131072<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if(fz!=0)goto L2c443;
{a=((i64)y0<<32);x1=768;}
{{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}

{int t1=lim(a);x0=t1;}
{int t1=x0;X[tox(r5)]=t1;}
L2c443:;{r5=(r5+1)&0xffffff;a=((i64)y0<<32);}
{int t1=y0;u32 t2=r5;r5=(r5-1)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;X[tox(t2)]=t1;}
{y1=655360;}
{int t1=lim(a);fv=a==INT64_MIN;a=mag(a);fz=fe=a;x0=t1;}
{int t1=X[0x2f0c0];b=(i64)(t1)<<32;}
{{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz!=0&&(fz<0)==fv)){a=((i64)y1<<32);}
{{u64 q=b;fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)!=fv){a=b;}
{SPILL;f_2c4b5_2(S);FILL;}
{int t1=x1;X[0x2f0bf]=t1;}
{int t1=lim(a);y0=t1;}
{a=((i64)y0*x0<<9);fv=0;fz=fe=a;}
{{i64 s=a;int n=6;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{u32 t1=r5;int t2=X[aty(t1)];r5=(r5+n5)&0xffffff;y0=t2;}
{int t1=lim(a);a=((i64)y0<<32);X[toy(r5)]=t1;}
goto Le72;
L2c45b:;{r5=(r5+1)&0xffffff;a=0;fz=fe=0;fv=0;}
{r5=(r5+1)&0xffffff;}
{int t1=y0;u32 t2=r5;r5=(r5+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=lim(a);u32 t2=r5;r5=(r5-n5)&0xffffff;X[tox(t2)]=t1;}
{int t1=X[atx(r5)];y0=t1;}
{a=((i64)y0<<32);}
goto Le72;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.n0=n0;S.n1=n1;S.n5=n5;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;n0=S.n0;n1=S.n1;n5=S.n5;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2c3cf_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 n0=S.n0;u32 n1=S.n1;u32 n5=S.n5;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc2c409=0;int lcea0=0;
goto L2c3cf;
Le72:;{a=0;fz=fe=0;fv=0;r0=(192710)&0xffffff;}
for(int q=11;q>0;q--){{int t1=lim(a);u32 t2=r0;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;}}
{a=((i64)y0<<32);x0=8257536;}
{set1(a,(int)(a>>32)&(-1024));fz=sx(a>>32);fv=0;}
{int t1=sx(r1);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;X[0x5]=t1;}
if((fz<0)==fv){i64 z=fz,e=fe;int v=fv,c=fc;{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
{int t1=sx(r4);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[0x5]=t1;}
{int t1=y0;X[0x6]=t1;}
{int t1=lim(a);Y[0x6]=t1;}
{int t1=sx(r2);a=(i64)(t1)<<32;}
{int t1=sx(r2);Y[0x943]=t1;}
{u32 t1=r1;{u32&r=t1;r=(r+0x72)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0){SPILL;f_2c4d6_2(S);FILL;}
{u32 t1=r1;{u32&r=t1;r=(r+0x74)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0){SPILL;f_2c4e4_2(S);FILL;}
{u32 t1=r1;{u32&r=t1;r=(r+0x76)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0){SPILL;f_2c4f4_2(S);FILL;}
{u32 t1=r1;{u32&r=t1;r=(r+0x7a)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0){SPILL;f_2c522_2(S);FILL;}
{u32 t1=r1;{u32&r=t1;r=(r+0x7c)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0){SPILL;f_2c530_2(S);FILL;}
{u32 t1=r1;{u32&r=t1;r=(r+0x7e)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0){SPILL;f_2c53e_2(S);FILL;}
{n1=(2)&0xffffff;}
lcea0=11;if(!lcea0)goto Lea9;
Lea2:;{u32 t1=r1;{u32&r=t1;r=(r+0x8b)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0)goto Lea8;
lcea0=1;
goto Leb2;
Lea8:;{r1=(r1+n1)&0xffffff;} Eea0:if(--lcea0>0)goto Lea2;
Lea9:;{int t1=Y[0x943];r2=(t1)&0xffffff;}
{int t1=X[0x5];r1=(t1)&0xffffff;}
{int t1=Y[0x5];r4=(t1)&0xffffff;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2-1)&0xffffff;r0=(t2)&0xffffff;}

{int t1=X[0x6];y0=t1;}
{int t1=y0;b=0;fz=fe=0;fv=0;a=(i64)(t1)<<32;}
SPILL;S.call(r0,2);return;
Leb2:;{SPILL;f_119(S);FILL;}
{u32 t1=r1;{u32&r=t1;r=(r+0x8b)&0xffffff;}int t2=X[atx(t1)];r2=(t2)&0xffffff;}
{u32 t1=r1;{u32&r=t1;r=(r+0x8c)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{u32 t1=r4;{u32&r=t1;r=(r+0x8b)&0xffffff;}int t2=X[aty(t1)];y1=t2;}
{int t1=Y[0x6];y0=t1;}
{fv=__builtin_sub_overflow(a,((i64)y1*1048576<<9),&a);fz=fe=a;}
{fv=__builtin_add_overflow(a,((i64)y0*1048576<<9),&a);fz=fe=a;a=rnd(a,0);fz=fe=a;}
{int t1=y0;u32 t2=r4;{u32&r=t2;r=(r+0x8b)&0xffffff;}X[toy(t2)]=t1;}
{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r+0x8c)&0xffffff;}X[tox(t2)]=t1;}
{{i64 s=a;int n=3;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2-1)&0xffffff;r0=(t2)&0xffffff;}
{int t1=lim(a);y0=t1;}
{int t1=X[0x5];r1=(t1)&0xffffff;}
{int t1=Y[0x5];r4=(t1)&0xffffff;}
SPILL;S.call(r0,2);return;
L2c3cf:;{x0=0;}
{int t1=x0;X[0x2f0c3]=t1;}
goto L2c3eb;
L2c3eb:;{SPILL;f_112_2(S);FILL;}
{int t1=X[0x2cb28];r2=(t1)&0xffffff;}
{int t1=X[0x2cb29];r1=(t1)&0xffffff;}
{SPILL;f_119(S);FILL;}
{int t1=y0;a=((i64)y0<<32);X[0x2cb2d]=t1;}
goto L2c3f7;
L2c3f7:;{u32 t1=r2;int t2=X[atx(t1)];r2=(r2+1)&0xffffff;y1=t2;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2-1)&0xffffff;r0=(t2)&0xffffff;}
{int t1=y0;u32 t2=r2;r2=(r2+1)&0xffffff;a=((i64)y0<<32);X[tox(t2)]=t1;}


{int t1=S.program(r0);b=(i64)(t1)<<32;}
{int t1=sx(r2);fz=fe=b;fv=0;x1=t1;}
if(fz==0)goto Le72;
{u32 t1=r1;{u32&r=t1;r=(r+0x70)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{fz=fe=b;fv=0;}
if(fz==0)goto Le72;
{r0=(247948)&0xffffff;}
{n0=(7)&0xffffff;}
{r5=(0)&0xffffff;}
{n5=(2)&0xffffff;}
{b=(i64)(8323072)<<32;}
lc2c409=16;if(!lc2c409)goto L2c41a;
L2c40b:;{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;a=(i64)(t2)<<32;}
{int t1=sx(r1);fz=fe=a;fv=0;x0=t1;}
if(fz==0){SPILL;f_2c456_2(S);FILL;}
{r0=(r0+1)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;a=(i64)(t2)<<32;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0-1)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;a=(i64)(t2)<<32;}
{r0=(r0-1)&0xffffff;}
{r0=(r0-1)&0xffffff;}
if(fz!=0)goto L2c419;
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0)goto L2c419;
lc2c409=1;
{int t1=sx(r0);r5=(t1)&0xffffff;}
goto L2c424;
L2c419:;{r0=(r0+n0)&0xffffff;} E2c409:if(--lc2c409>0)goto L2c40b;
L2c41a:;{int t1=sx(r5);a=(i64)(t1)<<32;}
{int t1=y0;fz=fe=a;fv=0;a=(i64)(t1)<<32;}
if(fz==0)goto Le72;
{r5=(r5+1)&0xffffff;}
{int t1=sx(r1);u32 t2=r5;r5=(r5+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=sx(r2);u32 t2=r5;r5=(r5+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=y0;u32 t2=r5;r5=(r5+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=y0;u32 t2=r5;r5=(r5-n5)&0xffffff;X[tox(t2)]=t1;}
{r5=(r5-n5)&0xffffff;}
{r5=(r5-1)&0xffffff;}
L2c424:;{int t1=X[atx(r5)];a=(i64)(t1)<<32;}
{int t1=X[0x2f0bd];set0(b,t1);}
{b=(i64)((u64)b+256);fc=b==0;fv=b==INT64_MIN;fz=fe=b;}
{int t1=sx(r5);u32 t2=r5;r5=(r5+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=sx(b>>8);u32 t2=r5;r5=(r5+n5)&0xffffff;X[tox(t2)]=t1;}
{int t1=sx(b>>8);X[0x2f0bd]=t1;}
{u32 t1=r1;{u32&r=t1;r=(r+0x70)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{{u64 q=((i64)262144<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz<0)==fv)goto L2c45b;
{r5=(r5+1)&0xffffff;}
{int t1=X[atx(r5)];fz=fe=a;fv=0;x0=t1;}
if(fz!=0)goto L2c443;
{a=((i64)y0<<32);}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x1=131072;}
{{u64 q=mag(((i64)x1<<32)),p=mag(a);fc=q>p;fz=fe=(i64)(p-q);}fv=0;}
if((fz==0||(fz<0)!=fv))goto L2c443;
{u32 t1=r1;{u32&r=t1;r=(r+0x70)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{{u64 q=((i64)131072<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if(fz!=0)goto L2c443;
{a=((i64)y0<<32);x1=768;}
{{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}

{int t1=lim(a);x0=t1;}
{int t1=x0;X[tox(r5)]=t1;}
L2c443:;{r5=(r5+1)&0xffffff;a=((i64)y0<<32);}
{int t1=y0;u32 t2=r5;r5=(r5-1)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;X[tox(t2)]=t1;}
{y1=655360;}
{int t1=lim(a);fv=a==INT64_MIN;a=mag(a);fz=fe=a;x0=t1;}
{int t1=X[0x2f0c0];b=(i64)(t1)<<32;}
{{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz!=0&&(fz<0)==fv)){a=((i64)y1<<32);}
{{u64 q=b;fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)!=fv){a=b;}
{SPILL;f_2c4b5_2(S);FILL;}
{int t1=x1;X[0x2f0bf]=t1;}
{int t1=lim(a);y0=t1;}
{a=((i64)y0*x0<<9);fv=0;fz=fe=a;}
{{i64 s=a;int n=6;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{u32 t1=r5;int t2=X[aty(t1)];r5=(r5+n5)&0xffffff;y0=t2;}
{int t1=lim(a);a=((i64)y0<<32);X[toy(r5)]=t1;}
goto Le72;
L2c45b:;{r5=(r5+1)&0xffffff;a=0;fz=fe=0;fv=0;}
{r5=(r5+1)&0xffffff;}
{int t1=y0;u32 t2=r5;r5=(r5+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=lim(a);u32 t2=r5;r5=(r5-n5)&0xffffff;X[tox(t2)]=t1;}
{int t1=X[atx(r5)];y0=t1;}
{a=((i64)y0<<32);}
goto Le72;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.n0=n0;S.n1=n1;S.n5=n5;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;n0=S.n0;n1=S.n1;n5=S.n5;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2c3d3_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 n0=S.n0;u32 n1=S.n1;u32 n5=S.n5;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc2c409=0;int lcea0=0;
goto L2c3d3;
L128:;SPILL;return;
Le72:;{a=0;fz=fe=0;fv=0;r0=(192710)&0xffffff;}
for(int q=11;q>0;q--){{int t1=lim(a);u32 t2=r0;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;}}
{a=((i64)y0<<32);x0=8257536;}
{set1(a,(int)(a>>32)&(-1024));fz=sx(a>>32);fv=0;}
{int t1=sx(r1);{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;X[0x5]=t1;}
if((fz<0)==fv){i64 z=fz,e=fe;int v=fv,c=fc;{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
{int t1=sx(r4);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;Y[0x5]=t1;}
{int t1=y0;X[0x6]=t1;}
{int t1=lim(a);Y[0x6]=t1;}
{int t1=sx(r2);a=(i64)(t1)<<32;}
{int t1=sx(r2);Y[0x943]=t1;}
{u32 t1=r1;{u32&r=t1;r=(r+0x72)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0){SPILL;f_2c4d6_2(S);FILL;}
{u32 t1=r1;{u32&r=t1;r=(r+0x74)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0){SPILL;f_2c4e4_2(S);FILL;}
{u32 t1=r1;{u32&r=t1;r=(r+0x76)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0){SPILL;f_2c4f4_2(S);FILL;}
{u32 t1=r1;{u32&r=t1;r=(r+0x7a)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0){SPILL;f_2c522_2(S);FILL;}
{u32 t1=r1;{u32&r=t1;r=(r+0x7c)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0){SPILL;f_2c530_2(S);FILL;}
{u32 t1=r1;{u32&r=t1;r=(r+0x7e)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0){SPILL;f_2c53e_2(S);FILL;}
{n1=(2)&0xffffff;}
lcea0=11;if(!lcea0)goto Lea9;
Lea2:;{u32 t1=r1;{u32&r=t1;r=(r+0x8b)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0)goto Lea8;
lcea0=1;
goto Leb2;
Lea8:;{r1=(r1+n1)&0xffffff;} Eea0:if(--lcea0>0)goto Lea2;
Lea9:;{int t1=Y[0x943];r2=(t1)&0xffffff;}
{int t1=X[0x5];r1=(t1)&0xffffff;}
{int t1=Y[0x5];r4=(t1)&0xffffff;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2-1)&0xffffff;r0=(t2)&0xffffff;}

{int t1=X[0x6];y0=t1;}
{int t1=y0;b=0;fz=fe=0;fv=0;a=(i64)(t1)<<32;}
SPILL;S.call(r0,2);return;
Leb2:;{SPILL;f_119(S);FILL;}
{u32 t1=r1;{u32&r=t1;r=(r+0x8b)&0xffffff;}int t2=X[atx(t1)];r2=(t2)&0xffffff;}
{u32 t1=r1;{u32&r=t1;r=(r+0x8c)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{u32 t1=r4;{u32&r=t1;r=(r+0x8b)&0xffffff;}int t2=X[aty(t1)];y1=t2;}
{int t1=Y[0x6];y0=t1;}
{fv=__builtin_sub_overflow(a,((i64)y1*1048576<<9),&a);fz=fe=a;}
{fv=__builtin_add_overflow(a,((i64)y0*1048576<<9),&a);fz=fe=a;a=rnd(a,0);fz=fe=a;}
{int t1=y0;u32 t2=r4;{u32&r=t2;r=(r+0x8b)&0xffffff;}X[toy(t2)]=t1;}
{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r+0x8c)&0xffffff;}X[tox(t2)]=t1;}
{{i64 s=a;int n=3;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2-1)&0xffffff;r0=(t2)&0xffffff;}
{int t1=lim(a);y0=t1;}
{int t1=X[0x5];r1=(t1)&0xffffff;}
{int t1=Y[0x5];r4=(t1)&0xffffff;}
SPILL;S.call(r0,2);return;
L2c3d3:;{int t1=X[0x2cb29];r1=(t1)&0xffffff;}
{SPILL;f_119(S);FILL;}
{int t1=sx(r1);X[0x2f0c3]=t1;}
{int t1=X[0x2cb28];b=0;fz=fe=0;fv=0;a=(i64)(t1)<<32;}
{{u64 q=((i64)192478<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
{int t1=lim(b);X[0x2c986]=t1;}
if((fz<0)==fv)goto L2c3eb;
{int t1=X[0x2f026];a=(i64)(t1)<<32;}
{int t1=y0;fz=fe=a;fv=0;X[0x2cb2d]=t1;}
if((fz!=0&&(fz<0)==fv)){SPILL;f_2815c_2(S);FILL;}
{int t1=X[0x2f026];a=(i64)(t1)<<32;}
{x0=131072;}
{int t1=X[0x2cb2d];{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;y0=t1;}
if((fz<0)==fv)goto L128;
L2c3eb:;{SPILL;f_112_2(S);FILL;}
{int t1=X[0x2cb28];r2=(t1)&0xffffff;}
{int t1=X[0x2cb29];r1=(t1)&0xffffff;}
{SPILL;f_119(S);FILL;}
{int t1=y0;a=((i64)y0<<32);X[0x2cb2d]=t1;}
goto L2c3f7;
L2c3f7:;{u32 t1=r2;int t2=X[atx(t1)];r2=(r2+1)&0xffffff;y1=t2;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2-1)&0xffffff;r0=(t2)&0xffffff;}
{int t1=y0;u32 t2=r2;r2=(r2+1)&0xffffff;a=((i64)y0<<32);X[tox(t2)]=t1;}


{int t1=S.program(r0);b=(i64)(t1)<<32;}
{int t1=sx(r2);fz=fe=b;fv=0;x1=t1;}
if(fz==0)goto Le72;
{u32 t1=r1;{u32&r=t1;r=(r+0x70)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{fz=fe=b;fv=0;}
if(fz==0)goto Le72;
{r0=(247948)&0xffffff;}
{n0=(7)&0xffffff;}
{r5=(0)&0xffffff;}
{n5=(2)&0xffffff;}
{b=(i64)(8323072)<<32;}
lc2c409=16;if(!lc2c409)goto L2c41a;
L2c40b:;{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;a=(i64)(t2)<<32;}
{int t1=sx(r1);fz=fe=a;fv=0;x0=t1;}
if(fz==0){SPILL;f_2c456_2(S);FILL;}
{r0=(r0+1)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;a=(i64)(t2)<<32;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0-1)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;a=(i64)(t2)<<32;}
{r0=(r0-1)&0xffffff;}
{r0=(r0-1)&0xffffff;}
if(fz!=0)goto L2c419;
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0)goto L2c419;
lc2c409=1;
{int t1=sx(r0);r5=(t1)&0xffffff;}
goto L2c424;
L2c419:;{r0=(r0+n0)&0xffffff;} E2c409:if(--lc2c409>0)goto L2c40b;
L2c41a:;{int t1=sx(r5);a=(i64)(t1)<<32;}
{int t1=y0;fz=fe=a;fv=0;a=(i64)(t1)<<32;}
if(fz==0)goto Le72;
{r5=(r5+1)&0xffffff;}
{int t1=sx(r1);u32 t2=r5;r5=(r5+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=sx(r2);u32 t2=r5;r5=(r5+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=y0;u32 t2=r5;r5=(r5+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=y0;u32 t2=r5;r5=(r5-n5)&0xffffff;X[tox(t2)]=t1;}
{r5=(r5-n5)&0xffffff;}
{r5=(r5-1)&0xffffff;}
L2c424:;{int t1=X[atx(r5)];a=(i64)(t1)<<32;}
{int t1=X[0x2f0bd];set0(b,t1);}
{b=(i64)((u64)b+256);fc=b==0;fv=b==INT64_MIN;fz=fe=b;}
{int t1=sx(r5);u32 t2=r5;r5=(r5+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=sx(b>>8);u32 t2=r5;r5=(r5+n5)&0xffffff;X[tox(t2)]=t1;}
{int t1=sx(b>>8);X[0x2f0bd]=t1;}
{u32 t1=r1;{u32&r=t1;r=(r+0x70)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{{u64 q=((i64)262144<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz<0)==fv)goto L2c45b;
{r5=(r5+1)&0xffffff;}
{int t1=X[atx(r5)];fz=fe=a;fv=0;x0=t1;}
if(fz!=0)goto L2c443;
{a=((i64)y0<<32);}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x1=131072;}
{{u64 q=mag(((i64)x1<<32)),p=mag(a);fc=q>p;fz=fe=(i64)(p-q);}fv=0;}
if((fz==0||(fz<0)!=fv))goto L2c443;
{u32 t1=r1;{u32&r=t1;r=(r+0x70)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{{u64 q=((i64)131072<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if(fz!=0)goto L2c443;
{a=((i64)y0<<32);x1=768;}
{{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}

{int t1=lim(a);x0=t1;}
{int t1=x0;X[tox(r5)]=t1;}
L2c443:;{r5=(r5+1)&0xffffff;a=((i64)y0<<32);}
{int t1=y0;u32 t2=r5;r5=(r5-1)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;X[tox(t2)]=t1;}
{y1=655360;}
{int t1=lim(a);fv=a==INT64_MIN;a=mag(a);fz=fe=a;x0=t1;}
{int t1=X[0x2f0c0];b=(i64)(t1)<<32;}
{{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz!=0&&(fz<0)==fv)){a=((i64)y1<<32);}
{{u64 q=b;fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)!=fv){a=b;}
{SPILL;f_2c4b5_2(S);FILL;}
{int t1=x1;X[0x2f0bf]=t1;}
{int t1=lim(a);y0=t1;}
{a=((i64)y0*x0<<9);fv=0;fz=fe=a;}
{{i64 s=a;int n=6;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{u32 t1=r5;int t2=X[aty(t1)];r5=(r5+n5)&0xffffff;y0=t2;}
{int t1=lim(a);a=((i64)y0<<32);X[toy(r5)]=t1;}
goto Le72;
L2c45b:;{r5=(r5+1)&0xffffff;a=0;fz=fe=0;fv=0;}
{r5=(r5+1)&0xffffff;}
{int t1=y0;u32 t2=r5;r5=(r5+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=lim(a);u32 t2=r5;r5=(r5-n5)&0xffffff;X[tox(t2)]=t1;}
{int t1=X[atx(r5)];y0=t1;}
{a=((i64)y0<<32);}
goto Le72;
}
#undef SPILL
#undef FILL
#define SPILL S.b=b;S.y1=y1;S.r0=r0;S.r5=r5;S.m0=m0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL b=S.b;y1=S.y1;r0=S.r0;r5=S.r5;m0=S.m0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2c456_2(State& S){
i64 b=S.b;int y1=S.y1;u32 r0=S.r0;u32 r5=S.r5;u32 m0=S.m0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{int t1=X[atx(r0)];y1=t1;}
{{u64 q=((i64)y1<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz!=0&&(fz<0)==fv)){r5=r0;}
if((fz!=0&&(fz<0)==fv)){b=((i64)y1<<32);}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.n5=n5;S.m1=m1;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;n5=S.n5;m1=S.m1;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2c462_1(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 n5=S.n5;u32 m1=S.m1;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc2c485=0;
goto L2c462;
L128:;SPILL;return;
L2c462:;{u32 t1=r1;{u32&r=t1;r=(r+0x70)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{y1=262144;}
{{u64 q=((i64)y1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
if((fz<0)!=fv)goto L128;
{int t1=lim(a);x0=t1;}
{u32 t1=r4;{u32&r=t1;r=(r+0x70)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{int t1=X[0x8e9];fz=fe=a;fv=0;b=(i64)(t1)<<32;}
if((fz==0||(fz<0)!=fv)){a=((i64)x0<<32);}
{int t1=X[0x2df91];x1=t1;}
{{u64 q=((i64)x1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{int t1=lim(a);u32 t2=r4;{u32&r=t2;r=(r+0x70)&0xffffff;}X[toy(t2)]=t1;}
if(fz==0)goto L128;
{b=((i64)x1<<32);x0=1;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{int t1=X[0x8ec];fz=fe=b;fv=0;b=(i64)(t1)<<32;}
if(fz!=0){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{fz=fe=b;fv=0;}
if(fz!=0){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{fz=fe=a;fv=0;}
{int t1=lim(a);u32 t2=r4;{u32&r=t2;r=(r+0x70)&0xffffff;}X[toy(t2)]=t1;}
if(fz==0)goto L2c480;
SPILL;return;
L2c480:;{r5=(247948)&0xffffff;}
{n5=(2)&0xffffff;}
{int t1=sx(r1);X[0x1]=t1;}
{int t1=y1,t2=y0;X[0x4]=t1;Y[0x4]=t2;}
lc2c485=16;if(!lc2c485)goto L2c49f;
L2c487:;{u32 t1=r5;int t2=X[atx(t1)];r5=(r5+n5)&0xffffff;a=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];r5=(r5+1)&0xffffff;fz=fe=a;fv=0;x0=t2;}
if(fz==0)goto L2c49d;
{int t1=X[0x1];a=(i64)(t1)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0)goto L2c49d;
{SPILL;f_119(S);FILL;}
{u32 t1=r5;int t2=X[atx(t1)];r5=(r5+n5)&0xffffff;r2=(t2)&0xffffff;}
{u32 t1=r5;int t2=X[atx(t1)];r5=(r5-1)&0xffffff;y0=t2;}
{int t1=y0;u32 t2=r5;r5=(r5-n5)&0xffffff;b=0;fz=fe=0;fv=0;X[tox(t2)]=t1;}
{r5=(r5-n5)&0xffffff;}
{int t1=lim(b);u32 t2=r5;r5=(r5+1)&0xffffff;a=((i64)y0<<32);X[tox(t2)]=t1;}
{int t1=sx(r5);X[0x2f0be]=t1;}
{S.ret=0x2c496;SPILL;f_e72_1(S);if(S.skip){S.skip=0;return;}FILL;}
{int t1=X[0x2f0be];r5=(t1)&0xffffff;}
{n5=(2)&0xffffff;}



{r5=(r5+n5)&0xffffff;}
L2c49d:;{r5=(r5+n5)&0xffffff;}
{r5=(r5+n5)&0xffffff;} E2c485:if(--lc2c485>0)goto L2c487;
L2c49f:;{int t1=X[0x1];r1=(t1)&0xffffff;}
{int t1=X[0x4],t2=Y[0x4];y1=t1;y0=t2;}
{SPILL;f_119(S);FILL;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.n5=n5;S.m1=m1;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;n5=S.n5;m1=S.m1;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2c462_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 n5=S.n5;u32 m1=S.m1;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc2c485=0;
goto L2c462;
L128:;SPILL;return;
L2c462:;{u32 t1=r1;{u32&r=t1;r=(r+0x70)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{y1=262144;}
{{u64 q=((i64)y1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
if((fz<0)!=fv)goto L128;
{int t1=lim(a);x0=t1;}
{u32 t1=r4;{u32&r=t1;r=(r+0x70)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{int t1=X[0x8e9];fz=fe=a;fv=0;b=(i64)(t1)<<32;}
if((fz==0||(fz<0)!=fv)){a=((i64)x0<<32);}
{int t1=X[0x2df91];x1=t1;}
{{u64 q=((i64)x1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{int t1=lim(a);u32 t2=r4;{u32&r=t2;r=(r+0x70)&0xffffff;}X[toy(t2)]=t1;}
if(fz==0)goto L128;
{b=((i64)x1<<32);x0=1;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{int t1=X[0x8ec];fz=fe=b;fv=0;b=(i64)(t1)<<32;}
if(fz!=0){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{fz=fe=b;fv=0;}
if(fz!=0){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{fz=fe=a;fv=0;}
{int t1=lim(a);u32 t2=r4;{u32&r=t2;r=(r+0x70)&0xffffff;}X[toy(t2)]=t1;}
if(fz==0)goto L2c480;
SPILL;return;
L2c480:;{r5=(247948)&0xffffff;}
{n5=(2)&0xffffff;}
{int t1=sx(r1);X[0x1]=t1;}
{int t1=y1,t2=y0;X[0x4]=t1;Y[0x4]=t2;}
lc2c485=16;if(!lc2c485)goto L2c49f;
L2c487:;{u32 t1=r5;int t2=X[atx(t1)];r5=(r5+n5)&0xffffff;a=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];r5=(r5+1)&0xffffff;fz=fe=a;fv=0;x0=t2;}
if(fz==0)goto L2c49d;
{int t1=X[0x1];a=(i64)(t1)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0)goto L2c49d;
{SPILL;f_119(S);FILL;}
{u32 t1=r5;int t2=X[atx(t1)];r5=(r5+n5)&0xffffff;r2=(t2)&0xffffff;}
{u32 t1=r5;int t2=X[atx(t1)];r5=(r5-1)&0xffffff;y0=t2;}
{int t1=y0;u32 t2=r5;r5=(r5-n5)&0xffffff;b=0;fz=fe=0;fv=0;X[tox(t2)]=t1;}
{r5=(r5-n5)&0xffffff;}
{int t1=lim(b);u32 t2=r5;r5=(r5+1)&0xffffff;a=((i64)y0<<32);X[tox(t2)]=t1;}
{int t1=sx(r5);X[0x2f0be]=t1;}
{S.ret=0x2c496;SPILL;f_e72_2(S);if(S.skip){S.skip=0;return;}FILL;}
{int t1=X[0x2f0be];r5=(t1)&0xffffff;}
{n5=(2)&0xffffff;}



{r5=(r5+n5)&0xffffff;}
L2c49d:;{r5=(r5+n5)&0xffffff;}
{r5=(r5+n5)&0xffffff;} E2c485:if(--lc2c485>0)goto L2c487;
L2c49f:;{int t1=X[0x1];r1=(t1)&0xffffff;}
{int t1=X[0x4],t2=Y[0x4];y1=t1;y0=t2;}
{SPILL;f_119(S);FILL;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.y0=y0;S.y1=y1;S.r1=r1;S.r2=r2;S.r5=r5;S.n5=n5;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;y0=S.y0;y1=S.y1;r1=S.r1;r2=S.r2;r5=S.r5;n5=S.n5;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2c480_1(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int y0=S.y0;int y1=S.y1;u32 r1=S.r1;u32 r2=S.r2;u32 r5=S.r5;u32 n5=S.n5;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc2c485=0;
{r5=(247948)&0xffffff;}
{n5=(2)&0xffffff;}
{int t1=sx(r1);X[0x1]=t1;}
{int t1=y1,t2=y0;X[0x4]=t1;Y[0x4]=t2;}
lc2c485=16;if(!lc2c485)goto L2c49f;
L2c487:;{u32 t1=r5;int t2=X[atx(t1)];r5=(r5+n5)&0xffffff;a=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];r5=(r5+1)&0xffffff;fz=fe=a;fv=0;x0=t2;}
if(fz==0)goto L2c49d;
{int t1=X[0x1];a=(i64)(t1)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0)goto L2c49d;
{SPILL;f_119(S);FILL;}
{u32 t1=r5;int t2=X[atx(t1)];r5=(r5+n5)&0xffffff;r2=(t2)&0xffffff;}
{u32 t1=r5;int t2=X[atx(t1)];r5=(r5-1)&0xffffff;y0=t2;}
{int t1=y0;u32 t2=r5;r5=(r5-n5)&0xffffff;b=0;fz=fe=0;fv=0;X[tox(t2)]=t1;}
{r5=(r5-n5)&0xffffff;}
{int t1=lim(b);u32 t2=r5;r5=(r5+1)&0xffffff;a=((i64)y0<<32);X[tox(t2)]=t1;}
{int t1=sx(r5);X[0x2f0be]=t1;}
{S.ret=0x2c496;SPILL;f_e72_1(S);if(S.skip){S.skip=0;return;}FILL;}
{int t1=X[0x2f0be];r5=(t1)&0xffffff;}
{n5=(2)&0xffffff;}



{r5=(r5+n5)&0xffffff;}
L2c49d:;{r5=(r5+n5)&0xffffff;}
{r5=(r5+n5)&0xffffff;} E2c485:if(--lc2c485>0)goto L2c487;
L2c49f:;{int t1=X[0x1];r1=(t1)&0xffffff;}
{int t1=X[0x4],t2=Y[0x4];y1=t1;y0=t2;}
{SPILL;f_119(S);FILL;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.y0=y0;S.y1=y1;S.r1=r1;S.r2=r2;S.r5=r5;S.n5=n5;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;y0=S.y0;y1=S.y1;r1=S.r1;r2=S.r2;r5=S.r5;n5=S.n5;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2c480_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int y0=S.y0;int y1=S.y1;u32 r1=S.r1;u32 r2=S.r2;u32 r5=S.r5;u32 n5=S.n5;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc2c485=0;
{r5=(247948)&0xffffff;}
{n5=(2)&0xffffff;}
{int t1=sx(r1);X[0x1]=t1;}
{int t1=y1,t2=y0;X[0x4]=t1;Y[0x4]=t2;}
lc2c485=16;if(!lc2c485)goto L2c49f;
L2c487:;{u32 t1=r5;int t2=X[atx(t1)];r5=(r5+n5)&0xffffff;a=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];r5=(r5+1)&0xffffff;fz=fe=a;fv=0;x0=t2;}
if(fz==0)goto L2c49d;
{int t1=X[0x1];a=(i64)(t1)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0)goto L2c49d;
{SPILL;f_119(S);FILL;}
{u32 t1=r5;int t2=X[atx(t1)];r5=(r5+n5)&0xffffff;r2=(t2)&0xffffff;}
{u32 t1=r5;int t2=X[atx(t1)];r5=(r5-1)&0xffffff;y0=t2;}
{int t1=y0;u32 t2=r5;r5=(r5-n5)&0xffffff;b=0;fz=fe=0;fv=0;X[tox(t2)]=t1;}
{r5=(r5-n5)&0xffffff;}
{int t1=lim(b);u32 t2=r5;r5=(r5+1)&0xffffff;a=((i64)y0<<32);X[tox(t2)]=t1;}
{int t1=sx(r5);X[0x2f0be]=t1;}
{S.ret=0x2c496;SPILL;f_e72_2(S);if(S.skip){S.skip=0;return;}FILL;}
{int t1=X[0x2f0be];r5=(t1)&0xffffff;}
{n5=(2)&0xffffff;}



{r5=(r5+n5)&0xffffff;}
L2c49d:;{r5=(r5+n5)&0xffffff;}
{r5=(r5+n5)&0xffffff;} E2c485:if(--lc2c485>0)goto L2c487;
L2c49f:;{int t1=X[0x1];r1=(t1)&0xffffff;}
{int t1=X[0x4],t2=Y[0x4];y1=t1;y0=t2;}
{SPILL;f_119(S);FILL;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.r1=r1;S.r2=r2;S.r5=r5;S.n5=n5;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;r1=S.r1;r2=S.r2;r5=S.r5;n5=S.n5;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2c4a3_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;u32 r1=S.r1;u32 r2=S.r2;u32 r5=S.r5;u32 n5=S.n5;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc2c4a8=0;
{r5=(247948)&0xffffff;}
{b=0;fz=fe=0;fv=0;n5=(7)&0xffffff;}
{int t1=sx(r1);x0=t1;}
{int t1=sx(r2);x1=t1;}
lc2c4a8=16;if(!lc2c4a8)goto L2c4b4;
L2c4aa:;{u32 t1=r5;{u32&r=t1;r=(r+0x2)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0)goto L2c4b3;
{u32 t1=r5;{u32&r=t1;r=(r+0x3)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0)goto L2c4b3;
for(int q=7;q>0;q--){{int t1=lim(b);u32 t2=r5;r5=(r5+1)&0xffffff;X[toy(t2)]=t1;}}
{r5=(r5-n5)&0xffffff;}
L2c4b3:;{r5=(r5+n5)&0xffffff;} E2c4a8:if(--lc2c4a8>0)goto L2c4aa;
L2c4b4:;SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x1=x1;S.y1=y1;S.r2=r2;S.r4=r4;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x1=S.x1;y1=S.y1;r2=S.r2;r4=S.r4;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2c4b5_2(State& S){
i64 a=S.a;i64 b=S.b;int x1=S.x1;int y1=S.y1;u32 r2=S.r2;u32 r4=S.r4;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L2c4b5;
L128:;SPILL;return;
L2c4b5:;{int t1=sx(r2);b=(i64)(t1)<<32;}
{y1=171143;}
{{u64 q=((i64)y1<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if(fz!=0)goto L128;
{u32 t1=r4;{u32&r=t1;r=(r+0x3)&0xffffff;}int t2=X[aty(t1)];b=(i64)(t2)<<32;}
{fz=fe=b;fv=0;x1=524288;}
if(fz!=0)goto L128;
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)!=fv){a=((i64)x1<<32);}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.y0=y0;S.y1=y1;S.r1=r1;S.m1=m1;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;y0=S.y0;y1=S.y1;r1=S.r1;m1=S.m1;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2c4c0_2(State& S){
i64 a=S.a;int x0=S.x0;int y0=S.y0;int y1=S.y1;u32 r1=S.r1;u32 m1=S.m1;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L2c4c0;
L128:;SPILL;return;
L2c4c0:;
{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r+0x70)&0xffffff;}X[tox(t2)]=t1;}
{y1=262144;}
{{u64 q=((i64)y1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=65536;}
if((fz<0)!=fv)goto L128;
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}

{int t1=lim(a);y0=t1;}
{SPILL;f_28e52_2(S);FILL;}
{{u64 q=((i64)y1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}

{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r+0x70)&0xffffff;}X[tox(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.r5=r5;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;r5=S.r5;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2c4d0(State& S){
i64 a=S.a;u32 r5=S.r5;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc2c4d2=0;
{a=0;fz=fe=0;fv=0;r5=(247948)&0xffffff;}
lc2c4d2=224;if(!lc2c4d2)goto L2c4d5;
L2c4d4:;{int t1=lim(a);u32 t2=r5;r5=(r5+1)&0xffffff;X[toy(t2)]=t1;} E2c4d2:if(--lc2c4d2>0)goto L2c4d4;
L2c4d5:;SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.y0=y0;S.r1=r1;S.r4=r4;S.n1=n1;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;y0=S.y0;r1=S.r1;r4=S.r4;n1=S.n1;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2c4d6_1(State& S){
i64 a=S.a;int x0=S.x0;int y0=S.y0;u32 r1=S.r1;u32 r4=S.r4;u32 n1=S.n1;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{u32 t1=r4;{u32&r=t1;r=(r+0x72)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{int t1=x0;X[0x943]=t1;}
{int t1=Y[0x6];y0=t1;}
{int t1=y0;u32 t2=r4;{u32&r=t2;r=(r+0x72)&0xffffff;}X[toy(t2)]=t1;}
{n1=(0)&0xffffff;}
{S.ret=0x2c4df;SPILL;f_ec7_1(S);if(S.skip){S.skip=0;return;}FILL;}
{int t1=X[0x5];r1=(t1)&0xffffff;}
{int t1=Y[0x5];r4=(t1)&0xffffff;}
{int t1=Y[0x943];a=(i64)(t1)<<32;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.y0=y0;S.r1=r1;S.r4=r4;S.n1=n1;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;y0=S.y0;r1=S.r1;r4=S.r4;n1=S.n1;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2c4d6_2(State& S){
i64 a=S.a;int x0=S.x0;int y0=S.y0;u32 r1=S.r1;u32 r4=S.r4;u32 n1=S.n1;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{u32 t1=r4;{u32&r=t1;r=(r+0x72)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{int t1=x0;X[0x943]=t1;}
{int t1=Y[0x6];y0=t1;}
{int t1=y0;u32 t2=r4;{u32&r=t2;r=(r+0x72)&0xffffff;}X[toy(t2)]=t1;}
{n1=(0)&0xffffff;}
{S.ret=0x2c4df;SPILL;f_ec7_2(S);if(S.skip){S.skip=0;return;}FILL;}
{int t1=X[0x5];r1=(t1)&0xffffff;}
{int t1=Y[0x5];r4=(t1)&0xffffff;}
{int t1=Y[0x943];a=(i64)(t1)<<32;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.y0=y0;S.r1=r1;S.r4=r4;S.n1=n1;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;y0=S.y0;r1=S.r1;r4=S.r4;n1=S.n1;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2c4e4_1(State& S){
i64 a=S.a;int x0=S.x0;int y0=S.y0;u32 r1=S.r1;u32 r4=S.r4;u32 n1=S.n1;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{u32 t1=r4;{u32&r=t1;r=(r+0x74)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{int t1=x0;X[0x943]=t1;}
{int t1=Y[0x6];y0=t1;}
{int t1=y0;u32 t2=r4;{u32&r=t2;r=(r+0x74)&0xffffff;}X[toy(t2)]=t1;}
{n1=(1)&0xffffff;}
{S.ret=0x2c4ed;SPILL;f_ec7_1(S);if(S.skip){S.skip=0;return;}FILL;}
{n1=(2)&0xffffff;}
{S.ret=0x2c4ef;SPILL;f_ec7_1(S);if(S.skip){S.skip=0;return;}FILL;}
{int t1=X[0x5];r1=(t1)&0xffffff;}
{int t1=Y[0x5];r4=(t1)&0xffffff;}
{int t1=Y[0x943];a=(i64)(t1)<<32;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.y0=y0;S.r1=r1;S.r4=r4;S.n1=n1;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;y0=S.y0;r1=S.r1;r4=S.r4;n1=S.n1;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2c4e4_2(State& S){
i64 a=S.a;int x0=S.x0;int y0=S.y0;u32 r1=S.r1;u32 r4=S.r4;u32 n1=S.n1;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{u32 t1=r4;{u32&r=t1;r=(r+0x74)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{int t1=x0;X[0x943]=t1;}
{int t1=Y[0x6];y0=t1;}
{int t1=y0;u32 t2=r4;{u32&r=t2;r=(r+0x74)&0xffffff;}X[toy(t2)]=t1;}
{n1=(1)&0xffffff;}
{S.ret=0x2c4ed;SPILL;f_ec7_2(S);if(S.skip){S.skip=0;return;}FILL;}
{n1=(2)&0xffffff;}
{S.ret=0x2c4ef;SPILL;f_ec7_2(S);if(S.skip){S.skip=0;return;}FILL;}
{int t1=X[0x5];r1=(t1)&0xffffff;}
{int t1=Y[0x5];r4=(t1)&0xffffff;}
{int t1=Y[0x943];a=(i64)(t1)<<32;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.y0=y0;S.r1=r1;S.r4=r4;S.n1=n1;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;y0=S.y0;r1=S.r1;r4=S.r4;n1=S.n1;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2c4f4_1(State& S){
i64 a=S.a;int x0=S.x0;int y0=S.y0;u32 r1=S.r1;u32 r4=S.r4;u32 n1=S.n1;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{u32 t1=r4;{u32&r=t1;r=(r+0x76)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{int t1=x0;X[0x943]=t1;}
{int t1=Y[0x6];y0=t1;}
{int t1=y0;u32 t2=r4;{u32&r=t2;r=(r+0x76)&0xffffff;}X[toy(t2)]=t1;}
{n1=(3)&0xffffff;}
{S.ret=0x2c4fd;SPILL;f_ec7_1(S);if(S.skip){S.skip=0;return;}FILL;}
{n1=(4)&0xffffff;}
{S.ret=0x2c4ff;SPILL;f_ec7_1(S);if(S.skip){S.skip=0;return;}FILL;}
{n1=(5)&0xffffff;}
{S.ret=0x2c501;SPILL;f_ec7_1(S);if(S.skip){S.skip=0;return;}FILL;}
{int t1=X[0x5];r1=(t1)&0xffffff;}
{int t1=Y[0x5];r4=(t1)&0xffffff;}
{int t1=Y[0x943];a=(i64)(t1)<<32;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.y0=y0;S.r1=r1;S.r4=r4;S.n1=n1;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;y0=S.y0;r1=S.r1;r4=S.r4;n1=S.n1;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2c4f4_2(State& S){
i64 a=S.a;int x0=S.x0;int y0=S.y0;u32 r1=S.r1;u32 r4=S.r4;u32 n1=S.n1;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{u32 t1=r4;{u32&r=t1;r=(r+0x76)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{int t1=x0;X[0x943]=t1;}
{int t1=Y[0x6];y0=t1;}
{int t1=y0;u32 t2=r4;{u32&r=t2;r=(r+0x76)&0xffffff;}X[toy(t2)]=t1;}
{n1=(3)&0xffffff;}
{S.ret=0x2c4fd;SPILL;f_ec7_2(S);if(S.skip){S.skip=0;return;}FILL;}
{n1=(4)&0xffffff;}
{S.ret=0x2c4ff;SPILL;f_ec7_2(S);if(S.skip){S.skip=0;return;}FILL;}
{n1=(5)&0xffffff;}
{S.ret=0x2c501;SPILL;f_ec7_2(S);if(S.skip){S.skip=0;return;}FILL;}
{int t1=X[0x5];r1=(t1)&0xffffff;}
{int t1=Y[0x5];r4=(t1)&0xffffff;}
{int t1=Y[0x943];a=(i64)(t1)<<32;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.y0=y0;S.r1=r1;S.r4=r4;S.n1=n1;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;y0=S.y0;r1=S.r1;r4=S.r4;n1=S.n1;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2c506_2(State& S){
i64 a=S.a;int x0=S.x0;int y0=S.y0;u32 r1=S.r1;u32 r4=S.r4;u32 n1=S.n1;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{u32 t1=r4;{u32&r=t1;r=(r+0x78)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{int t1=x0;X[0x943]=t1;}
{int t1=Y[0x6];y0=t1;}
{int t1=y0;u32 t2=r4;{u32&r=t2;r=(r+0x78)&0xffffff;}X[toy(t2)]=t1;}
{n1=(6)&0xffffff;}
{S.ret=0x2c50f;SPILL;f_ec7_2(S);if(S.skip){S.skip=0;return;}FILL;}
{int t1=X[0x5];r1=(t1)&0xffffff;}
{int t1=Y[0x5];r4=(t1)&0xffffff;}
{int t1=Y[0x943];a=(i64)(t1)<<32;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.y0=y0;S.r1=r1;S.r4=r4;S.n1=n1;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;y0=S.y0;r1=S.r1;r4=S.r4;n1=S.n1;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2c514_2(State& S){
i64 a=S.a;int x0=S.x0;int y0=S.y0;u32 r1=S.r1;u32 r4=S.r4;u32 n1=S.n1;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{u32 t1=r4;{u32&r=t1;r=(r+0x79)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{int t1=x0;X[0x943]=t1;}
{int t1=Y[0x6];y0=t1;}
{int t1=y0;u32 t2=r4;{u32&r=t2;r=(r+0x79)&0xffffff;}X[toy(t2)]=t1;}
{n1=(7)&0xffffff;}
{S.ret=0x2c51d;SPILL;f_ec7_2(S);if(S.skip){S.skip=0;return;}FILL;}
{int t1=X[0x5];r1=(t1)&0xffffff;}
{int t1=Y[0x5];r4=(t1)&0xffffff;}
{int t1=Y[0x943];a=(i64)(t1)<<32;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.y0=y0;S.r1=r1;S.r4=r4;S.n1=n1;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;y0=S.y0;r1=S.r1;r4=S.r4;n1=S.n1;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2c522_1(State& S){
i64 a=S.a;int x0=S.x0;int y0=S.y0;u32 r1=S.r1;u32 r4=S.r4;u32 n1=S.n1;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{u32 t1=r4;{u32&r=t1;r=(r+0x7a)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{int t1=x0;X[0x943]=t1;}
{int t1=Y[0x6];y0=t1;}
{int t1=y0;u32 t2=r4;{u32&r=t2;r=(r+0x7a)&0xffffff;}X[toy(t2)]=t1;}
{n1=(8)&0xffffff;}
{S.ret=0x2c52b;SPILL;f_ec7_1(S);if(S.skip){S.skip=0;return;}FILL;}
{int t1=X[0x5];r1=(t1)&0xffffff;}
{int t1=Y[0x5];r4=(t1)&0xffffff;}
{int t1=Y[0x943];a=(i64)(t1)<<32;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.y0=y0;S.r1=r1;S.r4=r4;S.n1=n1;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;y0=S.y0;r1=S.r1;r4=S.r4;n1=S.n1;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2c522_2(State& S){
i64 a=S.a;int x0=S.x0;int y0=S.y0;u32 r1=S.r1;u32 r4=S.r4;u32 n1=S.n1;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{u32 t1=r4;{u32&r=t1;r=(r+0x7a)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{int t1=x0;X[0x943]=t1;}
{int t1=Y[0x6];y0=t1;}
{int t1=y0;u32 t2=r4;{u32&r=t2;r=(r+0x7a)&0xffffff;}X[toy(t2)]=t1;}
{n1=(8)&0xffffff;}
{S.ret=0x2c52b;SPILL;f_ec7_2(S);if(S.skip){S.skip=0;return;}FILL;}
{int t1=X[0x5];r1=(t1)&0xffffff;}
{int t1=Y[0x5];r4=(t1)&0xffffff;}
{int t1=Y[0x943];a=(i64)(t1)<<32;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.y0=y0;S.r1=r1;S.r4=r4;S.n1=n1;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;y0=S.y0;r1=S.r1;r4=S.r4;n1=S.n1;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2c530_1(State& S){
i64 a=S.a;int x0=S.x0;int y0=S.y0;u32 r1=S.r1;u32 r4=S.r4;u32 n1=S.n1;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{u32 t1=r4;{u32&r=t1;r=(r+0x7c)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{int t1=x0;X[0x943]=t1;}
{int t1=Y[0x6];y0=t1;}
{int t1=y0;u32 t2=r4;{u32&r=t2;r=(r+0x7c)&0xffffff;}X[toy(t2)]=t1;}
{n1=(9)&0xffffff;}
{S.ret=0x2c539;SPILL;f_ec7_1(S);if(S.skip){S.skip=0;return;}FILL;}
{int t1=X[0x5];r1=(t1)&0xffffff;}
{int t1=Y[0x5];r4=(t1)&0xffffff;}
{int t1=Y[0x943];a=(i64)(t1)<<32;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.y0=y0;S.r1=r1;S.r4=r4;S.n1=n1;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;y0=S.y0;r1=S.r1;r4=S.r4;n1=S.n1;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2c530_2(State& S){
i64 a=S.a;int x0=S.x0;int y0=S.y0;u32 r1=S.r1;u32 r4=S.r4;u32 n1=S.n1;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{u32 t1=r4;{u32&r=t1;r=(r+0x7c)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{int t1=x0;X[0x943]=t1;}
{int t1=Y[0x6];y0=t1;}
{int t1=y0;u32 t2=r4;{u32&r=t2;r=(r+0x7c)&0xffffff;}X[toy(t2)]=t1;}
{n1=(9)&0xffffff;}
{S.ret=0x2c539;SPILL;f_ec7_2(S);if(S.skip){S.skip=0;return;}FILL;}
{int t1=X[0x5];r1=(t1)&0xffffff;}
{int t1=Y[0x5];r4=(t1)&0xffffff;}
{int t1=Y[0x943];a=(i64)(t1)<<32;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.y0=y0;S.r1=r1;S.r4=r4;S.n1=n1;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;y0=S.y0;r1=S.r1;r4=S.r4;n1=S.n1;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2c53e_1(State& S){
i64 a=S.a;int x0=S.x0;int y0=S.y0;u32 r1=S.r1;u32 r4=S.r4;u32 n1=S.n1;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{u32 t1=r4;{u32&r=t1;r=(r+0x7e)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{int t1=x0;X[0x943]=t1;}
{int t1=Y[0x6];y0=t1;}
{int t1=y0;u32 t2=r4;{u32&r=t2;r=(r+0x7e)&0xffffff;}X[toy(t2)]=t1;}
{n1=(10)&0xffffff;}
{S.ret=0x2c547;SPILL;f_ec7_1(S);if(S.skip){S.skip=0;return;}FILL;}
{int t1=X[0x5];r1=(t1)&0xffffff;}
{int t1=Y[0x5];r4=(t1)&0xffffff;}
{int t1=Y[0x943];a=(i64)(t1)<<32;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.y0=y0;S.r1=r1;S.r4=r4;S.n1=n1;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;y0=S.y0;r1=S.r1;r4=S.r4;n1=S.n1;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2c53e_2(State& S){
i64 a=S.a;int x0=S.x0;int y0=S.y0;u32 r1=S.r1;u32 r4=S.r4;u32 n1=S.n1;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{u32 t1=r4;{u32&r=t1;r=(r+0x7e)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{int t1=x0;X[0x943]=t1;}
{int t1=Y[0x6];y0=t1;}
{int t1=y0;u32 t2=r4;{u32&r=t2;r=(r+0x7e)&0xffffff;}X[toy(t2)]=t1;}
{n1=(10)&0xffffff;}
{S.ret=0x2c547;SPILL;f_ec7_2(S);if(S.skip){S.skip=0;return;}FILL;}
{int t1=X[0x5];r1=(t1)&0xffffff;}
{int t1=Y[0x5];r4=(t1)&0xffffff;}
{int t1=Y[0x943];a=(i64)(t1)<<32;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.x0=x0;S.r1=r1;S.r4=r4;S.n1=n1;S.m1=m1;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL x0=S.x0;r1=S.r1;r4=S.r4;n1=S.n1;m1=S.m1;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2c54c_2(State& S){
int x0=S.x0;u32 r1=S.r1;u32 r4=S.r4;u32 n1=S.n1;u32 m1=S.m1;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;

{n1=(0)&0xffffff;}
{SPILL;f_2c56a_2(S);FILL;}
{SPILL;f_2c4d6_2(S);FILL;}
goto L2c58c;
L2c58c:;{x0=0;}
{int t1=x0;X[0x2f0c4]=t1;}
{int t1=x0;X[0x2f0c5]=t1;}
{SPILL;f_e32_2(S);FILL;}
{int t1=X[0x2f0c4];x0=t1;}
{int t1=x0;u32 t2=r1;{u32&r=t2;r=(r+0x71)&0xffffff;}X[tox(t2)]=t1;}
{int t1=X[0x2f0c5];x0=t1;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r+0x71)&0xffffff;}X[toy(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.x0=x0;S.r1=r1;S.r4=r4;S.n1=n1;S.m1=m1;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL x0=S.x0;r1=S.r1;r4=S.r4;n1=S.n1;m1=S.m1;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2c551_2(State& S){
int x0=S.x0;u32 r1=S.r1;u32 r4=S.r4;u32 n1=S.n1;u32 m1=S.m1;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;

{n1=(2)&0xffffff;}
{SPILL;f_2c56a_2(S);FILL;}
{SPILL;f_2c4e4_2(S);FILL;}
goto L2c58c;
L2c58c:;{x0=0;}
{int t1=x0;X[0x2f0c4]=t1;}
{int t1=x0;X[0x2f0c5]=t1;}
{SPILL;f_e32_2(S);FILL;}
{int t1=X[0x2f0c4];x0=t1;}
{int t1=x0;u32 t2=r1;{u32&r=t2;r=(r+0x71)&0xffffff;}X[tox(t2)]=t1;}
{int t1=X[0x2f0c5];x0=t1;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r+0x71)&0xffffff;}X[toy(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.x0=x0;S.r1=r1;S.r4=r4;S.n1=n1;S.m1=m1;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL x0=S.x0;r1=S.r1;r4=S.r4;n1=S.n1;m1=S.m1;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2c556_2(State& S){
int x0=S.x0;u32 r1=S.r1;u32 r4=S.r4;u32 n1=S.n1;u32 m1=S.m1;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;

{n1=(4)&0xffffff;}
{SPILL;f_2c56a_2(S);FILL;}
{SPILL;f_2c4f4_2(S);FILL;}
goto L2c58c;
L2c58c:;{x0=0;}
{int t1=x0;X[0x2f0c4]=t1;}
{int t1=x0;X[0x2f0c5]=t1;}
{SPILL;f_e32_2(S);FILL;}
{int t1=X[0x2f0c4];x0=t1;}
{int t1=x0;u32 t2=r1;{u32&r=t2;r=(r+0x71)&0xffffff;}X[tox(t2)]=t1;}
{int t1=X[0x2f0c5];x0=t1;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r+0x71)&0xffffff;}X[toy(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.x0=x0;S.r1=r1;S.r4=r4;S.n1=n1;S.m1=m1;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL x0=S.x0;r1=S.r1;r4=S.r4;n1=S.n1;m1=S.m1;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2c55b_2(State& S){
int x0=S.x0;u32 r1=S.r1;u32 r4=S.r4;u32 n1=S.n1;u32 m1=S.m1;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;

{n1=(8)&0xffffff;}
{SPILL;f_2c56a_2(S);FILL;}
{SPILL;f_2c522_2(S);FILL;}
goto L2c58c;
L2c58c:;{x0=0;}
{int t1=x0;X[0x2f0c4]=t1;}
{int t1=x0;X[0x2f0c5]=t1;}
{SPILL;f_e32_2(S);FILL;}
{int t1=X[0x2f0c4];x0=t1;}
{int t1=x0;u32 t2=r1;{u32&r=t2;r=(r+0x71)&0xffffff;}X[tox(t2)]=t1;}
{int t1=X[0x2f0c5];x0=t1;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r+0x71)&0xffffff;}X[toy(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.r1=r1;S.r4=r4;S.n1=n1;S.m1=m1;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;r1=S.r1;r4=S.r4;n1=S.n1;m1=S.m1;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2c560_2(State& S){
i64 a=S.a;int x0=S.x0;u32 r1=S.r1;u32 r4=S.r4;u32 n1=S.n1;u32 m1=S.m1;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;

{n1=(10)&0xffffff;}
{SPILL;f_2c56a_2(S);FILL;}
{SPILL;f_2c530_2(S);FILL;}
goto L2c58c;
L2c58c:;{x0=0;}
{int t1=x0;X[0x2f0c4]=t1;}
{int t1=x0;X[0x2f0c5]=t1;}
{SPILL;f_e32_2(S);FILL;}
{int t1=X[0x2f0c4];x0=t1;}
{int t1=x0;u32 t2=r1;{u32&r=t2;r=(r+0x71)&0xffffff;}X[tox(t2)]=t1;}
{int t1=X[0x2f0c5];x0=t1;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r+0x71)&0xffffff;}X[toy(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.x0=x0;S.r1=r1;S.r4=r4;S.n1=n1;S.m1=m1;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL x0=S.x0;r1=S.r1;r4=S.r4;n1=S.n1;m1=S.m1;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2c565_2(State& S){
int x0=S.x0;u32 r1=S.r1;u32 r4=S.r4;u32 n1=S.n1;u32 m1=S.m1;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;

{n1=(12)&0xffffff;}
{SPILL;f_2c56a_2(S);FILL;}
{SPILL;f_2c53e_2(S);FILL;}
goto L2c58c;
L2c58c:;{x0=0;}
{int t1=x0;X[0x2f0c4]=t1;}
{int t1=x0;X[0x2f0c5]=t1;}
{SPILL;f_e32_2(S);FILL;}
{int t1=X[0x2f0c4];x0=t1;}
{int t1=x0;u32 t2=r1;{u32&r=t2;r=(r+0x71)&0xffffff;}X[tox(t2)]=t1;}
{int t1=X[0x2f0c5];x0=t1;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r+0x71)&0xffffff;}X[toy(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.y0=y0;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.n1=n1;S.m0=m0;S.m1=m1;S.m2=m2;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;y0=S.y0;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;n1=S.n1;m0=S.m0;m1=S.m1;m2=S.m2;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2c56a_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int y0=S.y0;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 n1=S.n1;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{a=(i64)(192721)<<32;}
{fv=__builtin_add_overflow(a,((i64)y0*128<<9),&a);fz=fe=a;}
{x0=192748;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz!=0&&(fz<0)==fv)){a=((i64)x0<<32);}

{int t1=lim(a);r2=(t1)&0xffffff;}



{int t1=X[aty(r2)];r2=(t1)&0xffffff;}
{int t1=sx(r1);X[0x5]=t1;}
{int t1=sx(r4);Y[0x5]=t1;}
{r1=(r1+n1)&0xffffff;}
{r2=(r2+1)&0xffffff;}
{y0=0;}
{int t1=X[atx(r2)];r0=(t1)&0xffffff;}
{int t1=y0;a=0;fz=fe=0;fv=0;Y[0x6]=t1;}
{int t1=sx(r2);u32 t2=r1;{u32&r=t2;r=(r+0x72)&0xffffff;}X[tox(t2)]=t1;}
{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r+0x73)&0xffffff;}X[tox(t2)]=t1;}
{int t1=S.program(r0);b=(i64)(t1)<<32;}
{{u64 q=((i64)2130944<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if(fz!=0)goto L2c58a;
{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r+0x72)&0xffffff;}X[tox(t2)]=t1;}
{int t1=sx(r0);u32 t2=r1;{u32&r=t2;r=(r+0x73)&0xffffff;}X[tox(t2)]=t1;}
L2c58a:;{int t1=X[0x5];r1=(t1)&0xffffff;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.x0=x0;S.r1=r1;S.r4=r4;S.m1=m1;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL x0=S.x0;r1=S.r1;r4=S.r4;m1=S.m1;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2c58c_2(State& S){
int x0=S.x0;u32 r1=S.r1;u32 r4=S.r4;u32 m1=S.m1;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{x0=0;}
{int t1=x0;X[0x2f0c4]=t1;}
{int t1=x0;X[0x2f0c5]=t1;}
{SPILL;f_e32_2(S);FILL;}
{int t1=X[0x2f0c4];x0=t1;}
{int t1=x0;u32 t2=r1;{u32&r=t2;r=(r+0x71)&0xffffff;}X[tox(t2)]=t1;}
{int t1=X[0x2f0c5];x0=t1;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r+0x71)&0xffffff;}X[toy(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.n0=n0;S.n1=n1;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;n0=S.n0;n1=S.n1;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2c59b_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 n0=S.n0;u32 n1=S.n1;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L2c59b;
L128:;SPILL;return;
L2c59b:;{int t1=X[0x2f0c6];a=(i64)(t1)<<32;}
{int t1=sx(r0);X[0x2f0c6]=t1;}
{u32 t1=r4;{u32&r=t1;r=(r+0x72)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{n1=(0)&0xffffff;}
goto L2c5f3;
L2c5f3:;{int t1=x0;fz=fe=a;fv=0;X[0x944]=t1;}
if(fz!=0)goto L128;
{int t1=X[0x2caf2];a=(i64)(t1)<<32;}
{{u64 q=((i64)513<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}

{int t1=lim(a);X[0x2caf2]=t1;}
{int t1=sx(r1);X[0x5]=t1;}
{int t1=sx(r4);Y[0x5]=t1;}
{int t1=sx(r1);r0=(t1)&0xffffff;}
{r1=(r1+n1)&0xffffff;}
{SPILL;f_119(S);FILL;}
{u32 t1=r4;{u32&r=t1;r=(r+0x80)&0xffffff;}int t2=X[aty(t1)];n0=(t2)&0xffffff;}
{a=((i64)y0<<32);}
{SPILL;f_13b_2(S);FILL;}
{set1(a,(int)(a>>32)&(-1024));fz=sx(a>>32);fv=0;}

{int t1=X[0x944];int t2=lim(a);x1=t1;y0=t2;}
{u32 t1=r1;{u32&r=t1;r=(r+0x80)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{r0=(r0+n0)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x8c)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{{i64 s=a;int n=3;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;}
{fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;}
{int t1=y0;u32 t2=r1;{u32&r=t2;r=(r+0x80)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r0;{u32&r=t1;r=(r+0x8b)&0xffffff;}int t2=X[atx(t1)];r2=(t2)&0xffffff;}
{int t1=sx(r2);b=(i64)(t1)<<32;}
{fz=fe=b;fv=0;}
if(fz==0)goto L128;
{{i64 s=a;int n=3;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{b=rnd(b,0);fv=0;fz=fe=b;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=lim(b);u32 t2=r0;{u32&r=t2;r=(r+0x8c)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2-1)&0xffffff;r0=(t2)&0xffffff;}
{int t1=lim(a);y0=t1;}
{int t1=X[0x5];a=((i64)y0<<32);r1=(t1)&0xffffff;}
{int t1=Y[0x5];r4=(t1)&0xffffff;}
SPILL;S.call(r0,2);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.n0=n0;S.n1=n1;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;n0=S.n0;n1=S.n1;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2c5a3_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 n0=S.n0;u32 n1=S.n1;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L2c5a3;
L128:;SPILL;return;
L2c5a3:;{int t1=X[0x2f0c7];a=(i64)(t1)<<32;}
{int t1=sx(r0);X[0x2f0c7]=t1;}
{u32 t1=r4;{u32&r=t1;r=(r+0x74)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{n1=(1)&0xffffff;}
goto L2c5f3;
L2c5f3:;{int t1=x0;fz=fe=a;fv=0;X[0x944]=t1;}
if(fz!=0)goto L128;
{int t1=X[0x2caf2];a=(i64)(t1)<<32;}
{{u64 q=((i64)513<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}

{int t1=lim(a);X[0x2caf2]=t1;}
{int t1=sx(r1);X[0x5]=t1;}
{int t1=sx(r4);Y[0x5]=t1;}
{int t1=sx(r1);r0=(t1)&0xffffff;}
{r1=(r1+n1)&0xffffff;}
{SPILL;f_119(S);FILL;}
{u32 t1=r4;{u32&r=t1;r=(r+0x80)&0xffffff;}int t2=X[aty(t1)];n0=(t2)&0xffffff;}
{a=((i64)y0<<32);}
{SPILL;f_13b_2(S);FILL;}
{set1(a,(int)(a>>32)&(-1024));fz=sx(a>>32);fv=0;}

{int t1=X[0x944];int t2=lim(a);x1=t1;y0=t2;}
{u32 t1=r1;{u32&r=t1;r=(r+0x80)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{r0=(r0+n0)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x8c)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{{i64 s=a;int n=3;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;}
{fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;}
{int t1=y0;u32 t2=r1;{u32&r=t2;r=(r+0x80)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r0;{u32&r=t1;r=(r+0x8b)&0xffffff;}int t2=X[atx(t1)];r2=(t2)&0xffffff;}
{int t1=sx(r2);b=(i64)(t1)<<32;}
{fz=fe=b;fv=0;}
if(fz==0)goto L128;
{{i64 s=a;int n=3;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{b=rnd(b,0);fv=0;fz=fe=b;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=lim(b);u32 t2=r0;{u32&r=t2;r=(r+0x8c)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2-1)&0xffffff;r0=(t2)&0xffffff;}
{int t1=lim(a);y0=t1;}
{int t1=X[0x5];a=((i64)y0<<32);r1=(t1)&0xffffff;}
{int t1=Y[0x5];r4=(t1)&0xffffff;}
SPILL;S.call(r0,2);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.n0=n0;S.n1=n1;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;n0=S.n0;n1=S.n1;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2c5ab_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 n0=S.n0;u32 n1=S.n1;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L2c5ab;
L128:;SPILL;return;
L2c5ab:;{int t1=X[0x2f0c8];a=(i64)(t1)<<32;}
{int t1=sx(r0);X[0x2f0c8]=t1;}
{u32 t1=r4;{u32&r=t1;r=(r+0x74)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{n1=(2)&0xffffff;}
goto L2c5f3;
L2c5f3:;{int t1=x0;fz=fe=a;fv=0;X[0x944]=t1;}
if(fz!=0)goto L128;
{int t1=X[0x2caf2];a=(i64)(t1)<<32;}
{{u64 q=((i64)513<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}

{int t1=lim(a);X[0x2caf2]=t1;}
{int t1=sx(r1);X[0x5]=t1;}
{int t1=sx(r4);Y[0x5]=t1;}
{int t1=sx(r1);r0=(t1)&0xffffff;}
{r1=(r1+n1)&0xffffff;}
{SPILL;f_119(S);FILL;}
{u32 t1=r4;{u32&r=t1;r=(r+0x80)&0xffffff;}int t2=X[aty(t1)];n0=(t2)&0xffffff;}
{a=((i64)y0<<32);}
{SPILL;f_13b_2(S);FILL;}
{set1(a,(int)(a>>32)&(-1024));fz=sx(a>>32);fv=0;}

{int t1=X[0x944];int t2=lim(a);x1=t1;y0=t2;}
{u32 t1=r1;{u32&r=t1;r=(r+0x80)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{r0=(r0+n0)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x8c)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{{i64 s=a;int n=3;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;}
{fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;}
{int t1=y0;u32 t2=r1;{u32&r=t2;r=(r+0x80)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r0;{u32&r=t1;r=(r+0x8b)&0xffffff;}int t2=X[atx(t1)];r2=(t2)&0xffffff;}
{int t1=sx(r2);b=(i64)(t1)<<32;}
{fz=fe=b;fv=0;}
if(fz==0)goto L128;
{{i64 s=a;int n=3;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{b=rnd(b,0);fv=0;fz=fe=b;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=lim(b);u32 t2=r0;{u32&r=t2;r=(r+0x8c)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2-1)&0xffffff;r0=(t2)&0xffffff;}
{int t1=lim(a);y0=t1;}
{int t1=X[0x5];a=((i64)y0<<32);r1=(t1)&0xffffff;}
{int t1=Y[0x5];r4=(t1)&0xffffff;}
SPILL;S.call(r0,2);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.n0=n0;S.n1=n1;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;n0=S.n0;n1=S.n1;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2c5b3_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 n0=S.n0;u32 n1=S.n1;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L2c5b3;
L128:;SPILL;return;
L2c5b3:;{int t1=X[0x2f0c9];a=(i64)(t1)<<32;}
{int t1=sx(r0);X[0x2f0c9]=t1;}
{u32 t1=r4;{u32&r=t1;r=(r+0x76)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{n1=(3)&0xffffff;}
goto L2c5f3;
L2c5f3:;{int t1=x0;fz=fe=a;fv=0;X[0x944]=t1;}
if(fz!=0)goto L128;
{int t1=X[0x2caf2];a=(i64)(t1)<<32;}
{{u64 q=((i64)513<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}

{int t1=lim(a);X[0x2caf2]=t1;}
{int t1=sx(r1);X[0x5]=t1;}
{int t1=sx(r4);Y[0x5]=t1;}
{int t1=sx(r1);r0=(t1)&0xffffff;}
{r1=(r1+n1)&0xffffff;}
{SPILL;f_119(S);FILL;}
{u32 t1=r4;{u32&r=t1;r=(r+0x80)&0xffffff;}int t2=X[aty(t1)];n0=(t2)&0xffffff;}
{a=((i64)y0<<32);}
{SPILL;f_13b_2(S);FILL;}
{set1(a,(int)(a>>32)&(-1024));fz=sx(a>>32);fv=0;}

{int t1=X[0x944];int t2=lim(a);x1=t1;y0=t2;}
{u32 t1=r1;{u32&r=t1;r=(r+0x80)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{r0=(r0+n0)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x8c)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{{i64 s=a;int n=3;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;}
{fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;}
{int t1=y0;u32 t2=r1;{u32&r=t2;r=(r+0x80)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r0;{u32&r=t1;r=(r+0x8b)&0xffffff;}int t2=X[atx(t1)];r2=(t2)&0xffffff;}
{int t1=sx(r2);b=(i64)(t1)<<32;}
{fz=fe=b;fv=0;}
if(fz==0)goto L128;
{{i64 s=a;int n=3;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{b=rnd(b,0);fv=0;fz=fe=b;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=lim(b);u32 t2=r0;{u32&r=t2;r=(r+0x8c)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2-1)&0xffffff;r0=(t2)&0xffffff;}
{int t1=lim(a);y0=t1;}
{int t1=X[0x5];a=((i64)y0<<32);r1=(t1)&0xffffff;}
{int t1=Y[0x5];r4=(t1)&0xffffff;}
SPILL;S.call(r0,2);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.n0=n0;S.n1=n1;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;n0=S.n0;n1=S.n1;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2c5bb_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 n0=S.n0;u32 n1=S.n1;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L2c5bb;
L128:;SPILL;return;
L2c5bb:;{int t1=X[0x2f0ca];a=(i64)(t1)<<32;}
{int t1=sx(r0);X[0x2f0ca]=t1;}
{u32 t1=r4;{u32&r=t1;r=(r+0x76)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{n1=(4)&0xffffff;}
goto L2c5f3;
L2c5f3:;{int t1=x0;fz=fe=a;fv=0;X[0x944]=t1;}
if(fz!=0)goto L128;
{int t1=X[0x2caf2];a=(i64)(t1)<<32;}
{{u64 q=((i64)513<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}

{int t1=lim(a);X[0x2caf2]=t1;}
{int t1=sx(r1);X[0x5]=t1;}
{int t1=sx(r4);Y[0x5]=t1;}
{int t1=sx(r1);r0=(t1)&0xffffff;}
{r1=(r1+n1)&0xffffff;}
{SPILL;f_119(S);FILL;}
{u32 t1=r4;{u32&r=t1;r=(r+0x80)&0xffffff;}int t2=X[aty(t1)];n0=(t2)&0xffffff;}
{a=((i64)y0<<32);}
{SPILL;f_13b_2(S);FILL;}
{set1(a,(int)(a>>32)&(-1024));fz=sx(a>>32);fv=0;}

{int t1=X[0x944];int t2=lim(a);x1=t1;y0=t2;}
{u32 t1=r1;{u32&r=t1;r=(r+0x80)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{r0=(r0+n0)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x8c)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{{i64 s=a;int n=3;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;}
{fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;}
{int t1=y0;u32 t2=r1;{u32&r=t2;r=(r+0x80)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r0;{u32&r=t1;r=(r+0x8b)&0xffffff;}int t2=X[atx(t1)];r2=(t2)&0xffffff;}
{int t1=sx(r2);b=(i64)(t1)<<32;}
{fz=fe=b;fv=0;}
if(fz==0)goto L128;
{{i64 s=a;int n=3;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{b=rnd(b,0);fv=0;fz=fe=b;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=lim(b);u32 t2=r0;{u32&r=t2;r=(r+0x8c)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2-1)&0xffffff;r0=(t2)&0xffffff;}
{int t1=lim(a);y0=t1;}
{int t1=X[0x5];a=((i64)y0<<32);r1=(t1)&0xffffff;}
{int t1=Y[0x5];r4=(t1)&0xffffff;}
SPILL;S.call(r0,2);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.n0=n0;S.n1=n1;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;n0=S.n0;n1=S.n1;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2c5c3_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 n0=S.n0;u32 n1=S.n1;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L2c5c3;
L128:;SPILL;return;
L2c5c3:;{int t1=X[0x2f0cb];a=(i64)(t1)<<32;}
{int t1=sx(r0);X[0x2f0cb]=t1;}
{u32 t1=r4;{u32&r=t1;r=(r+0x76)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{n1=(5)&0xffffff;}
goto L2c5f3;
L2c5f3:;{int t1=x0;fz=fe=a;fv=0;X[0x944]=t1;}
if(fz!=0)goto L128;
{int t1=X[0x2caf2];a=(i64)(t1)<<32;}
{{u64 q=((i64)513<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}

{int t1=lim(a);X[0x2caf2]=t1;}
{int t1=sx(r1);X[0x5]=t1;}
{int t1=sx(r4);Y[0x5]=t1;}
{int t1=sx(r1);r0=(t1)&0xffffff;}
{r1=(r1+n1)&0xffffff;}
{SPILL;f_119(S);FILL;}
{u32 t1=r4;{u32&r=t1;r=(r+0x80)&0xffffff;}int t2=X[aty(t1)];n0=(t2)&0xffffff;}
{a=((i64)y0<<32);}
{SPILL;f_13b_2(S);FILL;}
{set1(a,(int)(a>>32)&(-1024));fz=sx(a>>32);fv=0;}

{int t1=X[0x944];int t2=lim(a);x1=t1;y0=t2;}
{u32 t1=r1;{u32&r=t1;r=(r+0x80)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{r0=(r0+n0)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x8c)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{{i64 s=a;int n=3;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;}
{fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;}
{int t1=y0;u32 t2=r1;{u32&r=t2;r=(r+0x80)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r0;{u32&r=t1;r=(r+0x8b)&0xffffff;}int t2=X[atx(t1)];r2=(t2)&0xffffff;}
{int t1=sx(r2);b=(i64)(t1)<<32;}
{fz=fe=b;fv=0;}
if(fz==0)goto L128;
{{i64 s=a;int n=3;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{b=rnd(b,0);fv=0;fz=fe=b;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=lim(b);u32 t2=r0;{u32&r=t2;r=(r+0x8c)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2-1)&0xffffff;r0=(t2)&0xffffff;}
{int t1=lim(a);y0=t1;}
{int t1=X[0x5];a=((i64)y0<<32);r1=(t1)&0xffffff;}
{int t1=Y[0x5];r4=(t1)&0xffffff;}
SPILL;S.call(r0,2);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.n0=n0;S.n1=n1;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;n0=S.n0;n1=S.n1;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2c5cb_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 n0=S.n0;u32 n1=S.n1;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L2c5cb;
L128:;SPILL;return;
L2c5cb:;{int t1=X[0x2f0cc];a=(i64)(t1)<<32;}
{int t1=sx(r0);X[0x2f0cc]=t1;}
{u32 t1=r4;{u32&r=t1;r=(r+0x78)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{n1=(6)&0xffffff;}
goto L2c5f3;
L2c5f3:;{int t1=x0;fz=fe=a;fv=0;X[0x944]=t1;}
if(fz!=0)goto L128;
{int t1=X[0x2caf2];a=(i64)(t1)<<32;}
{{u64 q=((i64)513<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}

{int t1=lim(a);X[0x2caf2]=t1;}
{int t1=sx(r1);X[0x5]=t1;}
{int t1=sx(r4);Y[0x5]=t1;}
{int t1=sx(r1);r0=(t1)&0xffffff;}
{r1=(r1+n1)&0xffffff;}
{SPILL;f_119(S);FILL;}
{u32 t1=r4;{u32&r=t1;r=(r+0x80)&0xffffff;}int t2=X[aty(t1)];n0=(t2)&0xffffff;}
{a=((i64)y0<<32);}
{SPILL;f_13b_2(S);FILL;}
{set1(a,(int)(a>>32)&(-1024));fz=sx(a>>32);fv=0;}

{int t1=X[0x944];int t2=lim(a);x1=t1;y0=t2;}
{u32 t1=r1;{u32&r=t1;r=(r+0x80)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{r0=(r0+n0)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x8c)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{{i64 s=a;int n=3;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;}
{fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;}
{int t1=y0;u32 t2=r1;{u32&r=t2;r=(r+0x80)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r0;{u32&r=t1;r=(r+0x8b)&0xffffff;}int t2=X[atx(t1)];r2=(t2)&0xffffff;}
{int t1=sx(r2);b=(i64)(t1)<<32;}
{fz=fe=b;fv=0;}
if(fz==0)goto L128;
{{i64 s=a;int n=3;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{b=rnd(b,0);fv=0;fz=fe=b;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=lim(b);u32 t2=r0;{u32&r=t2;r=(r+0x8c)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2-1)&0xffffff;r0=(t2)&0xffffff;}
{int t1=lim(a);y0=t1;}
{int t1=X[0x5];a=((i64)y0<<32);r1=(t1)&0xffffff;}
{int t1=Y[0x5];r4=(t1)&0xffffff;}
SPILL;S.call(r0,2);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.n0=n0;S.n1=n1;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;n0=S.n0;n1=S.n1;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2c5d3_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 n0=S.n0;u32 n1=S.n1;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L2c5d3;
L128:;SPILL;return;
L2c5d3:;{int t1=X[0x2f0cd];a=(i64)(t1)<<32;}
{int t1=sx(r0);X[0x2f0cd]=t1;}
{u32 t1=r4;{u32&r=t1;r=(r+0x79)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{n1=(7)&0xffffff;}
goto L2c5f3;
L2c5f3:;{int t1=x0;fz=fe=a;fv=0;X[0x944]=t1;}
if(fz!=0)goto L128;
{int t1=X[0x2caf2];a=(i64)(t1)<<32;}
{{u64 q=((i64)513<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}

{int t1=lim(a);X[0x2caf2]=t1;}
{int t1=sx(r1);X[0x5]=t1;}
{int t1=sx(r4);Y[0x5]=t1;}
{int t1=sx(r1);r0=(t1)&0xffffff;}
{r1=(r1+n1)&0xffffff;}
{SPILL;f_119(S);FILL;}
{u32 t1=r4;{u32&r=t1;r=(r+0x80)&0xffffff;}int t2=X[aty(t1)];n0=(t2)&0xffffff;}
{a=((i64)y0<<32);}
{SPILL;f_13b_2(S);FILL;}
{set1(a,(int)(a>>32)&(-1024));fz=sx(a>>32);fv=0;}

{int t1=X[0x944];int t2=lim(a);x1=t1;y0=t2;}
{u32 t1=r1;{u32&r=t1;r=(r+0x80)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{r0=(r0+n0)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x8c)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{{i64 s=a;int n=3;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;}
{fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;}
{int t1=y0;u32 t2=r1;{u32&r=t2;r=(r+0x80)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r0;{u32&r=t1;r=(r+0x8b)&0xffffff;}int t2=X[atx(t1)];r2=(t2)&0xffffff;}
{int t1=sx(r2);b=(i64)(t1)<<32;}
{fz=fe=b;fv=0;}
if(fz==0)goto L128;
{{i64 s=a;int n=3;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{b=rnd(b,0);fv=0;fz=fe=b;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=lim(b);u32 t2=r0;{u32&r=t2;r=(r+0x8c)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2-1)&0xffffff;r0=(t2)&0xffffff;}
{int t1=lim(a);y0=t1;}
{int t1=X[0x5];a=((i64)y0<<32);r1=(t1)&0xffffff;}
{int t1=Y[0x5];r4=(t1)&0xffffff;}
SPILL;S.call(r0,2);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.n0=n0;S.n1=n1;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;n0=S.n0;n1=S.n1;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2c5db_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 n0=S.n0;u32 n1=S.n1;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L2c5db;
L128:;SPILL;return;
L2c5db:;{int t1=X[0x2f0ce];a=(i64)(t1)<<32;}
{int t1=sx(r0);X[0x2f0ce]=t1;}
{u32 t1=r4;{u32&r=t1;r=(r+0x7a)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{n1=(8)&0xffffff;}
goto L2c5f3;
L2c5f3:;{int t1=x0;fz=fe=a;fv=0;X[0x944]=t1;}
if(fz!=0)goto L128;
{int t1=X[0x2caf2];a=(i64)(t1)<<32;}
{{u64 q=((i64)513<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}

{int t1=lim(a);X[0x2caf2]=t1;}
{int t1=sx(r1);X[0x5]=t1;}
{int t1=sx(r4);Y[0x5]=t1;}
{int t1=sx(r1);r0=(t1)&0xffffff;}
{r1=(r1+n1)&0xffffff;}
{SPILL;f_119(S);FILL;}
{u32 t1=r4;{u32&r=t1;r=(r+0x80)&0xffffff;}int t2=X[aty(t1)];n0=(t2)&0xffffff;}
{a=((i64)y0<<32);}
{SPILL;f_13b_2(S);FILL;}
{set1(a,(int)(a>>32)&(-1024));fz=sx(a>>32);fv=0;}

{int t1=X[0x944];int t2=lim(a);x1=t1;y0=t2;}
{u32 t1=r1;{u32&r=t1;r=(r+0x80)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{r0=(r0+n0)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x8c)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{{i64 s=a;int n=3;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;}
{fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;}
{int t1=y0;u32 t2=r1;{u32&r=t2;r=(r+0x80)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r0;{u32&r=t1;r=(r+0x8b)&0xffffff;}int t2=X[atx(t1)];r2=(t2)&0xffffff;}
{int t1=sx(r2);b=(i64)(t1)<<32;}
{fz=fe=b;fv=0;}
if(fz==0)goto L128;
{{i64 s=a;int n=3;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{b=rnd(b,0);fv=0;fz=fe=b;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=lim(b);u32 t2=r0;{u32&r=t2;r=(r+0x8c)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2-1)&0xffffff;r0=(t2)&0xffffff;}
{int t1=lim(a);y0=t1;}
{int t1=X[0x5];a=((i64)y0<<32);r1=(t1)&0xffffff;}
{int t1=Y[0x5];r4=(t1)&0xffffff;}
SPILL;S.call(r0,2);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.n0=n0;S.n1=n1;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;n0=S.n0;n1=S.n1;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2c5e3_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 n0=S.n0;u32 n1=S.n1;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L2c5e3;
L128:;SPILL;return;
L2c5e3:;{int t1=X[0x2f0cf];a=(i64)(t1)<<32;}
{int t1=sx(r0);X[0x2f0cf]=t1;}
{u32 t1=r4;{u32&r=t1;r=(r+0x7c)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{n1=(9)&0xffffff;}
goto L2c5f3;
L2c5f3:;{int t1=x0;fz=fe=a;fv=0;X[0x944]=t1;}
if(fz!=0)goto L128;
{int t1=X[0x2caf2];a=(i64)(t1)<<32;}
{{u64 q=((i64)513<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}

{int t1=lim(a);X[0x2caf2]=t1;}
{int t1=sx(r1);X[0x5]=t1;}
{int t1=sx(r4);Y[0x5]=t1;}
{int t1=sx(r1);r0=(t1)&0xffffff;}
{r1=(r1+n1)&0xffffff;}
{SPILL;f_119(S);FILL;}
{u32 t1=r4;{u32&r=t1;r=(r+0x80)&0xffffff;}int t2=X[aty(t1)];n0=(t2)&0xffffff;}
{a=((i64)y0<<32);}
{SPILL;f_13b_2(S);FILL;}
{set1(a,(int)(a>>32)&(-1024));fz=sx(a>>32);fv=0;}

{int t1=X[0x944];int t2=lim(a);x1=t1;y0=t2;}
{u32 t1=r1;{u32&r=t1;r=(r+0x80)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{r0=(r0+n0)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x8c)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{{i64 s=a;int n=3;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;}
{fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;}
{int t1=y0;u32 t2=r1;{u32&r=t2;r=(r+0x80)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r0;{u32&r=t1;r=(r+0x8b)&0xffffff;}int t2=X[atx(t1)];r2=(t2)&0xffffff;}
{int t1=sx(r2);b=(i64)(t1)<<32;}
{fz=fe=b;fv=0;}
if(fz==0)goto L128;
{{i64 s=a;int n=3;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{b=rnd(b,0);fv=0;fz=fe=b;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=lim(b);u32 t2=r0;{u32&r=t2;r=(r+0x8c)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2-1)&0xffffff;r0=(t2)&0xffffff;}
{int t1=lim(a);y0=t1;}
{int t1=X[0x5];a=((i64)y0<<32);r1=(t1)&0xffffff;}
{int t1=Y[0x5];r4=(t1)&0xffffff;}
SPILL;S.call(r0,2);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.n0=n0;S.n1=n1;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;n0=S.n0;n1=S.n1;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2c5eb_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 n0=S.n0;u32 n1=S.n1;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L2c5eb;
L128:;SPILL;return;
L2c5eb:;{int t1=X[0x2f0d0];a=(i64)(t1)<<32;}
{int t1=sx(r0);X[0x2f0d0]=t1;}
{u32 t1=r4;{u32&r=t1;r=(r+0x7e)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{n1=(10)&0xffffff;}
goto L2c5f3;
L2c5f3:;{int t1=x0;fz=fe=a;fv=0;X[0x944]=t1;}
if(fz!=0)goto L128;
{int t1=X[0x2caf2];a=(i64)(t1)<<32;}
{{u64 q=((i64)513<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}

{int t1=lim(a);X[0x2caf2]=t1;}
{int t1=sx(r1);X[0x5]=t1;}
{int t1=sx(r4);Y[0x5]=t1;}
{int t1=sx(r1);r0=(t1)&0xffffff;}
{r1=(r1+n1)&0xffffff;}
{SPILL;f_119(S);FILL;}
{u32 t1=r4;{u32&r=t1;r=(r+0x80)&0xffffff;}int t2=X[aty(t1)];n0=(t2)&0xffffff;}
{a=((i64)y0<<32);}
{SPILL;f_13b_2(S);FILL;}
{set1(a,(int)(a>>32)&(-1024));fz=sx(a>>32);fv=0;}

{int t1=X[0x944];int t2=lim(a);x1=t1;y0=t2;}
{u32 t1=r1;{u32&r=t1;r=(r+0x80)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{r0=(r0+n0)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x8c)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{{i64 s=a;int n=3;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;}
{fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;}
{int t1=y0;u32 t2=r1;{u32&r=t2;r=(r+0x80)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r0;{u32&r=t1;r=(r+0x8b)&0xffffff;}int t2=X[atx(t1)];r2=(t2)&0xffffff;}
{int t1=sx(r2);b=(i64)(t1)<<32;}
{fz=fe=b;fv=0;}
if(fz==0)goto L128;
{{i64 s=a;int n=3;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{b=rnd(b,0);fv=0;fz=fe=b;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=lim(b);u32 t2=r0;{u32&r=t2;r=(r+0x8c)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2-1)&0xffffff;r0=(t2)&0xffffff;}
{int t1=lim(a);y0=t1;}
{int t1=X[0x5];a=((i64)y0<<32);r1=(t1)&0xffffff;}
{int t1=Y[0x5];r4=(t1)&0xffffff;}
SPILL;S.call(r0,2);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.n0=n0;S.n1=n1;S.n5=n5;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;n0=S.n0;n1=S.n1;n5=S.n5;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2c624_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 n0=S.n0;u32 n1=S.n1;u32 n5=S.n5;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc2c6b5=0;int lc2c6c2=0;
goto L2c624;
L2c58c:;{x0=0;}
{int t1=x0;X[0x2f0c4]=t1;}
{int t1=x0;X[0x2f0c5]=t1;}
{SPILL;f_e32_2(S);FILL;}
{int t1=X[0x2f0c4];x0=t1;}
{int t1=x0;u32 t2=r1;{u32&r=t2;r=(r+0x71)&0xffffff;}X[tox(t2)]=t1;}
{int t1=X[0x2f0c5];x0=t1;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r+0x71)&0xffffff;}X[toy(t2)]=t1;}
SPILL;return;
L2c624:;
{u32 t1=r4;{u32&r=t1;r=(r+0x72)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{n1=(0)&0xffffff;}
goto L2c666;
L2c65b:;{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x8b)&0xffffff;}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x8c)&0xffffff;}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r5;{u32&r=t2;r=(r+0x8c)&0xffffff;}X[toy(t2)]=t1;}
{u32 t1=r5;{u32&r=t1;r=(r+0x8b)&0xffffff;}int t2=X[aty(t1)];y0=t2;}
{r2=(r2-1)&0xffffff;}
{int t1=y0;u32 t2=r2;r2=(r2+1)&0xffffff;X[tox(t2)]=t1;}
goto L2c690;
L2c666:;{int t1=x0;X[0x943]=t1;}
{int t1=y0;Y[0x6]=t1;}
{int t1=sx(r1);X[0x5]=t1;}
{int t1=sx(r4);Y[0x5]=t1;}
{int t1=sx(r1);r0=(t1)&0xffffff;}
{int t1=sx(r4);r5=(t1)&0xffffff;}
{r1=(r1+n1)&0xffffff;}
{SPILL;f_119(S);FILL;}
{u32 t1=r4;{u32&r=t1;r=(r+0x80)&0xffffff;}int t2=X[aty(t1)];n0=(t2)&0xffffff;}
{int t1=sx(n0);n5=(t1)&0xffffff;}
{int t1=sx(r1);Y[0x944]=t1;}
{r0=(r0+n0)&0xffffff;}
{r5=(r5+n5)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x8b)&0xffffff;}int t2=X[atx(t1)];r2=(t2)&0xffffff;}
{int t1=sx(r2);a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;}
if(fz==0)goto L2c697;
{u32 t1=r5;{u32&r=t1;r=(r+0x8c)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{x0=0;}
{int t1=lim(a);u32 t2=r5;{u32&r=t2;r=(r+0x8c)&0xffffff;}X[toy(t2)]=t1;}
if((fz==0||(fz<0)!=fv))goto L2c65b;
{u32 t1=r0;{u32&r=t1;r=(r+0x8c)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{u32 t1=r1;{u32&r=t1;r=(r+0x80)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=X[0x943];x1=t1;}
{{i64 s=a;int n=3;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;}
{{i64 s=a;int n=3;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{b=rnd(b,0);fv=0;fz=fe=b;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=lim(b);u32 t2=r0;{u32&r=t2;r=(r+0x8c)&0xffffff;}X[tox(t2)]=t1;}
{int t1=lim(a);y0=t1;}
L2c690:;{u32 t1=r2;int t2=X[atx(t1)];r2=(r2-1)&0xffffff;r0=(t2)&0xffffff;}
{int t1=X[0x5];r1=(t1)&0xffffff;}
{int t1=Y[0x5];r4=(t1)&0xffffff;}
{SPILL;f_2c4a3_2(S);FILL;}
{a=((i64)y0<<32);}
{S.ret=0x2c697;SPILL;S.call(r0,2);if(S.skip){S.skip=0;return;}FILL;}
L2c697:;{int t1=Y[0x6];y0=t1;}
{a=(i64)(192749)<<32;}
{fv=__builtin_add_overflow(a,((i64)y0*128<<9),&a);fz=fe=a;}
{x0=192871;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz!=0&&(fz<0)==fv)){a=((i64)x0<<32);}

{int t1=lim(a);r2=(t1)&0xffffff;}



{int t1=X[aty(r2)];r2=(t1)&0xffffff;}



{u32 t1=r2;int t2=X[atx(t1)];r2=(r2+1)&0xffffff;y0=t2;}
{int t1=y0;Y[0x943]=t1;}
{int t1=X[0x5];r0=(t1)&0xffffff;}
{int t1=Y[0x5];r5=(t1)&0xffffff;}
{n0=(2)&0xffffff;}
{int t1=sx(n0);n5=(t1)&0xffffff;}
{int t1=Y[0x944];r1=(t1)&0xffffff;}
{SPILL;f_119(S);FILL;}
{b=0;fz=fe=0;fv=0;y1=2;}
{int t1=sx(r2);x0=t1;}
lc2c6b5=11;if(!lc2c6b5)goto L2c6c0;
L2c6b7:;{u32 t1=r0;{u32&r=t1;r=(r+0x8b)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0)goto L2c6bd;
lc2c6b5=1;
goto L2c6d5;
L2c6bd:;{r0=(r0+n0)&0xffffff;}
{r5=(r5+n5)&0xffffff;}
{{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;} E2c6b5:if(--lc2c6b5>0)goto L2c6b7;
L2c6c0:;{int t1=X[0x5];r0=(t1)&0xffffff;}
{int t1=Y[0x5];b=0;fz=fe=0;fv=0;r5=(t1)&0xffffff;}
lc2c6c2=11;if(!lc2c6c2)goto L2c6cd;
L2c6c4:;{u32 t1=r0;{u32&r=t1;r=(r+0x8b)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{fz=fe=a;fv=0;}
if(fz!=0)goto L2c6ca;
lc2c6c2=1;
goto L2c6ce;
L2c6ca:;{r0=(r0+n0)&0xffffff;}
{r5=(r5+n5)&0xffffff;}
{{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;} E2c6c2:if(--lc2c6c2>0)goto L2c6c4;
L2c6cd:;goto L2c6cd;
L2c6ce:;{int t1=Y[0x943];y0=t1;}
{a=((i64)y0*1048576<<9);fv=0;fz=fe=a;}
{int t1=y0;u32 t2=r5;{u32&r=t2;r=(r+0x8b)&0xffffff;}X[toy(t2)]=t1;}
{int t1=lim(a);u32 t2=r0;{u32&r=t2;r=(r+0x8c)&0xffffff;}X[tox(t2)]=t1;}
L2c6d5:;{int t1=lim(b);u32 t2=r4;{u32&r=t2;r=(r+0x80)&0xffffff;}X[toy(t2)]=t1;}
{int t1=sx(r2);u32 t2=r0;{u32&r=t2;r=(r+0x8b)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r5;{u32&r=t1;r=(r+0x8c)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}

{int t1=lim(a);u32 t2=r5;{u32&r=t2;r=(r+0x8c)&0xffffff;}X[toy(t2)]=t1;}
{u32 t1=r0;{u32&r=t1;r=(r+0x8c)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{u32 t1=r1;{u32&r=t1;r=(r+0x80)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=X[0x943];x1=t1;}
{{i64 s=a;int n=3;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{fv=__builtin_add_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;}
{{i64 s=a;int n=3;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{b=rnd(b,0);fv=0;fz=fe=b;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=lim(b);u32 t2=r0;{u32&r=t2;r=(r+0x8c)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2-1)&0xffffff;r0=(t2)&0xffffff;}
{int t1=lim(a);y0=t1;}
{int t1=X[0x5];r1=(t1)&0xffffff;}
{int t1=Y[0x5];r4=(t1)&0xffffff;}
{SPILL;f_2c4a3_2(S);FILL;}
{a=((i64)y0<<32);}
{S.ret=0x2c6f4;SPILL;S.call(r0,2);if(S.skip){S.skip=0;return;}FILL;}
{int t1=X[0x5];r1=(t1)&0xffffff;}
{int t1=Y[0x5];r4=(t1)&0xffffff;}
goto L2c58c;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.n0=n0;S.n1=n1;S.n5=n5;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;n0=S.n0;n1=S.n1;n5=S.n5;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2c629_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 n0=S.n0;u32 n1=S.n1;u32 n5=S.n5;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc2c6b5=0;int lc2c6c2=0;
goto L2c629;
L2c58c:;{x0=0;}
{int t1=x0;X[0x2f0c4]=t1;}
{int t1=x0;X[0x2f0c5]=t1;}
{SPILL;f_e32_2(S);FILL;}
{int t1=X[0x2f0c4];x0=t1;}
{int t1=x0;u32 t2=r1;{u32&r=t2;r=(r+0x71)&0xffffff;}X[tox(t2)]=t1;}
{int t1=X[0x2f0c5];x0=t1;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r+0x71)&0xffffff;}X[toy(t2)]=t1;}
SPILL;return;
L2c629:;
{u32 t1=r4;{u32&r=t1;r=(r+0x74)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{n1=(1)&0xffffff;}
goto L2c666;
L2c65b:;{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x8b)&0xffffff;}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x8c)&0xffffff;}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r5;{u32&r=t2;r=(r+0x8c)&0xffffff;}X[toy(t2)]=t1;}
{u32 t1=r5;{u32&r=t1;r=(r+0x8b)&0xffffff;}int t2=X[aty(t1)];y0=t2;}
{r2=(r2-1)&0xffffff;}
{int t1=y0;u32 t2=r2;r2=(r2+1)&0xffffff;X[tox(t2)]=t1;}
goto L2c690;
L2c666:;{int t1=x0;X[0x943]=t1;}
{int t1=y0;Y[0x6]=t1;}
{int t1=sx(r1);X[0x5]=t1;}
{int t1=sx(r4);Y[0x5]=t1;}
{int t1=sx(r1);r0=(t1)&0xffffff;}
{int t1=sx(r4);r5=(t1)&0xffffff;}
{r1=(r1+n1)&0xffffff;}
{SPILL;f_119(S);FILL;}
{u32 t1=r4;{u32&r=t1;r=(r+0x80)&0xffffff;}int t2=X[aty(t1)];n0=(t2)&0xffffff;}
{int t1=sx(n0);n5=(t1)&0xffffff;}
{int t1=sx(r1);Y[0x944]=t1;}
{r0=(r0+n0)&0xffffff;}
{r5=(r5+n5)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x8b)&0xffffff;}int t2=X[atx(t1)];r2=(t2)&0xffffff;}
{int t1=sx(r2);a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;}
if(fz==0)goto L2c697;
{u32 t1=r5;{u32&r=t1;r=(r+0x8c)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{x0=0;}
{int t1=lim(a);u32 t2=r5;{u32&r=t2;r=(r+0x8c)&0xffffff;}X[toy(t2)]=t1;}
if((fz==0||(fz<0)!=fv))goto L2c65b;
{u32 t1=r0;{u32&r=t1;r=(r+0x8c)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{u32 t1=r1;{u32&r=t1;r=(r+0x80)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=X[0x943];x1=t1;}
{{i64 s=a;int n=3;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;}
{{i64 s=a;int n=3;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{b=rnd(b,0);fv=0;fz=fe=b;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=lim(b);u32 t2=r0;{u32&r=t2;r=(r+0x8c)&0xffffff;}X[tox(t2)]=t1;}
{int t1=lim(a);y0=t1;}
L2c690:;{u32 t1=r2;int t2=X[atx(t1)];r2=(r2-1)&0xffffff;r0=(t2)&0xffffff;}
{int t1=X[0x5];r1=(t1)&0xffffff;}
{int t1=Y[0x5];r4=(t1)&0xffffff;}
{SPILL;f_2c4a3_2(S);FILL;}
{a=((i64)y0<<32);}
{S.ret=0x2c697;SPILL;S.call(r0,2);if(S.skip){S.skip=0;return;}FILL;}
L2c697:;{int t1=Y[0x6];y0=t1;}
{a=(i64)(192749)<<32;}
{fv=__builtin_add_overflow(a,((i64)y0*128<<9),&a);fz=fe=a;}
{x0=192871;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz!=0&&(fz<0)==fv)){a=((i64)x0<<32);}

{int t1=lim(a);r2=(t1)&0xffffff;}



{int t1=X[aty(r2)];r2=(t1)&0xffffff;}



{u32 t1=r2;int t2=X[atx(t1)];r2=(r2+1)&0xffffff;y0=t2;}
{int t1=y0;Y[0x943]=t1;}
{int t1=X[0x5];r0=(t1)&0xffffff;}
{int t1=Y[0x5];r5=(t1)&0xffffff;}
{n0=(2)&0xffffff;}
{int t1=sx(n0);n5=(t1)&0xffffff;}
{int t1=Y[0x944];r1=(t1)&0xffffff;}
{SPILL;f_119(S);FILL;}
{b=0;fz=fe=0;fv=0;y1=2;}
{int t1=sx(r2);x0=t1;}
lc2c6b5=11;if(!lc2c6b5)goto L2c6c0;
L2c6b7:;{u32 t1=r0;{u32&r=t1;r=(r+0x8b)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0)goto L2c6bd;
lc2c6b5=1;
goto L2c6d5;
L2c6bd:;{r0=(r0+n0)&0xffffff;}
{r5=(r5+n5)&0xffffff;}
{{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;} E2c6b5:if(--lc2c6b5>0)goto L2c6b7;
L2c6c0:;{int t1=X[0x5];r0=(t1)&0xffffff;}
{int t1=Y[0x5];b=0;fz=fe=0;fv=0;r5=(t1)&0xffffff;}
lc2c6c2=11;if(!lc2c6c2)goto L2c6cd;
L2c6c4:;{u32 t1=r0;{u32&r=t1;r=(r+0x8b)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{fz=fe=a;fv=0;}
if(fz!=0)goto L2c6ca;
lc2c6c2=1;
goto L2c6ce;
L2c6ca:;{r0=(r0+n0)&0xffffff;}
{r5=(r5+n5)&0xffffff;}
{{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;} E2c6c2:if(--lc2c6c2>0)goto L2c6c4;
L2c6cd:;goto L2c6cd;
L2c6ce:;{int t1=Y[0x943];y0=t1;}
{a=((i64)y0*1048576<<9);fv=0;fz=fe=a;}
{int t1=y0;u32 t2=r5;{u32&r=t2;r=(r+0x8b)&0xffffff;}X[toy(t2)]=t1;}
{int t1=lim(a);u32 t2=r0;{u32&r=t2;r=(r+0x8c)&0xffffff;}X[tox(t2)]=t1;}
L2c6d5:;{int t1=lim(b);u32 t2=r4;{u32&r=t2;r=(r+0x80)&0xffffff;}X[toy(t2)]=t1;}
{int t1=sx(r2);u32 t2=r0;{u32&r=t2;r=(r+0x8b)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r5;{u32&r=t1;r=(r+0x8c)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}

{int t1=lim(a);u32 t2=r5;{u32&r=t2;r=(r+0x8c)&0xffffff;}X[toy(t2)]=t1;}
{u32 t1=r0;{u32&r=t1;r=(r+0x8c)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{u32 t1=r1;{u32&r=t1;r=(r+0x80)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=X[0x943];x1=t1;}
{{i64 s=a;int n=3;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{fv=__builtin_add_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;}
{{i64 s=a;int n=3;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{b=rnd(b,0);fv=0;fz=fe=b;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=lim(b);u32 t2=r0;{u32&r=t2;r=(r+0x8c)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2-1)&0xffffff;r0=(t2)&0xffffff;}
{int t1=lim(a);y0=t1;}
{int t1=X[0x5];r1=(t1)&0xffffff;}
{int t1=Y[0x5];r4=(t1)&0xffffff;}
{SPILL;f_2c4a3_2(S);FILL;}
{a=((i64)y0<<32);}
{S.ret=0x2c6f4;SPILL;S.call(r0,2);if(S.skip){S.skip=0;return;}FILL;}
{int t1=X[0x5];r1=(t1)&0xffffff;}
{int t1=Y[0x5];r4=(t1)&0xffffff;}
goto L2c58c;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.n0=n0;S.n1=n1;S.n5=n5;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;n0=S.n0;n1=S.n1;n5=S.n5;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2c62e_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 n0=S.n0;u32 n1=S.n1;u32 n5=S.n5;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc2c6b5=0;int lc2c6c2=0;
goto L2c62e;
L2c58c:;{x0=0;}
{int t1=x0;X[0x2f0c4]=t1;}
{int t1=x0;X[0x2f0c5]=t1;}
{SPILL;f_e32_2(S);FILL;}
{int t1=X[0x2f0c4];x0=t1;}
{int t1=x0;u32 t2=r1;{u32&r=t2;r=(r+0x71)&0xffffff;}X[tox(t2)]=t1;}
{int t1=X[0x2f0c5];x0=t1;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r+0x71)&0xffffff;}X[toy(t2)]=t1;}
SPILL;return;
L2c62e:;
{u32 t1=r4;{u32&r=t1;r=(r+0x74)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{n1=(2)&0xffffff;}
goto L2c666;
L2c65b:;{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x8b)&0xffffff;}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x8c)&0xffffff;}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r5;{u32&r=t2;r=(r+0x8c)&0xffffff;}X[toy(t2)]=t1;}
{u32 t1=r5;{u32&r=t1;r=(r+0x8b)&0xffffff;}int t2=X[aty(t1)];y0=t2;}
{r2=(r2-1)&0xffffff;}
{int t1=y0;u32 t2=r2;r2=(r2+1)&0xffffff;X[tox(t2)]=t1;}
goto L2c690;
L2c666:;{int t1=x0;X[0x943]=t1;}
{int t1=y0;Y[0x6]=t1;}
{int t1=sx(r1);X[0x5]=t1;}
{int t1=sx(r4);Y[0x5]=t1;}
{int t1=sx(r1);r0=(t1)&0xffffff;}
{int t1=sx(r4);r5=(t1)&0xffffff;}
{r1=(r1+n1)&0xffffff;}
{SPILL;f_119(S);FILL;}
{u32 t1=r4;{u32&r=t1;r=(r+0x80)&0xffffff;}int t2=X[aty(t1)];n0=(t2)&0xffffff;}
{int t1=sx(n0);n5=(t1)&0xffffff;}
{int t1=sx(r1);Y[0x944]=t1;}
{r0=(r0+n0)&0xffffff;}
{r5=(r5+n5)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x8b)&0xffffff;}int t2=X[atx(t1)];r2=(t2)&0xffffff;}
{int t1=sx(r2);a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;}
if(fz==0)goto L2c697;
{u32 t1=r5;{u32&r=t1;r=(r+0x8c)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{x0=0;}
{int t1=lim(a);u32 t2=r5;{u32&r=t2;r=(r+0x8c)&0xffffff;}X[toy(t2)]=t1;}
if((fz==0||(fz<0)!=fv))goto L2c65b;
{u32 t1=r0;{u32&r=t1;r=(r+0x8c)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{u32 t1=r1;{u32&r=t1;r=(r+0x80)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=X[0x943];x1=t1;}
{{i64 s=a;int n=3;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;}
{{i64 s=a;int n=3;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{b=rnd(b,0);fv=0;fz=fe=b;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=lim(b);u32 t2=r0;{u32&r=t2;r=(r+0x8c)&0xffffff;}X[tox(t2)]=t1;}
{int t1=lim(a);y0=t1;}
L2c690:;{u32 t1=r2;int t2=X[atx(t1)];r2=(r2-1)&0xffffff;r0=(t2)&0xffffff;}
{int t1=X[0x5];r1=(t1)&0xffffff;}
{int t1=Y[0x5];r4=(t1)&0xffffff;}
{SPILL;f_2c4a3_2(S);FILL;}
{a=((i64)y0<<32);}
{S.ret=0x2c697;SPILL;S.call(r0,2);if(S.skip){S.skip=0;return;}FILL;}
L2c697:;{int t1=Y[0x6];y0=t1;}
{a=(i64)(192749)<<32;}
{fv=__builtin_add_overflow(a,((i64)y0*128<<9),&a);fz=fe=a;}
{x0=192871;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz!=0&&(fz<0)==fv)){a=((i64)x0<<32);}

{int t1=lim(a);r2=(t1)&0xffffff;}



{int t1=X[aty(r2)];r2=(t1)&0xffffff;}



{u32 t1=r2;int t2=X[atx(t1)];r2=(r2+1)&0xffffff;y0=t2;}
{int t1=y0;Y[0x943]=t1;}
{int t1=X[0x5];r0=(t1)&0xffffff;}
{int t1=Y[0x5];r5=(t1)&0xffffff;}
{n0=(2)&0xffffff;}
{int t1=sx(n0);n5=(t1)&0xffffff;}
{int t1=Y[0x944];r1=(t1)&0xffffff;}
{SPILL;f_119(S);FILL;}
{b=0;fz=fe=0;fv=0;y1=2;}
{int t1=sx(r2);x0=t1;}
lc2c6b5=11;if(!lc2c6b5)goto L2c6c0;
L2c6b7:;{u32 t1=r0;{u32&r=t1;r=(r+0x8b)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0)goto L2c6bd;
lc2c6b5=1;
goto L2c6d5;
L2c6bd:;{r0=(r0+n0)&0xffffff;}
{r5=(r5+n5)&0xffffff;}
{{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;} E2c6b5:if(--lc2c6b5>0)goto L2c6b7;
L2c6c0:;{int t1=X[0x5];r0=(t1)&0xffffff;}
{int t1=Y[0x5];b=0;fz=fe=0;fv=0;r5=(t1)&0xffffff;}
lc2c6c2=11;if(!lc2c6c2)goto L2c6cd;
L2c6c4:;{u32 t1=r0;{u32&r=t1;r=(r+0x8b)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{fz=fe=a;fv=0;}
if(fz!=0)goto L2c6ca;
lc2c6c2=1;
goto L2c6ce;
L2c6ca:;{r0=(r0+n0)&0xffffff;}
{r5=(r5+n5)&0xffffff;}
{{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;} E2c6c2:if(--lc2c6c2>0)goto L2c6c4;
L2c6cd:;goto L2c6cd;
L2c6ce:;{int t1=Y[0x943];y0=t1;}
{a=((i64)y0*1048576<<9);fv=0;fz=fe=a;}
{int t1=y0;u32 t2=r5;{u32&r=t2;r=(r+0x8b)&0xffffff;}X[toy(t2)]=t1;}
{int t1=lim(a);u32 t2=r0;{u32&r=t2;r=(r+0x8c)&0xffffff;}X[tox(t2)]=t1;}
L2c6d5:;{int t1=lim(b);u32 t2=r4;{u32&r=t2;r=(r+0x80)&0xffffff;}X[toy(t2)]=t1;}
{int t1=sx(r2);u32 t2=r0;{u32&r=t2;r=(r+0x8b)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r5;{u32&r=t1;r=(r+0x8c)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}

{int t1=lim(a);u32 t2=r5;{u32&r=t2;r=(r+0x8c)&0xffffff;}X[toy(t2)]=t1;}
{u32 t1=r0;{u32&r=t1;r=(r+0x8c)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{u32 t1=r1;{u32&r=t1;r=(r+0x80)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=X[0x943];x1=t1;}
{{i64 s=a;int n=3;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{fv=__builtin_add_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;}
{{i64 s=a;int n=3;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{b=rnd(b,0);fv=0;fz=fe=b;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=lim(b);u32 t2=r0;{u32&r=t2;r=(r+0x8c)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2-1)&0xffffff;r0=(t2)&0xffffff;}
{int t1=lim(a);y0=t1;}
{int t1=X[0x5];r1=(t1)&0xffffff;}
{int t1=Y[0x5];r4=(t1)&0xffffff;}
{SPILL;f_2c4a3_2(S);FILL;}
{a=((i64)y0<<32);}
{S.ret=0x2c6f4;SPILL;S.call(r0,2);if(S.skip){S.skip=0;return;}FILL;}
{int t1=X[0x5];r1=(t1)&0xffffff;}
{int t1=Y[0x5];r4=(t1)&0xffffff;}
goto L2c58c;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.n0=n0;S.n1=n1;S.n5=n5;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;n0=S.n0;n1=S.n1;n5=S.n5;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2c633_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 n0=S.n0;u32 n1=S.n1;u32 n5=S.n5;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc2c6b5=0;int lc2c6c2=0;
goto L2c633;
L2c58c:;{x0=0;}
{int t1=x0;X[0x2f0c4]=t1;}
{int t1=x0;X[0x2f0c5]=t1;}
{SPILL;f_e32_2(S);FILL;}
{int t1=X[0x2f0c4];x0=t1;}
{int t1=x0;u32 t2=r1;{u32&r=t2;r=(r+0x71)&0xffffff;}X[tox(t2)]=t1;}
{int t1=X[0x2f0c5];x0=t1;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r+0x71)&0xffffff;}X[toy(t2)]=t1;}
SPILL;return;
L2c633:;
{u32 t1=r4;{u32&r=t1;r=(r+0x76)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{n1=(3)&0xffffff;}
goto L2c666;
L2c65b:;{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x8b)&0xffffff;}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x8c)&0xffffff;}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r5;{u32&r=t2;r=(r+0x8c)&0xffffff;}X[toy(t2)]=t1;}
{u32 t1=r5;{u32&r=t1;r=(r+0x8b)&0xffffff;}int t2=X[aty(t1)];y0=t2;}
{r2=(r2-1)&0xffffff;}
{int t1=y0;u32 t2=r2;r2=(r2+1)&0xffffff;X[tox(t2)]=t1;}
goto L2c690;
L2c666:;{int t1=x0;X[0x943]=t1;}
{int t1=y0;Y[0x6]=t1;}
{int t1=sx(r1);X[0x5]=t1;}
{int t1=sx(r4);Y[0x5]=t1;}
{int t1=sx(r1);r0=(t1)&0xffffff;}
{int t1=sx(r4);r5=(t1)&0xffffff;}
{r1=(r1+n1)&0xffffff;}
{SPILL;f_119(S);FILL;}
{u32 t1=r4;{u32&r=t1;r=(r+0x80)&0xffffff;}int t2=X[aty(t1)];n0=(t2)&0xffffff;}
{int t1=sx(n0);n5=(t1)&0xffffff;}
{int t1=sx(r1);Y[0x944]=t1;}
{r0=(r0+n0)&0xffffff;}
{r5=(r5+n5)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x8b)&0xffffff;}int t2=X[atx(t1)];r2=(t2)&0xffffff;}
{int t1=sx(r2);a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;}
if(fz==0)goto L2c697;
{u32 t1=r5;{u32&r=t1;r=(r+0x8c)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{x0=0;}
{int t1=lim(a);u32 t2=r5;{u32&r=t2;r=(r+0x8c)&0xffffff;}X[toy(t2)]=t1;}
if((fz==0||(fz<0)!=fv))goto L2c65b;
{u32 t1=r0;{u32&r=t1;r=(r+0x8c)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{u32 t1=r1;{u32&r=t1;r=(r+0x80)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=X[0x943];x1=t1;}
{{i64 s=a;int n=3;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;}
{{i64 s=a;int n=3;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{b=rnd(b,0);fv=0;fz=fe=b;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=lim(b);u32 t2=r0;{u32&r=t2;r=(r+0x8c)&0xffffff;}X[tox(t2)]=t1;}
{int t1=lim(a);y0=t1;}
L2c690:;{u32 t1=r2;int t2=X[atx(t1)];r2=(r2-1)&0xffffff;r0=(t2)&0xffffff;}
{int t1=X[0x5];r1=(t1)&0xffffff;}
{int t1=Y[0x5];r4=(t1)&0xffffff;}
{SPILL;f_2c4a3_2(S);FILL;}
{a=((i64)y0<<32);}
{S.ret=0x2c697;SPILL;S.call(r0,2);if(S.skip){S.skip=0;return;}FILL;}
L2c697:;{int t1=Y[0x6];y0=t1;}
{a=(i64)(192749)<<32;}
{fv=__builtin_add_overflow(a,((i64)y0*128<<9),&a);fz=fe=a;}
{x0=192871;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz!=0&&(fz<0)==fv)){a=((i64)x0<<32);}

{int t1=lim(a);r2=(t1)&0xffffff;}



{int t1=X[aty(r2)];r2=(t1)&0xffffff;}



{u32 t1=r2;int t2=X[atx(t1)];r2=(r2+1)&0xffffff;y0=t2;}
{int t1=y0;Y[0x943]=t1;}
{int t1=X[0x5];r0=(t1)&0xffffff;}
{int t1=Y[0x5];r5=(t1)&0xffffff;}
{n0=(2)&0xffffff;}
{int t1=sx(n0);n5=(t1)&0xffffff;}
{int t1=Y[0x944];r1=(t1)&0xffffff;}
{SPILL;f_119(S);FILL;}
{b=0;fz=fe=0;fv=0;y1=2;}
{int t1=sx(r2);x0=t1;}
lc2c6b5=11;if(!lc2c6b5)goto L2c6c0;
L2c6b7:;{u32 t1=r0;{u32&r=t1;r=(r+0x8b)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0)goto L2c6bd;
lc2c6b5=1;
goto L2c6d5;
L2c6bd:;{r0=(r0+n0)&0xffffff;}
{r5=(r5+n5)&0xffffff;}
{{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;} E2c6b5:if(--lc2c6b5>0)goto L2c6b7;
L2c6c0:;{int t1=X[0x5];r0=(t1)&0xffffff;}
{int t1=Y[0x5];b=0;fz=fe=0;fv=0;r5=(t1)&0xffffff;}
lc2c6c2=11;if(!lc2c6c2)goto L2c6cd;
L2c6c4:;{u32 t1=r0;{u32&r=t1;r=(r+0x8b)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{fz=fe=a;fv=0;}
if(fz!=0)goto L2c6ca;
lc2c6c2=1;
goto L2c6ce;
L2c6ca:;{r0=(r0+n0)&0xffffff;}
{r5=(r5+n5)&0xffffff;}
{{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;} E2c6c2:if(--lc2c6c2>0)goto L2c6c4;
L2c6cd:;goto L2c6cd;
L2c6ce:;{int t1=Y[0x943];y0=t1;}
{a=((i64)y0*1048576<<9);fv=0;fz=fe=a;}
{int t1=y0;u32 t2=r5;{u32&r=t2;r=(r+0x8b)&0xffffff;}X[toy(t2)]=t1;}
{int t1=lim(a);u32 t2=r0;{u32&r=t2;r=(r+0x8c)&0xffffff;}X[tox(t2)]=t1;}
L2c6d5:;{int t1=lim(b);u32 t2=r4;{u32&r=t2;r=(r+0x80)&0xffffff;}X[toy(t2)]=t1;}
{int t1=sx(r2);u32 t2=r0;{u32&r=t2;r=(r+0x8b)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r5;{u32&r=t1;r=(r+0x8c)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}

{int t1=lim(a);u32 t2=r5;{u32&r=t2;r=(r+0x8c)&0xffffff;}X[toy(t2)]=t1;}
{u32 t1=r0;{u32&r=t1;r=(r+0x8c)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{u32 t1=r1;{u32&r=t1;r=(r+0x80)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=X[0x943];x1=t1;}
{{i64 s=a;int n=3;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{fv=__builtin_add_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;}
{{i64 s=a;int n=3;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{b=rnd(b,0);fv=0;fz=fe=b;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=lim(b);u32 t2=r0;{u32&r=t2;r=(r+0x8c)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2-1)&0xffffff;r0=(t2)&0xffffff;}
{int t1=lim(a);y0=t1;}
{int t1=X[0x5];r1=(t1)&0xffffff;}
{int t1=Y[0x5];r4=(t1)&0xffffff;}
{SPILL;f_2c4a3_2(S);FILL;}
{a=((i64)y0<<32);}
{S.ret=0x2c6f4;SPILL;S.call(r0,2);if(S.skip){S.skip=0;return;}FILL;}
{int t1=X[0x5];r1=(t1)&0xffffff;}
{int t1=Y[0x5];r4=(t1)&0xffffff;}
goto L2c58c;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.n0=n0;S.n1=n1;S.n5=n5;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;n0=S.n0;n1=S.n1;n5=S.n5;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2c638_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 n0=S.n0;u32 n1=S.n1;u32 n5=S.n5;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc2c6b5=0;int lc2c6c2=0;
goto L2c638;
L2c58c:;{x0=0;}
{int t1=x0;X[0x2f0c4]=t1;}
{int t1=x0;X[0x2f0c5]=t1;}
{SPILL;f_e32_2(S);FILL;}
{int t1=X[0x2f0c4];x0=t1;}
{int t1=x0;u32 t2=r1;{u32&r=t2;r=(r+0x71)&0xffffff;}X[tox(t2)]=t1;}
{int t1=X[0x2f0c5];x0=t1;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r+0x71)&0xffffff;}X[toy(t2)]=t1;}
SPILL;return;
L2c638:;
{u32 t1=r4;{u32&r=t1;r=(r+0x76)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{n1=(4)&0xffffff;}
goto L2c666;
L2c65b:;{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x8b)&0xffffff;}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x8c)&0xffffff;}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r5;{u32&r=t2;r=(r+0x8c)&0xffffff;}X[toy(t2)]=t1;}
{u32 t1=r5;{u32&r=t1;r=(r+0x8b)&0xffffff;}int t2=X[aty(t1)];y0=t2;}
{r2=(r2-1)&0xffffff;}
{int t1=y0;u32 t2=r2;r2=(r2+1)&0xffffff;X[tox(t2)]=t1;}
goto L2c690;
L2c666:;{int t1=x0;X[0x943]=t1;}
{int t1=y0;Y[0x6]=t1;}
{int t1=sx(r1);X[0x5]=t1;}
{int t1=sx(r4);Y[0x5]=t1;}
{int t1=sx(r1);r0=(t1)&0xffffff;}
{int t1=sx(r4);r5=(t1)&0xffffff;}
{r1=(r1+n1)&0xffffff;}
{SPILL;f_119(S);FILL;}
{u32 t1=r4;{u32&r=t1;r=(r+0x80)&0xffffff;}int t2=X[aty(t1)];n0=(t2)&0xffffff;}
{int t1=sx(n0);n5=(t1)&0xffffff;}
{int t1=sx(r1);Y[0x944]=t1;}
{r0=(r0+n0)&0xffffff;}
{r5=(r5+n5)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x8b)&0xffffff;}int t2=X[atx(t1)];r2=(t2)&0xffffff;}
{int t1=sx(r2);a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;}
if(fz==0)goto L2c697;
{u32 t1=r5;{u32&r=t1;r=(r+0x8c)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{x0=0;}
{int t1=lim(a);u32 t2=r5;{u32&r=t2;r=(r+0x8c)&0xffffff;}X[toy(t2)]=t1;}
if((fz==0||(fz<0)!=fv))goto L2c65b;
{u32 t1=r0;{u32&r=t1;r=(r+0x8c)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{u32 t1=r1;{u32&r=t1;r=(r+0x80)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=X[0x943];x1=t1;}
{{i64 s=a;int n=3;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;}
{{i64 s=a;int n=3;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{b=rnd(b,0);fv=0;fz=fe=b;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=lim(b);u32 t2=r0;{u32&r=t2;r=(r+0x8c)&0xffffff;}X[tox(t2)]=t1;}
{int t1=lim(a);y0=t1;}
L2c690:;{u32 t1=r2;int t2=X[atx(t1)];r2=(r2-1)&0xffffff;r0=(t2)&0xffffff;}
{int t1=X[0x5];r1=(t1)&0xffffff;}
{int t1=Y[0x5];r4=(t1)&0xffffff;}
{SPILL;f_2c4a3_2(S);FILL;}
{a=((i64)y0<<32);}
{S.ret=0x2c697;SPILL;S.call(r0,2);if(S.skip){S.skip=0;return;}FILL;}
L2c697:;{int t1=Y[0x6];y0=t1;}
{a=(i64)(192749)<<32;}
{fv=__builtin_add_overflow(a,((i64)y0*128<<9),&a);fz=fe=a;}
{x0=192871;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz!=0&&(fz<0)==fv)){a=((i64)x0<<32);}

{int t1=lim(a);r2=(t1)&0xffffff;}



{int t1=X[aty(r2)];r2=(t1)&0xffffff;}



{u32 t1=r2;int t2=X[atx(t1)];r2=(r2+1)&0xffffff;y0=t2;}
{int t1=y0;Y[0x943]=t1;}
{int t1=X[0x5];r0=(t1)&0xffffff;}
{int t1=Y[0x5];r5=(t1)&0xffffff;}
{n0=(2)&0xffffff;}
{int t1=sx(n0);n5=(t1)&0xffffff;}
{int t1=Y[0x944];r1=(t1)&0xffffff;}
{SPILL;f_119(S);FILL;}
{b=0;fz=fe=0;fv=0;y1=2;}
{int t1=sx(r2);x0=t1;}
lc2c6b5=11;if(!lc2c6b5)goto L2c6c0;
L2c6b7:;{u32 t1=r0;{u32&r=t1;r=(r+0x8b)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0)goto L2c6bd;
lc2c6b5=1;
goto L2c6d5;
L2c6bd:;{r0=(r0+n0)&0xffffff;}
{r5=(r5+n5)&0xffffff;}
{{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;} E2c6b5:if(--lc2c6b5>0)goto L2c6b7;
L2c6c0:;{int t1=X[0x5];r0=(t1)&0xffffff;}
{int t1=Y[0x5];b=0;fz=fe=0;fv=0;r5=(t1)&0xffffff;}
lc2c6c2=11;if(!lc2c6c2)goto L2c6cd;
L2c6c4:;{u32 t1=r0;{u32&r=t1;r=(r+0x8b)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{fz=fe=a;fv=0;}
if(fz!=0)goto L2c6ca;
lc2c6c2=1;
goto L2c6ce;
L2c6ca:;{r0=(r0+n0)&0xffffff;}
{r5=(r5+n5)&0xffffff;}
{{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;} E2c6c2:if(--lc2c6c2>0)goto L2c6c4;
L2c6cd:;goto L2c6cd;
L2c6ce:;{int t1=Y[0x943];y0=t1;}
{a=((i64)y0*1048576<<9);fv=0;fz=fe=a;}
{int t1=y0;u32 t2=r5;{u32&r=t2;r=(r+0x8b)&0xffffff;}X[toy(t2)]=t1;}
{int t1=lim(a);u32 t2=r0;{u32&r=t2;r=(r+0x8c)&0xffffff;}X[tox(t2)]=t1;}
L2c6d5:;{int t1=lim(b);u32 t2=r4;{u32&r=t2;r=(r+0x80)&0xffffff;}X[toy(t2)]=t1;}
{int t1=sx(r2);u32 t2=r0;{u32&r=t2;r=(r+0x8b)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r5;{u32&r=t1;r=(r+0x8c)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}

{int t1=lim(a);u32 t2=r5;{u32&r=t2;r=(r+0x8c)&0xffffff;}X[toy(t2)]=t1;}
{u32 t1=r0;{u32&r=t1;r=(r+0x8c)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{u32 t1=r1;{u32&r=t1;r=(r+0x80)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=X[0x943];x1=t1;}
{{i64 s=a;int n=3;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{fv=__builtin_add_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;}
{{i64 s=a;int n=3;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{b=rnd(b,0);fv=0;fz=fe=b;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=lim(b);u32 t2=r0;{u32&r=t2;r=(r+0x8c)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2-1)&0xffffff;r0=(t2)&0xffffff;}
{int t1=lim(a);y0=t1;}
{int t1=X[0x5];r1=(t1)&0xffffff;}
{int t1=Y[0x5];r4=(t1)&0xffffff;}
{SPILL;f_2c4a3_2(S);FILL;}
{a=((i64)y0<<32);}
{S.ret=0x2c6f4;SPILL;S.call(r0,2);if(S.skip){S.skip=0;return;}FILL;}
{int t1=X[0x5];r1=(t1)&0xffffff;}
{int t1=Y[0x5];r4=(t1)&0xffffff;}
goto L2c58c;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.n0=n0;S.n1=n1;S.n5=n5;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;n0=S.n0;n1=S.n1;n5=S.n5;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2c63d_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 n0=S.n0;u32 n1=S.n1;u32 n5=S.n5;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc2c6b5=0;int lc2c6c2=0;
goto L2c63d;
L2c58c:;{x0=0;}
{int t1=x0;X[0x2f0c4]=t1;}
{int t1=x0;X[0x2f0c5]=t1;}
{SPILL;f_e32_2(S);FILL;}
{int t1=X[0x2f0c4];x0=t1;}
{int t1=x0;u32 t2=r1;{u32&r=t2;r=(r+0x71)&0xffffff;}X[tox(t2)]=t1;}
{int t1=X[0x2f0c5];x0=t1;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r+0x71)&0xffffff;}X[toy(t2)]=t1;}
SPILL;return;
L2c63d:;
{u32 t1=r4;{u32&r=t1;r=(r+0x76)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{n1=(5)&0xffffff;}
goto L2c666;
L2c65b:;{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x8b)&0xffffff;}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x8c)&0xffffff;}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r5;{u32&r=t2;r=(r+0x8c)&0xffffff;}X[toy(t2)]=t1;}
{u32 t1=r5;{u32&r=t1;r=(r+0x8b)&0xffffff;}int t2=X[aty(t1)];y0=t2;}
{r2=(r2-1)&0xffffff;}
{int t1=y0;u32 t2=r2;r2=(r2+1)&0xffffff;X[tox(t2)]=t1;}
goto L2c690;
L2c666:;{int t1=x0;X[0x943]=t1;}
{int t1=y0;Y[0x6]=t1;}
{int t1=sx(r1);X[0x5]=t1;}
{int t1=sx(r4);Y[0x5]=t1;}
{int t1=sx(r1);r0=(t1)&0xffffff;}
{int t1=sx(r4);r5=(t1)&0xffffff;}
{r1=(r1+n1)&0xffffff;}
{SPILL;f_119(S);FILL;}
{u32 t1=r4;{u32&r=t1;r=(r+0x80)&0xffffff;}int t2=X[aty(t1)];n0=(t2)&0xffffff;}
{int t1=sx(n0);n5=(t1)&0xffffff;}
{int t1=sx(r1);Y[0x944]=t1;}
{r0=(r0+n0)&0xffffff;}
{r5=(r5+n5)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x8b)&0xffffff;}int t2=X[atx(t1)];r2=(t2)&0xffffff;}
{int t1=sx(r2);a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;}
if(fz==0)goto L2c697;
{u32 t1=r5;{u32&r=t1;r=(r+0x8c)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{x0=0;}
{int t1=lim(a);u32 t2=r5;{u32&r=t2;r=(r+0x8c)&0xffffff;}X[toy(t2)]=t1;}
if((fz==0||(fz<0)!=fv))goto L2c65b;
{u32 t1=r0;{u32&r=t1;r=(r+0x8c)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{u32 t1=r1;{u32&r=t1;r=(r+0x80)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=X[0x943];x1=t1;}
{{i64 s=a;int n=3;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;}
{{i64 s=a;int n=3;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{b=rnd(b,0);fv=0;fz=fe=b;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=lim(b);u32 t2=r0;{u32&r=t2;r=(r+0x8c)&0xffffff;}X[tox(t2)]=t1;}
{int t1=lim(a);y0=t1;}
L2c690:;{u32 t1=r2;int t2=X[atx(t1)];r2=(r2-1)&0xffffff;r0=(t2)&0xffffff;}
{int t1=X[0x5];r1=(t1)&0xffffff;}
{int t1=Y[0x5];r4=(t1)&0xffffff;}
{SPILL;f_2c4a3_2(S);FILL;}
{a=((i64)y0<<32);}
{S.ret=0x2c697;SPILL;S.call(r0,2);if(S.skip){S.skip=0;return;}FILL;}
L2c697:;{int t1=Y[0x6];y0=t1;}
{a=(i64)(192749)<<32;}
{fv=__builtin_add_overflow(a,((i64)y0*128<<9),&a);fz=fe=a;}
{x0=192871;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz!=0&&(fz<0)==fv)){a=((i64)x0<<32);}

{int t1=lim(a);r2=(t1)&0xffffff;}



{int t1=X[aty(r2)];r2=(t1)&0xffffff;}



{u32 t1=r2;int t2=X[atx(t1)];r2=(r2+1)&0xffffff;y0=t2;}
{int t1=y0;Y[0x943]=t1;}
{int t1=X[0x5];r0=(t1)&0xffffff;}
{int t1=Y[0x5];r5=(t1)&0xffffff;}
{n0=(2)&0xffffff;}
{int t1=sx(n0);n5=(t1)&0xffffff;}
{int t1=Y[0x944];r1=(t1)&0xffffff;}
{SPILL;f_119(S);FILL;}
{b=0;fz=fe=0;fv=0;y1=2;}
{int t1=sx(r2);x0=t1;}
lc2c6b5=11;if(!lc2c6b5)goto L2c6c0;
L2c6b7:;{u32 t1=r0;{u32&r=t1;r=(r+0x8b)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0)goto L2c6bd;
lc2c6b5=1;
goto L2c6d5;
L2c6bd:;{r0=(r0+n0)&0xffffff;}
{r5=(r5+n5)&0xffffff;}
{{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;} E2c6b5:if(--lc2c6b5>0)goto L2c6b7;
L2c6c0:;{int t1=X[0x5];r0=(t1)&0xffffff;}
{int t1=Y[0x5];b=0;fz=fe=0;fv=0;r5=(t1)&0xffffff;}
lc2c6c2=11;if(!lc2c6c2)goto L2c6cd;
L2c6c4:;{u32 t1=r0;{u32&r=t1;r=(r+0x8b)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{fz=fe=a;fv=0;}
if(fz!=0)goto L2c6ca;
lc2c6c2=1;
goto L2c6ce;
L2c6ca:;{r0=(r0+n0)&0xffffff;}
{r5=(r5+n5)&0xffffff;}
{{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;} E2c6c2:if(--lc2c6c2>0)goto L2c6c4;
L2c6cd:;goto L2c6cd;
L2c6ce:;{int t1=Y[0x943];y0=t1;}
{a=((i64)y0*1048576<<9);fv=0;fz=fe=a;}
{int t1=y0;u32 t2=r5;{u32&r=t2;r=(r+0x8b)&0xffffff;}X[toy(t2)]=t1;}
{int t1=lim(a);u32 t2=r0;{u32&r=t2;r=(r+0x8c)&0xffffff;}X[tox(t2)]=t1;}
L2c6d5:;{int t1=lim(b);u32 t2=r4;{u32&r=t2;r=(r+0x80)&0xffffff;}X[toy(t2)]=t1;}
{int t1=sx(r2);u32 t2=r0;{u32&r=t2;r=(r+0x8b)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r5;{u32&r=t1;r=(r+0x8c)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}

{int t1=lim(a);u32 t2=r5;{u32&r=t2;r=(r+0x8c)&0xffffff;}X[toy(t2)]=t1;}
{u32 t1=r0;{u32&r=t1;r=(r+0x8c)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{u32 t1=r1;{u32&r=t1;r=(r+0x80)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=X[0x943];x1=t1;}
{{i64 s=a;int n=3;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{fv=__builtin_add_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;}
{{i64 s=a;int n=3;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{b=rnd(b,0);fv=0;fz=fe=b;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=lim(b);u32 t2=r0;{u32&r=t2;r=(r+0x8c)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2-1)&0xffffff;r0=(t2)&0xffffff;}
{int t1=lim(a);y0=t1;}
{int t1=X[0x5];r1=(t1)&0xffffff;}
{int t1=Y[0x5];r4=(t1)&0xffffff;}
{SPILL;f_2c4a3_2(S);FILL;}
{a=((i64)y0<<32);}
{S.ret=0x2c6f4;SPILL;S.call(r0,2);if(S.skip){S.skip=0;return;}FILL;}
{int t1=X[0x5];r1=(t1)&0xffffff;}
{int t1=Y[0x5];r4=(t1)&0xffffff;}
goto L2c58c;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.n0=n0;S.n1=n1;S.n5=n5;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;n0=S.n0;n1=S.n1;n5=S.n5;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2c642_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 n0=S.n0;u32 n1=S.n1;u32 n5=S.n5;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc2c6b5=0;int lc2c6c2=0;
goto L2c642;
L2c58c:;{x0=0;}
{int t1=x0;X[0x2f0c4]=t1;}
{int t1=x0;X[0x2f0c5]=t1;}
{SPILL;f_e32_2(S);FILL;}
{int t1=X[0x2f0c4];x0=t1;}
{int t1=x0;u32 t2=r1;{u32&r=t2;r=(r+0x71)&0xffffff;}X[tox(t2)]=t1;}
{int t1=X[0x2f0c5];x0=t1;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r+0x71)&0xffffff;}X[toy(t2)]=t1;}
SPILL;return;
L2c642:;
{u32 t1=r4;{u32&r=t1;r=(r+0x78)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{n1=(6)&0xffffff;}
goto L2c666;
L2c65b:;{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x8b)&0xffffff;}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x8c)&0xffffff;}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r5;{u32&r=t2;r=(r+0x8c)&0xffffff;}X[toy(t2)]=t1;}
{u32 t1=r5;{u32&r=t1;r=(r+0x8b)&0xffffff;}int t2=X[aty(t1)];y0=t2;}
{r2=(r2-1)&0xffffff;}
{int t1=y0;u32 t2=r2;r2=(r2+1)&0xffffff;X[tox(t2)]=t1;}
goto L2c690;
L2c666:;{int t1=x0;X[0x943]=t1;}
{int t1=y0;Y[0x6]=t1;}
{int t1=sx(r1);X[0x5]=t1;}
{int t1=sx(r4);Y[0x5]=t1;}
{int t1=sx(r1);r0=(t1)&0xffffff;}
{int t1=sx(r4);r5=(t1)&0xffffff;}
{r1=(r1+n1)&0xffffff;}
{SPILL;f_119(S);FILL;}
{u32 t1=r4;{u32&r=t1;r=(r+0x80)&0xffffff;}int t2=X[aty(t1)];n0=(t2)&0xffffff;}
{int t1=sx(n0);n5=(t1)&0xffffff;}
{int t1=sx(r1);Y[0x944]=t1;}
{r0=(r0+n0)&0xffffff;}
{r5=(r5+n5)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x8b)&0xffffff;}int t2=X[atx(t1)];r2=(t2)&0xffffff;}
{int t1=sx(r2);a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;}
if(fz==0)goto L2c697;
{u32 t1=r5;{u32&r=t1;r=(r+0x8c)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{x0=0;}
{int t1=lim(a);u32 t2=r5;{u32&r=t2;r=(r+0x8c)&0xffffff;}X[toy(t2)]=t1;}
if((fz==0||(fz<0)!=fv))goto L2c65b;
{u32 t1=r0;{u32&r=t1;r=(r+0x8c)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{u32 t1=r1;{u32&r=t1;r=(r+0x80)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=X[0x943];x1=t1;}
{{i64 s=a;int n=3;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;}
{{i64 s=a;int n=3;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{b=rnd(b,0);fv=0;fz=fe=b;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=lim(b);u32 t2=r0;{u32&r=t2;r=(r+0x8c)&0xffffff;}X[tox(t2)]=t1;}
{int t1=lim(a);y0=t1;}
L2c690:;{u32 t1=r2;int t2=X[atx(t1)];r2=(r2-1)&0xffffff;r0=(t2)&0xffffff;}
{int t1=X[0x5];r1=(t1)&0xffffff;}
{int t1=Y[0x5];r4=(t1)&0xffffff;}
{SPILL;f_2c4a3_2(S);FILL;}
{a=((i64)y0<<32);}
{S.ret=0x2c697;SPILL;S.call(r0,2);if(S.skip){S.skip=0;return;}FILL;}
L2c697:;{int t1=Y[0x6];y0=t1;}
{a=(i64)(192749)<<32;}
{fv=__builtin_add_overflow(a,((i64)y0*128<<9),&a);fz=fe=a;}
{x0=192871;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz!=0&&(fz<0)==fv)){a=((i64)x0<<32);}

{int t1=lim(a);r2=(t1)&0xffffff;}



{int t1=X[aty(r2)];r2=(t1)&0xffffff;}



{u32 t1=r2;int t2=X[atx(t1)];r2=(r2+1)&0xffffff;y0=t2;}
{int t1=y0;Y[0x943]=t1;}
{int t1=X[0x5];r0=(t1)&0xffffff;}
{int t1=Y[0x5];r5=(t1)&0xffffff;}
{n0=(2)&0xffffff;}
{int t1=sx(n0);n5=(t1)&0xffffff;}
{int t1=Y[0x944];r1=(t1)&0xffffff;}
{SPILL;f_119(S);FILL;}
{b=0;fz=fe=0;fv=0;y1=2;}
{int t1=sx(r2);x0=t1;}
lc2c6b5=11;if(!lc2c6b5)goto L2c6c0;
L2c6b7:;{u32 t1=r0;{u32&r=t1;r=(r+0x8b)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0)goto L2c6bd;
lc2c6b5=1;
goto L2c6d5;
L2c6bd:;{r0=(r0+n0)&0xffffff;}
{r5=(r5+n5)&0xffffff;}
{{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;} E2c6b5:if(--lc2c6b5>0)goto L2c6b7;
L2c6c0:;{int t1=X[0x5];r0=(t1)&0xffffff;}
{int t1=Y[0x5];b=0;fz=fe=0;fv=0;r5=(t1)&0xffffff;}
lc2c6c2=11;if(!lc2c6c2)goto L2c6cd;
L2c6c4:;{u32 t1=r0;{u32&r=t1;r=(r+0x8b)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{fz=fe=a;fv=0;}
if(fz!=0)goto L2c6ca;
lc2c6c2=1;
goto L2c6ce;
L2c6ca:;{r0=(r0+n0)&0xffffff;}
{r5=(r5+n5)&0xffffff;}
{{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;} E2c6c2:if(--lc2c6c2>0)goto L2c6c4;
L2c6cd:;goto L2c6cd;
L2c6ce:;{int t1=Y[0x943];y0=t1;}
{a=((i64)y0*1048576<<9);fv=0;fz=fe=a;}
{int t1=y0;u32 t2=r5;{u32&r=t2;r=(r+0x8b)&0xffffff;}X[toy(t2)]=t1;}
{int t1=lim(a);u32 t2=r0;{u32&r=t2;r=(r+0x8c)&0xffffff;}X[tox(t2)]=t1;}
L2c6d5:;{int t1=lim(b);u32 t2=r4;{u32&r=t2;r=(r+0x80)&0xffffff;}X[toy(t2)]=t1;}
{int t1=sx(r2);u32 t2=r0;{u32&r=t2;r=(r+0x8b)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r5;{u32&r=t1;r=(r+0x8c)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}

{int t1=lim(a);u32 t2=r5;{u32&r=t2;r=(r+0x8c)&0xffffff;}X[toy(t2)]=t1;}
{u32 t1=r0;{u32&r=t1;r=(r+0x8c)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{u32 t1=r1;{u32&r=t1;r=(r+0x80)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=X[0x943];x1=t1;}
{{i64 s=a;int n=3;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{fv=__builtin_add_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;}
{{i64 s=a;int n=3;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{b=rnd(b,0);fv=0;fz=fe=b;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=lim(b);u32 t2=r0;{u32&r=t2;r=(r+0x8c)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2-1)&0xffffff;r0=(t2)&0xffffff;}
{int t1=lim(a);y0=t1;}
{int t1=X[0x5];r1=(t1)&0xffffff;}
{int t1=Y[0x5];r4=(t1)&0xffffff;}
{SPILL;f_2c4a3_2(S);FILL;}
{a=((i64)y0<<32);}
{S.ret=0x2c6f4;SPILL;S.call(r0,2);if(S.skip){S.skip=0;return;}FILL;}
{int t1=X[0x5];r1=(t1)&0xffffff;}
{int t1=Y[0x5];r4=(t1)&0xffffff;}
goto L2c58c;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.n0=n0;S.n1=n1;S.n5=n5;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;n0=S.n0;n1=S.n1;n5=S.n5;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2c647_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 n0=S.n0;u32 n1=S.n1;u32 n5=S.n5;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc2c6b5=0;int lc2c6c2=0;
goto L2c647;
L2c58c:;{x0=0;}
{int t1=x0;X[0x2f0c4]=t1;}
{int t1=x0;X[0x2f0c5]=t1;}
{SPILL;f_e32_2(S);FILL;}
{int t1=X[0x2f0c4];x0=t1;}
{int t1=x0;u32 t2=r1;{u32&r=t2;r=(r+0x71)&0xffffff;}X[tox(t2)]=t1;}
{int t1=X[0x2f0c5];x0=t1;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r+0x71)&0xffffff;}X[toy(t2)]=t1;}
SPILL;return;
L2c647:;
{u32 t1=r4;{u32&r=t1;r=(r+0x79)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{n1=(7)&0xffffff;}
goto L2c666;
L2c65b:;{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x8b)&0xffffff;}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x8c)&0xffffff;}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r5;{u32&r=t2;r=(r+0x8c)&0xffffff;}X[toy(t2)]=t1;}
{u32 t1=r5;{u32&r=t1;r=(r+0x8b)&0xffffff;}int t2=X[aty(t1)];y0=t2;}
{r2=(r2-1)&0xffffff;}
{int t1=y0;u32 t2=r2;r2=(r2+1)&0xffffff;X[tox(t2)]=t1;}
goto L2c690;
L2c666:;{int t1=x0;X[0x943]=t1;}
{int t1=y0;Y[0x6]=t1;}
{int t1=sx(r1);X[0x5]=t1;}
{int t1=sx(r4);Y[0x5]=t1;}
{int t1=sx(r1);r0=(t1)&0xffffff;}
{int t1=sx(r4);r5=(t1)&0xffffff;}
{r1=(r1+n1)&0xffffff;}
{SPILL;f_119(S);FILL;}
{u32 t1=r4;{u32&r=t1;r=(r+0x80)&0xffffff;}int t2=X[aty(t1)];n0=(t2)&0xffffff;}
{int t1=sx(n0);n5=(t1)&0xffffff;}
{int t1=sx(r1);Y[0x944]=t1;}
{r0=(r0+n0)&0xffffff;}
{r5=(r5+n5)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x8b)&0xffffff;}int t2=X[atx(t1)];r2=(t2)&0xffffff;}
{int t1=sx(r2);a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;}
if(fz==0)goto L2c697;
{u32 t1=r5;{u32&r=t1;r=(r+0x8c)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{x0=0;}
{int t1=lim(a);u32 t2=r5;{u32&r=t2;r=(r+0x8c)&0xffffff;}X[toy(t2)]=t1;}
if((fz==0||(fz<0)!=fv))goto L2c65b;
{u32 t1=r0;{u32&r=t1;r=(r+0x8c)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{u32 t1=r1;{u32&r=t1;r=(r+0x80)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=X[0x943];x1=t1;}
{{i64 s=a;int n=3;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;}
{{i64 s=a;int n=3;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{b=rnd(b,0);fv=0;fz=fe=b;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=lim(b);u32 t2=r0;{u32&r=t2;r=(r+0x8c)&0xffffff;}X[tox(t2)]=t1;}
{int t1=lim(a);y0=t1;}
L2c690:;{u32 t1=r2;int t2=X[atx(t1)];r2=(r2-1)&0xffffff;r0=(t2)&0xffffff;}
{int t1=X[0x5];r1=(t1)&0xffffff;}
{int t1=Y[0x5];r4=(t1)&0xffffff;}
{SPILL;f_2c4a3_2(S);FILL;}
{a=((i64)y0<<32);}
{S.ret=0x2c697;SPILL;S.call(r0,2);if(S.skip){S.skip=0;return;}FILL;}
L2c697:;{int t1=Y[0x6];y0=t1;}
{a=(i64)(192749)<<32;}
{fv=__builtin_add_overflow(a,((i64)y0*128<<9),&a);fz=fe=a;}
{x0=192871;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz!=0&&(fz<0)==fv)){a=((i64)x0<<32);}

{int t1=lim(a);r2=(t1)&0xffffff;}



{int t1=X[aty(r2)];r2=(t1)&0xffffff;}



{u32 t1=r2;int t2=X[atx(t1)];r2=(r2+1)&0xffffff;y0=t2;}
{int t1=y0;Y[0x943]=t1;}
{int t1=X[0x5];r0=(t1)&0xffffff;}
{int t1=Y[0x5];r5=(t1)&0xffffff;}
{n0=(2)&0xffffff;}
{int t1=sx(n0);n5=(t1)&0xffffff;}
{int t1=Y[0x944];r1=(t1)&0xffffff;}
{SPILL;f_119(S);FILL;}
{b=0;fz=fe=0;fv=0;y1=2;}
{int t1=sx(r2);x0=t1;}
lc2c6b5=11;if(!lc2c6b5)goto L2c6c0;
L2c6b7:;{u32 t1=r0;{u32&r=t1;r=(r+0x8b)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0)goto L2c6bd;
lc2c6b5=1;
goto L2c6d5;
L2c6bd:;{r0=(r0+n0)&0xffffff;}
{r5=(r5+n5)&0xffffff;}
{{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;} E2c6b5:if(--lc2c6b5>0)goto L2c6b7;
L2c6c0:;{int t1=X[0x5];r0=(t1)&0xffffff;}
{int t1=Y[0x5];b=0;fz=fe=0;fv=0;r5=(t1)&0xffffff;}
lc2c6c2=11;if(!lc2c6c2)goto L2c6cd;
L2c6c4:;{u32 t1=r0;{u32&r=t1;r=(r+0x8b)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{fz=fe=a;fv=0;}
if(fz!=0)goto L2c6ca;
lc2c6c2=1;
goto L2c6ce;
L2c6ca:;{r0=(r0+n0)&0xffffff;}
{r5=(r5+n5)&0xffffff;}
{{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;} E2c6c2:if(--lc2c6c2>0)goto L2c6c4;
L2c6cd:;goto L2c6cd;
L2c6ce:;{int t1=Y[0x943];y0=t1;}
{a=((i64)y0*1048576<<9);fv=0;fz=fe=a;}
{int t1=y0;u32 t2=r5;{u32&r=t2;r=(r+0x8b)&0xffffff;}X[toy(t2)]=t1;}
{int t1=lim(a);u32 t2=r0;{u32&r=t2;r=(r+0x8c)&0xffffff;}X[tox(t2)]=t1;}
L2c6d5:;{int t1=lim(b);u32 t2=r4;{u32&r=t2;r=(r+0x80)&0xffffff;}X[toy(t2)]=t1;}
{int t1=sx(r2);u32 t2=r0;{u32&r=t2;r=(r+0x8b)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r5;{u32&r=t1;r=(r+0x8c)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}

{int t1=lim(a);u32 t2=r5;{u32&r=t2;r=(r+0x8c)&0xffffff;}X[toy(t2)]=t1;}
{u32 t1=r0;{u32&r=t1;r=(r+0x8c)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{u32 t1=r1;{u32&r=t1;r=(r+0x80)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=X[0x943];x1=t1;}
{{i64 s=a;int n=3;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{fv=__builtin_add_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;}
{{i64 s=a;int n=3;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{b=rnd(b,0);fv=0;fz=fe=b;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=lim(b);u32 t2=r0;{u32&r=t2;r=(r+0x8c)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2-1)&0xffffff;r0=(t2)&0xffffff;}
{int t1=lim(a);y0=t1;}
{int t1=X[0x5];r1=(t1)&0xffffff;}
{int t1=Y[0x5];r4=(t1)&0xffffff;}
{SPILL;f_2c4a3_2(S);FILL;}
{a=((i64)y0<<32);}
{S.ret=0x2c6f4;SPILL;S.call(r0,2);if(S.skip){S.skip=0;return;}FILL;}
{int t1=X[0x5];r1=(t1)&0xffffff;}
{int t1=Y[0x5];r4=(t1)&0xffffff;}
goto L2c58c;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.n0=n0;S.n1=n1;S.n5=n5;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;n0=S.n0;n1=S.n1;n5=S.n5;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2c64c_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 n0=S.n0;u32 n1=S.n1;u32 n5=S.n5;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc2c6b5=0;int lc2c6c2=0;
goto L2c64c;
L2c58c:;{x0=0;}
{int t1=x0;X[0x2f0c4]=t1;}
{int t1=x0;X[0x2f0c5]=t1;}
{SPILL;f_e32_2(S);FILL;}
{int t1=X[0x2f0c4];x0=t1;}
{int t1=x0;u32 t2=r1;{u32&r=t2;r=(r+0x71)&0xffffff;}X[tox(t2)]=t1;}
{int t1=X[0x2f0c5];x0=t1;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r+0x71)&0xffffff;}X[toy(t2)]=t1;}
SPILL;return;
L2c64c:;
{u32 t1=r4;{u32&r=t1;r=(r+0x7a)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{n1=(8)&0xffffff;}
goto L2c666;
L2c65b:;{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x8b)&0xffffff;}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x8c)&0xffffff;}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r5;{u32&r=t2;r=(r+0x8c)&0xffffff;}X[toy(t2)]=t1;}
{u32 t1=r5;{u32&r=t1;r=(r+0x8b)&0xffffff;}int t2=X[aty(t1)];y0=t2;}
{r2=(r2-1)&0xffffff;}
{int t1=y0;u32 t2=r2;r2=(r2+1)&0xffffff;X[tox(t2)]=t1;}
goto L2c690;
L2c666:;{int t1=x0;X[0x943]=t1;}
{int t1=y0;Y[0x6]=t1;}
{int t1=sx(r1);X[0x5]=t1;}
{int t1=sx(r4);Y[0x5]=t1;}
{int t1=sx(r1);r0=(t1)&0xffffff;}
{int t1=sx(r4);r5=(t1)&0xffffff;}
{r1=(r1+n1)&0xffffff;}
{SPILL;f_119(S);FILL;}
{u32 t1=r4;{u32&r=t1;r=(r+0x80)&0xffffff;}int t2=X[aty(t1)];n0=(t2)&0xffffff;}
{int t1=sx(n0);n5=(t1)&0xffffff;}
{int t1=sx(r1);Y[0x944]=t1;}
{r0=(r0+n0)&0xffffff;}
{r5=(r5+n5)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x8b)&0xffffff;}int t2=X[atx(t1)];r2=(t2)&0xffffff;}
{int t1=sx(r2);a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;}
if(fz==0)goto L2c697;
{u32 t1=r5;{u32&r=t1;r=(r+0x8c)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{x0=0;}
{int t1=lim(a);u32 t2=r5;{u32&r=t2;r=(r+0x8c)&0xffffff;}X[toy(t2)]=t1;}
if((fz==0||(fz<0)!=fv))goto L2c65b;
{u32 t1=r0;{u32&r=t1;r=(r+0x8c)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{u32 t1=r1;{u32&r=t1;r=(r+0x80)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=X[0x943];x1=t1;}
{{i64 s=a;int n=3;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;}
{{i64 s=a;int n=3;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{b=rnd(b,0);fv=0;fz=fe=b;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=lim(b);u32 t2=r0;{u32&r=t2;r=(r+0x8c)&0xffffff;}X[tox(t2)]=t1;}
{int t1=lim(a);y0=t1;}
L2c690:;{u32 t1=r2;int t2=X[atx(t1)];r2=(r2-1)&0xffffff;r0=(t2)&0xffffff;}
{int t1=X[0x5];r1=(t1)&0xffffff;}
{int t1=Y[0x5];r4=(t1)&0xffffff;}
{SPILL;f_2c4a3_2(S);FILL;}
{a=((i64)y0<<32);}
{S.ret=0x2c697;SPILL;S.call(r0,2);if(S.skip){S.skip=0;return;}FILL;}
L2c697:;{int t1=Y[0x6];y0=t1;}
{a=(i64)(192749)<<32;}
{fv=__builtin_add_overflow(a,((i64)y0*128<<9),&a);fz=fe=a;}
{x0=192871;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz!=0&&(fz<0)==fv)){a=((i64)x0<<32);}

{int t1=lim(a);r2=(t1)&0xffffff;}



{int t1=X[aty(r2)];r2=(t1)&0xffffff;}



{u32 t1=r2;int t2=X[atx(t1)];r2=(r2+1)&0xffffff;y0=t2;}
{int t1=y0;Y[0x943]=t1;}
{int t1=X[0x5];r0=(t1)&0xffffff;}
{int t1=Y[0x5];r5=(t1)&0xffffff;}
{n0=(2)&0xffffff;}
{int t1=sx(n0);n5=(t1)&0xffffff;}
{int t1=Y[0x944];r1=(t1)&0xffffff;}
{SPILL;f_119(S);FILL;}
{b=0;fz=fe=0;fv=0;y1=2;}
{int t1=sx(r2);x0=t1;}
lc2c6b5=11;if(!lc2c6b5)goto L2c6c0;
L2c6b7:;{u32 t1=r0;{u32&r=t1;r=(r+0x8b)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0)goto L2c6bd;
lc2c6b5=1;
goto L2c6d5;
L2c6bd:;{r0=(r0+n0)&0xffffff;}
{r5=(r5+n5)&0xffffff;}
{{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;} E2c6b5:if(--lc2c6b5>0)goto L2c6b7;
L2c6c0:;{int t1=X[0x5];r0=(t1)&0xffffff;}
{int t1=Y[0x5];b=0;fz=fe=0;fv=0;r5=(t1)&0xffffff;}
lc2c6c2=11;if(!lc2c6c2)goto L2c6cd;
L2c6c4:;{u32 t1=r0;{u32&r=t1;r=(r+0x8b)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{fz=fe=a;fv=0;}
if(fz!=0)goto L2c6ca;
lc2c6c2=1;
goto L2c6ce;
L2c6ca:;{r0=(r0+n0)&0xffffff;}
{r5=(r5+n5)&0xffffff;}
{{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;} E2c6c2:if(--lc2c6c2>0)goto L2c6c4;
L2c6cd:;goto L2c6cd;
L2c6ce:;{int t1=Y[0x943];y0=t1;}
{a=((i64)y0*1048576<<9);fv=0;fz=fe=a;}
{int t1=y0;u32 t2=r5;{u32&r=t2;r=(r+0x8b)&0xffffff;}X[toy(t2)]=t1;}
{int t1=lim(a);u32 t2=r0;{u32&r=t2;r=(r+0x8c)&0xffffff;}X[tox(t2)]=t1;}
L2c6d5:;{int t1=lim(b);u32 t2=r4;{u32&r=t2;r=(r+0x80)&0xffffff;}X[toy(t2)]=t1;}
{int t1=sx(r2);u32 t2=r0;{u32&r=t2;r=(r+0x8b)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r5;{u32&r=t1;r=(r+0x8c)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}

{int t1=lim(a);u32 t2=r5;{u32&r=t2;r=(r+0x8c)&0xffffff;}X[toy(t2)]=t1;}
{u32 t1=r0;{u32&r=t1;r=(r+0x8c)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{u32 t1=r1;{u32&r=t1;r=(r+0x80)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=X[0x943];x1=t1;}
{{i64 s=a;int n=3;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{fv=__builtin_add_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;}
{{i64 s=a;int n=3;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{b=rnd(b,0);fv=0;fz=fe=b;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=lim(b);u32 t2=r0;{u32&r=t2;r=(r+0x8c)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2-1)&0xffffff;r0=(t2)&0xffffff;}
{int t1=lim(a);y0=t1;}
{int t1=X[0x5];r1=(t1)&0xffffff;}
{int t1=Y[0x5];r4=(t1)&0xffffff;}
{SPILL;f_2c4a3_2(S);FILL;}
{a=((i64)y0<<32);}
{S.ret=0x2c6f4;SPILL;S.call(r0,2);if(S.skip){S.skip=0;return;}FILL;}
{int t1=X[0x5];r1=(t1)&0xffffff;}
{int t1=Y[0x5];r4=(t1)&0xffffff;}
goto L2c58c;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.n0=n0;S.n1=n1;S.n5=n5;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;n0=S.n0;n1=S.n1;n5=S.n5;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2c651_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 n0=S.n0;u32 n1=S.n1;u32 n5=S.n5;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc2c6b5=0;int lc2c6c2=0;
goto L2c651;
L2c58c:;{x0=0;}
{int t1=x0;X[0x2f0c4]=t1;}
{int t1=x0;X[0x2f0c5]=t1;}
{SPILL;f_e32_2(S);FILL;}
{int t1=X[0x2f0c4];x0=t1;}
{int t1=x0;u32 t2=r1;{u32&r=t2;r=(r+0x71)&0xffffff;}X[tox(t2)]=t1;}
{int t1=X[0x2f0c5];x0=t1;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r+0x71)&0xffffff;}X[toy(t2)]=t1;}
SPILL;return;
L2c651:;
{u32 t1=r4;{u32&r=t1;r=(r+0x7c)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{n1=(9)&0xffffff;}
goto L2c666;
L2c65b:;{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x8b)&0xffffff;}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x8c)&0xffffff;}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r5;{u32&r=t2;r=(r+0x8c)&0xffffff;}X[toy(t2)]=t1;}
{u32 t1=r5;{u32&r=t1;r=(r+0x8b)&0xffffff;}int t2=X[aty(t1)];y0=t2;}
{r2=(r2-1)&0xffffff;}
{int t1=y0;u32 t2=r2;r2=(r2+1)&0xffffff;X[tox(t2)]=t1;}
goto L2c690;
L2c666:;{int t1=x0;X[0x943]=t1;}
{int t1=y0;Y[0x6]=t1;}
{int t1=sx(r1);X[0x5]=t1;}
{int t1=sx(r4);Y[0x5]=t1;}
{int t1=sx(r1);r0=(t1)&0xffffff;}
{int t1=sx(r4);r5=(t1)&0xffffff;}
{r1=(r1+n1)&0xffffff;}
{SPILL;f_119(S);FILL;}
{u32 t1=r4;{u32&r=t1;r=(r+0x80)&0xffffff;}int t2=X[aty(t1)];n0=(t2)&0xffffff;}
{int t1=sx(n0);n5=(t1)&0xffffff;}
{int t1=sx(r1);Y[0x944]=t1;}
{r0=(r0+n0)&0xffffff;}
{r5=(r5+n5)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x8b)&0xffffff;}int t2=X[atx(t1)];r2=(t2)&0xffffff;}
{int t1=sx(r2);a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;}
if(fz==0)goto L2c697;
{u32 t1=r5;{u32&r=t1;r=(r+0x8c)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{x0=0;}
{int t1=lim(a);u32 t2=r5;{u32&r=t2;r=(r+0x8c)&0xffffff;}X[toy(t2)]=t1;}
if((fz==0||(fz<0)!=fv))goto L2c65b;
{u32 t1=r0;{u32&r=t1;r=(r+0x8c)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{u32 t1=r1;{u32&r=t1;r=(r+0x80)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=X[0x943];x1=t1;}
{{i64 s=a;int n=3;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;}
{{i64 s=a;int n=3;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{b=rnd(b,0);fv=0;fz=fe=b;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=lim(b);u32 t2=r0;{u32&r=t2;r=(r+0x8c)&0xffffff;}X[tox(t2)]=t1;}
{int t1=lim(a);y0=t1;}
L2c690:;{u32 t1=r2;int t2=X[atx(t1)];r2=(r2-1)&0xffffff;r0=(t2)&0xffffff;}
{int t1=X[0x5];r1=(t1)&0xffffff;}
{int t1=Y[0x5];r4=(t1)&0xffffff;}
{SPILL;f_2c4a3_2(S);FILL;}
{a=((i64)y0<<32);}
{S.ret=0x2c697;SPILL;S.call(r0,2);if(S.skip){S.skip=0;return;}FILL;}
L2c697:;{int t1=Y[0x6];y0=t1;}
{a=(i64)(192749)<<32;}
{fv=__builtin_add_overflow(a,((i64)y0*128<<9),&a);fz=fe=a;}
{x0=192871;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz!=0&&(fz<0)==fv)){a=((i64)x0<<32);}

{int t1=lim(a);r2=(t1)&0xffffff;}



{int t1=X[aty(r2)];r2=(t1)&0xffffff;}



{u32 t1=r2;int t2=X[atx(t1)];r2=(r2+1)&0xffffff;y0=t2;}
{int t1=y0;Y[0x943]=t1;}
{int t1=X[0x5];r0=(t1)&0xffffff;}
{int t1=Y[0x5];r5=(t1)&0xffffff;}
{n0=(2)&0xffffff;}
{int t1=sx(n0);n5=(t1)&0xffffff;}
{int t1=Y[0x944];r1=(t1)&0xffffff;}
{SPILL;f_119(S);FILL;}
{b=0;fz=fe=0;fv=0;y1=2;}
{int t1=sx(r2);x0=t1;}
lc2c6b5=11;if(!lc2c6b5)goto L2c6c0;
L2c6b7:;{u32 t1=r0;{u32&r=t1;r=(r+0x8b)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0)goto L2c6bd;
lc2c6b5=1;
goto L2c6d5;
L2c6bd:;{r0=(r0+n0)&0xffffff;}
{r5=(r5+n5)&0xffffff;}
{{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;} E2c6b5:if(--lc2c6b5>0)goto L2c6b7;
L2c6c0:;{int t1=X[0x5];r0=(t1)&0xffffff;}
{int t1=Y[0x5];b=0;fz=fe=0;fv=0;r5=(t1)&0xffffff;}
lc2c6c2=11;if(!lc2c6c2)goto L2c6cd;
L2c6c4:;{u32 t1=r0;{u32&r=t1;r=(r+0x8b)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{fz=fe=a;fv=0;}
if(fz!=0)goto L2c6ca;
lc2c6c2=1;
goto L2c6ce;
L2c6ca:;{r0=(r0+n0)&0xffffff;}
{r5=(r5+n5)&0xffffff;}
{{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;} E2c6c2:if(--lc2c6c2>0)goto L2c6c4;
L2c6cd:;goto L2c6cd;
L2c6ce:;{int t1=Y[0x943];y0=t1;}
{a=((i64)y0*1048576<<9);fv=0;fz=fe=a;}
{int t1=y0;u32 t2=r5;{u32&r=t2;r=(r+0x8b)&0xffffff;}X[toy(t2)]=t1;}
{int t1=lim(a);u32 t2=r0;{u32&r=t2;r=(r+0x8c)&0xffffff;}X[tox(t2)]=t1;}
L2c6d5:;{int t1=lim(b);u32 t2=r4;{u32&r=t2;r=(r+0x80)&0xffffff;}X[toy(t2)]=t1;}
{int t1=sx(r2);u32 t2=r0;{u32&r=t2;r=(r+0x8b)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r5;{u32&r=t1;r=(r+0x8c)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}

{int t1=lim(a);u32 t2=r5;{u32&r=t2;r=(r+0x8c)&0xffffff;}X[toy(t2)]=t1;}
{u32 t1=r0;{u32&r=t1;r=(r+0x8c)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{u32 t1=r1;{u32&r=t1;r=(r+0x80)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=X[0x943];x1=t1;}
{{i64 s=a;int n=3;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{fv=__builtin_add_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;}
{{i64 s=a;int n=3;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{b=rnd(b,0);fv=0;fz=fe=b;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=lim(b);u32 t2=r0;{u32&r=t2;r=(r+0x8c)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2-1)&0xffffff;r0=(t2)&0xffffff;}
{int t1=lim(a);y0=t1;}
{int t1=X[0x5];r1=(t1)&0xffffff;}
{int t1=Y[0x5];r4=(t1)&0xffffff;}
{SPILL;f_2c4a3_2(S);FILL;}
{a=((i64)y0<<32);}
{S.ret=0x2c6f4;SPILL;S.call(r0,2);if(S.skip){S.skip=0;return;}FILL;}
{int t1=X[0x5];r1=(t1)&0xffffff;}
{int t1=Y[0x5];r4=(t1)&0xffffff;}
goto L2c58c;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.n0=n0;S.n1=n1;S.n5=n5;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;n0=S.n0;n1=S.n1;n5=S.n5;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2c656_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 n0=S.n0;u32 n1=S.n1;u32 n5=S.n5;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc2c6b5=0;int lc2c6c2=0;
goto L2c656;
L2c58c:;{x0=0;}
{int t1=x0;X[0x2f0c4]=t1;}
{int t1=x0;X[0x2f0c5]=t1;}
{SPILL;f_e32_2(S);FILL;}
{int t1=X[0x2f0c4];x0=t1;}
{int t1=x0;u32 t2=r1;{u32&r=t2;r=(r+0x71)&0xffffff;}X[tox(t2)]=t1;}
{int t1=X[0x2f0c5];x0=t1;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r+0x71)&0xffffff;}X[toy(t2)]=t1;}
SPILL;return;
L2c656:;
{u32 t1=r4;{u32&r=t1;r=(r+0x7e)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{n1=(10)&0xffffff;}
goto L2c666;
L2c65b:;{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x8b)&0xffffff;}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x8c)&0xffffff;}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r5;{u32&r=t2;r=(r+0x8c)&0xffffff;}X[toy(t2)]=t1;}
{u32 t1=r5;{u32&r=t1;r=(r+0x8b)&0xffffff;}int t2=X[aty(t1)];y0=t2;}
{r2=(r2-1)&0xffffff;}
{int t1=y0;u32 t2=r2;r2=(r2+1)&0xffffff;X[tox(t2)]=t1;}
goto L2c690;
L2c666:;{int t1=x0;X[0x943]=t1;}
{int t1=y0;Y[0x6]=t1;}
{int t1=sx(r1);X[0x5]=t1;}
{int t1=sx(r4);Y[0x5]=t1;}
{int t1=sx(r1);r0=(t1)&0xffffff;}
{int t1=sx(r4);r5=(t1)&0xffffff;}
{r1=(r1+n1)&0xffffff;}
{SPILL;f_119(S);FILL;}
{u32 t1=r4;{u32&r=t1;r=(r+0x80)&0xffffff;}int t2=X[aty(t1)];n0=(t2)&0xffffff;}
{int t1=sx(n0);n5=(t1)&0xffffff;}
{int t1=sx(r1);Y[0x944]=t1;}
{r0=(r0+n0)&0xffffff;}
{r5=(r5+n5)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x8b)&0xffffff;}int t2=X[atx(t1)];r2=(t2)&0xffffff;}
{int t1=sx(r2);a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;}
if(fz==0)goto L2c697;
{u32 t1=r5;{u32&r=t1;r=(r+0x8c)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{x0=0;}
{int t1=lim(a);u32 t2=r5;{u32&r=t2;r=(r+0x8c)&0xffffff;}X[toy(t2)]=t1;}
if((fz==0||(fz<0)!=fv))goto L2c65b;
{u32 t1=r0;{u32&r=t1;r=(r+0x8c)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{u32 t1=r1;{u32&r=t1;r=(r+0x80)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=X[0x943];x1=t1;}
{{i64 s=a;int n=3;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;}
{{i64 s=a;int n=3;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{b=rnd(b,0);fv=0;fz=fe=b;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=lim(b);u32 t2=r0;{u32&r=t2;r=(r+0x8c)&0xffffff;}X[tox(t2)]=t1;}
{int t1=lim(a);y0=t1;}
L2c690:;{u32 t1=r2;int t2=X[atx(t1)];r2=(r2-1)&0xffffff;r0=(t2)&0xffffff;}
{int t1=X[0x5];r1=(t1)&0xffffff;}
{int t1=Y[0x5];r4=(t1)&0xffffff;}
{SPILL;f_2c4a3_2(S);FILL;}
{a=((i64)y0<<32);}
{S.ret=0x2c697;SPILL;S.call(r0,2);if(S.skip){S.skip=0;return;}FILL;}
L2c697:;{int t1=Y[0x6];y0=t1;}
{a=(i64)(192749)<<32;}
{fv=__builtin_add_overflow(a,((i64)y0*128<<9),&a);fz=fe=a;}
{x0=192871;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz!=0&&(fz<0)==fv)){a=((i64)x0<<32);}

{int t1=lim(a);r2=(t1)&0xffffff;}



{int t1=X[aty(r2)];r2=(t1)&0xffffff;}



{u32 t1=r2;int t2=X[atx(t1)];r2=(r2+1)&0xffffff;y0=t2;}
{int t1=y0;Y[0x943]=t1;}
{int t1=X[0x5];r0=(t1)&0xffffff;}
{int t1=Y[0x5];r5=(t1)&0xffffff;}
{n0=(2)&0xffffff;}
{int t1=sx(n0);n5=(t1)&0xffffff;}
{int t1=Y[0x944];r1=(t1)&0xffffff;}
{SPILL;f_119(S);FILL;}
{b=0;fz=fe=0;fv=0;y1=2;}
{int t1=sx(r2);x0=t1;}
lc2c6b5=11;if(!lc2c6b5)goto L2c6c0;
L2c6b7:;{u32 t1=r0;{u32&r=t1;r=(r+0x8b)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0)goto L2c6bd;
lc2c6b5=1;
goto L2c6d5;
L2c6bd:;{r0=(r0+n0)&0xffffff;}
{r5=(r5+n5)&0xffffff;}
{{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;} E2c6b5:if(--lc2c6b5>0)goto L2c6b7;
L2c6c0:;{int t1=X[0x5];r0=(t1)&0xffffff;}
{int t1=Y[0x5];b=0;fz=fe=0;fv=0;r5=(t1)&0xffffff;}
lc2c6c2=11;if(!lc2c6c2)goto L2c6cd;
L2c6c4:;{u32 t1=r0;{u32&r=t1;r=(r+0x8b)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{fz=fe=a;fv=0;}
if(fz!=0)goto L2c6ca;
lc2c6c2=1;
goto L2c6ce;
L2c6ca:;{r0=(r0+n0)&0xffffff;}
{r5=(r5+n5)&0xffffff;}
{{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;} E2c6c2:if(--lc2c6c2>0)goto L2c6c4;
L2c6cd:;goto L2c6cd;
L2c6ce:;{int t1=Y[0x943];y0=t1;}
{a=((i64)y0*1048576<<9);fv=0;fz=fe=a;}
{int t1=y0;u32 t2=r5;{u32&r=t2;r=(r+0x8b)&0xffffff;}X[toy(t2)]=t1;}
{int t1=lim(a);u32 t2=r0;{u32&r=t2;r=(r+0x8c)&0xffffff;}X[tox(t2)]=t1;}
L2c6d5:;{int t1=lim(b);u32 t2=r4;{u32&r=t2;r=(r+0x80)&0xffffff;}X[toy(t2)]=t1;}
{int t1=sx(r2);u32 t2=r0;{u32&r=t2;r=(r+0x8b)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r5;{u32&r=t1;r=(r+0x8c)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}

{int t1=lim(a);u32 t2=r5;{u32&r=t2;r=(r+0x8c)&0xffffff;}X[toy(t2)]=t1;}
{u32 t1=r0;{u32&r=t1;r=(r+0x8c)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{u32 t1=r1;{u32&r=t1;r=(r+0x80)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=X[0x943];x1=t1;}
{{i64 s=a;int n=3;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{fv=__builtin_add_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;}
{{i64 s=a;int n=3;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{b=rnd(b,0);fv=0;fz=fe=b;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=lim(b);u32 t2=r0;{u32&r=t2;r=(r+0x8c)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2-1)&0xffffff;r0=(t2)&0xffffff;}
{int t1=lim(a);y0=t1;}
{int t1=X[0x5];r1=(t1)&0xffffff;}
{int t1=Y[0x5];r4=(t1)&0xffffff;}
{SPILL;f_2c4a3_2(S);FILL;}
{a=((i64)y0<<32);}
{S.ret=0x2c6f4;SPILL;S.call(r0,2);if(S.skip){S.skip=0;return;}FILL;}
{int t1=X[0x5];r1=(t1)&0xffffff;}
{int t1=Y[0x5];r4=(t1)&0xffffff;}
goto L2c58c;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2c6f8_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.r0=r0;S.r1=r1;S.r4=r4;S.m0=m0;S.m1=m1;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;r0=S.r0;r1=S.r1;r4=S.r4;m0=S.m0;m1=S.m1;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2c6f9(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;u32 r0=S.r0;u32 r1=S.r1;u32 r4=S.r4;u32 m0=S.m0;u32 m1=S.m1;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc2c703=0;int lc2c70f=0;int lc2c715=0;int lc2c721=0;int lc2c72e=0;
{r1=(2111)&0xffffff;}
{x0=-65536;}
{int t1=x0;Y[0x3]=t1;}
{a=0;fz=fe=0;fv=0;r0=(192710)&0xffffff;}
for(int q=11;q>0;q--){{int t1=lim(a);u32 t2=r0;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;}}
{SPILL;f_119(S);FILL;}
{a=0;fz=fe=0;fv=0;b=(i64)(0)<<32;}
lc2c703=3;if(!lc2c703)goto L2c70f;
L2c705:;{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r+0x72)&0xffffff;}X[tox(t2)]=t1;}
{int t1=lim(a);u32 t2=r4;{u32&r=t2;r=(r+0x72)&0xffffff;}X[toy(t2)]=t1;}
{r1=(r1+1)&0xffffff;}
{r4=(r4+1)&0xffffff;}
{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r+0x72)&0xffffff;}X[tox(t2)]=t1;}
{r1=(r1+1)&0xffffff;}
{r4=(r4+1)&0xffffff;} E2c703:if(--lc2c703>0)goto L2c705;
L2c70f:;lc2c70f=2;if(!lc2c70f)goto L2c715;
L2c711:;{int t1=lim(a);u32 t2=r4;{u32&r=t2;r=(r+0x72)&0xffffff;}X[toy(t2)]=t1;}
{r1=(r1+1)&0xffffff;}
{r4=(r4+1)&0xffffff;} E2c70f:if(--lc2c70f>0)goto L2c711;
L2c715:;lc2c715=3;if(!lc2c715)goto L2c721;
L2c717:;{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r+0x72)&0xffffff;}X[tox(t2)]=t1;}
{int t1=lim(a);u32 t2=r4;{u32&r=t2;r=(r+0x72)&0xffffff;}X[toy(t2)]=t1;}
{r1=(r1+1)&0xffffff;}
{r4=(r4+1)&0xffffff;}
{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r+0x72)&0xffffff;}X[tox(t2)]=t1;}
{r1=(r1+1)&0xffffff;}
{r4=(r4+1)&0xffffff;} E2c715:if(--lc2c715>0)goto L2c717;
L2c721:;lc2c721=11;if(!lc2c721)goto L2c72a;
L2c723:;{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r+0x72)&0xffffff;}X[tox(t2)]=t1;}
{int t1=lim(b);u32 t2=r4;{u32&r=t2;r=(r+0x72)&0xffffff;}X[toy(t2)]=t1;}
{{u64 q=((i64)2<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{r1=(r1+1)&0xffffff;}
{r4=(r4+1)&0xffffff;} E2c721:if(--lc2c721>0)goto L2c723;
L2c72a:;{x0=192609;}
{x1=1;}
lc2c72e=11;if(!lc2c72e)goto L2c73c;
L2c730:;{int t1=x0;u32 t2=r1;{u32&r=t2;r=(r+0x72)&0xffffff;}X[tox(t2)]=t1;}
{int t1=lim(a);u32 t2=r4;{u32&r=t2;r=(r+0x72)&0xffffff;}X[toy(t2)]=t1;}
{r1=(r1+1)&0xffffff;}
{r4=(r4+1)&0xffffff;}
{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r+0x72)&0xffffff;}X[tox(t2)]=t1;}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=(r+0x72)&0xffffff;}X[toy(t2)]=t1;}
{r1=(r1+1)&0xffffff;}
{r4=(r4+1)&0xffffff;} E2c72e:if(--lc2c72e>0)goto L2c730;
L2c73c:;SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.r0=r0;S.r1=r1;S.r4=r4;S.m0=m0;S.m1=m1;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;r0=S.r0;r1=S.r1;r4=S.r4;m0=S.m0;m1=S.m1;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2c6fd_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;u32 r0=S.r0;u32 r1=S.r1;u32 r4=S.r4;u32 m0=S.m0;u32 m1=S.m1;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc2c703=0;int lc2c70f=0;int lc2c715=0;int lc2c721=0;int lc2c72e=0;
{a=0;fz=fe=0;fv=0;r0=(192710)&0xffffff;}
for(int q=11;q>0;q--){{int t1=lim(a);u32 t2=r0;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;}}
{SPILL;f_119(S);FILL;}
{a=0;fz=fe=0;fv=0;b=(i64)(0)<<32;}
lc2c703=3;if(!lc2c703)goto L2c70f;
L2c705:;{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r+0x72)&0xffffff;}X[tox(t2)]=t1;}
{int t1=lim(a);u32 t2=r4;{u32&r=t2;r=(r+0x72)&0xffffff;}X[toy(t2)]=t1;}
{r1=(r1+1)&0xffffff;}
{r4=(r4+1)&0xffffff;}
{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r+0x72)&0xffffff;}X[tox(t2)]=t1;}
{r1=(r1+1)&0xffffff;}
{r4=(r4+1)&0xffffff;} E2c703:if(--lc2c703>0)goto L2c705;
L2c70f:;lc2c70f=2;if(!lc2c70f)goto L2c715;
L2c711:;{int t1=lim(a);u32 t2=r4;{u32&r=t2;r=(r+0x72)&0xffffff;}X[toy(t2)]=t1;}
{r1=(r1+1)&0xffffff;}
{r4=(r4+1)&0xffffff;} E2c70f:if(--lc2c70f>0)goto L2c711;
L2c715:;lc2c715=3;if(!lc2c715)goto L2c721;
L2c717:;{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r+0x72)&0xffffff;}X[tox(t2)]=t1;}
{int t1=lim(a);u32 t2=r4;{u32&r=t2;r=(r+0x72)&0xffffff;}X[toy(t2)]=t1;}
{r1=(r1+1)&0xffffff;}
{r4=(r4+1)&0xffffff;}
{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r+0x72)&0xffffff;}X[tox(t2)]=t1;}
{r1=(r1+1)&0xffffff;}
{r4=(r4+1)&0xffffff;} E2c715:if(--lc2c715>0)goto L2c717;
L2c721:;lc2c721=11;if(!lc2c721)goto L2c72a;
L2c723:;{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r+0x72)&0xffffff;}X[tox(t2)]=t1;}
{int t1=lim(b);u32 t2=r4;{u32&r=t2;r=(r+0x72)&0xffffff;}X[toy(t2)]=t1;}
{{u64 q=((i64)2<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{r1=(r1+1)&0xffffff;}
{r4=(r4+1)&0xffffff;} E2c721:if(--lc2c721>0)goto L2c723;
L2c72a:;{x0=192609;}
{x1=1;}
lc2c72e=11;if(!lc2c72e)goto L2c73c;
L2c730:;{int t1=x0;u32 t2=r1;{u32&r=t2;r=(r+0x72)&0xffffff;}X[tox(t2)]=t1;}
{int t1=lim(a);u32 t2=r4;{u32&r=t2;r=(r+0x72)&0xffffff;}X[toy(t2)]=t1;}
{r1=(r1+1)&0xffffff;}
{r4=(r4+1)&0xffffff;}
{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r+0x72)&0xffffff;}X[tox(t2)]=t1;}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=(r+0x72)&0xffffff;}X[toy(t2)]=t1;}
{r1=(r1+1)&0xffffff;}
{r4=(r4+1)&0xffffff;} E2c72e:if(--lc2c72e>0)goto L2c730;
L2c73c:;SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.y0=y0;S.r0=r0;S.r1=r1;S.r4=r4;S.r5=r5;S.m0=m0;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;y0=S.y0;r0=S.r0;r1=S.r1;r4=S.r4;r5=S.r5;m0=S.m0;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2c73d_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int y0=S.y0;u32 r0=S.r0;u32 r1=S.r1;u32 r4=S.r4;u32 r5=S.r5;u32 m0=S.m0;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L2c73d;
Le65:;{int t1=sx(r5);X[0x2f0c4]=t1;}
{a=0;fz=fe=0;fv=0;r0=(192710)&0xffffff;}
for(int q=11;q>0;q--){{int t1=lim(a);u32 t2=r0;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;}}
{int t1=y0;a=((i64)y0<<32);X[0x6]=t1;}
{set1(a,(int)(a>>32)&(-512));fz=sx(a>>32);fv=0;}
{int t1=sx(r1);X[0x5]=t1;}
{int t1=sx(r4);Y[0x5]=t1;}
{int t1=lim(a);Y[0x6]=t1;}
SPILL;S.call(r5,2);return;
L2c73d:;{int t1=x0;x0=t1;}
{int t1=Y[0x8];y0=t1;}
goto Le65;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.y0=y0;S.r0=r0;S.r1=r1;S.r4=r4;S.r5=r5;S.m0=m0;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;y0=S.y0;r0=S.r0;r1=S.r1;r4=S.r4;r5=S.r5;m0=S.m0;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2c740_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int y0=S.y0;u32 r0=S.r0;u32 r1=S.r1;u32 r4=S.r4;u32 r5=S.r5;u32 m0=S.m0;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L2c740;
Le65:;{int t1=sx(r5);X[0x2f0c4]=t1;}
{a=0;fz=fe=0;fv=0;r0=(192710)&0xffffff;}
for(int q=11;q>0;q--){{int t1=lim(a);u32 t2=r0;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;}}
{int t1=y0;a=((i64)y0<<32);X[0x6]=t1;}
{set1(a,(int)(a>>32)&(-512));fz=sx(a>>32);fv=0;}
{int t1=sx(r1);X[0x5]=t1;}
{int t1=sx(r4);Y[0x5]=t1;}
{int t1=lim(a);Y[0x6]=t1;}
SPILL;S.call(r5,2);return;
L2c740:;{int t1=x0;x0=t1;}
{int t1=Y[0x9];y0=t1;}
goto Le65;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.y0=y0;S.r0=r0;S.r1=r1;S.r4=r4;S.r5=r5;S.m0=m0;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;y0=S.y0;r0=S.r0;r1=S.r1;r4=S.r4;r5=S.r5;m0=S.m0;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2c743_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int y0=S.y0;u32 r0=S.r0;u32 r1=S.r1;u32 r4=S.r4;u32 r5=S.r5;u32 m0=S.m0;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L2c743;
Le65:;{int t1=sx(r5);X[0x2f0c4]=t1;}
{a=0;fz=fe=0;fv=0;r0=(192710)&0xffffff;}
for(int q=11;q>0;q--){{int t1=lim(a);u32 t2=r0;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;}}
{int t1=y0;a=((i64)y0<<32);X[0x6]=t1;}
{set1(a,(int)(a>>32)&(-512));fz=sx(a>>32);fv=0;}
{int t1=sx(r1);X[0x5]=t1;}
{int t1=sx(r4);Y[0x5]=t1;}
{int t1=lim(a);Y[0x6]=t1;}
SPILL;S.call(r5,2);return;
L2c743:;{int t1=x0;x0=t1;}
{int t1=Y[0xa];y0=t1;}
goto Le65;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.y0=y0;S.r0=r0;S.r1=r1;S.r4=r4;S.r5=r5;S.m0=m0;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;y0=S.y0;r0=S.r0;r1=S.r1;r4=S.r4;r5=S.r5;m0=S.m0;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2c746_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int y0=S.y0;u32 r0=S.r0;u32 r1=S.r1;u32 r4=S.r4;u32 r5=S.r5;u32 m0=S.m0;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L2c746;
Le65:;{int t1=sx(r5);X[0x2f0c4]=t1;}
{a=0;fz=fe=0;fv=0;r0=(192710)&0xffffff;}
for(int q=11;q>0;q--){{int t1=lim(a);u32 t2=r0;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;}}
{int t1=y0;a=((i64)y0<<32);X[0x6]=t1;}
{set1(a,(int)(a>>32)&(-512));fz=sx(a>>32);fv=0;}
{int t1=sx(r1);X[0x5]=t1;}
{int t1=sx(r4);Y[0x5]=t1;}
{int t1=lim(a);Y[0x6]=t1;}
SPILL;S.call(r5,2);return;
L2c746:;{int t1=x0;x0=t1;}
{int t1=Y[0xb];y0=t1;}
goto Le65;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.y0=y0;S.r0=r0;S.r1=r1;S.r4=r4;S.r5=r5;S.m0=m0;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;y0=S.y0;r0=S.r0;r1=S.r1;r4=S.r4;r5=S.r5;m0=S.m0;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2c749_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int y0=S.y0;u32 r0=S.r0;u32 r1=S.r1;u32 r4=S.r4;u32 r5=S.r5;u32 m0=S.m0;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L2c749;
Le65:;{int t1=sx(r5);X[0x2f0c4]=t1;}
{a=0;fz=fe=0;fv=0;r0=(192710)&0xffffff;}
for(int q=11;q>0;q--){{int t1=lim(a);u32 t2=r0;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;}}
{int t1=y0;a=((i64)y0<<32);X[0x6]=t1;}
{set1(a,(int)(a>>32)&(-512));fz=sx(a>>32);fv=0;}
{int t1=sx(r1);X[0x5]=t1;}
{int t1=sx(r4);Y[0x5]=t1;}
{int t1=lim(a);Y[0x6]=t1;}
SPILL;S.call(r5,2);return;
L2c749:;{int t1=x0;x0=t1;}
{int t1=Y[0xc];y0=t1;}
goto Le65;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.y0=y0;S.r0=r0;S.r1=r1;S.r4=r4;S.r5=r5;S.m0=m0;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;y0=S.y0;r0=S.r0;r1=S.r1;r4=S.r4;r5=S.r5;m0=S.m0;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2c74c_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int y0=S.y0;u32 r0=S.r0;u32 r1=S.r1;u32 r4=S.r4;u32 r5=S.r5;u32 m0=S.m0;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L2c74c;
Le65:;{int t1=sx(r5);X[0x2f0c4]=t1;}
{a=0;fz=fe=0;fv=0;r0=(192710)&0xffffff;}
for(int q=11;q>0;q--){{int t1=lim(a);u32 t2=r0;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;}}
{int t1=y0;a=((i64)y0<<32);X[0x6]=t1;}
{set1(a,(int)(a>>32)&(-512));fz=sx(a>>32);fv=0;}
{int t1=sx(r1);X[0x5]=t1;}
{int t1=sx(r4);Y[0x5]=t1;}
{int t1=lim(a);Y[0x6]=t1;}
SPILL;S.call(r5,2);return;
L2c74c:;{int t1=x0;x0=t1;}
{int t1=X[0x3];r0=(t1)&0xffffff;}



{u32 t1=r0;{u32&r=t1;r=(r+0x4)&0xffffff;}int t2=X[atx(t1)];y0=t2;}
goto Le65;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.y0=y0;S.r0=r0;S.r1=r1;S.r4=r4;S.r5=r5;S.m0=m0;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;y0=S.y0;r0=S.r0;r1=S.r1;r4=S.r4;r5=S.r5;m0=S.m0;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2c753_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int y0=S.y0;u32 r0=S.r0;u32 r1=S.r1;u32 r4=S.r4;u32 r5=S.r5;u32 m0=S.m0;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L2c753;
Le65:;{int t1=sx(r5);X[0x2f0c4]=t1;}
{a=0;fz=fe=0;fv=0;r0=(192710)&0xffffff;}
for(int q=11;q>0;q--){{int t1=lim(a);u32 t2=r0;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;}}
{int t1=y0;a=((i64)y0<<32);X[0x6]=t1;}
{set1(a,(int)(a>>32)&(-512));fz=sx(a>>32);fv=0;}
{int t1=sx(r1);X[0x5]=t1;}
{int t1=sx(r4);Y[0x5]=t1;}
{int t1=lim(a);Y[0x6]=t1;}
SPILL;S.call(r5,2);return;
L2c753:;{int t1=x0;x0=t1;}
{int t1=X[0x3];r0=(t1)&0xffffff;}



{u32 t1=r0;{u32&r=t1;r=(r+0x4)&0xffffff;}int t2=X[aty(t1)];y0=t2;}
goto Le65;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.y0=y0;S.r0=r0;S.r1=r1;S.r4=r4;S.r5=r5;S.m0=m0;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;y0=S.y0;r0=S.r0;r1=S.r1;r4=S.r4;r5=S.r5;m0=S.m0;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2c75a_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int y0=S.y0;u32 r0=S.r0;u32 r1=S.r1;u32 r4=S.r4;u32 r5=S.r5;u32 m0=S.m0;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L2c75a;
Le65:;{int t1=sx(r5);X[0x2f0c4]=t1;}
{a=0;fz=fe=0;fv=0;r0=(192710)&0xffffff;}
for(int q=11;q>0;q--){{int t1=lim(a);u32 t2=r0;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;}}
{int t1=y0;a=((i64)y0<<32);X[0x6]=t1;}
{set1(a,(int)(a>>32)&(-512));fz=sx(a>>32);fv=0;}
{int t1=sx(r1);X[0x5]=t1;}
{int t1=sx(r4);Y[0x5]=t1;}
{int t1=lim(a);Y[0x6]=t1;}
SPILL;S.call(r5,2);return;
L2c75a:;{int t1=x0;x0=t1;}
{int t1=X[0x3];r0=(t1)&0xffffff;}


{x0=3932160;}
{u32 t1=r0;{u32&r=t1;r=(r+0x3)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}

{int t1=lim(a);y0=t1;}
goto Le65;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.y0=y0;S.r0=r0;S.r1=r1;S.r4=r4;S.r5=r5;S.m0=m0;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;y0=S.y0;r0=S.r0;r1=S.r1;r4=S.r4;r5=S.r5;m0=S.m0;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2c765_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int y0=S.y0;u32 r0=S.r0;u32 r1=S.r1;u32 r4=S.r4;u32 r5=S.r5;u32 m0=S.m0;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L2c765;
Le65:;{int t1=sx(r5);X[0x2f0c4]=t1;}
{a=0;fz=fe=0;fv=0;r0=(192710)&0xffffff;}
for(int q=11;q>0;q--){{int t1=lim(a);u32 t2=r0;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;}}
{int t1=y0;a=((i64)y0<<32);X[0x6]=t1;}
{set1(a,(int)(a>>32)&(-512));fz=sx(a>>32);fv=0;}
{int t1=sx(r1);X[0x5]=t1;}
{int t1=sx(r4);Y[0x5]=t1;}
{int t1=lim(a);Y[0x6]=t1;}
SPILL;S.call(r5,2);return;
L2c765:;{int t1=x0;x0=t1;}
{int t1=Y[0x3];r0=(t1)&0xffffff;}



{u32 t1=r0;{u32&r=t1;r=(r+0x2)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}

{int t1=lim(a);y0=t1;}
goto Le65;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.r6=r6;S.n1=n1;S.n2=n2;S.n6=n6;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;r6=S.r6;n1=S.n1;n2=S.n2;n6=S.n6;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_3b800_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 r6=S.r6;u32 n1=S.n1;u32 n2=S.n2;u32 n6=S.n6;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc3b812=0;int lc3b865=0;int lc3b875=0;int lc3b883=0;int lc3b890=0;int lc3b8a7=0;
{int t1=Y[0x3];r2=(t1)&0xffffff;}
{x0=173706;}
{u32 t1=r1;{u32&r=t1;r=(r+0x26)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;n2=(6)&0xffffff;}
if(fz==0)goto L3b897;
{u32 t1=r2;{u32&r=t1;r=(r+0xa)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{fz=fe=a;fv=0;}
if(fz!=0){SPILL;f_2992a_2(S);FILL;}
{u32 t1=r1;{u32&r=t1;r=(r-0xe)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{x0=2097152;}
{int t1=lim(a);{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;y1=t1;}
{int t1=X[0x2cac4];x0=t1;}
{u32 t1=r6;int t2=X[aty(t1)];r6=agu(r6,sx(1),m6);x1=t2;}
if((fz==0||(fz<0)!=fv))goto L3b81a;
lc3b812=x0&0xffffff;if(!lc3b812)goto L3b81a;
L3b814:;{u32 t1=r6;int t2=X[aty(t1)];r6=agu(r6,sx(1),m6);a=((i64)y1*x1<<9);fv=0;fz=fe=a;x0=t2;}
{{i64 s=a;int n=2;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{u32 t1=r6;int t2=X[aty(t1)];r6=agu(r6,-sx(n6),m6);b=((i64)x0*y1<<9);fv=0;fz=fe=b;x1=t2;}
{{i64 s=b;int n=2;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{int t1=lim(a);u32 t2=r6;r6=agu(r6,sx(1),m6);X[toy(t2)]=t1;}
{int t1=lim(b);u32 t2=r6;r6=agu(r6,sx(n6),m6);a=((i64)y1<<32);X[toy(t2)]=t1;} E3b812:if(--lc3b812>0)goto L3b814;
L3b81a:;{{i64 s=a;int n=2;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{r6=agu(r6,-sx(1),m6);}
{int t1=lim(a);X[0xd]=t1;}
{u32 t1=r0;{u32&r=t1;r=(r+0x5)&0xffffff;}int t2=X[aty(t1)];x1=t2;}
{b=((i64)x1*2097152<<9);fv=0;fz=fe=b;}
{u32 t1=r2;{u32&r=t1;r=(r+0x5)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=Y[0x8];fv=b==INT64_MIN;b=mag(b);fz=fe=b;y0=t1;}
{u32 t1=r4;{u32&r=t1;r=(r-0x13)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{r2=(r2+n2)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;}
{int t1=X[0xd];x0=t1;}
{int t1=lim(a);x1=t1;}
{int t1=lim(b);a=((i64)x1*x0<<9);fv=0;fz=fe=a;y0=t1;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2+1)&0xffffff;x1=t2;}
{int t1=X[atx(r2)];int t2=lim(a);x0=t1;y1=t2;}
{int t1=x1,t2=x0;fv=__builtin_sub_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;X[0xd]=t1;Y[0xd]=t2;}

{int t1=lim(a);y1=t1;}
{u32 t1=r4;{u32&r=t1;r=(r-0xe)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{u32 t1=r1;{u32&r=t1;r=(r-0xc)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=Y[0xb];y0=t1;}
{fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;}
{fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;}
{u32 t1=r0;{u32&r=t1;r=(r+0x4)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{u32 t1=r4;{u32&r=t1;r=(r-0xd)&0xffffff;}int t2=X[aty(t1)];y0=t2;}
{fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;}
{fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;}
{u32 t1=r0;{u32&r=t1;r=(r+0x5)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{u32 t1=r4;{u32&r=t1;r=(r-0xc)&0xffffff;}int t2=X[aty(t1)];y0=t2;}
{b=((i64)y0*x0<<9);fv=0;fz=fe=b;}
{int t1=lim(a);fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x0=t1;}

{int t1=lim(b);b=(i64)(t1)<<32;}
{{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{fv=b==INT64_MIN;b=mag(b);fz=fe=b;}
{r5=(2296)&0xffffff;}
{int t1=lim(b);y0=t1;}
{fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;}

{int t1=lim(a);y0=t1;}
{u32 t1=r5;int t2=X[atx(t1)],t3=X[aty(t1)];r5=(r5+1)&0xffffff;a=(i64)(t2)<<32;b=(i64)(t3)<<32;}
{u32 t1=r5;int t2=X[atx(t1)],t3=X[aty(t1)];r5=(r5+1)&0xffffff;x1=t2;x0=t3;}
if((fz<0)!=fv)goto L3b847;
{int t1=X[atx(r5)],t2=X[aty(r5)];x1=t1;x0=t2;}
L3b847:;{fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;r0=(13)&0xffffff;}
{r1=(2944)&0xffffff;}
{int t1=lim(a);fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x1=t1;}
{int t1=X[0x2cac7];n1=(t1)&0xffffff;}
{int t1=lim(b);a=((i64)y1*x1<<9);fv=0;fz=fe=a;x0=t1;}
{int t1=X[atx(r0)],t2=X[aty(r0)];b=((i64)x0*y1<<9);fv=0;fz=fe=b;x1=t1;x0=t2;}
{int t1=X[0x2cac5];{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;y1=t1;}
{r1=(r1+n1)&0xffffff;}
{int t1=lim(a);{u64 q=((i64)x1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x1=t1;}
{int t1=sx(r0);a=((i64)y1*x1<<9);fv=0;fz=fe=a;r4=(t1)&0xffffff;}
{int t1=lim(b);x0=t1;}
{int t1=sx(r1);b=((i64)x0*y1<<9);fv=0;fz=fe=b;r5=(t1)&0xffffff;}
{int t1=lim(a);x0=t1;}
{int t1=lim(b);X[0xe]=t1;}
{int t1=X[0x2ccc8];b=(i64)(t1)<<32;}
{fz=fe=b;fv=0;}
if(fz==0)goto L3b87d;
{int t1=sx(r5);r0=(t1)&0xffffff;}
{int t1=Y[0xd];b=(i64)(t1)<<32;}
{int t1=sx(r5);r1=(t1)&0xffffff;}
{int t1=lim(b);u32 t2=r6;int t3=X[aty(t2)];r6=agu(r6,sx(1),m6);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x1=t1;y0=t3;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;a=(i64)(t2)<<32;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;y1=t2;}
{int t1=X[0x2cac3];y0=t1;}
lc3b865=y0&0xffffff;if(!lc3b865)goto L3b86a;
L3b867:;{int t1=lim(b);u32 t2=r6;int t3=X[aty(t2)];r6=agu(r6,sx(1),m6);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x1=t1;y0=t3;}
{int t1=lim(a);u32 t2=r1;r1=(r1+1)&0xffffff;a=((i64)y1<<32);X[tox(t2)]=t1;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;y1=t2;} E3b865:if(--lc3b865>0)goto L3b867;
L3b86a:;{int t1=lim(b);X[tox(r2)]=t1;}
{int t1=lim(a);u32 t2=r1;r1=(r1+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=sx(r5);r1=(t1)&0xffffff;}
{int t1=sx(r5);r0=(t1)&0xffffff;}
{int t1=X[0xd];b=(i64)(t1)<<32;}
{int t1=X[0xe];x0=t1;}
{int t1=lim(b);u32 t2=r6;int t3=X[aty(t2)];r6=agu(r6,sx(1),m6);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x1=t1;y0=t3;}
{u32 t1=r0;int t2=X[aty(t1)];r0=(r0+1)&0xffffff;a=(i64)(t2)<<32;}
{u32 t1=r0;int t2=X[aty(t1)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;y1=t2;}
{int t1=X[0x2cac3];y0=t1;}
lc3b875=y0&0xffffff;if(!lc3b875)goto L3b87a;
L3b877:;{int t1=lim(b);u32 t2=r6;int t3=X[aty(t2)];r6=agu(r6,sx(1),m6);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x1=t1;y0=t3;}
{int t1=lim(a);u32 t2=r1;r1=(r1+1)&0xffffff;a=((i64)y1<<32);X[toy(t2)]=t1;}
{u32 t1=r0;int t2=X[aty(t1)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;y1=t2;} E3b875:if(--lc3b875>0)goto L3b877;
L3b87a:;{int t1=lim(b);u32 t2=r2;{u32&r=t2;r=(r-0x1)&0xffffff;}X[tox(t2)]=t1;}
{int t1=lim(a);u32 t2=r1;r1=(r1+1)&0xffffff;X[toy(t2)]=t1;}
SPILL;return;
L3b87d:;{int t1=Y[0xd];b=(i64)(t1)<<32;}
{int t1=sx(r5);r1=(t1)&0xffffff;}
{int t1=lim(b);u32 t2=r6;int t3=X[aty(t2)];r6=agu(r6,sx(1),m6);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x1=t1;y0=t3;}
{a=((i64)x1*y0<<9);fv=0;fz=fe=a;}
{int t1=X[0x2cac3];y0=t1;}
lc3b883=y0&0xffffff;if(!lc3b883)goto L3b887;
L3b885:;{int t1=lim(b);u32 t2=r6;int t3=X[aty(t2)];r6=agu(r6,sx(1),m6);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x1=t1;y0=t3;}
{int t1=lim(a);u32 t2=r1;r1=(r1+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;} E3b883:if(--lc3b883>0)goto L3b885;
L3b887:;{int t1=lim(b);X[tox(r2)]=t1;}
{int t1=lim(a);u32 t2=r1;r1=(r1+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=X[0xd];b=(i64)(t1)<<32;}
{int t1=X[0xe];x0=t1;}
{int t1=sx(r5);r1=(t1)&0xffffff;}
{int t1=lim(b);u32 t2=r6;int t3=X[aty(t2)];r6=agu(r6,sx(1),m6);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x1=t1;y0=t3;}
{a=((i64)x1*y0<<9);fv=0;fz=fe=a;}
{int t1=X[0x2cac3];y0=t1;}
lc3b890=y0&0xffffff;if(!lc3b890)goto L3b894;
L3b892:;{int t1=lim(b);u32 t2=r6;int t3=X[aty(t2)];r6=agu(r6,sx(1),m6);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x1=t1;y0=t3;}
{int t1=lim(a);u32 t2=r1;r1=(r1+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[toy(t2)]=t1;} E3b890:if(--lc3b890>0)goto L3b892;
L3b894:;{int t1=lim(b);u32 t2=r2;{u32&r=t2;r=(r-0x1)&0xffffff;}X[tox(t2)]=t1;}
{int t1=lim(a);u32 t2=r1;r1=(r1+1)&0xffffff;X[toy(t2)]=t1;}
SPILL;return;
L3b897:;{u32 t1=r0;{u32&r=t1;r=(r+0x5)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{int t1=x0;Y[0xe]=t1;}
{x0=8388607;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x5)&0xffffff;}X[toy(t2)]=t1;}
{n2=(6)&0xffffff;}
{SPILL;f_3b807_2(S);FILL;}
{int t1=X[0x3];r0=(t1)&0xffffff;}
{int t1=Y[0x3];r2=(t1)&0xffffff;}
{int t1=X[0x1];r1=(t1)&0xffffff;}
{int t1=Y[0x1];r4=(t1)&0xffffff;}
{x0=-8388608;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x5)&0xffffff;}X[toy(t2)]=t1;}
{n2=(8)&0xffffff;}
{int t1=X[0x2cac2];x0=t1;}
lc3b8a7=x0&0xffffff;if(!lc3b8a7)goto L3b8ab;
L3b8a9:;{int t1=X[atx(r6)];x0=t1;}
{int t1=x0;u32 t2=r6;r6=agu(r6,sx(1),m6);X[toy(t2)]=t1;} E3b8a7:if(--lc3b8a7>0)goto L3b8a9;
L3b8ab:;{SPILL;f_3b807_2(S);FILL;}
{int t1=X[0x3];r0=(t1)&0xffffff;}
{int t1=Y[0xe];x0=t1;}


{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x5)&0xffffff;}X[toy(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.r6=r6;S.n1=n1;S.n2=n2;S.n6=n6;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;r6=S.r6;n1=S.n1;n2=S.n2;n6=S.n6;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_3b800_7(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 r6=S.r6;u32 n1=S.n1;u32 n2=S.n2;u32 n6=S.n6;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc3b812=0;int lc3b865=0;int lc3b875=0;int lc3b883=0;int lc3b890=0;int lc3b8a7=0;
{int t1=Y[0x3];r2=(t1)&0xffffff;}
{x0=173706;}
{u32 t1=r1;{u32&r=t1;r=(r+0x26)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;n2=(6)&0xffffff;}
if(fz==0)goto L3b897;
{u32 t1=r2;{u32&r=t1;r=(r+0xa)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{fz=fe=a;fv=0;}
if(fz!=0){SPILL;f_2992a_7(S);FILL;}
{u32 t1=r1;{u32&r=t1;r=(r-0xe)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{x0=2097152;}
{int t1=lim(a);{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;y1=t1;}
{int t1=X[0x2cac4];x0=t1;}
{u32 t1=r6;int t2=X[aty(t1)];r6=modu(r6,sx(1),0x2);x1=t2;}
if((fz==0||(fz<0)!=fv))goto L3b81a;
lc3b812=x0&0xffffff;if(!lc3b812)goto L3b81a;
L3b814:;{u32 t1=r6;int t2=X[aty(t1)];r6=modu(r6,sx(1),0x2);a=((i64)y1*x1<<9);fv=0;fz=fe=a;x0=t2;}
{{i64 s=a;int n=2;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{u32 t1=r6;int t2=X[aty(t1)];r6=modu(r6,-sx(n6),0x2);b=((i64)x0*y1<<9);fv=0;fz=fe=b;x1=t2;}
{{i64 s=b;int n=2;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{int t1=lim(a);u32 t2=r6;r6=modu(r6,sx(1),0x2);X[toy(t2)]=t1;}
{int t1=lim(b);u32 t2=r6;r6=modu(r6,sx(n6),0x2);a=((i64)y1<<32);X[toy(t2)]=t1;} E3b812:if(--lc3b812>0)goto L3b814;
L3b81a:;{{i64 s=a;int n=2;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{r6=modu(r6,-sx(1),0x2);}
{int t1=lim(a);X[0xd]=t1;}
{u32 t1=r0;{u32&r=t1;r=(r+0x5)&0xffffff;}int t2=X[aty(t1)];x1=t2;}
{b=((i64)x1*2097152<<9);fv=0;fz=fe=b;}
{u32 t1=r2;{u32&r=t1;r=(r+0x5)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=Y[0x8];fv=b==INT64_MIN;b=mag(b);fz=fe=b;y0=t1;}
{u32 t1=r4;{u32&r=t1;r=(r-0x13)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{r2=(r2+n2)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;}
{int t1=X[0xd];x0=t1;}
{int t1=lim(a);x1=t1;}
{int t1=lim(b);a=((i64)x1*x0<<9);fv=0;fz=fe=a;y0=t1;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2+1)&0xffffff;x1=t2;}
{int t1=X[atx(r2)];int t2=lim(a);x0=t1;y1=t2;}
{int t1=x1,t2=x0;fv=__builtin_sub_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;X[0xd]=t1;Y[0xd]=t2;}

{int t1=lim(a);y1=t1;}
{u32 t1=r4;{u32&r=t1;r=(r-0xe)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{u32 t1=r1;{u32&r=t1;r=(r-0xc)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=Y[0xb];y0=t1;}
{fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;}
{fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;}
{u32 t1=r0;{u32&r=t1;r=(r+0x4)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{u32 t1=r4;{u32&r=t1;r=(r-0xd)&0xffffff;}int t2=X[aty(t1)];y0=t2;}
{fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;}
{fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;}
{u32 t1=r0;{u32&r=t1;r=(r+0x5)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{u32 t1=r4;{u32&r=t1;r=(r-0xc)&0xffffff;}int t2=X[aty(t1)];y0=t2;}
{b=((i64)y0*x0<<9);fv=0;fz=fe=b;}
{int t1=lim(a);fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x0=t1;}

{int t1=lim(b);b=(i64)(t1)<<32;}
{{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{fv=b==INT64_MIN;b=mag(b);fz=fe=b;}
{r5=(2296)&0xffffff;}
{int t1=lim(b);y0=t1;}
{fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;}

{int t1=lim(a);y0=t1;}
{u32 t1=r5;int t2=X[atx(t1)],t3=X[aty(t1)];r5=(r5+1)&0xffffff;a=(i64)(t2)<<32;b=(i64)(t3)<<32;}
{u32 t1=r5;int t2=X[atx(t1)],t3=X[aty(t1)];r5=(r5+1)&0xffffff;x1=t2;x0=t3;}
if((fz<0)!=fv)goto L3b847;
{int t1=X[atx(r5)],t2=X[aty(r5)];x1=t1;x0=t2;}
L3b847:;{fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;r0=(13)&0xffffff;}
{r1=(2944)&0xffffff;}
{int t1=lim(a);fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x1=t1;}
{int t1=X[0x2cac7];n1=(t1)&0xffffff;}
{int t1=lim(b);a=((i64)y1*x1<<9);fv=0;fz=fe=a;x0=t1;}
{int t1=X[atx(r0)],t2=X[aty(r0)];b=((i64)x0*y1<<9);fv=0;fz=fe=b;x1=t1;x0=t2;}
{int t1=X[0x2cac5];{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;y1=t1;}
{r1=(r1+n1)&0xffffff;}
{int t1=lim(a);{u64 q=((i64)x1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x1=t1;}
{int t1=sx(r0);a=((i64)y1*x1<<9);fv=0;fz=fe=a;r4=(t1)&0xffffff;}
{int t1=lim(b);x0=t1;}
{int t1=sx(r1);b=((i64)x0*y1<<9);fv=0;fz=fe=b;r5=(t1)&0xffffff;}
{int t1=lim(a);x0=t1;}
{int t1=lim(b);X[0xe]=t1;}
{int t1=X[0x2ccc8];b=(i64)(t1)<<32;}
{fz=fe=b;fv=0;}
if(fz==0)goto L3b87d;
{int t1=sx(r5);r0=(t1)&0xffffff;}
{int t1=Y[0xd];b=(i64)(t1)<<32;}
{int t1=sx(r5);r1=(t1)&0xffffff;}
{int t1=lim(b);u32 t2=r6;int t3=X[aty(t2)];r6=modu(r6,sx(1),0x2);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x1=t1;y0=t3;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;a=(i64)(t2)<<32;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;y1=t2;}
{int t1=X[0x2cac3];y0=t1;}
lc3b865=y0&0xffffff;if(!lc3b865)goto L3b86a;
L3b867:;{int t1=lim(b);u32 t2=r6;int t3=X[aty(t2)];r6=modu(r6,sx(1),0x2);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x1=t1;y0=t3;}
{int t1=lim(a);u32 t2=r1;r1=(r1+1)&0xffffff;a=((i64)y1<<32);X[tox(t2)]=t1;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;y1=t2;} E3b865:if(--lc3b865>0)goto L3b867;
L3b86a:;{int t1=lim(b);X[tox(r2)]=t1;}
{int t1=lim(a);u32 t2=r1;r1=(r1+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=sx(r5);r1=(t1)&0xffffff;}
{int t1=sx(r5);r0=(t1)&0xffffff;}
{int t1=X[0xd];b=(i64)(t1)<<32;}
{int t1=X[0xe];x0=t1;}
{int t1=lim(b);u32 t2=r6;int t3=X[aty(t2)];r6=modu(r6,sx(1),0x2);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x1=t1;y0=t3;}
{u32 t1=r0;int t2=X[aty(t1)];r0=(r0+1)&0xffffff;a=(i64)(t2)<<32;}
{u32 t1=r0;int t2=X[aty(t1)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;y1=t2;}
{int t1=X[0x2cac3];y0=t1;}
lc3b875=y0&0xffffff;if(!lc3b875)goto L3b87a;
L3b877:;{int t1=lim(b);u32 t2=r6;int t3=X[aty(t2)];r6=modu(r6,sx(1),0x2);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x1=t1;y0=t3;}
{int t1=lim(a);u32 t2=r1;r1=(r1+1)&0xffffff;a=((i64)y1<<32);X[toy(t2)]=t1;}
{u32 t1=r0;int t2=X[aty(t1)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;y1=t2;} E3b875:if(--lc3b875>0)goto L3b877;
L3b87a:;{int t1=lim(b);u32 t2=r2;{u32&r=t2;r=(r-0x1)&0xffffff;}X[tox(t2)]=t1;}
{int t1=lim(a);u32 t2=r1;r1=(r1+1)&0xffffff;X[toy(t2)]=t1;}
SPILL;return;
L3b87d:;{int t1=Y[0xd];b=(i64)(t1)<<32;}
{int t1=sx(r5);r1=(t1)&0xffffff;}
{int t1=lim(b);u32 t2=r6;int t3=X[aty(t2)];r6=modu(r6,sx(1),0x2);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x1=t1;y0=t3;}
{a=((i64)x1*y0<<9);fv=0;fz=fe=a;}
{int t1=X[0x2cac3];y0=t1;}
lc3b883=y0&0xffffff;if(!lc3b883)goto L3b887;
L3b885:;{int t1=lim(b);u32 t2=r6;int t3=X[aty(t2)];r6=modu(r6,sx(1),0x2);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x1=t1;y0=t3;}
{int t1=lim(a);u32 t2=r1;r1=(r1+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;} E3b883:if(--lc3b883>0)goto L3b885;
L3b887:;{int t1=lim(b);X[tox(r2)]=t1;}
{int t1=lim(a);u32 t2=r1;r1=(r1+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=X[0xd];b=(i64)(t1)<<32;}
{int t1=X[0xe];x0=t1;}
{int t1=sx(r5);r1=(t1)&0xffffff;}
{int t1=lim(b);u32 t2=r6;int t3=X[aty(t2)];r6=modu(r6,sx(1),0x2);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x1=t1;y0=t3;}
{a=((i64)x1*y0<<9);fv=0;fz=fe=a;}
{int t1=X[0x2cac3];y0=t1;}
lc3b890=y0&0xffffff;if(!lc3b890)goto L3b894;
L3b892:;{int t1=lim(b);u32 t2=r6;int t3=X[aty(t2)];r6=modu(r6,sx(1),0x2);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x1=t1;y0=t3;}
{int t1=lim(a);u32 t2=r1;r1=(r1+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[toy(t2)]=t1;} E3b890:if(--lc3b890>0)goto L3b892;
L3b894:;{int t1=lim(b);u32 t2=r2;{u32&r=t2;r=(r-0x1)&0xffffff;}X[tox(t2)]=t1;}
{int t1=lim(a);u32 t2=r1;r1=(r1+1)&0xffffff;X[toy(t2)]=t1;}
SPILL;return;
L3b897:;{u32 t1=r0;{u32&r=t1;r=(r+0x5)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{int t1=x0;Y[0xe]=t1;}
{x0=8388607;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x5)&0xffffff;}X[toy(t2)]=t1;}
{n2=(6)&0xffffff;}
{SPILL;f_3b807_7(S);FILL;}
{int t1=X[0x3];r0=(t1)&0xffffff;}
{int t1=Y[0x3];r2=(t1)&0xffffff;}
{int t1=X[0x1];r1=(t1)&0xffffff;}
{int t1=Y[0x1];r4=(t1)&0xffffff;}
{x0=-8388608;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x5)&0xffffff;}X[toy(t2)]=t1;}
{n2=(8)&0xffffff;}
{int t1=X[0x2cac2];x0=t1;}
lc3b8a7=x0&0xffffff;if(!lc3b8a7)goto L3b8ab;
L3b8a9:;{int t1=X[atx(r6)];x0=t1;}
{int t1=x0;u32 t2=r6;r6=modu(r6,sx(1),0x2);X[toy(t2)]=t1;} E3b8a7:if(--lc3b8a7>0)goto L3b8a9;
L3b8ab:;{SPILL;f_3b807_7(S);FILL;}
{int t1=X[0x3];r0=(t1)&0xffffff;}
{int t1=Y[0xe];x0=t1;}


{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x5)&0xffffff;}X[toy(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.r6=r6;S.n1=n1;S.n2=n2;S.n6=n6;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;r6=S.r6;n1=S.n1;n2=S.n2;n6=S.n6;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_3b807_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 r6=S.r6;u32 n1=S.n1;u32 n2=S.n2;u32 n6=S.n6;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc3b812=0;int lc3b865=0;int lc3b875=0;int lc3b883=0;int lc3b890=0;
{u32 t1=r2;{u32&r=t1;r=(r+0xa)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{fz=fe=a;fv=0;}
if(fz!=0){SPILL;f_2992a_2(S);FILL;}
{u32 t1=r1;{u32&r=t1;r=(r-0xe)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{x0=2097152;}
{int t1=lim(a);{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;y1=t1;}
{int t1=X[0x2cac4];x0=t1;}
{u32 t1=r6;int t2=X[aty(t1)];r6=agu(r6,sx(1),m6);x1=t2;}
if((fz==0||(fz<0)!=fv))goto L3b81a;
lc3b812=x0&0xffffff;if(!lc3b812)goto L3b81a;
L3b814:;{u32 t1=r6;int t2=X[aty(t1)];r6=agu(r6,sx(1),m6);a=((i64)y1*x1<<9);fv=0;fz=fe=a;x0=t2;}
{{i64 s=a;int n=2;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{u32 t1=r6;int t2=X[aty(t1)];r6=agu(r6,-sx(n6),m6);b=((i64)x0*y1<<9);fv=0;fz=fe=b;x1=t2;}
{{i64 s=b;int n=2;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{int t1=lim(a);u32 t2=r6;r6=agu(r6,sx(1),m6);X[toy(t2)]=t1;}
{int t1=lim(b);u32 t2=r6;r6=agu(r6,sx(n6),m6);a=((i64)y1<<32);X[toy(t2)]=t1;} E3b812:if(--lc3b812>0)goto L3b814;
L3b81a:;{{i64 s=a;int n=2;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{r6=agu(r6,-sx(1),m6);}
{int t1=lim(a);X[0xd]=t1;}
{u32 t1=r0;{u32&r=t1;r=(r+0x5)&0xffffff;}int t2=X[aty(t1)];x1=t2;}
{b=((i64)x1*2097152<<9);fv=0;fz=fe=b;}
{u32 t1=r2;{u32&r=t1;r=(r+0x5)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=Y[0x8];fv=b==INT64_MIN;b=mag(b);fz=fe=b;y0=t1;}
{u32 t1=r4;{u32&r=t1;r=(r-0x13)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{r2=(r2+n2)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;}
{int t1=X[0xd];x0=t1;}
{int t1=lim(a);x1=t1;}
{int t1=lim(b);a=((i64)x1*x0<<9);fv=0;fz=fe=a;y0=t1;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2+1)&0xffffff;x1=t2;}
{int t1=X[atx(r2)];int t2=lim(a);x0=t1;y1=t2;}
{int t1=x1,t2=x0;fv=__builtin_sub_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;X[0xd]=t1;Y[0xd]=t2;}

{int t1=lim(a);y1=t1;}
{u32 t1=r4;{u32&r=t1;r=(r-0xe)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{u32 t1=r1;{u32&r=t1;r=(r-0xc)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=Y[0xb];y0=t1;}
{fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;}
{fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;}
{u32 t1=r0;{u32&r=t1;r=(r+0x4)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{u32 t1=r4;{u32&r=t1;r=(r-0xd)&0xffffff;}int t2=X[aty(t1)];y0=t2;}
{fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;}
{fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;}
{u32 t1=r0;{u32&r=t1;r=(r+0x5)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{u32 t1=r4;{u32&r=t1;r=(r-0xc)&0xffffff;}int t2=X[aty(t1)];y0=t2;}
{b=((i64)y0*x0<<9);fv=0;fz=fe=b;}
{int t1=lim(a);fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x0=t1;}

{int t1=lim(b);b=(i64)(t1)<<32;}
{{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{fv=b==INT64_MIN;b=mag(b);fz=fe=b;}
{r5=(2296)&0xffffff;}
{int t1=lim(b);y0=t1;}
{fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;}

{int t1=lim(a);y0=t1;}
{u32 t1=r5;int t2=X[atx(t1)],t3=X[aty(t1)];r5=(r5+1)&0xffffff;a=(i64)(t2)<<32;b=(i64)(t3)<<32;}
{u32 t1=r5;int t2=X[atx(t1)],t3=X[aty(t1)];r5=(r5+1)&0xffffff;x1=t2;x0=t3;}
if((fz<0)!=fv)goto L3b847;
{int t1=X[atx(r5)],t2=X[aty(r5)];x1=t1;x0=t2;}
L3b847:;{fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;r0=(13)&0xffffff;}
{r1=(2944)&0xffffff;}
{int t1=lim(a);fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x1=t1;}
{int t1=X[0x2cac7];n1=(t1)&0xffffff;}
{int t1=lim(b);a=((i64)y1*x1<<9);fv=0;fz=fe=a;x0=t1;}
{int t1=X[atx(r0)],t2=X[aty(r0)];b=((i64)x0*y1<<9);fv=0;fz=fe=b;x1=t1;x0=t2;}
{int t1=X[0x2cac5];{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;y1=t1;}
{r1=(r1+n1)&0xffffff;}
{int t1=lim(a);{u64 q=((i64)x1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x1=t1;}
{int t1=sx(r0);a=((i64)y1*x1<<9);fv=0;fz=fe=a;r4=(t1)&0xffffff;}
{int t1=lim(b);x0=t1;}
{int t1=sx(r1);b=((i64)x0*y1<<9);fv=0;fz=fe=b;r5=(t1)&0xffffff;}
{int t1=lim(a);x0=t1;}
{int t1=lim(b);X[0xe]=t1;}
{int t1=X[0x2ccc8];b=(i64)(t1)<<32;}
{fz=fe=b;fv=0;}
if(fz==0)goto L3b87d;
{int t1=sx(r5);r0=(t1)&0xffffff;}
{int t1=Y[0xd];b=(i64)(t1)<<32;}
{int t1=sx(r5);r1=(t1)&0xffffff;}
{int t1=lim(b);u32 t2=r6;int t3=X[aty(t2)];r6=agu(r6,sx(1),m6);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x1=t1;y0=t3;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;a=(i64)(t2)<<32;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;y1=t2;}
{int t1=X[0x2cac3];y0=t1;}
lc3b865=y0&0xffffff;if(!lc3b865)goto L3b86a;
L3b867:;{int t1=lim(b);u32 t2=r6;int t3=X[aty(t2)];r6=agu(r6,sx(1),m6);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x1=t1;y0=t3;}
{int t1=lim(a);u32 t2=r1;r1=(r1+1)&0xffffff;a=((i64)y1<<32);X[tox(t2)]=t1;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;y1=t2;} E3b865:if(--lc3b865>0)goto L3b867;
L3b86a:;{int t1=lim(b);X[tox(r2)]=t1;}
{int t1=lim(a);u32 t2=r1;r1=(r1+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=sx(r5);r1=(t1)&0xffffff;}
{int t1=sx(r5);r0=(t1)&0xffffff;}
{int t1=X[0xd];b=(i64)(t1)<<32;}
{int t1=X[0xe];x0=t1;}
{int t1=lim(b);u32 t2=r6;int t3=X[aty(t2)];r6=agu(r6,sx(1),m6);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x1=t1;y0=t3;}
{u32 t1=r0;int t2=X[aty(t1)];r0=(r0+1)&0xffffff;a=(i64)(t2)<<32;}
{u32 t1=r0;int t2=X[aty(t1)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;y1=t2;}
{int t1=X[0x2cac3];y0=t1;}
lc3b875=y0&0xffffff;if(!lc3b875)goto L3b87a;
L3b877:;{int t1=lim(b);u32 t2=r6;int t3=X[aty(t2)];r6=agu(r6,sx(1),m6);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x1=t1;y0=t3;}
{int t1=lim(a);u32 t2=r1;r1=(r1+1)&0xffffff;a=((i64)y1<<32);X[toy(t2)]=t1;}
{u32 t1=r0;int t2=X[aty(t1)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;y1=t2;} E3b875:if(--lc3b875>0)goto L3b877;
L3b87a:;{int t1=lim(b);u32 t2=r2;{u32&r=t2;r=(r-0x1)&0xffffff;}X[tox(t2)]=t1;}
{int t1=lim(a);u32 t2=r1;r1=(r1+1)&0xffffff;X[toy(t2)]=t1;}
SPILL;return;
L3b87d:;{int t1=Y[0xd];b=(i64)(t1)<<32;}
{int t1=sx(r5);r1=(t1)&0xffffff;}
{int t1=lim(b);u32 t2=r6;int t3=X[aty(t2)];r6=agu(r6,sx(1),m6);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x1=t1;y0=t3;}
{a=((i64)x1*y0<<9);fv=0;fz=fe=a;}
{int t1=X[0x2cac3];y0=t1;}
lc3b883=y0&0xffffff;if(!lc3b883)goto L3b887;
L3b885:;{int t1=lim(b);u32 t2=r6;int t3=X[aty(t2)];r6=agu(r6,sx(1),m6);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x1=t1;y0=t3;}
{int t1=lim(a);u32 t2=r1;r1=(r1+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;} E3b883:if(--lc3b883>0)goto L3b885;
L3b887:;{int t1=lim(b);X[tox(r2)]=t1;}
{int t1=lim(a);u32 t2=r1;r1=(r1+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=X[0xd];b=(i64)(t1)<<32;}
{int t1=X[0xe];x0=t1;}
{int t1=sx(r5);r1=(t1)&0xffffff;}
{int t1=lim(b);u32 t2=r6;int t3=X[aty(t2)];r6=agu(r6,sx(1),m6);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x1=t1;y0=t3;}
{a=((i64)x1*y0<<9);fv=0;fz=fe=a;}
{int t1=X[0x2cac3];y0=t1;}
lc3b890=y0&0xffffff;if(!lc3b890)goto L3b894;
L3b892:;{int t1=lim(b);u32 t2=r6;int t3=X[aty(t2)];r6=agu(r6,sx(1),m6);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x1=t1;y0=t3;}
{int t1=lim(a);u32 t2=r1;r1=(r1+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[toy(t2)]=t1;} E3b890:if(--lc3b890>0)goto L3b892;
L3b894:;{int t1=lim(b);u32 t2=r2;{u32&r=t2;r=(r-0x1)&0xffffff;}X[tox(t2)]=t1;}
{int t1=lim(a);u32 t2=r1;r1=(r1+1)&0xffffff;X[toy(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.r6=r6;S.n1=n1;S.n2=n2;S.n6=n6;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;r6=S.r6;n1=S.n1;n2=S.n2;n6=S.n6;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_3b807_7(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 r6=S.r6;u32 n1=S.n1;u32 n2=S.n2;u32 n6=S.n6;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc3b812=0;int lc3b865=0;int lc3b875=0;int lc3b883=0;int lc3b890=0;
{u32 t1=r2;{u32&r=t1;r=(r+0xa)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{fz=fe=a;fv=0;}
if(fz!=0){SPILL;f_2992a_7(S);FILL;}
{u32 t1=r1;{u32&r=t1;r=(r-0xe)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{x0=2097152;}
{int t1=lim(a);{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;y1=t1;}
{int t1=X[0x2cac4];x0=t1;}
{u32 t1=r6;int t2=X[aty(t1)];r6=modu(r6,sx(1),0x2);x1=t2;}
if((fz==0||(fz<0)!=fv))goto L3b81a;
lc3b812=x0&0xffffff;if(!lc3b812)goto L3b81a;
L3b814:;{u32 t1=r6;int t2=X[aty(t1)];r6=modu(r6,sx(1),0x2);a=((i64)y1*x1<<9);fv=0;fz=fe=a;x0=t2;}
{{i64 s=a;int n=2;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{u32 t1=r6;int t2=X[aty(t1)];r6=modu(r6,-sx(n6),0x2);b=((i64)x0*y1<<9);fv=0;fz=fe=b;x1=t2;}
{{i64 s=b;int n=2;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{int t1=lim(a);u32 t2=r6;r6=modu(r6,sx(1),0x2);X[toy(t2)]=t1;}
{int t1=lim(b);u32 t2=r6;r6=modu(r6,sx(n6),0x2);a=((i64)y1<<32);X[toy(t2)]=t1;} E3b812:if(--lc3b812>0)goto L3b814;
L3b81a:;{{i64 s=a;int n=2;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{r6=modu(r6,-sx(1),0x2);}
{int t1=lim(a);X[0xd]=t1;}
{u32 t1=r0;{u32&r=t1;r=(r+0x5)&0xffffff;}int t2=X[aty(t1)];x1=t2;}
{b=((i64)x1*2097152<<9);fv=0;fz=fe=b;}
{u32 t1=r2;{u32&r=t1;r=(r+0x5)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=Y[0x8];fv=b==INT64_MIN;b=mag(b);fz=fe=b;y0=t1;}
{u32 t1=r4;{u32&r=t1;r=(r-0x13)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{r2=(r2+n2)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;}
{int t1=X[0xd];x0=t1;}
{int t1=lim(a);x1=t1;}
{int t1=lim(b);a=((i64)x1*x0<<9);fv=0;fz=fe=a;y0=t1;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2+1)&0xffffff;x1=t2;}
{int t1=X[atx(r2)];int t2=lim(a);x0=t1;y1=t2;}
{int t1=x1,t2=x0;fv=__builtin_sub_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;X[0xd]=t1;Y[0xd]=t2;}

{int t1=lim(a);y1=t1;}
{u32 t1=r4;{u32&r=t1;r=(r-0xe)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{u32 t1=r1;{u32&r=t1;r=(r-0xc)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=Y[0xb];y0=t1;}
{fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;}
{fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;}
{u32 t1=r0;{u32&r=t1;r=(r+0x4)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{u32 t1=r4;{u32&r=t1;r=(r-0xd)&0xffffff;}int t2=X[aty(t1)];y0=t2;}
{fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;}
{fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;}
{u32 t1=r0;{u32&r=t1;r=(r+0x5)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{u32 t1=r4;{u32&r=t1;r=(r-0xc)&0xffffff;}int t2=X[aty(t1)];y0=t2;}
{b=((i64)y0*x0<<9);fv=0;fz=fe=b;}
{int t1=lim(a);fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x0=t1;}

{int t1=lim(b);b=(i64)(t1)<<32;}
{{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{fv=b==INT64_MIN;b=mag(b);fz=fe=b;}
{r5=(2296)&0xffffff;}
{int t1=lim(b);y0=t1;}
{fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;}

{int t1=lim(a);y0=t1;}
{u32 t1=r5;int t2=X[atx(t1)],t3=X[aty(t1)];r5=(r5+1)&0xffffff;a=(i64)(t2)<<32;b=(i64)(t3)<<32;}
{u32 t1=r5;int t2=X[atx(t1)],t3=X[aty(t1)];r5=(r5+1)&0xffffff;x1=t2;x0=t3;}
if((fz<0)!=fv)goto L3b847;
{int t1=X[atx(r5)],t2=X[aty(r5)];x1=t1;x0=t2;}
L3b847:;{fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;r0=(13)&0xffffff;}
{r1=(2944)&0xffffff;}
{int t1=lim(a);fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x1=t1;}
{int t1=X[0x2cac7];n1=(t1)&0xffffff;}
{int t1=lim(b);a=((i64)y1*x1<<9);fv=0;fz=fe=a;x0=t1;}
{int t1=X[atx(r0)],t2=X[aty(r0)];b=((i64)x0*y1<<9);fv=0;fz=fe=b;x1=t1;x0=t2;}
{int t1=X[0x2cac5];{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;y1=t1;}
{r1=(r1+n1)&0xffffff;}
{int t1=lim(a);{u64 q=((i64)x1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x1=t1;}
{int t1=sx(r0);a=((i64)y1*x1<<9);fv=0;fz=fe=a;r4=(t1)&0xffffff;}
{int t1=lim(b);x0=t1;}
{int t1=sx(r1);b=((i64)x0*y1<<9);fv=0;fz=fe=b;r5=(t1)&0xffffff;}
{int t1=lim(a);x0=t1;}
{int t1=lim(b);X[0xe]=t1;}
{int t1=X[0x2ccc8];b=(i64)(t1)<<32;}
{fz=fe=b;fv=0;}
if(fz==0)goto L3b87d;
{int t1=sx(r5);r0=(t1)&0xffffff;}
{int t1=Y[0xd];b=(i64)(t1)<<32;}
{int t1=sx(r5);r1=(t1)&0xffffff;}
{int t1=lim(b);u32 t2=r6;int t3=X[aty(t2)];r6=modu(r6,sx(1),0x2);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x1=t1;y0=t3;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;a=(i64)(t2)<<32;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;y1=t2;}
{int t1=X[0x2cac3];y0=t1;}
lc3b865=y0&0xffffff;if(!lc3b865)goto L3b86a;
L3b867:;{int t1=lim(b);u32 t2=r6;int t3=X[aty(t2)];r6=modu(r6,sx(1),0x2);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x1=t1;y0=t3;}
{int t1=lim(a);u32 t2=r1;r1=(r1+1)&0xffffff;a=((i64)y1<<32);X[tox(t2)]=t1;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;y1=t2;} E3b865:if(--lc3b865>0)goto L3b867;
L3b86a:;{int t1=lim(b);X[tox(r2)]=t1;}
{int t1=lim(a);u32 t2=r1;r1=(r1+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=sx(r5);r1=(t1)&0xffffff;}
{int t1=sx(r5);r0=(t1)&0xffffff;}
{int t1=X[0xd];b=(i64)(t1)<<32;}
{int t1=X[0xe];x0=t1;}
{int t1=lim(b);u32 t2=r6;int t3=X[aty(t2)];r6=modu(r6,sx(1),0x2);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x1=t1;y0=t3;}
{u32 t1=r0;int t2=X[aty(t1)];r0=(r0+1)&0xffffff;a=(i64)(t2)<<32;}
{u32 t1=r0;int t2=X[aty(t1)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;y1=t2;}
{int t1=X[0x2cac3];y0=t1;}
lc3b875=y0&0xffffff;if(!lc3b875)goto L3b87a;
L3b877:;{int t1=lim(b);u32 t2=r6;int t3=X[aty(t2)];r6=modu(r6,sx(1),0x2);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x1=t1;y0=t3;}
{int t1=lim(a);u32 t2=r1;r1=(r1+1)&0xffffff;a=((i64)y1<<32);X[toy(t2)]=t1;}
{u32 t1=r0;int t2=X[aty(t1)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;y1=t2;} E3b875:if(--lc3b875>0)goto L3b877;
L3b87a:;{int t1=lim(b);u32 t2=r2;{u32&r=t2;r=(r-0x1)&0xffffff;}X[tox(t2)]=t1;}
{int t1=lim(a);u32 t2=r1;r1=(r1+1)&0xffffff;X[toy(t2)]=t1;}
SPILL;return;
L3b87d:;{int t1=Y[0xd];b=(i64)(t1)<<32;}
{int t1=sx(r5);r1=(t1)&0xffffff;}
{int t1=lim(b);u32 t2=r6;int t3=X[aty(t2)];r6=modu(r6,sx(1),0x2);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x1=t1;y0=t3;}
{a=((i64)x1*y0<<9);fv=0;fz=fe=a;}
{int t1=X[0x2cac3];y0=t1;}
lc3b883=y0&0xffffff;if(!lc3b883)goto L3b887;
L3b885:;{int t1=lim(b);u32 t2=r6;int t3=X[aty(t2)];r6=modu(r6,sx(1),0x2);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x1=t1;y0=t3;}
{int t1=lim(a);u32 t2=r1;r1=(r1+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;} E3b883:if(--lc3b883>0)goto L3b885;
L3b887:;{int t1=lim(b);X[tox(r2)]=t1;}
{int t1=lim(a);u32 t2=r1;r1=(r1+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=X[0xd];b=(i64)(t1)<<32;}
{int t1=X[0xe];x0=t1;}
{int t1=sx(r5);r1=(t1)&0xffffff;}
{int t1=lim(b);u32 t2=r6;int t3=X[aty(t2)];r6=modu(r6,sx(1),0x2);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x1=t1;y0=t3;}
{a=((i64)x1*y0<<9);fv=0;fz=fe=a;}
{int t1=X[0x2cac3];y0=t1;}
lc3b890=y0&0xffffff;if(!lc3b890)goto L3b894;
L3b892:;{int t1=lim(b);u32 t2=r6;int t3=X[aty(t2)];r6=modu(r6,sx(1),0x2);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x1=t1;y0=t3;}
{int t1=lim(a);u32 t2=r1;r1=(r1+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[toy(t2)]=t1;} E3b890:if(--lc3b890>0)goto L3b892;
L3b894:;{int t1=lim(b);u32 t2=r2;{u32&r=t2;r=(r-0x1)&0xffffff;}X[tox(t2)]=t1;}
{int t1=lim(a);u32 t2=r1;r1=(r1+1)&0xffffff;X[toy(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.r6=r6;S.n1=n1;S.n2=n2;S.n6=n6;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;r6=S.r6;n1=S.n1;n2=S.n2;n6=S.n6;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_3b80b_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 r6=S.r6;u32 n1=S.n1;u32 n2=S.n2;u32 n6=S.n6;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc3b812=0;int lc3b865=0;int lc3b875=0;int lc3b883=0;int lc3b890=0;
{u32 t1=r1;{u32&r=t1;r=(r-0xe)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{x0=2097152;}
{int t1=lim(a);{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;y1=t1;}
{int t1=X[0x2cac4];x0=t1;}
{u32 t1=r6;int t2=X[aty(t1)];r6=agu(r6,sx(1),m6);x1=t2;}
if((fz==0||(fz<0)!=fv))goto L3b81a;
lc3b812=x0&0xffffff;if(!lc3b812)goto L3b81a;
L3b814:;{u32 t1=r6;int t2=X[aty(t1)];r6=agu(r6,sx(1),m6);a=((i64)y1*x1<<9);fv=0;fz=fe=a;x0=t2;}
{{i64 s=a;int n=2;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{u32 t1=r6;int t2=X[aty(t1)];r6=agu(r6,-sx(n6),m6);b=((i64)x0*y1<<9);fv=0;fz=fe=b;x1=t2;}
{{i64 s=b;int n=2;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{int t1=lim(a);u32 t2=r6;r6=agu(r6,sx(1),m6);X[toy(t2)]=t1;}
{int t1=lim(b);u32 t2=r6;r6=agu(r6,sx(n6),m6);a=((i64)y1<<32);X[toy(t2)]=t1;} E3b812:if(--lc3b812>0)goto L3b814;
L3b81a:;{{i64 s=a;int n=2;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{r6=agu(r6,-sx(1),m6);}
{int t1=lim(a);X[0xd]=t1;}
{u32 t1=r0;{u32&r=t1;r=(r+0x5)&0xffffff;}int t2=X[aty(t1)];x1=t2;}
{b=((i64)x1*2097152<<9);fv=0;fz=fe=b;}
{u32 t1=r2;{u32&r=t1;r=(r+0x5)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=Y[0x8];fv=b==INT64_MIN;b=mag(b);fz=fe=b;y0=t1;}
{u32 t1=r4;{u32&r=t1;r=(r-0x13)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{r2=(r2+n2)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;}
{int t1=X[0xd];x0=t1;}
{int t1=lim(a);x1=t1;}
{int t1=lim(b);a=((i64)x1*x0<<9);fv=0;fz=fe=a;y0=t1;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2+1)&0xffffff;x1=t2;}
{int t1=X[atx(r2)];int t2=lim(a);x0=t1;y1=t2;}
{int t1=x1,t2=x0;fv=__builtin_sub_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;X[0xd]=t1;Y[0xd]=t2;}

{int t1=lim(a);y1=t1;}
{u32 t1=r4;{u32&r=t1;r=(r-0xe)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{u32 t1=r1;{u32&r=t1;r=(r-0xc)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=Y[0xb];y0=t1;}
{fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;}
{fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;}
{u32 t1=r0;{u32&r=t1;r=(r+0x4)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{u32 t1=r4;{u32&r=t1;r=(r-0xd)&0xffffff;}int t2=X[aty(t1)];y0=t2;}
{fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;}
{fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;}
{u32 t1=r0;{u32&r=t1;r=(r+0x5)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{u32 t1=r4;{u32&r=t1;r=(r-0xc)&0xffffff;}int t2=X[aty(t1)];y0=t2;}
{b=((i64)y0*x0<<9);fv=0;fz=fe=b;}
{int t1=lim(a);fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x0=t1;}

{int t1=lim(b);b=(i64)(t1)<<32;}
{{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{fv=b==INT64_MIN;b=mag(b);fz=fe=b;}
{r5=(2296)&0xffffff;}
{int t1=lim(b);y0=t1;}
{fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;}

{int t1=lim(a);y0=t1;}
{u32 t1=r5;int t2=X[atx(t1)],t3=X[aty(t1)];r5=(r5+1)&0xffffff;a=(i64)(t2)<<32;b=(i64)(t3)<<32;}
{u32 t1=r5;int t2=X[atx(t1)],t3=X[aty(t1)];r5=(r5+1)&0xffffff;x1=t2;x0=t3;}
if((fz<0)!=fv)goto L3b847;
{int t1=X[atx(r5)],t2=X[aty(r5)];x1=t1;x0=t2;}
L3b847:;{fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;r0=(13)&0xffffff;}
{r1=(2944)&0xffffff;}
{int t1=lim(a);fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x1=t1;}
{int t1=X[0x2cac7];n1=(t1)&0xffffff;}
{int t1=lim(b);a=((i64)y1*x1<<9);fv=0;fz=fe=a;x0=t1;}
{int t1=X[atx(r0)],t2=X[aty(r0)];b=((i64)x0*y1<<9);fv=0;fz=fe=b;x1=t1;x0=t2;}
{int t1=X[0x2cac5];{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;y1=t1;}
{r1=(r1+n1)&0xffffff;}
{int t1=lim(a);{u64 q=((i64)x1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x1=t1;}
{int t1=sx(r0);a=((i64)y1*x1<<9);fv=0;fz=fe=a;r4=(t1)&0xffffff;}
{int t1=lim(b);x0=t1;}
{int t1=sx(r1);b=((i64)x0*y1<<9);fv=0;fz=fe=b;r5=(t1)&0xffffff;}
{int t1=lim(a);x0=t1;}
{int t1=lim(b);X[0xe]=t1;}
{int t1=X[0x2ccc8];b=(i64)(t1)<<32;}
{fz=fe=b;fv=0;}
if(fz==0)goto L3b87d;
{int t1=sx(r5);r0=(t1)&0xffffff;}
{int t1=Y[0xd];b=(i64)(t1)<<32;}
{int t1=sx(r5);r1=(t1)&0xffffff;}
{int t1=lim(b);u32 t2=r6;int t3=X[aty(t2)];r6=agu(r6,sx(1),m6);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x1=t1;y0=t3;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;a=(i64)(t2)<<32;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;y1=t2;}
{int t1=X[0x2cac3];y0=t1;}
lc3b865=y0&0xffffff;if(!lc3b865)goto L3b86a;
L3b867:;{int t1=lim(b);u32 t2=r6;int t3=X[aty(t2)];r6=agu(r6,sx(1),m6);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x1=t1;y0=t3;}
{int t1=lim(a);u32 t2=r1;r1=(r1+1)&0xffffff;a=((i64)y1<<32);X[tox(t2)]=t1;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;y1=t2;} E3b865:if(--lc3b865>0)goto L3b867;
L3b86a:;{int t1=lim(b);X[tox(r2)]=t1;}
{int t1=lim(a);u32 t2=r1;r1=(r1+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=sx(r5);r1=(t1)&0xffffff;}
{int t1=sx(r5);r0=(t1)&0xffffff;}
{int t1=X[0xd];b=(i64)(t1)<<32;}
{int t1=X[0xe];x0=t1;}
{int t1=lim(b);u32 t2=r6;int t3=X[aty(t2)];r6=agu(r6,sx(1),m6);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x1=t1;y0=t3;}
{u32 t1=r0;int t2=X[aty(t1)];r0=(r0+1)&0xffffff;a=(i64)(t2)<<32;}
{u32 t1=r0;int t2=X[aty(t1)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;y1=t2;}
{int t1=X[0x2cac3];y0=t1;}
lc3b875=y0&0xffffff;if(!lc3b875)goto L3b87a;
L3b877:;{int t1=lim(b);u32 t2=r6;int t3=X[aty(t2)];r6=agu(r6,sx(1),m6);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x1=t1;y0=t3;}
{int t1=lim(a);u32 t2=r1;r1=(r1+1)&0xffffff;a=((i64)y1<<32);X[toy(t2)]=t1;}
{u32 t1=r0;int t2=X[aty(t1)];r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;y1=t2;} E3b875:if(--lc3b875>0)goto L3b877;
L3b87a:;{int t1=lim(b);u32 t2=r2;{u32&r=t2;r=(r-0x1)&0xffffff;}X[tox(t2)]=t1;}
{int t1=lim(a);u32 t2=r1;r1=(r1+1)&0xffffff;X[toy(t2)]=t1;}
SPILL;return;
L3b87d:;{int t1=Y[0xd];b=(i64)(t1)<<32;}
{int t1=sx(r5);r1=(t1)&0xffffff;}
{int t1=lim(b);u32 t2=r6;int t3=X[aty(t2)];r6=agu(r6,sx(1),m6);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x1=t1;y0=t3;}
{a=((i64)x1*y0<<9);fv=0;fz=fe=a;}
{int t1=X[0x2cac3];y0=t1;}
lc3b883=y0&0xffffff;if(!lc3b883)goto L3b887;
L3b885:;{int t1=lim(b);u32 t2=r6;int t3=X[aty(t2)];r6=agu(r6,sx(1),m6);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x1=t1;y0=t3;}
{int t1=lim(a);u32 t2=r1;r1=(r1+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;} E3b883:if(--lc3b883>0)goto L3b885;
L3b887:;{int t1=lim(b);X[tox(r2)]=t1;}
{int t1=lim(a);u32 t2=r1;r1=(r1+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=X[0xd];b=(i64)(t1)<<32;}
{int t1=X[0xe];x0=t1;}
{int t1=sx(r5);r1=(t1)&0xffffff;}
{int t1=lim(b);u32 t2=r6;int t3=X[aty(t2)];r6=agu(r6,sx(1),m6);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x1=t1;y0=t3;}
{a=((i64)x1*y0<<9);fv=0;fz=fe=a;}
{int t1=X[0x2cac3];y0=t1;}
lc3b890=y0&0xffffff;if(!lc3b890)goto L3b894;
L3b892:;{int t1=lim(b);u32 t2=r6;int t3=X[aty(t2)];r6=agu(r6,sx(1),m6);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x1=t1;y0=t3;}
{int t1=lim(a);u32 t2=r1;r1=(r1+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[toy(t2)]=t1;} E3b890:if(--lc3b890>0)goto L3b892;
L3b894:;{int t1=lim(b);u32 t2=r2;{u32&r=t2;r=(r-0x1)&0xffffff;}X[tox(t2)]=t1;}
{int t1=lim(a);u32 t2=r1;r1=(r1+1)&0xffffff;X[toy(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.r1=r1;S.r2=r2;S.m1=m1;S.m2=m2;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;r1=S.r1;r2=S.r2;m1=S.m1;m2=S.m2;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_3b8b2_2(State& S){
i64 a=S.a;i64 b=S.b;u32 r1=S.r1;u32 r2=S.r2;u32 m1=S.m1;u32 m2=S.m2;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L3b8b2;
L128:;SPILL;return;
L3b8b2:;{u32 t1=r1;{u32&r=t1;r=(r-0xb)&0xffffff;}int t2=X[atx(t1)];r2=(t2)&0xffffff;}
{u32 t1=r1;{u32&r=t1;r=(r+0x25)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)173111<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0)goto L128;
SPILL;S.call(r2,2);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.r6=r6;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;r6=S.r6;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_3b8ba_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 r6=S.r6;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc3b8cf=0;
{u32 t1=r4;{u32&r=t1;r=(r-0xa)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{r4=(13)&0xffffff;}
{int t1=sx(r6);r5=(t1)&0xffffff;}
{int t1=sx(r6);r0=(t1)&0xffffff;}
{u32 t1=r1;{u32&r=t1;r=(r-0x8)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=lim(a);X[toy(r4)]=t1;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r+0x1)&0xffffff;}X[toy(t2)]=t1;}
{u32 t1=r1;{u32&r=t1;r=(r-0xa)&0xffffff;}int t2=X[atx(t1)];x1=t2;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;x0=t2;}
{fv=__builtin_add_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;}
{u32 t1=r5;{u32&r=t1;r=(r-1)&0xffffff;}int t2=X[atx(t1)];r5=t1;b=(i64)(t2)<<32;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r1=(t1)&0xffffff;}
{{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;x0=t2;}
{int t1=sx(a>>8);y0=t1;}
{int t1=X[aty(r4)];a=(i64)(t1)<<32;}
{fv=__builtin_add_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;x0=t2;}
{int t1=X[0x2cac4];y1=t1;}
lc3b8cf=y1&0xffffff;if(!lc3b8cf)goto L3b8df;
L3b8d1:;{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r2=(t1)&0xffffff;}
{int t1=lim(b);u32 t2=r5;int t3=x0;r5=(r5+1)&0xffffff;{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;X[tox(t2)]=t1;b=(i64)(t3)<<32;}
{int t1=X[atx(r1)];u32 t2=r4;int t3=X[aty(t2)];r4=(r4+1)&0xffffff;fv=__builtin_sub_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x0=t1;y1=t3;}
{int t1=sx(a>>8);fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;y0=t1;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r4=(r4-1)&0xffffff;a=((i64)y1<<32);x0=t2;y1=t4;}
{int t1=lim(b);fv=__builtin_add_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;x0=t1;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2+1)&0xffffff;b=((i64)x0*y1<<9);fv=0;fz=fe=b;x0=t2;}
{int t1=sx(a>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r1=(t1)&0xffffff;}
{int t1=lim(b);u32 t2=r5;int t3=x0;r5=(r5+1)&0xffffff;{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;X[tox(t2)]=t1;b=(i64)(t3)<<32;}
{int t1=X[atx(r2)];u32 t2=r4;int t3=X[aty(t2)];r4=(r4+1)&0xffffff;fv=__builtin_sub_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x0=t1;y1=t3;}
{int t1=sx(a>>8);fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;y0=t1;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r4=(r4-1)&0xffffff;a=((i64)y1<<32);x0=t2;y1=t4;}
{int t1=lim(b);fv=__builtin_add_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;x0=t1;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;b=((i64)x0*y1<<9);fv=0;fz=fe=b;x0=t2;} E3b8cf:if(--lc3b8cf>0)goto L3b8d1;
L3b8df:;
{int t1=lim(b);X[tox(r5)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r6=r6;S.n0=n0;S.n2=n2;S.n5=n5;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r6=S.r6;n0=S.n0;n2=S.n2;n5=S.n5;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_3b8e2_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r6=S.r6;u32 n0=S.n0;u32 n2=S.n2;u32 n5=S.n5;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc2a4fa=0;
goto L3b8e2;
L2a437:;{u32 t1=r0;{u32&r=t1;r=(r+0x4)&0xffffff;}int t2=X[atx(t1)];y0=t2;}
{int t1=Y[0x3];r2=(t1)&0xffffff;}
{n2=(29)&0xffffff;}
{int t1=Y[0x9];x0=t1;}
{u32 t1=r1;{u32&r=t1;r=(r+0x1e)&0xffffff;}int t2=X[atx(t1)];y1=t2;}
{r2=(r2+n2)&0xffffff;b=((i64)x0*y1<<9);fv=0;fz=fe=b;}
{u32 t1=r1;{u32&r=t1;r=(r+0x1a)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{u32 t1=r2;int t2=X[atx(t1)];int t3=lim(b);r2=(r2+1)&0xffffff;x0=t2;y1=t3;}
{u32 t1=r2;int t2=X[aty(t1)];r2=(r2+1)&0xffffff;b=((i64)x0*y1<<9);fv=0;fz=fe=b;x0=t2;}
{{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{u32 t1=r1;{u32&r=t1;r=(r-0x5)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{u32 t1=r4;{u32&r=t1;r=(r+0x1a)&0xffffff;}int t2=X[aty(t1)];x1=t2;}
{fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;}
{fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;}
{int t1=Y[0xb];{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t1;}
{u32 t1=r1;{u32&r=t1;r=(r+0x20)&0xffffff;}int t2=X[atx(t1)];y1=t2;}
{fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;y1=4497408;}
{int t1=X[0x2ca0c];x0=t1;}
{b=((i64)x0*y1<<9);fv=0;fz=fe=b;}
{{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;y1=7680;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}

{int t1=lim(a);x0=t1;a=(i64)(256)<<32;}
{int t1=Y[0xa];fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;x1=t1;}
{u32 t1=r1;{u32&r=t1;r=(r+0x21)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{u32 t1=r1;{u32&r=t1;r=(r+0x22)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=lim(a);fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;X[0x2daf2]=t1;}
{u32 t1=r1;{u32&r=t1;r=(r+0x23)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;x0=244332;}
{fz=fe=b;fv=0;y1=5242880;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r1;{u32&r=t1;r=(r+0x26)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{int t1=lim(b);{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x0=t1;}
{int t1=lim(b);X[0x2daf4]=t1;}
{SPILL;f_3b9e5_2(S);FILL;}
{SPILL;f_2a5c1_2(S);FILL;}
{u32 t1=r4;{u32&r=t1;r=(r-0x9)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;x0=-8388608;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}

{int t1=lim(a);y0=t1;}
{int t1=sx(r6);r5=(t1)&0xffffff;}
{int t1=sx(m6);m5=(t1)&0xffffff;}
{int t1=sx(m0);m6=(t1)&0xffffff;}
{r2=(173036)&0xffffff;}
{a=(i64)(1179648)<<32;}
{x0=393216;}
{fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;}
{u32 t1=r2;{u32&r=t1;r=(r+0x2)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=lim(a);y1=t1;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=3932160;}
{int t1=X[0x28adb];{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t1;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{SPILL;f_2a3aa_4(S);FILL;}
{int t1=lim(a);X[0x2a433]=t1;}
{int t1=X[0x28adb];a=(i64)(t1)<<32;}
{{u64 q=((i64)y1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{SPILL;f_2a3aa_4(S);FILL;}
{int t1=lim(a);X[0x2a434]=t1;}
{int t1=X[0x28adb];a=(i64)(t1)<<32;}
{{u64 q=((i64)1572864<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{{u64 q=((i64)y1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{{u64 q=((i64)y1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{{u64 q=((i64)1179648<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{{u64 q=((i64)1179648<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{SPILL;f_2a3aa_4(S);FILL;}
{int t1=lim(a);X[0x2a432]=t1;}
{int t1=sx(r5);r6=(t1)&0xffffff;}
{int t1=sx(m5);m6=(t1)&0xffffff;}
{int t1=sx(m0);m5=(t1)&0xffffff;}
{int t1=X[0x2daf2];b=(i64)(t1)<<32;}
{{u64 q=((i64)256<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{{i64 s=b;int n=10;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{{u64 q=((i64)-163840<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{int t1=X[0x28adb];a=(i64)(t1)<<32;}
{y0=3454133;}
{int t1=lim(b);x0=t1;}
{fv=__builtin_sub_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=3932160;}
{int t1=X[0x2daf4];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t1;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz!=0&&(fz<0)==fv)){a=((i64)x0<<32);}
{y0=16;}
{int t1=lim(a);x0=t1;a=(i64)(172994)<<32;}
{fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;}
{SPILL;f_12f_1(S);FILL;}

{int t1=lim(a);X[0x2a431]=t1;}
{a=(i64)(173019)<<32;}
{y1=16;}
{int t1=lim(b);x0=t1;}
{fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;}

{int t1=lim(a);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r5=(t1)&0xffffff;}
{{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}

{int t1=sx(a>>8);x1=t1;}
{u32 t1=r5;int t2=X[aty(t1)];r5=(r5+1)&0xffffff;a=((i64)x0<<32);x0=t2;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{int t1=X[aty(r5)];fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;x0=t1;}
{fv=__builtin_add_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;y1=5592405;}
{b=(i64)(2796203)<<32;}
{int t1=lim(a);x0=t1;}
{fv=__builtin_add_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;x1=32;}
{int t1=X[0x28adb];x0=t1;}
if((fe>>55)!=(fe>>63)){b=((i64)x0<<32);}
{{i64 s=b;int n=19;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{a=(i64)(172905)<<32;}
{int t1=sx(b>>8);x0=t1;}
{fv=__builtin_add_overflow(a,((i64)x1*(i64)(x0&0xffffff)<<9),&a);fz=fe=a;}
{y0=15;}
{int t1=lim(a);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r5=(t1)&0xffffff;}
{int t1=sx(b>>32);{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;b=(i64)(t1)<<32;}
{fv=b==INT64_MIN;b=(i64)(0-(u64)b);fz=fe=b;}
{{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{u32 t1=r5;int t2=X[aty(t1)];r5=(r5+1)&0xffffff;x0=t2;}
{int t1=sx(a>>8);a=((i64)x0<<32);x1=t1;}
{int t1=X[aty(r5)];fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;x0=t1;}
{int t1=lim(b);fv=__builtin_add_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;y0=t1;}
{{i64 s=a;int n=(y0&63);fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}

{int t1=lim(a);y0=t1;}
{int t1=X[0x28adb];a=(i64)(t1)<<32;}
{{u64 q=((i64)y0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}

{int t1=lim(a);y1=t1;}
{int t1=X[0x2a432];x0=t1;}
{int t1=X[0x2a431];b=((i64)y0*x0<<9);fv=0;fz=fe=b;x0=t1;}
{int t1=X[0x2a434];a=((i64)y0*x0<<9);fv=0;fz=fe=a;x1=t1;}
{int t1=lim(b);b=((i64)x1*y0<<9);fv=0;fz=fe=b;Y[0xd]=t1;}
{int t1=lim(a);Y[0xe]=t1;}
{int t1=lim(b);Y[0xf]=t1;}
{int t1=X[0x28adc];a=(i64)(t1)<<32;}
{int t1=X[0x28add];b=(i64)(t1)<<32;}
{u32 t1=r3;int t2=X[atx(t1)];r3=(r3+1)&0xffffff;{const i64 h=a>>1&~255ll;fv=__builtin_add_overflow(h,b,&a);fc=(u64)a<(u64)h;}fz=fe=a;r5=(t2)&0xffffff;}
{int t1=Y[0x14];{const i64 h=b>>1&~255ll;fv=__builtin_add_overflow(h,a,&b);fc=(u64)b<(u64)h;}fz=fe=b;x0=t1;}
{int t1=sx(a>>32);X[0x28adc]=t1;}
{int t1=sx(b>>32);X[0x28add]=t1;}
{{i64 s=a;int n=14;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{int t1=X[aty(r6)];{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t1)<<32;}
{int t1=Y[0x10];x1=t1;}
{{u64 q=((i64)x1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{int t1=X[0x2cac2];{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;n0=(t1)&0xffffff;}
{int t1=sx(r6);r2=(t1)&0xffffff;}
{int t1=lim(b);x0=t1;}
{int t1=Y[0xd];x1=t1;}
lc2a4fa=sx(n0)&0xffffff;if(!lc2a4fa)goto L2a548;
L2a4fc:;{int t1=lim(a);a=((i64)x1*x0<<9);fv=0;fz=fe=a;x0=t1;}
{int t1=Y[0xe];x1=t1;}
{int t1=Y[0x11];fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;x1=t1;}
{int t1=x0;fv=__builtin_add_overflow(a,((i64)y1*x1<<9),&a);fz=fe=a;Y[0x14]=t1;}
{int t1=X[0x2a433];x1=t1;}
{int t1=lim(a);int t2=lim(a);x0=t1;Y[0x11]=t2;}
{int t1=X[0x2a436];a=((i64)x1*x0<<9);fv=0;fz=fe=a;b=(i64)(t1)<<32;}
{{i64 s=a;int n=15;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{int t1=X[0x2a435];x1=t1;}
{int t1=lim(a);x0=t1;}
{fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;}

{int t1=lim(b);{u32 s=(b>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;r5=(t1)&0xffffff;}
{{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}


{u32 t1=r5;int t2=X[atx(t1)];r5=(r5+1)&0xffffff;x0=t2;}
{int t1=sx(b>>8);a=((i64)x0<<32);x1=t1;}
{int t1=X[atx(r5)];fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;x0=t1;}
{int t1=Y[0xf];fv=__builtin_add_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;x1=t1;}
{int t1=Y[0x12];x0=t1;}
{int t1=lim(a);a=((i64)x0*y1<<9);fv=0;fz=fe=a;x0=t1;}
{fv=__builtin_add_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;}
{int t1=Y[0x13];x1=t1;}
{int t1=lim(a);a=((i64)y1*x1<<9);fv=0;fz=fe=a;x0=t1;}
{int t1=x0;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;Y[0x12]=t1;}
{int t1=Y[0x14];x1=t1;}
{int t1=lim(a);a=((i64)y1*x1<<9);fv=0;fz=fe=a;x0=t1;}
{int t1=x0;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;Y[0x13]=t1;}
{int t1=X[aty(r6)];x0=t1;}
{int t1=Y[0xd];x1=t1;}
{int t1=lim(a);a=((i64)x1*x0<<9);fv=0;fz=fe=a;x0=t1;}
{int t1=Y[0xe];x1=t1;}
{int t1=Y[0x11];fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;x1=t1;}
{int t1=x0;fv=__builtin_add_overflow(a,((i64)y1*x1<<9),&a);fz=fe=a;Y[0x14]=t1;}
{int t1=X[0x2a433];x1=t1;}
{int t1=lim(a);int t2=lim(a);x0=t1;Y[0x11]=t2;}
{int t1=X[0x2a436];a=((i64)x1*x0<<9);fv=0;fz=fe=a;b=(i64)(t1)<<32;}
{{i64 s=a;int n=15;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{int t1=X[0x2a435];x1=t1;}
{int t1=lim(a);x0=t1;}
{fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;}

{int t1=lim(b);{u32 s=(b>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(b,(int)((u64)s<<n));}fz=sx(b>>32);fv=0;r5=(t1)&0xffffff;}
{{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}

{int t1=sx(b>>8);x1=t1;}
{u32 t1=r5;int t2=X[atx(t1)];r5=(r5+1)&0xffffff;x0=t2;}
{u32 t1=r6;int t2=X[aty(t1)];r6=agu(r6,sx(1),m6);a=((i64)x0<<32);b=(i64)(t2)<<32;}
{int t1=X[atx(r5)];fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;x0=t1;}
{int t1=Y[0xf];fv=__builtin_add_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;x1=t1;}
{int t1=Y[0x12];x0=t1;}
switch(S.over[30]){case 0x0:goto L102a538;case 0x565a00:goto L202a538;case 0x5e5a00:goto L302a538;default:SPILL;S.trap(0x2a538,S.over[30]);return;}
L2a539:;{int t1=lim(a);a=((i64)x0*y1<<9);fv=0;fz=fe=a;x0=t1;}
{fv=__builtin_add_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;}
{int t1=Y[0x13];x1=t1;}
switch(S.over[31]){case 0x0:goto L102a53c;case 0x565a00:goto L202a53c;case 0x5e5a00:goto L302a53c;default:SPILL;S.trap(0x2a53c,S.over[31]);return;}
L2a53d:;{int t1=lim(a);a=((i64)y1*x1<<9);fv=0;fz=fe=a;x0=t1;}
{int t1=x0;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;Y[0x12]=t1;}
{int t1=Y[0x14];x1=t1;}
switch(S.over[32]){case 0x0:goto L102a540;case 0x565a00:goto L202a540;case 0x5e5a00:goto L302a540;default:SPILL;S.trap(0x2a540,S.over[32]);return;}
L2a541:;{int t1=lim(a);a=((i64)y1*x1<<9);fv=0;fz=fe=a;x0=t1;}
{int t1=X[aty(r6)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t1;}
{int t1=lim(b);{u64 q=((i64)x1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;Y[0x10]=t1;}
{int t1=x0;{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;Y[0x13]=t1;}
switch(S.over[33]){case 0x0:goto L102a545;case 0x565a00:goto L202a545;case 0x5e5a00:goto L302a545;default:SPILL;S.trap(0x2a545,S.over[33]);return;}
L2a546:;{int t1=Y[0xd];x1=t1;}
{int t1=lim(b);x0=t1;} E2a4fa:if(--lc2a4fa>0)goto L2a4fc;
L2a548:;{int t1=lim(a);Y[0x14]=t1;}
{u32 t1=r1;{u32&r=t1;r=(r+0x26)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)173706<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0){SPILL;f_2a60b_2(S);FILL;}
{u32 t1=r4;{u32&r=t1;r=(r+0x23)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)262144<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
if(fz==0){SPILL;f_2a613_2(S);FILL;}
SPILL;return;
L3b8e2:;{u32 t1=r1;{u32&r=t1;r=(r+0x25)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)173111<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0)goto L2a437;
{u32 t1=r0;{u32&r=t1;r=(r+0x4)&0xffffff;}int t2=X[atx(t1)];y0=t2;}
{int t1=Y[0x3];r2=(t1)&0xffffff;}
{n2=(29)&0xffffff;}
{int t1=Y[0x9];x0=t1;}
{u32 t1=r1;{u32&r=t1;r=(r+0x1e)&0xffffff;}int t2=X[atx(t1)];y1=t2;}
{r2=(r2+n2)&0xffffff;b=((i64)x0*y1<<9);fv=0;fz=fe=b;}
{u32 t1=r1;{u32&r=t1;r=(r+0x1a)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{u32 t1=r2;int t2=X[atx(t1)];int t3=lim(b);r2=(r2+1)&0xffffff;x0=t2;y1=t3;}
{u32 t1=r2;int t2=X[aty(t1)];r2=(r2+1)&0xffffff;b=((i64)x0*y1<<9);fv=0;fz=fe=b;x0=t2;}
{{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{u32 t1=r1;{u32&r=t1;r=(r-0x5)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{u32 t1=r4;{u32&r=t1;r=(r+0x1a)&0xffffff;}int t2=X[aty(t1)];x1=t2;}
{fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;}
{fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;}
{int t1=Y[0xb];{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t1;}
{u32 t1=r1;{u32&r=t1;r=(r+0x20)&0xffffff;}int t2=X[atx(t1)];y1=t2;}
{fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;y1=4497408;}
{int t1=X[0x2ca0c];x0=t1;}
{b=((i64)x0*y1<<9);fv=0;fz=fe=b;}
{{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;y1=7680;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}

{int t1=lim(a);x0=t1;a=(i64)(256)<<32;}
{int t1=Y[0xa];fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;x1=t1;}
{u32 t1=r1;{u32&r=t1;r=(r+0x21)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{u32 t1=r1;{u32&r=t1;r=(r+0x22)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=lim(a);fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;X[0x2daf2]=t1;}
{u32 t1=r1;{u32&r=t1;r=(r+0x23)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;x0=244332;}
{fz=fe=b;fv=0;y1=5242880;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r1;{u32&r=t1;r=(r+0x26)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{int t1=lim(b);{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x0=t1;}
if(fz==0){i64 z=fz,e=fe;int v=fv,c=fc;b=((i64)x0*y1<<9);fv=0;fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r4;{u32&r=t1;r=(r+0x25)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{int t1=lim(b);X[0x2daf4]=t1;}
{fv=__builtin_add_overflow(a,((i64)x0*8<<9),&a);fz=fe=a;}
{SPILL;f_12f_1(S);FILL;}
{int t1=lim(a);x1=t1;}
{u32 t1=r1;{u32&r=t1;r=(r-0x9)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{a=((i64)x1*x0<<9);fv=0;fz=fe=a;}
{int t1=X[0x2daf2];y1=t1;}
{int t1=lim(a);X[0x2daf6]=t1;}
{int t1=X[0x2daf4];y0=t1;}
{SPILL;f_3b9e5_2(S);FILL;}
{u32 t1=r4;{u32&r=t1;r=(r+0x25)&0xffffff;}int t2=X[aty(t1)];b=(i64)(t2)<<32;}
{u32 t1=r1;{u32&r=t1;r=(r+0x25)&0xffffff;}r4=((int)t1)&0xffffff;}
{u32 t1=r1;{u32&r=t1;r=(r+0x26)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)244332<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0)goto L3b9ac;
{int t1=X[0x2daf6];x0=t1;}
{int t1=x0;Y[0xd]=t1;}
{x0=524288;}
{{u64 q=((i64)187192<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
{a=(i64)(8388607)<<32;}
if(fz==0){a=((i64)x0<<32);}

{int t1=lim(a);X[0x2daf6]=t1;}
goto L3b9ac;
L3b9ac:;{x0=2048;}
{b=((i64)y0*x0<<9);fv=0;fz=fe=b;n5=(32)&0xffffff;}
{a=((i64)y1*32768<<9);fv=0;fz=fe=a;}
{int t1=lim(b);x0=t1;y0=4064;}
{b=((i64)x0*1048576<<9);fv=0;fz=fe=b;}
{set1(b,(int)(b>>32)&(y0));fz=sx(b>>32);fv=0;y0=187265;}
{int t1=lim(a);{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;y1=t1;}
{int t1=sx(a>>8);{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;set1(a,t1);}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+1)&0xffffff;r2=(t2)&0xffffff;}
{int t1=lim(b);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;r5=(t1)&0xffffff;}
{b=((i64)x0*32768<<9);fv=0;fz=fe=b;}

{int t1=sx(b>>8);set1(b,t1);}
{int t1=lim(a);u32 t2=r5;int t3=X[aty(t2)];r5=(r5+1)&0xffffff;{u32 s=(b>>32)&0xffffff;int n=1;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;x0=t1;y0=t3;}
{u32 t1=r5;int t2=X[aty(t1)];r5=(r5-1)&0xffffff;a=(i64)(t2)<<32;}
{int t1=lim(b);{u64 q=((i64)y0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x1=t1;}
{r5=(r5+n5)&0xffffff;}
{int t1=lim(a);a=((i64)y0<<32);y0=t1;}
{u32 t1=r5;int t2=X[aty(t1)];r5=(r5+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;y0=t2;}
{int t1=X[aty(r5)];b=(i64)(t1)<<32;}
{{u64 q=((i64)y0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;r5=(187553)&0xffffff;}
{int t1=y1;n5=(t1)&0xffffff;}
{int t1=lim(b);b=((i64)y0<<32);y0=t1;}
{fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;r1=(2324)&0xffffff;}
{r5=(r5+n5)&0xffffff;{u64 q=a;fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{u32 t1=r5;int t2=X[aty(t1)];r5=(r5+1)&0xffffff;y1=t2;}
{int t1=lim(b);y0=t1;}
{int t1=X[aty(r5)];fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;b=(i64)(t1)<<32;}
{int t1=sx(r1);{u64 q=((i64)y1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;r5=(t1)&0xffffff;}
{fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a;r0=(16)&0xffffff;}
{int t1=lim(b);b=((i64)y1<<32);x1=t1;}
{y1=4194304;}
{int t1=lim(a);u32 t2=r1;int t3=lim(a);u32 t4=r5;r1=(r1-1)&0xffffff;r5=(r5-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;X[tox(t2)]=t1;X[toy(t4)]=t3;}
{int t1=X[atx(r4)];r4=(t1)&0xffffff;}
{S.ret=0x3b9d4;SPILL;S.call(r2,2);if(S.skip){S.skip=0;return;}FILL;}
SPILL;S.call(r4,2);return;
L102a538:; goto L2a539;
L102a53c:; goto L2a53d;
L102a540:; goto L2a541;
L102a545:; goto L2a546;
L202a538:;{int t1=lim(a);u32 t2=r2;r2=(r2+1)&0xffffff;X[tox(t2)]=t1;} goto L2a539;
L202a53c:;{int t1=lim(a);u32 t2=r2;r2=(r2+1)&0xffffff;X[tox(t2)]=t1;} goto L2a53d;
L202a540:;{int t1=lim(a);u32 t2=r2;r2=(r2+1)&0xffffff;X[tox(t2)]=t1;} goto L2a541;
L202a545:;{int t1=lim(a);u32 t2=r2;r2=(r2+1)&0xffffff;X[tox(t2)]=t1;} goto L2a546;
L302a538:;{int t1=lim(a);u32 t2=r2;r2=(r2+1)&0xffffff;X[toy(t2)]=t1;} goto L2a539;
L302a53c:;{int t1=lim(a);u32 t2=r2;r2=(r2+1)&0xffffff;X[toy(t2)]=t1;} goto L2a53d;
L302a540:;{int t1=lim(a);u32 t2=r2;r2=(r2+1)&0xffffff;X[toy(t2)]=t1;} goto L2a541;
L302a545:;{int t1=lim(a);u32 t2=r2;r2=(r2+1)&0xffffff;X[toy(t2)]=t1;} goto L2a546;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.n2=n2;S.n5=n5;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;n2=S.n2;n5=S.n5;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_3b8e7_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 n2=S.n2;u32 n5=S.n5;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{u32 t1=r0;{u32&r=t1;r=(r+0x4)&0xffffff;}int t2=X[atx(t1)];y0=t2;}
{int t1=Y[0x3];r2=(t1)&0xffffff;}
{n2=(29)&0xffffff;}
{int t1=Y[0x9];x0=t1;}
{u32 t1=r1;{u32&r=t1;r=(r+0x1e)&0xffffff;}int t2=X[atx(t1)];y1=t2;}
{r2=(r2+n2)&0xffffff;b=((i64)x0*y1<<9);fv=0;fz=fe=b;}
{u32 t1=r1;{u32&r=t1;r=(r+0x1a)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{u32 t1=r2;int t2=X[atx(t1)];int t3=lim(b);r2=(r2+1)&0xffffff;x0=t2;y1=t3;}
{u32 t1=r2;int t2=X[aty(t1)];r2=(r2+1)&0xffffff;b=((i64)x0*y1<<9);fv=0;fz=fe=b;x0=t2;}
{{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{u32 t1=r1;{u32&r=t1;r=(r-0x5)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{u32 t1=r4;{u32&r=t1;r=(r+0x1a)&0xffffff;}int t2=X[aty(t1)];x1=t2;}
{fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;}
{fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;}
{int t1=Y[0xb];{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t1;}
{u32 t1=r1;{u32&r=t1;r=(r+0x20)&0xffffff;}int t2=X[atx(t1)];y1=t2;}
{fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;y1=4497408;}
{int t1=X[0x2ca0c];x0=t1;}
{b=((i64)x0*y1<<9);fv=0;fz=fe=b;}
{{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;y1=7680;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}

{int t1=lim(a);x0=t1;a=(i64)(256)<<32;}
{int t1=Y[0xa];fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;x1=t1;}
{u32 t1=r1;{u32&r=t1;r=(r+0x21)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{u32 t1=r1;{u32&r=t1;r=(r+0x22)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=lim(a);fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;X[0x2daf2]=t1;}
{u32 t1=r1;{u32&r=t1;r=(r+0x23)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;x0=244332;}
{fz=fe=b;fv=0;y1=5242880;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r1;{u32&r=t1;r=(r+0x26)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{int t1=lim(b);{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x0=t1;}
if(fz==0){i64 z=fz,e=fe;int v=fv,c=fc;b=((i64)x0*y1<<9);fv=0;fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r4;{u32&r=t1;r=(r+0x25)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{int t1=lim(b);X[0x2daf4]=t1;}
{fv=__builtin_add_overflow(a,((i64)x0*8<<9),&a);fz=fe=a;}
{SPILL;f_12f_1(S);FILL;}
{int t1=lim(a);x1=t1;}
{u32 t1=r1;{u32&r=t1;r=(r-0x9)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{a=((i64)x1*x0<<9);fv=0;fz=fe=a;}
{int t1=X[0x2daf2];y1=t1;}
{int t1=lim(a);X[0x2daf6]=t1;}
{int t1=X[0x2daf4];y0=t1;}
{SPILL;f_3b9e5_2(S);FILL;}
{u32 t1=r4;{u32&r=t1;r=(r+0x25)&0xffffff;}int t2=X[aty(t1)];b=(i64)(t2)<<32;}
{u32 t1=r1;{u32&r=t1;r=(r+0x25)&0xffffff;}r4=((int)t1)&0xffffff;}
{u32 t1=r1;{u32&r=t1;r=(r+0x26)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)244332<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0)goto L3b9ac;
{int t1=X[0x2daf6];x0=t1;}
{int t1=x0;Y[0xd]=t1;}
{x0=524288;}
{{u64 q=((i64)187192<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
{a=(i64)(8388607)<<32;}
if(fz==0){a=((i64)x0<<32);}

{int t1=lim(a);X[0x2daf6]=t1;}
goto L3b9ac;
L3b9ac:;{x0=2048;}
{b=((i64)y0*x0<<9);fv=0;fz=fe=b;n5=(32)&0xffffff;}
{a=((i64)y1*32768<<9);fv=0;fz=fe=a;}
{int t1=lim(b);x0=t1;y0=4064;}
{b=((i64)x0*1048576<<9);fv=0;fz=fe=b;}
{set1(b,(int)(b>>32)&(y0));fz=sx(b>>32);fv=0;y0=187265;}
{int t1=lim(a);{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;y1=t1;}
{int t1=sx(a>>8);{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;set1(a,t1);}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+1)&0xffffff;r2=(t2)&0xffffff;}
{int t1=lim(b);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;r5=(t1)&0xffffff;}
{b=((i64)x0*32768<<9);fv=0;fz=fe=b;}

{int t1=sx(b>>8);set1(b,t1);}
{int t1=lim(a);u32 t2=r5;int t3=X[aty(t2)];r5=(r5+1)&0xffffff;{u32 s=(b>>32)&0xffffff;int n=1;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;x0=t1;y0=t3;}
{u32 t1=r5;int t2=X[aty(t1)];r5=(r5-1)&0xffffff;a=(i64)(t2)<<32;}
{int t1=lim(b);{u64 q=((i64)y0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x1=t1;}
{r5=(r5+n5)&0xffffff;}
{int t1=lim(a);a=((i64)y0<<32);y0=t1;}
{u32 t1=r5;int t2=X[aty(t1)];r5=(r5+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;y0=t2;}
{int t1=X[aty(r5)];b=(i64)(t1)<<32;}
{{u64 q=((i64)y0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;r5=(187553)&0xffffff;}
{int t1=y1;n5=(t1)&0xffffff;}
{int t1=lim(b);b=((i64)y0<<32);y0=t1;}
{fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;r1=(2324)&0xffffff;}
{r5=(r5+n5)&0xffffff;{u64 q=a;fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{u32 t1=r5;int t2=X[aty(t1)];r5=(r5+1)&0xffffff;y1=t2;}
{int t1=lim(b);y0=t1;}
{int t1=X[aty(r5)];fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;b=(i64)(t1)<<32;}
{int t1=sx(r1);{u64 q=((i64)y1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;r5=(t1)&0xffffff;}
{fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a;r0=(16)&0xffffff;}
{int t1=lim(b);b=((i64)y1<<32);x1=t1;}
{y1=4194304;}
{int t1=lim(a);u32 t2=r1;int t3=lim(a);u32 t4=r5;r1=(r1-1)&0xffffff;r5=(r5-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;X[tox(t2)]=t1;X[toy(t4)]=t3;}
{int t1=X[atx(r4)];r4=(t1)&0xffffff;}
{S.ret=0x3b9d4;SPILL;S.call(r2,2);if(S.skip){S.skip=0;return;}FILL;}
SPILL;S.call(r4,2);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.n5=n5;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;n5=S.n5;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_3b927_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 n5=S.n5;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{int t1=X[0x2daf6];x0=t1;}
{int t1=x0;Y[0xd]=t1;}
{x0=524288;}
{{u64 q=((i64)187192<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
{a=(i64)(8388607)<<32;}
if(fz==0){a=((i64)x0<<32);}

{int t1=lim(a);X[0x2daf6]=t1;}
goto L3b9ac;
L3b9ac:;{x0=2048;}
{b=((i64)y0*x0<<9);fv=0;fz=fe=b;n5=(32)&0xffffff;}
{a=((i64)y1*32768<<9);fv=0;fz=fe=a;}
{int t1=lim(b);x0=t1;y0=4064;}
{b=((i64)x0*1048576<<9);fv=0;fz=fe=b;}
{set1(b,(int)(b>>32)&(y0));fz=sx(b>>32);fv=0;y0=187265;}
{int t1=lim(a);{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;y1=t1;}
{int t1=sx(a>>8);{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;set1(a,t1);}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+1)&0xffffff;r2=(t2)&0xffffff;}
{int t1=lim(b);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;r5=(t1)&0xffffff;}
{b=((i64)x0*32768<<9);fv=0;fz=fe=b;}

{int t1=sx(b>>8);set1(b,t1);}
{int t1=lim(a);u32 t2=r5;int t3=X[aty(t2)];r5=(r5+1)&0xffffff;{u32 s=(b>>32)&0xffffff;int n=1;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;x0=t1;y0=t3;}
{u32 t1=r5;int t2=X[aty(t1)];r5=(r5-1)&0xffffff;a=(i64)(t2)<<32;}
{int t1=lim(b);{u64 q=((i64)y0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x1=t1;}
{r5=(r5+n5)&0xffffff;}
{int t1=lim(a);a=((i64)y0<<32);y0=t1;}
{u32 t1=r5;int t2=X[aty(t1)];r5=(r5+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;y0=t2;}
{int t1=X[aty(r5)];b=(i64)(t1)<<32;}
{{u64 q=((i64)y0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;r5=(187553)&0xffffff;}
{int t1=y1;n5=(t1)&0xffffff;}
{int t1=lim(b);b=((i64)y0<<32);y0=t1;}
{fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;r1=(2324)&0xffffff;}
{r5=(r5+n5)&0xffffff;{u64 q=a;fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{u32 t1=r5;int t2=X[aty(t1)];r5=(r5+1)&0xffffff;y1=t2;}
{int t1=lim(b);y0=t1;}
{int t1=X[aty(r5)];fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;b=(i64)(t1)<<32;}
{int t1=sx(r1);{u64 q=((i64)y1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;r5=(t1)&0xffffff;}
{fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a;r0=(16)&0xffffff;}
{int t1=lim(b);b=((i64)y1<<32);x1=t1;}
{y1=4194304;}
{int t1=lim(a);u32 t2=r1;int t3=lim(a);u32 t4=r5;r1=(r1-1)&0xffffff;r5=(r5-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;X[tox(t2)]=t1;X[toy(t4)]=t3;}
{int t1=X[atx(r4)];r4=(t1)&0xffffff;}
{S.ret=0x3b9d4;SPILL;S.call(r2,2);if(S.skip){S.skip=0;return;}FILL;}
SPILL;S.call(r4,2);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.n2=n2;S.n5=n5;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;n2=S.n2;n5=S.n5;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_3b935_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 n2=S.n2;u32 n5=S.n5;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L3b935;
L2a554:;{u32 t1=r0;{u32&r=t1;r=(r+0x4)&0xffffff;}int t2=X[atx(t1)];y0=t2;}
{int t1=Y[0x3];r2=(t1)&0xffffff;}
{n2=(27)&0xffffff;}
{int t1=Y[0x9];x0=t1;}
{u32 t1=r4;{u32&r=t1;r=(r+0x1e)&0xffffff;}int t2=X[aty(t1)];y1=t2;}
{r2=(r2+n2)&0xffffff;b=((i64)x0*y1<<9);fv=0;fz=fe=b;}
{u32 t1=r1;{u32&r=t1;r=(r+0x1b)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{u32 t1=r2;int t2=X[atx(t1)];int t3=lim(b);r2=(r2+1)&0xffffff;x0=t2;y1=t3;}
{u32 t1=r2;int t2=X[aty(t1)];r2=(r2+1)&0xffffff;b=((i64)x0*y1<<9);fv=0;fz=fe=b;x0=t2;}
{{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{u32 t1=r1;{u32&r=t1;r=(r-0x5)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{u32 t1=r4;{u32&r=t1;r=(r+0x1b)&0xffffff;}int t2=X[aty(t1)];x1=t2;}
{r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;}
{r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;}
{int t1=Y[0xb];{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t1;}
{u32 t1=r4;{u32&r=t1;r=(r+0x20)&0xffffff;}int t2=X[aty(t1)];y1=t2;}
{fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;y1=4497408;}
{int t1=X[0x2ca0c];x0=t1;}
{b=((i64)x0*y1<<9);fv=0;fz=fe=b;}
{{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;y1=7680;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}

{int t1=lim(a);x0=t1;a=(i64)(256)<<32;}
{int t1=Y[0xa];fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;x1=t1;}
{u32 t1=r4;{u32&r=t1;r=(r+0x21)&0xffffff;}int t2=X[aty(t1)];b=(i64)(t2)<<32;}
{u32 t1=r4;{u32&r=t1;r=(r+0x22)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{int t1=lim(a);fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;X[0x2daf3]=t1;}
{u32 t1=r1;{u32&r=t1;r=(r+0x23)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;}
{fz=fe=b;fv=0;x0=0;}
if((fz<0)!=fv){b=((i64)x0<<32);}

{int t1=lim(b);X[0x2daf5]=t1;}
{int t1=lim(b);Y[0xd]=t1;}
{u32 t1=r4;{u32&r=t1;r=(r+0x26)&0xffffff;}int t2=X[aty(t1)];r5=(t2)&0xffffff;}
{u32 t1=r1;{u32&r=t1;r=(r+0x28)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{x0=244376;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;x0=0;}
if(fz==0){SPILL;f_2a5a4_2(S);FILL;}
{u32 t1=r1;{u32&r=t1;r=(r+0x24)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}

{int t1=lim(a);fz=fe=a;fv=0;y0=t1;}
{u32 t1=r5;int t2=X[atx(t1)],t3=X[aty(t1)];r5=(r5+1)&0xffffff;a=(i64)(t2)<<32;b=(i64)(t3)<<32;}
{u32 t1=r5;int t2=X[atx(t1)],t3=X[aty(t1)];r5=(r5+1)&0xffffff;x1=t2;x0=t3;}
if((fz<0)!=fv)goto L2a58b;
{int t1=X[atx(r5)],t2=X[aty(r5)];x1=t1;x0=t2;}
L2a58b:;{fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;}
{int t1=Y[0xd];fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;x0=t1;}
{int t1=lim(b);y0=t1;}
{int t1=lim(a);X[0x2daf7]=t1;}
{x0=0;}
{u32 t1=r4;{u32&r=t1;r=(r+0x27)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{fv=__builtin_add_overflow(a,((i64)x0*8<<9),&a);fz=fe=a;}
{SPILL;f_12f_1(S);FILL;}
{int t1=lim(a);x0=t1;}
{int t1=X[0x2daf3];a=((i64)y0*x0<<9);fv=0;fz=fe=a;y1=t1;}
{u32 t1=r1;{u32&r=t1;r=(r+0x28)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{x0=244376;}
{int t1=lim(a);{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;x0=t1;y0=8388607;}
if(fz!=0){i64 z=fz,e=fe;int v=fv,c=fc;a=((i64)y0*x0<<9);fv=0;fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
{int t1=X[0x2daf5];y0=t1;}
{int t1=lim(a);X[0x2daf6]=t1;}
{u32 t1=r1;{u32&r=t1;r=(r+0x27)&0xffffff;}r4=((int)t1)&0xffffff;}
goto L3b9ac;
L3b935:;{u32 t1=r1;{u32&r=t1;r=(r+0x25)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)173111<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0)goto L2a554;
{u32 t1=r0;{u32&r=t1;r=(r+0x4)&0xffffff;}int t2=X[atx(t1)];y0=t2;}
{int t1=Y[0x3];r2=(t1)&0xffffff;}
{n2=(27)&0xffffff;}
{int t1=Y[0x9];x0=t1;}
{u32 t1=r4;{u32&r=t1;r=(r+0x1e)&0xffffff;}int t2=X[aty(t1)];y1=t2;}
{r2=(r2+n2)&0xffffff;b=((i64)x0*y1<<9);fv=0;fz=fe=b;}
{u32 t1=r1;{u32&r=t1;r=(r+0x1b)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{u32 t1=r2;int t2=X[atx(t1)];int t3=lim(b);r2=(r2+1)&0xffffff;x0=t2;y1=t3;}
{u32 t1=r2;int t2=X[aty(t1)];r2=(r2+1)&0xffffff;b=((i64)x0*y1<<9);fv=0;fz=fe=b;x0=t2;}
{{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{u32 t1=r1;{u32&r=t1;r=(r-0x5)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{u32 t1=r4;{u32&r=t1;r=(r+0x1b)&0xffffff;}int t2=X[aty(t1)];x1=t2;}
{r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;}
{r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;}
{int t1=Y[0xb];{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t1;}
{u32 t1=r4;{u32&r=t1;r=(r+0x20)&0xffffff;}int t2=X[aty(t1)];y1=t2;}
{fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;y1=4497408;}
{int t1=X[0x2ca0c];x0=t1;}
{b=((i64)x0*y1<<9);fv=0;fz=fe=b;}
{{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;y1=7680;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}

{int t1=lim(a);x0=t1;a=(i64)(256)<<32;}
{int t1=Y[0xa];fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;x1=t1;}
{u32 t1=r4;{u32&r=t1;r=(r+0x21)&0xffffff;}int t2=X[aty(t1)];b=(i64)(t2)<<32;}
{u32 t1=r4;{u32&r=t1;r=(r+0x22)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{int t1=lim(a);fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;X[0x2daf3]=t1;}
{u32 t1=r1;{u32&r=t1;r=(r+0x23)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;}
{fz=fe=b;fv=0;x0=0;}
if((fz<0)!=fv){b=((i64)x0<<32);}

{int t1=lim(b);X[0x2daf5]=t1;}
{int t1=lim(b);Y[0xd]=t1;}
{u32 t1=r4;{u32&r=t1;r=(r+0x26)&0xffffff;}int t2=X[aty(t1)];r5=(t2)&0xffffff;}
{u32 t1=r1;{u32&r=t1;r=(r+0x28)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{x0=244376;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;x0=0;}
if(fz==0){SPILL;f_3b989_2(S);FILL;}
{u32 t1=r1;{u32&r=t1;r=(r+0x24)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}

{int t1=lim(a);fz=fe=a;fv=0;y0=t1;}
{u32 t1=r5;int t2=X[atx(t1)],t3=X[aty(t1)];r5=(r5+1)&0xffffff;a=(i64)(t2)<<32;b=(i64)(t3)<<32;}
{u32 t1=r5;int t2=X[atx(t1)],t3=X[aty(t1)];r5=(r5+1)&0xffffff;x1=t2;x0=t3;}
if((fz<0)!=fv)goto L3b971;
{int t1=X[atx(r5)],t2=X[aty(r5)];x1=t1;x0=t2;}
L3b971:;{fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;}
{int t1=Y[0xd];fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;x0=t1;}
{int t1=lim(b);y0=t1;}
{int t1=lim(a);X[0x2daf7]=t1;}
{u32 t1=r4;{u32&r=t1;r=(r+0x27)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{fv=__builtin_add_overflow(a,((i64)x0*8<<9),&a);fz=fe=a;}
{SPILL;f_12f_1(S);FILL;}
{int t1=lim(a);x0=t1;}
{int t1=X[0x2daf3];a=((i64)y0*x0<<9);fv=0;fz=fe=a;y1=t1;}
{u32 t1=r1;{u32&r=t1;r=(r+0x28)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{x0=244376;}
{int t1=lim(a);{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;x0=t1;y0=8388607;}
if(fz!=0){i64 z=fz,e=fe;int v=fv,c=fc;a=((i64)y0*x0<<9);fv=0;fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
{int t1=X[0x2daf5];y0=t1;}
{int t1=lim(a);X[0x2daf6]=t1;}
{u32 t1=r1;{u32&r=t1;r=(r+0x27)&0xffffff;}r4=((int)t1)&0xffffff;}
goto L3b9ac;
L3b9ac:;{x0=2048;}
{b=((i64)y0*x0<<9);fv=0;fz=fe=b;n5=(32)&0xffffff;}
{a=((i64)y1*32768<<9);fv=0;fz=fe=a;}
{int t1=lim(b);x0=t1;y0=4064;}
{b=((i64)x0*1048576<<9);fv=0;fz=fe=b;}
{set1(b,(int)(b>>32)&(y0));fz=sx(b>>32);fv=0;y0=187265;}
{int t1=lim(a);{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;y1=t1;}
{int t1=sx(a>>8);{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;set1(a,t1);}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+1)&0xffffff;r2=(t2)&0xffffff;}
{int t1=lim(b);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;r5=(t1)&0xffffff;}
{b=((i64)x0*32768<<9);fv=0;fz=fe=b;}

{int t1=sx(b>>8);set1(b,t1);}
{int t1=lim(a);u32 t2=r5;int t3=X[aty(t2)];r5=(r5+1)&0xffffff;{u32 s=(b>>32)&0xffffff;int n=1;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;x0=t1;y0=t3;}
{u32 t1=r5;int t2=X[aty(t1)];r5=(r5-1)&0xffffff;a=(i64)(t2)<<32;}
{int t1=lim(b);{u64 q=((i64)y0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x1=t1;}
{r5=(r5+n5)&0xffffff;}
{int t1=lim(a);a=((i64)y0<<32);y0=t1;}
{u32 t1=r5;int t2=X[aty(t1)];r5=(r5+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;y0=t2;}
{int t1=X[aty(r5)];b=(i64)(t1)<<32;}
{{u64 q=((i64)y0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;r5=(187553)&0xffffff;}
{int t1=y1;n5=(t1)&0xffffff;}
{int t1=lim(b);b=((i64)y0<<32);y0=t1;}
{fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;r1=(2324)&0xffffff;}
{r5=(r5+n5)&0xffffff;{u64 q=a;fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{u32 t1=r5;int t2=X[aty(t1)];r5=(r5+1)&0xffffff;y1=t2;}
{int t1=lim(b);y0=t1;}
{int t1=X[aty(r5)];fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;b=(i64)(t1)<<32;}
{int t1=sx(r1);{u64 q=((i64)y1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;r5=(t1)&0xffffff;}
{fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a;r0=(16)&0xffffff;}
{int t1=lim(b);b=((i64)y1<<32);x1=t1;}
{y1=4194304;}
{int t1=lim(a);u32 t2=r1;int t3=lim(a);u32 t4=r5;r1=(r1-1)&0xffffff;r5=(r5-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;X[tox(t2)]=t1;X[toy(t4)]=t3;}
{int t1=X[atx(r4)];r4=(t1)&0xffffff;}
{S.ret=0x3b9d4;SPILL;S.call(r2,2);if(S.skip){S.skip=0;return;}FILL;}
SPILL;S.call(r4,2);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.n2=n2;S.n5=n5;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;n2=S.n2;n5=S.n5;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_3b93a_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 n2=S.n2;u32 n5=S.n5;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{u32 t1=r0;{u32&r=t1;r=(r+0x4)&0xffffff;}int t2=X[atx(t1)];y0=t2;}
{int t1=Y[0x3];r2=(t1)&0xffffff;}
{n2=(27)&0xffffff;}
{int t1=Y[0x9];x0=t1;}
{u32 t1=r4;{u32&r=t1;r=(r+0x1e)&0xffffff;}int t2=X[aty(t1)];y1=t2;}
{r2=(r2+n2)&0xffffff;b=((i64)x0*y1<<9);fv=0;fz=fe=b;}
{u32 t1=r1;{u32&r=t1;r=(r+0x1b)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{u32 t1=r2;int t2=X[atx(t1)];int t3=lim(b);r2=(r2+1)&0xffffff;x0=t2;y1=t3;}
{u32 t1=r2;int t2=X[aty(t1)];r2=(r2+1)&0xffffff;b=((i64)x0*y1<<9);fv=0;fz=fe=b;x0=t2;}
{{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{u32 t1=r1;{u32&r=t1;r=(r-0x5)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{u32 t1=r4;{u32&r=t1;r=(r+0x1b)&0xffffff;}int t2=X[aty(t1)];x1=t2;}
{r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;}
{r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;}
{int t1=Y[0xb];{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t1;}
{u32 t1=r4;{u32&r=t1;r=(r+0x20)&0xffffff;}int t2=X[aty(t1)];y1=t2;}
{fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;y1=4497408;}
{int t1=X[0x2ca0c];x0=t1;}
{b=((i64)x0*y1<<9);fv=0;fz=fe=b;}
{{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;y1=7680;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}

{int t1=lim(a);x0=t1;a=(i64)(256)<<32;}
{int t1=Y[0xa];fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;x1=t1;}
{u32 t1=r4;{u32&r=t1;r=(r+0x21)&0xffffff;}int t2=X[aty(t1)];b=(i64)(t2)<<32;}
{u32 t1=r4;{u32&r=t1;r=(r+0x22)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{int t1=lim(a);fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;X[0x2daf3]=t1;}
{u32 t1=r1;{u32&r=t1;r=(r+0x23)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;}
{fz=fe=b;fv=0;x0=0;}
if((fz<0)!=fv){b=((i64)x0<<32);}

{int t1=lim(b);X[0x2daf5]=t1;}
{int t1=lim(b);Y[0xd]=t1;}
{u32 t1=r4;{u32&r=t1;r=(r+0x26)&0xffffff;}int t2=X[aty(t1)];r5=(t2)&0xffffff;}
{u32 t1=r1;{u32&r=t1;r=(r+0x28)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{x0=244376;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;x0=0;}
if(fz==0){SPILL;f_3b989_2(S);FILL;}
{u32 t1=r1;{u32&r=t1;r=(r+0x24)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}

{int t1=lim(a);fz=fe=a;fv=0;y0=t1;}
{u32 t1=r5;int t2=X[atx(t1)],t3=X[aty(t1)];r5=(r5+1)&0xffffff;a=(i64)(t2)<<32;b=(i64)(t3)<<32;}
{u32 t1=r5;int t2=X[atx(t1)],t3=X[aty(t1)];r5=(r5+1)&0xffffff;x1=t2;x0=t3;}
if((fz<0)!=fv)goto L3b971;
{int t1=X[atx(r5)],t2=X[aty(r5)];x1=t1;x0=t2;}
L3b971:;{fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;}
{int t1=Y[0xd];fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;x0=t1;}
{int t1=lim(b);y0=t1;}
{int t1=lim(a);X[0x2daf7]=t1;}
{u32 t1=r4;{u32&r=t1;r=(r+0x27)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{fv=__builtin_add_overflow(a,((i64)x0*8<<9),&a);fz=fe=a;}
{SPILL;f_12f_1(S);FILL;}
{int t1=lim(a);x0=t1;}
{int t1=X[0x2daf3];a=((i64)y0*x0<<9);fv=0;fz=fe=a;y1=t1;}
{u32 t1=r1;{u32&r=t1;r=(r+0x28)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{x0=244376;}
{int t1=lim(a);{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;x0=t1;y0=8388607;}
if(fz!=0){i64 z=fz,e=fe;int v=fv,c=fc;a=((i64)y0*x0<<9);fv=0;fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
{int t1=X[0x2daf5];y0=t1;}
{int t1=lim(a);X[0x2daf6]=t1;}
{u32 t1=r1;{u32&r=t1;r=(r+0x27)&0xffffff;}r4=((int)t1)&0xffffff;}
goto L3b9ac;
L3b9ac:;{x0=2048;}
{b=((i64)y0*x0<<9);fv=0;fz=fe=b;n5=(32)&0xffffff;}
{a=((i64)y1*32768<<9);fv=0;fz=fe=a;}
{int t1=lim(b);x0=t1;y0=4064;}
{b=((i64)x0*1048576<<9);fv=0;fz=fe=b;}
{set1(b,(int)(b>>32)&(y0));fz=sx(b>>32);fv=0;y0=187265;}
{int t1=lim(a);{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;y1=t1;}
{int t1=sx(a>>8);{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;set1(a,t1);}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+1)&0xffffff;r2=(t2)&0xffffff;}
{int t1=lim(b);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;r5=(t1)&0xffffff;}
{b=((i64)x0*32768<<9);fv=0;fz=fe=b;}

{int t1=sx(b>>8);set1(b,t1);}
{int t1=lim(a);u32 t2=r5;int t3=X[aty(t2)];r5=(r5+1)&0xffffff;{u32 s=(b>>32)&0xffffff;int n=1;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;x0=t1;y0=t3;}
{u32 t1=r5;int t2=X[aty(t1)];r5=(r5-1)&0xffffff;a=(i64)(t2)<<32;}
{int t1=lim(b);{u64 q=((i64)y0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x1=t1;}
{r5=(r5+n5)&0xffffff;}
{int t1=lim(a);a=((i64)y0<<32);y0=t1;}
{u32 t1=r5;int t2=X[aty(t1)];r5=(r5+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;y0=t2;}
{int t1=X[aty(r5)];b=(i64)(t1)<<32;}
{{u64 q=((i64)y0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;r5=(187553)&0xffffff;}
{int t1=y1;n5=(t1)&0xffffff;}
{int t1=lim(b);b=((i64)y0<<32);y0=t1;}
{fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;r1=(2324)&0xffffff;}
{r5=(r5+n5)&0xffffff;{u64 q=a;fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{u32 t1=r5;int t2=X[aty(t1)];r5=(r5+1)&0xffffff;y1=t2;}
{int t1=lim(b);y0=t1;}
{int t1=X[aty(r5)];fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;b=(i64)(t1)<<32;}
{int t1=sx(r1);{u64 q=((i64)y1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;r5=(t1)&0xffffff;}
{fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a;r0=(16)&0xffffff;}
{int t1=lim(b);b=((i64)y1<<32);x1=t1;}
{y1=4194304;}
{int t1=lim(a);u32 t2=r1;int t3=lim(a);u32 t4=r5;r1=(r1-1)&0xffffff;r5=(r5-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;X[tox(t2)]=t1;X[toy(t4)]=t3;}
{int t1=X[atx(r4)];r4=(t1)&0xffffff;}
{S.ret=0x3b9d4;SPILL;S.call(r2,2);if(S.skip){S.skip=0;return;}FILL;}
SPILL;S.call(r4,2);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.y0=y0;S.r1=r1;S.m1=m1;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;y0=S.y0;r1=S.r1;m1=S.m1;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_3b989_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int y0=S.y0;u32 r1=S.r1;u32 m1=S.m1;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L3b989;
L128:;SPILL;return;
L3b989:;{int t1=X[0x2f04c];a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;}
if(fz!=0)goto L128;
{int t1=X[0x2daf2];x0=t1;}
{int t1=X[0x2daf3];b=(i64)(t1)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{fv=b==INT64_MIN;b=mag(b);fz=fe=b;x0=128;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{u32 t1=r1;{u32&r=t1;r=(r+0x26)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)244332<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
{{i64 s=b;int n=13;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{{u64 q=a;b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
if((fz!=0&&(fz<0)==fv))goto L128;
{int t1=lim(b);int t2=X[0x2daf5];x0=t1;y0=t2;}
{b=((i64)y0*x0<<9);fv=0;fz=fe=b;}
{int t1=X[0x2daf4];x0=t1;}
{int t1=lim(b);b=((i64)y0<<32);y0=t1;}
{fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x0=244262;}
{u32 t1=r1;{u32&r=t1;r=(r+0x27)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{int t1=lim(b);X[0x2daf5]=t1;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0)goto L128;
{int t1=lim(b);Y[0xd]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.n5=n5;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;n5=S.n5;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_3b9ac_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 n5=S.n5;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{x0=2048;}
{b=((i64)y0*x0<<9);fv=0;fz=fe=b;n5=(32)&0xffffff;}
{a=((i64)y1*32768<<9);fv=0;fz=fe=a;}
{int t1=lim(b);x0=t1;y0=4064;}
{b=((i64)x0*1048576<<9);fv=0;fz=fe=b;}
{set1(b,(int)(b>>32)&(y0));fz=sx(b>>32);fv=0;y0=187265;}
{int t1=lim(a);{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;y1=t1;}
{int t1=sx(a>>8);{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;set1(a,t1);}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+1)&0xffffff;r2=(t2)&0xffffff;}
{int t1=lim(b);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;r5=(t1)&0xffffff;}
{b=((i64)x0*32768<<9);fv=0;fz=fe=b;}

{int t1=sx(b>>8);set1(b,t1);}
{int t1=lim(a);u32 t2=r5;int t3=X[aty(t2)];r5=(r5+1)&0xffffff;{u32 s=(b>>32)&0xffffff;int n=1;fc=n?(s>>(n-1))&1:0;set1(b,(int)((u64)s>>n));}fz=sx(b>>32);fv=0;x0=t1;y0=t3;}
{u32 t1=r5;int t2=X[aty(t1)];r5=(r5-1)&0xffffff;a=(i64)(t2)<<32;}
{int t1=lim(b);{u64 q=((i64)y0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x1=t1;}
{r5=(r5+n5)&0xffffff;}
{int t1=lim(a);a=((i64)y0<<32);y0=t1;}
{u32 t1=r5;int t2=X[aty(t1)];r5=(r5+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;y0=t2;}
{int t1=X[aty(r5)];b=(i64)(t1)<<32;}
{{u64 q=((i64)y0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;r5=(187553)&0xffffff;}
{int t1=y1;n5=(t1)&0xffffff;}
{int t1=lim(b);b=((i64)y0<<32);y0=t1;}
{fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;r1=(2324)&0xffffff;}
{r5=(r5+n5)&0xffffff;{u64 q=a;fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{u32 t1=r5;int t2=X[aty(t1)];r5=(r5+1)&0xffffff;y1=t2;}
{int t1=lim(b);y0=t1;}
{int t1=X[aty(r5)];fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;b=(i64)(t1)<<32;}
{int t1=sx(r1);{u64 q=((i64)y1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;r5=(t1)&0xffffff;}
{fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a;r0=(16)&0xffffff;}
{int t1=lim(b);b=((i64)y1<<32);x1=t1;}
{y1=4194304;}
{int t1=lim(a);u32 t2=r1;int t3=lim(a);u32 t4=r5;r1=(r1-1)&0xffffff;r5=(r5-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;X[tox(t2)]=t1;X[toy(t4)]=t3;}
{int t1=X[atx(r4)];r4=(t1)&0xffffff;}
{S.ret=0x3b9d4;SPILL;S.call(r2,2);if(S.skip){S.skip=0;return;}FILL;}
SPILL;S.call(r4,2);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.y0=y0;S.r1=r1;S.r5=r5;S.m1=m1;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;y0=S.y0;r1=S.r1;r5=S.r5;m1=S.m1;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_3b9d5_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int y0=S.y0;u32 r1=S.r1;u32 r5=S.r5;u32 m1=S.m1;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{r1=(2320)&0xffffff;}
{r5=(2325)&0xffffff;}
{int t1=Y[0xd];y0=t1;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;x0=t2;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;a=((i64)y0*x0<<9);fv=0;fz=fe=a;x0=t2;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;b=((i64)y0*x0<<9);fv=0;fz=fe=b;x0=t2;}
{int t1=lim(a);u32 t2=r5;r5=(r5+1)&0xffffff;a=((i64)y0*x0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;}
{int t1=lim(b);u32 t2=r5;r5=(r5+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=lim(a);u32 t2=r5;r5=(r5+1)&0xffffff;X[tox(t2)]=t1;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;x0=t2;}
{int t1=x0;u32 t2=r5;r5=(r5+1)&0xffffff;X[tox(t2)]=t1;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;x0=t2;}
{int t1=x0;u32 t2=r5;r5=(r5+1)&0xffffff;X[tox(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.x0=x0;S.x1=x1;S.r2=r2;S.r5=r5;S.m2=m2;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL x0=S.x0;x1=S.x1;r2=S.r2;r5=S.r5;m2=S.m2;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_3b9e5_2(State& S){
int x0=S.x0;int x1=S.x1;u32 r2=S.r2;u32 r5=S.r5;u32 m2=S.m2;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc3b9e8=0;
{int t1=sx(r2);X[0x2daf8]=t1;}
{r5=(16)&0xffffff;}
lc3b9e8=4;if(!lc3b9e8)goto L3b9ed;
L3b9ea:;{u32 t1=r2;int t2=X[atx(t1)];r2=(r2+1)&0xffffff;x1=t2;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2+1)&0xffffff;x0=t2;}
{u32 t1=r5;int t2=x1,t3=x0;r5=(r5+1)&0xffffff;X[tox(t1)]=t2;X[toy(t1)]=t3;} E3b9e8:if(--lc3b9e8>0)goto L3b9ea;
L3b9ed:;{u32 t1=r2;int t2=X[atx(t1)];r2=(r2+1)&0xffffff;x1=t2;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2+1)&0xffffff;x0=t2;}
{int t1=x1;u32 t2=r5;r5=(r5+1)&0xffffff;X[toy(t2)]=t1;}
{int t1=x0;u32 t2=r5;r5=(r5+1)&0xffffff;X[toy(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.x0=x0;S.x1=x1;S.r2=r2;S.r5=r5;S.m2=m2;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL x0=S.x0;x1=S.x1;r2=S.r2;r5=S.r5;m2=S.m2;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_3b9f2_2(State& S){
int x0=S.x0;int x1=S.x1;u32 r2=S.r2;u32 r5=S.r5;u32 m2=S.m2;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc3b9f5=0;
{r5=(16)&0xffffff;}
{int t1=X[0x2daf8];r2=(t1)&0xffffff;}
lc3b9f5=4;if(!lc3b9f5)goto L3b9fa;
L3b9f7:;{u32 t1=r5;int t2=X[atx(t1)],t3=X[aty(t1)];r5=(r5+1)&0xffffff;x1=t2;x0=t3;}
{int t1=x1;u32 t2=r2;r2=(r2+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r2;r2=(r2+1)&0xffffff;X[tox(t2)]=t1;} E3b9f5:if(--lc3b9f5>0)goto L3b9f7;
L3b9fa:;{u32 t1=r5;int t2=X[aty(t1)];r5=(r5+1)&0xffffff;x1=t2;}
{u32 t1=r5;int t2=X[aty(t1)];r5=(r5+1)&0xffffff;x0=t2;}
{int t1=x1;u32 t2=r2;r2=(r2+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r2;r2=(r2+1)&0xffffff;X[tox(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r1=r1;S.r5=r5;S.n1=n1;S.n5=n5;S.m1=m1;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r1=S.r1;r5=S.r5;n1=S.n1;n5=S.n5;m1=S.m1;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_3b9ff_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r1=S.r1;u32 r5=S.r5;u32 n1=S.n1;u32 n5=S.n5;u32 m1=S.m1;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{int t1=lim(b);b=((i64)y1<<32);x1=t1;}
{{u64 q=a;fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;n1=(2)&0xffffff;}
{n5=(2)&0xffffff;}
{int t1=lim(b);{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;x0=t1;}
{b=((i64)x1*x0<<9);fv=0;fz=fe=b;}

{int t1=lim(b);u32 t2=r1;int t3=lim(b);u32 t4=r5;r1=(r1-1)&0xffffff;r5=(r5-1)&0xffffff;{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;X[tox(t2)]=t1;X[toy(t4)]=t3;}
{{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(2097152)<<32;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r5;int t4=X[aty(t3)];r1=(r1-1)&0xffffff;r5=(r5-1)&0xffffff;{u64 q=a;fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=t2;y0=t4;}

{int t1=lim(b);int t2=X[0x2daf6];x1=t1;y1=t2;}
{b=((i64)y1*x1<<9);fv=0;fz=fe=b;}

{int t1=lim(b);u32 t2=r1;int t3=lim(b);u32 t4=r5;r1=(r1-1)&0xffffff;r5=(r5-1)&0xffffff;{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;X[tox(t2)]=t1;X[toy(t4)]=t3;}

{int t1=lim(b);u32 t2=r1;int t3=lim(b);u32 t4=r5;r1=(r1+n1)&0xffffff;r5=(r5+n5)&0xffffff;X[tox(t2)]=t1;X[toy(t4)]=t3;}
{int t1=lim(b);int t2=lim(b);X[tox(r1)]=t1;X[toy(r5)]=t2;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r1=r1;S.r5=r5;S.n1=n1;S.n5=n5;S.m1=m1;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r1=S.r1;r5=S.r5;n1=S.n1;n5=S.n5;m1=S.m1;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_3ba12_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r1=S.r1;u32 r5=S.r5;u32 n1=S.n1;u32 n5=S.n5;u32 m1=S.m1;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{int t1=lim(b);b=((i64)y1<<32);x1=t1;}
{{u64 q=a;fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;n1=(2)&0xffffff;}
{n5=(2)&0xffffff;}
{int t1=lim(b);{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;x0=t1;}
{b=((i64)x1*x0<<9);fv=0;fz=fe=b;}

{int t1=lim(b);u32 t2=r1;int t3=lim(b);u32 t4=r5;r1=(r1-1)&0xffffff;r5=(r5-1)&0xffffff;{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;X[tox(t2)]=t1;X[toy(t4)]=t3;}
{{u64 q=b;fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;b=(i64)(-2097152)<<32;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r5;int t4=X[aty(t3)];r1=(r1-1)&0xffffff;r5=(r5-1)&0xffffff;{u64 q=a;b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x0=t2;y0=t4;}

{int t1=lim(b);int t2=X[0x2daf6];x1=t1;y1=t2;}
{b=((i64)y1*x1<<9);fv=0;fz=fe=b;}

{int t1=lim(b);u32 t2=r1;int t3=lim(b);u32 t4=r5;r1=(r1-1)&0xffffff;r5=(r5-1)&0xffffff;{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;X[tox(t2)]=t1;X[toy(t4)]=t3;}
{fv=b==INT64_MIN;b=(i64)(0-(u64)b);fz=fe=b;}

{int t1=lim(b);u32 t2=r1;int t3=lim(b);u32 t4=r5;r1=(r1+n1)&0xffffff;r5=(r5+n5)&0xffffff;X[tox(t2)]=t1;X[toy(t4)]=t3;}
{int t1=lim(b);int t2=lim(b);X[tox(r1)]=t1;X[toy(r5)]=t2;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r1=r1;S.r5=r5;S.n1=n1;S.n5=n5;S.m1=m1;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r1=S.r1;r5=S.r5;n1=S.n1;n5=S.n5;m1=S.m1;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_3ba26_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r1=S.r1;u32 r5=S.r5;u32 n1=S.n1;u32 n5=S.n5;u32 m1=S.m1;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{int t1=lim(b);b=((i64)y1<<32);x1=t1;}
{{u64 q=a;fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;n1=(2)&0xffffff;}
{{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;n5=(2)&0xffffff;}
{int t1=lim(b);x0=t1;}
{b=((i64)x1*x0<<9);fv=0;fz=fe=b;}
{y1=-8388608;}
{int t1=lim(b);u32 t2=r1;int t3=lim(b);u32 t4=r5;r1=(r1-1)&0xffffff;r5=(r5-1)&0xffffff;b=0;fz=fe=0;fv=0;X[tox(t2)]=t1;X[toy(t4)]=t3;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r5;int t4=X[aty(t3)];r1=(r1-1)&0xffffff;r5=(r5-1)&0xffffff;{u64 q=((i64)y1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t2;y0=t4;}

{int t1=lim(a);int t2=X[0x2daf6];x1=t1;y1=t2;}
{a=((i64)y1*x1<<9);fv=0;fz=fe=a;}
{{i64 s=a;int n=4;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{int t1=lim(b);u32 t2=r1;int t3=lim(b);u32 t4=r5;r1=(r1-1)&0xffffff;r5=(r5-1)&0xffffff;X[tox(t2)]=t1;X[toy(t4)]=t3;}
{int t1=lim(a);u32 t2=r1;int t3=lim(a);u32 t4=r5;r1=(r1+n1)&0xffffff;r5=(r5+n5)&0xffffff;fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a;X[tox(t2)]=t1;X[toy(t4)]=t3;}

{int t1=lim(a);int t2=lim(a);X[tox(r1)]=t1;X[toy(r5)]=t2;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.r6=r6;S.n0=n0;S.n1=n1;S.m0=m0;S.m1=m1;S.m4=m4;S.m5=m5;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;r6=S.r6;n0=S.n0;n1=S.n1;m0=S.m0;m1=S.m1;m4=S.m4;m5=S.m5;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_3ba38_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 r6=S.r6;u32 n0=S.n0;u32 n1=S.n1;u32 m0=S.m0;u32 m1=S.m1;u32 m4=S.m4;u32 m5=S.m5;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc3ba52=0;

{int t1=sx(r0);r4=(t1)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x2)&0xffffff;}r5=((int)t1)&0xffffff;}
{r0=(2322)&0xffffff;}
{m0=(4)&0xffffff;}
{n0=(3)&0xffffff;}
{int t1=sx(r6);r1=(t1)&0xffffff;}
{n1=(2)&0xffffff;}
{int t1=X[0x2cac4];a=(i64)(t1)<<32;}
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}

{int t1=lim(a);r2=(t1)&0xffffff;}


;
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r0=modu(r0,-sx(1),0x4);r4=(r4+1)&0xffffff;x0=t2;y0=t4;}
{u32 t1=r4;int t2=X[aty(t1)];r4=(r4-1)&0xffffff;a=((i64)y0*x0<<9);fv=0;fz=fe=a;y0=t2;}
{u32 t1=r0;int t2=X[atx(t1)];r0=modu(r0,-sx(1),0x4);b=((i64)y0*x0<<9);fv=0;fz=fe=b;x0=t2;}
{u32 t1=r6;int t2=X[aty(t1)];r6=agu(r6,sx(1),m6);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;y0=t2;}
{u32 t1=r0;int t2=X[atx(t1)];r0=modu(r0,-sx(1),0x4);fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x0=t2;}
{u32 t1=r6;int t2=X[aty(t1)];r6=agu(r6,-sx(1),m6);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;y0=t2;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r5;int t4=X[aty(t3)];r0=modu(r0,-sx(1),0x4);r5=(r5+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r5;int t4=X[aty(t3)];r0=modu(r0,-sx(1),0x4);r5=(r5-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t2;y1=t4;}
{u32 t1=r6;int t2=X[aty(t1)];r6=agu(r6,sx(1),m6);fv=__builtin_add_overflow(a,((i64)y1*x1<<9),&a);fz=fe=a;a=rnd(a,1);fz=fe=a;y0=t2;}
lc3ba52=sx(r2)&0xffffff;if(!lc3ba52)goto L3ba5e;
L3ba54:;{int t1=lim(up(a));u32 t2=r1;int t3=lim(up(a));r1=(r1+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;X[tox(t2)]=t1;y1=t3;}
{u32 t1=r0;int t2=X[atx(t1)];r0=modu(r0,-sx(1),0x4);fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;b=rnd(b,1);fz=fe=b;x0=t2;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r6;int t4=X[aty(t3)];r0=modu(r0,-sx(1),0x4);r6=agu(r6,sx(1),m6);a=((i64)y0*x0<<9);fv=0;fz=fe=a;x1=t2;y0=t4;}
{int t1=lim(up(b));u32 t2=r1;int t3=lim(up(b));r1=(r1-1)&0xffffff;b=((i64)y0*x0<<9);fv=0;fz=fe=b;X[tox(t2)]=t1;y1=t3;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r6;int t4=X[aty(t3)];r0=modu(r0,-sx(1),0x4);r6=agu(r6,sx(1),m6);fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+n1)&0xffffff;fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;x1=t2;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r6;int t4=X[aty(t3)];r0=modu(r0,-sx(1),0x4);r6=agu(r6,-sx(1),m6);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];r0=modu(r0,-sx(n0),0x4);fv=__builtin_add_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;x1=t2;}
{u32 t1=r0;int t2=X[atx(t1)];r0=modu(r0,-sx(1),0x4);fv=__builtin_add_overflow(a,((i64)y1*x1<<9),&a);fz=fe=a;a=rnd(a,1);fz=fe=a;x0=t2;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r6;int t4=X[aty(t3)];r0=modu(r0,sx(n0),0x4);r6=agu(r6,sx(1),m6);fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x0=t2;y0=t4;} E3ba52:if(--lc3ba52>0)goto L3ba54;
L3ba5e:;{r6=agu(r6,-sx(1),m6);}
{int t1=lim(up(a));fv=__builtin_add_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;y1=t1;}
{int t1=y1;u32 t2=r1;r1=(r1+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;b=rnd(b,1);fz=fe=b;X[tox(t2)]=t1;}
{int t1=y1;u32 t2=r5;r5=(r5+1)&0xffffff;X[toy(t2)]=t1;}
{int t1=lim(up(b));u32 t2=r1;r1=(r1+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=lim(up(b));u32 t2=r5;r5=(r5-1)&0xffffff;X[toy(t2)]=t1;}
{u32 t1=r6;int t2=X[aty(t1)];r6=agu(r6,sx(1),m6);x0=t2;}
{int t1=x0;u32 t2=r4;r4=(r4+1)&0xffffff;X[toy(t2)]=t1;}
{u32 t1=r6;int t2=X[aty(t1)];r6=agu(r6,sx(1),m6);x0=t2;}
{int t1=x0;u32 t2=r4;r4=(r4-1)&0xffffff;X[toy(t2)]=t1;}
{int t1=sx(m1);m0=(t1)&0xffffff;}
;
{u32 t1=r5;{u32&r=t1;r=(r+1)&0xffffff;}r0=((int)t1)&0xffffff;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.r6=r6;S.n0=n0;S.n1=n1;S.m0=m0;S.m1=m1;S.m4=m4;S.m5=m5;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;r6=S.r6;n0=S.n0;n1=S.n1;m0=S.m0;m1=S.m1;m4=S.m4;m5=S.m5;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_3ba39_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 r6=S.r6;u32 n0=S.n0;u32 n1=S.n1;u32 m0=S.m0;u32 m1=S.m1;u32 m4=S.m4;u32 m5=S.m5;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc3ba52=0;
{int t1=sx(r0);r4=(t1)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x2)&0xffffff;}r5=((int)t1)&0xffffff;}
{r0=(2322)&0xffffff;}
{m0=(4)&0xffffff;}
{n0=(3)&0xffffff;}
{int t1=sx(r6);r1=(t1)&0xffffff;}
{n1=(2)&0xffffff;}
{int t1=X[0x2cac4];a=(i64)(t1)<<32;}
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}

{int t1=lim(a);r2=(t1)&0xffffff;}


;
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r0=modu(r0,-sx(1),0x4);r4=(r4+1)&0xffffff;x0=t2;y0=t4;}
{u32 t1=r4;int t2=X[aty(t1)];r4=(r4-1)&0xffffff;a=((i64)y0*x0<<9);fv=0;fz=fe=a;y0=t2;}
{u32 t1=r0;int t2=X[atx(t1)];r0=modu(r0,-sx(1),0x4);b=((i64)y0*x0<<9);fv=0;fz=fe=b;x0=t2;}
{u32 t1=r6;int t2=X[aty(t1)];r6=agu(r6,sx(1),m6);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;y0=t2;}
{u32 t1=r0;int t2=X[atx(t1)];r0=modu(r0,-sx(1),0x4);fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x0=t2;}
{u32 t1=r6;int t2=X[aty(t1)];r6=agu(r6,-sx(1),m6);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;y0=t2;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r5;int t4=X[aty(t3)];r0=modu(r0,-sx(1),0x4);r5=(r5+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r5;int t4=X[aty(t3)];r0=modu(r0,-sx(1),0x4);r5=(r5-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t2;y1=t4;}
{u32 t1=r6;int t2=X[aty(t1)];r6=agu(r6,sx(1),m6);fv=__builtin_add_overflow(a,((i64)y1*x1<<9),&a);fz=fe=a;a=rnd(a,1);fz=fe=a;y0=t2;}
lc3ba52=sx(r2)&0xffffff;if(!lc3ba52)goto L3ba5e;
L3ba54:;{int t1=lim(up(a));u32 t2=r1;int t3=lim(up(a));r1=(r1+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;X[tox(t2)]=t1;y1=t3;}
{u32 t1=r0;int t2=X[atx(t1)];r0=modu(r0,-sx(1),0x4);fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;b=rnd(b,1);fz=fe=b;x0=t2;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r6;int t4=X[aty(t3)];r0=modu(r0,-sx(1),0x4);r6=agu(r6,sx(1),m6);a=((i64)y0*x0<<9);fv=0;fz=fe=a;x1=t2;y0=t4;}
{int t1=lim(up(b));u32 t2=r1;int t3=lim(up(b));r1=(r1-1)&0xffffff;b=((i64)y0*x0<<9);fv=0;fz=fe=b;X[tox(t2)]=t1;y1=t3;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r6;int t4=X[aty(t3)];r0=modu(r0,-sx(1),0x4);r6=agu(r6,sx(1),m6);fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+n1)&0xffffff;fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;x1=t2;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r6;int t4=X[aty(t3)];r0=modu(r0,-sx(1),0x4);r6=agu(r6,-sx(1),m6);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];r0=modu(r0,-sx(n0),0x4);fv=__builtin_add_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;x1=t2;}
{u32 t1=r0;int t2=X[atx(t1)];r0=modu(r0,-sx(1),0x4);fv=__builtin_add_overflow(a,((i64)y1*x1<<9),&a);fz=fe=a;a=rnd(a,1);fz=fe=a;x0=t2;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r6;int t4=X[aty(t3)];r0=modu(r0,sx(n0),0x4);r6=agu(r6,sx(1),m6);fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x0=t2;y0=t4;} E3ba52:if(--lc3ba52>0)goto L3ba54;
L3ba5e:;{r6=agu(r6,-sx(1),m6);}
{int t1=lim(up(a));fv=__builtin_add_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;y1=t1;}
{int t1=y1;u32 t2=r1;r1=(r1+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;b=rnd(b,1);fz=fe=b;X[tox(t2)]=t1;}
{int t1=y1;u32 t2=r5;r5=(r5+1)&0xffffff;X[toy(t2)]=t1;}
{int t1=lim(up(b));u32 t2=r1;r1=(r1+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=lim(up(b));u32 t2=r5;r5=(r5-1)&0xffffff;X[toy(t2)]=t1;}
{u32 t1=r6;int t2=X[aty(t1)];r6=agu(r6,sx(1),m6);x0=t2;}
{int t1=x0;u32 t2=r4;r4=(r4+1)&0xffffff;X[toy(t2)]=t1;}
{u32 t1=r6;int t2=X[aty(t1)];r6=agu(r6,sx(1),m6);x0=t2;}
{int t1=x0;u32 t2=r4;r4=(r4-1)&0xffffff;X[toy(t2)]=t1;}
{int t1=sx(m1);m0=(t1)&0xffffff;}
;
{u32 t1=r5;{u32&r=t1;r=(r+1)&0xffffff;}r0=((int)t1)&0xffffff;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.r6=r6;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;r6=S.r6;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_3ba6c_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 r6=S.r6;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc3ba7e=0;
{SPILL;f_3b9d5_2(S);FILL;}
{int t1=sx(r0);r4=(t1)&0xffffff;}
{int t1=sx(r6);r1=(t1)&0xffffff;}
{int t1=sx(r6);r2=(t1)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x2)&0xffffff;}r5=((int)t1)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x4)&0xffffff;}r6=((int)t1)&0xffffff;}
{r0=(2325)&0xffffff;}
{int t1=sx(m6);m2=(t1)&0xffffff;}
{m0=(9)&0xffffff;}
{m4=(1)&0xffffff;}
{m5=(1)&0xffffff;}
{m6=(1)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];r0=modu(r0,sx(1),0x9);x0=t2;}
{u32 t1=r2;int t2=X[aty(t1)];r2=agu(r2,sx(1),m2);y1=t2;}
;
{int t1=X[0x2cac2];y0=t1;}
lc3ba7e=y0&0xffffff;if(!lc3ba7e)goto L3ba8e;
L3ba80:;{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r0=modu(r0,sx(1),0x9);r4=modu(r4,sx(1),0x1);a=((i64)x0*y1<<9);fv=0;fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r4)];r0=modu(r0,sx(1),0x9);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r5;int t4=X[aty(t3)];r0=modu(r0,sx(1),0x9);r5=modu(r5,sx(1),0x1);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r5;int t4=X[aty(t3)];r0=modu(r0,sx(1),0x9);r5=modu(r5,sx(1),0x1);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=y1;r0=modu(r0,sx(1),0x9);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,1);fz=fe=a;x0=t2;X[toy(r4)]=t3;}

{int t1=lim(up(a));y1=t1;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r5;int t4=X[aty(t3)];r0=modu(r0,sx(1),0x9);r5=modu(r5,sx(1),0x1);a=((i64)x0*y1<<9);fv=0;fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r5)];r0=modu(r0,sx(1),0x9);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r6;int t4=X[aty(t3)];r0=modu(r0,sx(1),0x9);r6=modu(r6,sx(1),0x1);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r6)];r0=modu(r0,sx(1),0x9);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=y1;r0=modu(r0,sx(1),0x9);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,1);fz=fe=a;x0=t2;X[toy(r5)]=t3;}
{u32 t1=r2;int t2=X[aty(t1)];r2=agu(r2,sx(1),m2);y1=t2;}
{int t1=lim(up(a));u32 t2=r1;int t3=lim(up(a));r1=(r1+1)&0xffffff;X[tox(t2)]=t1;X[toy(r6)]=t3;} E3ba7e:if(--lc3ba7e>0)goto L3ba80;
L3ba8e:;{r2=agu(r2,-sx(1),m2);}
{int t1=sx(r2);r6=(t1)&0xffffff;}
{int t1=sx(m2);m6=(t1)&0xffffff;}
{int t1=sx(m1);m5=(t1)&0xffffff;}
{int t1=sx(m1);m4=(t1)&0xffffff;}
{int t1=sx(m1);m0=(t1)&0xffffff;}
{int t1=sx(m1);m2=(t1)&0xffffff;}
;
{u32 t1=r5;{u32&r=t1;r=(r+1)&0xffffff;}r0=((int)t1)&0xffffff;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.r6=r6;S.n4=n4;S.n6=n6;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;r6=S.r6;n4=S.n4;n6=S.n6;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_3ba98_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 r6=S.r6;u32 n4=S.n4;u32 n6=S.n6;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc2a62b=0;int lc2a645=0;int lc2a676=0;int lc3babb=0;int lc3b9f5=0;
goto L3ba98;
L2a623:;{int t1=lim(a);y1=t1;}
{int t1=sx(r6);r1=(t1)&0xffffff;}
{a=((i64)y1*5930746<<9);fv=0;fz=fe=a;}
{int t1=X[0x2cac4];x0=t1;}
{int t1=lim(a);y1=t1;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;x1=t2;}
lc2a62b=x0&0xffffff;if(!lc2a62b)goto L2a631;
L2a62d:;{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;a=((i64)y1*x1<<9);fv=0;fz=fe=a;x1=t2;}
{b=((i64)y1*x1<<9);fv=0;fz=fe=b;}
{int t1=lim(a);u32 t2=r6;r6=agu(r6,sx(1),m6);X[toy(t2)]=t1;}
{u32 t1=r1;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r6;r1=(r1+1)&0xffffff;r6=agu(r6,sx(1),m6);x1=t2;X[toy(t4)]=t3;} E2a62b:if(--lc2a62b>0)goto L2a62d;
L2a631:;goto L3b9f2;
L2a633:;{int t1=lim(a);y1=t1;}
{a=((i64)y1*5930746<<9);fv=0;fz=fe=a;}
{u32 t1=r0;{u32&r=t1;r=(r+0x2)&0xffffff;}r1=((int)t1)&0xffffff;}
{{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;r4=(2320)&0xffffff;}
{int t1=sx(r6);r2=(t1)&0xffffff;}
{m4=(4)&0xffffff;}
{m0=(1)&0xffffff;}
{m1=(1)&0xffffff;}
{u32 t1=r2;int t2=X[atx(t1)];int t3=lim(a);r2=(r2+1)&0xffffff;x1=t2;y1=t3;}
{u32 t1=r6;{u32&r=t1;r=agu(r,-sx(1),m6);}int t2=X[aty(t1)];r6=t1;b=(i64)(t2)<<32;}
{u32 t1=r4;int t2=X[aty(t1)];r4=modu(r4,sx(1),0x4);{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;y0=t2;}


;
{int t1=X[0x2cac4];x0=t1;}
lc2a645=x0&0xffffff;if(!lc2a645)goto L2a655;
L2a647:;{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r0=modu(r0,sx(1),0x1);r4=modu(r4,sx(1),0x4);a=((i64)x1*y0<<9);fv=0;fz=fe=a;x0=t2;y0=t4;}
{int t1=X[atx(r0)];u32 t2=r4;int t3=X[aty(t2)];r4=modu(r4,sx(1),0x4);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t1;y0=t3;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r1=modu(r1,sx(1),0x1);r4=modu(r4,sx(1),0x4);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{int t1=X[atx(r1)];u32 t2=r4;int t3=X[aty(t2)];r4=modu(r4,sx(1),0x4);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t1;y0=t3;}
{int t1=x1;u32 t2=r4;int t3=X[aty(t2)];r4=modu(r4,sx(1),0x4);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,1);fz=fe=a;X[tox(r0)]=t1;y0=t3;}
{u32 t1=r2;int t2=X[atx(t1)];int t3=lim(up(b));u32 t4=r6;r2=(r2+1)&0xffffff;r6=agu(r6,sx(1),m6);x0=t2;X[toy(t4)]=t3;}
{int t1=lim(up(a));fv=__builtin_add_overflow(a,((i64)y1*x1<<9),&a);fz=fe=a;X[tox(r1)]=t1;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r0=modu(r0,sx(1),0x1);r4=modu(r4,sx(1),0x4);b=((i64)y0*x0<<9);fv=0;fz=fe=b;x1=t2;y0=t4;}
{int t1=X[atx(r0)];u32 t2=r4;int t3=X[aty(t2)];r4=modu(r4,sx(1),0x4);fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;x1=t1;y0=t3;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r1=modu(r1,sx(1),0x1);r4=modu(r4,sx(1),0x4);fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;x1=t2;y0=t4;}
{int t1=X[atx(r1)];u32 t2=r4;int t3=X[aty(t2)];r4=modu(r4,sx(1),0x4);fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;x1=t1;y0=t3;}
{int t1=x0;u32 t2=r4;int t3=X[aty(t2)];r4=modu(r4,sx(1),0x4);fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;b=rnd(b,1);fz=fe=b;X[tox(r0)]=t1;y0=t3;}
{u32 t1=r2;int t2=X[atx(t1)];int t3=lim(up(a));u32 t4=r6;r2=(r2+1)&0xffffff;r6=agu(r6,sx(1),m6);x1=t2;X[toy(t4)]=t3;}
{int t1=lim(up(b));fv=__builtin_add_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;X[tox(r1)]=t1;} E2a645:if(--lc2a645>0)goto L2a647;
L2a655:;{int t1=sx(m5);m0=(t1)&0xffffff;}
{int t1=sx(m5);m1=(t1)&0xffffff;}
{int t1=sx(m5);m4=(t1)&0xffffff;}
{int t1=lim(up(b));u32 t2=r6;r6=agu(r6,sx(1),m6);X[toy(t2)]=t1;}


;
goto L3b9f2;
L2a65e:;{{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;r5=(13)&0xffffff;}
{y0=8388607;}
{int t1=lim(a);b=a;x0=t1;}
{a=((i64)y0*x0<<9);fv=0;fz=fe=a;}
{fv=a==INT64_MIN;a=mag(a);fz=fe=a;}
{{u64 q=((i64)4194304<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}

{int t1=lim(b),t2=lim(a);X[tox(r5)]=t1;X[toy(r5)]=t2;}
{u32 t1=r0;{u32&r=t1;r=(r+0x2)&0xffffff;}r1=((int)t1)&0xffffff;}
{r4=(2320)&0xffffff;}
{m4=(4)&0xffffff;}
{m0=(1)&0xffffff;}
{m1=(1)&0xffffff;}
;
{int t1=X[atx(r5)],t2=X[aty(r5)];x1=t1;x0=t2;}
{u32 t1=r6;int t2=X[atx(t1)],t3=X[aty(t1)];r6=agu(r6,sx(1),m6);y1=t2;y0=t3;}
{a=((i64)y1*x1<<9);fv=0;fz=fe=a;}
{int t1=X[0x2cac2];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t1;}
{u32 t1=r4;int t2=X[aty(t1)];r4=modu(r4,sx(1),0x4);y0=t2;}
{int t1=lim(up(a));x1=t1;}
lc2a676=x0&0xffffff;if(!lc2a676)goto L2a683;
L2a678:;{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r0=modu(r0,sx(1),0x1);r4=modu(r4,sx(1),0x4);a=((i64)x1*y0<<9);fv=0;fz=fe=a;x0=t2;y0=t4;}
{int t1=X[atx(r0)];u32 t2=r4;int t3=X[aty(t2)];r4=modu(r4,sx(1),0x4);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t1;y0=t3;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r1=modu(r1,sx(1),0x1);r4=modu(r4,sx(1),0x4);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{int t1=X[atx(r1)];u32 t2=r4;int t3=X[aty(t2)];r4=modu(r4,sx(1),0x4);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t1;y0=t3;}
{int t1=x1;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,1);fz=fe=a;X[tox(r0)]=t1;}
{int t1=X[atx(r5)],t2=X[aty(r5)];x1=t1;x0=t2;}
{u32 t1=r6;int t2=X[atx(t1)],t3=X[aty(t1)];r6=agu(r6,-sx(1),m6);y1=t2;y0=t3;}
{int t1=lim(up(a));int t2=lim(up(a));u32 t3=r6;r6=agu(r6,sx(n6),m6);a=((i64)y1*x1<<9);fv=0;fz=fe=a;X[tox(r1)]=t1;X[toy(t3)]=t2;}
{fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;}
{u32 t1=r4;int t2=X[aty(t1)];r4=modu(r4,sx(1),0x4);y0=t2;}
{int t1=lim(up(a));x1=t1;} E2a676:if(--lc2a676>0)goto L2a678;
L2a683:;{r6=agu(r6,-sx(1),m6);}
{int t1=sx(m5);m0=(t1)&0xffffff;}
{int t1=sx(m5);m1=(t1)&0xffffff;}
{int t1=sx(m5);m4=(t1)&0xffffff;}
;
goto L3b9f2;
L3b9f2:;{r5=(16)&0xffffff;}
{int t1=X[0x2daf8];r2=(t1)&0xffffff;}
lc3b9f5=4;if(!lc3b9f5)goto L3b9fa;
L3b9f7:;{u32 t1=r5;int t2=X[atx(t1)],t3=X[aty(t1)];r5=(r5+1)&0xffffff;x1=t2;x0=t3;}
{int t1=x1;u32 t2=r2;r2=(r2+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r2;r2=(r2+1)&0xffffff;X[tox(t2)]=t1;} E3b9f5:if(--lc3b9f5>0)goto L3b9f7;
L3b9fa:;{u32 t1=r5;int t2=X[aty(t1)];r5=(r5+1)&0xffffff;x1=t2;}
{u32 t1=r5;int t2=X[aty(t1)];r5=(r5+1)&0xffffff;x0=t2;}
{int t1=x1;u32 t2=r2;r2=(r2+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r2;r2=(r2+1)&0xffffff;X[tox(t2)]=t1;}
SPILL;return;
L3ba98:;{int t1=X[0x2daf7];a=(i64)(t1)<<32;}
{{u64 q=((i64)8384512<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)==fv)goto L2a623;
{fz=fe=a;fv=0;}
if((fz!=0&&(fz<0)==fv))goto L2a633;
if((fz<0)!=fv)goto L2a65e;
{u32 t1=r0;{u32&r=t1;r=(r+0x2)&0xffffff;}r1=((int)t1)&0xffffff;}
{r4=(2322)&0xffffff;}
{m4=(4)&0xffffff;}
{n6=(2)&0xffffff;}
{n4=(3)&0xffffff;}
{int t1=sx(r6);r2=(t1)&0xffffff;}
{int t1=X[0x2cac4];a=(i64)(t1)<<32;}
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}

{int t1=lim(a);r5=(t1)&0xffffff;}


;
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r4=modu(r4,-sx(1),0x4);x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0-1)&0xffffff;a=((i64)y0*x0<<9);fv=0;fz=fe=a;x0=t2;}
{u32 t1=r4;int t2=X[aty(t1)];r4=modu(r4,-sx(1),0x4);b=((i64)y0*x0<<9);fv=0;fz=fe=b;y0=t2;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;}
{u32 t1=r4;int t2=X[aty(t1)];r4=modu(r4,-sx(1),0x4);fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;y0=t2;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r1=(r1+1)&0xffffff;r4=modu(r4,-sx(1),0x4);fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x0=t2;y0=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r1=(r1-1)&0xffffff;r4=modu(r4,-sx(1),0x4);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t2;y1=t4;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y1*x1<<9),&a);fz=fe=a;a=rnd(a,1);fz=fe=a;x0=t2;}
lc3babb=sx(r5)&0xffffff;if(!lc3babb)goto L3bac7;
L3babd:;{int t1=lim(up(a));int t2=lim(up(a));u32 t3=r6;r6=agu(r6,sx(1),m6);fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;x1=t1;X[toy(t3)]=t2;}
{u32 t1=r4;int t2=X[aty(t1)];r4=modu(r4,-sx(1),0x4);fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;b=rnd(b,1);fz=fe=b;y0=t2;}
{u32 t1=r2;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r2=(r2+1)&0xffffff;r4=modu(r4,-sx(1),0x4);a=((i64)y0*x0<<9);fv=0;fz=fe=a;x0=t2;y1=t4;}
{int t1=lim(up(b));int t2=lim(up(b));u32 t3=r6;r6=agu(r6,-sx(1),m6);b=((i64)y0*x0<<9);fv=0;fz=fe=b;x1=t1;X[toy(t3)]=t2;}
{u32 t1=r2;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r2=(r2+1)&0xffffff;r4=modu(r4,-sx(1),0x4);fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r6;int t2=X[aty(t1)];r6=agu(r6,sx(n6),m6);fv=__builtin_add_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;y1=t2;}
{u32 t1=r2;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r2=(r2-1)&0xffffff;r4=modu(r4,-sx(1),0x4);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r4;int t2=X[aty(t1)];r4=modu(r4,-sx(n4),0x4);fv=__builtin_add_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;y1=t2;}
{u32 t1=r4;int t2=X[aty(t1)];r4=modu(r4,-sx(1),0x4);fv=__builtin_add_overflow(a,((i64)y1*x1<<9),&a);fz=fe=a;a=rnd(a,1);fz=fe=a;y0=t2;}
{u32 t1=r2;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r2=(r2+1)&0xffffff;r4=modu(r4,sx(n4),0x4);fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x0=t2;y0=t4;} E3babb:if(--lc3babb>0)goto L3babd;
L3bac7:;{r2=(r2-1)&0xffffff;}
{int t1=lim(up(a));fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;x1=t1;}
{int t1=x1;u32 t2=r6;r6=agu(r6,sx(1),m6);fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;b=rnd(b,1);fz=fe=b;X[toy(t2)]=t1;}
{int t1=x1;u32 t2=r1;r1=(r1+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=lim(up(b));u32 t2=r6;r6=agu(r6,sx(1),m6);X[toy(t2)]=t1;}
{int t1=lim(up(b));u32 t2=r1;r1=(r1-1)&0xffffff;X[tox(t2)]=t1;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2+1)&0xffffff;y0=t2;}
{int t1=y0;u32 t2=r0;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2+1)&0xffffff;y0=t2;}
{int t1=y0;u32 t2=r0;r0=(r0-1)&0xffffff;X[tox(t2)]=t1;}
{int t1=sx(m5);m4=(t1)&0xffffff;}
;
goto L3b9f2;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.r6=r6;S.n4=n4;S.n6=n6;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;r6=S.r6;n4=S.n4;n6=S.n6;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_3ba9e_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 r6=S.r6;u32 n4=S.n4;u32 n6=S.n6;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc2a645=0;int lc2a676=0;int lc3babb=0;int lc3b9f5=0;
goto L3ba9e;
L2a633:;{int t1=lim(a);y1=t1;}
{a=((i64)y1*5930746<<9);fv=0;fz=fe=a;}
{u32 t1=r0;{u32&r=t1;r=(r+0x2)&0xffffff;}r1=((int)t1)&0xffffff;}
{{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;r4=(2320)&0xffffff;}
{int t1=sx(r6);r2=(t1)&0xffffff;}
{m4=(4)&0xffffff;}
{m0=(1)&0xffffff;}
{m1=(1)&0xffffff;}
{u32 t1=r2;int t2=X[atx(t1)];int t3=lim(a);r2=(r2+1)&0xffffff;x1=t2;y1=t3;}
{u32 t1=r6;{u32&r=t1;r=agu(r,-sx(1),m6);}int t2=X[aty(t1)];r6=t1;b=(i64)(t2)<<32;}
{u32 t1=r4;int t2=X[aty(t1)];r4=modu(r4,sx(1),0x4);{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;y0=t2;}


;
{int t1=X[0x2cac4];x0=t1;}
lc2a645=x0&0xffffff;if(!lc2a645)goto L2a655;
L2a647:;{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r0=modu(r0,sx(1),0x1);r4=modu(r4,sx(1),0x4);a=((i64)x1*y0<<9);fv=0;fz=fe=a;x0=t2;y0=t4;}
{int t1=X[atx(r0)];u32 t2=r4;int t3=X[aty(t2)];r4=modu(r4,sx(1),0x4);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t1;y0=t3;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r1=modu(r1,sx(1),0x1);r4=modu(r4,sx(1),0x4);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{int t1=X[atx(r1)];u32 t2=r4;int t3=X[aty(t2)];r4=modu(r4,sx(1),0x4);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t1;y0=t3;}
{int t1=x1;u32 t2=r4;int t3=X[aty(t2)];r4=modu(r4,sx(1),0x4);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,1);fz=fe=a;X[tox(r0)]=t1;y0=t3;}
{u32 t1=r2;int t2=X[atx(t1)];int t3=lim(up(b));u32 t4=r6;r2=(r2+1)&0xffffff;r6=agu(r6,sx(1),m6);x0=t2;X[toy(t4)]=t3;}
{int t1=lim(up(a));fv=__builtin_add_overflow(a,((i64)y1*x1<<9),&a);fz=fe=a;X[tox(r1)]=t1;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r0=modu(r0,sx(1),0x1);r4=modu(r4,sx(1),0x4);b=((i64)y0*x0<<9);fv=0;fz=fe=b;x1=t2;y0=t4;}
{int t1=X[atx(r0)];u32 t2=r4;int t3=X[aty(t2)];r4=modu(r4,sx(1),0x4);fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;x1=t1;y0=t3;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r1=modu(r1,sx(1),0x1);r4=modu(r4,sx(1),0x4);fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;x1=t2;y0=t4;}
{int t1=X[atx(r1)];u32 t2=r4;int t3=X[aty(t2)];r4=modu(r4,sx(1),0x4);fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;x1=t1;y0=t3;}
{int t1=x0;u32 t2=r4;int t3=X[aty(t2)];r4=modu(r4,sx(1),0x4);fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;b=rnd(b,1);fz=fe=b;X[tox(r0)]=t1;y0=t3;}
{u32 t1=r2;int t2=X[atx(t1)];int t3=lim(up(a));u32 t4=r6;r2=(r2+1)&0xffffff;r6=agu(r6,sx(1),m6);x1=t2;X[toy(t4)]=t3;}
{int t1=lim(up(b));fv=__builtin_add_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;X[tox(r1)]=t1;} E2a645:if(--lc2a645>0)goto L2a647;
L2a655:;{int t1=sx(m5);m0=(t1)&0xffffff;}
{int t1=sx(m5);m1=(t1)&0xffffff;}
{int t1=sx(m5);m4=(t1)&0xffffff;}
{int t1=lim(up(b));u32 t2=r6;r6=agu(r6,sx(1),m6);X[toy(t2)]=t1;}


;
goto L3b9f2;
L2a65e:;{{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;r5=(13)&0xffffff;}
{y0=8388607;}
{int t1=lim(a);b=a;x0=t1;}
{a=((i64)y0*x0<<9);fv=0;fz=fe=a;}
{fv=a==INT64_MIN;a=mag(a);fz=fe=a;}
{{u64 q=((i64)4194304<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}

{int t1=lim(b),t2=lim(a);X[tox(r5)]=t1;X[toy(r5)]=t2;}
{u32 t1=r0;{u32&r=t1;r=(r+0x2)&0xffffff;}r1=((int)t1)&0xffffff;}
{r4=(2320)&0xffffff;}
{m4=(4)&0xffffff;}
{m0=(1)&0xffffff;}
{m1=(1)&0xffffff;}
;
{int t1=X[atx(r5)],t2=X[aty(r5)];x1=t1;x0=t2;}
{u32 t1=r6;int t2=X[atx(t1)],t3=X[aty(t1)];r6=agu(r6,sx(1),m6);y1=t2;y0=t3;}
{a=((i64)y1*x1<<9);fv=0;fz=fe=a;}
{int t1=X[0x2cac2];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t1;}
{u32 t1=r4;int t2=X[aty(t1)];r4=modu(r4,sx(1),0x4);y0=t2;}
{int t1=lim(up(a));x1=t1;}
lc2a676=x0&0xffffff;if(!lc2a676)goto L2a683;
L2a678:;{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r0=modu(r0,sx(1),0x1);r4=modu(r4,sx(1),0x4);a=((i64)x1*y0<<9);fv=0;fz=fe=a;x0=t2;y0=t4;}
{int t1=X[atx(r0)];u32 t2=r4;int t3=X[aty(t2)];r4=modu(r4,sx(1),0x4);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t1;y0=t3;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r1=modu(r1,sx(1),0x1);r4=modu(r4,sx(1),0x4);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{int t1=X[atx(r1)];u32 t2=r4;int t3=X[aty(t2)];r4=modu(r4,sx(1),0x4);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t1;y0=t3;}
{int t1=x1;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,1);fz=fe=a;X[tox(r0)]=t1;}
{int t1=X[atx(r5)],t2=X[aty(r5)];x1=t1;x0=t2;}
{u32 t1=r6;int t2=X[atx(t1)],t3=X[aty(t1)];r6=agu(r6,-sx(1),m6);y1=t2;y0=t3;}
{int t1=lim(up(a));int t2=lim(up(a));u32 t3=r6;r6=agu(r6,sx(n6),m6);a=((i64)y1*x1<<9);fv=0;fz=fe=a;X[tox(r1)]=t1;X[toy(t3)]=t2;}
{fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;}
{u32 t1=r4;int t2=X[aty(t1)];r4=modu(r4,sx(1),0x4);y0=t2;}
{int t1=lim(up(a));x1=t1;} E2a676:if(--lc2a676>0)goto L2a678;
L2a683:;{r6=agu(r6,-sx(1),m6);}
{int t1=sx(m5);m0=(t1)&0xffffff;}
{int t1=sx(m5);m1=(t1)&0xffffff;}
{int t1=sx(m5);m4=(t1)&0xffffff;}
;
goto L3b9f2;
L3b9f2:;{r5=(16)&0xffffff;}
{int t1=X[0x2daf8];r2=(t1)&0xffffff;}
lc3b9f5=4;if(!lc3b9f5)goto L3b9fa;
L3b9f7:;{u32 t1=r5;int t2=X[atx(t1)],t3=X[aty(t1)];r5=(r5+1)&0xffffff;x1=t2;x0=t3;}
{int t1=x1;u32 t2=r2;r2=(r2+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r2;r2=(r2+1)&0xffffff;X[tox(t2)]=t1;} E3b9f5:if(--lc3b9f5>0)goto L3b9f7;
L3b9fa:;{u32 t1=r5;int t2=X[aty(t1)];r5=(r5+1)&0xffffff;x1=t2;}
{u32 t1=r5;int t2=X[aty(t1)];r5=(r5+1)&0xffffff;x0=t2;}
{int t1=x1;u32 t2=r2;r2=(r2+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r2;r2=(r2+1)&0xffffff;X[tox(t2)]=t1;}
SPILL;return;
L3ba9e:;{fz=fe=a;fv=0;}
if((fz!=0&&(fz<0)==fv))goto L2a633;
if((fz<0)!=fv)goto L2a65e;
{u32 t1=r0;{u32&r=t1;r=(r+0x2)&0xffffff;}r1=((int)t1)&0xffffff;}
{r4=(2322)&0xffffff;}
{m4=(4)&0xffffff;}
{n6=(2)&0xffffff;}
{n4=(3)&0xffffff;}
{int t1=sx(r6);r2=(t1)&0xffffff;}
{int t1=X[0x2cac4];a=(i64)(t1)<<32;}
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}

{int t1=lim(a);r5=(t1)&0xffffff;}


;
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r4=modu(r4,-sx(1),0x4);x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0-1)&0xffffff;a=((i64)y0*x0<<9);fv=0;fz=fe=a;x0=t2;}
{u32 t1=r4;int t2=X[aty(t1)];r4=modu(r4,-sx(1),0x4);b=((i64)y0*x0<<9);fv=0;fz=fe=b;y0=t2;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;}
{u32 t1=r4;int t2=X[aty(t1)];r4=modu(r4,-sx(1),0x4);fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;y0=t2;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r1=(r1+1)&0xffffff;r4=modu(r4,-sx(1),0x4);fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x0=t2;y0=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r1=(r1-1)&0xffffff;r4=modu(r4,-sx(1),0x4);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t2;y1=t4;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y1*x1<<9),&a);fz=fe=a;a=rnd(a,1);fz=fe=a;x0=t2;}
lc3babb=sx(r5)&0xffffff;if(!lc3babb)goto L3bac7;
L3babd:;{int t1=lim(up(a));int t2=lim(up(a));u32 t3=r6;r6=agu(r6,sx(1),m6);fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;x1=t1;X[toy(t3)]=t2;}
{u32 t1=r4;int t2=X[aty(t1)];r4=modu(r4,-sx(1),0x4);fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;b=rnd(b,1);fz=fe=b;y0=t2;}
{u32 t1=r2;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r2=(r2+1)&0xffffff;r4=modu(r4,-sx(1),0x4);a=((i64)y0*x0<<9);fv=0;fz=fe=a;x0=t2;y1=t4;}
{int t1=lim(up(b));int t2=lim(up(b));u32 t3=r6;r6=agu(r6,-sx(1),m6);b=((i64)y0*x0<<9);fv=0;fz=fe=b;x1=t1;X[toy(t3)]=t2;}
{u32 t1=r2;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r2=(r2+1)&0xffffff;r4=modu(r4,-sx(1),0x4);fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r6;int t2=X[aty(t1)];r6=agu(r6,sx(n6),m6);fv=__builtin_add_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;y1=t2;}
{u32 t1=r2;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r2=(r2-1)&0xffffff;r4=modu(r4,-sx(1),0x4);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r4;int t2=X[aty(t1)];r4=modu(r4,-sx(n4),0x4);fv=__builtin_add_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;y1=t2;}
{u32 t1=r4;int t2=X[aty(t1)];r4=modu(r4,-sx(1),0x4);fv=__builtin_add_overflow(a,((i64)y1*x1<<9),&a);fz=fe=a;a=rnd(a,1);fz=fe=a;y0=t2;}
{u32 t1=r2;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r2=(r2+1)&0xffffff;r4=modu(r4,sx(n4),0x4);fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x0=t2;y0=t4;} E3babb:if(--lc3babb>0)goto L3babd;
L3bac7:;{r2=(r2-1)&0xffffff;}
{int t1=lim(up(a));fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;x1=t1;}
{int t1=x1;u32 t2=r6;r6=agu(r6,sx(1),m6);fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;b=rnd(b,1);fz=fe=b;X[toy(t2)]=t1;}
{int t1=x1;u32 t2=r1;r1=(r1+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=lim(up(b));u32 t2=r6;r6=agu(r6,sx(1),m6);X[toy(t2)]=t1;}
{int t1=lim(up(b));u32 t2=r1;r1=(r1-1)&0xffffff;X[tox(t2)]=t1;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2+1)&0xffffff;y0=t2;}
{int t1=y0;u32 t2=r0;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2+1)&0xffffff;y0=t2;}
{int t1=y0;u32 t2=r0;r0=(r0-1)&0xffffff;X[tox(t2)]=t1;}
{int t1=sx(m5);m4=(t1)&0xffffff;}
;
goto L3b9f2;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.r6=r6;S.n4=n4;S.n6=n6;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;r6=S.r6;n4=S.n4;n6=S.n6;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_3baa1_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 r6=S.r6;u32 n4=S.n4;u32 n6=S.n6;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc2a676=0;int lc3babb=0;int lc3b9f5=0;
goto L3baa1;
L2a65e:;{{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;r5=(13)&0xffffff;}
{y0=8388607;}
{int t1=lim(a);b=a;x0=t1;}
{a=((i64)y0*x0<<9);fv=0;fz=fe=a;}
{fv=a==INT64_MIN;a=mag(a);fz=fe=a;}
{{u64 q=((i64)4194304<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}

{int t1=lim(b),t2=lim(a);X[tox(r5)]=t1;X[toy(r5)]=t2;}
{u32 t1=r0;{u32&r=t1;r=(r+0x2)&0xffffff;}r1=((int)t1)&0xffffff;}
{r4=(2320)&0xffffff;}
{m4=(4)&0xffffff;}
{m0=(1)&0xffffff;}
{m1=(1)&0xffffff;}
;
{int t1=X[atx(r5)],t2=X[aty(r5)];x1=t1;x0=t2;}
{u32 t1=r6;int t2=X[atx(t1)],t3=X[aty(t1)];r6=agu(r6,sx(1),m6);y1=t2;y0=t3;}
{a=((i64)y1*x1<<9);fv=0;fz=fe=a;}
{int t1=X[0x2cac2];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t1;}
{u32 t1=r4;int t2=X[aty(t1)];r4=modu(r4,sx(1),0x4);y0=t2;}
{int t1=lim(up(a));x1=t1;}
lc2a676=x0&0xffffff;if(!lc2a676)goto L2a683;
L2a678:;{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r0=modu(r0,sx(1),0x1);r4=modu(r4,sx(1),0x4);a=((i64)x1*y0<<9);fv=0;fz=fe=a;x0=t2;y0=t4;}
{int t1=X[atx(r0)];u32 t2=r4;int t3=X[aty(t2)];r4=modu(r4,sx(1),0x4);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t1;y0=t3;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r1=modu(r1,sx(1),0x1);r4=modu(r4,sx(1),0x4);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{int t1=X[atx(r1)];u32 t2=r4;int t3=X[aty(t2)];r4=modu(r4,sx(1),0x4);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t1;y0=t3;}
{int t1=x1;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,1);fz=fe=a;X[tox(r0)]=t1;}
{int t1=X[atx(r5)],t2=X[aty(r5)];x1=t1;x0=t2;}
{u32 t1=r6;int t2=X[atx(t1)],t3=X[aty(t1)];r6=agu(r6,-sx(1),m6);y1=t2;y0=t3;}
{int t1=lim(up(a));int t2=lim(up(a));u32 t3=r6;r6=agu(r6,sx(n6),m6);a=((i64)y1*x1<<9);fv=0;fz=fe=a;X[tox(r1)]=t1;X[toy(t3)]=t2;}
{fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;}
{u32 t1=r4;int t2=X[aty(t1)];r4=modu(r4,sx(1),0x4);y0=t2;}
{int t1=lim(up(a));x1=t1;} E2a676:if(--lc2a676>0)goto L2a678;
L2a683:;{r6=agu(r6,-sx(1),m6);}
{int t1=sx(m5);m0=(t1)&0xffffff;}
{int t1=sx(m5);m1=(t1)&0xffffff;}
{int t1=sx(m5);m4=(t1)&0xffffff;}
;
goto L3b9f2;
L3b9f2:;{r5=(16)&0xffffff;}
{int t1=X[0x2daf8];r2=(t1)&0xffffff;}
lc3b9f5=4;if(!lc3b9f5)goto L3b9fa;
L3b9f7:;{u32 t1=r5;int t2=X[atx(t1)],t3=X[aty(t1)];r5=(r5+1)&0xffffff;x1=t2;x0=t3;}
{int t1=x1;u32 t2=r2;r2=(r2+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r2;r2=(r2+1)&0xffffff;X[tox(t2)]=t1;} E3b9f5:if(--lc3b9f5>0)goto L3b9f7;
L3b9fa:;{u32 t1=r5;int t2=X[aty(t1)];r5=(r5+1)&0xffffff;x1=t2;}
{u32 t1=r5;int t2=X[aty(t1)];r5=(r5+1)&0xffffff;x0=t2;}
{int t1=x1;u32 t2=r2;r2=(r2+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r2;r2=(r2+1)&0xffffff;X[tox(t2)]=t1;}
SPILL;return;
L3baa1:;if((fz<0)!=fv)goto L2a65e;
{u32 t1=r0;{u32&r=t1;r=(r+0x2)&0xffffff;}r1=((int)t1)&0xffffff;}
{r4=(2322)&0xffffff;}
{m4=(4)&0xffffff;}
{n6=(2)&0xffffff;}
{n4=(3)&0xffffff;}
{int t1=sx(r6);r2=(t1)&0xffffff;}
{int t1=X[0x2cac4];a=(i64)(t1)<<32;}
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}

{int t1=lim(a);r5=(t1)&0xffffff;}


;
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r4=modu(r4,-sx(1),0x4);x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0-1)&0xffffff;a=((i64)y0*x0<<9);fv=0;fz=fe=a;x0=t2;}
{u32 t1=r4;int t2=X[aty(t1)];r4=modu(r4,-sx(1),0x4);b=((i64)y0*x0<<9);fv=0;fz=fe=b;y0=t2;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;}
{u32 t1=r4;int t2=X[aty(t1)];r4=modu(r4,-sx(1),0x4);fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;y0=t2;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r1=(r1+1)&0xffffff;r4=modu(r4,-sx(1),0x4);fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x0=t2;y0=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r1=(r1-1)&0xffffff;r4=modu(r4,-sx(1),0x4);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t2;y1=t4;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y1*x1<<9),&a);fz=fe=a;a=rnd(a,1);fz=fe=a;x0=t2;}
lc3babb=sx(r5)&0xffffff;if(!lc3babb)goto L3bac7;
L3babd:;{int t1=lim(up(a));int t2=lim(up(a));u32 t3=r6;r6=agu(r6,sx(1),m6);fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;x1=t1;X[toy(t3)]=t2;}
{u32 t1=r4;int t2=X[aty(t1)];r4=modu(r4,-sx(1),0x4);fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;b=rnd(b,1);fz=fe=b;y0=t2;}
{u32 t1=r2;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r2=(r2+1)&0xffffff;r4=modu(r4,-sx(1),0x4);a=((i64)y0*x0<<9);fv=0;fz=fe=a;x0=t2;y1=t4;}
{int t1=lim(up(b));int t2=lim(up(b));u32 t3=r6;r6=agu(r6,-sx(1),m6);b=((i64)y0*x0<<9);fv=0;fz=fe=b;x1=t1;X[toy(t3)]=t2;}
{u32 t1=r2;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r2=(r2+1)&0xffffff;r4=modu(r4,-sx(1),0x4);fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r6;int t2=X[aty(t1)];r6=agu(r6,sx(n6),m6);fv=__builtin_add_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;y1=t2;}
{u32 t1=r2;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r2=(r2-1)&0xffffff;r4=modu(r4,-sx(1),0x4);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r4;int t2=X[aty(t1)];r4=modu(r4,-sx(n4),0x4);fv=__builtin_add_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;y1=t2;}
{u32 t1=r4;int t2=X[aty(t1)];r4=modu(r4,-sx(1),0x4);fv=__builtin_add_overflow(a,((i64)y1*x1<<9),&a);fz=fe=a;a=rnd(a,1);fz=fe=a;y0=t2;}
{u32 t1=r2;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r2=(r2+1)&0xffffff;r4=modu(r4,sx(n4),0x4);fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x0=t2;y0=t4;} E3babb:if(--lc3babb>0)goto L3babd;
L3bac7:;{r2=(r2-1)&0xffffff;}
{int t1=lim(up(a));fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;x1=t1;}
{int t1=x1;u32 t2=r6;r6=agu(r6,sx(1),m6);fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;b=rnd(b,1);fz=fe=b;X[toy(t2)]=t1;}
{int t1=x1;u32 t2=r1;r1=(r1+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=lim(up(b));u32 t2=r6;r6=agu(r6,sx(1),m6);X[toy(t2)]=t1;}
{int t1=lim(up(b));u32 t2=r1;r1=(r1-1)&0xffffff;X[tox(t2)]=t1;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2+1)&0xffffff;y0=t2;}
{int t1=y0;u32 t2=r0;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2+1)&0xffffff;y0=t2;}
{int t1=y0;u32 t2=r0;r0=(r0-1)&0xffffff;X[tox(t2)]=t1;}
{int t1=sx(m5);m4=(t1)&0xffffff;}
;
goto L3b9f2;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.r6=r6;S.n4=n4;S.n6=n6;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;r6=S.r6;n4=S.n4;n6=S.n6;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_3baa3_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 r6=S.r6;u32 n4=S.n4;u32 n6=S.n6;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc3babb=0;int lc3b9f5=0;
goto L3baa3;
L3b9f2:;{r5=(16)&0xffffff;}
{int t1=X[0x2daf8];r2=(t1)&0xffffff;}
lc3b9f5=4;if(!lc3b9f5)goto L3b9fa;
L3b9f7:;{u32 t1=r5;int t2=X[atx(t1)],t3=X[aty(t1)];r5=(r5+1)&0xffffff;x1=t2;x0=t3;}
{int t1=x1;u32 t2=r2;r2=(r2+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r2;r2=(r2+1)&0xffffff;X[tox(t2)]=t1;} E3b9f5:if(--lc3b9f5>0)goto L3b9f7;
L3b9fa:;{u32 t1=r5;int t2=X[aty(t1)];r5=(r5+1)&0xffffff;x1=t2;}
{u32 t1=r5;int t2=X[aty(t1)];r5=(r5+1)&0xffffff;x0=t2;}
{int t1=x1;u32 t2=r2;r2=(r2+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r2;r2=(r2+1)&0xffffff;X[tox(t2)]=t1;}
SPILL;return;
L3baa3:;{u32 t1=r0;{u32&r=t1;r=(r+0x2)&0xffffff;}r1=((int)t1)&0xffffff;}
{r4=(2322)&0xffffff;}
{m4=(4)&0xffffff;}
{n6=(2)&0xffffff;}
{n4=(3)&0xffffff;}
{int t1=sx(r6);r2=(t1)&0xffffff;}
{int t1=X[0x2cac4];a=(i64)(t1)<<32;}
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}

{int t1=lim(a);r5=(t1)&0xffffff;}


;
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r4=modu(r4,-sx(1),0x4);x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0-1)&0xffffff;a=((i64)y0*x0<<9);fv=0;fz=fe=a;x0=t2;}
{u32 t1=r4;int t2=X[aty(t1)];r4=modu(r4,-sx(1),0x4);b=((i64)y0*x0<<9);fv=0;fz=fe=b;y0=t2;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;}
{u32 t1=r4;int t2=X[aty(t1)];r4=modu(r4,-sx(1),0x4);fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;y0=t2;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r1=(r1+1)&0xffffff;r4=modu(r4,-sx(1),0x4);fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x0=t2;y0=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r1=(r1-1)&0xffffff;r4=modu(r4,-sx(1),0x4);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t2;y1=t4;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y1*x1<<9),&a);fz=fe=a;a=rnd(a,1);fz=fe=a;x0=t2;}
lc3babb=sx(r5)&0xffffff;if(!lc3babb)goto L3bac7;
L3babd:;{int t1=lim(up(a));int t2=lim(up(a));u32 t3=r6;r6=agu(r6,sx(1),m6);fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;x1=t1;X[toy(t3)]=t2;}
{u32 t1=r4;int t2=X[aty(t1)];r4=modu(r4,-sx(1),0x4);fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;b=rnd(b,1);fz=fe=b;y0=t2;}
{u32 t1=r2;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r2=(r2+1)&0xffffff;r4=modu(r4,-sx(1),0x4);a=((i64)y0*x0<<9);fv=0;fz=fe=a;x0=t2;y1=t4;}
{int t1=lim(up(b));int t2=lim(up(b));u32 t3=r6;r6=agu(r6,-sx(1),m6);b=((i64)y0*x0<<9);fv=0;fz=fe=b;x1=t1;X[toy(t3)]=t2;}
{u32 t1=r2;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r2=(r2+1)&0xffffff;r4=modu(r4,-sx(1),0x4);fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r6;int t2=X[aty(t1)];r6=agu(r6,sx(n6),m6);fv=__builtin_add_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;y1=t2;}
{u32 t1=r2;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r2=(r2-1)&0xffffff;r4=modu(r4,-sx(1),0x4);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r4;int t2=X[aty(t1)];r4=modu(r4,-sx(n4),0x4);fv=__builtin_add_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;y1=t2;}
{u32 t1=r4;int t2=X[aty(t1)];r4=modu(r4,-sx(1),0x4);fv=__builtin_add_overflow(a,((i64)y1*x1<<9),&a);fz=fe=a;a=rnd(a,1);fz=fe=a;y0=t2;}
{u32 t1=r2;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r2=(r2+1)&0xffffff;r4=modu(r4,sx(n4),0x4);fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x0=t2;y0=t4;} E3babb:if(--lc3babb>0)goto L3babd;
L3bac7:;{r2=(r2-1)&0xffffff;}
{int t1=lim(up(a));fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;x1=t1;}
{int t1=x1;u32 t2=r6;r6=agu(r6,sx(1),m6);fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;b=rnd(b,1);fz=fe=b;X[toy(t2)]=t1;}
{int t1=x1;u32 t2=r1;r1=(r1+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=lim(up(b));u32 t2=r6;r6=agu(r6,sx(1),m6);X[toy(t2)]=t1;}
{int t1=lim(up(b));u32 t2=r1;r1=(r1-1)&0xffffff;X[tox(t2)]=t1;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2+1)&0xffffff;y0=t2;}
{int t1=y0;u32 t2=r0;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2+1)&0xffffff;y0=t2;}
{int t1=y0;u32 t2=r0;r0=(r0-1)&0xffffff;X[tox(t2)]=t1;}
{int t1=sx(m5);m4=(t1)&0xffffff;}
;
goto L3b9f2;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.r6=r6;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;r6=S.r6;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_3bad4_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 r6=S.r6;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc3bae4=0;int lc3b9f5=0;
goto L3bad4;
L3b9f2:;{r5=(16)&0xffffff;}
{int t1=X[0x2daf8];r2=(t1)&0xffffff;}
lc3b9f5=4;if(!lc3b9f5)goto L3b9fa;
L3b9f7:;{u32 t1=r5;int t2=X[atx(t1)],t3=X[aty(t1)];r5=(r5+1)&0xffffff;x1=t2;x0=t3;}
{int t1=x1;u32 t2=r2;r2=(r2+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r2;r2=(r2+1)&0xffffff;X[tox(t2)]=t1;} E3b9f5:if(--lc3b9f5>0)goto L3b9f7;
L3b9fa:;{u32 t1=r5;int t2=X[aty(t1)];r5=(r5+1)&0xffffff;x1=t2;}
{u32 t1=r5;int t2=X[aty(t1)];r5=(r5+1)&0xffffff;x0=t2;}
{int t1=x1;u32 t2=r2;r2=(r2+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r2;r2=(r2+1)&0xffffff;X[tox(t2)]=t1;}
SPILL;return;
L3bad4:;{u32 t1=r0;{u32&r=t1;r=(r+0x2)&0xffffff;}r1=((int)t1)&0xffffff;}
{r4=(2320)&0xffffff;}
{int t1=sx(r6);r2=(t1)&0xffffff;}
{int t1=sx(r6);r5=(t1)&0xffffff;}
{m4=(4)&0xffffff;}
{m0=(1)&0xffffff;}
{m1=(1)&0xffffff;}
{u32 t1=r5;{u32&r=t1;r=(r-1)&0xffffff;}int t2=X[aty(t1)];r5=t1;b=(i64)(t2)<<32;}
{u32 t1=r4;int t2=X[aty(t1)];r4=modu(r4,sx(1),0x4);{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;y0=t2;}
{u32 t1=r6;int t2=X[aty(t1)];r6=agu(r6,sx(1),m6);x1=t2;}
{int t1=X[0x2daf7];y1=t1;}
;
{int t1=X[0x2cac4];x0=t1;}
lc3bae4=x0&0xffffff;if(!lc3bae4)goto L3baf6;
L3bae6:;{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r0=modu(r0,sx(1),0x1);r4=modu(r4,sx(1),0x4);a=((i64)x1*y0<<9);fv=0;fz=fe=a;x0=t2;y0=t4;}
{int t1=X[atx(r0)];u32 t2=r4;int t3=X[aty(t2)];r4=modu(r4,sx(1),0x4);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t1;y0=t3;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r1=modu(r1,sx(1),0x1);r4=modu(r4,sx(1),0x4);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{int t1=X[atx(r1)];u32 t2=r4;int t3=X[aty(t2)];r4=modu(r4,sx(1),0x4);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t1;y0=t3;}
{int t1=x1;u32 t2=r4;int t3=X[aty(t2)];r4=modu(r4,sx(1),0x4);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,1);fz=fe=a;X[tox(r0)]=t1;y0=t3;}
{u32 t1=r2;int t2=X[atx(t1)];int t3=lim(up(b));u32 t4=r5;r2=(r2+1)&0xffffff;r5=(r5+1)&0xffffff;x0=t2;X[toy(t4)]=t3;}
{int t1=lim(up(a));fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;X[tox(r1)]=t1;}
{u32 t1=r6;int t2=X[aty(t1)];r6=agu(r6,sx(1),m6);x1=t2;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r0=modu(r0,sx(1),0x1);r4=modu(r4,sx(1),0x4);b=((i64)x1*y0<<9);fv=0;fz=fe=b;x0=t2;y0=t4;}
{int t1=X[atx(r0)];u32 t2=r4;int t3=X[aty(t2)];r4=modu(r4,sx(1),0x4);fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x0=t1;y0=t3;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r1=modu(r1,sx(1),0x1);r4=modu(r4,sx(1),0x4);fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x0=t2;y0=t4;}
{int t1=X[atx(r1)];u32 t2=r4;int t3=X[aty(t2)];r4=modu(r4,sx(1),0x4);fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x0=t1;y0=t3;}
{int t1=x1;u32 t2=r4;int t3=X[aty(t2)];r4=modu(r4,sx(1),0x4);fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;b=rnd(b,1);fz=fe=b;X[tox(r0)]=t1;y0=t3;}
{u32 t1=r2;int t2=X[atx(t1)];int t3=lim(up(a));u32 t4=r5;r2=(r2+1)&0xffffff;r5=(r5+1)&0xffffff;x0=t2;X[toy(t4)]=t3;}
{int t1=lim(up(b));fv=__builtin_add_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;X[tox(r1)]=t1;}
{u32 t1=r6;int t2=X[aty(t1)];r6=agu(r6,sx(1),m6);x1=t2;} E3bae4:if(--lc3bae4>0)goto L3bae6;
L3baf6:;{int t1=sx(m5);m0=(t1)&0xffffff;}
{int t1=sx(m5);m1=(t1)&0xffffff;}
{int t1=sx(m5);m4=(t1)&0xffffff;}
{r6=agu(r6,-sx(1),m6);}
{int t1=lim(up(b));u32 t2=r5;r5=(r5+1)&0xffffff;X[toy(t2)]=t1;}


;
goto L3b9f2;
}
#undef SPILL
#undef FILL
}
