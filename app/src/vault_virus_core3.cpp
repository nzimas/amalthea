// SPDX-License-Identifier: GPL-3.0-or-later
// The Virus C's own synthesis program, translated from its DSP56362 code by ~/tools/virus_re/gen/gen.py. Never edited by hand.
#include "vault_virus_core.hpp"
namespace virus {
#define SPILL S.a=a;S.b=b;S.x0=x0;S.y0=y0;S.y1=y1;S.r1=r1;S.r2=r2;S.r5=r5;S.n5=n5;S.m1=m1;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;y0=S.y0;y1=S.y1;r1=S.r1;r2=S.r2;r5=S.r5;n5=S.n5;m1=S.m1;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_de0_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int y0=S.y0;int y1=S.y1;u32 r1=S.r1;u32 r2=S.r2;u32 r5=S.r5;u32 n5=S.n5;u32 m1=S.m1;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lcdeb=0;
goto Lde0;
L128:;SPILL;return;
Lde0:;{int t1=X[0x2ed2b];a=(i64)(t1)<<32;}
{{u64 q=((i64)255<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz!=0&&(fz<0)==fv))goto L128;
{int t1=X[0x2f0bf];a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;r5=(248060)&0xffffff;}
if(fz==0)goto L128;
{n5=(2)&0xffffff;}
lcdeb=16;if(!lcdeb)goto Le16;
Lded:;{u32 t1=r5;int t2=X[atx(t1)];r5=(r5+n5)&0xffffff;a=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)];r5=(r5+1)&0xffffff;fz=fe=a;fv=0;r1=(t2)&0xffffff;}
if(fz==0)goto Le14;
{SPILL;f_119(S);FILL;}
{u32 t1=r1;{u32&r=t1;r=(r+0x70)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{{u64 q=((i64)262144<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz<0)==fv)goto Le14;
{u32 t1=r5;int t2=X[atx(t1)];r5=(r5+1)&0xffffff;r2=(t2)&0xffffff;}
{u32 t1=r5;int t2=X[atx(t1)];r5=(r5+1)&0xffffff;y0=t2;}
{u32 t1=r5;int t2=X[atx(t1)];r5=(r5+1)&0xffffff;x0=t2;}
{u32 t1=r5;int t2=X[atx(t1)];r5=(r5-n5)&0xffffff;a=(i64)(t2)<<32;}
{int t1=X[0x2cac1];y1=t1;}
{{i64 s=a;int n=(y1&63);fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
if((fz<0)!=fv)goto Le02;
{{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;y1=0;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;b=(i64)(65536)<<32;}
if((fz!=0&&(fz<0)==fv)){a=((i64)x0<<32);}
goto Le05;
Le02:;{{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;y1=0;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;b=(i64)(65536)<<32;}
if((fz<0)!=fv){a=((i64)x0<<32);}
Le05:;
{int t1=lim(a);u32 t2=r5;int t3=lim(a);r5=(r5-n5)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;X[tox(t2)]=t1;y0=t3;}
if(fz==0){b=((i64)y1<<32);}
{r5=(r5-n5)&0xffffff;}
{int t1=lim(b);u32 t2=r5;r5=(r5+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=sx(r5);X[0x2f0be]=t1;}
{S.ret=0xe0d;SPILL;f_e72_2(S);if(S.skip){S.skip=0;return;}FILL;}
{int t1=X[0x2f0be];r5=(t1)&0xffffff;}
{n5=(2)&0xffffff;}
{int t1=sx(r5);X[0x2f0bf]=t1;}

{r5=(r5+n5)&0xffffff;}
Le14:;{r5=(r5+n5)&0xffffff;}
{r5=(r5+n5)&0xffffff;} Edeb:if(--lcdeb>0)goto Lded;
Le16:;SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.y0=y0;S.y1=y1;S.r5=r5;S.n5=n5;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;y0=S.y0;y1=S.y1;r5=S.r5;n5=S.n5;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_e02_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int y0=S.y0;int y1=S.y1;u32 r5=S.r5;u32 n5=S.n5;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;y1=0;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;b=(i64)(65536)<<32;}
if((fz<0)!=fv){a=((i64)x0<<32);}

{int t1=lim(a);u32 t2=r5;int t3=lim(a);r5=(r5-n5)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;X[tox(t2)]=t1;y0=t3;}
if(fz==0){b=((i64)y1<<32);}
{r5=(r5-n5)&0xffffff;}
{int t1=lim(b);u32 t2=r5;r5=(r5+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=sx(r5);X[0x2f0be]=t1;}
{S.ret=0xe0d;SPILL;f_e72_2(S);if(S.skip){S.skip=0;return;}FILL;}
{int t1=X[0x2f0be];r5=(t1)&0xffffff;}
{n5=(2)&0xffffff;}
{int t1=sx(r5);X[0x2f0bf]=t1;}

{r5=(r5+n5)&0xffffff;}
{r5=(r5+n5)&0xffffff;}
{r5=(r5+n5)&0xffffff;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.m1=m1;S.m2=m2;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;m1=S.m1;m2=S.m2;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_e17_1(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto Le17;
L128:;SPILL;return;
Le17:;{u32 t1=r4;{u32&r=t1;r=(r+0x71)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{int t1=Y[0x3];fz=fe=a;fv=0;r2=(t1)&0xffffff;}
if(fz==0)goto L128;
{u32 t1=r2;{u32&r=t1;r=(r+0x2b)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=x0;Y[0x8]=t1;}
{u32 t1=r2;{u32&r=t1;r=(r+0x2c)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=x0;Y[0x9]=t1;}
{u32 t1=r2;{u32&r=t1;r=(r+0x2d)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=x0;Y[0xa]=t1;}
{u32 t1=r2;{u32&r=t1;r=(r+0x2e)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=x0;Y[0xb]=t1;}
{u32 t1=r2;{u32&r=t1;r=(r+0x2f)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=x0;Y[0xc]=t1;}
goto Le32;
Le32:;{u32 t1=r1;{u32&r=t1;r=(r+0x73)&0xffffff;}int t2=X[atx(t1)];r2=(t2)&0xffffff;}
{int t1=sx(r2);a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;r5=(181462)&0xffffff;}
if(fz!=0){S.ret=0xe38;SPILL;S.call(r2,1);if(S.skip){S.skip=0;return;}FILL;}
{u32 t1=r1;{u32&r=t1;r=(r+0x75)&0xffffff;}int t2=X[atx(t1)];r2=(t2)&0xffffff;}
{int t1=sx(r2);a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;r5=(181476)&0xffffff;}
if(fz!=0){S.ret=0xe3e;SPILL;S.call(r2,1);if(S.skip){S.skip=0;return;}FILL;}
{u32 t1=r1;{u32&r=t1;r=(r+0x77)&0xffffff;}int t2=X[atx(t1)];r2=(t2)&0xffffff;}
{int t1=sx(r2);a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;r5=(181492)&0xffffff;}
if(fz!=0){S.ret=0xe44;SPILL;S.call(r2,1);if(S.skip){S.skip=0;return;}FILL;}
{u32 t1=r1;{u32&r=t1;r=(r+0x7b)&0xffffff;}int t2=X[atx(t1)];r2=(t2)&0xffffff;}
{int t1=sx(r2);a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;r5=(181538)&0xffffff;}
if(fz!=0){S.ret=0xe4a;SPILL;S.call(r2,1);if(S.skip){S.skip=0;return;}FILL;}
{u32 t1=r1;{u32&r=t1;r=(r+0x7d)&0xffffff;}int t2=X[atx(t1)];r2=(t2)&0xffffff;}
{int t1=sx(r2);a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;r5=(181552)&0xffffff;}
if(fz!=0){S.ret=0xe50;SPILL;S.call(r2,1);if(S.skip){S.skip=0;return;}FILL;}
{u32 t1=r1;{u32&r=t1;r=(r+0x7f)&0xffffff;}int t2=X[atx(t1)];r2=(t2)&0xffffff;}
{int t1=sx(r2);a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;r5=(181566)&0xffffff;}
if(fz!=0){S.ret=0xe56;SPILL;S.call(r2,1);if(S.skip){S.skip=0;return;}FILL;}
{u32 t1=r4;{u32&r=t1;r=(r+0x71)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{int t1=Y[0x3];fz=fe=a;fv=0;r2=(t1)&0xffffff;}
if(fz==0)goto L128;
{int t1=Y[0x8];x0=t1;}
{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r+0x2b)&0xffffff;}X[tox(t2)]=t1;}
{int t1=Y[0x9];x0=t1;}
{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r+0x2c)&0xffffff;}X[tox(t2)]=t1;}
{int t1=Y[0xa];x0=t1;}
{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r+0x2d)&0xffffff;}X[tox(t2)]=t1;}
{int t1=Y[0xb];x0=t1;}
{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r+0x2e)&0xffffff;}X[tox(t2)]=t1;}
{int t1=Y[0xc];x0=t1;}
{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r+0x2f)&0xffffff;}X[tox(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.m1=m1;S.m2=m2;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;m1=S.m1;m2=S.m2;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_e17_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto Le17;
L128:;SPILL;return;
Le17:;{u32 t1=r4;{u32&r=t1;r=(r+0x71)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{int t1=Y[0x3];fz=fe=a;fv=0;r2=(t1)&0xffffff;}
if(fz==0)goto L128;
{u32 t1=r2;{u32&r=t1;r=(r+0x2b)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=x0;Y[0x8]=t1;}
{u32 t1=r2;{u32&r=t1;r=(r+0x2c)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=x0;Y[0x9]=t1;}
{u32 t1=r2;{u32&r=t1;r=(r+0x2d)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=x0;Y[0xa]=t1;}
{u32 t1=r2;{u32&r=t1;r=(r+0x2e)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=x0;Y[0xb]=t1;}
{u32 t1=r2;{u32&r=t1;r=(r+0x2f)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=x0;Y[0xc]=t1;}
goto Le32;
Le32:;{u32 t1=r1;{u32&r=t1;r=(r+0x73)&0xffffff;}int t2=X[atx(t1)];r2=(t2)&0xffffff;}
{int t1=sx(r2);a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;r5=(181462)&0xffffff;}
if(fz!=0){S.ret=0xe38;SPILL;S.call(r2,2);if(S.skip){S.skip=0;return;}FILL;}
{u32 t1=r1;{u32&r=t1;r=(r+0x75)&0xffffff;}int t2=X[atx(t1)];r2=(t2)&0xffffff;}
{int t1=sx(r2);a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;r5=(181476)&0xffffff;}
if(fz!=0){S.ret=0xe3e;SPILL;S.call(r2,2);if(S.skip){S.skip=0;return;}FILL;}
{u32 t1=r1;{u32&r=t1;r=(r+0x77)&0xffffff;}int t2=X[atx(t1)];r2=(t2)&0xffffff;}
{int t1=sx(r2);a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;r5=(181492)&0xffffff;}
if(fz!=0){S.ret=0xe44;SPILL;S.call(r2,2);if(S.skip){S.skip=0;return;}FILL;}
{u32 t1=r1;{u32&r=t1;r=(r+0x7b)&0xffffff;}int t2=X[atx(t1)];r2=(t2)&0xffffff;}
{int t1=sx(r2);a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;r5=(181538)&0xffffff;}
if(fz!=0){S.ret=0xe4a;SPILL;S.call(r2,2);if(S.skip){S.skip=0;return;}FILL;}
{u32 t1=r1;{u32&r=t1;r=(r+0x7d)&0xffffff;}int t2=X[atx(t1)];r2=(t2)&0xffffff;}
{int t1=sx(r2);a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;r5=(181552)&0xffffff;}
if(fz!=0){S.ret=0xe50;SPILL;S.call(r2,2);if(S.skip){S.skip=0;return;}FILL;}
{u32 t1=r1;{u32&r=t1;r=(r+0x7f)&0xffffff;}int t2=X[atx(t1)];r2=(t2)&0xffffff;}
{int t1=sx(r2);a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;r5=(181566)&0xffffff;}
if(fz!=0){S.ret=0xe56;SPILL;S.call(r2,2);if(S.skip){S.skip=0;return;}FILL;}
{u32 t1=r4;{u32&r=t1;r=(r+0x71)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{int t1=Y[0x3];fz=fe=a;fv=0;r2=(t1)&0xffffff;}
if(fz==0)goto L128;
{int t1=Y[0x8];x0=t1;}
{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r+0x2b)&0xffffff;}X[tox(t2)]=t1;}
{int t1=Y[0x9];x0=t1;}
{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r+0x2c)&0xffffff;}X[tox(t2)]=t1;}
{int t1=Y[0xa];x0=t1;}
{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r+0x2d)&0xffffff;}X[tox(t2)]=t1;}
{int t1=Y[0xb];x0=t1;}
{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r+0x2e)&0xffffff;}X[tox(t2)]=t1;}
{int t1=Y[0xc];x0=t1;}
{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r+0x2f)&0xffffff;}X[tox(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.m1=m1;S.m2=m2;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;m1=S.m1;m2=S.m2;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_e26_1(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto Le26;
L128:;SPILL;return;
Le26:;{x0=-65536;}
{int t1=x0;Y[0x3]=t1;}
{int t1=X[0xa];x0=t1;}
{int t1=x0;Y[0xa]=t1;}
{int t1=X[0xb];x0=t1;}
{int t1=x0;Y[0xb]=t1;}
{int t1=X[0xc];x0=t1;}
{int t1=x0;Y[0xc]=t1;}
{u32 t1=r1;{u32&r=t1;r=(r+0x71)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{fz=fe=a;fv=0;}
if(fz==0)goto L128;
{u32 t1=r1;{u32&r=t1;r=(r+0x73)&0xffffff;}int t2=X[atx(t1)];r2=(t2)&0xffffff;}
{int t1=sx(r2);a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;r5=(181462)&0xffffff;}
if(fz!=0){S.ret=0xe38;SPILL;S.call(r2,1);if(S.skip){S.skip=0;return;}FILL;}
{u32 t1=r1;{u32&r=t1;r=(r+0x75)&0xffffff;}int t2=X[atx(t1)];r2=(t2)&0xffffff;}
{int t1=sx(r2);a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;r5=(181476)&0xffffff;}
if(fz!=0){S.ret=0xe3e;SPILL;S.call(r2,1);if(S.skip){S.skip=0;return;}FILL;}
{u32 t1=r1;{u32&r=t1;r=(r+0x77)&0xffffff;}int t2=X[atx(t1)];r2=(t2)&0xffffff;}
{int t1=sx(r2);a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;r5=(181492)&0xffffff;}
if(fz!=0){S.ret=0xe44;SPILL;S.call(r2,1);if(S.skip){S.skip=0;return;}FILL;}
{u32 t1=r1;{u32&r=t1;r=(r+0x7b)&0xffffff;}int t2=X[atx(t1)];r2=(t2)&0xffffff;}
{int t1=sx(r2);a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;r5=(181538)&0xffffff;}
if(fz!=0){S.ret=0xe4a;SPILL;S.call(r2,1);if(S.skip){S.skip=0;return;}FILL;}
{u32 t1=r1;{u32&r=t1;r=(r+0x7d)&0xffffff;}int t2=X[atx(t1)];r2=(t2)&0xffffff;}
{int t1=sx(r2);a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;r5=(181552)&0xffffff;}
if(fz!=0){S.ret=0xe50;SPILL;S.call(r2,1);if(S.skip){S.skip=0;return;}FILL;}
{u32 t1=r1;{u32&r=t1;r=(r+0x7f)&0xffffff;}int t2=X[atx(t1)];r2=(t2)&0xffffff;}
{int t1=sx(r2);a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;r5=(181566)&0xffffff;}
if(fz!=0){S.ret=0xe56;SPILL;S.call(r2,1);if(S.skip){S.skip=0;return;}FILL;}
{u32 t1=r4;{u32&r=t1;r=(r+0x71)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{int t1=Y[0x3];fz=fe=a;fv=0;r2=(t1)&0xffffff;}
if(fz==0)goto L128;
{int t1=Y[0x8];x0=t1;}
{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r+0x2b)&0xffffff;}X[tox(t2)]=t1;}
{int t1=Y[0x9];x0=t1;}
{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r+0x2c)&0xffffff;}X[tox(t2)]=t1;}
{int t1=Y[0xa];x0=t1;}
{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r+0x2d)&0xffffff;}X[tox(t2)]=t1;}
{int t1=Y[0xb];x0=t1;}
{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r+0x2e)&0xffffff;}X[tox(t2)]=t1;}
{int t1=Y[0xc];x0=t1;}
{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r+0x2f)&0xffffff;}X[tox(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.m1=m1;S.m2=m2;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;m1=S.m1;m2=S.m2;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_e26_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto Le26;
L128:;SPILL;return;
Le26:;{x0=-65536;}
{int t1=x0;Y[0x3]=t1;}
{int t1=X[0xa];x0=t1;}
{int t1=x0;Y[0xa]=t1;}
{int t1=X[0xb];x0=t1;}
{int t1=x0;Y[0xb]=t1;}
{int t1=X[0xc];x0=t1;}
{int t1=x0;Y[0xc]=t1;}
{u32 t1=r1;{u32&r=t1;r=(r+0x71)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{fz=fe=a;fv=0;}
if(fz==0)goto L128;
{u32 t1=r1;{u32&r=t1;r=(r+0x73)&0xffffff;}int t2=X[atx(t1)];r2=(t2)&0xffffff;}
{int t1=sx(r2);a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;r5=(181462)&0xffffff;}
if(fz!=0){S.ret=0xe38;SPILL;S.call(r2,2);if(S.skip){S.skip=0;return;}FILL;}
{u32 t1=r1;{u32&r=t1;r=(r+0x75)&0xffffff;}int t2=X[atx(t1)];r2=(t2)&0xffffff;}
{int t1=sx(r2);a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;r5=(181476)&0xffffff;}
if(fz!=0){S.ret=0xe3e;SPILL;S.call(r2,2);if(S.skip){S.skip=0;return;}FILL;}
{u32 t1=r1;{u32&r=t1;r=(r+0x77)&0xffffff;}int t2=X[atx(t1)];r2=(t2)&0xffffff;}
{int t1=sx(r2);a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;r5=(181492)&0xffffff;}
if(fz!=0){S.ret=0xe44;SPILL;S.call(r2,2);if(S.skip){S.skip=0;return;}FILL;}
{u32 t1=r1;{u32&r=t1;r=(r+0x7b)&0xffffff;}int t2=X[atx(t1)];r2=(t2)&0xffffff;}
{int t1=sx(r2);a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;r5=(181538)&0xffffff;}
if(fz!=0){S.ret=0xe4a;SPILL;S.call(r2,2);if(S.skip){S.skip=0;return;}FILL;}
{u32 t1=r1;{u32&r=t1;r=(r+0x7d)&0xffffff;}int t2=X[atx(t1)];r2=(t2)&0xffffff;}
{int t1=sx(r2);a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;r5=(181552)&0xffffff;}
if(fz!=0){S.ret=0xe50;SPILL;S.call(r2,2);if(S.skip){S.skip=0;return;}FILL;}
{u32 t1=r1;{u32&r=t1;r=(r+0x7f)&0xffffff;}int t2=X[atx(t1)];r2=(t2)&0xffffff;}
{int t1=sx(r2);a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;r5=(181566)&0xffffff;}
if(fz!=0){S.ret=0xe56;SPILL;S.call(r2,2);if(S.skip){S.skip=0;return;}FILL;}
{u32 t1=r4;{u32&r=t1;r=(r+0x71)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{int t1=Y[0x3];fz=fe=a;fv=0;r2=(t1)&0xffffff;}
if(fz==0)goto L128;
{int t1=Y[0x8];x0=t1;}
{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r+0x2b)&0xffffff;}X[tox(t2)]=t1;}
{int t1=Y[0x9];x0=t1;}
{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r+0x2c)&0xffffff;}X[tox(t2)]=t1;}
{int t1=Y[0xa];x0=t1;}
{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r+0x2d)&0xffffff;}X[tox(t2)]=t1;}
{int t1=Y[0xb];x0=t1;}
{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r+0x2e)&0xffffff;}X[tox(t2)]=t1;}
{int t1=Y[0xc];x0=t1;}
{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r+0x2f)&0xffffff;}X[tox(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.m1=m1;S.m2=m2;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;m1=S.m1;m2=S.m2;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_e2e_1(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto Le2e;
L128:;SPILL;return;
Le2e:;{u32 t1=r1;{u32&r=t1;r=(r+0x71)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{fz=fe=a;fv=0;}
if(fz==0)goto L128;
{u32 t1=r1;{u32&r=t1;r=(r+0x73)&0xffffff;}int t2=X[atx(t1)];r2=(t2)&0xffffff;}
{int t1=sx(r2);a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;r5=(181462)&0xffffff;}
if(fz!=0){S.ret=0xe38;SPILL;S.call(r2,1);if(S.skip){S.skip=0;return;}FILL;}
{u32 t1=r1;{u32&r=t1;r=(r+0x75)&0xffffff;}int t2=X[atx(t1)];r2=(t2)&0xffffff;}
{int t1=sx(r2);a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;r5=(181476)&0xffffff;}
if(fz!=0){S.ret=0xe3e;SPILL;S.call(r2,1);if(S.skip){S.skip=0;return;}FILL;}
{u32 t1=r1;{u32&r=t1;r=(r+0x77)&0xffffff;}int t2=X[atx(t1)];r2=(t2)&0xffffff;}
{int t1=sx(r2);a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;r5=(181492)&0xffffff;}
if(fz!=0){S.ret=0xe44;SPILL;S.call(r2,1);if(S.skip){S.skip=0;return;}FILL;}
{u32 t1=r1;{u32&r=t1;r=(r+0x7b)&0xffffff;}int t2=X[atx(t1)];r2=(t2)&0xffffff;}
{int t1=sx(r2);a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;r5=(181538)&0xffffff;}
if(fz!=0){S.ret=0xe4a;SPILL;S.call(r2,1);if(S.skip){S.skip=0;return;}FILL;}
{u32 t1=r1;{u32&r=t1;r=(r+0x7d)&0xffffff;}int t2=X[atx(t1)];r2=(t2)&0xffffff;}
{int t1=sx(r2);a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;r5=(181552)&0xffffff;}
if(fz!=0){S.ret=0xe50;SPILL;S.call(r2,1);if(S.skip){S.skip=0;return;}FILL;}
{u32 t1=r1;{u32&r=t1;r=(r+0x7f)&0xffffff;}int t2=X[atx(t1)];r2=(t2)&0xffffff;}
{int t1=sx(r2);a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;r5=(181566)&0xffffff;}
if(fz!=0){S.ret=0xe56;SPILL;S.call(r2,1);if(S.skip){S.skip=0;return;}FILL;}
{u32 t1=r4;{u32&r=t1;r=(r+0x71)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{int t1=Y[0x3];fz=fe=a;fv=0;r2=(t1)&0xffffff;}
if(fz==0)goto L128;
{int t1=Y[0x8];x0=t1;}
{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r+0x2b)&0xffffff;}X[tox(t2)]=t1;}
{int t1=Y[0x9];x0=t1;}
{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r+0x2c)&0xffffff;}X[tox(t2)]=t1;}
{int t1=Y[0xa];x0=t1;}
{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r+0x2d)&0xffffff;}X[tox(t2)]=t1;}
{int t1=Y[0xb];x0=t1;}
{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r+0x2e)&0xffffff;}X[tox(t2)]=t1;}
{int t1=Y[0xc];x0=t1;}
{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r+0x2f)&0xffffff;}X[tox(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.m1=m1;S.m2=m2;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;m1=S.m1;m2=S.m2;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_e2e_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto Le2e;
L128:;SPILL;return;
Le2e:;{u32 t1=r1;{u32&r=t1;r=(r+0x71)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{fz=fe=a;fv=0;}
if(fz==0)goto L128;
{u32 t1=r1;{u32&r=t1;r=(r+0x73)&0xffffff;}int t2=X[atx(t1)];r2=(t2)&0xffffff;}
{int t1=sx(r2);a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;r5=(181462)&0xffffff;}
if(fz!=0){S.ret=0xe38;SPILL;S.call(r2,2);if(S.skip){S.skip=0;return;}FILL;}
{u32 t1=r1;{u32&r=t1;r=(r+0x75)&0xffffff;}int t2=X[atx(t1)];r2=(t2)&0xffffff;}
{int t1=sx(r2);a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;r5=(181476)&0xffffff;}
if(fz!=0){S.ret=0xe3e;SPILL;S.call(r2,2);if(S.skip){S.skip=0;return;}FILL;}
{u32 t1=r1;{u32&r=t1;r=(r+0x77)&0xffffff;}int t2=X[atx(t1)];r2=(t2)&0xffffff;}
{int t1=sx(r2);a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;r5=(181492)&0xffffff;}
if(fz!=0){S.ret=0xe44;SPILL;S.call(r2,2);if(S.skip){S.skip=0;return;}FILL;}
{u32 t1=r1;{u32&r=t1;r=(r+0x7b)&0xffffff;}int t2=X[atx(t1)];r2=(t2)&0xffffff;}
{int t1=sx(r2);a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;r5=(181538)&0xffffff;}
if(fz!=0){S.ret=0xe4a;SPILL;S.call(r2,2);if(S.skip){S.skip=0;return;}FILL;}
{u32 t1=r1;{u32&r=t1;r=(r+0x7d)&0xffffff;}int t2=X[atx(t1)];r2=(t2)&0xffffff;}
{int t1=sx(r2);a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;r5=(181552)&0xffffff;}
if(fz!=0){S.ret=0xe50;SPILL;S.call(r2,2);if(S.skip){S.skip=0;return;}FILL;}
{u32 t1=r1;{u32&r=t1;r=(r+0x7f)&0xffffff;}int t2=X[atx(t1)];r2=(t2)&0xffffff;}
{int t1=sx(r2);a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;r5=(181566)&0xffffff;}
if(fz!=0){S.ret=0xe56;SPILL;S.call(r2,2);if(S.skip){S.skip=0;return;}FILL;}
{u32 t1=r4;{u32&r=t1;r=(r+0x71)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{int t1=Y[0x3];fz=fe=a;fv=0;r2=(t1)&0xffffff;}
if(fz==0)goto L128;
{int t1=Y[0x8];x0=t1;}
{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r+0x2b)&0xffffff;}X[tox(t2)]=t1;}
{int t1=Y[0x9];x0=t1;}
{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r+0x2c)&0xffffff;}X[tox(t2)]=t1;}
{int t1=Y[0xa];x0=t1;}
{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r+0x2d)&0xffffff;}X[tox(t2)]=t1;}
{int t1=Y[0xb];x0=t1;}
{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r+0x2e)&0xffffff;}X[tox(t2)]=t1;}
{int t1=Y[0xc];x0=t1;}
{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r+0x2f)&0xffffff;}X[tox(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.m1=m1;S.m2=m2;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;m1=S.m1;m2=S.m2;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_e32_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto Le32;
L128:;SPILL;return;
Le32:;{u32 t1=r1;{u32&r=t1;r=(r+0x73)&0xffffff;}int t2=X[atx(t1)];r2=(t2)&0xffffff;}
{int t1=sx(r2);a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;r5=(181462)&0xffffff;}
if(fz!=0){S.ret=0xe38;SPILL;S.call(r2,2);if(S.skip){S.skip=0;return;}FILL;}
{u32 t1=r1;{u32&r=t1;r=(r+0x75)&0xffffff;}int t2=X[atx(t1)];r2=(t2)&0xffffff;}
{int t1=sx(r2);a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;r5=(181476)&0xffffff;}
if(fz!=0){S.ret=0xe3e;SPILL;S.call(r2,2);if(S.skip){S.skip=0;return;}FILL;}
{u32 t1=r1;{u32&r=t1;r=(r+0x77)&0xffffff;}int t2=X[atx(t1)];r2=(t2)&0xffffff;}
{int t1=sx(r2);a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;r5=(181492)&0xffffff;}
if(fz!=0){S.ret=0xe44;SPILL;S.call(r2,2);if(S.skip){S.skip=0;return;}FILL;}
{u32 t1=r1;{u32&r=t1;r=(r+0x7b)&0xffffff;}int t2=X[atx(t1)];r2=(t2)&0xffffff;}
{int t1=sx(r2);a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;r5=(181538)&0xffffff;}
if(fz!=0){S.ret=0xe4a;SPILL;S.call(r2,2);if(S.skip){S.skip=0;return;}FILL;}
{u32 t1=r1;{u32&r=t1;r=(r+0x7d)&0xffffff;}int t2=X[atx(t1)];r2=(t2)&0xffffff;}
{int t1=sx(r2);a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;r5=(181552)&0xffffff;}
if(fz!=0){S.ret=0xe50;SPILL;S.call(r2,2);if(S.skip){S.skip=0;return;}FILL;}
{u32 t1=r1;{u32&r=t1;r=(r+0x7f)&0xffffff;}int t2=X[atx(t1)];r2=(t2)&0xffffff;}
{int t1=sx(r2);a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;r5=(181566)&0xffffff;}
if(fz!=0){S.ret=0xe56;SPILL;S.call(r2,2);if(S.skip){S.skip=0;return;}FILL;}
{u32 t1=r4;{u32&r=t1;r=(r+0x71)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{int t1=Y[0x3];fz=fe=a;fv=0;r2=(t1)&0xffffff;}
if(fz==0)goto L128;
{int t1=Y[0x8];x0=t1;}
{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r+0x2b)&0xffffff;}X[tox(t2)]=t1;}
{int t1=Y[0x9];x0=t1;}
{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r+0x2c)&0xffffff;}X[tox(t2)]=t1;}
{int t1=Y[0xa];x0=t1;}
{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r+0x2d)&0xffffff;}X[tox(t2)]=t1;}
{int t1=Y[0xb];x0=t1;}
{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r+0x2e)&0xffffff;}X[tox(t2)]=t1;}
{int t1=Y[0xc];x0=t1;}
{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r+0x2f)&0xffffff;}X[tox(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.m1=m1;S.m2=m2;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;m1=S.m1;m2=S.m2;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_e38_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto Le38;
L128:;SPILL;return;
Le38:;{u32 t1=r1;{u32&r=t1;r=(r+0x75)&0xffffff;}int t2=X[atx(t1)];r2=(t2)&0xffffff;}
{int t1=sx(r2);a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;r5=(181476)&0xffffff;}
if(fz!=0){S.ret=0xe3e;SPILL;S.call(r2,2);if(S.skip){S.skip=0;return;}FILL;}
{u32 t1=r1;{u32&r=t1;r=(r+0x77)&0xffffff;}int t2=X[atx(t1)];r2=(t2)&0xffffff;}
{int t1=sx(r2);a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;r5=(181492)&0xffffff;}
if(fz!=0){S.ret=0xe44;SPILL;S.call(r2,2);if(S.skip){S.skip=0;return;}FILL;}
{u32 t1=r1;{u32&r=t1;r=(r+0x7b)&0xffffff;}int t2=X[atx(t1)];r2=(t2)&0xffffff;}
{int t1=sx(r2);a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;r5=(181538)&0xffffff;}
if(fz!=0){S.ret=0xe4a;SPILL;S.call(r2,2);if(S.skip){S.skip=0;return;}FILL;}
{u32 t1=r1;{u32&r=t1;r=(r+0x7d)&0xffffff;}int t2=X[atx(t1)];r2=(t2)&0xffffff;}
{int t1=sx(r2);a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;r5=(181552)&0xffffff;}
if(fz!=0){S.ret=0xe50;SPILL;S.call(r2,2);if(S.skip){S.skip=0;return;}FILL;}
{u32 t1=r1;{u32&r=t1;r=(r+0x7f)&0xffffff;}int t2=X[atx(t1)];r2=(t2)&0xffffff;}
{int t1=sx(r2);a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;r5=(181566)&0xffffff;}
if(fz!=0){S.ret=0xe56;SPILL;S.call(r2,2);if(S.skip){S.skip=0;return;}FILL;}
{u32 t1=r4;{u32&r=t1;r=(r+0x71)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{int t1=Y[0x3];fz=fe=a;fv=0;r2=(t1)&0xffffff;}
if(fz==0)goto L128;
{int t1=Y[0x8];x0=t1;}
{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r+0x2b)&0xffffff;}X[tox(t2)]=t1;}
{int t1=Y[0x9];x0=t1;}
{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r+0x2c)&0xffffff;}X[tox(t2)]=t1;}
{int t1=Y[0xa];x0=t1;}
{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r+0x2d)&0xffffff;}X[tox(t2)]=t1;}
{int t1=Y[0xb];x0=t1;}
{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r+0x2e)&0xffffff;}X[tox(t2)]=t1;}
{int t1=Y[0xc];x0=t1;}
{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r+0x2f)&0xffffff;}X[tox(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.m1=m1;S.m2=m2;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;m1=S.m1;m2=S.m2;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_e3e_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto Le3e;
L128:;SPILL;return;
Le3e:;{u32 t1=r1;{u32&r=t1;r=(r+0x77)&0xffffff;}int t2=X[atx(t1)];r2=(t2)&0xffffff;}
{int t1=sx(r2);a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;r5=(181492)&0xffffff;}
if(fz!=0){S.ret=0xe44;SPILL;S.call(r2,2);if(S.skip){S.skip=0;return;}FILL;}
{u32 t1=r1;{u32&r=t1;r=(r+0x7b)&0xffffff;}int t2=X[atx(t1)];r2=(t2)&0xffffff;}
{int t1=sx(r2);a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;r5=(181538)&0xffffff;}
if(fz!=0){S.ret=0xe4a;SPILL;S.call(r2,2);if(S.skip){S.skip=0;return;}FILL;}
{u32 t1=r1;{u32&r=t1;r=(r+0x7d)&0xffffff;}int t2=X[atx(t1)];r2=(t2)&0xffffff;}
{int t1=sx(r2);a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;r5=(181552)&0xffffff;}
if(fz!=0){S.ret=0xe50;SPILL;S.call(r2,2);if(S.skip){S.skip=0;return;}FILL;}
{u32 t1=r1;{u32&r=t1;r=(r+0x7f)&0xffffff;}int t2=X[atx(t1)];r2=(t2)&0xffffff;}
{int t1=sx(r2);a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;r5=(181566)&0xffffff;}
if(fz!=0){S.ret=0xe56;SPILL;S.call(r2,2);if(S.skip){S.skip=0;return;}FILL;}
{u32 t1=r4;{u32&r=t1;r=(r+0x71)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{int t1=Y[0x3];fz=fe=a;fv=0;r2=(t1)&0xffffff;}
if(fz==0)goto L128;
{int t1=Y[0x8];x0=t1;}
{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r+0x2b)&0xffffff;}X[tox(t2)]=t1;}
{int t1=Y[0x9];x0=t1;}
{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r+0x2c)&0xffffff;}X[tox(t2)]=t1;}
{int t1=Y[0xa];x0=t1;}
{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r+0x2d)&0xffffff;}X[tox(t2)]=t1;}
{int t1=Y[0xb];x0=t1;}
{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r+0x2e)&0xffffff;}X[tox(t2)]=t1;}
{int t1=Y[0xc];x0=t1;}
{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r+0x2f)&0xffffff;}X[tox(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.m1=m1;S.m2=m2;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;m1=S.m1;m2=S.m2;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_e44_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto Le44;
L128:;SPILL;return;
Le44:;{u32 t1=r1;{u32&r=t1;r=(r+0x7b)&0xffffff;}int t2=X[atx(t1)];r2=(t2)&0xffffff;}
{int t1=sx(r2);a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;r5=(181538)&0xffffff;}
if(fz!=0){S.ret=0xe4a;SPILL;S.call(r2,2);if(S.skip){S.skip=0;return;}FILL;}
{u32 t1=r1;{u32&r=t1;r=(r+0x7d)&0xffffff;}int t2=X[atx(t1)];r2=(t2)&0xffffff;}
{int t1=sx(r2);a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;r5=(181552)&0xffffff;}
if(fz!=0){S.ret=0xe50;SPILL;S.call(r2,2);if(S.skip){S.skip=0;return;}FILL;}
{u32 t1=r1;{u32&r=t1;r=(r+0x7f)&0xffffff;}int t2=X[atx(t1)];r2=(t2)&0xffffff;}
{int t1=sx(r2);a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;r5=(181566)&0xffffff;}
if(fz!=0){S.ret=0xe56;SPILL;S.call(r2,2);if(S.skip){S.skip=0;return;}FILL;}
{u32 t1=r4;{u32&r=t1;r=(r+0x71)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{int t1=Y[0x3];fz=fe=a;fv=0;r2=(t1)&0xffffff;}
if(fz==0)goto L128;
{int t1=Y[0x8];x0=t1;}
{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r+0x2b)&0xffffff;}X[tox(t2)]=t1;}
{int t1=Y[0x9];x0=t1;}
{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r+0x2c)&0xffffff;}X[tox(t2)]=t1;}
{int t1=Y[0xa];x0=t1;}
{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r+0x2d)&0xffffff;}X[tox(t2)]=t1;}
{int t1=Y[0xb];x0=t1;}
{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r+0x2e)&0xffffff;}X[tox(t2)]=t1;}
{int t1=Y[0xc];x0=t1;}
{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r+0x2f)&0xffffff;}X[tox(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.m1=m1;S.m2=m2;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;m1=S.m1;m2=S.m2;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_e4a_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto Le4a;
L128:;SPILL;return;
Le4a:;{u32 t1=r1;{u32&r=t1;r=(r+0x7d)&0xffffff;}int t2=X[atx(t1)];r2=(t2)&0xffffff;}
{int t1=sx(r2);a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;r5=(181552)&0xffffff;}
if(fz!=0){S.ret=0xe50;SPILL;S.call(r2,2);if(S.skip){S.skip=0;return;}FILL;}
{u32 t1=r1;{u32&r=t1;r=(r+0x7f)&0xffffff;}int t2=X[atx(t1)];r2=(t2)&0xffffff;}
{int t1=sx(r2);a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;r5=(181566)&0xffffff;}
if(fz!=0){S.ret=0xe56;SPILL;S.call(r2,2);if(S.skip){S.skip=0;return;}FILL;}
{u32 t1=r4;{u32&r=t1;r=(r+0x71)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{int t1=Y[0x3];fz=fe=a;fv=0;r2=(t1)&0xffffff;}
if(fz==0)goto L128;
{int t1=Y[0x8];x0=t1;}
{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r+0x2b)&0xffffff;}X[tox(t2)]=t1;}
{int t1=Y[0x9];x0=t1;}
{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r+0x2c)&0xffffff;}X[tox(t2)]=t1;}
{int t1=Y[0xa];x0=t1;}
{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r+0x2d)&0xffffff;}X[tox(t2)]=t1;}
{int t1=Y[0xb];x0=t1;}
{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r+0x2e)&0xffffff;}X[tox(t2)]=t1;}
{int t1=Y[0xc];x0=t1;}
{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r+0x2f)&0xffffff;}X[tox(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.m1=m1;S.m2=m2;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;m1=S.m1;m2=S.m2;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_e50_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto Le50;
L128:;SPILL;return;
Le50:;{u32 t1=r1;{u32&r=t1;r=(r+0x7f)&0xffffff;}int t2=X[atx(t1)];r2=(t2)&0xffffff;}
{int t1=sx(r2);a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;r5=(181566)&0xffffff;}
if(fz!=0){S.ret=0xe56;SPILL;S.call(r2,2);if(S.skip){S.skip=0;return;}FILL;}
{u32 t1=r4;{u32&r=t1;r=(r+0x71)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{int t1=Y[0x3];fz=fe=a;fv=0;r2=(t1)&0xffffff;}
if(fz==0)goto L128;
{int t1=Y[0x8];x0=t1;}
{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r+0x2b)&0xffffff;}X[tox(t2)]=t1;}
{int t1=Y[0x9];x0=t1;}
{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r+0x2c)&0xffffff;}X[tox(t2)]=t1;}
{int t1=Y[0xa];x0=t1;}
{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r+0x2d)&0xffffff;}X[tox(t2)]=t1;}
{int t1=Y[0xb];x0=t1;}
{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r+0x2e)&0xffffff;}X[tox(t2)]=t1;}
{int t1=Y[0xc];x0=t1;}
{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r+0x2f)&0xffffff;}X[tox(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.r2=r2;S.r4=r4;S.m2=m2;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;r2=S.r2;r4=S.r4;m2=S.m2;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_e56_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;u32 r2=S.r2;u32 r4=S.r4;u32 m2=S.m2;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto Le56;
L128:;SPILL;return;
Le56:;{u32 t1=r4;{u32&r=t1;r=(r+0x71)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{int t1=Y[0x3];fz=fe=a;fv=0;r2=(t1)&0xffffff;}
if(fz==0)goto L128;
{int t1=Y[0x8];x0=t1;}
{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r+0x2b)&0xffffff;}X[tox(t2)]=t1;}
{int t1=Y[0x9];x0=t1;}
{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r+0x2c)&0xffffff;}X[tox(t2)]=t1;}
{int t1=Y[0xa];x0=t1;}
{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r+0x2d)&0xffffff;}X[tox(t2)]=t1;}
{int t1=Y[0xb];x0=t1;}
{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r+0x2e)&0xffffff;}X[tox(t2)]=t1;}
{int t1=Y[0xc];x0=t1;}
{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r+0x2f)&0xffffff;}X[tox(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.y0=y0;S.r0=r0;S.r1=r1;S.r4=r4;S.r5=r5;S.m0=m0;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;y0=S.y0;r0=S.r0;r1=S.r1;r4=S.r4;r5=S.r5;m0=S.m0;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_e65_2(State& S){
i64 a=S.a;i64 b=S.b;int y0=S.y0;u32 r0=S.r0;u32 r1=S.r1;u32 r4=S.r4;u32 r5=S.r5;u32 m0=S.m0;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{int t1=sx(r5);X[0x2f0c4]=t1;}
{a=0;fz=fe=0;fv=0;r0=(192710)&0xffffff;}
for(int q=11;q>0;q--){{int t1=lim(a);u32 t2=r0;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;}}
{int t1=y0;a=((i64)y0<<32);X[0x6]=t1;}
{set1(a,(int)(a>>32)&(-512));fz=sx(a>>32);fv=0;}
{int t1=sx(r1);X[0x5]=t1;}
{int t1=sx(r4);Y[0x5]=t1;}
{int t1=lim(a);Y[0x6]=t1;}
SPILL;S.call(r5,2);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.y0=y0;S.r0=r0;S.r1=r1;S.r4=r4;S.r5=r5;S.m0=m0;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;y0=S.y0;r0=S.r0;r1=S.r1;r4=S.r4;r5=S.r5;m0=S.m0;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_e67_1(State& S){
i64 a=S.a;i64 b=S.b;int y0=S.y0;u32 r0=S.r0;u32 r1=S.r1;u32 r4=S.r4;u32 r5=S.r5;u32 m0=S.m0;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{a=0;fz=fe=0;fv=0;r0=(192710)&0xffffff;}
for(int q=11;q>0;q--){{int t1=lim(a);u32 t2=r0;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;}}
{int t1=y0;a=((i64)y0<<32);X[0x6]=t1;}
{set1(a,(int)(a>>32)&(-512));fz=sx(a>>32);fv=0;}
{int t1=sx(r1);X[0x5]=t1;}
{int t1=sx(r4);Y[0x5]=t1;}
{int t1=lim(a);Y[0x6]=t1;}
SPILL;S.call(r5,1);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.y0=y0;S.r0=r0;S.r1=r1;S.r4=r4;S.r5=r5;S.m0=m0;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;y0=S.y0;r0=S.r0;r1=S.r1;r4=S.r4;r5=S.r5;m0=S.m0;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_e67_2(State& S){
i64 a=S.a;i64 b=S.b;int y0=S.y0;u32 r0=S.r0;u32 r1=S.r1;u32 r4=S.r4;u32 r5=S.r5;u32 m0=S.m0;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{a=0;fz=fe=0;fv=0;r0=(192710)&0xffffff;}
for(int q=11;q>0;q--){{int t1=lim(a);u32 t2=r0;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;}}
{int t1=y0;a=((i64)y0<<32);X[0x6]=t1;}
{set1(a,(int)(a>>32)&(-512));fz=sx(a>>32);fv=0;}
{int t1=sx(r1);X[0x5]=t1;}
{int t1=sx(r4);Y[0x5]=t1;}
{int t1=lim(a);Y[0x6]=t1;}
SPILL;S.call(r5,2);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.n1=n1;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;n1=S.n1;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_e72_1(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 n1=S.n1;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lcea0=0;
{a=0;fz=fe=0;fv=0;r0=(192710)&0xffffff;}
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
if(fz==0){SPILL;f_2c4d6_1(S);FILL;}
{u32 t1=r1;{u32&r=t1;r=(r+0x74)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0){SPILL;f_2c4e4_1(S);FILL;}
{u32 t1=r1;{u32&r=t1;r=(r+0x76)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0){SPILL;f_2c4f4_1(S);FILL;}
{u32 t1=r1;{u32&r=t1;r=(r+0x7a)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0){SPILL;f_2c522_1(S);FILL;}
{u32 t1=r1;{u32&r=t1;r=(r+0x7c)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0){SPILL;f_2c530_1(S);FILL;}
{u32 t1=r1;{u32&r=t1;r=(r+0x7e)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0){SPILL;f_2c53e_1(S);FILL;}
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
SPILL;S.call(r0,1);return;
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
SPILL;S.call(r0,1);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.n1=n1;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;n1=S.n1;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_e72_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 n1=S.n1;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lcea0=0;
{a=0;fz=fe=0;fv=0;r0=(192710)&0xffffff;}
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
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.y0=y0;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.n1=n1;S.m0=m0;S.m1=m1;S.m2=m2;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;y0=S.y0;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;n1=S.n1;m0=S.m0;m1=S.m1;m2=S.m2;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_ea8_2(State& S){
i64 a=S.a;i64 b=S.b;int y0=S.y0;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 n1=S.n1;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{r1=(r1+n1)&0xffffff;}
{int t1=Y[0x943];r2=(t1)&0xffffff;}
{int t1=X[0x5];r1=(t1)&0xffffff;}
{int t1=Y[0x5];r4=(t1)&0xffffff;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2-1)&0xffffff;r0=(t2)&0xffffff;}

{int t1=X[0x6];y0=t1;}
{int t1=y0;b=0;fz=fe=0;fv=0;a=(i64)(t1)<<32;}
SPILL;S.call(r0,2);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_eb2_2(State& S){
i64 a=S.a;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{SPILL;f_119(S);FILL;}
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
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.n0=n0;S.n1=n1;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;n0=S.n0;n1=S.n1;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_ec7_1(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 n0=S.n0;u32 n1=S.n1;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{int t1=Y[0x5];r4=(t1)&0xffffff;}
{int t1=X[0x5];r1=(t1)&0xffffff;}

{int t1=sx(r1);r0=(t1)&0xffffff;}
{int t1=X[0x2caf2];a=(i64)(t1)<<32;}
{{u64 q=((i64)513<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}

{int t1=lim(a);X[0x2caf2]=t1;}
{r1=(r1+n1)&0xffffff;}
{SPILL;f_119(S);FILL;}
{u32 t1=r4;{u32&r=t1;r=(r+0x80)&0xffffff;}int t2=X[aty(t1)];n0=(t2)&0xffffff;}
{u32 t1=r1;{u32&r=t1;r=(r+0x80)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=X[0x943];x1=t1;}
{int t1=Y[0x6];y0=t1;}
{r0=(r0+n0)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x8c)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{{i64 s=a;int n=3;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;}
{fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;}
{u32 t1=r0;{u32&r=t1;r=(r+0x8b)&0xffffff;}int t2=X[atx(t1)];r2=(t2)&0xffffff;}
{{i64 s=a;int n=3;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{b=rnd(b,0);fv=0;fz=fe=b;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=lim(b);u32 t2=r0;{u32&r=t2;r=(r+0x8c)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2-1)&0xffffff;r0=(t2)&0xffffff;}
{int t1=lim(a);y0=t1;}
{int t1=X[0x5];a=((i64)y0<<32);r1=(t1)&0xffffff;}
{int t1=Y[0x5];r4=(t1)&0xffffff;}
SPILL;S.call(r0,1);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.n0=n0;S.n1=n1;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;n0=S.n0;n1=S.n1;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_ec7_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 n0=S.n0;u32 n1=S.n1;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{int t1=Y[0x5];r4=(t1)&0xffffff;}
{int t1=X[0x5];r1=(t1)&0xffffff;}

{int t1=sx(r1);r0=(t1)&0xffffff;}
{int t1=X[0x2caf2];a=(i64)(t1)<<32;}
{{u64 q=((i64)513<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}

{int t1=lim(a);X[0x2caf2]=t1;}
{r1=(r1+n1)&0xffffff;}
{SPILL;f_119(S);FILL;}
{u32 t1=r4;{u32&r=t1;r=(r+0x80)&0xffffff;}int t2=X[aty(t1)];n0=(t2)&0xffffff;}
{u32 t1=r1;{u32&r=t1;r=(r+0x80)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=X[0x943];x1=t1;}
{int t1=Y[0x6];y0=t1;}
{r0=(r0+n0)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x8c)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{{i64 s=a;int n=3;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;}
{fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;}
{u32 t1=r0;{u32&r=t1;r=(r+0x8b)&0xffffff;}int t2=X[atx(t1)];r2=(t2)&0xffffff;}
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
#define SPILL S.x0=x0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL x0=S.x0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_27f40(State& S){
int x0=S.x0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{x0=242688;}
{int t1=x0;X[0x2c9b6]=t1;}
{int t1=x0;X[0x2c9b7]=t1;}
{SPILL;f_280a2(S);FILL;}
{SPILL;f_2c4d0(S);FILL;}
{SPILL;f_2c6f9(S);FILL;}
{SPILL;f_29725(S);FILL;}
{SPILL;f_2935d(S);FILL;}
{SPILL;f_2bb51(S);FILL;}
{SPILL;f_2b09f(S);FILL;}
{SPILL;f_2af46(S);FILL;}
{SPILL;f_2b7c8(S);FILL;}
{SPILL;f_283c2(S);FILL;}
{SPILL;f_2bb51(S);FILL;}
{SPILL;f_282a3(S);FILL;}
{SPILL;f_285e8(S);FILL;}
{SPILL;f_29e97(S);FILL;}
{SPILL;f_29407(S);FILL;}
{SPILL;f_2873f(S);FILL;}
{SPILL;f_2b297(S);FILL;}
{SPILL;f_2a831(S);FILL;}
{SPILL;f_298e4(S);FILL;}
{SPILL;f_27f78(S);FILL;}
{SPILL;f_2839f(S);FILL;}
{SPILL;f_2bf6d(S);FILL;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_27f78(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.y0=y0;S.r0=r0;S.m0=m0;S.m1=m1;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;y0=S.y0;r0=S.r0;m0=S.m0;m1=S.m1;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_27f82_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int y0=S.y0;u32 r0=S.r0;u32 m0=S.m0;u32 m1=S.m1;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L27f82;
L128:;SPILL;return;
L27f79:;{int t1=X[0x2c9ad];a=(i64)(t1)<<32;}
{int t1=X[0x2c9ac];x0=t1;}
{int t1=X[0x2c987];{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x0=t1;}
if(fz==0)goto L128;
{int t1=x0;X[0x2c988]=t1;}
L27f82:;{int t1=X[0x2c9ad];a=(i64)(t1)<<32;}
{int t1=X[0x2c9ac];x0=t1;}
{int t1=lim(a);{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;r0=(t1)&0xffffff;}
if(fz==0)goto L27fa8;
{m0=(255)&0xffffff;}



{u32 t1=r0;int t2=X[atx(t1)];r0=modu(r0,sx(1),0xff);b=(i64)(t2)<<32;}
{int t1=sx(r0);X[0x2c9ad]=t1;}
{int t1=sx(m1);m0=(t1)&0xffffff;}
{a=(i64)(((u64)b>>48&0xffull)<<8);fc=0;fv=0;fz=fe=a;}
{{i64 s=a;int n=40;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{int t1=lim(b);X[0x2c98e]=t1;}
{int t1=sx(a>>32);y0=t1;}
{SPILL;f_27fb0_2(S);FILL;}
{int t1=X[0x2c98e];b=(i64)(t1)<<32;}
{a=(i64)(((u64)b>>40&0xffull)<<8);fc=0;fv=0;fz=fe=a;}
{{i64 s=a;int n=40;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}

{int t1=sx(a>>32);y0=t1;}
{SPILL;f_27fb0_2(S);FILL;}
{int t1=X[0x2c98e];b=(i64)(t1)<<32;}
{a=(i64)(((u64)b>>32&0xffull)<<8);fc=0;fv=0;fz=fe=a;}
{{i64 s=a;int n=40;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}

{int t1=sx(a>>32);y0=t1;}
{SPILL;f_27fb0_2(S);FILL;}
goto L27f82;
L27fa8:;{int t1=X[0x2c986];a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;x0=163714;}
{int t1=x0;X[0x2c989]=t1;}
if(fz==0)goto L27fbf;
SPILL;return;
L27fbf:;{int t1=X[0x2c9ab];a=(i64)(t1)<<32;}
{int t1=X[0x2c9aa];x0=t1;}
{int t1=X[0x2c988];{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x0=t1;}
if(fz==0)goto L128;
{int t1=x0;X[0x2c987]=t1;}
L27fc8:;{int t1=X[0x2c9ab];b=0;fz=fe=0;fv=0;a=(i64)(t1)<<32;}
{int t1=X[0x2c9aa];x0=t1;}
{int t1=lim(a);{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;r0=(t1)&0xffffff;}
if(fz==0)goto L27fda;
{m0=(63)&0xffffff;}
{x0=-65536;}
{int t1=lim(b);X[0x2c98f]=t1;}
{u32 t1=r0;int t2=X[atx(t1)];r0=modu(r0,sx(1),0x3f);a=(i64)(t2)<<32;}
{set1(a,(int)(a>>32)&(x0));fz=sx(a>>32);fv=0;}
{int t1=sx(r0);X[0x2c9ab]=t1;}
{int t1=sx(m1);m0=(t1)&0xffffff;}
{int t1=lim(a);y0=t1;}
{SPILL;f_27fe2_2(S);FILL;}
goto L27fc8;
L27fda:;{int t1=X[0x2c985];a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;x0=163784;}
{int t1=x0;X[0x2c989]=t1;}
if((fz==0||(fz<0)!=fv))goto L27f79;
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.y0=y0;S.r2=r2;S.m2=m2;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;y0=S.y0;r2=S.r2;m2=S.m2;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_27fb0_2(State& S){
i64 a=S.a;int y0=S.y0;u32 r2=S.r2;u32 m2=S.m2;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{int t1=X[0x2c987];a=((i64)y0<<32);r2=(t1)&0xffffff;}
{int t1=y0;fz=fe=a;fv=0;X[0x2c984]=t1;}
if((fz<0)==fv){S.ret=0x27fb5;SPILL;S.call(r2,2);if(S.skip){S.skip=0;return;}FILL;}
{int t1=X[0x2c984];a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;}
if((fz<0)!=fv){S.ret=0x27fb9;SPILL;f_27fed_2(S);if(S.skip){S.skip=0;return;}FILL;}
{int t1=X[0x2c9bb];a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;}
if((fz!=0&&(fz<0)==fv))goto L280c5;
SPILL;return;
L280c5:;{SPILL;f_280f9_1(S);FILL;}
{int t1=X[0x2c984];y0=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.y0=y0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;y0=S.y0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_27fb5_2(State& S){
i64 a=S.a;int y0=S.y0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{int t1=X[0x2c984];a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;}
if((fz<0)!=fv){S.ret=0x27fb9;SPILL;f_27fed_2(S);if(S.skip){S.skip=0;return;}FILL;}
{int t1=X[0x2c9bb];a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;}
if((fz!=0&&(fz<0)==fv))goto L280c5;
SPILL;return;
L280c5:;{SPILL;f_280f9_1(S);FILL;}
{int t1=X[0x2c984];y0=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_27fbe_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.y0=y0;S.r0=r0;S.m0=m0;S.m1=m1;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;y0=S.y0;r0=S.r0;m0=S.m0;m1=S.m1;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_27fc8_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int y0=S.y0;u32 r0=S.r0;u32 m0=S.m0;u32 m1=S.m1;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L27fc8;
L128:;SPILL;return;
L27f79:;{int t1=X[0x2c9ad];a=(i64)(t1)<<32;}
{int t1=X[0x2c9ac];x0=t1;}
{int t1=X[0x2c987];{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x0=t1;}
if(fz==0)goto L128;
{int t1=x0;X[0x2c988]=t1;}
L27f82:;{int t1=X[0x2c9ad];a=(i64)(t1)<<32;}
{int t1=X[0x2c9ac];x0=t1;}
{int t1=lim(a);{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;r0=(t1)&0xffffff;}
if(fz==0)goto L27fa8;
{m0=(255)&0xffffff;}



{u32 t1=r0;int t2=X[atx(t1)];r0=modu(r0,sx(1),0xff);b=(i64)(t2)<<32;}
{int t1=sx(r0);X[0x2c9ad]=t1;}
{int t1=sx(m1);m0=(t1)&0xffffff;}
{a=(i64)(((u64)b>>48&0xffull)<<8);fc=0;fv=0;fz=fe=a;}
{{i64 s=a;int n=40;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{int t1=lim(b);X[0x2c98e]=t1;}
{int t1=sx(a>>32);y0=t1;}
{SPILL;f_27fb0_2(S);FILL;}
{int t1=X[0x2c98e];b=(i64)(t1)<<32;}
{a=(i64)(((u64)b>>40&0xffull)<<8);fc=0;fv=0;fz=fe=a;}
{{i64 s=a;int n=40;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}

{int t1=sx(a>>32);y0=t1;}
{SPILL;f_27fb0_2(S);FILL;}
{int t1=X[0x2c98e];b=(i64)(t1)<<32;}
{a=(i64)(((u64)b>>32&0xffull)<<8);fc=0;fv=0;fz=fe=a;}
{{i64 s=a;int n=40;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}

{int t1=sx(a>>32);y0=t1;}
{SPILL;f_27fb0_2(S);FILL;}
goto L27f82;
L27fa8:;{int t1=X[0x2c986];a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;x0=163714;}
{int t1=x0;X[0x2c989]=t1;}
if(fz==0)goto L27fbf;
SPILL;return;
L27fbf:;{int t1=X[0x2c9ab];a=(i64)(t1)<<32;}
{int t1=X[0x2c9aa];x0=t1;}
{int t1=X[0x2c988];{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x0=t1;}
if(fz==0)goto L128;
{int t1=x0;X[0x2c987]=t1;}
L27fc8:;{int t1=X[0x2c9ab];b=0;fz=fe=0;fv=0;a=(i64)(t1)<<32;}
{int t1=X[0x2c9aa];x0=t1;}
{int t1=lim(a);{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;r0=(t1)&0xffffff;}
if(fz==0)goto L27fda;
{m0=(63)&0xffffff;}
{x0=-65536;}
{int t1=lim(b);X[0x2c98f]=t1;}
{u32 t1=r0;int t2=X[atx(t1)];r0=modu(r0,sx(1),0x3f);a=(i64)(t2)<<32;}
{set1(a,(int)(a>>32)&(x0));fz=sx(a>>32);fv=0;}
{int t1=sx(r0);X[0x2c9ab]=t1;}
{int t1=sx(m1);m0=(t1)&0xffffff;}
{int t1=lim(a);y0=t1;}
{SPILL;f_27fe2_2(S);FILL;}
goto L27fc8;
L27fda:;{int t1=X[0x2c985];a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;x0=163784;}
{int t1=x0;X[0x2c989]=t1;}
if((fz==0||(fz<0)!=fv))goto L27f79;
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.y0=y0;S.r2=r2;S.m2=m2;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;y0=S.y0;r2=S.r2;m2=S.m2;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_27fe2_2(State& S){
i64 a=S.a;int y0=S.y0;u32 r2=S.r2;u32 m2=S.m2;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L27fe2;
L128:;SPILL;return;
L27fe2:;{int t1=X[0x2c987];a=((i64)y0<<32);r2=(t1)&0xffffff;}
{int t1=y0;fz=fe=a;fv=0;X[0x2c984]=t1;}
if((fz<0)==fv){S.ret=0x27fe7;SPILL;S.call(r2,2);if(S.skip){S.skip=0;return;}FILL;}
{int t1=X[0x2c984];a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;}
if((fz<0)!=fv){S.ret=0x27feb;SPILL;f_27fed_2(S);if(S.skip){S.skip=0;return;}FILL;}
goto L280c0;
L280c0:;{int t1=X[0x2f024];a=(i64)(t1)<<32;}
{int t1=X[0x2c984];fz=fe=a;fv=0;y0=t1;}
if(fz==0)goto L128;
{SPILL;f_280f9_1(S);FILL;}
{int t1=X[0x2c984];y0=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.y0=y0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;y0=S.y0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_27fe7_2(State& S){
i64 a=S.a;int y0=S.y0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L27fe7;
L128:;SPILL;return;
L27fe7:;{int t1=X[0x2c984];a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;}
if((fz<0)!=fv){S.ret=0x27feb;SPILL;f_27fed_2(S);if(S.skip){S.skip=0;return;}FILL;}
goto L280c0;
L280c0:;{int t1=X[0x2f024];a=(i64)(t1)<<32;}
{int t1=X[0x2c984];fz=fe=a;fv=0;y0=t1;}
if(fz==0)goto L128;
{SPILL;f_280f9_1(S);FILL;}
{int t1=X[0x2c984];y0=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.y0=y0;S.r2=r2;S.m2=m2;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;y0=S.y0;r2=S.r2;m2=S.m2;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_27fed_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int y0=S.y0;u32 r2=S.r2;u32 m2=S.m2;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{a=((i64)y0<<32);x0=-1048576;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)==fv)goto L28069;
{x0=65536;}
{int t1=x0;X[0x2c985]=t1;}
{a=((i64)y0<<32);x0=-4194304;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=2097152;}
if((fz<0)!=fv)goto L28000;
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=1048576;}
if((fz<0)!=fv)goto L27ff9;
goto L28000;
L27ff9:;{int t1=y0;X[0x2c980]=t1;}
{x0=163860;}
{int t1=x0;X[0x2c987]=t1;}
SPILL;return;
L28000:;{int t1=y0;X[0x2c980]=t1;}
{x0=163849;}
{int t1=x0;X[0x2c987]=t1;}
SPILL;return;
L28069:;{set1(a,(int)(a>>32)&(983040));fz=sx(a>>32);fv=0;}
{b=(i64)(182680)<<32;}
{int t1=sx(a>>32);x0=t1;}
{fv=__builtin_add_overflow(b,((i64)x0*128<<9),&b);fz=fe=b;}

{int t1=lim(b);r2=(t1)&0xffffff;}



{int t1=X[aty(r2)];r2=(t1)&0xffffff;}



SPILL;S.call(r2,2);return;
}
#undef SPILL
#undef FILL
#define SPILL S.x0=x0;S.y0=y0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL x0=S.x0;y0=S.y0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_28007_2(State& S){
int x0=S.x0;int y0=S.y0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{SPILL;f_280b9_2(S);FILL;}
{int t1=y0;X[0x2c981]=t1;}
{x0=163863;}
{int t1=x0;X[0x2c985]=t1;}
{int t1=x0;X[0x2c987]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.x0=x0;S.y0=y0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL x0=S.x0;y0=S.y0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_28009_2(State& S){
int x0=S.x0;int y0=S.y0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{int t1=y0;X[0x2c981]=t1;}
{x0=163863;}
{int t1=x0;X[0x2c985]=t1;}
{int t1=x0;X[0x2c987]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_28012_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L28012;
L128:;SPILL;return;
L28012:;{SPILL;f_280b9_2(S);FILL;}
{x0=163858;}
goto L28019;
L28019:;{int t1=x0;a=0;fz=fe=0;fv=0;X[0x2c987]=t1;}
{int t1=X[0x2c981];y1=t1;}
{int t1=X[0x2c980];b=(i64)(t1)<<32;}
{int t1=lim(a);X[0x2c985]=t1;}
{S.ret=0x28023;SPILL;f_28e88_2(S);if(S.skip){S.skip=0;return;}FILL;}
{int t1=y1;X[0x2c982]=t1;}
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
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_28014_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L28014;
L128:;SPILL;return;
L28014:;{x0=163858;}
goto L28019;
L28019:;{int t1=x0;a=0;fz=fe=0;fv=0;X[0x2c987]=t1;}
{int t1=X[0x2c981];y1=t1;}
{int t1=X[0x2c980];b=(i64)(t1)<<32;}
{int t1=lim(a);X[0x2c985]=t1;}
{S.ret=0x28023;SPILL;f_28e88_2(S);if(S.skip){S.skip=0;return;}FILL;}
{int t1=y1;X[0x2c982]=t1;}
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
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_28017_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L28017;
L128:;SPILL;return;
L28017:;{x0=163847;}
{int t1=x0;a=0;fz=fe=0;fv=0;X[0x2c987]=t1;}
{int t1=X[0x2c981];y1=t1;}
{int t1=X[0x2c980];b=(i64)(t1)<<32;}
{int t1=lim(a);X[0x2c985]=t1;}
{S.ret=0x28023;SPILL;f_28e88_2(S);if(S.skip){S.skip=0;return;}FILL;}
{int t1=y1;X[0x2c982]=t1;}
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
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_28023_1(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L28023;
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
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_28023_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L28023;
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
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_28079_2(State& S){
i64 a=S.a;int x0=S.x0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{a=0;fz=fe=0;fv=0;x0=65536;}
{int t1=x0;X[0x2c990]=t1;}
{int t1=lim(a);X[0x2c98f]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.b=b;S.x0=x0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL b=S.b;x0=S.x0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_280a2(State& S){
i64 b=S.b;int x0=S.x0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L280a2;
L112:;{b=0;fz=fe=0;fv=0;x0=296;}
{int t1=x0;X[0x2c987]=t1;}
{int t1=lim(b);X[0x2c985]=t1;}
SPILL;return;
L280a2:;;
;
{int v=S.pread(0xffffc4);fc=v>>6&1;}
goto L112;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_280a9_1(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L280a9;
L128:;SPILL;return;
L280a9:;{int t1=X[0x2c9bc];a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;}
if(fz!=0){SPILL;f_281b6_1(S);FILL;}
{int t1=X[0x2c9b8];a=(i64)(t1)<<32;}
{{u64 q=((i64)1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{b=0;fz=fe=0;fv=0;x0=375;}
{int t1=lim(a);{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;X[0x2c9b8]=t1;}
if(fz!=0)goto L128;
{int t1=lim(b);X[0x2c9ba]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_280ae_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L280ae;
L128:;SPILL;return;
L280ae:;{int t1=X[0x2c9b8];a=(i64)(t1)<<32;}
{{u64 q=((i64)1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{b=0;fz=fe=0;fv=0;x0=375;}
{int t1=lim(a);{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;X[0x2c9b8]=t1;}
if(fz!=0)goto L128;
{int t1=lim(b);X[0x2c9ba]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.y0=y0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;y0=S.y0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_280b9_2(State& S){
i64 a=S.a;int y0=S.y0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L280b9;
L128:;SPILL;return;
L280b9:;{int t1=X[0x2f024];a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;}
if(fz==0)goto L128;
{int t1=X[0x2c980];y0=t1;}
goto L280c5;
L280c5:;{SPILL;f_280f9_1(S);FILL;}
{int t1=X[0x2c984];y0=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.y0=y0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;y0=S.y0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_280c0_2(State& S){
i64 a=S.a;int y0=S.y0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L280c0;
L128:;SPILL;return;
L280c0:;{int t1=X[0x2f024];a=(i64)(t1)<<32;}
{int t1=X[0x2c984];fz=fe=a;fv=0;y0=t1;}
if(fz==0)goto L128;
{SPILL;f_280f9_1(S);FILL;}
{int t1=X[0x2c984];y0=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_280c9_2(State& S){
i64 a=S.a;int x0=S.x0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a;}

{int t1=lim(a);X[0x2c9bb]=t1;}
if(fz==0)goto L28781;
SPILL;return;
L28781:;{a=0;fz=fe=0;fv=0;x0=296;}
{int t1=x0;X[0x2c987]=t1;}
{int t1=lim(a);X[0x2c986]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.m0=m0;S.m1=m1;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;m0=S.m0;m1=S.m1;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_280d0_1(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 m0=S.m0;u32 m1=S.m1;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L280d0;
L128:;SPILL;return;
L280d0:;{b=(i64)(-7340032)<<32;}
goto L280e4;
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
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.m0=m0;S.m1=m1;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;m0=S.m0;m1=S.m1;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_280d2_1(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 m0=S.m0;u32 m1=S.m1;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L280d2;
L128:;SPILL;return;
L280d2:;{b=(i64)(-7340032)<<32;}
{y0=0;}
goto L280e4;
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
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.m0=m0;S.m1=m1;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;m0=S.m0;m1=S.m1;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_280d5_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 m0=S.m0;u32 m1=S.m1;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L280d5;
L128:;SPILL;return;
L280d5:;
{int t1=X[0x2f018];y1=t1;}
goto L280dc;
L280dc:;{int t1=X[0x2f0c3];a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;}
if(fz==0)goto L128;
{b=(i64)(-5242880)<<32;}
{int t1=X[0x2cb2d];y0=t1;}
goto L280e4;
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
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.m0=m0;S.m1=m1;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;m0=S.m0;m1=S.m1;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_280d9_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 m0=S.m0;u32 m1=S.m1;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L280d9;
L128:;SPILL;return;
L280d9:;
{int t1=X[0x2f01a];y1=t1;}
{int t1=X[0x2f0c3];a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;}
if(fz==0)goto L128;
{b=(i64)(-5242880)<<32;}
{int t1=X[0x2cb2d];y0=t1;}
goto L280e4;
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
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.m0=m0;S.m1=m1;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;m0=S.m0;m1=S.m1;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_280e4_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 m0=S.m0;u32 m1=S.m1;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L280e4;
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
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.m0=m0;S.m1=m1;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;m0=S.m0;m1=S.m1;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_280ef_1(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 m0=S.m0;u32 m1=S.m1;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L280ef;
L128:;SPILL;return;
L280ef:;{int t1=y0;X[0x2c983]=t1;}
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
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.x1=x1;S.y0=y0;S.r0=r0;S.m0=m0;S.m1=m1;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;x1=S.x1;y0=S.y0;r0=S.r0;m0=S.m0;m1=S.m1;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_280f9_1(State& S){
i64 a=S.a;int x0=S.x0;int x1=S.x1;int y0=S.y0;u32 r0=S.r0;u32 m0=S.m0;u32 m1=S.m1;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L280f9;
L128:;SPILL;return;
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
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.y0=y0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;y0=S.y0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_28114_2(State& S){
i64 a=S.a;int x0=S.x0;int y0=S.y0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L28114;
L128:;SPILL;return;
L28114:;{a=((i64)y0<<32);x0=65536;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0)goto L128;
{int t1=X[0x2c985];a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;}
if((fz<0)!=fv)goto L128;
{y0=-1048576;}
{SPILL;f_280f9_1(S);FILL;}
{y0=8257536;}
{SPILL;f_280f9_1(S);FILL;}
{int t1=X[0x2cb30];y0=t1;}
{SPILL;f_280f9_1(S);FILL;}
{y0=393216;}
{SPILL;f_280f9_1(S);FILL;}
{y0=131072;}
{SPILL;f_280f9_1(S);FILL;}
{y0=0;}
{SPILL;f_280f9_1(S);FILL;}
{y0=2097152;}
{SPILL;f_280f9_1(S);FILL;}
{y0=3342336;}
{SPILL;f_280f9_1(S);FILL;}
{y0=0;}
{SPILL;f_280f9_1(S);FILL;}
{y0=65536;}
{SPILL;f_280f9_1(S);FILL;}
{y0=0;}
{SPILL;f_280f9_1(S);FILL;}
{y0=0;}
{SPILL;f_280f9_1(S);FILL;}
{y0=3407872;}
{SPILL;f_280f9_1(S);FILL;}
{y0=3014656;}
{SPILL;f_280f9_1(S);FILL;}
{y0=3145728;}
{SPILL;f_280f9_1(S);FILL;}
{y0=7864320;}
{SPILL;f_280f9_1(S);FILL;}
{y0=-589824;}
{SPILL;f_280f9_1(S);FILL;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.n2=n2;S.m0=m0;S.m1=m1;S.m2=m2;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;n2=S.n2;m0=S.m0;m1=S.m1;m2=S.m2;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_28158_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 n2=S.n2;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc2817f=0;
goto L28158;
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
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.n2=n2;S.m0=m0;S.m1=m1;S.m2=m2;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;n2=S.n2;m0=S.m0;m1=S.m1;m2=S.m2;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2815c_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 n2=S.n2;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc2817f=0;
goto L2815c;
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
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.n2=n2;S.m0=m0;S.m1=m1;S.m2=m2;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;n2=S.n2;m0=S.m0;m1=S.m1;m2=S.m2;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_281b6_1(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 n2=S.n2;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc28204=0;int lc2817f=0;
goto L281b6;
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
L2815c:;{int t1=X[0x2f026];a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;}
if(fz==0)goto L128;
L28160:;{int t1=X[0x2cb2b];a=(i64)(t1)<<32;}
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
L281b6:;{int t1=X[0x2c9bc];a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;x0=65536;}
if((fz<0)!=fv)goto L28215;
{int v=S.pread(0xffffc2);fc=v>>1&1;}
if(fc)goto L128;
{int t1=X[0x2ef3a];{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=t1;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}

{int t1=lim(a);X[0x2c9bc]=t1;}
if((fz!=0&&(fz<0)==fv))goto L128;
{int t1=x0;X[0x2c9bc]=t1;}
L281c6:;{int t1=X[0x2cb28];r2=(t1)&0xffffff;}
{int t1=X[0x2cb2c];a=(i64)(t1)<<32;}
{int t1=X[0x2cb2b];b=(i64)(t1)<<32;}
{x0=65536;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=8323072;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x0=7405568;}
if((fz==0||(fz<0)!=fv))goto L281d4;
{a=0;fz=fe=0;fv=0;r2=(192052)&0xffffff;}
{int t1=x0;X[0x2cb2b]=t1;}
L281d4:;{int t1=lim(a);X[0x2cb2c]=t1;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2+1)&0xffffff;y0=t2;}
{r2=(r2+1)&0xffffff;}
{int t1=sx(r2);X[0x2cb28]=t1;}
{r2=(r2-1)&0xffffff;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2-1)&0xffffff;b=(i64)(t2)<<32;}
{int t1=y0;X[0x2cb2d]=t1;}
{x0=164893;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;x0=181150;}
if(fz==0)goto L28211;
{{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;x0=181152;}
if(fz==0)goto L281c6;
{{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;x0=181154;}
if(fz==0)goto L281c6;
{{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;x0=181155;}
if(fz==0)goto L281c6;
{{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;x0=170364;}
if(fz==0)goto L281c6;
{{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;x0=170375;}
if(fz==0)goto L281c6;
{{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;x0=168182;}
if(fz==0)goto L281c6;
{{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;x0=179930;}
if(fz==0)goto L281c6;
{{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if(fz==0)goto L281c6;
{int t1=X[0x2c9be];a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;}
if(fz!=0)goto L2820f;
{r2=(192662)&0xffffff;}
{int t1=X[0x2cb2b];y1=t1;}
{int t1=X[0x2cb2c];y0=t1;}
lc28204=11;if(!lc28204)goto L28210;
L28206:;{u32 t1=r2;int t2=X[atx(t1)];r2=(r2+1)&0xffffff;x1=t2;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2+1)&0xffffff;a=(i64)(t2)<<32;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2+1)&0xffffff;{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;a=(i64)(t2)<<32;}
if(fz!=0)goto L2820f;
{{u64 q=((i64)y0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0)goto L2820f;
lc28204=1;

SPILL;return;
L2820f:; E28204:if(--lc28204>0)goto L28206;
L28210:;goto L28160;
L28211:;{x0=0;}
{int t1=x0;X[0x2c9bc]=t1;}
SPILL;return;
L28215:;{int t1=X[0x2c986];a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;}
if(fz!=0)goto L128;
{int t1=X[0x2ef3a];x0=t1;}
{int t1=x0;X[0x2c9bc]=t1;}
{x0=191796;}
{int t1=x0;X[0x2cb28]=t1;}
{x0=7340032;}
{int t1=x0;X[0x2cb2b]=t1;}
{x0=-65536;}
{int t1=x0;X[0x2cb2c]=t1;}
goto L281c6;
}
#undef SPILL
#undef FILL
#define SPILL S.y0=y0;S.r0=r0;S.m0=m0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL y0=S.y0;r0=S.r0;m0=S.m0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_28228(State& S){
int y0=S.y0;u32 r0=S.r0;u32 m0=S.m0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{int v=S.pread(0xffffc2);fc=v>>1&1;}
{int t1=X[0x2c9b7];r0=(t1)&0xffffff;}
{m0=(319)&0xffffff;}
{y0=-589824;}


{int t1=y0;u32 t2=r0;{u32&r=t2;r=modu(r,-sx(1),0x13f);}r0=t2;X[tox(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.r0=r0;S.n0=n0;S.m0=m0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;r0=S.r0;n0=S.n0;m0=S.m0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2826d_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;u32 r0=S.r0;u32 n0=S.n0;u32 m0=S.m0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc29155=0;
goto L2826d;
L128:;SPILL;return;
L2826d:;
{x0=1048576;}
{int t1=X[0x2c9be];{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;b=(i64)(t1)<<32;}
if((fz<0)==fv)goto L128;
{int t1=lim(a);fz=fe=b;fv=0;X[0x2c9bd]=t1;}
if(fz!=0)goto L29150;
SPILL;return;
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
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_28276_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.r0=r0;S.r1=r1;S.n0=n0;S.m0=m0;S.m1=m1;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;r0=S.r0;r1=S.r1;n0=S.n0;m0=S.m0;m1=S.m1;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_28277_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;u32 r0=S.r0;u32 r1=S.r1;u32 n0=S.n0;u32 m0=S.m0;u32 m1=S.m1;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc29144=0;
goto L28277;
L128:;SPILL;return;
L28277:;
{S.ret=0x28279;SPILL;f_dc0_2(S);if(S.skip){S.skip=0;return;}FILL;}
{SPILL;f_2bf3a_2(S);FILL;}
{{u64 q=((i64)1048576<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)==fv)goto L128;
{u32 t1=r1;{u32&r=t1;r=(r-0x3f)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0)goto L128;
{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r-0x3f)&0xffffff;}X[tox(t2)]=t1;}
goto L2913a;
L2913a:;{SPILL;f_2bb48_2(S);FILL;}
{SPILL;f_2a1b0_2(S);FILL;}
{r0=(22)&0xffffff;}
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
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.r0=r0;S.r1=r1;S.r4=r4;S.n0=n0;S.m0=m0;S.m1=m1;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;r0=S.r0;r1=S.r1;r4=S.r4;n0=S.n0;m0=S.m0;m1=S.m1;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_28284_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;u32 r0=S.r0;u32 r1=S.r1;u32 r4=S.r4;u32 n0=S.n0;u32 m0=S.m0;u32 m1=S.m1;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc29144=0;
{set1(a,(int)(a>>32)&(65536));fz=sx(a>>32);fv=0;}

{S.ret=0x28288;SPILL;f_dc0_2(S);if(S.skip){S.skip=0;return;}FILL;}
{SPILL;f_2beec_2(S);FILL;}
{int t1=lim(a);u32 t2=r4;{u32&r=t2;r=(r-0x3f)&0xffffff;}X[toy(t2)]=t1;}
{fz=fe=a;fv=0;}
if(fz==0)goto L2913a;
{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r-0x40)&0xffffff;}X[tox(t2)]=t1;}
SPILL;return;
L2913a:;{SPILL;f_2bb48_2(S);FILL;}
{SPILL;f_2a1b0_2(S);FILL;}
{r0=(22)&0xffffff;}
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
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.r0=r0;S.r1=r1;S.r4=r4;S.n0=n0;S.m0=m0;S.m1=m1;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;r0=S.r0;r1=S.r1;r4=S.r4;n0=S.n0;m0=S.m0;m1=S.m1;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_28286_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;u32 r0=S.r0;u32 r1=S.r1;u32 r4=S.r4;u32 n0=S.n0;u32 m0=S.m0;u32 m1=S.m1;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc29144=0;

{S.ret=0x28288;SPILL;f_dc0_2(S);if(S.skip){S.skip=0;return;}FILL;}
{SPILL;f_2beec_2(S);FILL;}
{int t1=lim(a);u32 t2=r4;{u32&r=t2;r=(r-0x3f)&0xffffff;}X[toy(t2)]=t1;}
{fz=fe=a;fv=0;}
if(fz==0)goto L2913a;
{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r-0x40)&0xffffff;}X[tox(t2)]=t1;}
SPILL;return;
L2913a:;{SPILL;f_2bb48_2(S);FILL;}
{SPILL;f_2a1b0_2(S);FILL;}
{r0=(22)&0xffffff;}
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
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.r1=r1;S.m1=m1;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;r1=S.r1;m1=S.m1;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2828e_2(State& S){
i64 a=S.a;u32 r1=S.r1;u32 m1=S.m1;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r-0x40)&0xffffff;}X[tox(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.n2=n2;S.m0=m0;S.m1=m1;S.m2=m2;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;n2=S.n2;m0=S.m0;m1=S.m1;m2=S.m2;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_28290_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 n2=S.n2;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc2817f=0;
goto L28290;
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
L28290:;
{a=(i64)(182720)<<32;}
{fv=__builtin_add_overflow(a,((i64)y0*128<<9),&a);fz=fe=a;}
{x0=182736;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz!=0&&(fz<0)==fv)){a=((i64)x0<<32);}

{int t1=lim(a);r0=(t1)&0xffffff;}



{int t1=X[atx(r0)];r1=(t1)&0xffffff;}

{int t1=sx(r1);X[0x2c9bf]=t1;}
goto L28158;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.r1=r1;S.r2=r2;S.m1=m1;S.m2=m2;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;r1=S.r1;r2=S.r2;m1=S.m1;m2=S.m2;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_282a3(State& S){
i64 a=S.a;u32 r1=S.r1;u32 r2=S.r2;u32 m1=S.m1;u32 m2=S.m2;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc282a5=0;
{a=0;fz=fe=0;fv=0;r2=(182720)&0xffffff;}
lc282a5=16;if(!lc282a5)goto L282ac;
L282a7:;{u32 t1=r2;int t2=X[atx(t1)];r2=(r2+1)&0xffffff;r1=(t2)&0xffffff;}
{SPILL;f_119(S);FILL;}
{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r-0x3f)&0xffffff;}X[tox(t2)]=t1;}
{{u64 q=((i64)65536<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;} E282a5:if(--lc282a5>0)goto L282a7;
L282ac:;SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.r1=r1;S.r2=r2;S.r5=r5;S.m1=m1;S.m2=m2;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;r1=S.r1;r2=S.r2;r5=S.r5;m1=S.m1;m2=S.m2;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_282ad(State& S){
i64 a=S.a;u32 r1=S.r1;u32 r2=S.r2;u32 r5=S.r5;u32 m1=S.m1;u32 m2=S.m2;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L282ad;
L128:;SPILL;return;
L282ad:;{u32 t1=r1;{u32&r=t1;r=(r+0x14)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{fz=fe=a;fv=0;}
if(fz!=0)goto L128;
{int t1=sx(r5);Y[0xd]=t1;}
{int t1=X[0x2c9e4];r2=(t1)&0xffffff;}
{r5=(182757)&0xffffff;}
{int t1=sx(r2);a=(i64)(t1)<<32;}
{{u64 q=((i64)182772<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz!=0&&(fz<0)==fv)){r2=r5;}
{int t1=Y[0xd];r5=(t1)&0xffffff;}


{u32 t1=r2;int t2=X[atx(t1)];r2=(r2+1)&0xffffff;a=(i64)(t2)<<32;}
{int t1=sx(r2);X[0x2c9e4]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_282c1_1(State& S){
i64 a=S.a;int x0=S.x0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L282c1;
L128:;SPILL;return;
L282c1:;{int t1=X[0x2c9f5];a=(i64)(t1)<<32;}
{x0=375;}
{{u64 q=((i64)1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
if((fz<0)!=fv)goto L282ea;
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz!=0&&(fz<0)==fv)){a=((i64)x0<<32);}

{int t1=lim(a);X[0x2c9f5]=t1;}
{int t1=X[0x2ca08];a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;}
if((fz<0)!=fv)goto L128;
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}

{int t1=lim(a);X[0x2ca08]=t1;}
SPILL;return;
L282ea:;{int t1=x0;X[0x2c9f5]=t1;}
{SPILL;f_282f2_1(S);FILL;}
{SPILL;f_291ee_1(S);FILL;}
{SPILL;f_2bfd3_1(S);FILL;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_282c1_2(State& S){
i64 a=S.a;int x0=S.x0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L282c1;
L128:;SPILL;return;
L282c1:;{int t1=X[0x2c9f5];a=(i64)(t1)<<32;}
{x0=375;}
{{u64 q=((i64)1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
if((fz<0)!=fv)goto L282ea;
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz!=0&&(fz<0)==fv)){a=((i64)x0<<32);}

{int t1=lim(a);X[0x2c9f5]=t1;}
{int t1=X[0x2ca08];a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;}
if((fz<0)!=fv)goto L128;
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}

{int t1=lim(a);X[0x2ca08]=t1;}
SPILL;return;
L282ea:;{int t1=x0;X[0x2c9f5]=t1;}
{SPILL;f_282f2_2(S);FILL;}
{SPILL;f_291ee_2(S);FILL;}
{SPILL;f_2bfd3_1(S);FILL;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_282c8_2(State& S){
i64 a=S.a;int x0=S.x0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L282c8;
L128:;SPILL;return;
L282c8:;{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz!=0&&(fz<0)==fv)){a=((i64)x0<<32);}

{int t1=lim(a);X[0x2c9f5]=t1;}
{int t1=X[0x2ca08];a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;}
if((fz<0)!=fv)goto L128;
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}

{int t1=lim(a);X[0x2ca08]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_282d7_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc2bf5c=0;
goto L282d7;
L128:;SPILL;return;
L282d7:;
{int t1=X[0x2c9f5];a=(i64)(t1)<<32;}
{{u64 q=((i64)375<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
{int t1=lim(a);x1=t1;}
if(fz==0){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}

{int t1=lim(a);X[0x2c9f5]=t1;}
if(fz==0)goto L282e6;
{x0=-65536;}
{int t1=x0;X[0x2c9f5]=t1;}
SPILL;return;
L282e6:;{SPILL;f_29150_2(S);FILL;}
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
#define SPILL S.a=a;S.b=b;S.x0=x0;S.y0=y0;S.y1=y1;S.r2=r2;S.m2=m2;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;y0=S.y0;y1=S.y1;r2=S.r2;m2=S.m2;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_282f2_1(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int y0=S.y0;int y1=S.y1;u32 r2=S.r2;u32 m2=S.m2;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{x0=0;}
{int t1=x0;X[0xd]=t1;}
L282f4:;{r2=(182774)&0xffffff;}
{int t1=sx(r2);Y[0xd]=t1;}
L282f7:;{int t1=Y[0xd];r2=(t1)&0xffffff;}
{int t1=X[0xd];x0=t1;}


{u32 t1=r2;int t2=X[atx(t1)];r2=(r2+1)&0xffffff;b=(i64)(t2)<<32;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2+1)&0xffffff;{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;y1=t2;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2+1)&0xffffff;y0=t2;}
{int t1=sx(r2);Y[0xd]=t1;}
{S.ret=0x28301;SPILL;f_28023_1(S);if(S.skip){S.skip=0;return;}FILL;}
{int t1=Y[0xd];a=(i64)(t1)<<32;}
{{u64 q=((i64)182792<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)!=fv)goto L282f7;
{int t1=X[0xd];a=(i64)(t1)<<32;}
{x0=65536;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=1048576;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
{int t1=lim(a);X[0xd]=t1;}
if((fz<0)!=fv)goto L282f4;
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.y0=y0;S.y1=y1;S.r2=r2;S.m2=m2;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;y0=S.y0;y1=S.y1;r2=S.r2;m2=S.m2;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_282f2_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int y0=S.y0;int y1=S.y1;u32 r2=S.r2;u32 m2=S.m2;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{x0=0;}
{int t1=x0;X[0xd]=t1;}
L282f4:;{r2=(182774)&0xffffff;}
{int t1=sx(r2);Y[0xd]=t1;}
L282f7:;{int t1=Y[0xd];r2=(t1)&0xffffff;}
{int t1=X[0xd];x0=t1;}


{u32 t1=r2;int t2=X[atx(t1)];r2=(r2+1)&0xffffff;b=(i64)(t2)<<32;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2+1)&0xffffff;{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;y1=t2;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2+1)&0xffffff;y0=t2;}
{int t1=sx(r2);Y[0xd]=t1;}
{S.ret=0x28301;SPILL;f_28023_2(S);if(S.skip){S.skip=0;return;}FILL;}
{int t1=Y[0xd];a=(i64)(t1)<<32;}
{{u64 q=((i64)182792<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)!=fv)goto L282f7;
{int t1=X[0xd];a=(i64)(t1)<<32;}
{x0=65536;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=1048576;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
{int t1=lim(a);X[0xd]=t1;}
if((fz<0)!=fv)goto L282f4;
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.n0=n0;S.n1=n1;S.n2=n2;S.n5=n5;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;n0=S.n0;n1=S.n1;n2=S.n2;n5=S.n5;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2830c_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 n0=S.n0;u32 n1=S.n1;u32 n2=S.n2;u32 n5=S.n5;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc29018=0;int lc290cf=0;int lc29144=0;int lc29172=0;int lc29181=0;
goto L2830c;
L128:;SPILL;return;
L2830c:;
{int t1=X[0x2c9bf];r1=(t1)&0xffffff;}
{SPILL;f_119(S);FILL;}
{fz=fe=a;fv=0;}
if(fz!=0)goto L2831a;
{int t1=X[0x2ca08];a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;}
if((fz!=0&&(fz<0)==fv))goto L2832e;
{x0=-65536;}
{int t1=x0;X[0x2ca08]=t1;}
SPILL;return;
L2831a:;{u32 t1=r1;{u32&r=t1;r=(r-0x3d)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{fz=fe=a;fv=0;}
if(fz==0)goto L28326;
{int t1=X[0x2ca08];a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;x0=8323072;}
if((fz<0)!=fv){a=((i64)x0<<32);}

{int t1=lim(a);X[0x2ca08]=t1;}
if((fz<0)!=fv)goto L2832e;
L28326:;{x0=375;}
{int t1=x0;X[0x2ca08]=t1;}
{y1=3932160;}
{y0=6553600;}
goto L28ec3;
L2832e:;goto L2913a;
L28ec3:;{a=((i64)y0<<32);}
{fz=fe=a;fv=0;}
if(fz==0)goto L290ac;
{x0=0;}
{int t1=x0;X[0x2cc1f]=t1;}
{int t1=x0;X[0x2cc1d]=t1;}
{u32 t1=r4;{u32&r=t1;r=(r-0x3f)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{int t1=sx(r1);fz=fe=a;fv=0;X[0x2c98d]=t1;}
if(fz==0)goto L128;
{u32 t1=r1;{u32&r=t1;r=(r+0x52)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{x0=196608;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)==fv)goto L128;
{u32 t1=r1;{u32&r=t1;r=(r-0x13)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{x0=131072;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x0=196608;}
if(fz==0)goto L128;
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0)goto L128;
{S.ret=0x28ee0;SPILL;f_28f5a_2(S);if(S.skip){S.skip=0;return;}FILL;}
{u32 t1=r1;{u32&r=t1;r=(r+0x54)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{fz=fe=a;fv=0;}
if(fz!=0)goto L2b97d;
{u32 t1=r4;{u32&r=t1;r=(r-0x3d)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{fz=fe=a;fv=0;x0=327680;}
if(fz==0)goto L28eeb;
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0)goto L28ff4;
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
L28ff4:;{n1=(110)&0xffffff;}



{u32 t1=r1;{u32&r=t1;r=(r+n1)&0xffffff;}r2=((int)t1)&0xffffff;}
{SPILL;f_121_1(S);FILL;}
{u32 t1=r4;{u32&r=t1;r=(r+0x56)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{int t1=sx(r2);x0=t1;}
{int t1=lim(a);{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;r2=(t1)&0xffffff;}
if((fz<0)==fv)goto L128;
{int t1=y0;u32 t2=r2;{u32&r=t2;r=(r+n2)&0xffffff;}X[toy(t2)]=t1;}
{int t1=y1;u32 t2=r2;r2=(r2+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=sx(r2);u32 t2=r4;{u32&r=t2;r=(r+0x56)&0xffffff;}X[toy(t2)]=t1;}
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
L2907e:;{n1=(94)&0xffffff;}



{u32 t1=r1;{u32&r=t1;r=(r+n1)&0xffffff;}r2=((int)t1)&0xffffff;}
{SPILL;f_121_1(S);FILL;}
{u32 t1=r4;{u32&r=t1;r=(r+0x56)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{int t1=sx(r2);b=(i64)(t1)<<32;}
{int t1=lim(a);{u64 q=a;fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;y0=t1;}
if((fz<0)!=fv)goto L29091;
{int t1=X[atx(r2)];a=(i64)(t1)<<32;}
{{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0)goto L290c0;
{int t1=sx(r2);u32 t2=r4;{u32&r=t2;r=(r+0x56)&0xffffff;}X[toy(t2)]=t1;}
goto L290c0;
L29091:;{int t1=X[atx(r2)];a=(i64)(t1)<<32;}
{int t1=sx(r2);{u64 q=((i64)y1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;b=(i64)(t1)<<32;}
if(fz==0)goto L29097;
{r2=(r2+1)&0xffffff;{u64 q=((i64)y0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz==0||(fz<0)!=fv))goto L29091;
goto L290c0;
L29097:;{u32 t1=r2;{u32&r=t1;r=(r+0x1)&0xffffff;}r5=((int)t1)&0xffffff;}
{int t1=sx(n2);n5=(t1)&0xffffff;}
{int t1=sx(r2);b=(i64)(t1)<<32;}
{int t1=sx(r2);{u64 q=((i64)y0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;b=(i64)(t1)<<32;}
if(fz!=0)goto L290a1;
{u32 t1=r2;{u32&r=t1;r=(r-1)&0xffffff;}int t2=X[atx(t1)];r2=t1;y1=t2;}
{u32 t1=r2;{u32&r=t1;r=(r+n2)&0xffffff;}int t2=X[aty(t1)];y0=t2;}
{int t1=lim(b);u32 t2=r4;{u32&r=t2;r=(r+0x56)&0xffffff;}X[toy(t2)]=t1;}
goto L29004;
L290a1:;{u32 t1=r5;{u32&r=t1;r=(r+n5)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{u32 t1=r5;int t2=X[atx(t1)];r5=(r5+1)&0xffffff;x1=t2;}
{int t1=x0;u32 t2=r2;{u32&r=t2;r=(r+n2)&0xffffff;}X[toy(t2)]=t1;}
{int t1=x1;u32 t2=r2;r2=(r2+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=sx(r2);b=(i64)(t1)<<32;}
{{u64 q=((i64)y0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz==0||(fz<0)!=fv))goto L290a1;
{r2=(r2-1)&0xffffff;}
{int t1=sx(r2);u32 t2=r4;{u32&r=t2;r=(r+0x56)&0xffffff;}X[toy(t2)]=t1;}
SPILL;return;
L290ac:;{int t1=lim(a);X[0x2cc1f]=t1;}
{int t1=sx(r1);X[0x2c98d]=t1;}
{u32 t1=r1;{u32&r=t1;r=(r-0x13)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{x0=131072;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0)goto L128;
{u32 t1=r1;{u32&r=t1;r=(r+0x54)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{fz=fe=a;fv=0;}
if(fz!=0)goto L2b9cd;
{u32 t1=r4;{u32&r=t1;r=(r-0x3d)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{fz=fe=a;fv=0;x0=327680;}
if(fz==0)goto L290c0;
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0)goto L2907e;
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
L2913a:;{SPILL;f_2bb48_2(S);FILL;}
{SPILL;f_2a1b0_2(S);FILL;}
{r0=(22)&0xffffff;}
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
#define SPILL S.a=a;S.x0=x0;S.y0=y0;S.r0=r0;S.r5=r5;S.m0=m0;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;y0=S.y0;r0=S.r0;r5=S.r5;m0=S.m0;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_28330_2(State& S){
i64 a=S.a;int x0=S.x0;int y0=S.y0;u32 r0=S.r0;u32 r5=S.r5;u32 m0=S.m0;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc28337=0;
{x0=152;}
{int t1=X[0x2ef9e];y0=t1;}
{a=((i64)y0*x0<<9);fv=0;fz=fe=a;}
{r5=(182825)&0xffffff;}
lc28337=lim(a)&0xffffff;if(!lc28337)goto L2834a;
L28339:;{u32 t1=r5;int t2=X[atx(t1)];r5=(r5+1)&0xffffff;r0=(t2)&0xffffff;}
{SPILL;f_1ad(S);FILL;}
{int t1=sx(a>>32);y0=t1;}
{int t1=X[atx(r0)];a=(i64)(t1)<<32;}
{int t1=X[0x2efa0];x0=t1;}
{fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{{i64 s=a;int n=16;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{a=rnd(a,0);fv=0;fz=fe=a;}
{{i64 s=a;int n=16;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{x0=-65536;}
{int t1=lim(a);a=(i64)(t1)<<32;}
{set1(a,(int)(a>>32)&(x0));fz=sx(a>>32);fv=0;}

{int t1=lim(a);X[tox(r0)]=t1;} E28337:if(--lc28337>0)goto L28339;
L2834a:;{x0=65536;}
{int t1=x0;X[0x2ed36]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.n2=n2;S.n4=n4;S.m0=m0;S.m2=m2;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;n2=S.n2;n4=S.n4;m0=S.m0;m2=S.m2;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2834e(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 n2=S.n2;u32 n4=S.n4;u32 m0=S.m0;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc28352=0;
goto L2834e;
L119:;{n4=(226)&0xffffff;}
{int t1=sx(r1);r4=(t1)&0xffffff;}
{int t1=sx(r1);b=(i64)(t1)<<32;}
{{u64 q=((i64)4096<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
{r4=(r4+n4)&0xffffff;}
if((fz<0)!=fv){r4=r1;}
SPILL;return;
L2834e:;{r2=(244481)&0xffffff;}
{n2=(5)&0xffffff;}
{b=(i64)(8323072)<<32;}
lc28352=16;if(!lc28352)goto L28358;
L28354:;{int t1=X[atx(r2)];x0=t1;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz!=0&&(fz<0)==fv)){b=((i64)x0<<32);r4=r2;}
{r2=(r2+n2)&0xffffff;} E28352:if(--lc28352>0)goto L28354;
L28358:;{int t1=X[0x3bb00];a=(i64)(t1)<<32;}
{{u64 q=((i64)1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{u32 t1=r0;{u32&r=t1;r=(r+0x0)&0xffffff;}int t2=X[atx(t1)];r5=(t2)&0xffffff;}
{int t1=lim(a);X[0x3bb00]=t1;}
{int t1=lim(a);u32 t2=r4;r4=(r4+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=sx(r1);u32 t2=r4;r4=(r4+1)&0xffffff;X[tox(t2)]=t1;}
{u32 t1=r0;{u32&r=t1;r=(r+0x20)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=x0;u32 t2=r4;r4=(r4+1)&0xffffff;X[tox(t2)]=t1;}
{u32 t1=r0;{u32&r=t1;r=(r+0x26)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{int t1=x0;u32 t2=r4;r4=(r4+1)&0xffffff;X[tox(t2)]=t1;}
{u32 t1=r5;{u32&r=t1;r=(r+0x12)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=x0;u32 t2=r4;r4=(r4+1)&0xffffff;X[tox(t2)]=t1;}
goto L119;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.n2=n2;S.n4=n4;S.m0=m0;S.m2=m2;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;n2=S.n2;n4=S.n4;m0=S.m0;m2=S.m2;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2836b_1(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 n2=S.n2;u32 n4=S.n4;u32 m0=S.m0;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc2836f=0;
goto L2836b;
L119:;{n4=(226)&0xffffff;}
{int t1=sx(r1);r4=(t1)&0xffffff;}
{int t1=sx(r1);b=(i64)(t1)<<32;}
{{u64 q=((i64)4096<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
{r4=(r4+n4)&0xffffff;}
if((fz<0)!=fv){r4=r1;}
SPILL;return;
L2836b:;{r2=(244481)&0xffffff;}
{n2=(5)&0xffffff;}
{int t1=sx(r1);b=0;fz=fe=0;fv=0;x1=t1;}
lc2836f=16;if(!lc2836f)goto L28378;
L28371:;{u32 t1=r2;int t2=X[atx(t1)];r2=(r2+1)&0xffffff;x0=t2;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2-1)&0xffffff;a=(i64)(t2)<<32;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0)goto L28377;
{{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz<0)!=fv){b=((i64)x0<<32);r4=r2;}
L28377:;{r2=(r2+n2)&0xffffff;} E2836f:if(--lc2836f>0)goto L28371;
L28378:;{int t1=X[0x3bb00];a=(i64)(t1)<<32;}
{{u64 q=((i64)2<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{u32 t1=r0;{u32&r=t1;r=(r+0x0)&0xffffff;}int t2=X[atx(t1)];r5=(t2)&0xffffff;}
{int t1=lim(a);X[0x3bb00]=t1;}
{fz=fe=b;fv=0;x0=0;}
if(fz==0)goto L2838c;
{int t1=x0;X[tox(r4)]=t1;}
{u32 t1=r4;{u32&r=t1;r=(r+0x2)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x20)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r4;{u32&r=t1;r=(r+0x3)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x26)&0xffffff;}X[toy(t2)]=t1;}
{u32 t1=r4;{u32&r=t1;r=(r+0x4)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=x0;u32 t2=r5;{u32&r=t2;r=(r+0x12)&0xffffff;}X[tox(t2)]=t1;}
goto L119;
L2838c:;{SPILL;f_293f1_1(S);FILL;}
{int t1=X[0x2cc24];x0=t1;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x20)&0xffffff;}X[tox(t2)]=t1;}
{SPILL;f_293f1_1(S);FILL;}
{int t1=X[0x2cc24];x0=t1;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x26)&0xffffff;}X[toy(t2)]=t1;}
{SPILL;f_293f1_1(S);FILL;}
{int t1=X[0x2cc24];x0=t1;}
{int t1=x0;u32 t2=r5;{u32&r=t2;r=(r+0x12)&0xffffff;}X[tox(t2)]=t1;}
goto L119;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.r0=r0;S.m0=m0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;r0=S.r0;m0=S.m0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2839f(State& S){
i64 a=S.a;u32 r0=S.r0;u32 m0=S.m0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{a=0;fz=fe=0;fv=0;r0=(244481)&0xffffff;}
for(int q=80;q>0;q--){{int t1=lim(a);u32 t2=r0;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;}}
{int t1=lim(a);X[0x3bb00]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.y0=y0;S.r2=r2;S.m2=m2;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;y0=S.y0;r2=S.r2;m2=S.m2;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_283a6_2(State& S){
i64 a=S.a;int x0=S.x0;int y0=S.y0;u32 r2=S.r2;u32 m2=S.m2;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;


{a=0;fz=fe=0;fv=0;y0=0;}
{a=(i64)(182797)<<32;}
{fv=__builtin_add_overflow(a,((i64)y0*512<<9),&a);fz=fe=a;}
{x0=182824;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz!=0&&(fz<0)==fv)){a=((i64)x0<<32);}

{int t1=lim(a);r2=(t1)&0xffffff;}



{u32 t1=r2;int t2=X[atx(t1)];r2=(r2+1)&0xffffff;x0=t2;}
{int t1=x0;X[0x2ca09]=t1;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2+1)&0xffffff;x0=t2;}
{int t1=x0;X[0x2ca0a]=t1;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2+1)&0xffffff;x0=t2;}
{int t1=x0;X[0x2ca0b]=t1;}
{int t1=X[atx(r2)];x0=t1;}
{int t1=x0;X[0x2ca0c]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.b=b;S.r2=r2;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL b=S.b;r2=S.r2;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_283c2(State& S){
i64 b=S.b;u32 r2=S.r2;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;

{SPILL;f_283d4(S);FILL;}
{b=0;fz=fe=0;fv=0;r2=(191796)&0xffffff;}
{int t1=sx(r2);X[0x2c9d0]=t1;}
{int t1=lim(b);X[0x2f0c1]=t1;}
{int t1=lim(b);X[0x2f0c3]=t1;}
{SPILL;f_28403(S);FILL;}
{r2=(192308)&0xffffff;}
{int t1=sx(r2);X[0x2c9d0]=t1;}
{SPILL;f_28403(S);FILL;}
{SPILL;f_283d4(S);FILL;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.x0=x0;S.x1=x1;S.r0=r0;S.r1=r1;S.r2=r2;S.n0=n0;S.n1=n1;S.n2=n2;S.m0=m0;S.m1=m1;S.m2=m2;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL x0=S.x0;x1=S.x1;r0=S.r0;r1=S.r1;r2=S.r2;n0=S.n0;n1=S.n1;n2=S.n2;m0=S.m0;m1=S.m1;m2=S.m2;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_283d4(State& S){
int x0=S.x0;int x1=S.x1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 n0=S.n0;u32 n1=S.n1;u32 n2=S.n2;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc283d7=0;int lc283e1=0;int lc283ec=0;int lc283f0=0;int lc283fa=0;
{r1=(22)&0xffffff;}
{n1=(45)&0xffffff;}
{int t1=sx(n1);n0=(t1)&0xffffff;}
lc283d7=45;if(!lc283d7)goto L283dd;
L283d9:;{u32 t1=r1;{u32&r=t1;r=(r+n1)&0xffffff;}r0=((int)t1)&0xffffff;}
{u32 t1=r1;int t2=X[atx(t1)],t3=X[aty(t1)];r1=(r1+1)&0xffffff;x1=t2;x0=t3;}
for(int q=44;q>0;q--){{u32 t1=r0;int t2=x1,t3=x0;r0=(r0+n0)&0xffffff;X[tox(t1)]=t2;X[toy(t1)]=t3;}} E283d7:if(--lc283d7>0)goto L283d9;
L283dd:;{r1=(161476)&0xffffff;}
{n1=(48)&0xffffff;}
{int t1=sx(n1);n0=(t1)&0xffffff;}
lc283e1=48;if(!lc283e1)goto L283e7;
L283e3:;{u32 t1=r1;{u32&r=t1;r=(r+n1)&0xffffff;}r0=((int)t1)&0xffffff;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;x0=t2;}
for(int q=44;q>0;q--){{int t1=x0;u32 t2=r0;r0=(r0+n0)&0xffffff;X[tox(t2)]=t1;}} E283e1:if(--lc283e1>0)goto L283e3;
L283e7:;{r1=(2047)&0xffffff;}
{n1=(152649)&0xffffff;}
{n0=(226)&0xffffff;}
lc283ec=226;if(!lc283ec)goto L283f5;
L283ee:;{u32 t1=r1;{u32&r=t1;r=(r+n1)&0xffffff;}r0=((int)t1)&0xffffff;}
{u32 t1=r1;int t2=X[atx(t1)],t3=X[aty(t1)];r1=(r1+1)&0xffffff;x1=t2;x0=t3;}
lc283f0=15;if(!lc283f0)goto L283f4;
L283f2:;{int t1=x1;u32 t2=r0;r0=(r0+n0)&0xffffff;X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r0;r0=(r0+n0)&0xffffff;X[tox(t2)]=t1;} E283f0:if(--lc283f0>0)goto L283f2;
L283f4:; E283ec:if(--lc283ec>0)goto L283ee;
L283f5:;{r0=(22)&0xffffff;}
{n0=(45)&0xffffff;}
{r2=(161476)&0xffffff;}
{n2=(48)&0xffffff;}
lc283fa=45;if(!lc283fa)goto L28402;
L283fc:;{int t1=sx(r2);u32 t2=r0;{u32&r=t2;r=(r+0x0)&0xffffff;}X[tox(t2)]=t1;}
{int t1=sx(r0);u32 t2=r2;{u32&r=t2;r=(r+0x0)&0xffffff;}X[tox(t2)]=t1;}
{r0=(r0+n0)&0xffffff;}
{r2=(r2+n2)&0xffffff;} E283fa:if(--lc283fa>0)goto L283fc;
L28402:;SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.y0=y0;S.r0=r0;S.r1=r1;S.r2=r2;S.m0=m0;S.m2=m2;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;y0=S.y0;r0=S.r0;r1=S.r1;r2=S.r2;m0=S.m0;m2=S.m2;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_28403(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int y0=S.y0;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 m0=S.m0;u32 m2=S.m2;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L28403;
L128:;SPILL;return;
L28403:;{b=0;fz=fe=0;fv=0;r1=(2111)&0xffffff;}
{int t1=sx(r1);X[0x2cb29]=t1;}
{int t1=lim(b);X[0x2f0c3]=t1;}
L28409:;{int t1=X[0x2c9d0];r2=(t1)&0xffffff;}
{int t1=X[0x2cb29];r1=(t1)&0xffffff;}
{SPILL;f_119(S);FILL;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2+1)&0xffffff;y0=t2;}
{r2=(r2+1)&0xffffff;}
{int t1=sx(r2);X[0x2c9d0]=t1;}
{r2=(r2-1)&0xffffff;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2-1)&0xffffff;r0=(t2)&0xffffff;}
{x0=164893;}
{int t1=sx(r0);b=(i64)(t1)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if(fz==0)goto L128;
{a=((i64)y0<<32);}
{int t1=y0;x0=t1;}
{S.ret=0x2841c;SPILL;S.call(r0,0);if(S.skip){S.skip=0;return;}FILL;}
goto L28409;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.y0=y0;S.r0=r0;S.r1=r1;S.r2=r2;S.m0=m0;S.m2=m2;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;y0=S.y0;r0=S.r0;r1=S.r1;r2=S.r2;m0=S.m0;m2=S.m2;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_28403_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int y0=S.y0;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 m0=S.m0;u32 m2=S.m2;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L28403;
L128:;SPILL;return;
L28403:;{b=0;fz=fe=0;fv=0;r1=(2111)&0xffffff;}
{int t1=sx(r1);X[0x2cb29]=t1;}
{int t1=lim(b);X[0x2f0c3]=t1;}
L28409:;{int t1=X[0x2c9d0];r2=(t1)&0xffffff;}
{int t1=X[0x2cb29];r1=(t1)&0xffffff;}
{SPILL;f_119(S);FILL;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2+1)&0xffffff;y0=t2;}
{r2=(r2+1)&0xffffff;}
{int t1=sx(r2);X[0x2c9d0]=t1;}
{r2=(r2-1)&0xffffff;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2-1)&0xffffff;r0=(t2)&0xffffff;}
{x0=164893;}
{int t1=sx(r0);b=(i64)(t1)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if(fz==0)goto L128;
{a=((i64)y0<<32);}
{int t1=y0;x0=t1;}
{S.ret=0x2841c;SPILL;S.call(r0,2);if(S.skip){S.skip=0;return;}FILL;}
goto L28409;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.y0=y0;S.r0=r0;S.r1=r1;S.r2=r2;S.m0=m0;S.m2=m2;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;y0=S.y0;r0=S.r0;r1=S.r1;r2=S.r2;m0=S.m0;m2=S.m2;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_28409_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int y0=S.y0;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 m0=S.m0;u32 m2=S.m2;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L28409;
L128:;SPILL;return;
L28409:;{int t1=X[0x2c9d0];r2=(t1)&0xffffff;}
{int t1=X[0x2cb29];r1=(t1)&0xffffff;}
{SPILL;f_119(S);FILL;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2+1)&0xffffff;y0=t2;}
{r2=(r2+1)&0xffffff;}
{int t1=sx(r2);X[0x2c9d0]=t1;}
{r2=(r2-1)&0xffffff;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2-1)&0xffffff;r0=(t2)&0xffffff;}
{x0=164893;}
{int t1=sx(r0);b=(i64)(t1)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if(fz==0)goto L128;
{a=((i64)y0<<32);}
{int t1=y0;x0=t1;}
{S.ret=0x2841c;SPILL;S.call(r0,2);if(S.skip){S.skip=0;return;}FILL;}
goto L28409;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2841d_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2841e_1(State& S){
i64 a=S.a;int x0=S.x0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{x0=65536;}
{int t1=x0;X[0x2caca]=t1;}
{a=0;fz=fe=0;fv=0;}
{int t1=X[0x8e2];set0(a,t1);}
{i64 qt1=lim48(a,0);int t1=(int)(qt1>>24),t2=sx(qt1);a=0;fz=fe=0;fv=0;X[0x8e2]=t1;Y[0x8e2]=t2;}
{int t1=X[0x8e1];set0(a,t1);}
{i64 qt1=lim48(a,0);int t1=(int)(qt1>>24),t2=sx(qt1);a=0;fz=fe=0;fv=0;X[0x8e1]=t1;Y[0x8e1]=t2;}
{int t1=X[0x8e3];set0(a,t1);}
{i64 qt1=lim48(a,0);int t1=(int)(qt1>>24),t2=sx(qt1);a=0;fz=fe=0;fv=0;X[0x8e3]=t1;Y[0x8e3]=t2;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.r0=r0;S.r2=r2;S.r4=r4;S.r5=r5;S.m0=m0;S.m2=m2;S.m5=m5;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;r0=S.r0;r2=S.r2;r4=S.r4;r5=S.r5;m0=S.m0;m2=S.m2;m5=S.m5;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2842f_1(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;u32 r0=S.r0;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 m0=S.m0;u32 m2=S.m2;u32 m5=S.m5;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc2843d=0;
{int t1=Y[0x3];r0=(t1)&0xffffff;}
{m6=(127)&0xffffff;}
{r2=(183011)&0xffffff;}
{int t1=X[0x2cac9];b=0;fz=fe=0;fv=0;r4=(t1)&0xffffff;}
{a=0;fz=fe=0;fv=0;r5=(182977)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x1)&0xffffff;}int t2=X[atx(t1)];set0(a,t2);}
{fc=(u64)a<256;fv=0;a-=256;fz=fe=a;}
if((fz<0)!=fv){a=b;r2=r4;}
{int t1=lim(b);X[0x2cac7]=t1;}
{int t1=sx(a>>8);u32 t2=r0;{u32&r=t2;r=(r+0x1)&0xffffff;}X[tox(t2)]=t1;}
lc2843d=6;if(!lc2843d)goto L28441;
L2843f:;{u32 t1=r2;int t2=X[aty(t1)];r2=(r2+1)&0xffffff;x0=t2;}
{int t1=x0;u32 t2=r5;r5=(r5+1)&0xffffff;X[toy(t2)]=t1;} E2843d:if(--lc2843d>0)goto L2843f;
L28441:;SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.r0=r0;S.r1=r1;S.m0=m0;S.m1=m1;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;r0=S.r0;r1=S.r1;m0=S.m0;m1=S.m1;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_28442_1(State& S){
i64 a=S.a;int x0=S.x0;u32 r0=S.r0;u32 r1=S.r1;u32 m0=S.m0;u32 m1=S.m1;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{int t1=Y[0x3];r0=(t1)&0xffffff;}
{int t1=X[0x2ed2b];a=(i64)(t1)<<32;}
{x0=510;}
{int t1=X[0x2caca];{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;a=(i64)(t1)<<32;}
if((fz!=0&&(fz<0)==fv))goto L28456;
{fz=fe=a;fv=0;x0=2097152;}
if(fz==0)goto L28456;
{u32 t1=r1;{u32&r=t1;r=(r-0x38)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz==0||(fz<0)!=fv))goto L28456;
{int t1=X[0x2cac8];a=0;fz=fe=0;fv=0;x0=t1;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x1)&0xffffff;}X[tox(t2)]=t1;}
{int t1=lim(a);X[0x2caca]=t1;}
SPILL;return;
L28456:;{x0=0;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x1)&0xffffff;}X[tox(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.r2=r2;S.n2=n2;S.m2=m2;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;r2=S.r2;n2=S.n2;m2=S.m2;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_28459(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;u32 r2=S.r2;u32 n2=S.n2;u32 m2=S.m2;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L28459;
L128:;SPILL;return;
L28459:;{int t1=X[0x2ed2a];a=(i64)(t1)<<32;}
{x0=170;}
{int t1=X[0x2cc1a];{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x0=t1;}
if((fz<0)!=fv)goto L128;
{b=0;fz=fe=0;fv=0;r2=(161477)&0xffffff;}
{n2=(48)&0xffffff;}
for(int q=x0&0xffffff;q>0;q--){{int t1=lim(b);u32 t2=r2;r2=(r2+n2)&0xffffff;X[tox(t2)]=t1;}}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_28466_1(State& S){
i64 a=S.a;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{a=0;fz=fe=0;fv=0;}
{int t1=X[0x2cac3];m6=(t1)&0xffffff;}
{int t1=lim(a);X[0x2cac7]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.r2=r2;S.r6=r6;S.n2=n2;S.n6=n6;S.m2=m2;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL r2=S.r2;r6=S.r6;n2=S.n2;n6=S.n6;m2=S.m2;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2846c_2(State& S){
u32 r2=S.r2;u32 r6=S.r6;u32 n2=S.n2;u32 n6=S.n6;u32 m2=S.m2;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{int t1=X[0x2cac2];n6=(t1)&0xffffff;}
{int t1=X[0x2cac7];r2=(t1)&0xffffff;}
{int t1=sx(n6);n2=(t1)&0xffffff;}
{r6=agu(r6,sx(n6),m6);}

{n6=(2)&0xffffff;}
{r2=(r2+n2)&0xffffff;}
{int t1=sx(r2);X[0x2cac7]=t1;}
{int t1=X[0x2cac3];m6=(t1)&0xffffff;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.x0=x0;S.r2=r2;S.r5=r5;S.m2=m2;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL x0=S.x0;r2=S.r2;r5=S.r5;m2=S.m2;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2847a_1(State& S){
int x0=S.x0;u32 r2=S.r2;u32 r5=S.r5;u32 m2=S.m2;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc2843d=0;
goto L2847a;
L2843d:;lc2843d=6;if(!lc2843d)goto L28441;
L2843f:;{u32 t1=r2;int t2=X[aty(t1)];r2=(r2+1)&0xffffff;x0=t2;}
{int t1=x0;u32 t2=r5;r5=(r5+1)&0xffffff;X[toy(t2)]=t1;} E2843d:if(--lc2843d>0)goto L2843f;
L28441:;SPILL;return;
L2847a:;{r2=(182987)&0xffffff;}
{r5=(182977)&0xffffff;}
goto L2843d;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.y0=y0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;y0=S.y0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2847f_2(State& S){
i64 a=S.a;int y0=S.y0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{a=((i64)y0*128<<9);fv=0;fz=fe=a;}

{int t1=lim(a);X[0x2cac8]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.y0=y0;S.r2=r2;S.m2=m2;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;y0=S.y0;r2=S.r2;m2=S.m2;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_28484_2(State& S){
i64 a=S.a;int x0=S.x0;int y0=S.y0;u32 r2=S.r2;u32 m2=S.m2;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L28484;
L128:;SPILL;return;
L28484:;
{a=(i64)(183017)<<32;}
{fv=__builtin_add_overflow(a,((i64)y0*128<<9),&a);fz=fe=a;}
{x0=183021;}
{int t1=lim(a);{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;r2=(t1)&0xffffff;}
if((fz!=0&&(fz<0)==fv))goto L128;
{int t1=X[aty(r2)];x0=t1;}
{int t1=x0;X[0x2cac9]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.n2=n2;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;n2=S.n2;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_28490_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 n2=S.n2;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc29213=0;int lc2923b=0;int lc28594=0;
goto L28490;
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
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.n2=n2;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;n2=S.n2;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2849f_1(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 n2=S.n2;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc29213=0;int lc2923b=0;int lc28594=0;
goto L2849f;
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
L2849f:;{SPILL;f_284c0_1(S);FILL;}
{u32 t1=r5;{u32&r=t1;r=(r+0x6)&0xffffff;}int t2=X[atx(t1)];x1=t2;}
{int t1=X[0x2caf0];a=((i64)x1<<32);b=(i64)(t1)<<32;}
{fz=fe=a;fv=0;x0=65536;}
if(fz==0){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
{int t1=X[0x2caef];a=(i64)(t1)<<32;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{int t1=lim(b);{u64 q=((i64)y1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;X[0x2caf0]=t1;}
{int t1=y1;u32 t2=r5;{u32&r=t2;r=(r+0x6)&0xffffff;}X[tox(t2)]=t1;}
{int t1=lim(a);X[0x2caef]=t1;}
{SPILL;f_284c0_1(S);FILL;}
{u32 t1=r0;{u32&r=t1;r=(r+0x6)&0xffffff;}int t2=X[atx(t1)];x1=t2;}
{int t1=X[0x2caf0];a=((i64)x1<<32);b=(i64)(t1)<<32;}
{fz=fe=a;fv=0;x0=65536;}
if(fz==0){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
{int t1=X[0x2caef];a=(i64)(t1)<<32;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{int t1=lim(b);{u64 q=((i64)y1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;X[0x2caf0]=t1;}
{int t1=y1;u32 t2=r0;{u32&r=t2;r=(r+0x6)&0xffffff;}X[tox(t2)]=t1;}
{int t1=lim(a);X[0x2caef]=t1;}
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
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.n2=n2;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;n2=S.n2;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2849f_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 n2=S.n2;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc29213=0;int lc2923b=0;int lc28594=0;
goto L2849f;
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
L2849f:;{SPILL;f_284c0_1(S);FILL;}
{u32 t1=r5;{u32&r=t1;r=(r+0x6)&0xffffff;}int t2=X[atx(t1)];x1=t2;}
{int t1=X[0x2caf0];a=((i64)x1<<32);b=(i64)(t1)<<32;}
{fz=fe=a;fv=0;x0=65536;}
if(fz==0){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
{int t1=X[0x2caef];a=(i64)(t1)<<32;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{int t1=lim(b);{u64 q=((i64)y1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;X[0x2caf0]=t1;}
{int t1=y1;u32 t2=r5;{u32&r=t2;r=(r+0x6)&0xffffff;}X[tox(t2)]=t1;}
{int t1=lim(a);X[0x2caef]=t1;}
{SPILL;f_284c0_1(S);FILL;}
{u32 t1=r0;{u32&r=t1;r=(r+0x6)&0xffffff;}int t2=X[atx(t1)];x1=t2;}
{int t1=X[0x2caf0];a=((i64)x1<<32);b=(i64)(t1)<<32;}
{fz=fe=a;fv=0;x0=65536;}
if(fz==0){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
{int t1=X[0x2caef];a=(i64)(t1)<<32;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{int t1=lim(b);{u64 q=((i64)y1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;X[0x2caf0]=t1;}
{int t1=y1;u32 t2=r0;{u32&r=t2;r=(r+0x6)&0xffffff;}X[tox(t2)]=t1;}
{int t1=lim(a);X[0x2caef]=t1;}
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
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.n2=n2;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;n2=S.n2;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_284af_1(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 n2=S.n2;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc29213=0;int lc2923b=0;int lc28594=0;
goto L284af;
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
L284af:;{SPILL;f_284c0_1(S);FILL;}
{u32 t1=r0;{u32&r=t1;r=(r+0x6)&0xffffff;}int t2=X[atx(t1)];x1=t2;}
{int t1=X[0x2caf0];a=((i64)x1<<32);b=(i64)(t1)<<32;}
{fz=fe=a;fv=0;x0=65536;}
if(fz==0){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
{int t1=X[0x2caef];a=(i64)(t1)<<32;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{int t1=lim(b);{u64 q=((i64)y1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;X[0x2caf0]=t1;}
{int t1=y1;u32 t2=r0;{u32&r=t2;r=(r+0x6)&0xffffff;}X[tox(t2)]=t1;}
{int t1=lim(a);X[0x2caef]=t1;}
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
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.n2=n2;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;n2=S.n2;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_284af_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 n2=S.n2;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc29213=0;int lc2923b=0;int lc28594=0;
goto L284af;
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
L284af:;{SPILL;f_284c0_1(S);FILL;}
{u32 t1=r0;{u32&r=t1;r=(r+0x6)&0xffffff;}int t2=X[atx(t1)];x1=t2;}
{int t1=X[0x2caf0];a=((i64)x1<<32);b=(i64)(t1)<<32;}
{fz=fe=a;fv=0;x0=65536;}
if(fz==0){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
{int t1=X[0x2caef];a=(i64)(t1)<<32;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{int t1=lim(b);{u64 q=((i64)y1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;X[0x2caf0]=t1;}
{int t1=y1;u32 t2=r0;{u32&r=t2;r=(r+0x6)&0xffffff;}X[tox(t2)]=t1;}
{int t1=lim(a);X[0x2caef]=t1;}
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
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.y1=y1;S.r1=r1;S.r4=r4;S.m1=m1;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;y1=S.y1;r1=S.r1;r4=S.r4;m1=S.m1;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_284c0_1(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int y1=S.y1;u32 r1=S.r1;u32 r4=S.r4;u32 m1=S.m1;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{a=(i64)(65536)<<32;}
{u32 t1=r1;{u32&r=t1;r=(r-0x13)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{fz=fe=b;fv=0;x0=32768;}
if(fz!=0){a=((i64)x0<<32);}
if(fz!=0)goto L284ec;
{u32 t1=r1;{u32&r=t1;r=(r+0x6)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{{u64 q=((i64)4194304<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
{x0=6656;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r1;{u32&r=t1;r=(r+0x26)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{{u64 q=((i64)173706<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
{x0=24576;}
if(fz==0){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
if(fz==0)goto L284e5;
{u32 t1=r1;{u32&r=t1;r=(r+0x12)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{fz=fe=b;fv=0;}
{x0=7680;}
if(fz!=0){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
if(fz!=0)goto L284e5;
{u32 t1=r4;{u32&r=t1;r=(r+0x4)&0xffffff;}int t2=X[aty(t1)];b=(i64)(t2)<<32;}
{{u64 q=((i64)-8388608<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
{x0=15104;}
if(fz==0){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
if(fz==0)goto L284ec;
L284e5:;{u32 t1=r4;{u32&r=t1;r=(r+0x6)&0xffffff;}int t2=X[aty(t1)];b=(i64)(t2)<<32;}
{{u64 q=((i64)4194304<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
{x0=3328;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
L284ec:;{u32 t1=r1;{u32&r=t1;r=(r+0x16)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{fz=fe=b;fv=0;}
{x0=21760;}
if(fz!=0){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r1;{u32&r=t1;r=(r-0x39)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{fz=fe=b;fv=0;}
{x0=8192;}
if(fz!=0){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r1;{u32&r=t1;r=(r+0x52)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{fz=fe=b;fv=0;}
{x0=11776;}
if(fz!=0){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
if(fz!=0)goto L2851b;
{u32 t1=r1;{u32&r=t1;r=(r+0x25)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{{u64 q=((i64)173111<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
{x0=61440;}
if(fz==0){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r1;{u32&r=t1;r=(r+0x26)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{{u64 q=((i64)244332<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
{x0=7680;}
if(fz==0){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
if((fz!=0&&(fz<0)==fv))goto L28515;
{u32 t1=r1;{u32&r=t1;r=(r+0x24)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{{u64 q=((i64)-8388608<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
{x0=2560;}
if(fz==0){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
L28515:;{u32 t1=r4;{u32&r=t1;r=(r-0xa)&0xffffff;}int t2=X[aty(t1)];b=(i64)(t2)<<32;}
{fz=fe=b;fv=0;}
{x0=7680;}
if(fz!=0){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
L2851b:;
{int t1=lim(a);y1=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.n2=n2;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;n2=S.n2;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2851e(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 n2=S.n2;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc29213=0;int lc2923b=0;int lc28594=0;
goto L2851e;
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
L2851e:;{int t1=X[0x2caf3];y0=t1;}
{int t1=X[0x2caf2];y1=t1;}
{int t1=y1;X[0x2caf3]=t1;}
{x0=0;}
{int t1=x0;X[0x2caf2]=t1;}
{int t1=X[0x2caee];b=((i64)y1<<32);a=(i64)(t1)<<32;}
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



{S.ret=0x285a0;SPILL;S.call(r2,0);if(S.skip){S.skip=0;return;}FILL;}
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
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.n2=n2;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;n2=S.n2;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2851e_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 n2=S.n2;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc29213=0;int lc2923b=0;int lc28594=0;
goto L2851e;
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
L2851e:;{int t1=X[0x2caf3];y0=t1;}
{int t1=X[0x2caf2];y1=t1;}
{int t1=y1;X[0x2caf3]=t1;}
{x0=0;}
{int t1=x0;X[0x2caf2]=t1;}
{int t1=X[0x2caee];b=((i64)y1<<32);a=(i64)(t1)<<32;}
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
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.n2=n2;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;n2=S.n2;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_28527_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 n2=S.n2;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc29213=0;int lc2923b=0;int lc28594=0;
goto L28527;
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
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.n2=n2;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;n2=S.n2;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_28530_1(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 n2=S.n2;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc29213=0;int lc2923b=0;int lc28594=0;
goto L28530;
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
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.n2=n2;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;n2=S.n2;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_28530_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 n2=S.n2;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc29213=0;int lc2923b=0;int lc28594=0;
goto L28530;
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
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.y1=y1;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;y1=S.y1;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_28537_1(State& S){
i64 a=S.a;int y1=S.y1;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{int t1=X[0x2caee];a=(i64)(t1)<<32;}
{{u64 q=((i64)y1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}

{int t1=lim(a);X[0x2caee]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.n2=n2;S.n4=n4;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;n2=S.n2;n4=S.n4;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_285a4(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 n2=S.n2;u32 n4=S.n4;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc29213=0;int lc2923b=0;int lc28594=0;
goto L285a4;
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
L28556:;{int t1=X[0x2caee];y1=t1;}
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



{S.ret=0x285a0;SPILL;S.call(r2,0);if(S.skip){S.skip=0;return;}FILL;}
 E28594:if(--lc28594>0)goto L28596;
L285a1:;{int t1=X[0xd];r4=(t1)&0xffffff;}
{int t1=Y[0xd];r5=(t1)&0xffffff;}
SPILL;return;
L285a4:;{int t1=X[0x2f054];a=(i64)(t1)<<32;}
{{u64 q=((i64)4194304<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)==fv)goto L128;
{SPILL;f_2851e(S);FILL;}
{int t1=X[0x2ed2a];a=(i64)(t1)<<32;}
{int t1=X[0x2caf5];b=(i64)(t1)<<32;}
{{u64 q=((i64)170<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=lim(a);y1=t1;}
{int t1=lim(b);X[0x2caf5]=t1;}
if((fz<0)!=fv)goto L128;
{int t1=X[0x2caf6];fz=fe=b;fv=0;a=(i64)(t1)<<32;}
if(fz==0){a=((i64)y1<<32);}
{{u64 q=((i64)1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{{u64 q=((i64)3<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
{int t1=lim(a);X[0x2caf6]=t1;}
{int t1=lim(b);b=((i64)y1<<32);X[0x2caf5]=t1;}
if((fz<0)!=fv)goto L285c6;
{{u64 q=((i64)255<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz<0)!=fv)goto L285c6;
{{u64 q=((i64)y1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)!=fv)goto L285d2;
L285c6:;{int t1=X[0x2ed2b];a=((i64)y1<<32);x0=t1;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz==0||(fz<0)!=fv))goto L128;
{b=((i64)y1<<32);x0=340;}
{int t1=X[0x2caef];{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;a=(i64)(t1)<<32;}
if((fz==0||(fz<0)!=fv))goto L128;
{{i64 s=b;int n=9;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
goto L28556;
L285d2:;{x0=0;}
{int t1=x0;X[0x2caf5]=t1;}
{int t1=X[0x2caf4];r4=(t1)&0xffffff;}
{x0=183055;}
{int t1=sx(r4);a=(i64)(t1)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;n4=(3)&0xffffff;}
if((fz<0)==fv)goto L285df;
{r4=(r4+n4)&0xffffff;}
goto L28585;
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
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.n2=n2;S.n4=n4;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;n2=S.n2;n4=S.n4;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_285a4_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 n2=S.n2;u32 n4=S.n4;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc29213=0;int lc2923b=0;int lc28594=0;
goto L285a4;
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
L28556:;{int t1=X[0x2caee];y1=t1;}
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
L285a4:;{int t1=X[0x2f054];a=(i64)(t1)<<32;}
{{u64 q=((i64)4194304<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)==fv)goto L128;
{SPILL;f_2851e_2(S);FILL;}
{int t1=X[0x2ed2a];a=(i64)(t1)<<32;}
{int t1=X[0x2caf5];b=(i64)(t1)<<32;}
{{u64 q=((i64)170<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=lim(a);y1=t1;}
{int t1=lim(b);X[0x2caf5]=t1;}
if((fz<0)!=fv)goto L128;
{int t1=X[0x2caf6];fz=fe=b;fv=0;a=(i64)(t1)<<32;}
if(fz==0){a=((i64)y1<<32);}
{{u64 q=((i64)1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{{u64 q=((i64)3<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
{int t1=lim(a);X[0x2caf6]=t1;}
{int t1=lim(b);b=((i64)y1<<32);X[0x2caf5]=t1;}
if((fz<0)!=fv)goto L285c6;
{{u64 q=((i64)255<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz<0)!=fv)goto L285c6;
{{u64 q=((i64)y1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)!=fv)goto L285d2;
L285c6:;{int t1=X[0x2ed2b];a=((i64)y1<<32);x0=t1;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz==0||(fz<0)!=fv))goto L128;
{b=((i64)y1<<32);x0=340;}
{int t1=X[0x2caef];{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;a=(i64)(t1)<<32;}
if((fz==0||(fz<0)!=fv))goto L128;
{{i64 s=b;int n=9;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
goto L28556;
L285d2:;{x0=0;}
{int t1=x0;X[0x2caf5]=t1;}
{int t1=X[0x2caf4];r4=(t1)&0xffffff;}
{x0=183055;}
{int t1=sx(r4);a=(i64)(t1)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;n4=(3)&0xffffff;}
if((fz<0)==fv)goto L285df;
{r4=(r4+n4)&0xffffff;}
goto L28585;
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
}
#undef SPILL
#undef FILL
#define SPILL S.x0=x0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL x0=S.x0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_285e8(State& S){
int x0=S.x0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{x0=0;}
{int t1=x0;X[0x2caee]=t1;}
{int t1=x0;X[0x2caef]=t1;}
{int t1=x0;X[0x2caf0]=t1;}
{int t1=x0;X[0x2caf2]=t1;}
{int t1=x0;X[0x2caf3]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.y0=y0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;y0=S.y0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_285f4_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int y0=S.y0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{int t1=X[0x2cb12];b=(i64)(t1)<<32;}
{fz=fe=b;fv=0;}
if(fz!=0)goto L28608;
{int t1=lim(a);y0=t1;}
{b=-((i64)y0*8192<<9);fv=0;fz=fe=b;}
{{u64 q=((i64)1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
;
{int t1=lim(b);X[0x8e6]=t1;}
{x0=852329;}
{}
;
SPILL;return;
L28608:;{int t1=lim(a);y0=t1;}
{b=-((i64)y0*8192<<9);fv=0;fz=fe=b;}
{{u64 q=((i64)1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
;
{int t1=lim(b);Y[0x8e6]=t1;}
{x0=852354;}
{}
;
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.y0=y0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;y0=S.y0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_28604_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int y0=S.y0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L28604;
L285f8:;{int t1=lim(a);y0=t1;}
{b=-((i64)y0*8192<<9);fv=0;fz=fe=b;}
{{u64 q=((i64)1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
;
{int t1=lim(b);X[0x8e6]=t1;}
{x0=852329;}
{}
;
SPILL;return;
L28604:;{int t1=X[0x2cb12];b=(i64)(t1)<<32;}
{fz=fe=b;fv=0;}
if(fz!=0)goto L285f8;
{int t1=lim(a);y0=t1;}
{b=-((i64)y0*8192<<9);fv=0;fz=fe=b;}
{{u64 q=((i64)1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
;
{int t1=lim(b);Y[0x8e6]=t1;}
{x0=852354;}
{}
;
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r1=r1;S.r2=r2;S.r4=r4;S.n0=n0;S.m1=m1;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r1=S.r1;r2=S.r2;r4=S.r4;n0=S.n0;m1=S.m1;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_28618_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 n0=S.n0;u32 m1=S.m1;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L28618;
L285f8:;{int t1=lim(a);y0=t1;}
{b=-((i64)y0*8192<<9);fv=0;fz=fe=b;}
{{u64 q=((i64)1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
;
{int t1=lim(b);X[0x8e6]=t1;}
{x0=852329;}
{}
;
SPILL;return;
L28604:;{int t1=X[0x2cb12];b=(i64)(t1)<<32;}
{fz=fe=b;fv=0;}
if(fz!=0)goto L285f8;
{int t1=lim(a);y0=t1;}
{b=-((i64)y0*8192<<9);fv=0;fz=fe=b;}
{{u64 q=((i64)1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
;
{int t1=lim(b);Y[0x8e6]=t1;}
{x0=852354;}
{}
;
SPILL;return;
L28618:;{int t1=X[0x2c9bf];r1=(t1)&0xffffff;}
{SPILL;f_119(S);FILL;}
{u32 t1=r1;{u32&r=t1;r=(r-0x13)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{u32 t1=r1;{u32&r=t1;r=(r+0x52)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{u32 t1=r4;{u32&r=t1;r=(r+0x2f)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{u32 t1=r4;{u32&r=t1;r=(r+0xe)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{u32 t1=r1;{u32&r=t1;r=(r+0x2f)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
if(fz!=0)goto L28666;
{int t1=X[0x2c9bf];r1=(t1)&0xffffff;}
{SPILL;f_119(S);FILL;}
{int t1=X[0x8e4];a=(i64)(t1)<<32;}
{u32 t1=r4;{u32&r=t1;r=(r-0x2a)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{bool c=(x0>>17&1)==0;if(c)goto L2863b;}
{u32 t1=r1;{u32&r=t1;r=(r-0x2a)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{x0=169351;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;x0=4194304;}
if((fz<0)==fv)goto L2863b;
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
L2863b:;{{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}

{int t1=lim(a);a=(i64)(183063)<<32;y0=t1;}
{fv=__builtin_add_overflow(a,((i64)y0*4<<9),&a);fz=fe=a;}
{SPILL;f_12f_1(S);FILL;}
{SPILL;f_285f4_2(S);FILL;}
{int t1=Y[0x8e4];a=(i64)(t1)<<32;}
{u32 t1=r4;{u32&r=t1;r=(r-0x22)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{bool c=(x0>>17&1)==0;if(c)goto L2864f;}
{u32 t1=r1;{u32&r=t1;r=(r-0x22)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{x0=169351;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;x0=4194304;}
if((fz<0)==fv)goto L2864f;
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
L2864f:;{{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}

{int t1=lim(a);a=(i64)(183063)<<32;y0=t1;}
{fv=__builtin_add_overflow(a,((i64)y0*4<<9),&a);fz=fe=a;}
{SPILL;f_12f_1(S);FILL;}
goto L28604;
L28666:;{int t1=sx(r1);X[0x8e2]=t1;}
{r2=(240640)&0xffffff;}
{r4=(240768)&0xffffff;}
{n0=(1)&0xffffff;}
{y1=1;}
goto L286a0;
L286a0:;{a=(i64)(6815744)<<32;}
{{i64 s=a;int n=(y1&63);fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}

{int t1=lim(a);x1=t1;}
{int t1=X[0x2ccab];a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;}
if((fz<0)==fv){SPILL;f_286af_2(S);FILL;}
if((fz<0)!=fv){SPILL;f_286c7_2(S);FILL;}
{int t1=X[0x2ccac];a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;}
if((fz<0)==fv){SPILL;f_286d3_2(S);FILL;}
if((fz<0)!=fv){SPILL;f_286eb_2(S);FILL;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.y0=y0;S.r1=r1;S.r4=r4;S.m1=m1;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;y0=S.y0;r1=S.r1;r4=S.r4;m1=S.m1;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2862b_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int y0=S.y0;u32 r1=S.r1;u32 r4=S.r4;u32 m1=S.m1;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L2862b;
L285f8:;{int t1=lim(a);y0=t1;}
{b=-((i64)y0*8192<<9);fv=0;fz=fe=b;}
{{u64 q=((i64)1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
;
{int t1=lim(b);X[0x8e6]=t1;}
{x0=852329;}
{}
;
SPILL;return;
L28604:;{int t1=X[0x2cb12];b=(i64)(t1)<<32;}
{fz=fe=b;fv=0;}
if(fz!=0)goto L285f8;
{int t1=lim(a);y0=t1;}
{b=-((i64)y0*8192<<9);fv=0;fz=fe=b;}
{{u64 q=((i64)1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
;
{int t1=lim(b);Y[0x8e6]=t1;}
{x0=852354;}
{}
;
SPILL;return;
L2862b:;{int t1=X[0x2c9bf];r1=(t1)&0xffffff;}
{SPILL;f_119(S);FILL;}
{int t1=X[0x8e4];a=(i64)(t1)<<32;}
{u32 t1=r4;{u32&r=t1;r=(r-0x2a)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{bool c=(x0>>17&1)==0;if(c)goto L2863b;}
{u32 t1=r1;{u32&r=t1;r=(r-0x2a)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{x0=169351;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;x0=4194304;}
if((fz<0)==fv)goto L2863b;
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
L2863b:;{{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}

{int t1=lim(a);a=(i64)(183063)<<32;y0=t1;}
{fv=__builtin_add_overflow(a,((i64)y0*4<<9),&a);fz=fe=a;}
{SPILL;f_12f_1(S);FILL;}
{SPILL;f_285f4_2(S);FILL;}
{int t1=Y[0x8e4];a=(i64)(t1)<<32;}
{u32 t1=r4;{u32&r=t1;r=(r-0x22)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{bool c=(x0>>17&1)==0;if(c)goto L2864f;}
{u32 t1=r1;{u32&r=t1;r=(r-0x22)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{x0=169351;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;x0=4194304;}
if((fz<0)==fv)goto L2864f;
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
L2864f:;{{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}

{int t1=lim(a);a=(i64)(183063)<<32;y0=t1;}
{fv=__builtin_add_overflow(a,((i64)y0*4<<9),&a);fz=fe=a;}
{SPILL;f_12f_1(S);FILL;}
goto L28604;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.r1=r1;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;r1=S.r1;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_28656_1(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;u32 r1=S.r1;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L28656;
L128:;SPILL;return;
L28656:;{int t1=X[0x1];b=(i64)(t1)<<32;}
{int t1=X[0x2c9bf];x0=t1;}
{int t1=lim(b);{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;r1=(t1)&0xffffff;}
if(fz!=0)goto L128;
{int t1=lim(a);X[0x8e4]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2865e_1(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L2865e;
L128:;SPILL;return;
L2865e:;{int t1=X[0x1];b=(i64)(t1)<<32;}
{int t1=X[0x2c9bf];x0=t1;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if(fz!=0)goto L128;
{int t1=lim(a);Y[0x8e4]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x1=x1;S.y1=y1;S.r1=r1;S.r2=r2;S.r4=r4;S.n0=n0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x1=S.x1;y1=S.y1;r1=S.r1;r2=S.r2;r4=S.r4;n0=S.n0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_28666_2(State& S){
i64 a=S.a;int x1=S.x1;int y1=S.y1;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 n0=S.n0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{int t1=sx(r1);X[0x8e2]=t1;}
{r2=(240640)&0xffffff;}
{r4=(240768)&0xffffff;}
{n0=(1)&0xffffff;}
{y1=1;}
goto L286a0;
L286a0:;{a=(i64)(6815744)<<32;}
{{i64 s=a;int n=(y1&63);fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}

{int t1=lim(a);x1=t1;}
{int t1=X[0x2ccab];a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;}
if((fz<0)==fv){SPILL;f_286af_2(S);FILL;}
if((fz<0)!=fv){SPILL;f_286c7_2(S);FILL;}
{int t1=X[0x2ccac];a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;}
if((fz<0)==fv){SPILL;f_286d3_2(S);FILL;}
if((fz<0)!=fv){SPILL;f_286eb_2(S);FILL;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x1=x1;S.y1=y1;S.r2=r2;S.r4=r4;S.n0=n0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x1=S.x1;y1=S.y1;r2=S.r2;r4=S.r4;n0=S.n0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_28670_2(State& S){
i64 a=S.a;int x1=S.x1;int y1=S.y1;u32 r2=S.r2;u32 r4=S.r4;u32 n0=S.n0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{r2=(237569)&0xffffff;}
{r4=(237573)&0xffffff;}
{n0=(8)&0xffffff;}
{y1=2;}
goto L286a0;
L286a0:;{a=(i64)(6815744)<<32;}
{{i64 s=a;int n=(y1&63);fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}

{int t1=lim(a);x1=t1;}
{int t1=X[0x2ccab];a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;}
if((fz<0)==fv){SPILL;f_286af_2(S);FILL;}
if((fz<0)!=fv){SPILL;f_286c7_2(S);FILL;}
{int t1=X[0x2ccac];a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;}
if((fz<0)==fv){SPILL;f_286d3_2(S);FILL;}
if((fz<0)!=fv){SPILL;f_286eb_2(S);FILL;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x1=x1;S.y1=y1;S.r1=r1;S.r2=r2;S.r4=r4;S.n0=n0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x1=S.x1;y1=S.y1;r1=S.r1;r2=S.r2;r4=S.r4;n0=S.n0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_28678_2(State& S){
i64 a=S.a;int x1=S.x1;int y1=S.y1;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 n0=S.n0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{int t1=sx(r1);X[0x8e1]=t1;}
{r2=(237570)&0xffffff;}
{r4=(237574)&0xffffff;}
{n0=(8)&0xffffff;}
{y1=2;}
goto L286a0;
L286a0:;{a=(i64)(6815744)<<32;}
{{i64 s=a;int n=(y1&63);fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}

{int t1=lim(a);x1=t1;}
{int t1=X[0x2ccab];a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;}
if((fz<0)==fv){SPILL;f_286af_2(S);FILL;}
if((fz<0)!=fv){SPILL;f_286c7_2(S);FILL;}
{int t1=X[0x2ccac];a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;}
if((fz<0)==fv){SPILL;f_286d3_2(S);FILL;}
if((fz<0)!=fv){SPILL;f_286eb_2(S);FILL;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x1=x1;S.y1=y1;S.r1=r1;S.r2=r2;S.r4=r4;S.n0=n0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x1=S.x1;y1=S.y1;r1=S.r1;r2=S.r2;r4=S.r4;n0=S.n0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_28682_2(State& S){
i64 a=S.a;int x1=S.x1;int y1=S.y1;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 n0=S.n0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{int t1=sx(r1);X[0x8e1]=t1;}
{r2=(237571)&0xffffff;}
{r4=(237575)&0xffffff;}
{n0=(8)&0xffffff;}
{y1=2;}
goto L286a0;
L286a0:;{a=(i64)(6815744)<<32;}
{{i64 s=a;int n=(y1&63);fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}

{int t1=lim(a);x1=t1;}
{int t1=X[0x2ccab];a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;}
if((fz<0)==fv){SPILL;f_286af_2(S);FILL;}
if((fz<0)!=fv){SPILL;f_286c7_2(S);FILL;}
{int t1=X[0x2ccac];a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;}
if((fz<0)==fv){SPILL;f_286d3_2(S);FILL;}
if((fz<0)!=fv){SPILL;f_286eb_2(S);FILL;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x1=x1;S.y1=y1;S.r1=r1;S.r2=r2;S.r4=r4;S.n0=n0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x1=S.x1;y1=S.y1;r1=S.r1;r2=S.r2;r4=S.r4;n0=S.n0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2868c_2(State& S){
i64 a=S.a;int x1=S.x1;int y1=S.y1;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 n0=S.n0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{int t1=sx(r1);X[0x8e3]=t1;}
{r2=(240896)&0xffffff;}
{r4=(241024)&0xffffff;}
{n0=(1)&0xffffff;}
{y1=2;}
goto L286a0;
L286a0:;{a=(i64)(6815744)<<32;}
{{i64 s=a;int n=(y1&63);fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}

{int t1=lim(a);x1=t1;}
{int t1=X[0x2ccab];a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;}
if((fz<0)==fv){SPILL;f_286af_2(S);FILL;}
if((fz<0)!=fv){SPILL;f_286c7_2(S);FILL;}
{int t1=X[0x2ccac];a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;}
if((fz<0)==fv){SPILL;f_286d3_2(S);FILL;}
if((fz<0)!=fv){SPILL;f_286eb_2(S);FILL;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x1=x1;S.y1=y1;S.r1=r1;S.r2=r2;S.r4=r4;S.n0=n0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x1=S.x1;y1=S.y1;r1=S.r1;r2=S.r2;r4=S.r4;n0=S.n0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_28696_2(State& S){
i64 a=S.a;int x1=S.x1;int y1=S.y1;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 n0=S.n0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{int t1=sx(r1);X[0x8e3]=t1;}
{r2=(241152)&0xffffff;}
{r4=(241280)&0xffffff;}
{n0=(1)&0xffffff;}
{y1=2;}
goto L286a0;
L286a0:;{a=(i64)(6815744)<<32;}
{{i64 s=a;int n=(y1&63);fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}

{int t1=lim(a);x1=t1;}
{int t1=X[0x2ccab];a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;}
if((fz<0)==fv){SPILL;f_286af_2(S);FILL;}
if((fz<0)!=fv){SPILL;f_286c7_2(S);FILL;}
{int t1=X[0x2ccac];a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;}
if((fz<0)==fv){SPILL;f_286d3_2(S);FILL;}
if((fz<0)!=fv){SPILL;f_286eb_2(S);FILL;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y1=y1;S.r0=r0;S.r2=r2;S.n0=n0;S.m0=m0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y1=S.y1;r0=S.r0;r2=S.r2;n0=S.n0;m0=S.m0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_286af_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y1=S.y1;u32 r0=S.r0;u32 r2=S.r2;u32 n0=S.n0;u32 m0=S.m0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc286b1=0;int lc286bb=0;
goto L286af;
L128:;SPILL;return;
L286af:;{int t1=sx(r2);b=0;fz=fe=0;fv=0;r0=(t1)&0xffffff;}
{a=0;fz=fe=0;fv=0;}
lc286b1=128;if(!lc286b1)goto L286b5;
L286b3:;{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+n0)&0xffffff;{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t2)<<32;}
{fv=b==INT64_MIN;b=mag(b);fz=fe=b;} E286b1:if(--lc286b1>0)goto L286b3;
L286b5:;{{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{{i64 s=a;int n=5;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{i64 s=a;int n=(y1&63);fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{SPILL;f_285f4_2(S);FILL;}
{int t1=sx(r2);a=0;fz=fe=0;fv=0;r0=(t1)&0xffffff;}
lc286bb=128;if(!lc286bb)goto L286c0;
L286bd:;{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+n0)&0xffffff;b=(i64)(t2)<<32;}
{{u64 q=mag(((i64)x1<<32)),p=mag(b);fc=q>p;fz=fe=(i64)(p-q);}fv=0;}
if((fz<0)==fv){a=((i64)x1<<32);} E286bb:if(--lc286bb>0)goto L286bd;
L286c0:;{fz=fe=a;fv=0;}
if(fz==0)goto L128;
{x0=-300;}
{int t1=x0;X[0x2ccab]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.y0=y0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;y0=S.y0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_286c7_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int y0=S.y0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L286c7;
L285f4:;{int t1=X[0x2cb12];b=(i64)(t1)<<32;}
{fz=fe=b;fv=0;}
if(fz!=0)goto L28608;
{int t1=lim(a);y0=t1;}
{b=-((i64)y0*8192<<9);fv=0;fz=fe=b;}
{{u64 q=((i64)1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
;
{int t1=lim(b);X[0x8e6]=t1;}
{x0=852329;}
{}
;
SPILL;return;
L28608:;{int t1=lim(a);y0=t1;}
{b=-((i64)y0*8192<<9);fv=0;fz=fe=b;}
{{u64 q=((i64)1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
;
{int t1=lim(b);Y[0x8e6]=t1;}
{x0=852354;}
{}
;
SPILL;return;
L286c7:;{int t1=X[0x2ccab];set0(b,t1);}
{b=(i64)((u64)b+256);fc=b==0;fv=b==INT64_MIN;fz=fe=b;}
{a=(i64)(8323072)<<32;}
{int v=sx(b>>8);fc=v>>4&1;}
if(!fc){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int v=sx(b>>8);fc=v>>3&1;}
if(!fc){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=sx(b>>8);X[0x2ccab]=t1;}
goto L285f4;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y1=y1;S.r0=r0;S.r4=r4;S.n0=n0;S.m0=m0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y1=S.y1;r0=S.r0;r4=S.r4;n0=S.n0;m0=S.m0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_286d3_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y1=S.y1;u32 r0=S.r0;u32 r4=S.r4;u32 n0=S.n0;u32 m0=S.m0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc286d5=0;int lc286df=0;
goto L286d3;
L128:;SPILL;return;
L286d3:;{int t1=sx(r4);b=0;fz=fe=0;fv=0;r0=(t1)&0xffffff;}
{a=0;fz=fe=0;fv=0;}
lc286d5=128;if(!lc286d5)goto L286d9;
L286d7:;{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+n0)&0xffffff;{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;b=(i64)(t2)<<32;}
{fv=b==INT64_MIN;b=mag(b);fz=fe=b;} E286d5:if(--lc286d5>0)goto L286d7;
L286d9:;{{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{{i64 s=a;int n=5;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{i64 s=a;int n=(y1&63);fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{SPILL;f_28604_2(S);FILL;}
{int t1=sx(r4);a=0;fz=fe=0;fv=0;r0=(t1)&0xffffff;}
lc286df=128;if(!lc286df)goto L286e4;
L286e1:;{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+n0)&0xffffff;b=(i64)(t2)<<32;}
{{u64 q=mag(((i64)x1<<32)),p=mag(b);fc=q>p;fz=fe=(i64)(p-q);}fv=0;}
if((fz<0)==fv){a=((i64)x1<<32);} E286df:if(--lc286df>0)goto L286e1;
L286e4:;{fz=fe=a;fv=0;}
if(fz==0)goto L128;
{x0=-300;}
{int t1=x0;X[0x2ccac]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.y0=y0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;y0=S.y0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_286eb_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int y0=S.y0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L286eb;
L285f8:;{int t1=lim(a);y0=t1;}
{b=-((i64)y0*8192<<9);fv=0;fz=fe=b;}
{{u64 q=((i64)1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
;
{int t1=lim(b);X[0x8e6]=t1;}
{x0=852329;}
{}
;
SPILL;return;
L28604:;{int t1=X[0x2cb12];b=(i64)(t1)<<32;}
{fz=fe=b;fv=0;}
if(fz!=0)goto L285f8;
{int t1=lim(a);y0=t1;}
{b=-((i64)y0*8192<<9);fv=0;fz=fe=b;}
{{u64 q=((i64)1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
;
{int t1=lim(b);Y[0x8e6]=t1;}
{x0=852354;}
{}
;
SPILL;return;
L286eb:;{int t1=X[0x2ccac];set0(b,t1);}
{b=(i64)((u64)b+256);fc=b==0;fv=b==INT64_MIN;fz=fe=b;}
{a=(i64)(8323072)<<32;}
{int v=sx(b>>8);fc=v>>4&1;}
if(!fc){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int v=sx(b>>8);fc=v>>3&1;}
if(!fc){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=sx(b>>8);X[0x2ccac]=t1;}
goto L28604;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.y0=y0;S.y1=y1;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;y0=S.y0;y1=S.y1;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_286f7_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int y0=S.y0;int y1=S.y1;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L286f7;
L285f8:;{int t1=lim(a);y0=t1;}
{b=-((i64)y0*8192<<9);fv=0;fz=fe=b;}
{{u64 q=((i64)1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
;
{int t1=lim(b);X[0x8e6]=t1;}
{x0=852329;}
{}
;
SPILL;return;
L28604:;{int t1=X[0x2cb12];b=(i64)(t1)<<32;}
{fz=fe=b;fv=0;}
if(fz!=0)goto L285f8;
{int t1=lim(a);y0=t1;}
{b=-((i64)y0*8192<<9);fv=0;fz=fe=b;}
{{u64 q=((i64)1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
;
{int t1=lim(b);Y[0x8e6]=t1;}
{x0=852354;}
{}
;
SPILL;return;
L286f7:;{int t1=X[0x8e5];y0=t1;}
{a=((i64)y0<<32);x0=196608;}
{fv=__builtin_sub_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;}

{int t1=lim(a);X[0x8e5]=t1;}
{SPILL;f_153_2(S);FILL;}
{int t1=lim(a);y1=t1;}
{SPILL;f_285f4_2(S);FILL;}
{int t1=y1;a=(i64)(t1)<<32;}
goto L28604;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.r0=r0;S.m0=m0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;r0=S.r0;m0=S.m0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_28704(State& S){
i64 a=S.a;int x0=S.x0;u32 r0=S.r0;u32 m0=S.m0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{u32 t1=r0;{u32&r=t1;r=(r+0x7)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=X[0x8e5];a=(i64)(t1)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)!=fv){a=((i64)x0<<32);}

{int t1=lim(a);X[0x8e5]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.y0=y0;S.y1=y1;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;y0=S.y0;y1=S.y1;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2870e_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int y0=S.y0;int y1=S.y1;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L2870e;
L128:;SPILL;return;
L2870e:;{int t1=Y[0x8e7];x0=t1;}
{a=(i64)(165646)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0)goto L128;
{SPILL;f_2c19d_2(S);FILL;}
{int t1=lim(a);x0=t1;}
{y0=5592405;}
{a=((i64)y0*x0<<9);fv=0;fz=fe=a;}
{{i64 s=a;int n=14;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{b=(i64)(8388607)<<32;}
{int t1=lim(a);x0=t1;}
{fz=fe=a;fv=0;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x0=4194304;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}

{int t1=lim(b);y1=t1;}
{SPILL;f_285f4_2(S);FILL;}
{int t1=y1;a=(i64)(t1)<<32;}
{SPILL;f_28604_2(S);FILL;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.y0=y0;S.r2=r2;S.m2=m2;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;y0=S.y0;r2=S.r2;m2=S.m2;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2872d_2(State& S){
i64 a=S.a;int x0=S.x0;int y0=S.y0;u32 r2=S.r2;u32 m2=S.m2;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L2872d;
L128:;SPILL;return;
L2872d:;
{a=(i64)(183068)<<32;}
{fv=__builtin_add_overflow(a,((i64)y0*128<<9),&a);fz=fe=a;}
{x0=183078;}
{int t1=lim(a);{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;r2=(t1)&0xffffff;}
if((fz!=0&&(fz<0)==fv))goto L128;
{int t1=X[aty(r2)];x0=t1;}
{int t1=x0;Y[0x8e7]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.y0=y0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;y0=S.y0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_28739_2(State& S){
i64 a=S.a;i64 b=S.b;int y0=S.y0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L28739;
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
L28739:;
{int t1=lim(a);a=(i64)(183059)<<32;y0=t1;}
{fv=__builtin_add_overflow(a,((i64)y0*8<<9),&a);fz=fe=a;}
{SPILL;f_12f_1(S);FILL;}
goto L199;
}
#undef SPILL
#undef FILL
#define SPILL S.x0=x0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL x0=S.x0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2873f(State& S){
int x0=S.x0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
;
{x0=-8200;}
{int t1=x0;}
;
{int t1=x0;}
;
{int t1=x0;}
;
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2874d_2(State& S){
i64 a=S.a;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;

{int t1=lim(a);X[0x2cb30]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.r0=r0;S.m0=m0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;r0=S.r0;m0=S.m0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_28751_2(State& S){
i64 a=S.a;int x0=S.x0;u32 r0=S.r0;u32 m0=S.m0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{int t1=X[0x2c9bc];a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;}
if(fz!=0)goto L2877a;
{int t1=X[0x2c9bb];a=(i64)(t1)<<32;}
{fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a;x0=191796;}
{int t1=x0;X[0x2cb28]=t1;}
{int t1=x0;X[0x2c985]=t1;}
{int t1=lim(a);X[0x2c9bb]=t1;}
{r0=(183089)&0xffffff;}
goto L2878e;
L2877a:;{a=0;fz=fe=0;fv=0;x0=296;}
{int t1=x0;X[0x2c987]=t1;}
{int t1=lim(a);X[0x2c985]=t1;}
SPILL;return;
L2878e:;{int t1=sx(r0);X[0x2cb27]=t1;}
{int t1=X[aty(r0)];x0=t1;}
{int t1=x0;X[0x2c987]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.r0=r0;S.m0=m0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;r0=S.r0;m0=S.m0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_28762_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;u32 r0=S.r0;u32 m0=S.m0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{int t1=X[0x2c9bc];a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;}
if(fz!=0)goto L28781;
{b=0;fz=fe=0;fv=0;x0=191796;}
{int t1=x0;X[0x2cb28]=t1;}
{int t1=x0;X[0x2c986]=t1;}
{int t1=lim(b);X[0x2c9bb]=t1;}
{r0=(183089)&0xffffff;}
goto L2878e;
L28781:;{a=0;fz=fe=0;fv=0;x0=296;}
{int t1=x0;X[0x2c987]=t1;}
{int t1=lim(a);X[0x2c986]=t1;}
SPILL;return;
L2878e:;{int t1=sx(r0);X[0x2cb27]=t1;}
{int t1=X[aty(r0)];x0=t1;}
{int t1=x0;X[0x2c987]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2877a_2(State& S){
i64 a=S.a;int x0=S.x0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{a=0;fz=fe=0;fv=0;x0=296;}
{int t1=x0;X[0x2c987]=t1;}
{int t1=lim(a);X[0x2c985]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_28781_2(State& S){
i64 a=S.a;int x0=S.x0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{a=0;fz=fe=0;fv=0;x0=296;}
{int t1=x0;X[0x2c987]=t1;}
{int t1=lim(a);X[0x2c986]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.x0=x0;S.r0=r0;S.m0=m0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL x0=S.x0;r0=S.r0;m0=S.m0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_28788_2(State& S){
int x0=S.x0;u32 r0=S.r0;u32 m0=S.m0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{int t1=X[0x2cb27];r0=(t1)&0xffffff;}



{r0=(r0+1)&0xffffff;}
{int t1=sx(r0);X[0x2cb27]=t1;}
{int t1=X[aty(r0)];x0=t1;}
{int t1=x0;X[0x2c987]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.r0=r0;S.r2=r2;S.m0=m0;S.m2=m2;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL r0=S.r0;r2=S.r2;m0=S.m0;m2=S.m2;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_28794_2(State& S){
u32 r0=S.r0;u32 r2=S.r2;u32 m0=S.m0;u32 m2=S.m2;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{int t1=X[0x2cb27];r0=(t1)&0xffffff;}



{r0=(r0+1)&0xffffff;}
{int t1=X[aty(r0)];r0=(t1)&0xffffff;}

{int t1=sx(r0);X[0x2cb27]=t1;}
{int t1=X[aty(r0)];r2=(t1)&0xffffff;}



SPILL;S.call(r2,2);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.y0=y0;S.r0=r0;S.r2=r2;S.m0=m0;S.m2=m2;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;y0=S.y0;r0=S.r0;r2=S.r2;m0=S.m0;m2=S.m2;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_287a3_2(State& S){
i64 a=S.a;int x0=S.x0;int y0=S.y0;u32 r0=S.r0;u32 r2=S.r2;u32 m0=S.m0;u32 m2=S.m2;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc287ae=0;
goto L287a3;
L28771:;{int t1=X[0x2f024];a=(i64)(t1)<<32;}
{fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a;x0=296;}
{int t1=x0;X[0x2c987]=t1;}
{int t1=lim(a);X[0x2c985]=t1;}
SPILL;return;
L2878e:;{int t1=sx(r0);X[0x2cb27]=t1;}
{int t1=X[aty(r0)];x0=t1;}
{int t1=x0;X[0x2c987]=t1;}
SPILL;return;
L287a3:;{int t1=X[0x2cb27];r0=(t1)&0xffffff;}



{r0=(r0+1)&0xffffff;}
{int t1=X[aty(r0)];r2=(t1)&0xffffff;}

{int t1=y0;X[0x2cb2e]=t1;}
{u32 t1=r2;int t2=X[aty(t1)];r2=(r2+1)&0xffffff;x0=t2;}
lc287ae=x0&0xffffff;if(!lc287ae)goto L287b7;
L287b0:;{u32 t1=r2;int t2=X[aty(t1)];r2=(r2+1)&0xffffff;a=(i64)(t2)<<32;}
{{u64 q=((i64)y0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0)goto L287b6;
lc287ae=1;
{int t1=X[aty(r2)];r0=(t1)&0xffffff;}
goto L2878e;
L287b6:;{r2=(r2+1)&0xffffff;} E287ae:if(--lc287ae>0)goto L287b0;
L287b7:;goto L28771;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.y0=y0;S.r0=r0;S.m0=m0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;y0=S.y0;r0=S.r0;m0=S.m0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_287b8_2(State& S){
i64 a=S.a;int x0=S.x0;int y0=S.y0;u32 r0=S.r0;u32 m0=S.m0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L287b8;
L28771:;{int t1=X[0x2f024];a=(i64)(t1)<<32;}
{fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a;x0=296;}
{int t1=x0;X[0x2c987]=t1;}
{int t1=lim(a);X[0x2c985]=t1;}
SPILL;return;
L2878e:;{int t1=sx(r0);X[0x2cb27]=t1;}
{int t1=X[aty(r0)];x0=t1;}
{int t1=x0;X[0x2c987]=t1;}
SPILL;return;
L287b8:;{int t1=X[0x2cb27];r0=(t1)&0xffffff;}



{r0=(r0+1)&0xffffff;}
{u32 t1=r0;int t2=X[aty(t1)];r0=(r0+1)&0xffffff;a=(i64)(t2)<<32;}
{{u64 q=((i64)y0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0)goto L28771;
goto L2878e;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.y0=y0;S.r0=r0;S.m0=m0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;y0=S.y0;r0=S.r0;m0=S.m0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_287c2_2(State& S){
i64 a=S.a;int x0=S.x0;int y0=S.y0;u32 r0=S.r0;u32 m0=S.m0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L287c2;
L28771:;{int t1=X[0x2f024];a=(i64)(t1)<<32;}
{fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a;x0=296;}
{int t1=x0;X[0x2c987]=t1;}
{int t1=lim(a);X[0x2c985]=t1;}
SPILL;return;
L28788:;{int t1=X[0x2cb27];r0=(t1)&0xffffff;}



{r0=(r0+1)&0xffffff;}
{int t1=sx(r0);X[0x2cb27]=t1;}
{int t1=X[aty(r0)];x0=t1;}
{int t1=x0;X[0x2c987]=t1;}
SPILL;return;
L287c2:;{a=((i64)y0<<32);x0=1048576;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)==fv)goto L28771;
goto L28788;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.y0=y0;S.r0=r0;S.m0=m0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;y0=S.y0;r0=S.r0;m0=S.m0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_287c6_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int y0=S.y0;u32 r0=S.r0;u32 m0=S.m0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L287c6;
L28771:;{int t1=X[0x2f024];a=(i64)(t1)<<32;}
{fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a;x0=296;}
{int t1=x0;X[0x2c987]=t1;}
{int t1=lim(a);X[0x2c985]=t1;}
SPILL;return;
L28788:;{int t1=X[0x2cb27];r0=(t1)&0xffffff;}



{r0=(r0+1)&0xffffff;}
{int t1=sx(r0);X[0x2cb27]=t1;}
{int t1=X[aty(r0)];x0=t1;}
{int t1=x0;X[0x2c987]=t1;}
SPILL;return;
L287c6:;{a=((i64)y0<<32);x0=1048576;}
{int t1=X[0x2cb30];{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;b=(i64)(t1)<<32;}
if((fz<0)==fv)goto L28788;
{{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz<0)==fv)goto L28788;
{{u64 q=((i64)y0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if(fz!=0)goto L28771;
goto L28788;
}
#undef SPILL
#undef FILL
#define SPILL S.b=b;S.x0=x0;S.y0=y0;S.r0=r0;S.r1=r1;S.r2=r2;S.m0=m0;S.m2=m2;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL b=S.b;x0=S.x0;y0=S.y0;r0=S.r0;r1=S.r1;r2=S.r2;m0=S.m0;m2=S.m2;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_287cf_2(State& S){
i64 b=S.b;int x0=S.x0;int y0=S.y0;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 m0=S.m0;u32 m2=S.m2;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L287cf;
L28788:;{int t1=X[0x2cb27];r0=(t1)&0xffffff;}



{r0=(r0+1)&0xffffff;}
{int t1=sx(r0);X[0x2cb27]=t1;}
{int t1=X[aty(r0)];x0=t1;}
{int t1=x0;X[0x2c987]=t1;}
SPILL;return;
L287cf:;{int v=y0;fc=v>>22&1;y0=sx(v&~0x400000);}
{int v=y0;fc=v>>21&1;y0=sx(v&~0x200000);}
{int v=y0;fc=v>>20&1;y0=sx(v&~0x100000);}
{b=(i64)(182720)<<32;}
{fv=__builtin_add_overflow(b,((i64)y0*128<<9),&b);fz=fe=b;}

{int t1=lim(b);r2=(t1)&0xffffff;}
{int t1=y0;X[0x2cb2a]=t1;}

{int t1=X[atx(r2)];r1=(t1)&0xffffff;}

{int t1=sx(r1);X[0x2cb29]=t1;}
goto L28788;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.y0=y0;S.r0=r0;S.r1=r1;S.r2=r2;S.m0=m0;S.m2=m2;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;y0=S.y0;r0=S.r0;r1=S.r1;r2=S.r2;m0=S.m0;m2=S.m2;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_287df_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int y0=S.y0;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 m0=S.m0;u32 m2=S.m2;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L287df;
L28788:;{int t1=X[0x2cb27];r0=(t1)&0xffffff;}



{r0=(r0+1)&0xffffff;}
{int t1=sx(r0);X[0x2cb27]=t1;}
{int t1=X[aty(r0)];x0=t1;}
{int t1=x0;X[0x2c987]=t1;}
SPILL;return;
L287cf:;{int v=y0;fc=v>>22&1;y0=sx(v&~0x400000);}
{int v=y0;fc=v>>21&1;y0=sx(v&~0x200000);}
{int v=y0;fc=v>>20&1;y0=sx(v&~0x100000);}
{b=(i64)(182720)<<32;}
{fv=__builtin_add_overflow(b,((i64)y0*128<<9),&b);fz=fe=b;}

{int t1=lim(b);r2=(t1)&0xffffff;}
{int t1=y0;X[0x2cb2a]=t1;}

{int t1=X[atx(r2)];r1=(t1)&0xffffff;}

{int t1=sx(r1);X[0x2cb29]=t1;}
goto L28788;
L287df:;{int t1=X[0x2cb2e];a=(i64)(t1)<<32;}
{SPILL;f_287e3_2(S);FILL;}
goto L287cf;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.r0=r0;S.m0=m0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;r0=S.r0;m0=S.m0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_287e3_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;u32 r0=S.r0;u32 m0=S.m0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L287e3;
L28771:;{int t1=X[0x2f024];a=(i64)(t1)<<32;}
{fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a;x0=296;}
{int t1=x0;X[0x2c987]=t1;}
{int t1=lim(a);X[0x2c985]=t1;}
SPILL;return;
L28788:;{int t1=X[0x2cb27];r0=(t1)&0xffffff;}



{r0=(r0+1)&0xffffff;}
{int t1=sx(r0);X[0x2cb27]=t1;}
{int t1=X[aty(r0)];x0=t1;}
{int t1=x0;X[0x2c987]=t1;}
SPILL;return;
L287e3:;{x0=4128768;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0)goto L28802;
{b=0;fz=fe=0;fv=0;x0=7340032;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x1=191796;}
if(fz==0){b=((i64)x1<<32);}
{x0=7405568;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x1=192052;}
if(fz==0){b=((i64)x1<<32);}
{x0=7471104;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x1=192308;}
if(fz==0){b=((i64)x1<<32);}
{int t1=lim(a);X[0x2cb2b]=t1;}
{int t1=lim(b);fz=fe=b;fv=0;X[0x2cb28]=t1;}
if(fz==0)goto L28771;
goto L28788;
L28802:;{x0=165895;}
{int t1=x0;X[0x2c987]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.y0=y0;S.r0=r0;S.m0=m0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;y0=S.y0;r0=S.r0;m0=S.m0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_287f9_2(State& S){
i64 a=S.a;int x0=S.x0;int y0=S.y0;u32 r0=S.r0;u32 m0=S.m0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L287f9;
L28788:;{int t1=X[0x2cb27];r0=(t1)&0xffffff;}



{r0=(r0+1)&0xffffff;}
{int t1=sx(r0);X[0x2cb27]=t1;}
{int t1=X[aty(r0)];x0=t1;}
{int t1=x0;X[0x2c987]=t1;}
SPILL;return;
L287f9:;{int t1=X[0x2cb28];a=(i64)(t1)<<32;}
{fv=__builtin_add_overflow(a,((i64)y0*256<<9),&a);fz=fe=a;}
{int t1=y0;X[0x2cb2c]=t1;}
{int t1=lim(a);X[0x2cb28]=t1;}
goto L28788;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.y0=y0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;y0=S.y0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_28807_2(State& S){
i64 a=S.a;int x0=S.x0;int y0=S.y0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L28807;
L128:;SPILL;return;
L2813f:;{int t1=X[0x2c985];a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;}
if((fz<0)!=fv)goto L128;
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
{y0=4128768;}
{SPILL;f_280f9_1(S);FILL;}
{int t1=X[0x2cb2f];y0=t1;}
{SPILL;f_280f9_1(S);FILL;}
{y0=-589824;}
{SPILL;f_280f9_1(S);FILL;}
SPILL;return;
L28771:;{int t1=X[0x2f024];a=(i64)(t1)<<32;}
{fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a;x0=296;}
{int t1=x0;X[0x2c987]=t1;}
{int t1=lim(a);X[0x2c985]=t1;}
SPILL;return;
L28807:;{x0=8323072;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0)goto L28771;
goto L2813f;
}
#undef SPILL
#undef FILL
#define SPILL S.x0=x0;S.r0=r0;S.r5=r5;S.m0=m0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL x0=S.x0;r0=S.r0;r5=S.r5;m0=S.m0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2880c_2(State& S){
int x0=S.x0;u32 r0=S.r0;u32 r5=S.r5;u32 m0=S.m0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L2880c;
L28788:;{int t1=X[0x2cb27];r0=(t1)&0xffffff;}



{r0=(r0+1)&0xffffff;}
{int t1=sx(r0);X[0x2cb27]=t1;}
{int t1=X[aty(r0)];x0=t1;}
{int t1=x0;X[0x2c987]=t1;}
SPILL;return;
L2880c:;{int v=S.pread(0xffffc2);fc=v>>1&1;}
{r5=(191796)&0xffffff;}
{int t1=sx(r5);X[0x2cb28]=t1;}
goto L28788;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.y0=y0;S.r5=r5;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;y0=S.y0;r5=S.r5;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_28813_2(State& S){
i64 a=S.a;int x0=S.x0;int y0=S.y0;u32 r5=S.r5;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L28813;
L28781:;{a=0;fz=fe=0;fv=0;x0=296;}
{int t1=x0;X[0x2c987]=t1;}
{int t1=lim(a);X[0x2c986]=t1;}
SPILL;return;
L28813:;{int t1=X[0x2cb28];r5=(t1)&0xffffff;}

{int t1=sx(r5);a=(i64)(t1)<<32;}
{{u64 q=((i64)192308<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz!=0&&(fz<0)==fv))goto L28820;
{int t1=y0;u32 t2=r5;r5=(r5+1)&0xffffff;X[tox(t2)]=t1;}
{r5=(r5+1)&0xffffff;}
{int t1=sx(r5);X[0x2cb28]=t1;}
SPILL;return;
L28820:;{SPILL;f_2898c_2(S);FILL;}
goto L28781;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.y0=y0;S.r5=r5;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;y0=S.y0;r5=S.r5;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_28823_2(State& S){
i64 a=S.a;int x0=S.x0;int y0=S.y0;u32 r5=S.r5;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L28823;
L28781:;{a=0;fz=fe=0;fv=0;x0=296;}
{int t1=x0;X[0x2c987]=t1;}
{int t1=lim(a);X[0x2c986]=t1;}
SPILL;return;
L28823:;{int t1=X[0x2cb28];r5=(t1)&0xffffff;}

{int t1=sx(r5);a=(i64)(t1)<<32;}
{{u64 q=((i64)192308<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz!=0&&(fz<0)==fv))goto L28830;
{int t1=y0;u32 t2=r5;r5=(r5+1)&0xffffff;X[tox(t2)]=t1;}
{r5=(r5+1)&0xffffff;}
{int t1=sx(r5);X[0x2cb28]=t1;}
SPILL;return;
L28830:;{SPILL;f_2895f_2(S);FILL;}
goto L28781;
}
#undef SPILL
#undef FILL
#define SPILL S.b=b;S.x0=x0;S.y0=y0;S.r0=r0;S.r1=r1;S.r2=r2;S.r5=r5;S.m0=m0;S.m2=m2;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL b=S.b;x0=S.x0;y0=S.y0;r0=S.r0;r1=S.r1;r2=S.r2;r5=S.r5;m0=S.m0;m2=S.m2;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_28833_2(State& S){
i64 b=S.b;int x0=S.x0;int y0=S.y0;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r5=S.r5;u32 m0=S.m0;u32 m2=S.m2;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L28833;
L28788:;{int t1=X[0x2cb27];r0=(t1)&0xffffff;}



{r0=(r0+1)&0xffffff;}
{int t1=sx(r0);X[0x2cb27]=t1;}
{int t1=X[aty(r0)];x0=t1;}
{int t1=x0;X[0x2c987]=t1;}
SPILL;return;
L287cf:;{int v=y0;fc=v>>22&1;y0=sx(v&~0x400000);}
{int v=y0;fc=v>>21&1;y0=sx(v&~0x200000);}
{int v=y0;fc=v>>20&1;y0=sx(v&~0x100000);}
{b=(i64)(182720)<<32;}
{fv=__builtin_add_overflow(b,((i64)y0*128<<9),&b);fz=fe=b;}

{int t1=lim(b);r2=(t1)&0xffffff;}
{int t1=y0;X[0x2cb2a]=t1;}

{int t1=X[atx(r2)];r1=(t1)&0xffffff;}

{int t1=sx(r1);X[0x2cb29]=t1;}
goto L28788;
L28833:;goto L28860;
L28860:;{int v=S.pread(0xffffc2);fc=v>>1&1;}
{r5=(191796)&0xffffff;}
{int t1=sx(r5);X[0x2cb28]=t1;}
{int v=y0;fc=v>>22&1;}
if(!fc)goto L2887a;
{int t1=y0;X[0x2cb2e]=t1;}
{r5=(192628)&0xffffff;}
{int t1=sx(r5);X[0x2c9d0]=t1;}
{SPILL;f_28403_2(S);FILL;}
{int t1=X[0x2c9be];b=(i64)(t1)<<32;}
{int t1=sx(r0);fz=fe=b;fv=0;X[0x2c9be]=t1;}
if(fz==0){SPILL;f_291ee_2(S);FILL;}
{SPILL;f_2b7be_2(S);FILL;}
{int t1=X[0x2cb2e];y0=t1;}
L2887a:;goto L287cf;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.y0=y0;S.r1=r1;S.r5=r5;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;y0=S.y0;r1=S.r1;r5=S.r5;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_28834_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int y0=S.y0;u32 r1=S.r1;u32 r5=S.r5;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L28834;
L28781:;{a=0;fz=fe=0;fv=0;x0=296;}
{int t1=x0;X[0x2c987]=t1;}
{int t1=lim(a);X[0x2c986]=t1;}
SPILL;return;
L28834:;{int t1=X[0x2cb28];r5=(t1)&0xffffff;}

{int t1=sx(r5);a=(i64)(t1)<<32;}
{{u64 q=((i64)192308<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz!=0&&(fz<0)==fv))goto L28841;
{int t1=y0;u32 t2=r5;r5=(r5+1)&0xffffff;X[tox(t2)]=t1;}
{r5=(r5+1)&0xffffff;}
{int t1=sx(r5);X[0x2cb28]=t1;}
SPILL;return;
L28841:;{SPILL;f_28330_2(S);FILL;}
{int t1=X[0x2cb29];r1=(t1)&0xffffff;}
{SPILL;f_2c480_2(S);FILL;}
{SPILL;f_2c6fd_2(S);FILL;}
{b=0;fz=fe=0;fv=0;}
{int t1=sx(r1);X[0x2f0c1]=t1;}
{int t1=lim(b);X[0x2f0c2]=t1;}
{int t1=sx(r1);Y[0x93c]=t1;}
{SPILL;f_28aab_2(S);FILL;}
{r5=(191796)&0xffffff;}
{int t1=sx(r5);X[0x2c9d0]=t1;}
{SPILL;f_28409_2(S);FILL;}
{x0=0;}
{int t1=x0;X[0x2f0c1]=t1;}
goto L28781;
}
#undef SPILL
#undef FILL
#define SPILL S.b=b;S.x0=x0;S.y0=y0;S.r0=r0;S.r1=r1;S.r2=r2;S.r5=r5;S.m0=m0;S.m2=m2;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL b=S.b;x0=S.x0;y0=S.y0;r0=S.r0;r1=S.r1;r2=S.r2;r5=S.r5;m0=S.m0;m2=S.m2;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2885d_2(State& S){
i64 b=S.b;int x0=S.x0;int y0=S.y0;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r5=S.r5;u32 m0=S.m0;u32 m2=S.m2;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L2885d;
L28788:;{int t1=X[0x2cb27];r0=(t1)&0xffffff;}



{r0=(r0+1)&0xffffff;}
{int t1=sx(r0);X[0x2cb27]=t1;}
{int t1=X[aty(r0)];x0=t1;}
{int t1=x0;X[0x2c987]=t1;}
SPILL;return;
L287cf:;{int v=y0;fc=v>>22&1;y0=sx(v&~0x400000);}
{int v=y0;fc=v>>21&1;y0=sx(v&~0x200000);}
{int v=y0;fc=v>>20&1;y0=sx(v&~0x100000);}
{b=(i64)(182720)<<32;}
{fv=__builtin_add_overflow(b,((i64)y0*128<<9),&b);fz=fe=b;}

{int t1=lim(b);r2=(t1)&0xffffff;}
{int t1=y0;X[0x2cb2a]=t1;}

{int t1=X[atx(r2)];r1=(t1)&0xffffff;}

{int t1=sx(r1);X[0x2cb29]=t1;}
goto L28788;
L2885d:;{x0=-65536;}
{int t1=x0;X[0x2c9bc]=t1;}
{int v=S.pread(0xffffc2);fc=v>>1&1;}
{r5=(191796)&0xffffff;}
{int t1=sx(r5);X[0x2cb28]=t1;}
{int v=y0;fc=v>>22&1;}
if(!fc)goto L2887a;
{int t1=y0;X[0x2cb2e]=t1;}
{r5=(192628)&0xffffff;}
{int t1=sx(r5);X[0x2c9d0]=t1;}
{SPILL;f_28403_2(S);FILL;}
{int t1=X[0x2c9be];b=(i64)(t1)<<32;}
{int t1=sx(r0);fz=fe=b;fv=0;X[0x2c9be]=t1;}
if(fz==0){SPILL;f_291ee_2(S);FILL;}
{SPILL;f_2b7be_2(S);FILL;}
{int t1=X[0x2cb2e];y0=t1;}
L2887a:;goto L287cf;
}
#undef SPILL
#undef FILL
#define SPILL S.b=b;S.x0=x0;S.y0=y0;S.r0=r0;S.r1=r1;S.r2=r2;S.r5=r5;S.m0=m0;S.m2=m2;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL b=S.b;x0=S.x0;y0=S.y0;r0=S.r0;r1=S.r1;r2=S.r2;r5=S.r5;m0=S.m0;m2=S.m2;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_28860_2(State& S){
i64 b=S.b;int x0=S.x0;int y0=S.y0;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r5=S.r5;u32 m0=S.m0;u32 m2=S.m2;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L28860;
L28788:;{int t1=X[0x2cb27];r0=(t1)&0xffffff;}



{r0=(r0+1)&0xffffff;}
{int t1=sx(r0);X[0x2cb27]=t1;}
{int t1=X[aty(r0)];x0=t1;}
{int t1=x0;X[0x2c987]=t1;}
SPILL;return;
L287cf:;{int v=y0;fc=v>>22&1;y0=sx(v&~0x400000);}
{int v=y0;fc=v>>21&1;y0=sx(v&~0x200000);}
{int v=y0;fc=v>>20&1;y0=sx(v&~0x100000);}
{b=(i64)(182720)<<32;}
{fv=__builtin_add_overflow(b,((i64)y0*128<<9),&b);fz=fe=b;}

{int t1=lim(b);r2=(t1)&0xffffff;}
{int t1=y0;X[0x2cb2a]=t1;}

{int t1=X[atx(r2)];r1=(t1)&0xffffff;}

{int t1=sx(r1);X[0x2cb29]=t1;}
goto L28788;
L28860:;{int v=S.pread(0xffffc2);fc=v>>1&1;}
{r5=(191796)&0xffffff;}
{int t1=sx(r5);X[0x2cb28]=t1;}
{int v=y0;fc=v>>22&1;}
if(!fc)goto L2887a;
{int t1=y0;X[0x2cb2e]=t1;}
{r5=(192628)&0xffffff;}
{int t1=sx(r5);X[0x2c9d0]=t1;}
{SPILL;f_28403_2(S);FILL;}
{int t1=X[0x2c9be];b=(i64)(t1)<<32;}
{int t1=sx(r0);fz=fe=b;fv=0;X[0x2c9be]=t1;}
if(fz==0){SPILL;f_291ee_2(S);FILL;}
{SPILL;f_2b7be_2(S);FILL;}
{int t1=X[0x2cb2e];y0=t1;}
L2887a:;goto L287cf;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.y0=y0;S.r1=r1;S.r5=r5;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;y0=S.y0;r1=S.r1;r5=S.r5;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2887b_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int y0=S.y0;u32 r1=S.r1;u32 r5=S.r5;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L2887b;
L28781:;{a=0;fz=fe=0;fv=0;x0=296;}
{int t1=x0;X[0x2c987]=t1;}
{int t1=lim(a);X[0x2c986]=t1;}
SPILL;return;
L2887b:;{int t1=X[0x2cb28];r5=(t1)&0xffffff;}

{int t1=sx(r5);a=(i64)(t1)<<32;}
{{u64 q=((i64)192308<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz!=0&&(fz<0)==fv))goto L28888;
{int t1=y0;u32 t2=r5;r5=(r5+1)&0xffffff;X[tox(t2)]=t1;}
{r5=(r5+1)&0xffffff;}
{int t1=sx(r5);X[0x2cb28]=t1;}
SPILL;return;
L28888:;{int t1=X[0x2cb29];r1=(t1)&0xffffff;}
{SPILL;f_291b9_1(S);FILL;}
{SPILL;f_2c480_2(S);FILL;}
{SPILL;f_2c6fd_2(S);FILL;}
{b=0;fz=fe=0;fv=0;}
{int t1=sx(r1);X[0x2f0c1]=t1;}
{int t1=lim(b);X[0x2f0c2]=t1;}
{int t1=sx(r1);Y[0x93c]=t1;}
{SPILL;f_2898c_2(S);FILL;}
{r5=(191796)&0xffffff;}
{int t1=sx(r5);X[0x2c9d0]=t1;}
{SPILL;f_28409_2(S);FILL;}
{x0=0;}
{int t1=x0;X[0x2f0c1]=t1;}
goto L28781;
}
#undef SPILL
#undef FILL
#define SPILL S.y0=y0;S.r5=r5;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL y0=S.y0;r5=S.r5;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_28883_2(State& S){
int y0=S.y0;u32 r5=S.r5;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{int t1=y0;u32 t2=r5;r5=(r5+1)&0xffffff;X[tox(t2)]=t1;}
{r5=(r5+1)&0xffffff;}
{int t1=sx(r5);X[0x2cb28]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.r1=r1;S.r5=r5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;r1=S.r1;r5=S.r5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_28888_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;u32 r1=S.r1;u32 r5=S.r5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L28888;
L28781:;{a=0;fz=fe=0;fv=0;x0=296;}
{int t1=x0;X[0x2c987]=t1;}
{int t1=lim(a);X[0x2c986]=t1;}
SPILL;return;
L28888:;{int t1=X[0x2cb29];r1=(t1)&0xffffff;}
{SPILL;f_291b9_1(S);FILL;}
{SPILL;f_2c480_2(S);FILL;}
{SPILL;f_2c6fd_2(S);FILL;}
{b=0;fz=fe=0;fv=0;}
{int t1=sx(r1);X[0x2f0c1]=t1;}
{int t1=lim(b);X[0x2f0c2]=t1;}
{int t1=sx(r1);Y[0x93c]=t1;}
{SPILL;f_2898c_2(S);FILL;}
{r5=(191796)&0xffffff;}
{int t1=sx(r5);X[0x2c9d0]=t1;}
{SPILL;f_28409_2(S);FILL;}
{x0=0;}
{int t1=x0;X[0x2f0c1]=t1;}
goto L28781;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.r0=r0;S.m0=m0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;r0=S.r0;m0=S.m0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_288a3_2(State& S){
i64 a=S.a;int x0=S.x0;u32 r0=S.r0;u32 m0=S.m0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L288a3;
L28788:;{int t1=X[0x2cb27];r0=(t1)&0xffffff;}



{r0=(r0+1)&0xffffff;}
{int t1=sx(r0);X[0x2cb27]=t1;}
{int t1=X[aty(r0)];x0=t1;}
{int t1=x0;X[0x2c987]=t1;}
SPILL;return;
L288a3:;{int v=S.pread(0xffffc2);fc=v>>1&1;}
{a=0;fz=fe=0;fv=0;x0=191796;}
{int t1=x0;X[0x2cb28]=t1;}
{int t1=lim(a);X[0x2c9be]=t1;}
{int t1=x0;X[0x2f0c1]=t1;}
{int t1=x0;X[0x2f0c2]=t1;}
goto L28788;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.y0=y0;S.r2=r2;S.r5=r5;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;y0=S.y0;r2=S.r2;r5=S.r5;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_288b1_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int y0=S.y0;u32 r2=S.r2;u32 r5=S.r5;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L288b1;
L28781:;{a=0;fz=fe=0;fv=0;x0=296;}
{int t1=x0;X[0x2c987]=t1;}
{int t1=lim(a);X[0x2c986]=t1;}
SPILL;return;
L288b1:;{int t1=X[0x2cb28];r5=(t1)&0xffffff;}

{int t1=sx(r5);a=(i64)(t1)<<32;}
{{u64 q=((i64)192308<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz!=0&&(fz<0)==fv))goto L288be;
{int t1=y0;u32 t2=r5;r5=(r5+1)&0xffffff;X[tox(t2)]=t1;}
{r5=(r5+1)&0xffffff;}
{int t1=sx(r5);X[0x2cb28]=t1;}
SPILL;return;
L288be:;{SPILL;f_2895f_2(S);FILL;}
{r2=(179974)&0xffffff;}
{r5=(240)&0xffffff;}
{SPILL;f_28936_2(S);FILL;}
{r2=(179980)&0xffffff;}
{r5=(32)&0xffffff;}
{SPILL;f_28936_2(S);FILL;}
{r2=(180006)&0xffffff;}
{r5=(48)&0xffffff;}
{SPILL;f_28936_2(S);FILL;}
{r2=(164471)&0xffffff;}
{r5=(64)&0xffffff;}
{SPILL;f_28936_2(S);FILL;}
{r2=(168779)&0xffffff;}
{r5=(80)&0xffffff;}
{SPILL;f_28936_2(S);FILL;}
{r2=(168785)&0xffffff;}
{r5=(96)&0xffffff;}
{SPILL;f_28936_2(S);FILL;}
{r2=(171114)&0xffffff;}
{r5=(112)&0xffffff;}
{SPILL;f_28936_2(S);FILL;}
{r2=(171075)&0xffffff;}
{r5=(128)&0xffffff;}
{SPILL;f_28936_2(S);FILL;}
{r2=(170391)&0xffffff;}
{r5=(144)&0xffffff;}
{SPILL;f_28936_2(S);FILL;}
{r2=(170353)&0xffffff;}
{r5=(160)&0xffffff;}
{SPILL;f_28936_2(S);FILL;}
{r2=(174068)&0xffffff;}
{r5=(176)&0xffffff;}
{SPILL;f_28936_2(S);FILL;}
{r2=(174081)&0xffffff;}
{r5=(192)&0xffffff;}
{SPILL;f_28936_2(S);FILL;}
{r2=(170428)&0xffffff;}
{r5=(208)&0xffffff;}
{SPILL;f_28936_2(S);FILL;}
{r2=(164484)&0xffffff;}
{r5=(240)&0xffffff;}
{SPILL;f_28936_2(S);FILL;}
{r2=(170347)&0xffffff;}
{r5=(240)&0xffffff;}
{SPILL;f_28936_2(S);FILL;}
{r2=(168174)&0xffffff;}
{r5=(240)&0xffffff;}
{SPILL;f_28936_2(S);FILL;}
{r2=(179920)&0xffffff;}
{r5=(240)&0xffffff;}
{SPILL;f_28936_2(S);FILL;}
{r2=(168791)&0xffffff;}
{r5=(240)&0xffffff;}
{SPILL;f_28936_2(S);FILL;}
{r2=(176538)&0xffffff;}
{r5=(16)&0xffffff;}
{S.ret=0x2890b;SPILL;f_28954_2(S);if(S.skip){S.skip=0;return;}FILL;}
{r2=(176639)&0xffffff;}
{r5=(17)&0xffffff;}
{S.ret=0x2890f;SPILL;f_28954_2(S);if(S.skip){S.skip=0;return;}FILL;}
{r2=(176695)&0xffffff;}
{r5=(18)&0xffffff;}
{S.ret=0x28913;SPILL;f_28954_2(S);if(S.skip){S.skip=0;return;}FILL;}
{r2=(176699)&0xffffff;}
{r5=(19)&0xffffff;}
{S.ret=0x28917;SPILL;f_28954_2(S);if(S.skip){S.skip=0;return;}FILL;}
{r2=(176679)&0xffffff;}
{r5=(20)&0xffffff;}
{S.ret=0x2891b;SPILL;f_28954_2(S);if(S.skip){S.skip=0;return;}FILL;}
{r2=(176710)&0xffffff;}
{r5=(21)&0xffffff;}
{S.ret=0x2891f;SPILL;f_28954_2(S);if(S.skip){S.skip=0;return;}FILL;}
{r2=(176758)&0xffffff;}
{r5=(22)&0xffffff;}
{S.ret=0x28923;SPILL;f_28954_2(S);if(S.skip){S.skip=0;return;}FILL;}
{r2=(176605)&0xffffff;}
{r5=(23)&0xffffff;}
{S.ret=0x28927;SPILL;f_28954_2(S);if(S.skip){S.skip=0;return;}FILL;}
{r2=(176727)&0xffffff;}
{r5=(24)&0xffffff;}
{S.ret=0x2892b;SPILL;f_28954_2(S);if(S.skip){S.skip=0;return;}FILL;}
{r2=(167503)&0xffffff;}
{r5=(15)&0xffffff;}
{S.ret=0x2892f;SPILL;f_28954_2(S);if(S.skip){S.skip=0;return;}FILL;}
{x0=0;}
{int t1=x0;X[0x2f0c2]=t1;}
{int t1=x0;X[0x2f0c1]=t1;}
goto L28781;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.y0=y0;S.r0=r0;S.r1=r1;S.r2=r2;S.r5=r5;S.m0=m0;S.m2=m2;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;y0=S.y0;r0=S.r0;r1=S.r1;r2=S.r2;r5=S.r5;m0=S.m0;m2=S.m2;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_28936_2(State& S){
i64 a=S.a;int x0=S.x0;int y0=S.y0;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r5=S.r5;u32 m0=S.m0;u32 m2=S.m2;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc28941=0;
{int t1=sx(r5);a=(i64)(t1)<<32;}
{{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;x0=191796;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=182720;}
{int t1=x0;X[0x2c98c]=t1;}
{int t1=lim(a);X[0x2cb28]=t1;}
{int t1=sx(r2);X[0x2c98a]=t1;}
lc28941=16;if(!lc28941)goto L28953;
L28943:;{int t1=X[0x2c98c];r0=(t1)&0xffffff;}
{int t1=X[0x2cb28];r5=(t1)&0xffffff;}
{int t1=X[0x2c98a];r2=(t1)&0xffffff;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;r1=(t2)&0xffffff;}
{SPILL;f_119(S);FILL;}
{u32 t1=r5;int t2=X[atx(t1)];r5=(r5+1)&0xffffff;y0=t2;}
{r5=(r5+1)&0xffffff;a=((i64)y0<<32);}
{int t1=sx(r0);X[0x2c98c]=t1;}
{int t1=sx(r5);X[0x2cb28]=t1;}
{S.ret=0x28952;SPILL;S.call(r2,2);if(S.skip){S.skip=0;return;}FILL;}
 E28941:if(--lc28941>0)goto L28943;
L28953:;SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.y0=y0;S.r1=r1;S.r2=r2;S.r5=r5;S.m2=m2;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;y0=S.y0;r1=S.r1;r2=S.r2;r5=S.r5;m2=S.m2;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_28954_2(State& S){
i64 a=S.a;int x0=S.x0;int y0=S.y0;u32 r1=S.r1;u32 r2=S.r2;u32 r5=S.r5;u32 m2=S.m2;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{int t1=sx(r5);a=(i64)(t1)<<32;}
{{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;x0=191796;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{r1=(2111)&0xffffff;}
{int t1=lim(a);r5=(t1)&0xffffff;}
{SPILL;f_119(S);FILL;}
{int t1=X[atx(r5)];y0=t1;}
{a=((i64)y0<<32);}
SPILL;S.call(r2,2);return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.r0=r0;S.r2=r2;S.r5=r5;S.n2=n2;S.n5=n5;S.m0=m0;S.m1=m1;S.m2=m2;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;r0=S.r0;r2=S.r2;r5=S.r5;n2=S.n2;n5=S.n5;m0=S.m0;m1=S.m1;m2=S.m2;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2895f_2(State& S){
i64 a=S.a;int x0=S.x0;u32 r0=S.r0;u32 r2=S.r2;u32 r5=S.r5;u32 n2=S.n2;u32 n5=S.n5;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc28985=0;int lc28abc=0;int lc2896c=0;
{int t1=X[0x2ed34];a=(i64)(t1)<<32;}
{x0=65536;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)==fv)goto L28977;
{int t1=x0;X[0x2ed34]=t1;}
{a=(i64)(191796)<<32;}
{{u64 q=((i64)480<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{n5=(2)&0xffffff;}
{int t1=lim(a);r5=(t1)&0xffffff;}
lc2896c=16;if(!lc2896c)goto L28971;
L2896e:;{int t1=X[atx(r5)];x0=t1;}
{int v=x0;fc=v>>19&1;x0=sx(v&~0x80000);}
{int t1=x0;u32 t2=r5;r5=(r5+n5)&0xffffff;X[tox(t2)]=t1;} E2896c:if(--lc2896c>0)goto L2896e;
L28971:;{x0=65536;}
{int t1=x0;X[0x2ed54]=t1;}
{x0=4194304;}
{int t1=x0;X[0x2ed64]=t1;}
L28977:;{int t1=X[0x2ed34];a=(i64)(t1)<<32;}
{x0=131072;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)==fv)goto L2898a;
{int t1=x0;X[0x2ed34]=t1;}
{a=(i64)(191796)<<32;}
{{u64 q=((i64)416<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{n5=(2)&0xffffff;}
{int t1=lim(a);r5=(t1)&0xffffff;}
{x0=0;}
lc28985=16;if(!lc28985)goto L28988;
L28987:;{int t1=x0;u32 t2=r5;r5=(r5+n5)&0xffffff;X[tox(t2)]=t1;} E28985:if(--lc28985>0)goto L28987;
L28988:;goto L28aab;
L2898a:;goto L28aca;
L28aab:;{int t1=X[0x2c9b7];r0=(t1)&0xffffff;}
{m0=(319)&0xffffff;}
{n2=(2)&0xffffff;}
{r2=(192306)&0xffffff;}
{int t1=X[0x2ed36];x0=t1;}
{a=((i64)x0*128<<9);fv=0;fz=fe=a;}
{int t1=X[0x2ed34];x0=t1;}
{fv=__builtin_add_overflow(a,((i64)x0*32768<<9),&a);fz=fe=a;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2-n2)&0xffffff;x0=t2;}
{r0=modu(r0,-sx(1),0x13f);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}

{int t1=lim(a);u32 t2=r0;r0=modu(r0,-sx(1),0x13f);X[tox(t2)]=t1;}
lc28abc=85;if(!lc28abc)goto L28ac6;
L28abe:;{u32 t1=r2;int t2=X[atx(t1)];r2=(r2-n2)&0xffffff;x0=t2;}
{a=((i64)x0*128<<9);fv=0;fz=fe=a;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2-n2)&0xffffff;x0=t2;}
{fv=__builtin_add_overflow(a,((i64)x0*32768<<9),&a);fz=fe=a;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2-n2)&0xffffff;x0=t2;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}

{int t1=sx(a>>32);u32 t2=r0;r0=modu(r0,-sx(1),0x13f);X[tox(t2)]=t1;} E28abc:if(--lc28abc>0)goto L28abe;
L28ac6:;{x0=-786188;}
{int t1=x0;X[tox(r0)]=t1;}
goto L28ad3;
L28aca:;{int t1=X[0x2c9b7];r0=(t1)&0xffffff;}
{m0=(319)&0xffffff;}


{x0=-723724;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=modu(r,-sx(1),0x13f);}r0=t2;X[tox(t2)]=t1;}
L28ad3:;{int t1=sx(m1);m0=(t1)&0xffffff;}
{int t1=sx(r0);X[0x2c9b7]=t1;}
{int v=S.pread(0xffffc2);fc=v>>1&1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.r0=r0;S.r2=r2;S.n2=n2;S.m0=m0;S.m1=m1;S.m2=m2;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;r0=S.r0;r2=S.r2;n2=S.n2;m0=S.m0;m1=S.m1;m2=S.m2;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2898c_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;u32 r0=S.r0;u32 r2=S.r2;u32 n2=S.n2;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc28abc=0;
{int t1=X[0x2ed34];a=(i64)(t1)<<32;}
{x0=65536;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)==fv)goto L289b2;
{int t1=x0;X[0x2ed34]=t1;}
{x0=3735552;}
{int t1=x0;X[0x2ee54]=t1;}
{x0=2359296;}
{int t1=x0;X[0x2ee76]=t1;}
{x0=6291456;}
{int t1=x0;X[0x2ed5e]=t1;}
{x0=0;}
{int t1=x0;X[0x2ee58]=t1;}
{int t1=x0;X[0x2ee5a]=t1;}
{int t1=x0;X[0x2ee5c]=t1;}
{int t1=x0;X[0x2ee4e]=t1;}
{int t1=x0;X[0x2eeb0]=t1;}
{int t1=X[0x2ef2a];a=(i64)(t1)<<32;}
{{u32 s=(a>>32)&0xffffff;int n=5;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;}
{int t1=X[0x2ef30];x0=t1;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{set1(a,(int)(a>>32)&(6488064));fz=sx(a>>32);fv=0;}

{int t1=sx(a>>32);X[0x2ed3c]=t1;}
L289b2:;{int t1=X[0x2ed34];a=(i64)(t1)<<32;}
{x0=131072;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)==fv)goto L289ca;
{int t1=x0;X[0x2ed34]=t1;}
{int t1=X[0x2ed3c];a=(i64)(t1)<<32;}
{x0=196608;}
{set1(a,(int)(a>>32)&(x0));fz=sx(a>>32);fv=0;}
if(fz!=0)goto L289c2;
{set1(a,(int)(a>>32)|(x0));fz=sx(a>>32);fv=0;}

{int t1=lim(a);X[0x2ed3c]=t1;}
L289c2:;{int t1=X[0x2ee0e];a=(i64)(t1)<<32;}
{{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;x0=8323072;}
{set1(a,(int)(a>>32)&(x0));fz=sx(a>>32);fv=0;x0=4194304;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}

{int t1=lim(a);X[0x2ee0e]=t1;}
L289ca:;{int t1=X[0x2ed34];a=(i64)(t1)<<32;}
{x0=196608;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)==fv)goto L289df;
{int t1=x0;X[0x2ed34]=t1;}
{x0=0;}
{int t1=x0;X[0x2ed80]=t1;}
{int t1=x0;X[0x2ee5e]=t1;}
{int t1=x0;X[0x2eed2]=t1;}
{int t1=x0;X[0x2eed6]=t1;}
{x0=4194304;}
{int t1=x0;X[0x2eed4]=t1;}
{int t1=x0;X[0x2eed8]=t1;}
L289df:;{int t1=X[0x2ed34];a=(i64)(t1)<<32;}
{x0=262144;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)==fv)goto L289ef;
{int t1=x0;X[0x2ed34]=t1;}
{x0=65536;}
{int t1=x0;X[0x2ee66]=t1;}
{x0=0;}
{int t1=x0;X[0x2eef6]=t1;}
{x0=2097152;}
{int t1=x0;X[0x2eef8]=t1;}
L289ef:;{int t1=X[0x2ed34];a=(i64)(t1)<<32;}
{x0=327680;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)==fv)goto L28a4e;
{int t1=x0;X[0x2ed34]=t1;}
{x0=0;}
{int t1=x0;X[0x2ee86]=t1;}
{int t1=x0;X[0x2ee78]=t1;}
{int t1=x0;X[0x2ee80]=t1;}
{int t1=x0;X[0x2eefa]=t1;}
{int t1=x0;X[0x2ef2a]=t1;}
{int t1=x0;X[0x2ef2c]=t1;}
{x0=4194304;}
{int t1=x0;X[0x2ee88]=t1;}
{int t1=x0;X[0x2ee8a]=t1;}
{int t1=x0;X[0x2ee22]=t1;}
{int t1=x0;X[0x2ed82]=t1;}
{x0=65536;}
{int t1=x0;X[0x2ee04]=t1;}
{int t1=x0;X[0x2ee14]=t1;}
{x0=2621440;}
{int t1=x0;X[0x2ee8c]=t1;}
{x0=4194304;}
{x1=65536;}
{int t1=X[0x2edbc];a=(i64)(t1)<<32;}
{int t1=X[0x2edc2];{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;b=(i64)(t1)<<32;}
if(fz!=0){b=((i64)x0<<32);}
{int t1=X[0x2edd4];a=(i64)(t1)<<32;}
{int t1=lim(b);X[0x2edc2]=t1;}
{int t1=X[0x2edda];{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;b=(i64)(t1)<<32;}
if(fz!=0){b=((i64)x0<<32);}

{int t1=lim(b);X[0x2edda]=t1;}
{x0=196608;}
{int t1=x0;X[0x2eedc]=t1;}
{x0=0;}
{int t1=x0;X[0x2eede]=t1;}
{x0=2359296;}
{int t1=x0;X[0x2eee0]=t1;}
{x0=7340032;}
{int t1=x0;X[0x2eee2]=t1;}
{x0=3145728;}
{int t1=x0;X[0x2eee4]=t1;}
{x0=4194304;}
{int t1=x0;X[0x2eee6]=t1;}
{x0=8323072;}
{int t1=x0;X[0x2eee8]=t1;}
{x0=851968;}
{x1=5373952;}
{int t1=X[0x2eeb0];a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;}
if((fz!=0&&(fz<0)==fv)){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz!=0&&(fz<0)==fv)){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)x1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a; fz=z;fe=e;fv=v;fc=c;}

{int t1=lim(a);X[0x2eeb0]=t1;}
{int t1=X[0x2eeb2];a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;}
if((fz!=0&&(fz<0)==fv)){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz!=0&&(fz<0)==fv)){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)x1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a; fz=z;fe=e;fv=v;fc=c;}

{int t1=lim(a);X[0x2eeb2]=t1;}
L28a4e:;{int t1=X[0x2ed34];a=(i64)(t1)<<32;}
{x0=393216;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)==fv)goto L28a74;
{int t1=x0;X[0x2ed34]=t1;}
{x0=8323072;}
{int t1=x0;X[0x2ed4a]=t1;}
{x0=0;}
{int t1=x0;X[0x2eea8]=t1;}
{int t1=x0;X[0x2ee38]=t1;}
{int t1=x0;X[0x2ee40]=t1;}
{x0=4194304;}
{int t1=x0;X[0x2ee3e]=t1;}
{int t1=X[0x2ee36];a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;x0=262144;}
{int t1=X[0x2ee56];b=(i64)(t1)<<32;}
if(fz==0){b=((i64)x0<<32);}

{int t1=lim(b);X[0x2ee56]=t1;}
if(fz==0)goto L28a74;
{a=0;fz=fe=0;fv=0;y0=196608;}
{{u64 q=((i64)y0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;x1=65536;}
if(fz==0){b=((i64)x0<<32);}
if(fz==0){a=((i64)x1<<32);}
{int t1=lim(b);X[0x2ee56]=t1;}
{int t1=lim(a);X[0x2ee38]=t1;}
L28a74:;{int t1=X[0x2ed34];a=(i64)(t1)<<32;}
{x0=458752;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)==fv)goto L28aaa;
{int t1=x0;X[0x2ed34]=t1;}
{x0=4194304;}
{int t1=x0;X[0x2eeec]=t1;}
{int t1=x0;X[0x2eef2]=t1;}
{int t1=x0;X[0x2eef4]=t1;}
{x0=2818048;}
{int t1=x0;X[0x2ee8e]=t1;}
{x0=5570560;}
{int t1=x0;X[0x2ee90]=t1;}
{x0=4653056;}
{int t1=x0;X[0x2eeee]=t1;}
{x0=3342336;}
{int t1=x0;X[0x2eef0]=t1;}
{x0=196608;}
{int t1=x0;X[0x2ef02]=t1;}
{int t1=x0;X[0x2ef08]=t1;}
{int t1=x0;X[0x2ef0e]=t1;}
{x0=0;}
{int t1=x0;X[0x2ef04]=t1;}
{int t1=x0;X[0x2ef0a]=t1;}
{int t1=x0;X[0x2ef10]=t1;}
{int t1=x0;X[0x2ef30]=t1;}
{int t1=x0;X[0x2ee9a]=t1;}
{int t1=x0;X[0x2ee9c]=t1;}
{x0=4194304;}
{int t1=x0;X[0x2ef06]=t1;}
{int t1=x0;X[0x2ef0c]=t1;}
{int t1=x0;X[0x2ef12]=t1;}
goto L28aab;
L28aaa:;goto L28aca;
L28aab:;{int t1=X[0x2c9b7];r0=(t1)&0xffffff;}
{m0=(319)&0xffffff;}
{n2=(2)&0xffffff;}
{r2=(192306)&0xffffff;}
{int t1=X[0x2ed36];x0=t1;}
{a=((i64)x0*128<<9);fv=0;fz=fe=a;}
{int t1=X[0x2ed34];x0=t1;}
{fv=__builtin_add_overflow(a,((i64)x0*32768<<9),&a);fz=fe=a;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2-n2)&0xffffff;x0=t2;}
{r0=modu(r0,-sx(1),0x13f);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}

{int t1=lim(a);u32 t2=r0;r0=modu(r0,-sx(1),0x13f);X[tox(t2)]=t1;}
lc28abc=85;if(!lc28abc)goto L28ac6;
L28abe:;{u32 t1=r2;int t2=X[atx(t1)];r2=(r2-n2)&0xffffff;x0=t2;}
{a=((i64)x0*128<<9);fv=0;fz=fe=a;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2-n2)&0xffffff;x0=t2;}
{fv=__builtin_add_overflow(a,((i64)x0*32768<<9),&a);fz=fe=a;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2-n2)&0xffffff;x0=t2;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}

{int t1=sx(a>>32);u32 t2=r0;r0=modu(r0,-sx(1),0x13f);X[tox(t2)]=t1;} E28abc:if(--lc28abc>0)goto L28abe;
L28ac6:;{x0=-786188;}
{int t1=x0;X[tox(r0)]=t1;}
goto L28ad3;
L28aca:;{int t1=X[0x2c9b7];r0=(t1)&0xffffff;}
{m0=(319)&0xffffff;}


{x0=-723724;}
{int t1=x0;u32 t2=r0;{u32&r=t2;r=modu(r,-sx(1),0x13f);}r0=t2;X[tox(t2)]=t1;}
L28ad3:;{int t1=sx(m1);m0=(t1)&0xffffff;}
{int t1=sx(r0);X[0x2c9b7]=t1;}
{int v=S.pread(0xffffc2);fc=v>>1&1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.r0=r0;S.r2=r2;S.n2=n2;S.m0=m0;S.m1=m1;S.m2=m2;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;r0=S.r0;r2=S.r2;n2=S.n2;m0=S.m0;m1=S.m1;m2=S.m2;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_28aab_2(State& S){
i64 a=S.a;int x0=S.x0;u32 r0=S.r0;u32 r2=S.r2;u32 n2=S.n2;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc28abc=0;
{int t1=X[0x2c9b7];r0=(t1)&0xffffff;}
{m0=(319)&0xffffff;}
{n2=(2)&0xffffff;}
{r2=(192306)&0xffffff;}
{int t1=X[0x2ed36];x0=t1;}
{a=((i64)x0*128<<9);fv=0;fz=fe=a;}
{int t1=X[0x2ed34];x0=t1;}
{fv=__builtin_add_overflow(a,((i64)x0*32768<<9),&a);fz=fe=a;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2-n2)&0xffffff;x0=t2;}
{r0=modu(r0,-sx(1),0x13f);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}

{int t1=lim(a);u32 t2=r0;r0=modu(r0,-sx(1),0x13f);X[tox(t2)]=t1;}
lc28abc=85;if(!lc28abc)goto L28ac6;
L28abe:;{u32 t1=r2;int t2=X[atx(t1)];r2=(r2-n2)&0xffffff;x0=t2;}
{a=((i64)x0*128<<9);fv=0;fz=fe=a;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2-n2)&0xffffff;x0=t2;}
{fv=__builtin_add_overflow(a,((i64)x0*32768<<9),&a);fz=fe=a;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2-n2)&0xffffff;x0=t2;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}

{int t1=sx(a>>32);u32 t2=r0;r0=modu(r0,-sx(1),0x13f);X[tox(t2)]=t1;} E28abc:if(--lc28abc>0)goto L28abe;
L28ac6:;{x0=-786188;}
{int t1=x0;X[tox(r0)]=t1;}
goto L28ad3;
L28ad3:;{int t1=sx(m1);m0=(t1)&0xffffff;}
{int t1=sx(r0);X[0x2c9b7]=t1;}
{int v=S.pread(0xffffc2);fc=v>>1&1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r5=r5;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r5=S.r5;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_28afc_1(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r5=S.r5;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{int t1=X[0x28ae2];a=(i64)(t1)<<32;}
{int t1=X[0x28ae3];set0(a,t1);}
{int t1=X[0x28ae4];b=(i64)(t1)<<32;}
{int t1=X[0x28ae5];set0(b,t1);}
{int t1=X[0x28aed];{u64 q=a;fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;y1=t1;}
{{i64 s=b;int n=22;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{{u64 q=((i64)y1<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz!=0&&(fz<0)==fv)){b=((i64)y1<<32);}
{{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}

{int t1=lim(b);X[0x28aee]=t1;}
{{i64 s=b;int n=24;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
if((fe>>55)!=(fe>>63)){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}

{int t1=lim(a);X[0x28ae2]=t1;}
{int t1=sx(a>>8);X[0x28ae3]=t1;}
{int t1=X[0x28ae4];a=(i64)(t1)<<32;}
{int t1=X[0x28ae5];b=((i64)y1<<32);set0(a,t1);}
{{i64 s=b;int n=24;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
if((fe>>55)!=(fe>>63)){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}

{int t1=lim(a);X[0x28ae4]=t1;}
{int t1=sx(a>>8);X[0x28ae5]=t1;}
{int t1=X[0x28afb];r5=(t1)&0xffffff;}
{int t1=X[0x28aea];a=(i64)(t1)<<32;}
{{u64 q=((i64)1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}

{int t1=lim(a);X[0x28aea]=t1;}
{S.ret=0x28b2b;SPILL;S.call(r5,1);if(S.skip){S.skip=0;return;}FILL;}
goto L28d5d;
L28d5d:;{int t1=X[0x28ae2];a=(i64)(t1)<<32;}
{int t1=X[0x28ae3];set0(a,t1);}
{int t1=lim(a);X[0x8eb]=t1;}
{int t1=sx(a>>8);Y[0x8eb]=t1;}
{int t1=X[0x28ae8];x0=t1;}
{int t1=x0;X[0x8ed]=t1;}
{int t1=X[0x28aee];a=(i64)(t1)<<32;}
{{i64 s=a;int n=8;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{i64 s=a;int n=8;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}

{int t1=lim(a);y0=t1;}
{int t1=lim(a);Y[0x8e9]=t1;}
{int t1=X[0x28aef];a=(i64)(t1)<<32;}
{{i64 s=a;int n=8;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{i64 s=a;int n=8;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}

{int t1=lim(a);y0=t1;}
{int t1=lim(a);X[0x8ee]=t1;}
{int t1=X[0x28ae8];x0=t1;}
{int t1=x0;X[0x93d]=t1;}
goto L2b1e7;
L2b1e7:;{a=(i64)(32768)<<32;}
fc=0;
for(int q=24;q>0;q--){{{int o=a<0;int c=o!=(y0<0);u64 q=((u64)a<<1)|((u64)fc<<8);u64 v=(u64)(i64)y0<<32;fv=((i64)q<0)!=o;a=(i64)(c?q+v:q-v);fc=a>=0;}}}
{int t1=X[0x93b];b=(i64)(t1)<<32;}
{int t1=X[0x93a];fz=fe=b;fv=0;x0=t1;}
if(fz==0){b=((i64)x0<<32);}
{int t1=sx(a>>8);x1=t1;}
{int t1=lim(b);x0=t1;}
{a=((i64)x1*x0<<9);fv=0;fz=fe=a;}
{int t1=Y[0x93d];x0=t1;}
{{i64 s=a;int n=23;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
L2b1f7:;{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz!=0&&(fz<0)==fv)){i64 z=fz,e=fe;int v=fv,c=fc;{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
if((fz!=0&&(fz<0)==fv))goto L2b1f7;
{int t1=X[0x935];fz=fe=a;fv=0;y0=t1;}
if(fz==0){a=((i64)y0<<32);}
goto L2b209;
L2b209:;{int t1=Y[0x93d];x0=t1;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz!=0&&(fz<0)==fv)){a=((i64)x0<<32);}

{int t1=lim(a);b=a;X[0x936]=t1;}
{int t1=Y[0x93c];a=(i64)(t1)<<32;}
{int t1=X[0x93d];x0=t1;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=0;}
{int t1=x0;X[0x93d]=t1;}
{int t1=X[0x937];y0=t1;}
if(fz==0)goto L2b21c;
{int t1=lim(b);Y[0x936]=t1;}
L2b21c:;{x0=1677722;}
{a=((i64)y0*x0<<9);fv=0;fz=fe=a;}
{int t1=X[0x936];x0=t1;}
{int t1=lim(a);y1=t1;}
{a=((i64)x0*y1<<9);fv=0;fz=fe=a;}

{int t1=lim(a);Y[0x937]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r5=r5;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r5=S.r5;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_28afc_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r5=S.r5;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{int t1=X[0x28ae2];a=(i64)(t1)<<32;}
{int t1=X[0x28ae3];set0(a,t1);}
{int t1=X[0x28ae4];b=(i64)(t1)<<32;}
{int t1=X[0x28ae5];set0(b,t1);}
{int t1=X[0x28aed];{u64 q=a;fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;y1=t1;}
{{i64 s=b;int n=22;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{{u64 q=((i64)y1<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz!=0&&(fz<0)==fv)){b=((i64)y1<<32);}
{{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}

{int t1=lim(b);X[0x28aee]=t1;}
{{i64 s=b;int n=24;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
if((fe>>55)!=(fe>>63)){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}

{int t1=lim(a);X[0x28ae2]=t1;}
{int t1=sx(a>>8);X[0x28ae3]=t1;}
{int t1=X[0x28ae4];a=(i64)(t1)<<32;}
{int t1=X[0x28ae5];b=((i64)y1<<32);set0(a,t1);}
{{i64 s=b;int n=24;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
if((fe>>55)!=(fe>>63)){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}

{int t1=lim(a);X[0x28ae4]=t1;}
{int t1=sx(a>>8);X[0x28ae5]=t1;}
{int t1=X[0x28afb];r5=(t1)&0xffffff;}
{int t1=X[0x28aea];a=(i64)(t1)<<32;}
{{u64 q=((i64)1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}

{int t1=lim(a);X[0x28aea]=t1;}
{S.ret=0x28b2b;SPILL;S.call(r5,2);if(S.skip){S.skip=0;return;}FILL;}
goto L28d5d;
L28d5d:;{int t1=X[0x28ae2];a=(i64)(t1)<<32;}
{int t1=X[0x28ae3];set0(a,t1);}
{int t1=lim(a);X[0x8eb]=t1;}
{int t1=sx(a>>8);Y[0x8eb]=t1;}
{int t1=X[0x28ae8];x0=t1;}
{int t1=x0;X[0x8ed]=t1;}
{int t1=X[0x28aee];a=(i64)(t1)<<32;}
{{i64 s=a;int n=8;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{i64 s=a;int n=8;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}

{int t1=lim(a);y0=t1;}
{int t1=lim(a);Y[0x8e9]=t1;}
{int t1=X[0x28aef];a=(i64)(t1)<<32;}
{{i64 s=a;int n=8;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{i64 s=a;int n=8;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}

{int t1=lim(a);y0=t1;}
{int t1=lim(a);X[0x8ee]=t1;}
{int t1=X[0x28ae8];x0=t1;}
{int t1=x0;X[0x93d]=t1;}
goto L2b1e7;
L2b1e7:;{a=(i64)(32768)<<32;}
fc=0;
for(int q=24;q>0;q--){{{int o=a<0;int c=o!=(y0<0);u64 q=((u64)a<<1)|((u64)fc<<8);u64 v=(u64)(i64)y0<<32;fv=((i64)q<0)!=o;a=(i64)(c?q+v:q-v);fc=a>=0;}}}
{int t1=X[0x93b];b=(i64)(t1)<<32;}
{int t1=X[0x93a];fz=fe=b;fv=0;x0=t1;}
if(fz==0){b=((i64)x0<<32);}
{int t1=sx(a>>8);x1=t1;}
{int t1=lim(b);x0=t1;}
{a=((i64)x1*x0<<9);fv=0;fz=fe=a;}
{int t1=Y[0x93d];x0=t1;}
{{i64 s=a;int n=23;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
L2b1f7:;{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz!=0&&(fz<0)==fv)){i64 z=fz,e=fe;int v=fv,c=fc;{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
if((fz!=0&&(fz<0)==fv))goto L2b1f7;
{int t1=X[0x935];fz=fe=a;fv=0;y0=t1;}
if(fz==0){a=((i64)y0<<32);}
goto L2b209;
L2b209:;{int t1=Y[0x93d];x0=t1;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz!=0&&(fz<0)==fv)){a=((i64)x0<<32);}

{int t1=lim(a);b=a;X[0x936]=t1;}
{int t1=Y[0x93c];a=(i64)(t1)<<32;}
{int t1=X[0x93d];x0=t1;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=0;}
{int t1=x0;X[0x93d]=t1;}
{int t1=X[0x937];y0=t1;}
if(fz==0)goto L2b21c;
{int t1=lim(b);Y[0x936]=t1;}
L2b21c:;{x0=1677722;}
{a=((i64)y0*x0<<9);fv=0;fz=fe=a;}
{int t1=X[0x936];x0=t1;}
{int t1=lim(a);y1=t1;}
{a=((i64)x0*y1<<9);fv=0;fz=fe=a;}

{int t1=lim(a);Y[0x937]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_28b2d_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L28b2d;
L128:;SPILL;return;
L28b2d:;{x0=166701;}
{int t1=x0;X[0x28afb]=t1;}
{int t1=X[0x28af4];b=(i64)(t1)<<32;}
{{u64 q=((i64)1048576<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz!=0&&(fz<0)==fv))goto L28b4b;
{y0=32768;}
{int t1=X[0x28af1];x0=t1;}
{b=((i64)x0<<32);}
{int t1=X[0x28aed];fv=__builtin_sub_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x0=t1;}
{int t1=X[0x28aef];fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x0=t1;}
{a=((i64)x0<<32);}
{int t1=X[0x28af0];set0(a,t1);}
{int t1=lim(b);fv=__builtin_sub_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t1;}
{int t1=lim(b);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;X[0x28af1]=t1;}

{int t1=lim(a);X[0x28aef]=t1;}
{int t1=sx(a>>8);X[0x28af0]=t1;}
SPILL;return;
L28b4b:;{x0=166731;}
{int t1=x0;X[0x28afb]=t1;}
{int t1=X[0x28af4];b=(i64)(t1)<<32;}
{{u64 q=((i64)1048576<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz!=0&&(fz<0)==fv))goto L128;
{int t1=X[0x28aef];a=(i64)(t1)<<32;}
{int t1=X[0x28aed];x1=t1;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=131072;}
{{u64 q=mag(((i64)x0<<32)),p=mag(a);fc=q>p;fz=fe=(i64)(p-q);}fv=0;}
if((fz<0)!=fv)goto L28b2d;
{int t1=X[0x28aed];a=0;fz=fe=0;fv=0;x0=t1;}
{int t1=x0;X[0x28aef]=t1;}
{int t1=lim(a);X[0x28af0]=t1;}
{int t1=x0;X[0x28af1]=t1;}
{int t1=x0;Y[0x93c]=t1;}
goto L28b2d;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_28b4b_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L28b4b;
L128:;SPILL;return;
L28b2d:;{x0=166701;}
{int t1=x0;X[0x28afb]=t1;}
{int t1=X[0x28af4];b=(i64)(t1)<<32;}
{{u64 q=((i64)1048576<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz!=0&&(fz<0)==fv))goto L28b4b;
{y0=32768;}
{int t1=X[0x28af1];x0=t1;}
{b=((i64)x0<<32);}
{int t1=X[0x28aed];fv=__builtin_sub_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x0=t1;}
{int t1=X[0x28aef];fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x0=t1;}
{a=((i64)x0<<32);}
{int t1=X[0x28af0];set0(a,t1);}
{int t1=lim(b);fv=__builtin_sub_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t1;}
{int t1=lim(b);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;X[0x28af1]=t1;}

{int t1=lim(a);X[0x28aef]=t1;}
{int t1=sx(a>>8);X[0x28af0]=t1;}
SPILL;return;
L28b4b:;{x0=166731;}
{int t1=x0;X[0x28afb]=t1;}
{int t1=X[0x28af4];b=(i64)(t1)<<32;}
{{u64 q=((i64)1048576<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz!=0&&(fz<0)==fv))goto L128;
{int t1=X[0x28aef];a=(i64)(t1)<<32;}
{int t1=X[0x28aed];x1=t1;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x0=131072;}
{{u64 q=mag(((i64)x0<<32)),p=mag(a);fc=q>p;fz=fe=(i64)(p-q);}fv=0;}
if((fz<0)!=fv)goto L28b2d;
{int t1=X[0x28aed];a=0;fz=fe=0;fv=0;x0=t1;}
{int t1=x0;X[0x28aef]=t1;}
{int t1=lim(a);X[0x28af0]=t1;}
{int t1=x0;X[0x28af1]=t1;}
{int t1=x0;Y[0x93c]=t1;}
goto L28b2d;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_28b66_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L28b66;
L128:;SPILL;return;
L28b66:;{int t1=X[0x28aea];b=(i64)(t1)<<32;}
{{i64 s=b;int n=7;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{{u64 q=((i64)23437<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz<0)!=fv)goto L128;
{a=(i64)(166792)<<32;}
{fv=__builtin_add_overflow(a,((i64)y0*128<<9),&a);fz=fe=a;}
{SPILL;f_12f_1(S);FILL;}
{int t1=lim(a);int t2=X[0x28ad9];x1=t1;y1=t2;}
{a=((i64)y1*x1<<9);fv=0;fz=fe=a;}
{{i64 s=a;int n=8;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}

{int t1=lim(a);y0=t1;}
{int t1=X[0x28ada];a=(i64)(t1)<<32;}
{{i64 s=a;int n=13;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
fc=0;
for(int q=24;q>0;q--){{{int o=a<0;int c=o!=(y0<0);u64 q=((u64)a<<1)|((u64)fc<<8);u64 v=(u64)(i64)y0<<32;fv=((i64)q<0)!=o;a=(i64)(c?q+v:q-v);fc=a>=0;}}}
{int t1=y0;X[0x28aed]=t1;}
{int t1=y0;X[0x28aee]=t1;}
{int t1=y0;X[0x28aef]=t1;}
{int t1=y0;X[0x28af1]=t1;}
{int t1=sx(a>>8);X[0x28aeb]=t1;}
goto L28d5d;
L28d5d:;{int t1=X[0x28ae2];a=(i64)(t1)<<32;}
{int t1=X[0x28ae3];set0(a,t1);}
{int t1=lim(a);X[0x8eb]=t1;}
{int t1=sx(a>>8);Y[0x8eb]=t1;}
{int t1=X[0x28ae8];x0=t1;}
{int t1=x0;X[0x8ed]=t1;}
{int t1=X[0x28aee];a=(i64)(t1)<<32;}
{{i64 s=a;int n=8;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{i64 s=a;int n=8;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}

{int t1=lim(a);y0=t1;}
{int t1=lim(a);Y[0x8e9]=t1;}
{int t1=X[0x28aef];a=(i64)(t1)<<32;}
{{i64 s=a;int n=8;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{i64 s=a;int n=8;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}

{int t1=lim(a);y0=t1;}
{int t1=lim(a);X[0x8ee]=t1;}
{int t1=X[0x28ae8];x0=t1;}
{int t1=x0;X[0x93d]=t1;}
goto L2b1e7;
L2b1e7:;{a=(i64)(32768)<<32;}
fc=0;
for(int q=24;q>0;q--){{{int o=a<0;int c=o!=(y0<0);u64 q=((u64)a<<1)|((u64)fc<<8);u64 v=(u64)(i64)y0<<32;fv=((i64)q<0)!=o;a=(i64)(c?q+v:q-v);fc=a>=0;}}}
{int t1=X[0x93b];b=(i64)(t1)<<32;}
{int t1=X[0x93a];fz=fe=b;fv=0;x0=t1;}
if(fz==0){b=((i64)x0<<32);}
{int t1=sx(a>>8);x1=t1;}
{int t1=lim(b);x0=t1;}
{a=((i64)x1*x0<<9);fv=0;fz=fe=a;}
{int t1=Y[0x93d];x0=t1;}
{{i64 s=a;int n=23;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
L2b1f7:;{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz!=0&&(fz<0)==fv)){i64 z=fz,e=fe;int v=fv,c=fc;{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
if((fz!=0&&(fz<0)==fv))goto L2b1f7;
{int t1=X[0x935];fz=fe=a;fv=0;y0=t1;}
if(fz==0){a=((i64)y0<<32);}
goto L2b209;
L2b209:;{int t1=Y[0x93d];x0=t1;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz!=0&&(fz<0)==fv)){a=((i64)x0<<32);}

{int t1=lim(a);b=a;X[0x936]=t1;}
{int t1=Y[0x93c];a=(i64)(t1)<<32;}
{int t1=X[0x93d];x0=t1;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=0;}
{int t1=x0;X[0x93d]=t1;}
{int t1=X[0x937];y0=t1;}
if(fz==0)goto L2b21c;
{int t1=lim(b);Y[0x936]=t1;}
L2b21c:;{x0=1677722;}
{a=((i64)y0*x0<<9);fv=0;fz=fe=a;}
{int t1=X[0x936];x0=t1;}
{int t1=lim(a);y1=t1;}
{a=((i64)x0*y1<<9);fv=0;fz=fe=a;}

{int t1=lim(a);Y[0x937]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_28c70_2(State& S){
i64 a=S.a;int x0=S.x0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{int t1=X[0x28adb];x0=t1;}
{int t1=x0;X[0x28af4]=t1;}
{int t1=lim(a);X[0x28ae2]=t1;}
{int t1=sx(a>>8);X[0x28ae3]=t1;}
{int t1=lim(a);X[0x28ae4]=t1;}
{int t1=sx(a>>8);X[0x28ae5]=t1;}
{int t1=X[0x28af2];x0=t1;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}

{int t1=lim(a);X[0x28ae6]=t1;}
{x0=0;}
{int t1=x0;X[0x28aec]=t1;}
{int t1=x0;X[0x28af7]=t1;}
{int t1=x0;X[0x28af8]=t1;}
{int t1=x0;X[0x28af9]=t1;}
{int t1=X[0x28aeb];x0=t1;}
{int t1=x0;X[0x28aea]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_28c74_2(State& S){
i64 a=S.a;int x0=S.x0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{int t1=lim(a);X[0x28ae2]=t1;}
{int t1=sx(a>>8);X[0x28ae3]=t1;}
{int t1=lim(a);X[0x28ae4]=t1;}
{int t1=sx(a>>8);X[0x28ae5]=t1;}
{int t1=X[0x28af2];x0=t1;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}

{int t1=lim(a);X[0x28ae6]=t1;}
{x0=0;}
{int t1=x0;X[0x28aec]=t1;}
{int t1=x0;X[0x28af7]=t1;}
{int t1=x0;X[0x28af8]=t1;}
{int t1=x0;X[0x28af9]=t1;}
{int t1=X[0x28aeb];x0=t1;}
{int t1=x0;X[0x28aea]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
}
