// SPDX-License-Identifier: GPL-3.0-or-later
// The Virus C's own synthesis program, translated from its DSP56362 code by ~/tools/virus_re/gen/gen.py. Never edited by hand.
#include "vault_virus_core.hpp"
namespace virus {
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r6=r6;S.n0=n0;S.n1=n1;S.n2=n2;S.n4=n4;S.n5=n5;S.n6=n6;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r6=S.r6;n0=S.n0;n1=S.n1;n2=S.n2;n4=S.n4;n5=S.n5;n6=S.n6;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_800_1(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r6=S.r6;u32 n0=S.n0;u32 n1=S.n1;u32 n2=S.n2;u32 n4=S.n4;u32 n5=S.n5;u32 n6=S.n6;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc2983e=0;int lca71=0;int lca75=0;int lc29de3=0;int lc29e06=0;int lc29e3d=0;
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
{S.ret=0x92a;SPILL;S.call(r2,1);if(S.skip){S.skip=0;return;}FILL;}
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
if(fz==0){SPILL;f_293ad_1(S);FILL;}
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
{S.ret=0xa5f;SPILL;S.call(r2,1);if(S.skip){S.skip=0;return;}FILL;}
{int t1=X[0x2ce22];r2=(t1)&0xffffff;}
goto L29dee;
La63:;{S.ret=0xa64;SPILL;S.call(r2,1);if(S.skip){S.skip=0;return;}FILL;}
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

{int t1=lim(a);u32 t2=r0;int t3=lim(a);u32 t4=r6;r0=(r0+1)&0xffffff;r6=modu(r6,sx(1),0x7f);X[tox(t2)]=t1;X[toy(t4)]=t3;} E2983e:if(--lc2983e>0)goto L29840;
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
{u32 t1=r6;{u32&r=t1;r=modu(r,sx(0x1),0x7f);}r2=((int)t1)&0xffffff;}
{int t1=sx(n6);n2=(t1)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x29)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=X[aty(r6)];y0=t1;}
{a=((i64)y0<<32);}
{fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;}
{int t1=X[aty(r2)];fv=__builtin_add_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;x0=t1;}
{int t1=x0;b=(i64)(t1)<<32;}
{int t1=lim(a);u32 t2=r6;r6=modu(r6,sx(n6),0x7f);fv=__builtin_sub_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;X[toy(t2)]=t1;}
{int t1=X[aty(r6)];fv=__builtin_add_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;y0=t1;}
{a=((i64)y0<<32);}
lc29de3=63;if(!lc29de3)goto L29deb;
L29de5:;{int t1=lim(b);u32 t2=r2;r2=(r2+n2)&0xffffff;fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;X[toy(t2)]=t1;}
{int t1=X[aty(r2)];fv=__builtin_add_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;x0=t1;}
{int t1=x0;b=(i64)(t1)<<32;}
{int t1=lim(a);u32 t2=r6;r6=modu(r6,sx(n6),0x7f);fv=__builtin_sub_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;X[toy(t2)]=t1;}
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
{int t1=X[atx(r3)];int t2=lim(a);u32 t3=r6;r6=modu(r6,sx(1),0x7f);a=(i64)(t1)<<32;X[toy(t3)]=t2;} E29e06:if(--lc29e06>0)goto L29e08;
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
{int t1=X[atx(r3)];int t2=lim(a);u32 t3=r6;r6=modu(r6,sx(1),0x7f);a=(i64)(t1)<<32;X[toy(t3)]=t2;} E29e3d:if(--lc29e3d>0)goto L29e3f;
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


{S.ret=0x29e80;SPILL;S.call(r2,1);if(S.skip){S.skip=0;return;}FILL;}
{int t1=X[0x2ce22];r2=(t1)&0xffffff;}
{r5=(r5+n5)&0xffffff;}
{r0=(r0+n0)&0xffffff;}
{r1=(r1+n1)&0xffffff;}
{r1=(r1+1)&0xffffff;}
{S.ret=0x29e87;SPILL;S.call(r2,1);if(S.skip){S.skip=0;return;}FILL;}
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
L2000ab0:;{int t1=X[atx(r3)];int t2=lim(a);u32 t3=r6;r6=modu(r6,sx(1),0x7f);a=(i64)(t1)<<32;X[toy(t3)]=t2;} goto Ea75; goto Lab1;
L2000ab1:;{int t1=y0;u32 t2=r6;r6=modu(r6,sx(1),0x7f);X[toy(t2)]=t1;} goto Ea71; goto Lab2;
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
L3000a99:;{SPILL;f_cf4_1(S);FILL;} goto La9a;
L3000adf:;{int t1=lim(a);u32 t2=r1;int t3=X[aty(t2)];r1=(r1+1)&0xffffff;fv=__builtin_sub_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;x1=t1;y0=t3;} goto Lae0;
L3000aeb:;{SPILL;f_cf4_1(S);FILL;} goto Laec;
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
void f_805_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r6=S.r6;u32 n0=S.n0;u32 n1=S.n1;u32 n2=S.n2;u32 n4=S.n4;u32 n5=S.n5;u32 n6=S.n6;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lca71=0;int lca75=0;int lc29de3=0;int lc29e06=0;int lc29e3d=0;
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
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r6=r6;S.n0=n0;S.n1=n1;S.n2=n2;S.n4=n4;S.n5=n5;S.n6=n6;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r6=S.r6;n0=S.n0;n1=S.n1;n2=S.n2;n4=S.n4;n5=S.n5;n6=S.n6;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_81a_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r6=S.r6;u32 n0=S.n0;u32 n1=S.n1;u32 n2=S.n2;u32 n4=S.n4;u32 n5=S.n5;u32 n6=S.n6;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lca71=0;int lca75=0;int lc29de3=0;int lc29e06=0;int lc29e3d=0;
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
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r6=r6;S.n0=n0;S.n1=n1;S.n2=n2;S.n4=n4;S.n5=n5;S.n6=n6;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r6=S.r6;n0=S.n0;n1=S.n1;n2=S.n2;n4=S.n4;n5=S.n5;n6=S.n6;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_831_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r6=S.r6;u32 n0=S.n0;u32 n1=S.n1;u32 n2=S.n2;u32 n4=S.n4;u32 n5=S.n5;u32 n6=S.n6;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lca71=0;int lca75=0;int lc29de3=0;int lc29e06=0;int lc29e3d=0;
{fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;}
{fv=__builtin_add_overflow(a,((i64)y1*x1<<9),&a);fz=fe=a;}
{{u64 q=((i64)y0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)!=fv){a=((i64)y0<<32);}

{u32 t1=r0;i64 qt2=lim48(a,0);int t2=(int)(qt2>>24),t3=sx(qt2);r0=(r0+1)&0xffffff;X[tox(t1)]=t2;X[toy(t1)]=t3;}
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
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r6=r6;S.n0=n0;S.n1=n1;S.n2=n2;S.n4=n4;S.n5=n5;S.n6=n6;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r6=S.r6;n0=S.n0;n1=S.n1;n2=S.n2;n4=S.n4;n5=S.n5;n6=S.n6;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_930_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r6=S.r6;u32 n0=S.n0;u32 n1=S.n1;u32 n2=S.n2;u32 n4=S.n4;u32 n5=S.n5;u32 n6=S.n6;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lca71=0;int lca75=0;int lc29de3=0;int lc29e06=0;int lc29e3d=0;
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
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r6=r6;S.n0=n0;S.n1=n1;S.n2=n2;S.n4=n4;S.n5=n5;S.n6=n6;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r6=S.r6;n0=S.n0;n1=S.n1;n2=S.n2;n4=S.n4;n5=S.n5;n6=S.n6;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_932_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r6=S.r6;u32 n0=S.n0;u32 n1=S.n1;u32 n2=S.n2;u32 n4=S.n4;u32 n5=S.n5;u32 n6=S.n6;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lca71=0;int lca75=0;int lc29de3=0;int lc29e06=0;int lc29e3d=0;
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
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r6=r6;S.n0=n0;S.n1=n1;S.n2=n2;S.n4=n4;S.n5=n5;S.n6=n6;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r6=S.r6;n0=S.n0;n1=S.n1;n2=S.n2;n4=S.n4;n5=S.n5;n6=S.n6;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_960_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r6=S.r6;u32 n0=S.n0;u32 n1=S.n1;u32 n2=S.n2;u32 n4=S.n4;u32 n5=S.n5;u32 n6=S.n6;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lca71=0;int lca75=0;int lc29de3=0;int lc29e06=0;int lc29e3d=0;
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
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y1=y1;S.r0=r0;S.r1=r1;S.m0=m0;S.m1=m1;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y1=S.y1;r0=S.r0;r1=S.r1;m0=S.m0;m1=S.m1;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_964_1(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 m0=S.m0;u32 m1=S.m1;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{int t1=Y[0xa];x1=t1;}
{u32 t1=r1;{u32&r=t1;r=(r+0xc)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{b=((i64)x1*x0<<9);fv=0;fz=fe=b;}
{u32 t1=r0;{u32&r=t1;r=(r+0x19)&0xffffff;}int t2=X[atx(t1)];x1=t2;}
{fv=__builtin_sub_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;}
{u32 t1=r0;{u32&r=t1;r=(r+0x19)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{int t1=lim(b);x1=t1;}
{b=((i64)x1*x0<<9);fv=0;fz=fe=b;}

{int t1=lim(b);x1=t1;}
{{i64 s=a;int n=2;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{{u64 q=((i64)y1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{{u64 q=((i64)y1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=0;}
if((fz<0)!=fv){b=((i64)x0<<32);}

{int t1=lim(b);int t2=X[0x2ce16];x0=t1;b=(i64)(t2)<<32;}
{fv=__builtin_sub_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;}
{x0=0;}
{int t1=lim(b);X[0x2ce16]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y1=y1;S.r0=r0;S.r1=r1;S.m0=m0;S.m1=m1;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y1=S.y1;r0=S.r0;r1=S.r1;m0=S.m0;m1=S.m1;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_97a_1(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 m0=S.m0;u32 m1=S.m1;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{int t1=Y[0xa];x1=t1;}
{u32 t1=r1;{u32&r=t1;r=(r+0xc)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{b=((i64)x1*x0<<9);fv=0;fz=fe=b;}
{u32 t1=r0;{u32&r=t1;r=(r+0x19)&0xffffff;}int t2=X[atx(t1)];x1=t2;}
{fv=__builtin_sub_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;}
{u32 t1=r0;{u32&r=t1;r=(r+0x19)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{int t1=lim(b);x1=t1;}
{b=((i64)x1*x0<<9);fv=0;fz=fe=b;}

{int t1=lim(b);x1=t1;}
{{i64 s=a;int n=2;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{{u64 q=((i64)y1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{{u64 q=((i64)y1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=0;}
if((fz<0)!=fv){b=((i64)x0<<32);}

{int t1=lim(b);int t2=X[0x2ce17];x0=t1;b=(i64)(t2)<<32;}
{fv=__builtin_sub_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;}
{x0=0;}
{int t1=lim(b);X[0x2ce17]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.r0=r0;S.m0=m0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;r0=S.r0;m0=S.m0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_990_1(State& S){
i64 a=S.a;u32 r0=S.r0;u32 m0=S.m0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{int v=sx(a>>32);fc=v>>22&1;set1(a,sx(v&~0x400000));}
{r0=(r0-1)&0xffffff;}
{u32 t1=r0;i64 qt2=lim48(a,0);int t2=(int)(qt2>>24),t3=sx(qt2);r0=(r0+1)&0xffffff;X[tox(t1)]=t2;X[toy(t1)]=t3;}
{int t1=lim(a);X[0x2ce20]=t1;}
{int t1=lim(a);X[0x2ce41]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_998_1(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L998;
L128:;SPILL;return;
L998:;{x0=49152;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)!=fv){a=((i64)x0<<32);}
{b=a;x0=0;}
{fv=b==INT64_MIN;b=(i64)(0-(u64)b);fz=fe=b;x1=753664;}
{{u64 q=((i64)x1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x1=320208;}
{{i64 s=b;int n=6;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
if((fz<0)!=fv){b=((i64)x0<<32);}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz!=0&&(fz<0)==fv))goto L128;
{int t1=x1;X[0x2ce20]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r2=r2;S.r5=r5;S.n0=n0;S.n5=n5;S.m0=m0;S.m2=m2;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r2=S.r2;r5=S.r5;n0=S.n0;n5=S.n5;m0=S.m0;m2=S.m2;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_9a8_1(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r2=S.r2;u32 r5=S.r5;u32 n0=S.n0;u32 n5=S.n5;u32 m0=S.m0;u32 m2=S.m2;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{r2=(183647)&0xffffff;}
{int t1=X[0x2ce2b];a=(i64)(t1)<<32;}
{int t1=X[0x2ce2f];x0=t1;}
{int t1=X[0x2ce16];{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t1;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{SPILL;f_a0e_1(S);FILL;}
{int t1=x0;u32 t2=r5;r5=(r5+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;X[toy(t2)]=t1;}
{x0=0;}
{int t1=x0;Y[0xd]=t1;}
{int t1=X[0x2ce18];y1=t1;}
{int t1=X[0x2ce1a];y0=t1;}
{int t1=X[0x2ce24];x0=t1;}
{SPILL;f_a2a_1(S);FILL;}
{int t1=lim(b);x1=t1;b=(i64)(183689)<<32;}
{fv=__builtin_add_overflow(b,((i64)x1*64<<9),&b);fz=fe=b;}
{r0=(r0+n0)&0xffffff;}
{int t1=lim(b);r2=(t1)&0xffffff;}
{int t1=sx(b>>8);a=(i64)(t1)<<32;}
{r5=(r5+n5)&0xffffff;{u32 s=(a>>32)&0xffffff;int n=1;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;}

{u32 t1=r2;int t2=X[aty(t1)];r2=(r2+1)&0xffffff;y0=t2;}
{u32 t1=r2;int t2=X[aty(t1)];r2=(r2+1)&0xffffff;b=(i64)(t2)<<32;}
{int t1=sx(a>>32);{u64 q=((i64)y0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;y1=t1;}

{int t1=lim(b);b=((i64)y0<<32);y0=t1;}
{r5=(r5-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;}

{u32 t1=r5;int t2=X[atx(t1)];int t3=lim(b);r5=(r5+1)&0xffffff;x0=t2;y1=t3;}
{r5=(r5-n5)&0xffffff;b=((i64)x0*y1<<9);fv=0;fz=fe=b;}

{int t1=lim(b);u32 t2=r0;r0=(r0-n0)&0xffffff;X[toy(t2)]=t1;}
{int t1=x1;X[toy(r0)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r2=r2;S.r5=r5;S.n0=n0;S.m0=m0;S.m2=m2;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r2=S.r2;r5=S.r5;n0=S.n0;m0=S.m0;m2=S.m2;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_9d1_1(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r2=S.r2;u32 r5=S.r5;u32 n0=S.n0;u32 m0=S.m0;u32 m2=S.m2;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{int t1=sx(b>>32);X[0x2ce2a]=t1;}
{r2=(183647)&0xffffff;}
{a=(i64)(20384)<<32;}
{r0=(r0-1)&0xffffff;}
{int t1=X[0x2ce2b];x0=t1;}
{int t1=X[0x2ce2f];{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t1;}
{int t1=X[0x2ce17];{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t1;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{SPILL;f_a0e_1(S);FILL;}
{int t1=x0;u32 t2=r5;r5=(r5+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;X[tox(t2)]=t1;}
{x0=1;}
{int t1=x0;Y[0xd]=t1;}
{int t1=X[0x2ce19];y1=t1;}
{int t1=X[0x2ce1b];y0=t1;}
{int t1=X[0x2ce25];x0=t1;}
{SPILL;f_a2a_1(S);FILL;}
{r0=(r0-n0)&0xffffff;}
{u32 t1=r0;int t2=X[aty(t1)];r0=(r0+n0)&0xffffff;y0=t2;}
{a=(i64)(183689)<<32;}
{fv=__builtin_add_overflow(a,((i64)y0*64<<9),&a);fz=fe=a;}
{r5=(r5-1)&0xffffff;}
{int t1=lim(a);r2=(t1)&0xffffff;}
{int t1=lim(b);x1=t1;}
{int t1=lim(b);u32 t2=r5;r5=(r5+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=sx(a>>8);a=(i64)(t1)<<32;}
{u32 t1=r2;int t2=X[aty(t1)];r2=(r2+1)&0xffffff;{u32 s=(a>>32)&0xffffff;int n=1;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;y0=t2;}
{u32 t1=r2;int t2=X[aty(t1)];r2=(r2+1)&0xffffff;b=(i64)(t2)<<32;}
{int t1=sx(a>>32);{u64 q=((i64)y0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;y1=t1;}

{int t1=lim(b);b=((i64)y0<<32);y0=t1;}
{fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;}

{int t1=lim(b);x0=t1;}
{b=((i64)x1*x0<<9);fv=0;fz=fe=b;}

{int t1=lim(b);u32 t2=r0;r0=(r0+1)&0xffffff;X[toy(t2)]=t1;}
{int t1=X[0x2ce1c];y0=t1;}
{u32 t1=r5;int t2=X[atx(t1)];r5=(r5-1)&0xffffff;x0=t2;}
{a=((i64)y0*x0<<9);fv=0;fz=fe=a;}
{{i64 s=a;int n=6;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{int t1=X[0x2ce2a];b=(i64)(t1)<<32;}
{int t1=lim(a);u32 t2=r5;r5=(r5+1)&0xffffff;X[toy(t2)]=t1;}
{int t1=lim(a);X[0x905]=t1;}
{fz=fe=a;fv=0;x0=-8384512;}
if(fz==0){b=((i64)x0<<32);}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r2=r2;S.n2=n2;S.m2=m2;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r2=S.r2;n2=S.n2;m2=S.m2;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_a0e_1(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r2=S.r2;u32 n2=S.n2;u32 m2=S.m2;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{int t1=lim(a);u32 t2=r2;int t3=X[aty(t2)];r2=(r2+1)&0xffffff;x0=t1;y0=t3;}
{u32 t1=r2;int t2=X[aty(t1)];r2=(r2+1)&0xffffff;a=((i64)y0*x0<<9);fv=0;fz=fe=a;b=(i64)(t2)<<32;}
{u32 t1=r2;int t2=X[aty(t1)];r2=(r2+1)&0xffffff;{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;y0=t2;}

{int t1=lim(a);set1(a,(int)(a>>32)&(y0));fz=sx(a>>32);fv=0;x0=t1;}
{fv=__builtin_add_overflow(b,((i64)x0*128<<9),&b);fz=fe=b;}
{int t1=lim(a);u32 t2=r2;int t3=X[aty(t2)];r2=(r2+1)&0xffffff;x0=t1;y0=t3;}
{u32 t1=r2;int t2=X[aty(t1)];r2=(r2+1)&0xffffff;a=((i64)y0*x0<<9);fv=0;fz=fe=a;a=rnd(a,0);fz=fe=a;x0=t2;}
{u32 t1=r2;int t2=X[aty(t1)];r2=(r2+1)&0xffffff;n2=(t2)&0xffffff;}
{int t1=lim(b);r2=(t1)&0xffffff;}
{{i64 s=a;int n=12;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;}
{{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;}
{u32 t1=r2;int t2=X[aty(t1)];r2=(r2+n2)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;y1=t2;}
{int t1=X[aty(r2)];x1=t1;}
{int t1=lim(a);r2=(t1)&0xffffff;}
{int t1=sx(a>>8);a=(i64)(t1)<<32;}


{u32 t1=r2;int t2=X[aty(t1)];r2=(r2+1)&0xffffff;x0=t2;}
{b=((i64)x0*y1<<9);fv=0;fz=fe=b;}

{int t1=lim(b);u32 t2=r2;int t3=X[aty(t2)];r2=(r2+1)&0xffffff;x0=t1;y0=t3;}
{u32 t1=r2;int t2=X[aty(t1)];r2=(r2+1)&0xffffff;{u32 s=(a>>32)&0xffffff;int n=1;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;b=(i64)(t2)<<32;}
{{u64 q=((i64)y0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{int t1=sx(a>>32);y1=t1;}
{int t1=lim(b);b=((i64)y0<<32);y0=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r1=r1;S.r2=r2;S.r5=r5;S.r6=r6;S.m1=m1;S.m2=m2;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r1=S.r1;r2=S.r2;r5=S.r5;r6=S.r6;m1=S.m1;m2=S.m2;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_a2a_1(State& S){
i64 a=S.a;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r1=S.r1;u32 r2=S.r2;u32 r5=S.r5;u32 r6=S.r6;u32 m1=S.m1;u32 m2=S.m2;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{int t1=x0;X[toy(r1)]=t1;}
{int t1=sx(r6);a=(i64)(t1)<<32;}
{x0=2816;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{{i64 s=a;int n=16;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}

{int t1=lim(a);a=((i64)y1<<32);x0=t1;}
{{u64 q=((i64)y0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}

{int t1=lim(a);a=((i64)y0<<32);y0=t1;}
{fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;}
{int t1=X[aty(r2)];x0=t1;}
{int t1=lim(a);a=((i64)x1*x0<<9);fv=0;fz=fe=a;y1=t1;}

{int t1=lim(a);x0=t1;}
{int t1=lim(a);u32 t2=r5;r5=(r5+1)&0xffffff;X[toy(t2)]=t1;}
{int t1=Y[0xd];a=(i64)(t1)<<32;}
{fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;}

{int t1=lim(a);u32 t2=r5;r5=(r5-1)&0xffffff;X[toy(t2)]=t1;}
{int t1=sx(a>>8);x0=t1;}
{a=(i64)(-8388608)<<32;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{int t1=X[aty(r1)];x1=t1;}
{int t1=sx(a>>32);x0=t1;}
{a=((i64)x1*x0<<9);fv=0;fz=fe=a;}

{int t1=lim(a);u32 t2=r5;r5=(r5+1)&0xffffff;X[tox(t2)]=t1;}
{a=-((i64)y1*x1<<9);fv=0;fz=fe=a;}

{int t1=lim(a);u32 t2=r5;r5=(r5-1)&0xffffff;X[tox(t2)]=t1;}
{r5=(r5-1)&0xffffff;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r6=r6;S.n0=n0;S.n1=n1;S.n2=n2;S.n4=n4;S.n5=n5;S.n6=n6;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r6=S.r6;n0=S.n0;n1=S.n1;n2=S.n2;n4=S.n4;n5=S.n5;n6=S.n6;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_a4c_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r6=S.r6;u32 n0=S.n0;u32 n1=S.n1;u32 n2=S.n2;u32 n4=S.n4;u32 n5=S.n5;u32 n6=S.n6;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lca71=0;int lca75=0;int lc29de3=0;int lc29e06=0;int lc29e3d=0;
{r1=(2308)&0xffffff;}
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
