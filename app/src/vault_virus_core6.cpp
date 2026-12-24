// SPDX-License-Identifier: GPL-3.0-or-later
// The Virus C's own synthesis program, translated from its DSP56362 code by ~/tools/virus_re/gen/gen.py. Never edited by hand.
#include "vault_virus_core.hpp"
namespace virus {
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.n0=n0;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;n0=S.n0;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_29f1e_2(State& S){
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
{SPILL;f_29fcc_2(S);FILL;}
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
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.n0=n0;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;n0=S.n0;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_29f74_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 n0=S.n0;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc29fc6=0;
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
{SPILL;f_29fcc_2(S);FILL;}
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
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.n0=n0;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;n0=S.n0;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_29f76_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 n0=S.n0;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc29fc6=0;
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
{SPILL;f_29fcc_2(S);FILL;}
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
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.r6=r6;S.n1=n1;S.n4=n4;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;r6=S.r6;n1=S.n1;n4=S.n4;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_29fcc_1(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 r6=S.r6;u32 n1=S.n1;u32 n4=S.n4;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc2a009=0;int lc29fe8=0;
{r4=(2304)&0xffffff;}
{r1=(2311)&0xffffff;}
{r0=(2312)&0xffffff;}
{r5=(2314)&0xffffff;}
{n1=(2)&0xffffff;}
{n4=(2)&0xffffff;}
{int t1=X[0x2ce41];a=(i64)(t1)<<32;}
{int t1=X[0x2ce40];fz=fe=a;fv=0;r2=(t1)&0xffffff;}
if(fz!=0)goto L2a029;
{S.ret=0x29fdc;SPILL;S.call(r2,1);if(S.skip){S.skip=0;return;}FILL;}
L29fdc:;{int t1=X[0x2ce40];a=(i64)(t1)<<32;}
{{u64 q=((i64)172146<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0)goto L2a003;
{u32 t1=r4;int t2=X[aty(t1)];r4=(r4-1)&0xffffff;y1=t2;}
{int t1=X[atx(r0)];a=(i64)(t1)<<32;}
{u32 t1=r0;int t2=X[aty(t1)];r0=(r0+1)&0xffffff;y0=t2;}
{u32 t1=r4;int t2=X[aty(t1)];r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;y0=t2;}
{u32 t1=r0;int t2=X[atx(t1)],t3=X[aty(t1)];r0=(r0-1)&0xffffff;x1=t2;x0=t3;}
if((fe>>55)!=(fe>>63)){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
lc29fe8=128;if(!lc29fe8)goto L29ffe;
L29fea:;{int t1=lim(a);u32 t2=r0;r0=(r0+1)&0xffffff;a=((i64)x0<<32);X[tox(t2)]=t1;}
if(!((fe>>55)!=(fe>>63)))goto L29ff7;
{u32 t1=r5;int t2=X[atx(t1)],t3=X[aty(t1)];r5=(r5+1)&0xffffff;x1=t2;x0=t3;}
{u32 t1=r5;int t2=X[aty(t1)];r5=(r5+1)&0xffffff;b=((i64)x0<<32);y0=t2;}
{u32 t1=r1;int t2=X[aty(t1)];r1=(r1-1)&0xffffff;{u64 q=((i64)x1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;a=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)],t3=X[aty(t1)];r5=(r5-1)&0xffffff;{u64 q=((i64)x1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x1=t2;x0=t3;}
switch(S.over[28]){case 0x0:goto L1029ff0;case 0xfdd18:goto L2029ff0;default:SPILL;S.trap(0x29ff0,S.over[28]);return;}
L29ff1:;{int t1=sx(b>>32);b=((i64)x0<<32);y1=t1;}
{u32 t1=r5;int t2=X[atx(t1)];r5=(r5-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;b=rnd(b,0);fz=fe=b;y0=t2;}
if(fz==0){a=((i64)y0<<32);}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r1;int t2=X[atx(t1)];int t3=y1;r1=(r1+1)&0xffffff;{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t2;X[toy(r5)]=t3;}
{int t1=X[aty(r0)];fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;x1=t1;}
L29ff7:;{int t1=x1;u32 t2=r0;int t3=X[aty(r6)];r0=(r0-1)&0xffffff;X[tox(t2)]=t1;b=(i64)(t3)<<32;}
{u32 t1=r0;int t2=X[atx(t1)],t3=X[aty(t1)];r0=(r0+1)&0xffffff;{u64 q=((i64)x1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;y1=t2;y0=t3;}
{int t1=lim(a);int t2=lim(a);u32 t3=r0;r0=(r0-1)&0xffffff;fv=__builtin_sub_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x0=t1;X[toy(t3)]=t2;}
{int t1=X[atx(r0)];u32 t2=r4;int t3=X[aty(t2)];r4=(r4-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;a=(i64)(t1)<<32;y1=t3;}
{u32 t1=r4;int t2=X[aty(t1)];r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;y0=t2;}
if((fe>>55)!=(fe>>63)){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
{int t1=lim(b);u32 t2=r6;r6=modu(r6,sx(1),0x7f);X[toy(t2)]=t1;} E29fe8:if(--lc29fe8>0)goto L29fea;
L29ffe:;{int t1=Y[0x907];x0=t1;}
{int t1=x0;Y[0x90d]=t1;}
SPILL;return;
L2a003:;{u32 t1=r4;int t2=X[aty(t1)];r4=(r4-1)&0xffffff;y1=t2;}
{int t1=X[atx(r0)];a=(i64)(t1)<<32;}
{u32 t1=r0;int t2=X[aty(t1)];r0=(r0+1)&0xffffff;y0=t2;}
{u32 t1=r4;int t2=X[aty(t1)];r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;y0=t2;}
{u32 t1=r0;int t2=X[atx(t1)],t3=X[aty(t1)];r0=(r0-1)&0xffffff;x1=t2;x0=t3;}
if((fe>>55)!=(fe>>63)){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
lc2a009=128;if(!lc2a009)goto L2a024;
L2a00b:;{int t1=lim(a);u32 t2=r0;r0=(r0+1)&0xffffff;a=((i64)x0<<32);X[tox(t2)]=t1;}
if(!((fe>>55)!=(fe>>63)))goto L2a01d;
{u32 t1=r1;int t2=X[atx(t1)];int t3=X[aty(r5)];r1=(r1-1)&0xffffff;a=(i64)(t2)<<32;y1=t3;}
{u32 t1=r1;int t2=X[aty(t1)];r1=(r1+1)&0xffffff;b=((i64)y1<<32);y0=t2;}
{int t1=X[atx(r5)];fv=__builtin_add_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;x1=t1;}
{{i64 s=a;int n=5;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)x1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{int t1=lim(a);{u64 q=((i64)x1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r2=(t1)&0xffffff;}
switch(S.over[29]){case 0x0:goto L102a013;case 0xfdd28:goto L202a013;default:SPILL;S.trap(0x2a013,S.over[29]);return;}
L2a014:;{int t1=sx(b>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;X[toy(r5)]=t1;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2+1)&0xffffff;{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;x0=t2;}

{int t1=sx(a>>8);a=((i64)x0<<32);x1=t1;}
{int t1=X[atx(r2)];fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;x0=t1;}
{u32 t1=r1;int t2=X[aty(t1)];r1=(r1-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;y0=t2;}
{u32 t1=r1;int t2=X[atx(t1)];int t3=X[aty(r5)];r1=(r1+1)&0xffffff;x0=t2;y1=t3;}
{int t1=lim(a);a=((i64)x0*y1<<9);fv=0;fz=fe=a;x0=t1;}
{int t1=X[aty(r0)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t1;}
L2a01d:;{int t1=x1;u32 t2=r0;int t3=X[aty(r6)];r0=(r0-1)&0xffffff;X[tox(t2)]=t1;b=(i64)(t3)<<32;}
{u32 t1=r0;int t2=X[atx(t1)],t3=X[aty(t1)];r0=(r0+1)&0xffffff;{u64 q=((i64)x1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;y1=t2;y0=t3;}
{int t1=lim(a);int t2=lim(a);u32 t3=r0;r0=(r0-1)&0xffffff;fv=__builtin_sub_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x0=t1;X[toy(t3)]=t2;}
{int t1=X[atx(r0)];u32 t2=r4;int t3=X[aty(t2)];r4=(r4-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;a=(i64)(t1)<<32;y1=t3;}
{u32 t1=r4;int t2=X[aty(t1)];r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;y0=t2;}
if((fe>>55)!=(fe>>63)){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
{int t1=lim(b);u32 t2=r6;r6=modu(r6,sx(1),0x7f);X[toy(t2)]=t1;} E2a009:if(--lc2a009>0)goto L2a00b;
L2a024:;{int t1=Y[0x907];x0=t1;}
{int t1=x0;Y[0x90d]=t1;}
SPILL;return;
L2a029:;{x0=0;}
{int t1=x0;X[0x2ce41]=t1;}
{int t1=X[0x2ce40];r2=(t1)&0xffffff;}
{int t1=X[0x2ce19];x0=t1;}
{int t1=x0;X[0x2ce1b]=t1;}
{r0=(r0+1)&0xffffff;}
{S.ret=0x2a034;SPILL;S.call(r2,1);if(S.skip){S.skip=0;return;}FILL;}
{SPILL;f_2a03c_1(S);FILL;}
{r0=(r0-1)&0xffffff;}
{x0=0;}
{int t1=x0;S.over[28]=t1&0xffffff;X[0x29ff0]=t1;}
{int t1=x0;S.over[29]=t1&0xffffff;X[0x2a013]=t1;}
goto L29fdc;
L1029ff0:; goto L29ff1;
L102a013:; goto L2a014;
L2029ff0:;if((fe>>55)!=(fe>>63)){SPILL;f_d18_1(S);FILL;} goto L29ff1;
L202a013:;if((fe>>55)!=(fe>>63)){SPILL;f_d28_1(S);FILL;} goto L2a014;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.r6=r6;S.n1=n1;S.n4=n4;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;r6=S.r6;n1=S.n1;n4=S.n4;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_29fcc_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 r6=S.r6;u32 n1=S.n1;u32 n4=S.n4;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc2a009=0;int lc29fe8=0;
{r4=(2304)&0xffffff;}
{r1=(2311)&0xffffff;}
{r0=(2312)&0xffffff;}
{r5=(2314)&0xffffff;}
{n1=(2)&0xffffff;}
{n4=(2)&0xffffff;}
{int t1=X[0x2ce41];a=(i64)(t1)<<32;}
{int t1=X[0x2ce40];fz=fe=a;fv=0;r2=(t1)&0xffffff;}
if(fz!=0)goto L2a029;
{S.ret=0x29fdc;SPILL;S.call(r2,2);if(S.skip){S.skip=0;return;}FILL;}
L29fdc:;{int t1=X[0x2ce40];a=(i64)(t1)<<32;}
{{u64 q=((i64)172146<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0)goto L2a003;
{u32 t1=r4;int t2=X[aty(t1)];r4=(r4-1)&0xffffff;y1=t2;}
{int t1=X[atx(r0)];a=(i64)(t1)<<32;}
{u32 t1=r0;int t2=X[aty(t1)];r0=(r0+1)&0xffffff;y0=t2;}
{u32 t1=r4;int t2=X[aty(t1)];r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;y0=t2;}
{u32 t1=r0;int t2=X[atx(t1)],t3=X[aty(t1)];r0=(r0-1)&0xffffff;x1=t2;x0=t3;}
if((fe>>55)!=(fe>>63)){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
lc29fe8=128;if(!lc29fe8)goto L29ffe;
L29fea:;{int t1=lim(a);u32 t2=r0;r0=(r0+1)&0xffffff;a=((i64)x0<<32);X[tox(t2)]=t1;}
if(!((fe>>55)!=(fe>>63)))goto L29ff7;
{u32 t1=r5;int t2=X[atx(t1)],t3=X[aty(t1)];r5=(r5+1)&0xffffff;x1=t2;x0=t3;}
{u32 t1=r5;int t2=X[aty(t1)];r5=(r5+1)&0xffffff;b=((i64)x0<<32);y0=t2;}
{u32 t1=r1;int t2=X[aty(t1)];r1=(r1-1)&0xffffff;{u64 q=((i64)x1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;a=(i64)(t2)<<32;}
{u32 t1=r5;int t2=X[atx(t1)],t3=X[aty(t1)];r5=(r5-1)&0xffffff;{u64 q=((i64)x1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x1=t2;x0=t3;}
switch(S.over[28]){case 0x0:goto L1029ff0;case 0xfdd18:goto L2029ff0;default:SPILL;S.trap(0x29ff0,S.over[28]);return;}
L29ff1:;{int t1=sx(b>>32);b=((i64)x0<<32);y1=t1;}
{u32 t1=r5;int t2=X[atx(t1)];r5=(r5-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;b=rnd(b,0);fz=fe=b;y0=t2;}
if(fz==0){a=((i64)y0<<32);}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r1;int t2=X[atx(t1)];int t3=y1;r1=(r1+1)&0xffffff;{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t2;X[toy(r5)]=t3;}
{int t1=X[aty(r0)];fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;x1=t1;}
L29ff7:;{int t1=x1;u32 t2=r0;int t3=X[aty(r6)];r0=(r0-1)&0xffffff;X[tox(t2)]=t1;b=(i64)(t3)<<32;}
{u32 t1=r0;int t2=X[atx(t1)],t3=X[aty(t1)];r0=(r0+1)&0xffffff;{u64 q=((i64)x1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;y1=t2;y0=t3;}
{int t1=lim(a);int t2=lim(a);u32 t3=r0;r0=(r0-1)&0xffffff;fv=__builtin_sub_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x0=t1;X[toy(t3)]=t2;}
{int t1=X[atx(r0)];u32 t2=r4;int t3=X[aty(t2)];r4=(r4-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;a=(i64)(t1)<<32;y1=t3;}
{u32 t1=r4;int t2=X[aty(t1)];r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;y0=t2;}
if((fe>>55)!=(fe>>63)){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
{int t1=lim(b);u32 t2=r6;r6=agu(r6,sx(1),m6);X[toy(t2)]=t1;} E29fe8:if(--lc29fe8>0)goto L29fea;
L29ffe:;{int t1=Y[0x907];x0=t1;}
{int t1=x0;Y[0x90d]=t1;}
SPILL;return;
L2a003:;{u32 t1=r4;int t2=X[aty(t1)];r4=(r4-1)&0xffffff;y1=t2;}
{int t1=X[atx(r0)];a=(i64)(t1)<<32;}
{u32 t1=r0;int t2=X[aty(t1)];r0=(r0+1)&0xffffff;y0=t2;}
{u32 t1=r4;int t2=X[aty(t1)];r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;y0=t2;}
{u32 t1=r0;int t2=X[atx(t1)],t3=X[aty(t1)];r0=(r0-1)&0xffffff;x1=t2;x0=t3;}
if((fe>>55)!=(fe>>63)){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
lc2a009=128;if(!lc2a009)goto L2a024;
L2a00b:;{int t1=lim(a);u32 t2=r0;r0=(r0+1)&0xffffff;a=((i64)x0<<32);X[tox(t2)]=t1;}
if(!((fe>>55)!=(fe>>63)))goto L2a01d;
{u32 t1=r1;int t2=X[atx(t1)];int t3=X[aty(r5)];r1=(r1-1)&0xffffff;a=(i64)(t2)<<32;y1=t3;}
{u32 t1=r1;int t2=X[aty(t1)];r1=(r1+1)&0xffffff;b=((i64)y1<<32);y0=t2;}
{int t1=X[atx(r5)];fv=__builtin_add_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;x1=t1;}
{{i64 s=a;int n=5;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=((i64)x1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{int t1=lim(a);{u64 q=((i64)x1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;r2=(t1)&0xffffff;}
switch(S.over[29]){case 0x0:goto L102a013;case 0xfdd28:goto L202a013;default:SPILL;S.trap(0x2a013,S.over[29]);return;}
L2a014:;{int t1=sx(b>>32);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;X[toy(r5)]=t1;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2+1)&0xffffff;{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;x0=t2;}

{int t1=sx(a>>8);a=((i64)x0<<32);x1=t1;}
{int t1=X[atx(r2)];fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;x0=t1;}
{u32 t1=r1;int t2=X[aty(t1)];r1=(r1-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;y0=t2;}
{u32 t1=r1;int t2=X[atx(t1)];int t3=X[aty(r5)];r1=(r1+1)&0xffffff;x0=t2;y1=t3;}
{int t1=lim(a);a=((i64)x0*y1<<9);fv=0;fz=fe=a;x0=t1;}
{int t1=X[aty(r0)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t1;}
L2a01d:;{int t1=x1;u32 t2=r0;int t3=X[aty(r6)];r0=(r0-1)&0xffffff;X[tox(t2)]=t1;b=(i64)(t3)<<32;}
{u32 t1=r0;int t2=X[atx(t1)],t3=X[aty(t1)];r0=(r0+1)&0xffffff;{u64 q=((i64)x1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;y1=t2;y0=t3;}
{int t1=lim(a);int t2=lim(a);u32 t3=r0;r0=(r0-1)&0xffffff;fv=__builtin_sub_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x0=t1;X[toy(t3)]=t2;}
{int t1=X[atx(r0)];u32 t2=r4;int t3=X[aty(t2)];r4=(r4-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;a=(i64)(t1)<<32;y1=t3;}
{u32 t1=r4;int t2=X[aty(t1)];r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;y0=t2;}
if((fe>>55)!=(fe>>63)){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
{int t1=lim(b);u32 t2=r6;r6=agu(r6,sx(1),m6);X[toy(t2)]=t1;} E2a009:if(--lc2a009>0)goto L2a00b;
L2a024:;{int t1=Y[0x907];x0=t1;}
{int t1=x0;Y[0x90d]=t1;}
SPILL;return;
L2a029:;{x0=0;}
{int t1=x0;X[0x2ce41]=t1;}
{int t1=X[0x2ce40];r2=(t1)&0xffffff;}
{int t1=X[0x2ce19];x0=t1;}
{int t1=x0;X[0x2ce1b]=t1;}
{r0=(r0+1)&0xffffff;}
{S.ret=0x2a034;SPILL;S.call(r2,2);if(S.skip){S.skip=0;return;}FILL;}
{SPILL;f_2a03c_1(S);FILL;}
{r0=(r0-1)&0xffffff;}
{x0=0;}
{int t1=x0;S.over[28]=t1&0xffffff;X[0x29ff0]=t1;}
{int t1=x0;S.over[29]=t1&0xffffff;X[0x2a013]=t1;}
goto L29fdc;
L1029ff0:; goto L29ff1;
L102a013:; goto L2a014;
L2029ff0:;if((fe>>55)!=(fe>>63)){SPILL;f_d18_1(S);FILL;} goto L29ff1;
L202a013:;if((fe>>55)!=(fe>>63)){SPILL;f_d28_1(S);FILL;} goto L2a014;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.y0=y0;S.y1=y1;S.r0=r0;S.r2=r2;S.r5=r5;S.n0=n0;S.m0=m0;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;y0=S.y0;y1=S.y1;r0=S.r0;r2=S.r2;r5=S.r5;n0=S.n0;m0=S.m0;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a03c_1(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r2=S.r2;u32 r5=S.r5;u32 n0=S.n0;u32 m0=S.m0;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{int t1=sx(b>>32);X[0x2ce2a]=t1;}
{r2=(183647)&0xffffff;}
{a=(i64)(20384)<<32;}
{int t1=X[0x2ce2b];x0=t1;}
{int t1=X[0x2ce17];{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t1;}
{r0=(r0-1)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{SPILL;f_a0e_1(S);FILL;}
{int t1=x0;u32 t2=r5;r5=(r5+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;X[tox(t2)]=t1;}
{x0=1;}
{int t1=x0;Y[0xd]=t1;}
{int t1=X[0x2ce19];y1=t1;}
{int t1=X[0x2ce1b];y0=t1;}
{int t1=X[0x2ce25];x0=t1;}
{SPILL;f_a2a_1(S);FILL;}
{int t1=lim(b);u32 t2=r0;r0=(r0+1)&0xffffff;X[toy(t2)]=t1;}
{n0=(5)&0xffffff;}
{b=(i64)(-8384512)<<32;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.r0=r0;S.r1=r1;S.r5=r5;S.m0=m0;S.m1=m1;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;r0=S.r0;r1=S.r1;r5=S.r5;m0=S.m0;m1=S.m1;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a058_1(State& S){
i64 a=S.a;int x0=S.x0;u32 r0=S.r0;u32 r1=S.r1;u32 r5=S.r5;u32 m0=S.m0;u32 m1=S.m1;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{u32 t1=r0;{u32&r=t1;r=(r+0x0)&0xffffff;}int t2=X[atx(t1)];r5=(t2)&0xffffff;}
{u32 t1=r1;{u32&r=t1;r=(r+0x14)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{x0=0;}
{int t1=x0;u32 t2=r5;{u32&r=t2;r=(r+0xf)&0xffffff;}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r5;{u32&r=t2;r=(r+0x10)&0xffffff;}X[tox(t2)]=t1;}
{fz=fe=a;fv=0;}
if(fz==0)goto L2a066;
{SPILL;f_13c_1(S);FILL;}
{fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a;}
{x0=4194304;}
{int t1=x0;u32 t2=r5;{u32&r=t2;r=(r+0xd)&0xffffff;}X[tox(t2)]=t1;}
{int t1=lim(a);u32 t2=r5;{u32&r=t2;r=(r+0x12)&0xffffff;}X[tox(t2)]=t1;}
SPILL;return;
L2a066:;SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.x0=x0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL x0=S.x0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a06d_2(State& S){
int x0=S.x0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{x0=1039640;}
{int t1=x0;S.over[28]=t1&0xffffff;X[0x29ff0]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.x0=x0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL x0=S.x0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a072_2(State& S){
int x0=S.x0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{x0=1039656;}
{int t1=x0;S.over[29]=t1&0xffffff;X[0x2a013]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.x1=x1;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL x1=S.x1;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a077_1(State& S){
int x1=S.x1;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{x1=172141;}
{int t1=x1;X[0x2ce40]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.x1=x1;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL x1=S.x1;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a07c_1(State& S){
int x1=S.x1;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{x1=172146;}
{int t1=x1;X[0x2ce40]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.y0=y0;S.r1=r1;S.r2=r2;S.r4=r4;S.m1=m1;S.m2=m2;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;y0=S.y0;r1=S.r1;r2=S.r2;r4=S.r4;m1=S.m1;m2=S.m2;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a083_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int y0=S.y0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L2a083;
L128:;SPILL;return;
L2a083:;
{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r+0x16)&0xffffff;}X[tox(t2)]=t1;}
{x0=262144;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
if((fz<0)!=fv)goto L128;
{int t1=lim(a);a=(i64)(131074)<<32;y0=t1;}
{fv=__builtin_add_overflow(a,((i64)y0*256<<9),&a);fz=fe=a;}
{x0=131204;}
{int v=sx(a>>32);fc=v>>0&1;set1(a,sx(v&~0x1));}
{b=(i64)(131072)<<32;}
{{i64 s=b;int n=5;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{int t1=lim(a);{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;r2=(t1)&0xffffff;}
if((fz<0)==fv)goto L128;
{u32 t1=r2;int t2=X[aty(t1)];r2=(r2+1)&0xffffff;a=(i64)(t2)<<32;}
{int t1=X[aty(r2)];{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t1;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r+0x18)&0xffffff;}X[toy(t2)]=t1;}
{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r+0x18)&0xffffff;}X[tox(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.y0=y0;S.r4=r4;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;y0=S.y0;r4=S.r4;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a097_2(State& S){
i64 a=S.a;int x0=S.x0;int y0=S.y0;u32 r4=S.r4;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{x0=6660555;}
{a=((i64)y0*x0<<9);fv=0;fz=fe=a;}

{int t1=lim(a);u32 t2=r4;{u32&r=t2;r=(r+0x16)&0xffffff;}X[toy(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.x1=x1;S.r1=r1;S.m1=m1;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;x1=S.x1;r1=S.r1;m1=S.m1;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a09d_2(State& S){
i64 a=S.a;int x0=S.x0;int x1=S.x1;u32 r1=S.r1;u32 m1=S.m1;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{x0=7340032;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x1=1048576;}
if((fz!=0&&(fz<0)==fv)){a=((i64)x0<<32);}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)!=fv){a=((i64)x1<<32);}
{SPILL;f_13c_1(S);FILL;}
{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r+0x17)&0xffffff;}X[tox(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.y0=y0;S.r4=r4;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;y0=S.y0;r4=S.r4;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a0a5_2(State& S){
i64 a=S.a;int y0=S.y0;u32 r4=S.r4;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{a=(i64)(183764)<<32;}
{fv=__builtin_add_overflow(a,((i64)y0*8<<9),&a);fz=fe=a;}
{SPILL;f_12f_1(S);FILL;}
{int t1=lim(a);u32 t2=r4;{u32&r=t2;r=(r+0x17)&0xffffff;}X[toy(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.y0=y0;S.r0=r0;S.m0=m0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;y0=S.y0;r0=S.r0;m0=S.m0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a0ab_2(State& S){
i64 a=S.a;int x0=S.x0;int y0=S.y0;u32 r0=S.r0;u32 m0=S.m0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L2a0ab;
L28788:;{int t1=X[0x2cb27];r0=(t1)&0xffffff;}



{r0=(r0+1)&0xffffff;}
{int t1=sx(r0);X[0x2cb27]=t1;}
{int t1=X[aty(r0)];x0=t1;}
{int t1=x0;X[0x2c987]=t1;}
SPILL;return;
L2a0ab:;{int t1=X[0x2ce5e];a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;x0=65536;}
{int t1=x0;X[0x2ce5e]=t1;}
if((fz==0||(fz<0)!=fv)){SPILL;f_2a10a_1(S);FILL;}
{a=(i64)(244561)<<32;}
{fv=__builtin_add_overflow(a,((i64)y0*128<<9),&a);fz=fe=a;}

{int t1=lim(a);X[0x2cb28]=t1;}
goto L28788;
}
#undef SPILL
#undef FILL
#define SPILL S.x0=x0;S.y0=y0;S.r0=r0;S.m0=m0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL x0=S.x0;y0=S.y0;r0=S.r0;m0=S.m0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a0b9_2(State& S){
int x0=S.x0;int y0=S.y0;u32 r0=S.r0;u32 m0=S.m0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L2a0b9;
L28788:;{int t1=X[0x2cb27];r0=(t1)&0xffffff;}



{r0=(r0+1)&0xffffff;}
{int t1=sx(r0);X[0x2cb27]=t1;}
{int t1=X[aty(r0)];x0=t1;}
{int t1=x0;X[0x2c987]=t1;}
SPILL;return;
L2a0b9:;{int t1=y0;X[0x2cb2c]=t1;}
goto L28788;
}
#undef SPILL
#undef FILL
#define SPILL S.x0=x0;S.y0=y0;S.r0=r0;S.m0=m0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL x0=S.x0;y0=S.y0;r0=S.r0;m0=S.m0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a0bd_2(State& S){
int x0=S.x0;int y0=S.y0;u32 r0=S.r0;u32 m0=S.m0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L2a0bd;
L28788:;{int t1=X[0x2cb27];r0=(t1)&0xffffff;}



{r0=(r0+1)&0xffffff;}
{int t1=sx(r0);X[0x2cb27]=t1;}
{int t1=X[aty(r0)];x0=t1;}
{int t1=x0;X[0x2c987]=t1;}
SPILL;return;
L2a0bd:;{int t1=y0;X[0x2cb2d]=t1;}
goto L28788;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.y0=y0;S.r0=r0;S.m0=m0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;y0=S.y0;r0=S.r0;m0=S.m0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a0c1_2(State& S){
i64 a=S.a;int x0=S.x0;int y0=S.y0;u32 r0=S.r0;u32 m0=S.m0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L2a0c1;
L28788:;{int t1=X[0x2cb27];r0=(t1)&0xffffff;}



{r0=(r0+1)&0xffffff;}
{int t1=sx(r0);X[0x2cb27]=t1;}
{int t1=X[aty(r0)];x0=t1;}
{int t1=x0;X[0x2c987]=t1;}
SPILL;return;
L2a0c1:;{int t1=X[0x2cb28];r0=(t1)&0xffffff;}
{int t1=X[0x2cb2c];a=(i64)(t1)<<32;}
{int t1=X[0x2cb2d];x0=t1;}
{fv=__builtin_add_overflow(a,((i64)x0*65536<<9),&a);fz=fe=a;}
{fv=__builtin_add_overflow(a,((i64)y0*512<<9),&a);fz=fe=a;}

{int t1=lim(a);X[tox(r0)]=t1;}
goto L28788;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.r0=r0;S.m0=m0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;r0=S.r0;m0=S.m0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a0cd_2(State& S){
i64 a=S.a;int x0=S.x0;u32 r0=S.r0;u32 m0=S.m0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L2a0cd;
L28788:;{int t1=X[0x2cb27];r0=(t1)&0xffffff;}



{r0=(r0+1)&0xffffff;}
{int t1=sx(r0);X[0x2cb27]=t1;}
{int t1=X[aty(r0)];x0=t1;}
{int t1=x0;X[0x2c987]=t1;}
SPILL;return;
L2a0cd:;{int t1=X[0x2ce5e];a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;x0=-65536;}
{int t1=x0;X[0x2ce5e]=t1;}
if((fz<0)==fv){SPILL;f_2a10a_1(S);FILL;}
{x0=244689;}
{int t1=x0;X[0x2cb28]=t1;}
goto L28788;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.x1=x1;S.y0=y0;S.r0=r0;S.m0=m0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;x1=S.x1;y0=S.y0;r0=S.r0;m0=S.m0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a0d9_2(State& S){
i64 a=S.a;int x0=S.x0;int x1=S.x1;int y0=S.y0;u32 r0=S.r0;u32 m0=S.m0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{int t1=X[0x2cb28];r0=(t1)&0xffffff;}
{x0=5368709;}
{a=((i64)y0*x0<<9);fv=0;fz=fe=a;x1=4194304;}
{fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;}
{{i64 s=a;int n=6;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}

{int t1=lim(a);u32 t2=r0;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=sx(r0);X[0x2cb28]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r5=r5;S.m0=m0;S.m1=m1;S.m2=m2;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r5=S.r5;m0=S.m0;m1=S.m1;m2=S.m2;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a0e5_1(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r5=S.r5;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L2a0e5;
L128:;SPILL;return;
L2a0e5:;{int t1=X[0x2ce5e];b=(i64)(t1)<<32;}
{int t1=X[0x3];fz=fe=b;fv=0;r0=(t1)&0xffffff;}
if(fz==0)goto L128;
{u32 t1=r1;{u32&r=t1;r=(r+0x14)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{fz=fe=b;fv=0;}
if(fz!=0)goto L128;
{u32 t1=r0;{u32&r=t1;r=(r+0x3)&0xffffff;}int t2=X[atx(t1)];x1=t2;}
{b=(i64)(244561)<<32;}
{fv=__builtin_add_overflow(b,((i64)x1*128<<9),&b);fz=fe=b;}
{x0=786432;}
{int t1=lim(b);b=((i64)x1<<32);r2=(t1)&0xffffff;}
L2a0f2:;{{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz<0)==fv){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
if((fz<0)==fv)goto L2a0f2;
{int t1=lim(b);x0=t1;}
{b=(i64)(244689)<<32;}
{fv=__builtin_add_overflow(b,((i64)x0*128<<9),&b);fz=fe=b;}

{int t1=lim(b);r5=(t1)&0xffffff;}
{x0=0;}
{int t1=x0;X[0x2ce1f]=t1;}
{int t1=X[atx(r2)];b=(i64)(t1)<<32;}
{int t1=X[atx(r5)];{u64 q=((i64)x1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=t1;}
{{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{{i64 s=b;int n=4;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{a=rnd(a,0);fv=0;fz=fe=a;}
{int t1=X[0x2ce60];x0=t1;}
{b=((i64)x0*y1<<9);fv=0;fz=fe=b;}

{int t1=lim(b);y1=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.r0=r0;S.m0=m0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;r0=S.r0;m0=S.m0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a10a_1(State& S){
i64 a=S.a;int x0=S.x0;u32 r0=S.r0;u32 m0=S.m0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc2a10d=0;
{a=0;fz=fe=0;fv=0;x0=65536;}
{r0=(244561)&0xffffff;}
lc2a10d=128;if(!lc2a10d)goto L2a112;
L2a10f:;{int t1=lim(a);u32 t2=r0;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
 E2a10d:if(--lc2a10d>0)goto L2a10f;
L2a112:;{a=0;fz=fe=0;fv=0;r0=(244689)&0xffffff;}
for(int q=12;q>0;q--){{int t1=lim(a);u32 t2=r0;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;}}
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
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r2=r2;S.r5=r5;S.n0=n0;S.n2=n2;S.n5=n5;S.m0=m0;S.m2=m2;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r2=S.r2;r5=S.r5;n0=S.n0;n2=S.n2;n5=S.n5;m0=S.m0;m2=S.m2;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a117_1(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r2=S.r2;u32 r5=S.r5;u32 n0=S.n0;u32 n2=S.n2;u32 n5=S.n5;u32 m0=S.m0;u32 m2=S.m2;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc2a15e=0;int lc2a17d=0;
{int t1=y1,t2=y0;X[0x4]=t1;Y[0x4]=t2;}
{int t1=X[0x2ce5e];a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;x0=-65536;}
{int t1=x0;X[0x2ce5e]=t1;}
if((fz<0)==fv){SPILL;f_2a10a_1(S);FILL;}
{a=((i64)y1<<32);x0=786432;}
L2a11f:;{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)==fv){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
if((fz<0)==fv)goto L2a11f;
{{i64 s=a;int n=16;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{r2=(244701)&0xffffff;}
{int t1=lim(a);n2=(t1)&0xffffff;}
{int t1=lim(a);x0=t1;}
{int t1=X[0x2ce61];a=(i64)(t1)<<32;}
{{i64 s=a;int n=(x0&63);fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}

{int v=sx(a>>32);fc=v>>0&1;set1(a,sx(v|0x1));}
{{i64 s=a;int n=(x0&63);fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{u32 t1=r2;{u32&r=t1;r=(r+n2)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{{u64 q=((i64)1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}

{int t1=lim(b);u32 t2=r2;{u32&r=t2;r=(r+n2)&0xffffff;}X[tox(t2)]=t1;}
{{u64 q=((i64)1<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz!=0&&(fz<0)==fv))goto L2a184;
goto L2a14f;
L2a14f:;{int t1=lim(a);y1=t1;}
{b=0;fz=fe=0;fv=0;x1=1;}
L2a152:;{int v=sx(a>>32);fc=v>>0&1;}
if(!fc){i64 z=fz,e=fe;int v=fv,c=fc;{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
if(!fc){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)x1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
if(!fc)goto L2a152;
{int t1=lim(b);{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;n5=(t1)&0xffffff;}
{x0=1377;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz!=0&&(fz<0)==fv)){a=((i64)x0<<32);}
{r2=(183907)&0xffffff;}
{int t1=lim(a);b=0;fz=fe=0;fv=0;n2=(t1)&0xffffff;}
lc2a15e=11;if(!lc2a15e)goto L2a164;
L2a160:;{int v=sx(a>>32);fc=v>>0&1;}
if(fc){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)x1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
{{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
 E2a15e:if(--lc2a15e>0)goto L2a160;
L2a164:;{int t1=lim(b);n0=(t1)&0xffffff;}
{u32 t1=r2;{u32&r=t1;r=(r+n2)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{int t1=X[0x2ce61];b=(i64)(t1)<<32;}
{int t1=y1;{u64 q=((i64)y1<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;X[0x2ce61]=t1;}
{int t1=X[0x2ce62];b=(i64)(t1)<<32;}
if((fz<0)!=fv)goto L2a16f;
{fz=fe=b;fv=0;}
if((fz<0)==fv)goto L2a184;
L2a16f:;{r0=(185278)&0xffffff;}
{int t1=lim(a);fz=fe=a;fv=0;X[0x2ce62]=t1;}
if((fz<0)!=fv)goto L2a184;
{u32 t1=r0;{u32&r=t1;r=(r+n0)&0xffffff;}int t2=X[atx(t1)];r2=(t2)&0xffffff;}
{int t1=lim(a);{u64 q=b;fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;n2=(t1)&0xffffff;}
{r5=(244720)&0xffffff;}
{m5=(11)&0xffffff;}
{r2=(r2+n2)&0xffffff;}


{r5=modu(r5,sx(n5),0xb);}
lc2a17d=12;if(!lc2a17d)goto L2a181;
L2a17f:;{u32 t1=r2;int t2=X[atx(t1)];r2=(r2+1)&0xffffff;x0=t2;}
{int t1=x0;u32 t2=r5;r5=modu(r5,sx(1),0xb);X[tox(t2)]=t1;} E2a17d:if(--lc2a17d>0)goto L2a17f;
L2a181:;{int t1=sx(m0);m5=(t1)&0xffffff;}
{SPILL;f_2a186_1(S);FILL;}
L2a184:;{int t1=X[0x4],t2=Y[0x4];y1=t1;y0=t2;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r2=r2;S.r5=r5;S.n0=n0;S.n2=n2;S.n5=n5;S.m0=m0;S.m2=m2;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r2=S.r2;r5=S.r5;n0=S.n0;n2=S.n2;n5=S.n5;m0=S.m0;m2=S.m2;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a134_1(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r2=S.r2;u32 r5=S.r5;u32 n0=S.n0;u32 n2=S.n2;u32 n5=S.n5;u32 m0=S.m0;u32 m2=S.m2;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc2a15e=0;int lc2a17d=0;
{int t1=y1,t2=y0;X[0x4]=t1;Y[0x4]=t2;}
{a=((i64)y1<<32);x0=786432;}
L2a136:;{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)==fv){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
if((fz<0)==fv)goto L2a136;
{{i64 s=a;int n=16;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{r2=(244701)&0xffffff;}
{int t1=lim(a);n2=(t1)&0xffffff;}
{int t1=lim(a);x0=t1;}
{int t1=X[0x2ce61];a=(i64)(t1)<<32;}
{{i64 s=a;int n=(x0&63);fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}

{int v=sx(a>>32);fc=v>>0&1;set1(a,sx(v&~0x1));}
{{i64 s=a;int n=(x0&63);fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{u32 t1=r2;{u32&r=t1;r=(r+n2)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{{u64 q=((i64)1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}

{int t1=lim(b);u32 t2=r2;{u32&r=t2;r=(r+n2)&0xffffff;}X[tox(t2)]=t1;}
if((fz!=0&&(fz<0)==fv))goto L2a184;
{fz=fe=a;fv=0;}
if(fz!=0)goto L2a14f;
{int t1=lim(a);X[0x2ce61]=t1;}
goto L2a184;
L2a14f:;{int t1=lim(a);y1=t1;}
{b=0;fz=fe=0;fv=0;x1=1;}
L2a152:;{int v=sx(a>>32);fc=v>>0&1;}
if(!fc){i64 z=fz,e=fe;int v=fv,c=fc;{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
if(!fc){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)x1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
if(!fc)goto L2a152;
{int t1=lim(b);{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;n5=(t1)&0xffffff;}
{x0=1377;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz!=0&&(fz<0)==fv)){a=((i64)x0<<32);}
{r2=(183907)&0xffffff;}
{int t1=lim(a);b=0;fz=fe=0;fv=0;n2=(t1)&0xffffff;}
lc2a15e=11;if(!lc2a15e)goto L2a164;
L2a160:;{int v=sx(a>>32);fc=v>>0&1;}
if(fc){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)x1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
{{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
 E2a15e:if(--lc2a15e>0)goto L2a160;
L2a164:;{int t1=lim(b);n0=(t1)&0xffffff;}
{u32 t1=r2;{u32&r=t1;r=(r+n2)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{int t1=X[0x2ce61];b=(i64)(t1)<<32;}
{int t1=y1;{u64 q=((i64)y1<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;X[0x2ce61]=t1;}
{int t1=X[0x2ce62];b=(i64)(t1)<<32;}
if((fz<0)!=fv)goto L2a16f;
{fz=fe=b;fv=0;}
if((fz<0)==fv)goto L2a184;
L2a16f:;{r0=(185278)&0xffffff;}
{int t1=lim(a);fz=fe=a;fv=0;X[0x2ce62]=t1;}
if((fz<0)!=fv)goto L2a184;
{u32 t1=r0;{u32&r=t1;r=(r+n0)&0xffffff;}int t2=X[atx(t1)];r2=(t2)&0xffffff;}
{int t1=lim(a);{u64 q=b;fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;n2=(t1)&0xffffff;}
{r5=(244720)&0xffffff;}
{m5=(11)&0xffffff;}
{r2=(r2+n2)&0xffffff;}


{r5=modu(r5,sx(n5),0xb);}
lc2a17d=12;if(!lc2a17d)goto L2a181;
L2a17f:;{u32 t1=r2;int t2=X[atx(t1)];r2=(r2+1)&0xffffff;x0=t2;}
{int t1=x0;u32 t2=r5;r5=modu(r5,sx(1),0xb);X[tox(t2)]=t1;} E2a17d:if(--lc2a17d>0)goto L2a17f;
L2a181:;{int t1=sx(m0);m5=(t1)&0xffffff;}
{SPILL;f_2a186_1(S);FILL;}
L2a184:;{int t1=X[0x4],t2=Y[0x4];y1=t1;y0=t2;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.r2=r2;S.r5=r5;S.m2=m2;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;r2=S.r2;r5=S.r5;m2=S.m2;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a186_1(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;u32 r2=S.r2;u32 r5=S.r5;u32 m2=S.m2;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc2a18e=0;
{r5=(244720)&0xffffff;}
{r2=(244689)&0xffffff;}
{int t1=X[0x2ce61];b=(i64)(t1)<<32;}
{int t1=X[0x2ce5f];x1=t1;}
lc2a18e=12;if(!lc2a18e)goto L2a19d;
L2a190:;{u32 t1=r5;int t2=X[atx(t1)];r5=(r5+1)&0xffffff;y0=t2;}
{a=((i64)x1*y0<<9);fv=0;fz=fe=a;}
{{i64 s=a;int n=16;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{x0=5368709;}
{int t1=lim(a);y0=t1;}
{a=((i64)y0*x0<<9);fv=0;fz=fe=a;}
{{i64 s=a;int n=6;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{int t1=X[atx(r2)];x0=t1;}
{int v=sx(b>>32);fc=v>>0&1;}
if(!fc){a=((i64)x0<<32);}
{{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{int t1=lim(a);u32 t2=r2;r2=(r2+1)&0xffffff;X[tox(t2)]=t1;} E2a18e:if(--lc2a18e>0)goto L2a190;
L2a19d:;SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.r0=r0;S.r2=r2;S.r5=r5;S.m0=m0;S.m2=m2;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;r0=S.r0;r2=S.r2;r5=S.r5;m0=S.m0;m2=S.m2;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a19e_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;u32 r0=S.r0;u32 r2=S.r2;u32 r5=S.r5;u32 m0=S.m0;u32 m2=S.m2;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc2a18e=0;
goto L2a19e;
L2a186:;{r5=(244720)&0xffffff;}
{r2=(244689)&0xffffff;}
{int t1=X[0x2ce61];b=(i64)(t1)<<32;}
{int t1=X[0x2ce5f];x1=t1;}
lc2a18e=12;if(!lc2a18e)goto L2a19d;
L2a190:;{u32 t1=r5;int t2=X[atx(t1)];r5=(r5+1)&0xffffff;y0=t2;}
{a=((i64)x1*y0<<9);fv=0;fz=fe=a;}
{{i64 s=a;int n=16;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{x0=5368709;}
{int t1=lim(a);y0=t1;}
{a=((i64)y0*x0<<9);fv=0;fz=fe=a;}
{{i64 s=a;int n=6;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{int t1=X[atx(r2)];x0=t1;}
{int v=sx(b>>32);fc=v>>0&1;}
if(!fc){a=((i64)x0<<32);}
{{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{int t1=lim(a);u32 t2=r2;r2=(r2+1)&0xffffff;X[tox(t2)]=t1;} E2a18e:if(--lc2a18e>0)goto L2a190;
L2a19d:;SPILL;return;
L2a19e:;
{x0=-8388608;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a;}
{{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}

{int t1=lim(a);a=((i64)y0<<32);X[0x2ce60]=t1;}
{int t1=X[0x2ce5f];{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;b=(i64)(t1)<<32;}
{fz=fe=b;fv=0;x0=1;}
if(fz!=0){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a; fz=z;fe=e;fv=v;fc=c;}

{int t1=lim(a);fz=fe=a;fv=0;X[0x2ce5f]=t1;}
if(fz!=0)goto L2a186;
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
#define SPILL S.a=a;S.r0=r0;S.m0=m0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;r0=S.r0;m0=S.m0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a1b0_2(State& S){
i64 a=S.a;u32 r0=S.r0;u32 m0=S.m0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{a=0;fz=fe=0;fv=0;r0=(244701)&0xffffff;}
for(int q=12;q>0;q--){{int t1=lim(a);u32 t2=r0;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;}}
{a=0;fz=fe=0;fv=0;r0=(244720)&0xffffff;}
for(int q=12;q>0;q--){{int t1=lim(a);u32 t2=r0;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;}}
{int t1=lim(a);X[0x2ce61]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.r0=r0;S.r2=r2;S.m0=m0;S.m2=m2;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;r0=S.r0;r2=S.r2;m0=S.m0;m2=S.m2;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a1bc_1(State& S){
i64 a=S.a;i64 b=S.b;u32 r0=S.r0;u32 r2=S.r2;u32 m0=S.m0;u32 m2=S.m2;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{int t1=X[0x2daf1];a=(i64)(t1)<<32;}
{u32 t1=r0;{u32&r=t1;r=(r+0x19)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{fz=fe=a;fv=0;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;fv=b==INT64_MIN;b=(i64)(0-(u64)b);fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
if(fz!=0)goto L2a1c5;
{int t1=X[aty(r2)];a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;fv=b==INT64_MIN;b=(i64)(0-(u64)b);fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
L2a1c5:;{u32 t1=r0;{u32&r=t1;r=(r+0x1a)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{fv=a==INT64_MIN;a=mag(a);fz=fe=a;}
{int t1=lim(b);u32 t2=r0;{u32&r=t2;r=(r+0x19)&0xffffff;}X[tox(t2)]=t1;}
{int t1=lim(b);X[0x2daf1]=t1;}
{int t1=lim(a);u32 t2=r0;{u32&r=t2;r=(r+0x1a)&0xffffff;}X[toy(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r4=r4;S.m0=m0;S.m1=m1;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r4=S.r4;m0=S.m0;m1=S.m1;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a1cc_1(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r4=S.r4;u32 m0=S.m0;u32 m1=S.m1;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L2a1cc;
L128:;SPILL;return;
L2a1cc:;{u32 t1=r1;{u32&r=t1;r=(r+0x14)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{fz=fe=a;fv=0;}
if(fz!=0)goto L2a1da;
{int t1=X[0x2daf0];b=0;fz=fe=0;fv=0;a=(i64)(t1)<<32;}
{x0=1;}
{int t1=lim(b);u32 t2=r0;{u32&r=t2;r=(r+0x19)&0xffffff;}X[tox(t2)]=t1;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz!=0&&(fz<0)==fv))goto L128;
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}

{int t1=lim(a);X[0x2daf0]=t1;}
L2a1da:;{int t1=X[0x2cc1c];b=(i64)(t1)<<32;}
{fz=fe=b;fv=0;}
if((fz==0||(fz<0)!=fv))goto L128;
{u32 t1=r1;{u32&r=t1;r=(r-0x13)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{fz=fe=a;fv=0;x0=173706;}
if(fz!=0)goto L128;
{u32 t1=r1;{u32&r=t1;r=(r+0x26)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if(fz==0)goto L128;
{a=(i64)(183412)<<32;}
{u32 t1=r4;{u32&r=t1;r=(r+0x19)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{int t1=X[0x2f04e];x1=t1;}
{fv=__builtin_add_overflow(a,((i64)x0*16<<9),&a);fz=fe=a;}
{fv=__builtin_add_overflow(a,((i64)x0*8<<9),&a);fz=fe=a;}
{b=((i64)y1*x1<<9);fv=0;fz=fe=b;}
{fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;}
{u32 t1=r1;{u32&r=t1;r=(r-0x3)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;}
{u32 t1=r1;{u32&r=t1;r=(r-0x5)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;}
{{i64 s=b;int n=18;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=183424;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x1=183446;}
if((fz<0)!=fv){a=((i64)x0<<32);}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz!=0&&(fz<0)==fv)){a=((i64)x1<<32);}
{SPILL;f_12f_1(S);FILL;}
{fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a;}

{int t1=lim(a);u32 t2=r0;{u32&r=t2;r=(r+0x1a)&0xffffff;}X[toy(t2)]=t1;}
{u32 t1=r1;{u32&r=t1;r=(r+0x5)&0xffffff;}int t2=X[atx(t1)];x1=t2;}
{a=((i64)x1<<32);}
{u32 t1=r1;{u32&r=t1;r=(r+0x6)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{{u64 q=((i64)6291456<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz<0)!=fv)goto L2a20a;
{u32 t1=r1;{u32&r=t1;r=(r+0xb)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{{u64 q=((i64)8323072<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz<0)!=fv)goto L2a20a;
{{u64 q=((i64)x1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
L2a20a:;{u32 t1=r4;{u32&r=t1;r=(r+0x5)&0xffffff;}int t2=X[aty(t1)];x1=t2;}
{{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{u32 t1=r4;{u32&r=t1;r=(r+0x6)&0xffffff;}int t2=X[aty(t1)];b=(i64)(t2)<<32;}
{{u64 q=((i64)6291456<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz<0)!=fv)goto L2a215;
{u32 t1=r4;{u32&r=t1;r=(r+0xb)&0xffffff;}int t2=X[aty(t1)];b=(i64)(t2)<<32;}
{{u64 q=((i64)8323072<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz<0)!=fv)goto L2a215;
{{u64 q=((i64)x1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
L2a215:;{x0=2097152;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz!=0&&(fz<0)==fv)){a=((i64)x0<<32);}
{u32 t1=r1;{u32&r=t1;r=(r+0x19)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=lim(a);x1=t1;}
{a=((i64)x1*x0<<9);fv=0;fz=fe=a;}
{u32 t1=r1;{u32&r=t1;r=(r-0x38)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{{u64 q=((i64)1048576<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=y1,t2=y0;{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;X[0xd]=t1;Y[0xd]=t2;}
{int t1=lim(a);x0=t1;}
{int t1=lim(b);x1=t1;}
{b=((i64)x1*x0<<9);fv=0;fz=fe=b;}
{u32 t1=r4;{u32&r=t1;r=(r+0x19)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;x0=4194304;}
{int t1=lim(b);{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;y1=t1;}
{SPILL;f_2c1_1(S);FILL;}
{int t1=lim(a);x0=t1;}
{a=((i64)x0*y1<<9);fv=0;fz=fe=a;}
{{i64 s=a;int n=2;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{int t1=X[0xd],t2=Y[0xd];y1=t1;y0=t2;}
{int t1=lim(a);u32 t2=r0;{u32&r=t2;r=(r+0x19)&0xffffff;}X[tox(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.r1=r1;S.m1=m1;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;r1=S.r1;m1=S.m1;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a22d_2(State& S){
i64 a=S.a;u32 r1=S.r1;u32 m1=S.m1;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;

{SPILL;f_2d2_2(S);FILL;}
{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r+0x19)&0xffffff;}X[tox(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.r4=r4;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;r4=S.r4;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a231_2(State& S){
i64 a=S.a;int x0=S.x0;u32 r4=S.r4;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;

{S.ret=0x2a233;SPILL;f_db0_2(S);if(S.skip){S.skip=0;return;}FILL;}
{{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;x0=4194304;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}

{int t1=lim(a);u32 t2=r4;{u32&r=t2;r=(r+0x19)&0xffffff;}X[toy(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r1=r1;S.r2=r2;S.r4=r4;S.n2=n2;S.m1=m1;S.m2=m2;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r1=S.r1;r2=S.r2;r4=S.r4;n2=S.n2;m1=S.m1;m2=S.m2;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a238_1(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 n2=S.n2;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L2a238;
L128:;SPILL;return;
L2a238:;{int t1=Y[0x3];r2=(t1)&0xffffff;}
{n2=(27)&0xffffff;}
{u32 t1=r4;{u32&r=t1;r=(r+0x1f)&0xffffff;}int t2=X[aty(t1)];b=(i64)(t2)<<32;}
{fz=fe=b;fv=0;a=(i64)(8323072)<<32;}
{int t1=lim(b);b=((i64)y1<<32);x0=t1;}
if((fz<0)==fv){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
{fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;}
{r2=(r2+n2)&0xffffff;}
{u32 t1=r4;{u32&r=t1;r=(r+0x28)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{u32 t1=r1;{u32&r=t1;r=(r-0x3)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{fv=__builtin_add_overflow(b,((i64)x0*4194304<<9),&b);fz=fe=b;}
{u32 t1=r4;{u32&r=t1;r=(r+0x1b)&0xffffff;}int t2=X[aty(t1)];x1=t2;}
{int t1=lim(b);x0=t1;}
{b=((i64)x1*x0<<9);fv=0;fz=fe=b;}
{{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{int t1=lim(a);u32 t2=r2;r2=(r2+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=lim(b);u32 t2=r2;r2=(r2+1)&0xffffff;X[tox(t2)]=t1;}
{u32 t1=r1;{u32&r=t1;r=(r+0x1f)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{fz=fe=b;fv=0;a=(i64)(8323072)<<32;}
{int t1=lim(b);b=((i64)y1<<32);x0=t1;}
if((fz<0)==fv){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
{fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;}
{u32 t1=r4;{u32&r=t1;r=(r+0x28)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{u32 t1=r1;{u32&r=t1;r=(r-0x3)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{fv=__builtin_add_overflow(b,((i64)x0*4194304<<9),&b);fz=fe=b;}
{u32 t1=r4;{u32&r=t1;r=(r+0x1a)&0xffffff;}int t2=X[aty(t1)];x1=t2;}
{int t1=lim(b);x0=t1;}
{b=((i64)x1*x0<<9);fv=0;fz=fe=b;}
{{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;x0=0;}
{int t1=lim(a);u32 t2=r2;r2=(r2+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=lim(b);u32 t2=r2;r2=(r2+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=X[0x2cc1c];b=(i64)(t1)<<32;}
{fz=fe=b;fv=0;}
if((fz==0||(fz<0)!=fv))goto L128;
for(int q=10;q>0;q--){{int t1=x0;u32 t2=r2;r2=(r2+1)&0xffffff;X[tox(t2)]=t1;}}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.y0=y0;S.r1=r1;S.r4=r4;S.m1=m1;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;y0=S.y0;r1=S.r1;r4=S.r4;m1=S.m1;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a260_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int y0=S.y0;u32 r1=S.r1;u32 r4=S.r4;u32 m1=S.m1;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r+0x1a)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r1;{u32&r=t1;r=(r+0x1c)&0xffffff;}int t2=X[atx(t1)];y0=t2;}
{a=((i64)y0<<32);}
{int t1=y0;u32 t2=r1;{u32&r=t2;r=(r+0x1c)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r4;{u32&r=t1;r=(r+0x1c)&0xffffff;}int t2=X[aty(t1)];b=(i64)(t2)<<32;}
{fz=fe=b;fv=0;}
if(fz==0)goto L2a26b;
{SPILL;f_149_1(S);FILL;}
{u32 t1=r1;{u32&r=t1;r=(r+0x1a)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}

L2a26b:;{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r+0x1b)&0xffffff;}X[tox(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.y0=y0;S.r1=r1;S.r4=r4;S.m1=m1;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;y0=S.y0;r1=S.r1;r4=S.r4;m1=S.m1;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a263_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int y0=S.y0;u32 r1=S.r1;u32 r4=S.r4;u32 m1=S.m1;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{int t1=y0;u32 t2=r1;{u32&r=t2;r=(r+0x1c)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r4;{u32&r=t1;r=(r+0x1c)&0xffffff;}int t2=X[aty(t1)];b=(i64)(t2)<<32;}
{fz=fe=b;fv=0;}
if(fz==0)goto L2a26b;
{SPILL;f_149_1(S);FILL;}
{u32 t1=r1;{u32&r=t1;r=(r+0x1a)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}

L2a26b:;{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r+0x1b)&0xffffff;}X[tox(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.y0=y0;S.r1=r1;S.r4=r4;S.m1=m1;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;y0=S.y0;r1=S.r1;r4=S.r4;m1=S.m1;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a26d_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int y0=S.y0;u32 r1=S.r1;u32 r4=S.r4;u32 m1=S.m1;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L2a26d;
L2a261:;{u32 t1=r1;{u32&r=t1;r=(r+0x1c)&0xffffff;}int t2=X[atx(t1)];y0=t2;}
{a=((i64)y0<<32);}
{int t1=y0;u32 t2=r1;{u32&r=t2;r=(r+0x1c)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r4;{u32&r=t1;r=(r+0x1c)&0xffffff;}int t2=X[aty(t1)];b=(i64)(t2)<<32;}
{fz=fe=b;fv=0;}
if(fz==0)goto L2a26b;
{SPILL;f_149_1(S);FILL;}
{u32 t1=r1;{u32&r=t1;r=(r+0x1a)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}

L2a26b:;{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r+0x1b)&0xffffff;}X[tox(t2)]=t1;}
SPILL;return;
L2a26d:;
{int t1=lim(a);u32 t2=r4;{u32&r=t2;r=(r+0x1c)&0xffffff;}X[toy(t2)]=t1;}
goto L2a261;
}
#undef SPILL
#undef FILL
#define SPILL S.x1=x1;S.y0=y0;S.r1=r1;S.r4=r4;S.r5=r5;S.m1=m1;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL x1=S.x1;y0=S.y0;r1=S.r1;r4=S.r4;r5=S.r5;m1=S.m1;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a270_2(State& S){
int x1=S.x1;int y0=S.y0;u32 r1=S.r1;u32 r4=S.r4;u32 r5=S.r5;u32 m1=S.m1;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{int t1=y0;u32 t2=r1;{u32&r=t2;r=(r+0x1d)&0xffffff;}X[tox(t2)]=t1;}
{r5=(161506)&0xffffff;}
{SPILL;f_2a338_2(S);FILL;}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=(r+0x1a)&0xffffff;}X[toy(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.x1=x1;S.y0=y0;S.r4=r4;S.r5=r5;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL x1=S.x1;y0=S.y0;r4=S.r4;r5=S.r5;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a276_2(State& S){
int x1=S.x1;int y0=S.y0;u32 r4=S.r4;u32 r5=S.r5;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{int t1=y0;u32 t2=r4;{u32&r=t2;r=(r+0x1d)&0xffffff;}X[toy(t2)]=t1;}
{r5=(161504)&0xffffff;}
{SPILL;f_2a338_2(S);FILL;}
{int t1=x1;u32 t2=r4;{u32&r=t2;r=(r+0x1b)&0xffffff;}X[toy(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.r1=r1;S.m1=m1;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;r1=S.r1;m1=S.m1;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a27c_2(State& S){
i64 a=S.a;i64 b=S.b;u32 r1=S.r1;u32 m1=S.m1;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;

{u32 t1=r1;{u32&r=t1;r=(r+0x1e)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{fv=b==INT64_MIN;b=mag(b);fz=fe=b;}
{fz=fe=a;fv=0;}
if(fz==0){i64 z=fz,e=fe;int v=fv,c=fc;fv=b==INT64_MIN;b=(i64)(0-(u64)b);fz=fe=b; fz=z;fe=e;fv=v;fc=c;}

{int t1=lim(b);u32 t2=r1;{u32&r=t2;r=(r+0x1e)&0xffffff;}X[tox(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.r1=r1;S.m1=m1;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;r1=S.r1;m1=S.m1;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a284_2(State& S){
i64 a=S.a;i64 b=S.b;u32 r1=S.r1;u32 m1=S.m1;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{SPILL;f_158_2(S);FILL;}
{{u64 q=((i64)1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{u32 t1=r1;{u32&r=t1;r=(r+0x1e)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{fz=fe=b;fv=0;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a; fz=z;fe=e;fv=v;fc=c;}

{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r+0x1e)&0xffffff;}X[tox(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.r4=r4;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;r4=S.r4;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a28c_2(State& S){
i64 a=S.a;i64 b=S.b;u32 r4=S.r4;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;

{u32 t1=r4;{u32&r=t1;r=(r+0x1e)&0xffffff;}int t2=X[aty(t1)];b=(i64)(t2)<<32;}
{fv=b==INT64_MIN;b=mag(b);fz=fe=b;}
{fz=fe=a;fv=0;}
if(fz==0){i64 z=fz,e=fe;int v=fv,c=fc;fv=b==INT64_MIN;b=(i64)(0-(u64)b);fz=fe=b; fz=z;fe=e;fv=v;fc=c;}

{int t1=lim(b);u32 t2=r4;{u32&r=t2;r=(r+0x1e)&0xffffff;}X[toy(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.r4=r4;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;r4=S.r4;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a294_2(State& S){
i64 a=S.a;i64 b=S.b;u32 r4=S.r4;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{SPILL;f_158_2(S);FILL;}
{{u64 q=((i64)1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{u32 t1=r4;{u32&r=t1;r=(r+0x1e)&0xffffff;}int t2=X[aty(t1)];b=(i64)(t2)<<32;}
{fz=fe=b;fv=0;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a; fz=z;fe=e;fv=v;fc=c;}

{int t1=lim(a);u32 t2=r4;{u32&r=t2;r=(r+0x1e)&0xffffff;}X[toy(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.r1=r1;S.m1=m1;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;r1=S.r1;m1=S.m1;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a29c_2(State& S){
i64 a=S.a;u32 r1=S.r1;u32 m1=S.m1;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{SPILL;f_14e_2(S);FILL;}
{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r+0x1f)&0xffffff;}X[tox(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.r4=r4;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;r4=S.r4;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a29f_2(State& S){
i64 a=S.a;u32 r4=S.r4;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{SPILL;f_14e_2(S);FILL;}
{int t1=lim(a);u32 t2=r4;{u32&r=t2;r=(r+0x1f)&0xffffff;}X[toy(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.r1=r1;S.m1=m1;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;r1=S.r1;m1=S.m1;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a2a2_2(State& S){
i64 a=S.a;u32 r1=S.r1;u32 m1=S.m1;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{SPILL;f_149_1(S);FILL;}
{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r+0x20)&0xffffff;}X[tox(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.r4=r4;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;r4=S.r4;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a2a5_2(State& S){
i64 a=S.a;u32 r4=S.r4;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{SPILL;f_149_1(S);FILL;}
{int t1=lim(a);u32 t2=r4;{u32&r=t2;r=(r+0x20)&0xffffff;}X[toy(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.r1=r1;S.m1=m1;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;r1=S.r1;m1=S.m1;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a2a8_2(State& S){
i64 a=S.a;u32 r1=S.r1;u32 m1=S.m1;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r+0x21)&0xffffff;}X[tox(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.r4=r4;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;r4=S.r4;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a2aa_2(State& S){
i64 a=S.a;u32 r4=S.r4;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{int t1=lim(a);u32 t2=r4;{u32&r=t2;r=(r+0x21)&0xffffff;}X[toy(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.r1=r1;S.m1=m1;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;r1=S.r1;m1=S.m1;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a2ac_2(State& S){
i64 a=S.a;u32 r1=S.r1;u32 m1=S.m1;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{SPILL;f_149_1(S);FILL;}
{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r+0x22)&0xffffff;}X[tox(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.r4=r4;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;r4=S.r4;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a2af_2(State& S){
i64 a=S.a;u32 r4=S.r4;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{SPILL;f_149_1(S);FILL;}
{int t1=lim(a);u32 t2=r4;{u32&r=t2;r=(r+0x22)&0xffffff;}X[toy(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.r1=r1;S.m1=m1;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;r1=S.r1;m1=S.m1;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a2b2_2(State& S){
i64 a=S.a;u32 r1=S.r1;u32 m1=S.m1;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{SPILL;f_149_1(S);FILL;}
{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r+0x23)&0xffffff;}X[tox(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.r1=r1;S.m1=m1;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;r1=S.r1;m1=S.m1;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a2b5_2(State& S){
i64 a=S.a;u32 r1=S.r1;u32 m1=S.m1;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{SPILL;f_14e_2(S);FILL;}
{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r+0x24)&0xffffff;}X[tox(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.n0=n0;S.n2=n2;S.n5=n5;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;n0=S.n0;n2=S.n2;n5=S.n5;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a2b8_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 n0=S.n0;u32 n2=S.n2;u32 n5=S.n5;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc2a318=0;
goto L2a2b8;
L128:;SPILL;return;
L2a2b8:;
{a=(i64)(187141)<<32;}
{fv=__builtin_add_overflow(a,((i64)y0*128<<9),&a);fz=fe=a;}
{x0=187148;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz!=0&&(fz<0)==fv)){a=((i64)x0<<32);}
{int t1=y0;u32 t2=r4;{u32&r=t2;r=(r+0x23)&0xffffff;}X[toy(t2)]=t1;}
{int t1=lim(a);r0=(t1)&0xffffff;}


{u32 t1=r1;{u32&r=t1;r=(r+0x25)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{int t1=X[aty(r0)];x1=t1;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0)goto L128;
{int t1=x1;u32 t2=r1;{u32&r=t2;r=(r+0x25)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r0;{u32&r=t1;r=(r+0x8)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r+0x25)&0xffffff;}X[toy(t2)]=t1;}
{SPILL;f_2a2e3_2(S);FILL;}
goto L2a310;
L2a310:;{r0=(22)&0xffffff;}
{n0=(45)&0xffffff;}
{r2=(161508)&0xffffff;}
{n2=(48)&0xffffff;}
{int t1=sx(r1);a=0;fz=fe=0;fv=0;y1=t1;}
{int t1=X[0x2cc1a];b=(i64)(t1)<<32;}
lc2a318=lim(b)&0xffffff;if(!lc2a318)goto L2a324;
L2a31a:;{u32 t1=r0;{u32&r=t1;r=(r+0x1)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{{u64 q=((i64)y1<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;n5=(2)&0xffffff;}
if(fz!=0)goto L2a322;
{int t1=sx(r2);r5=(t1)&0xffffff;}
for(int q=4;q>0;q--){{int t1=lim(a);u32 t2=r5;r5=(r5+n5)&0xffffff;X[tox(t2)]=t1;}}
{int t1=lim(a);u32 t2=r5;r5=(r5+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=lim(a);X[tox(r5)]=t1;}
L2a322:;{r0=(r0+n0)&0xffffff;}
{r2=(r2+n2)&0xffffff;} E2a318:if(--lc2a318>0)goto L2a31a;
L2a324:;SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.n0=n0;S.n2=n2;S.n5=n5;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;n0=S.n0;n2=S.n2;n5=S.n5;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a2ce_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 n0=S.n0;u32 n2=S.n2;u32 n5=S.n5;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc2a32d=0;
goto L2a2ce;
L128:;SPILL;return;
L2a2ce:;
{a=(i64)(187157)<<32;}
{fv=__builtin_add_overflow(a,((i64)y0*128<<9),&a);fz=fe=a;}
{x0=187160;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz!=0&&(fz<0)==fv)){a=((i64)x0<<32);}

{int t1=lim(a);r0=(t1)&0xffffff;}


{u32 t1=r1;{u32&r=t1;r=(r+0x27)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{int t1=X[aty(r0)];x1=t1;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0)goto L128;
{int t1=x1;u32 t2=r1;{u32&r=t2;r=(r+0x27)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r0;{u32&r=t1;r=(r+0x4)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r+0x27)&0xffffff;}X[toy(t2)]=t1;}
goto L2a325;
L2a325:;{r0=(22)&0xffffff;}
{n0=(45)&0xffffff;}
{r2=(161507)&0xffffff;}
{n2=(48)&0xffffff;}
{int t1=sx(r1);a=0;fz=fe=0;fv=0;y1=t1;}
{int t1=X[0x2cc1a];b=(i64)(t1)<<32;}
lc2a32d=lim(b)&0xffffff;if(!lc2a32d)goto L2a337;
L2a32f:;{u32 t1=r0;{u32&r=t1;r=(r+0x1)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{{u64 q=((i64)y1<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;n5=(2)&0xffffff;}
if(fz!=0)goto L2a335;
{int t1=sx(r2);r5=(t1)&0xffffff;}
for(int q=4;q>0;q--){{int t1=lim(a);u32 t2=r5;r5=(r5+n5)&0xffffff;X[tox(t2)]=t1;}}
L2a335:;{r0=(r0+n0)&0xffffff;}
{r2=(r2+n2)&0xffffff;} E2a32d:if(--lc2a32d>0)goto L2a32f;
L2a337:;SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.r1=r1;S.r4=r4;S.m1=m1;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;r1=S.r1;r4=S.r4;m1=S.m1;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a2e3_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;u32 r1=S.r1;u32 r4=S.r4;u32 m1=S.m1;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{u32 t1=r4;{u32&r=t1;r=(r+0x25)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{x0=187174;}
{x1=187192;}
{u32 t1=r1;{u32&r=t1;r=(r+0x26)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{{u64 q=((i64)244332<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if(fz!=0)goto L2a2f1;
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0){a=((i64)x1<<32);}

{int t1=lim(a);u32 t2=r4;{u32&r=t2;r=(r+0x25)&0xffffff;}X[toy(t2)]=t1;}
SPILL;return;
L2a2f1:;{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0){a=((i64)x0<<32);}

{int t1=lim(a);u32 t2=r4;{u32&r=t2;r=(r+0x25)&0xffffff;}X[toy(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.r4=r4;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;r4=S.r4;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a2f6_2(State& S){
i64 a=S.a;u32 r4=S.r4;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;

{int t1=lim(a);u32 t2=r4;{u32&r=t2;r=(r+0x28)&0xffffff;}X[toy(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.n0=n0;S.n2=n2;S.n5=n5;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;n0=S.n0;n2=S.n2;n5=S.n5;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a2f9_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 n0=S.n0;u32 n2=S.n2;u32 n5=S.n5;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc2a32d=0;
goto L2a2f9;
L128:;SPILL;return;
L2a2f9:;
{a=((i64)y0*128<<9);fv=0;fz=fe=a;}
{x0=3;}
{set1(a,(int)(a>>32)&(x0));fz=sx(a>>32);fv=0;y1=187129;}
{{u64 q=((i64)y1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}

{int t1=lim(a);r0=(t1)&0xffffff;}


{u32 t1=r1;{u32&r=t1;r=(r+0x26)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{int t1=X[aty(r0)];x0=t1;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0)goto L128;
{int t1=x0;u32 t2=r1;{u32&r=t2;r=(r+0x26)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r0;{u32&r=t1;r=(r+0x4)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{int t1=x0;u32 t2=r1;{u32&r=t2;r=(r+0x28)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r0;{u32&r=t1;r=(r+0x8)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r+0x26)&0xffffff;}X[toy(t2)]=t1;}
{SPILL;f_2a2e3_2(S);FILL;}
{SPILL;f_2a310_2(S);FILL;}
goto L2a325;
L2a325:;{r0=(22)&0xffffff;}
{n0=(45)&0xffffff;}
{r2=(161507)&0xffffff;}
{n2=(48)&0xffffff;}
{int t1=sx(r1);a=0;fz=fe=0;fv=0;y1=t1;}
{int t1=X[0x2cc1a];b=(i64)(t1)<<32;}
lc2a32d=lim(b)&0xffffff;if(!lc2a32d)goto L2a337;
L2a32f:;{u32 t1=r0;{u32&r=t1;r=(r+0x1)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{{u64 q=((i64)y1<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;n5=(2)&0xffffff;}
if(fz!=0)goto L2a335;
{int t1=sx(r2);r5=(t1)&0xffffff;}
for(int q=4;q>0;q--){{int t1=lim(a);u32 t2=r5;r5=(r5+n5)&0xffffff;X[tox(t2)]=t1;}}
L2a335:;{r0=(r0+n0)&0xffffff;}
{r2=(r2+n2)&0xffffff;} E2a32d:if(--lc2a32d>0)goto L2a32f;
L2a337:;SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r5=r5;S.n0=n0;S.n2=n2;S.n5=n5;S.m0=m0;S.m2=m2;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r5=S.r5;n0=S.n0;n2=S.n2;n5=S.n5;m0=S.m0;m2=S.m2;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a310_2(State& S){
i64 a=S.a;i64 b=S.b;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r5=S.r5;u32 n0=S.n0;u32 n2=S.n2;u32 n5=S.n5;u32 m0=S.m0;u32 m2=S.m2;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc2a318=0;
{r0=(22)&0xffffff;}
{n0=(45)&0xffffff;}
{r2=(161508)&0xffffff;}
{n2=(48)&0xffffff;}
{int t1=sx(r1);a=0;fz=fe=0;fv=0;y1=t1;}
{int t1=X[0x2cc1a];b=(i64)(t1)<<32;}
lc2a318=lim(b)&0xffffff;if(!lc2a318)goto L2a324;
L2a31a:;{u32 t1=r0;{u32&r=t1;r=(r+0x1)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{{u64 q=((i64)y1<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;n5=(2)&0xffffff;}
if(fz!=0)goto L2a322;
{int t1=sx(r2);r5=(t1)&0xffffff;}
for(int q=4;q>0;q--){{int t1=lim(a);u32 t2=r5;r5=(r5+n5)&0xffffff;X[tox(t2)]=t1;}}
{int t1=lim(a);u32 t2=r5;r5=(r5+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=lim(a);X[tox(r5)]=t1;}
L2a322:;{r0=(r0+n0)&0xffffff;}
{r2=(r2+n2)&0xffffff;} E2a318:if(--lc2a318>0)goto L2a31a;
L2a324:;SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r4=r4;S.r5=r5;S.n0=n0;S.n5=n5;S.m0=m0;S.m1=m1;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r4=S.r4;r5=S.r5;n0=S.n0;n5=S.n5;m0=S.m0;m1=S.m1;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a338_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r4=S.r4;u32 r5=S.r5;u32 n0=S.n0;u32 n5=S.n5;u32 m0=S.m0;u32 m1=S.m1;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L2a338;
L128:;SPILL;return;
L2a338:;{int t1=X[0x2caf2];b=(i64)(t1)<<32;}
{{u64 q=((i64)513<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}

{int t1=lim(b);X[0x2caf2]=t1;}
{a=((i64)y0<<32);x0=8257536;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
if((fz<0)==fv){i64 z=fz,e=fe;int v=fv,c=fc;{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=4194304;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;n0=(45)&0xffffff;}
{r0=(22)&0xffffff;}
{int t1=lim(a);x0=t1;y0=4497408;}
{a=((i64)y0*x0<<9);fv=0;fz=fe=a;}
{{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;n5=(48)&0xffffff;}
{u32 t1=r4;{u32&r=t1;r=(r+0x28)&0xffffff;}int t2=X[aty(t1)];b=(i64)(t2)<<32;}
{u32 t1=r1;{u32&r=t1;r=(r-0x3)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{fv=__builtin_sub_overflow(b,((i64)x0*4194304<<9),&b);fz=fe=b;}
{int t1=lim(a);x1=t1;}
{int t1=lim(b);y1=t1;}
{x0=45;}
{int t1=X[0x2cc1a];y0=t1;}
{a=((i64)y0*x0<<9);fv=0;fz=fe=a;x0=22;}
{{i64 s=a;int n=24;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{int t1=sx(r1);x0=t1;}
{int t1=lim(a);y0=t1;}
L2a358:;{int t1=sx(r0);a=(i64)(t1)<<32;}
{{u64 q=((i64)y0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)==fv)goto L128;
{u32 t1=r0;{u32&r=t1;r=(r+0x1)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0)goto L2a366;
{u32 t1=r0;{u32&r=t1;r=(r+0x3)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{{u64 q=((i64)y1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}

{int t1=lim(b);x0=t1;}
{b=((i64)x1*x0<<9);fv=0;fz=fe=b;}
{{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{int t1=sx(r1);x0=t1;}
{int t1=lim(b);X[toy(r5)]=t1;}
L2a366:;{r5=(r5+n5)&0xffffff;}
{r0=(r0+n0)&0xffffff;}
goto L2a358;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.r6=r6;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;r6=S.r6;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a3aa_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;u32 r6=S.r6;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{x1=5592405;}
{int t1=lim(a);x0=t1;b=(i64)(2796203)<<32;}
{fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;x1=32;}
{{i64 s=b;int n=18;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{a=(i64)(172905)<<32;}
{int t1=sx(b>>8);x0=t1;}
{fv=__builtin_add_overflow(a,((i64)x1*(i64)(x0&0xffffff)<<9),&a);fz=fe=a;}
{x1=31;}
{int t1=lim(a);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r6=(t1)&0xffffff;}
{int t1=sx(b>>32);{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;b=(i64)(t1)<<32;}
{fv=b==INT64_MIN;b=(i64)(0-(u64)b);fz=fe=b;}
{{u64 q=((i64)x1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{u32 t1=r6;int t2=X[aty(t1)];r6=agu(r6,sx(1),m6);x0=t2;}
{int t1=sx(a>>8);a=((i64)x0<<32);x1=t1;}
{int t1=X[aty(r6)];fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;x0=t1;}
{int t1=lim(b);fv=__builtin_add_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;x1=t1;}
{{i64 s=a;int n=(x1&63);fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.r6=r6;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;r6=S.r6;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a3aa_4(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;u32 r6=S.r6;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{x1=5592405;}
{int t1=lim(a);x0=t1;b=(i64)(2796203)<<32;}
{fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;x1=32;}
{{i64 s=b;int n=18;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{a=(i64)(172905)<<32;}
{int t1=sx(b>>8);x0=t1;}
{fv=__builtin_add_overflow(a,((i64)x1*(i64)(x0&0xffffff)<<9),&a);fz=fe=a;}
{x1=31;}
{int t1=lim(a);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?((u64)s>>(24-n))&1:0;set1(a,(int)((u64)s<<n));}fz=sx(a>>32);fv=0;r6=(t1)&0xffffff;}
{int t1=sx(b>>32);{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;b=(i64)(t1)<<32;}
{fv=b==INT64_MIN;b=(i64)(0-(u64)b);fz=fe=b;}
{{u64 q=((i64)x1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{u32 t1=r6;int t2=X[aty(t1)];r6=(r6+1)&0xffffff;x0=t2;}
{int t1=sx(a>>8);a=((i64)x0<<32);x1=t1;}
{int t1=X[aty(r6)];fv=__builtin_sub_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;x0=t1;}
{int t1=lim(b);fv=__builtin_add_overflow(a,((i64)x1*x0<<9),&a);fz=fe=a;x1=t1;}
{{i64 s=a;int n=(x1&63);fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r6=r6;S.n0=n0;S.n2=n2;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r6=S.r6;n0=S.n0;n2=S.n2;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a437_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r6=S.r6;u32 n0=S.n0;u32 n2=S.n2;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc2a4fa=0;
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
#define SPILL S.a=a;S.r4=r4;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;r4=S.r4;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a54e_2(State& S){
i64 a=S.a;u32 r4=S.r4;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{u32 t1=r4;{u32&r=t1;r=(r+0x23)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)262144<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
if(fz==0){SPILL;f_2a613_2(S);FILL;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a553_2(State& S){
i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.n2=n2;S.n5=n5;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;n2=S.n2;n5=S.n5;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a554_2(State& S){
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
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.r1=r1;S.m1=m1;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;r1=S.r1;m1=S.m1;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a5a4_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;u32 r1=S.r1;u32 m1=S.m1;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L2a5a4;
L128:;SPILL;return;
L2a5a4:;{int t1=X[0x2f04c];a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;}
if(fz!=0)goto L128;
{int t1=X[0x2daf2];x0=t1;}
{int t1=X[0x2daf3];b=(i64)(t1)<<32;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{fv=b==INT64_MIN;b=mag(b);fz=fe=b;x0=256;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{{i64 s=b;int n=15;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
if((fz!=0&&(fz<0)==fv)){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}

{int t1=lim(b);int t2=X[0x2daf5];x0=t1;y0=t2;}
{b=((i64)y0*x0<<9);fv=0;fz=fe=b;}
{{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x1=6553600;}
{{u64 q=((i64)x1<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;x0=244262;}
if((fz!=0&&(fz<0)==fv)){b=((i64)x1<<32);}
{u32 t1=r1;{u32&r=t1;r=(r+0x27)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{int t1=lim(b);X[0x2daf5]=t1;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz!=0)goto L128;
{int t1=lim(b);Y[0xd]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.x1=x1;S.r1=r1;S.r4=r4;S.r6=r6;S.n0=n0;S.m1=m1;S.m4=m4;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;x1=S.x1;r1=S.r1;r4=S.r4;r6=S.r6;n0=S.n0;m1=S.m1;m4=S.m4;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a5c1_2(State& S){
i64 a=S.a;int x0=S.x0;int x1=S.x1;u32 r1=S.r1;u32 r4=S.r4;u32 r6=S.r6;u32 n0=S.n0;u32 m1=S.m1;u32 m4=S.m4;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc2a602=0;
{u32 t1=r1;{u32&r=t1;r=(r+0x26)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)173706<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
{x1=5659136;}
{x0=0;}
if(fz==0)goto L2a600;
L2a5c9:;{u32 t1=r4;{u32&r=t1;r=(r+0x23)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)262144<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
if(fz==0)goto L2a5da;
{{u64 q=((i64)65536<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0)goto L2a5e3;
{{u64 q=((i64)131072<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0)goto L2a5ec;
{{u64 q=((i64)196608<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)==fv)goto L2a5f5;
L2a5da:;{int t1=x1;S.over[30]=t1&0xffffff;X[0x2a538]=t1;}
{int t1=x0;S.over[31]=t1&0xffffff;X[0x2a53c]=t1;}
{int t1=x0;S.over[32]=t1&0xffffff;X[0x2a540]=t1;}
{int t1=x0;S.over[33]=t1&0xffffff;X[0x2a545]=t1;}
SPILL;return;
L2a5e3:;{int t1=x1;S.over[31]=t1&0xffffff;X[0x2a53c]=t1;}
{int t1=x0;S.over[30]=t1&0xffffff;X[0x2a538]=t1;}
{int t1=x0;S.over[32]=t1&0xffffff;X[0x2a540]=t1;}
{int t1=x0;S.over[33]=t1&0xffffff;X[0x2a545]=t1;}
SPILL;return;
L2a5ec:;{int t1=x1;S.over[32]=t1&0xffffff;X[0x2a540]=t1;}
{int t1=x0;S.over[30]=t1&0xffffff;X[0x2a538]=t1;}
{int t1=x0;S.over[31]=t1&0xffffff;X[0x2a53c]=t1;}
{int t1=x0;S.over[33]=t1&0xffffff;X[0x2a545]=t1;}
SPILL;return;
L2a5f5:;{int t1=x1;S.over[33]=t1&0xffffff;X[0x2a545]=t1;}
{int t1=x0;S.over[30]=t1&0xffffff;X[0x2a538]=t1;}
{int t1=x0;S.over[31]=t1&0xffffff;X[0x2a53c]=t1;}
{int t1=x0;S.over[32]=t1&0xffffff;X[0x2a540]=t1;}
SPILL;return;
L2a600:;{int t1=X[0x2cac2];n0=(t1)&0xffffff;}
lc2a602=sx(n0)&0xffffff;if(!lc2a602)goto L2a607;
L2a604:;{int t1=X[atx(r6)],t2=X[aty(r6)];x1=t1;x0=t2;}
{int t1=x0;X[tox(r6)]=t1;}
{int t1=x1;u32 t2=r6;r6=agu(r6,sx(1),m6);X[toy(t2)]=t1;} E2a602:if(--lc2a602>0)goto L2a604;
L2a607:;{x1=6183424;}
{x0=0;}
goto L2a5c9;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.x1=x1;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;x1=S.x1;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a5ce_2(State& S){
i64 a=S.a;int x0=S.x0;int x1=S.x1;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{{u64 q=((i64)65536<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0)goto L2a5e3;
{{u64 q=((i64)131072<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0)goto L2a5ec;
{{u64 q=((i64)196608<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)==fv)goto L2a5f5;
{int t1=x1;S.over[30]=t1&0xffffff;X[0x2a538]=t1;}
{int t1=x0;S.over[31]=t1&0xffffff;X[0x2a53c]=t1;}
{int t1=x0;S.over[32]=t1&0xffffff;X[0x2a540]=t1;}
{int t1=x0;S.over[33]=t1&0xffffff;X[0x2a545]=t1;}
SPILL;return;
L2a5e3:;{int t1=x1;S.over[31]=t1&0xffffff;X[0x2a53c]=t1;}
{int t1=x0;S.over[30]=t1&0xffffff;X[0x2a538]=t1;}
{int t1=x0;S.over[32]=t1&0xffffff;X[0x2a540]=t1;}
{int t1=x0;S.over[33]=t1&0xffffff;X[0x2a545]=t1;}
SPILL;return;
L2a5ec:;{int t1=x1;S.over[32]=t1&0xffffff;X[0x2a540]=t1;}
{int t1=x0;S.over[30]=t1&0xffffff;X[0x2a538]=t1;}
{int t1=x0;S.over[31]=t1&0xffffff;X[0x2a53c]=t1;}
{int t1=x0;S.over[33]=t1&0xffffff;X[0x2a545]=t1;}
SPILL;return;
L2a5f5:;{int t1=x1;S.over[33]=t1&0xffffff;X[0x2a545]=t1;}
{int t1=x0;S.over[30]=t1&0xffffff;X[0x2a538]=t1;}
{int t1=x0;S.over[31]=t1&0xffffff;X[0x2a53c]=t1;}
{int t1=x0;S.over[32]=t1&0xffffff;X[0x2a540]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.x1=x1;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;x1=S.x1;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a5d2_2(State& S){
i64 a=S.a;int x0=S.x0;int x1=S.x1;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{{u64 q=((i64)131072<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0)goto L2a5ec;
{{u64 q=((i64)196608<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)==fv)goto L2a5f5;
{int t1=x1;S.over[30]=t1&0xffffff;X[0x2a538]=t1;}
{int t1=x0;S.over[31]=t1&0xffffff;X[0x2a53c]=t1;}
{int t1=x0;S.over[32]=t1&0xffffff;X[0x2a540]=t1;}
{int t1=x0;S.over[33]=t1&0xffffff;X[0x2a545]=t1;}
SPILL;return;
L2a5ec:;{int t1=x1;S.over[32]=t1&0xffffff;X[0x2a540]=t1;}
{int t1=x0;S.over[30]=t1&0xffffff;X[0x2a538]=t1;}
{int t1=x0;S.over[31]=t1&0xffffff;X[0x2a53c]=t1;}
{int t1=x0;S.over[33]=t1&0xffffff;X[0x2a545]=t1;}
SPILL;return;
L2a5f5:;{int t1=x1;S.over[33]=t1&0xffffff;X[0x2a545]=t1;}
{int t1=x0;S.over[30]=t1&0xffffff;X[0x2a538]=t1;}
{int t1=x0;S.over[31]=t1&0xffffff;X[0x2a53c]=t1;}
{int t1=x0;S.over[32]=t1&0xffffff;X[0x2a540]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.x1=x1;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;x1=S.x1;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a5d6_2(State& S){
i64 a=S.a;int x0=S.x0;int x1=S.x1;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{{u64 q=((i64)196608<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)==fv)goto L2a5f5;
{int t1=x1;S.over[30]=t1&0xffffff;X[0x2a538]=t1;}
{int t1=x0;S.over[31]=t1&0xffffff;X[0x2a53c]=t1;}
{int t1=x0;S.over[32]=t1&0xffffff;X[0x2a540]=t1;}
{int t1=x0;S.over[33]=t1&0xffffff;X[0x2a545]=t1;}
SPILL;return;
L2a5f5:;{int t1=x1;S.over[33]=t1&0xffffff;X[0x2a545]=t1;}
{int t1=x0;S.over[30]=t1&0xffffff;X[0x2a538]=t1;}
{int t1=x0;S.over[31]=t1&0xffffff;X[0x2a53c]=t1;}
{int t1=x0;S.over[32]=t1&0xffffff;X[0x2a540]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.x0=x0;S.x1=x1;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL x0=S.x0;x1=S.x1;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a5f5_2(State& S){
int x0=S.x0;int x1=S.x1;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{int t1=x1;S.over[33]=t1&0xffffff;X[0x2a545]=t1;}
{int t1=x0;S.over[30]=t1&0xffffff;X[0x2a538]=t1;}
{int t1=x0;S.over[31]=t1&0xffffff;X[0x2a53c]=t1;}
{int t1=x0;S.over[32]=t1&0xffffff;X[0x2a540]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.x0=x0;S.x1=x1;S.r6=r6;S.n0=n0;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL x0=S.x0;x1=S.x1;r6=S.r6;n0=S.n0;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a60b_2(State& S){
int x0=S.x0;int x1=S.x1;u32 r6=S.r6;u32 n0=S.n0;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc2a60d=0;
{int t1=X[0x2cac2];n0=(t1)&0xffffff;}
lc2a60d=sx(n0)&0xffffff;if(!lc2a60d)goto L2a612;
L2a60f:;{int t1=X[atx(r6)],t2=X[aty(r6)];x1=t1;x0=t2;}
{int t1=x0;X[tox(r6)]=t1;}
{int t1=x1;u32 t2=r6;r6=agu(r6,sx(1),m6);X[toy(t2)]=t1;} E2a60d:if(--lc2a60d>0)goto L2a60f;
L2a612:;SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.y0=y0;S.r6=r6;S.n0=n0;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;y0=S.y0;r6=S.r6;n0=S.n0;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a613_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int y0=S.y0;u32 r6=S.r6;u32 n0=S.n0;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc2a61b=0;
{int t1=X[0x2a434];x0=t1;}
{y0=5930746;}
{a=((i64)y0*x0<<9);fv=0;fz=fe=a;}
{int t1=X[0x2cac4];n0=(t1)&0xffffff;}
{int t1=lim(a);y0=t1;}
lc2a61b=sx(n0)&0xffffff;if(!lc2a61b)goto L2a622;
L2a61d:;{u32 t1=r6;int t2=X[atx(t1)];r6=agu(r6,sx(1),m6);x0=t2;}
{u32 t1=r6;int t2=X[atx(t1)];r6=agu(r6,-sx(1),m6);a=((i64)y0*x0<<9);fv=0;fz=fe=a;x0=t2;}
{b=((i64)y0*x0<<9);fv=0;fz=fe=b;}
{int t1=lim(a);u32 t2=r6;r6=agu(r6,sx(1),m6);X[tox(t2)]=t1;}
{int t1=lim(b);u32 t2=r6;r6=agu(r6,sx(1),m6);X[tox(t2)]=t1;} E2a61b:if(--lc2a61b>0)goto L2a61d;
L2a622:;SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y1=y1;S.r1=r1;S.r2=r2;S.r5=r5;S.r6=r6;S.m1=m1;S.m2=m2;S.m5=m5;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y1=S.y1;r1=S.r1;r2=S.r2;r5=S.r5;r6=S.r6;m1=S.m1;m2=S.m2;m5=S.m5;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a623_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y1=S.y1;u32 r1=S.r1;u32 r2=S.r2;u32 r5=S.r5;u32 r6=S.r6;u32 m1=S.m1;u32 m2=S.m2;u32 m5=S.m5;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc2a62b=0;int lc3b9f5=0;
{int t1=lim(a);y1=t1;}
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
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.r6=r6;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;r6=S.r6;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a633_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 r6=S.r6;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc2a645=0;int lc3b9f5=0;
{int t1=lim(a);y1=t1;}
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
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.r6=r6;S.n6=n6;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;r6=S.r6;n6=S.n6;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a65e_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 r6=S.r6;u32 n6=S.n6;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc2a676=0;int lc3b9f5=0;
{{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;r5=(13)&0xffffff;}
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
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r4=r4;S.r5=r5;S.r6=r6;S.m0=m0;S.m1=m1;S.m4=m4;S.m5=m5;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r4=S.r4;r5=S.r5;r6=S.r6;m0=S.m0;m1=S.m1;m4=S.m4;m5=S.m5;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a68a_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r4=S.r4;u32 r5=S.r5;u32 r6=S.r6;u32 m0=S.m0;u32 m1=S.m1;u32 m4=S.m4;u32 m5=S.m5;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc2a697=0;
{int t1=sx(r0);r4=(t1)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x2)&0xffffff;}r5=((int)t1)&0xffffff;}
{r0=(2320)&0xffffff;}
{m0=(4)&0xffffff;}
{m4=(1)&0xffffff;}
{m5=(1)&0xffffff;}
{int t1=sx(r6);r1=(t1)&0xffffff;}
{u32 t1=r6;int t2=X[atx(t1)];r6=agu(r6,sx(1),m6);y1=t2;}
{u32 t1=r0;int t2=X[atx(t1)];r0=modu(r0,sx(1),0x4);x0=t2;}
;
{int t1=X[0x2cac2];y0=t1;}
lc2a697=y0&0xffffff;if(!lc2a697)goto L2a6a0;
L2a699:;{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r0=modu(r0,sx(1),0x4);r4=modu(r4,sx(1),0x1);a=((i64)x0*y1<<9);fv=0;fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r4)];r0=modu(r0,sx(1),0x4);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r5;int t4=X[aty(t3)];r0=modu(r0,sx(1),0x4);r5=modu(r5,sx(1),0x1);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r5)];r0=modu(r0,sx(1),0x4);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=y1;r0=modu(r0,sx(1),0x4);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,1);fz=fe=a;x0=t2;X[toy(r4)]=t3;}
{u32 t1=r6;int t2=X[atx(t1)];r6=agu(r6,sx(1),m6);y1=t2;}
{int t1=lim(up(a));u32 t2=r1;int t3=lim(up(a));r1=(r1+1)&0xffffff;X[tox(t2)]=t1;X[toy(r5)]=t3;} E2a697:if(--lc2a697>0)goto L2a699;
L2a6a0:;{int t1=sx(m1);m5=(t1)&0xffffff;}
{int t1=sx(m1);m4=(t1)&0xffffff;}
{int t1=sx(m1);m0=(t1)&0xffffff;}
;
{r6=agu(r6,-sx(1),m6);}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.r6=r6;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;r6=S.r6;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a6a6_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 r6=S.r6;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc2a6b2=0;int lc3b9f5=0;
{u32 t1=r0;{u32&r=t1;r=(r+0x2)&0xffffff;}r1=((int)t1)&0xffffff;}
{r4=(2320)&0xffffff;}
{m4=(4)&0xffffff;}
{m0=(1)&0xffffff;}
{m1=(1)&0xffffff;}
{int t1=X[0x2daf7];y1=t1;}
{int t1=X[aty(r6)];x1=t1;}
{u32 t1=r4;int t2=X[aty(t1)];r4=modu(r4,sx(1),0x4);y0=t2;}
{int t1=X[0x2cac2];x0=t1;}
lc2a6b2=x0&0xffffff;if(!lc2a6b2)goto L2a6bd;
L2a6b4:;{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r0=modu(r0,sx(1),0x1);r4=modu(r4,sx(1),0x4);a=((i64)x1*y0<<9);fv=0;fz=fe=a;x0=t2;y0=t4;}
{int t1=X[atx(r0)];u32 t2=r4;int t3=X[aty(t2)];r4=modu(r4,sx(1),0x4);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t1;y0=t3;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r1=modu(r1,sx(1),0x1);r4=modu(r4,sx(1),0x4);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{int t1=X[atx(r1)];u32 t2=r4;int t3=X[aty(t2)];r4=modu(r4,sx(1),0x4);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t1;y0=t3;}
{int t1=x1;u32 t2=r4;int t3=X[aty(t2)];r4=modu(r4,sx(1),0x4);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,0);fz=fe=a;X[tox(r0)]=t1;y0=t3;}
{u32 t1=r6;int t2=X[atx(t1)];r6=agu(r6,sx(1),m6);{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;x0=t2;}
{u32 t1=r6;int t2=X[aty(t1)];r6=agu(r6,-sx(1),m6);b=((i64)x0*y1<<9);fv=0;fz=fe=b;x1=t2;}
{int t1=lim(a);int t2=lim(a);X[tox(r1)]=t1;X[toy(r6)]=t2;}
{int t1=lim(b);u32 t2=r6;r6=agu(r6,sx(1),m6);X[tox(t2)]=t1;} E2a6b2:if(--lc2a6b2>0)goto L2a6b4;
L2a6bd:;{int t1=sx(m5);m1=(t1)&0xffffff;}
{int t1=sx(m5);m0=(t1)&0xffffff;}
{int t1=sx(m5);m4=(t1)&0xffffff;}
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
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r1=r1;S.r5=r5;S.n1=n1;S.n5=n5;S.m1=m1;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r1=S.r1;r5=S.r5;n1=S.n1;n5=S.n5;m1=S.m1;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a6c2_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r1=S.r1;u32 r5=S.r5;u32 n1=S.n1;u32 n5=S.n5;u32 m1=S.m1;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{int t1=lim(b);b=((i64)y1<<32);x1=t1;}
{fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a;n5=(2)&0xffffff;}
{{u64 q=a;b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;n1=(2)&0xffffff;}

{int t1=lim(b);{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;x0=t1;}
{a=((i64)x1*x0<<9);fv=0;fz=fe=a;}
{int t1=lim(b);x0=t1;}
{int t1=lim(a);u32 t2=r1;int t3=lim(a);u32 t4=r5;r1=(r1-1)&0xffffff;r5=(r5-1)&0xffffff;fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a;X[tox(t2)]=t1;X[toy(t4)]=t3;}

{int t1=lim(a);int t2=X[0x2daf6];x1=t1;y1=t2;}
{a=((i64)y1*x1<<9);fv=0;fz=fe=a;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r5;int t4=X[aty(t3)];r1=(r1-1)&0xffffff;r5=(r5-1)&0xffffff;b=((i64)x0*y1<<9);fv=0;fz=fe=b;x0=t2;y0=t4;}
{int t1=lim(a);u32 t2=r1;int t3=lim(a);u32 t4=r5;r1=(r1-1)&0xffffff;r5=(r5-1)&0xffffff;X[tox(t2)]=t1;X[toy(t4)]=t3;}
{int t1=lim(b);u32 t2=r1;int t3=lim(b);u32 t4=r5;r1=(r1+n1)&0xffffff;r5=(r5+n5)&0xffffff;X[tox(t2)]=t1;X[toy(t4)]=t3;}
{int t1=lim(b);int t2=lim(b);X[tox(r1)]=t1;X[toy(r5)]=t2;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r4=r4;S.r6=r6;S.n6=n6;S.m0=m0;S.m1=m1;S.m4=m4;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r4=S.r4;r6=S.r6;n6=S.n6;m0=S.m0;m1=S.m1;m4=S.m4;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a6d3_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r4=S.r4;u32 r6=S.r6;u32 n6=S.n6;u32 m0=S.m0;u32 m1=S.m1;u32 m4=S.m4;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc2a717=0;int lc2a6fd=0;
goto L2a6d3;
L128:;SPILL;return;
L2a6d3:;{int t1=Y[0xa];a=(i64)(t1)<<32;}
{u32 t1=r4;{u32&r=t1;r=(r-0x2a)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{bool c=(x0>>17&1)==0;if(c)goto L2a6dc;}
{int t1=X[0x815];b=(i64)(t1)<<32;}
{{u64 q=((i64)169351<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)x1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
L2a6dc:;{{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{u32 t1=r1;{u32&r=t1;r=(r+0x29)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{int t1=lim(a);y0=t1;}
{fz=fe=b;fv=0;a=(i64)(8388607)<<32;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)y0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a; fz=z;fe=e;fv=v;fc=c;}
if((fz<0)==fv){i64 z=fz,e=fe;int v=fv,c=fc;a=((i64)y0<<32); fz=z;fe=e;fv=v;fc=c;}

{int t1=lim(a);y0=t1;}
{fv=b==INT64_MIN;b=mag(b);fz=fe=b;a=(i64)(8388607)<<32;}
{{u64 q=b;fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{int t1=lim(b);x0=t1;}
{int t1=lim(a);a=((i64)y0*x0<<9);fv=0;fz=fe=a;y1=t1;}
{SPILL;f_2d2_2(S);FILL;}
{{u64 q=((i64)y1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=4194304;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{u32 t1=r0;{u32&r=t1;r=(r+0x29)&0xffffff;}int t2=X[atx(t1)];x1=t2;}
{int t1=lim(a);{u64 q=((i64)x1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;Y[0xd]=t1;}
{int t1=X[0x2cac5];y1=t1;}
{int t1=lim(a);x0=t1;}
{a=((i64)x0*y1<<9);fv=0;fz=fe=a;}

{int t1=lim(a);b=((i64)x1<<32);x1=t1;}
{{u64 q=((i64)x1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}

{int t1=lim(b);u32 t2=r6;int t3=X[aty(t2)];r6=agu(r6,sx(1),m6);x0=t1;y1=t3;}
{a=((i64)x0*y1<<9);fv=0;fz=fe=a;}
{int t1=X[0x2cac3];y0=t1;}
lc2a6fd=y0&0xffffff;if(!lc2a6fd)goto L2a701;
L2a6ff:;{int t1=lim(b);u32 t2=r6;int t3=X[aty(t2)];r6=agu(r6,-sx(1),m6);{u64 q=((i64)x1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x0=t1;y1=t3;}
{int t1=lim(a);u32 t2=r6;r6=agu(r6,sx(n6),m6);a=((i64)x0*y1<<9);fv=0;fz=fe=a;X[toy(t2)]=t1;} E2a6fd:if(--lc2a6fd>0)goto L2a6ff;
L2a701:;{int t1=lim(b);u32 t2=r0;{u32&r=t2;r=(r+0x29)&0xffffff;}X[tox(t2)]=t1;}
{r6=agu(r6,-sx(1),m6);}
{int t1=lim(a);u32 t2=r6;r6=agu(r6,sx(1),m6);X[toy(t2)]=t1;}
{u32 t1=r1;{u32&r=t1;r=(r+0x26)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{{u64 q=((i64)173706<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if(fz!=0)goto L128;
{int t1=Y[0xd];a=(i64)(t1)<<32;}
{u32 t1=r0;{u32&r=t1;r=(r+0x2a)&0xffffff;}int t2=X[atx(t1)];y1=t2;}
{int t1=X[0x2cac5];{u64 q=((i64)y1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x1=t1;}

{int t1=lim(a);y0=t1;}
{a=((i64)x1*y0<<9);fv=0;fz=fe=a;}

{int t1=lim(a);b=((i64)y1<<32);y1=t1;}
{{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}

{u32 t1=r6;int t2=X[atx(t1)];int t3=lim(b);r6=agu(r6,sx(1),m6);x1=t2;y0=t3;}
{a=((i64)x1*y0<<9);fv=0;fz=fe=a;}
{int t1=X[0x2cac3];y0=t1;}
lc2a717=y0&0xffffff;if(!lc2a717)goto L2a71b;
L2a719:;{u32 t1=r6;int t2=X[atx(t1)];int t3=lim(b);r6=agu(r6,-sx(1),m6);{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x1=t2;y0=t3;}
{int t1=lim(a);u32 t2=r6;r6=agu(r6,sx(n6),m6);a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;} E2a717:if(--lc2a717>0)goto L2a719;
L2a71b:;{int t1=lim(b);u32 t2=r0;{u32&r=t2;r=(r+0x2a)&0xffffff;}X[tox(t2)]=t1;}
{r6=agu(r6,-sx(1),m6);}
{int t1=lim(a);u32 t2=r6;r6=agu(r6,sx(1),m6);X[tox(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.y0=y0;S.r1=r1;S.m1=m1;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;y0=S.y0;r1=S.r1;m1=S.m1;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a71f_2(State& S){
i64 a=S.a;int y0=S.y0;u32 r1=S.r1;u32 m1=S.m1;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{a=(i64)(187585)<<32;}
{fv=__builtin_add_overflow(a,((i64)y0*8<<9),&a);fz=fe=a;}
{SPILL;f_12f_1(S);FILL;}
{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r+0x29)&0xffffff;}X[tox(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.n1=n1;S.n6=n6;S.m0=m0;S.m1=m1;S.m4=m4;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;n1=S.n1;n6=S.n6;m0=S.m0;m1=S.m1;m4=S.m4;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a725_1(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 n1=S.n1;u32 n6=S.n6;u32 m0=S.m0;u32 m1=S.m1;u32 m4=S.m4;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{u32 t1=r1;{u32&r=t1;r=(r-0x40)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{u32 t1=r1;{u32&r=t1;r=(r+0x2b)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{fz=fe=a;fv=0;x0=375;}
if(fz!=0){b=((i64)x0<<32);}
{{u64 q=((i64)1<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}

{int t1=lim(b);u32 t2=r1;{u32&r=t2;r=(r+0x2b)&0xffffff;}X[tox(t2)]=t1;}
{int t1=lim(b);u32 t2=r1;{u32&r=t2;r=(r-0x40)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r4;{u32&r=t1;r=(r+0x2c)&0xffffff;}int t2=X[aty(t1)];y1=t2;}
{u32 t1=r1;{u32&r=t1;r=(r+0x2d)&0xffffff;}int t2=X[atx(t1)];y0=t2;}
{a=((i64)y1*y0<<9);fv=0;fz=fe=a;}
{u32 t1=r1;{u32&r=t1;r=(r+0x2e)&0xffffff;}int t2=X[atx(t1)];y0=t2;}
{int t1=lim(a);X[0xd]=t1;}
{int t1=y0;X[0xe]=t1;}
{u32 t1=r1;{u32&r=t1;r=(r+0x2a)&0xffffff;}int t2=X[atx(t1)];r1=(t2)&0xffffff;}
{int v=sx(r1);fc=v>>20&1;r1=(sx(v&~0x100000))&0xffffff;}
if(!fc)goto L2a73d;
{int t1=sx(r1);X[0x8e1]=t1;}
{int t1=sx(r1);Y[0x8e1]=t1;}
L2a73d:;{int v=sx(r1);fc=v>>21&1;r1=(sx(v&~0x200000))&0xffffff;}
if(!fc)goto L2a743;
{int t1=sx(r1);X[0x8e3]=t1;}
{int t1=sx(r1);Y[0x8e3]=t1;}
L2a743:;{n1=(6)&0xffffff;}
{int v=sx(r1);fc=v>>22&1;r1=(sx(v&~0x400000))&0xffffff;}
{int t1=sx(m0);m6=(t1)&0xffffff;}


{u32 t1=r1;{u32&r=t1;r=(r+n1)&0xffffff;}r5=((int)t1)&0xffffff;}
if(!fc){r5=r1;}

{int t1=sx(r4);Y[0xe]=t1;}
{int t1=sx(r5);Y[0xd]=t1;}
{r0=(2944)&0xffffff;}
{r2=(13)&0xffffff;}
{u32 t1=r4;{u32&r=t1;r=(r+0x2a)&0xffffff;}r3=((int)t1)&0xffffff;}
{SPILL;f_2a83c(S);FILL;}
{int t1=Y[0xd];r1=(t1)&0xffffff;}
{int t1=Y[0xe];r4=(t1)&0xffffff;}
{r0=(2944)&0xffffff;}
{r2=(13)&0xffffff;}
{u32 t1=r4;{u32&r=t1;r=(r+0x2b)&0xffffff;}r3=((int)t1)&0xffffff;}
{SPILL;f_2a8e2(S);FILL;}
{int t1=X[0x2dcca];b=(i64)(t1)<<32;}
{int t1=X[0xe];fz=fe=b;fv=0;a=(i64)(t1)<<32;}
if(fz==0)goto L2a786;
{int t1=lim(b);fz=fe=a;fv=0;r1=(t1)&0xffffff;}
if(fz==0)goto L2a786;
{int v=sx(r1);fc=v>>20&1;r1=(sx(v&~0x100000))&0xffffff;}
if(!fc)goto L2a768;
{int t1=sx(r1);X[0x8e1]=t1;}
{int t1=sx(r1);Y[0x8e1]=t1;}
L2a768:;{int v=sx(r1);fc=v>>21&1;r1=(sx(v&~0x200000))&0xffffff;}
if(!fc)goto L2a76e;
{int t1=sx(r1);X[0x8e3]=t1;}
{int t1=sx(r1);Y[0x8e3]=t1;}
L2a76e:;{n1=(6)&0xffffff;}
{int v=sx(r1);fc=v>>22&1;r1=(sx(v&~0x400000))&0xffffff;}
{int t1=sx(m0);m6=(t1)&0xffffff;}


{u32 t1=r1;{u32&r=t1;r=(r+n1)&0xffffff;}r5=((int)t1)&0xffffff;}
if(!fc){r5=r1;}
{int t1=Y[0xe];r4=(t1)&0xffffff;}
{int t1=sx(r5);Y[0xd]=t1;}
{r0=(2944)&0xffffff;}
{r2=(14)&0xffffff;}
{u32 t1=r4;{u32&r=t1;r=(r+0x2d)&0xffffff;}r3=((int)t1)&0xffffff;}
{SPILL;f_2a83c(S);FILL;}
{int t1=Y[0xd];r1=(t1)&0xffffff;}
{int t1=Y[0xe];r4=(t1)&0xffffff;}
{r0=(2944)&0xffffff;}
{r2=(14)&0xffffff;}
{u32 t1=r4;{u32&r=t1;r=(r+0x2e)&0xffffff;}r3=((int)t1)&0xffffff;}
{SPILL;f_2a8e2(S);FILL;}
L2a786:;{m6=(127)&0xffffff;}
{n6=(2)&0xffffff;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r4=r4;S.r5=r5;S.m0=m0;S.m1=m1;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r4=S.r4;r5=S.r5;m0=S.m0;m1=S.m1;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a789_1(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r4=S.r4;u32 r5=S.r5;u32 m0=S.m0;u32 m1=S.m1;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc2a799=0;
goto L2a789;
L128:;SPILL;return;
L2a789:;{u32 t1=r1;{u32&r=t1;r=(r+0x2c)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{fz=fe=a;fv=0;}
if(fz==0)goto L128;
{int t1=X[0x934];b=(i64)(t1)<<32;}
{fz=fe=b;fv=0;}
if(fz==0)goto L128;
{{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;r0=(241920)&0xffffff;}
{r1=(2944)&0xffffff;}
{int t1=sx(r1);r5=(t1)&0xffffff;}
{int t1=sx(r0);r4=(t1)&0xffffff;}
{int t1=lim(a);y0=t1;}

{int t1=X[atx(r0)];u32 t2=r5;int t3=X[aty(t2)];r5=(r5+1)&0xffffff;a=(i64)(t1)<<32;y1=t3;}
lc2a799=64;if(!lc2a799)goto L2a7a1;
L2a79b:;{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r1=(r1+1)&0xffffff;r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;x1=t2;y1=t4;}
{u32 t1=r1;int t2=X[atx(t1)];int t3=X[aty(r4)];r1=(r1+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;x1=t2;b=(i64)(t3)<<32;}
{u32 t1=r5;int t2=X[aty(t1)];r5=(r5+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;y1=t2;}
{int t1=lim(a);u32 t2=r0;r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;X[tox(t2)]=t1;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r5;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r5=(r5+1)&0xffffff;x1=t2;y1=t4;}
{int t1=X[atx(r0)];int t2=lim(b);u32 t3=r4;r4=(r4+1)&0xffffff;a=(i64)(t1)<<32;X[toy(t3)]=t2;} E2a799:if(--lc2a799>0)goto L2a79b;
L2a7a1:;{int t1=Y[0x938];a=(i64)(t1)<<32;}
{int t1=X[0x93e];fz=fe=a;fv=0;y1=t1;}
if((fz==0||(fz<0)!=fv)){SPILL;f_28530_1(S);FILL;}
{x0=7500;}
{int t1=x0;Y[0x938]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r4=r4;S.r5=r5;S.m0=m0;S.m1=m1;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r4=S.r4;r5=S.r5;m0=S.m0;m1=S.m1;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a789_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r4=S.r4;u32 r5=S.r5;u32 m0=S.m0;u32 m1=S.m1;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc2a799=0;
goto L2a789;
L128:;SPILL;return;
L2a789:;{u32 t1=r1;{u32&r=t1;r=(r+0x2c)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{fz=fe=a;fv=0;}
if(fz==0)goto L128;
{int t1=X[0x934];b=(i64)(t1)<<32;}
{fz=fe=b;fv=0;}
if(fz==0)goto L128;
{{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;r0=(241920)&0xffffff;}
{r1=(2944)&0xffffff;}
{int t1=sx(r1);r5=(t1)&0xffffff;}
{int t1=sx(r0);r4=(t1)&0xffffff;}
{int t1=lim(a);y0=t1;}

{int t1=X[atx(r0)];u32 t2=r5;int t3=X[aty(t2)];r5=(r5+1)&0xffffff;a=(i64)(t1)<<32;y1=t3;}
lc2a799=64;if(!lc2a799)goto L2a7a1;
L2a79b:;{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r1=(r1+1)&0xffffff;r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;x1=t2;y1=t4;}
{u32 t1=r1;int t2=X[atx(t1)];int t3=X[aty(r4)];r1=(r1+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;x1=t2;b=(i64)(t3)<<32;}
{u32 t1=r5;int t2=X[aty(t1)];r5=(r5+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;y1=t2;}
{int t1=lim(a);u32 t2=r0;r0=(r0+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;X[tox(t2)]=t1;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r5;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r5=(r5+1)&0xffffff;x1=t2;y1=t4;}
{int t1=X[atx(r0)];int t2=lim(b);u32 t3=r4;r4=(r4+1)&0xffffff;a=(i64)(t1)<<32;X[toy(t3)]=t2;} E2a799:if(--lc2a799>0)goto L2a79b;
L2a7a1:;{int t1=Y[0x938];a=(i64)(t1)<<32;}
{int t1=X[0x93e];fz=fe=a;fv=0;y1=t1;}
if((fz==0||(fz<0)!=fv)){SPILL;f_28530_2(S);FILL;}
{x0=7500;}
{int t1=x0;Y[0x938]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.x0=x0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL x0=S.x0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a7a7_2(State& S){
int x0=S.x0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{x0=7500;}
{int t1=x0;Y[0x938]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.y0=y0;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.n1=n1;S.n2=n2;S.n4=n4;S.n5=n5;S.n6=n6;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;y0=S.y0;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;n1=S.n1;n2=S.n2;n4=S.n4;n5=S.n5;n6=S.n6;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a7ac_1(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int y0=S.y0;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 n1=S.n1;u32 n2=S.n2;u32 n4=S.n4;u32 n5=S.n5;u32 n6=S.n6;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc2a7c1=0;
{a=0;fz=fe=0;fv=0;r0=(241920)&0xffffff;}
for(int q=128;q>0;q--){{int t1=lim(a);u32 t2=r0;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;}}
{int t1=Y[0x8e3];a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;r1=(240896)&0xffffff;}
if(fz==0)goto L2a7c6;
{r4=(240897)&0xffffff;}
{r2=(241408)&0xffffff;}
{r5=(241409)&0xffffff;}
{n1=(2)&0xffffff;}
{n2=(2)&0xffffff;}
{n4=(2)&0xffffff;}
{n5=(2)&0xffffff;}
{x0=0;}
{y0=0;}
lc2a7c1=256;if(!lc2a7c1)goto L2a7c6;
L2a7c3:;{int t1=X[atx(r1)];int t2=X[aty(r4)];a=(i64)(t1)<<32;b=(i64)(t2)<<32;}
{int t1=x0;u32 t2=r1;int t3=y0;u32 t4=r4;r1=(r1+n1)&0xffffff;r4=(r4+n4)&0xffffff;X[tox(t2)]=t1;X[toy(t4)]=t3;}
{int t1=lim(a);u32 t2=r2;int t3=lim(b);u32 t4=r5;r2=(r2+n2)&0xffffff;r5=(r5+n5)&0xffffff;X[tox(t2)]=t1;X[toy(t4)]=t3;} E2a7c1:if(--lc2a7c1>0)goto L2a7c3;
L2a7c6:;{int t1=Y[0x8e2];a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;}
if(fz==0)goto L2a7d9;
{int t1=sx(m0);m6=(t1)&0xffffff;}
{r1=(180444)&0xffffff;}
{r0=(240640)&0xffffff;}
{SPILL;f_2a7da(S);FILL;}
{r1=(180447)&0xffffff;}
{r0=(240768)&0xffffff;}
{SPILL;f_2a7da(S);FILL;}
{m6=(127)&0xffffff;}
{n6=(2)&0xffffff;}
L2a7d9:;SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x1=x1;S.y0=y0;S.r0=r0;S.r1=r1;S.r4=r4;S.r5=r5;S.r6=r6;S.n0=n0;S.n1=n1;S.n2=n2;S.n4=n4;S.n6=n6;S.m0=m0;S.m1=m1;S.m4=m4;S.m5=m5;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x1=S.x1;y0=S.y0;r0=S.r0;r1=S.r1;r4=S.r4;r5=S.r5;r6=S.r6;n0=S.n0;n1=S.n1;n2=S.n2;n4=S.n4;n6=S.n6;m0=S.m0;m1=S.m1;m4=S.m4;m5=S.m5;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a7da(State& S){
i64 a=S.a;i64 b=S.b;int x1=S.x1;int y0=S.y0;u32 r0=S.r0;u32 r1=S.r1;u32 r4=S.r4;u32 r5=S.r5;u32 r6=S.r6;u32 n0=S.n0;u32 n1=S.n1;u32 n2=S.n2;u32 n4=S.n4;u32 n6=S.n6;u32 m0=S.m0;u32 m1=S.m1;u32 m4=S.m4;u32 m5=S.m5;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc2a7ed=0;
{u32 t1=r1;{u32&r=t1;r=(r+0x0)&0xffffff;}int t2=X[aty(t1)];r5=(t2)&0xffffff;}
{n2=(63)&0xffffff;}


{S.ret=0x2a7e0;SPILL;S.call(r5,0);if(S.skip){S.skip=0;return;}FILL;}
{r4=(r4+n4)&0xffffff;}
{int t1=X[0x28adf];n6=(t1)&0xffffff;}
{n1=(2)&0xffffff;}
{int t1=sx(n6);n4=(t1)&0xffffff;}
{int t1=sx(r0);r1=(t1)&0xffffff;}
{int t1=sx(n1);n0=(t1)&0xffffff;}
{int t1=X[0x28adb];x1=t1;}
{u32 t1=r6;int t2=X[aty(t1)];r6=(r6+n6)&0xffffff;y0=t2;}
{r0=(r0+1)&0xffffff;a=-((i64)x1*y0<<9);fv=0;fz=fe=a;}
{u32 t1=r4;int t2=X[aty(t1)];r4=(r4+n4)&0xffffff;y0=t2;}
{u32 t1=r6;int t2=X[aty(t1)];r6=(r6+n6)&0xffffff;b=-((i64)x1*y0<<9);fv=0;fz=fe=b;y0=t2;}
lc2a7ed=sx(n2)&0xffffff;if(!lc2a7ed)goto L2a7f1;
L2a7ef:;{int t1=lim(a);u32 t2=r1;u32 t3=r4;int t4=X[aty(t3)];r1=(r1+n1)&0xffffff;r4=(r4+n4)&0xffffff;a=-((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(b);u32 t2=r0;u32 t3=r6;int t4=X[aty(t3)];r0=(r0+n0)&0xffffff;r6=(r6+n6)&0xffffff;b=-((i64)x1*y0<<9);fv=0;fz=fe=b;X[tox(t2)]=t1;y0=t4;} E2a7ed:if(--lc2a7ed>0)goto L2a7ef;
L2a7f1:;{int t1=lim(a);X[tox(r1)]=t1;}
{int t1=lim(b);X[tox(r0)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x1=x1;S.y0=y0;S.r0=r0;S.r1=r1;S.r4=r4;S.r5=r5;S.r6=r6;S.n0=n0;S.n1=n1;S.n2=n2;S.n4=n4;S.n6=n6;S.m0=m0;S.m1=m1;S.m4=m4;S.m5=m5;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x1=S.x1;y0=S.y0;r0=S.r0;r1=S.r1;r4=S.r4;r5=S.r5;r6=S.r6;n0=S.n0;n1=S.n1;n2=S.n2;n4=S.n4;n6=S.n6;m0=S.m0;m1=S.m1;m4=S.m4;m5=S.m5;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a7da_2(State& S){
i64 a=S.a;i64 b=S.b;int x1=S.x1;int y0=S.y0;u32 r0=S.r0;u32 r1=S.r1;u32 r4=S.r4;u32 r5=S.r5;u32 r6=S.r6;u32 n0=S.n0;u32 n1=S.n1;u32 n2=S.n2;u32 n4=S.n4;u32 n6=S.n6;u32 m0=S.m0;u32 m1=S.m1;u32 m4=S.m4;u32 m5=S.m5;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc2a7ed=0;
{u32 t1=r1;{u32&r=t1;r=(r+0x0)&0xffffff;}int t2=X[aty(t1)];r5=(t2)&0xffffff;}
{n2=(63)&0xffffff;}


{S.ret=0x2a7e0;SPILL;S.call(r5,2);if(S.skip){S.skip=0;return;}FILL;}
{r4=(r4+n4)&0xffffff;}
{int t1=X[0x28adf];n6=(t1)&0xffffff;}
{n1=(2)&0xffffff;}
{int t1=sx(n6);n4=(t1)&0xffffff;}
{int t1=sx(r0);r1=(t1)&0xffffff;}
{int t1=sx(n1);n0=(t1)&0xffffff;}
{int t1=X[0x28adb];x1=t1;}
{u32 t1=r6;int t2=X[aty(t1)];r6=agu(r6,sx(n6),m6);y0=t2;}
{r0=(r0+1)&0xffffff;a=-((i64)x1*y0<<9);fv=0;fz=fe=a;}
{u32 t1=r4;int t2=X[aty(t1)];r4=(r4+n4)&0xffffff;y0=t2;}
{u32 t1=r6;int t2=X[aty(t1)];r6=agu(r6,sx(n6),m6);b=-((i64)x1*y0<<9);fv=0;fz=fe=b;y0=t2;}
lc2a7ed=sx(n2)&0xffffff;if(!lc2a7ed)goto L2a7f1;
L2a7ef:;{int t1=lim(a);u32 t2=r1;u32 t3=r4;int t4=X[aty(t3)];r1=(r1+n1)&0xffffff;r4=(r4+n4)&0xffffff;a=-((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(b);u32 t2=r0;u32 t3=r6;int t4=X[aty(t3)];r0=(r0+n0)&0xffffff;r6=agu(r6,sx(n6),m6);b=-((i64)x1*y0<<9);fv=0;fz=fe=b;X[tox(t2)]=t1;y0=t4;} E2a7ed:if(--lc2a7ed>0)goto L2a7ef;
L2a7f1:;{int t1=lim(a);X[tox(r1)]=t1;}
{int t1=lim(b);X[tox(r0)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r1=r1;S.r2=r2;S.r4=r4;S.m1=m1;S.m2=m2;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r1=S.r1;r2=S.r2;r4=S.r4;m1=S.m1;m2=S.m2;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a7f4_2(State& S){
i64 a=S.a;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L2a7f4;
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
L2a7f4:;
{S.ret=0x2a7f6;SPILL;f_dc0_2(S);if(S.skip){S.skip=0;return;}FILL;}
{a=(i64)(187595)<<32;}
{fv=__builtin_add_overflow(a,((i64)y0*128<<9),&a);fz=fe=a;}
{x0=187609;}
{int t1=lim(a);{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;r2=(t1)&0xffffff;}
if((fz!=0&&(fz<0)==fv))goto L128;
{int t1=X[aty(r2)];x0=t1;}
{int t1=x0;u32 t2=r1;{u32&r=t2;r=(r+0x2a)&0xffffff;}X[tox(t2)]=t1;}
goto L2999a;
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
#define SPILL S.a=a;S.y1=y1;S.r1=r1;S.r4=r4;S.m1=m1;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;y1=S.y1;r1=S.r1;r4=S.r4;m1=S.m1;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a801_2(State& S){
i64 a=S.a;int y1=S.y1;u32 r1=S.r1;u32 r4=S.r4;u32 m1=S.m1;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{S.ret=0x2a802;SPILL;f_db5_2(S);if(S.skip){S.skip=0;return;}FILL;}
{int t1=lim(a);y1=t1;}
{fv=__builtin_add_overflow(a,((i64)y1*2097152<<9),&a);fz=fe=a;}
{fv=__builtin_add_overflow(a,((i64)y1*1048576<<9),&a);fz=fe=a;}
{SPILL;f_2c6_1(S);FILL;}
{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r+0x2c)&0xffffff;}X[tox(t2)]=t1;}
{a=(i64)(8323072)<<32;}
{{u64 q=((i64)y1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{{i64 s=a;int n=2;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}

{int t1=lim(a);u32 t2=r4;{u32&r=t2;r=(r+0x2c)&0xffffff;}X[toy(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.r1=r1;S.r2=r2;S.m1=m1;S.m2=m2;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;r1=S.r1;r2=S.r2;m1=S.m1;m2=S.m2;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a80d_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;u32 r1=S.r1;u32 r2=S.r2;u32 m1=S.m1;u32 m2=S.m2;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{SPILL;f_13b_2(S);FILL;}
{r2=(2296)&0xffffff;}

{int t1=lim(a);fz=fe=a;fv=0;y0=t1;}
{u32 t1=r2;int t2=X[atx(t1)],t3=X[aty(t1)];r2=(r2+1)&0xffffff;a=(i64)(t2)<<32;b=(i64)(t3)<<32;}
{u32 t1=r2;int t2=X[atx(t1)],t3=X[aty(t1)];r2=(r2+1)&0xffffff;x1=t2;x0=t3;}
if((fz<0)!=fv)goto L2a816;
{int t1=X[atx(r2)],t2=X[aty(r2)];x1=t1;x0=t2;}
L2a816:;{fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;}
{fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;}
{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r+0x2d)&0xffffff;}X[tox(t2)]=t1;}
{int t1=lim(b);u32 t2=r1;{u32&r=t2;r=(r+0x2e)&0xffffff;}X[tox(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.y0=y0;S.r2=r2;S.m2=m2;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;y0=S.y0;r2=S.r2;m2=S.m2;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a81b_2(State& S){
i64 a=S.a;int x0=S.x0;int y0=S.y0;u32 r2=S.r2;u32 m2=S.m2;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L2a81b;
L128:;SPILL;return;
L2a81b:;
{fz=fe=a;fv=0;x0=65536;}
if(fz!=0){i64 z=fz,e=fe;int v=fv,c=fc;{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a; fz=z;fe=e;fv=v;fc=c;}

{int t1=lim(a);X[0x2dcca]=t1;}
if(fz==0)goto L128;
{int t1=lim(a);a=(i64)(187595)<<32;y0=t1;}
{fv=__builtin_add_overflow(a,((i64)y0*128<<9),&a);fz=fe=a;}
{x0=187609;}
{int t1=lim(a);{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;r2=(t1)&0xffffff;}



{int t1=X[aty(r2)];a=(i64)(t1)<<32;}
if((fz!=0&&(fz<0)==fv)){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}

{int t1=lim(a);X[0x2dcca]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.r0=r0;S.m0=m0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;r0=S.r0;m0=S.m0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a831(State& S){
i64 a=S.a;u32 r0=S.r0;u32 m0=S.m0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc2a833=0;int lc2a838=0;
{a=0;fz=fe=0;fv=0;r0=(2944)&0xffffff;}
lc2a833=128;if(!lc2a833)goto L2a836;
L2a835:;{u32 t1=r0;i64 qt2=lim48(a,0);int t2=(int)(qt2>>24),t3=sx(qt2);r0=(r0+1)&0xffffff;X[tox(t1)]=t2;X[toy(t1)]=t3;} E2a833:if(--lc2a833>0)goto L2a835;
L2a836:;{r0=(240896)&0xffffff;}
lc2a838=1024;if(!lc2a838)goto L2a83b;
L2a83a:;{int t1=lim(a);u32 t2=r0;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;} E2a838:if(--lc2a838>0)goto L2a83a;
L2a83b:;SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r6=r6;S.n0=n0;S.n1=n1;S.n2=n2;S.n4=n4;S.n5=n5;S.n6=n6;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r6=S.r6;n0=S.n0;n1=S.n1;n2=S.n2;n4=S.n4;n5=S.n5;n6=S.n6;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a83c(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r6=S.r6;u32 n0=S.n0;u32 n1=S.n1;u32 n2=S.n2;u32 n4=S.n4;u32 n5=S.n5;u32 n6=S.n6;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc2a85c=0;int lc2a869=0;int lc2a87f=0;int lc2a88f=0;int lc2a8af=0;int lc2a8b8=0;int lc2a8cc=0;int lc2a8d9=0;
{u32 t1=r1;{u32&r=t1;r=(r+0x0)&0xffffff;}int t2=X[aty(t1)];r5=(t2)&0xffffff;}
{u32 t1=r1;{u32&r=t1;r=(r+0x3)&0xffffff;}int t2=X[aty(t1)];n5=(t2)&0xffffff;}
{n1=(127)&0xffffff;}
{n2=(63)&0xffffff;}
{S.ret=0x2a843;SPILL;S.call(r5,0);if(S.skip){S.skip=0;return;}FILL;}
{u32 t1=r1;{u32&r=t1;r=(r+0x4)&0xffffff;}int t2=X[aty(t1)];b=(i64)(t2)<<32;}
{int t1=X[atx(r2)];fz=fe=b;fv=0;x0=t1;}
{u32 t1=r1;{u32&r=t1;r=(r+0x2)&0xffffff;}int t2=X[aty(t1)];r2=(t2)&0xffffff;}
if(fz==0)goto L2a89a;
{int t1=X[atx(r2)];y0=t1;}
{a=((i64)y0*x0<<9);fv=0;fz=fe=a;a=rnd(a,0);fz=fe=a;x0=7;}
{u32 t1=r1;{u32&r=t1;r=(r+0x5)&0xffffff;}int t2=X[aty(t1)];b=(i64)(t2)<<32;}
{int t1=X[aty(r3)];fz=fe=b;fv=0;b=(i64)(t1)<<32;}
if(fz==0){b=a;}
{int t1=lim(a);fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a;X[toy(r3)]=t1;}
{fv=b==INT64_MIN;b=(i64)(0-(u64)b);fz=fe=b;}
if((fe>>55)!=(fe>>63)){b=a;}
{u32 t1=r4;int t2=X[aty(t1)];r4=(r4+n4)&0xffffff;{u64 q=b;fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x1=t2;}
if(fz==0)goto L2a872;
{{i64 s=a;int n=(x0&63);fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=lim(b);r0=(r0+1)&0xffffff;{u64 q=a;b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x0=t2;y1=t3;}
{int t1=lim(a);y0=t1;}
{int t1=sx(n5);a=(i64)(t1)<<32;}
{int t1=x1;fz=fe=a;fv=0;a=(i64)(t1)<<32;}
if(fz!=0)goto L2a864;
{u32 t1=r4;int t2=X[aty(t1)];r4=(r4+n4)&0xffffff;fv=__builtin_sub_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;x1=t2;}
lc2a85c=sx(n1)&0xffffff;if(!lc2a85c)goto L2a861;
L2a85e:;{u32 t1=r0;int t2=X[atx(t1)];int t3=lim(b);r0=(r0+1)&0xffffff;{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x0=t2;y1=t3;}
{int t1=lim(a);u32 t2=r6;r6=(r6+n6)&0xffffff;a=((i64)x1<<32);X[toy(t2)]=t1;}
{u32 t1=r4;int t2=X[aty(t1)];r4=(r4+n4)&0xffffff;fv=__builtin_sub_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;x1=t2;} E2a85c:if(--lc2a85c>0)goto L2a85e;
L2a861:;
{int t1=lim(a);X[toy(r6)]=t1;}
SPILL;return;
L2a864:;{a=-((i64)x0*y1<<9);fv=0;fz=fe=a;r1=(15)&0xffffff;}
{int t1=sx(n5);y1=t1;}
{int t1=y1;Y[0xf]=t1;}
{{i64 s=a;int n=(y1&63);fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{u32 t1=r4;int t2=X[aty(t1)];r4=(r4+n4)&0xffffff;{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x1=t2;}
lc2a869=sx(n1)&0xffffff;if(!lc2a869)goto L2a86f;
L2a86b:;{u32 t1=r0;int t2=X[atx(t1)];int t3=lim(b);r0=(r0+1)&0xffffff;{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x0=t2;y1=t3;}
{int t1=lim(a);u32 t2=r6;int t3=X[aty(r1)];r6=(r6+n6)&0xffffff;a=-((i64)x0*y1<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y1=t3;}
{{i64 s=a;int n=(y1&63);fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{u32 t1=r4;int t2=X[aty(t1)];r4=(r4+n4)&0xffffff;{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x1=t2;} E2a869:if(--lc2a869>0)goto L2a86b;
L2a86f:;
{int t1=lim(a);X[toy(r6)]=t1;}
SPILL;return;
L2a872:;{n1=(2)&0xffffff;}
{int t1=sx(r0);r1=(t1)&0xffffff;}
{int t1=X[0x28adf];n6=(t1)&0xffffff;}
{int t1=sx(n1);n0=(t1)&0xffffff;}
{int t1=sx(n6);n4=(t1)&0xffffff;}
{int t1=sx(n5);a=(i64)(t1)<<32;}
{u32 t1=r1;int t2=X[atx(t1)];int t3=lim(b);r1=(r1+n1)&0xffffff;fz=fe=a;fv=0;x0=t2;y1=t3;}
if(fz!=0)goto L2a888;
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r6)];r0=(r0+1)&0xffffff;a=-((i64)x0*y1<<9);fv=0;fz=fe=a;x0=t2;y0=t3;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+n0)&0xffffff;{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t2;}
{u32 t1=r1;int t2=X[atx(t1)];int t3=X[aty(r4)];r1=(r1+n1)&0xffffff;b=-((i64)x0*y1<<9);fv=0;fz=fe=b;x0=t2;y0=t3;}
{int t1=lim(a);u32 t2=r6;r6=(r6+n6)&0xffffff;{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;X[toy(t2)]=t1;}
lc2a87f=sx(n2)&0xffffff;if(!lc2a87f)goto L2a885;
L2a881:;{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r6)];r0=(r0+n0)&0xffffff;a=-((i64)x0*y1<<9);fv=0;fz=fe=a;x0=t2;y0=t3;}
{int t1=lim(b);u32 t2=r4;r4=(r4+n4)&0xffffff;{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;X[toy(t2)]=t1;}
{u32 t1=r1;int t2=X[atx(t1)];int t3=X[aty(r4)];r1=(r1+n1)&0xffffff;b=-((i64)x0*y1<<9);fv=0;fz=fe=b;x0=t2;y0=t3;}
{int t1=lim(a);u32 t2=r6;r6=(r6+n6)&0xffffff;{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;X[toy(t2)]=t1;} E2a87f:if(--lc2a87f>0)goto L2a881;
L2a885:;
{int t1=lim(b);X[toy(r4)]=t1;}
SPILL;return;
L2a888:;{int t1=sx(n5);x1=t1;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r6)];r0=(r0+1)&0xffffff;a=-((i64)x0*y1<<9);fv=0;fz=fe=a;x0=t2;y0=t3;}
{{i64 s=a;int n=(x1&63);fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+n0)&0xffffff;{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t2;}
{u32 t1=r1;int t2=X[atx(t1)];int t3=X[aty(r4)];r1=(r1+n1)&0xffffff;b=-((i64)x0*y1<<9);fv=0;fz=fe=b;x0=t2;y0=t3;}
{{i64 s=b;int n=(x1&63);fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{int t1=lim(a);u32 t2=r6;r6=(r6+n6)&0xffffff;{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;X[toy(t2)]=t1;}
lc2a88f=sx(n2)&0xffffff;if(!lc2a88f)goto L2a897;
L2a891:;{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r6)];r0=(r0+n0)&0xffffff;a=-((i64)x0*y1<<9);fv=0;fz=fe=a;x0=t2;y0=t3;}
{{i64 s=a;int n=(x1&63);fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{int t1=lim(b);u32 t2=r4;r4=(r4+n4)&0xffffff;{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;X[toy(t2)]=t1;}
{u32 t1=r1;int t2=X[atx(t1)];int t3=X[aty(r4)];r1=(r1+n1)&0xffffff;b=-((i64)x0*y1<<9);fv=0;fz=fe=b;x0=t2;y0=t3;}
{{i64 s=b;int n=(x1&63);fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{int t1=lim(a);u32 t2=r6;r6=(r6+n6)&0xffffff;{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;X[toy(t2)]=t1;} E2a88f:if(--lc2a88f>0)goto L2a891;
L2a897:;
{int t1=lim(b);X[toy(r4)]=t1;}
SPILL;return;
L2a89a:;{int t1=X[atx(r2)];y0=t1;}
{a=((i64)y0*x0<<9);fv=0;fz=fe=a;a=rnd(a,0);fz=fe=a;x0=7;}
{int t1=x0;u32 t2=r1;{u32&r=t2;r=(r+0x4)&0xffffff;}X[toy(t2)]=t1;}
{u32 t1=r1;{u32&r=t1;r=(r+0x5)&0xffffff;}int t2=X[aty(t1)];b=(i64)(t2)<<32;}
{int t1=X[aty(r3)];fz=fe=b;fv=0;b=(i64)(t1)<<32;}
if(fz==0){b=a;}
{int t1=lim(a);fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a;X[toy(r3)]=t1;}
{fv=b==INT64_MIN;b=(i64)(0-(u64)b);fz=fe=b;}
if((fe>>55)!=(fe>>63)){b=a;}
{r4=(r4+n4)&0xffffff;{u64 q=b;fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
if(fz==0)goto L2a8c0;
{{i64 s=a;int n=(x0&63);fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=lim(b);r0=(r0+1)&0xffffff;{u64 q=a;b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x0=t2;y1=t3;}
{int t1=lim(a);y0=t1;}
{int t1=sx(n5);a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;}
if(fz!=0)goto L2a8b6;
{a=-((i64)x0*y1<<9);fv=0;fz=fe=a;}
lc2a8af=sx(n1)&0xffffff;if(!lc2a8af)goto L2a8b3;
L2a8b1:;{u32 t1=r0;int t2=X[atx(t1)];int t3=lim(b);r0=(r0+1)&0xffffff;{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x0=t2;y1=t3;}
{int t1=lim(a);u32 t2=r6;r6=(r6+n6)&0xffffff;a=-((i64)x0*y1<<9);fv=0;fz=fe=a;X[toy(t2)]=t1;} E2a8af:if(--lc2a8af>0)goto L2a8b1;
L2a8b3:;
{int t1=lim(a);X[toy(r6)]=t1;}
SPILL;return;
L2a8b6:;{int t1=sx(n5);a=-((i64)x0*y1<<9);fv=0;fz=fe=a;x1=t1;}
{{i64 s=a;int n=(x1&63);fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
lc2a8b8=sx(n1)&0xffffff;if(!lc2a8b8)goto L2a8bd;
L2a8ba:;{u32 t1=r0;int t2=X[atx(t1)];int t3=lim(b);r0=(r0+1)&0xffffff;{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x0=t2;y1=t3;}
{int t1=lim(a);u32 t2=r6;r6=(r6+n6)&0xffffff;a=-((i64)x0*y1<<9);fv=0;fz=fe=a;X[toy(t2)]=t1;}
{{i64 s=a;int n=(x1&63);fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;} E2a8b8:if(--lc2a8b8>0)goto L2a8ba;
L2a8bd:;
{int t1=lim(a);X[toy(r6)]=t1;}
SPILL;return;
L2a8c0:;{n1=(2)&0xffffff;}
{int t1=sx(r0);r1=(t1)&0xffffff;}
{int t1=X[0x28adf];n6=(t1)&0xffffff;}
{int t1=sx(n1);n0=(t1)&0xffffff;}
{int t1=sx(n6);n4=(t1)&0xffffff;}
{int t1=sx(n5);a=(i64)(t1)<<32;}
{u32 t1=r1;int t2=X[atx(t1)];int t3=lim(b);r1=(r1+n1)&0xffffff;fz=fe=a;fv=0;x0=t2;y1=t3;}
if(fz!=0)goto L2a8d3;
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;a=-((i64)x0*y1<<9);fv=0;fz=fe=a;x0=t2;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+n0)&0xffffff;x0=t2;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+n1)&0xffffff;b=-((i64)x0*y1<<9);fv=0;fz=fe=b;x0=t2;}
lc2a8cc=sx(n2)&0xffffff;if(!lc2a8cc)goto L2a8d0;
L2a8ce:;{u32 t1=r0;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r6;r0=(r0+n0)&0xffffff;r6=(r6+n6)&0xffffff;a=-((i64)x0*y1<<9);fv=0;fz=fe=a;x0=t2;X[toy(t4)]=t3;}
{u32 t1=r1;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r4;r1=(r1+n1)&0xffffff;r4=(r4+n4)&0xffffff;b=-((i64)x0*y1<<9);fv=0;fz=fe=b;x0=t2;X[toy(t4)]=t3;} E2a8cc:if(--lc2a8cc>0)goto L2a8ce;
L2a8d0:;{int t1=lim(a);X[toy(r6)]=t1;}
{int t1=lim(b);X[toy(r4)]=t1;}
SPILL;return;
L2a8d3:;{int t1=sx(n5);x1=t1;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;a=-((i64)x0*y1<<9);fv=0;fz=fe=a;x0=t2;}
{{i64 s=a;int n=(x1&63);fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+n0)&0xffffff;x0=t2;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+n1)&0xffffff;b=-((i64)x0*y1<<9);fv=0;fz=fe=b;x0=t2;}
{{i64 s=b;int n=(x1&63);fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
lc2a8d9=sx(n2)&0xffffff;if(!lc2a8d9)goto L2a8df;
L2a8db:;{u32 t1=r0;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r6;r0=(r0+n0)&0xffffff;r6=(r6+n6)&0xffffff;a=-((i64)x0*y1<<9);fv=0;fz=fe=a;x0=t2;X[toy(t4)]=t3;}
{{i64 s=a;int n=(x1&63);fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{u32 t1=r1;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r4;r1=(r1+n1)&0xffffff;r4=(r4+n4)&0xffffff;b=-((i64)x0*y1<<9);fv=0;fz=fe=b;x0=t2;X[toy(t4)]=t3;}
{{i64 s=b;int n=(x1&63);fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;} E2a8d9:if(--lc2a8d9>0)goto L2a8db;
L2a8df:;{int t1=lim(a);X[toy(r6)]=t1;}
{int t1=lim(b);X[toy(r4)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r6=r6;S.n0=n0;S.n1=n1;S.n2=n2;S.n4=n4;S.n5=n5;S.n6=n6;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r6=S.r6;n0=S.n0;n1=S.n1;n2=S.n2;n4=S.n4;n5=S.n5;n6=S.n6;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a83c_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r6=S.r6;u32 n0=S.n0;u32 n1=S.n1;u32 n2=S.n2;u32 n4=S.n4;u32 n5=S.n5;u32 n6=S.n6;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc2a85c=0;int lc2a869=0;int lc2a87f=0;int lc2a88f=0;int lc2a8af=0;int lc2a8b8=0;int lc2a8cc=0;int lc2a8d9=0;
{u32 t1=r1;{u32&r=t1;r=(r+0x0)&0xffffff;}int t2=X[aty(t1)];r5=(t2)&0xffffff;}
{u32 t1=r1;{u32&r=t1;r=(r+0x3)&0xffffff;}int t2=X[aty(t1)];n5=(t2)&0xffffff;}
{n1=(127)&0xffffff;}
{n2=(63)&0xffffff;}
{S.ret=0x2a843;SPILL;S.call(r5,2);if(S.skip){S.skip=0;return;}FILL;}
{u32 t1=r1;{u32&r=t1;r=(r+0x4)&0xffffff;}int t2=X[aty(t1)];b=(i64)(t2)<<32;}
{int t1=X[atx(r2)];fz=fe=b;fv=0;x0=t1;}
{u32 t1=r1;{u32&r=t1;r=(r+0x2)&0xffffff;}int t2=X[aty(t1)];r2=(t2)&0xffffff;}
if(fz==0)goto L2a89a;
{int t1=X[atx(r2)];y0=t1;}
{a=((i64)y0*x0<<9);fv=0;fz=fe=a;a=rnd(a,0);fz=fe=a;x0=7;}
{u32 t1=r1;{u32&r=t1;r=(r+0x5)&0xffffff;}int t2=X[aty(t1)];b=(i64)(t2)<<32;}
{int t1=X[aty(r3)];fz=fe=b;fv=0;b=(i64)(t1)<<32;}
if(fz==0){b=a;}
{int t1=lim(a);fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a;X[toy(r3)]=t1;}
{fv=b==INT64_MIN;b=(i64)(0-(u64)b);fz=fe=b;}
if((fe>>55)!=(fe>>63)){b=a;}
{u32 t1=r4;int t2=X[aty(t1)];r4=(r4+n4)&0xffffff;{u64 q=b;fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x1=t2;}
if(fz==0)goto L2a872;
{{i64 s=a;int n=(x0&63);fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=lim(b);r0=(r0+1)&0xffffff;{u64 q=a;b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x0=t2;y1=t3;}
{int t1=lim(a);y0=t1;}
{int t1=sx(n5);a=(i64)(t1)<<32;}
{int t1=x1;fz=fe=a;fv=0;a=(i64)(t1)<<32;}
if(fz!=0)goto L2a864;
{u32 t1=r4;int t2=X[aty(t1)];r4=(r4+n4)&0xffffff;fv=__builtin_sub_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;x1=t2;}
lc2a85c=sx(n1)&0xffffff;if(!lc2a85c)goto L2a861;
L2a85e:;{u32 t1=r0;int t2=X[atx(t1)];int t3=lim(b);r0=(r0+1)&0xffffff;{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x0=t2;y1=t3;}
{int t1=lim(a);u32 t2=r6;r6=agu(r6,sx(n6),m6);a=((i64)x1<<32);X[toy(t2)]=t1;}
{u32 t1=r4;int t2=X[aty(t1)];r4=(r4+n4)&0xffffff;fv=__builtin_sub_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;x1=t2;} E2a85c:if(--lc2a85c>0)goto L2a85e;
L2a861:;
{int t1=lim(a);X[toy(r6)]=t1;}
SPILL;return;
L2a864:;{a=-((i64)x0*y1<<9);fv=0;fz=fe=a;r1=(15)&0xffffff;}
{int t1=sx(n5);y1=t1;}
{int t1=y1;Y[0xf]=t1;}
{{i64 s=a;int n=(y1&63);fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{u32 t1=r4;int t2=X[aty(t1)];r4=(r4+n4)&0xffffff;{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x1=t2;}
lc2a869=sx(n1)&0xffffff;if(!lc2a869)goto L2a86f;
L2a86b:;{u32 t1=r0;int t2=X[atx(t1)];int t3=lim(b);r0=(r0+1)&0xffffff;{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x0=t2;y1=t3;}
{int t1=lim(a);u32 t2=r6;int t3=X[aty(r1)];r6=agu(r6,sx(n6),m6);a=-((i64)x0*y1<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y1=t3;}
{{i64 s=a;int n=(y1&63);fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{u32 t1=r4;int t2=X[aty(t1)];r4=(r4+n4)&0xffffff;{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x1=t2;} E2a869:if(--lc2a869>0)goto L2a86b;
L2a86f:;
{int t1=lim(a);X[toy(r6)]=t1;}
SPILL;return;
L2a872:;{n1=(2)&0xffffff;}
{int t1=sx(r0);r1=(t1)&0xffffff;}
{int t1=X[0x28adf];n6=(t1)&0xffffff;}
{int t1=sx(n1);n0=(t1)&0xffffff;}
{int t1=sx(n6);n4=(t1)&0xffffff;}
{int t1=sx(n5);a=(i64)(t1)<<32;}
{u32 t1=r1;int t2=X[atx(t1)];int t3=lim(b);r1=(r1+n1)&0xffffff;fz=fe=a;fv=0;x0=t2;y1=t3;}
if(fz!=0)goto L2a888;
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r6)];r0=(r0+1)&0xffffff;a=-((i64)x0*y1<<9);fv=0;fz=fe=a;x0=t2;y0=t3;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+n0)&0xffffff;{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t2;}
{u32 t1=r1;int t2=X[atx(t1)];int t3=X[aty(r4)];r1=(r1+n1)&0xffffff;b=-((i64)x0*y1<<9);fv=0;fz=fe=b;x0=t2;y0=t3;}
{int t1=lim(a);u32 t2=r6;r6=agu(r6,sx(n6),m6);{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;X[toy(t2)]=t1;}
lc2a87f=sx(n2)&0xffffff;if(!lc2a87f)goto L2a885;
L2a881:;{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r6)];r0=(r0+n0)&0xffffff;a=-((i64)x0*y1<<9);fv=0;fz=fe=a;x0=t2;y0=t3;}
{int t1=lim(b);u32 t2=r4;r4=(r4+n4)&0xffffff;{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;X[toy(t2)]=t1;}
{u32 t1=r1;int t2=X[atx(t1)];int t3=X[aty(r4)];r1=(r1+n1)&0xffffff;b=-((i64)x0*y1<<9);fv=0;fz=fe=b;x0=t2;y0=t3;}
{int t1=lim(a);u32 t2=r6;r6=agu(r6,sx(n6),m6);{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;X[toy(t2)]=t1;} E2a87f:if(--lc2a87f>0)goto L2a881;
L2a885:;
{int t1=lim(b);X[toy(r4)]=t1;}
SPILL;return;
L2a888:;{int t1=sx(n5);x1=t1;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r6)];r0=(r0+1)&0xffffff;a=-((i64)x0*y1<<9);fv=0;fz=fe=a;x0=t2;y0=t3;}
{{i64 s=a;int n=(x1&63);fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+n0)&0xffffff;{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t2;}
{u32 t1=r1;int t2=X[atx(t1)];int t3=X[aty(r4)];r1=(r1+n1)&0xffffff;b=-((i64)x0*y1<<9);fv=0;fz=fe=b;x0=t2;y0=t3;}
{{i64 s=b;int n=(x1&63);fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{int t1=lim(a);u32 t2=r6;r6=agu(r6,sx(n6),m6);{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;X[toy(t2)]=t1;}
lc2a88f=sx(n2)&0xffffff;if(!lc2a88f)goto L2a897;
L2a891:;{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r6)];r0=(r0+n0)&0xffffff;a=-((i64)x0*y1<<9);fv=0;fz=fe=a;x0=t2;y0=t3;}
{{i64 s=a;int n=(x1&63);fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{int t1=lim(b);u32 t2=r4;r4=(r4+n4)&0xffffff;{u64 q=((i64)y0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;X[toy(t2)]=t1;}
{u32 t1=r1;int t2=X[atx(t1)];int t3=X[aty(r4)];r1=(r1+n1)&0xffffff;b=-((i64)x0*y1<<9);fv=0;fz=fe=b;x0=t2;y0=t3;}
{{i64 s=b;int n=(x1&63);fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{int t1=lim(a);u32 t2=r6;r6=agu(r6,sx(n6),m6);{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;X[toy(t2)]=t1;} E2a88f:if(--lc2a88f>0)goto L2a891;
L2a897:;
{int t1=lim(b);X[toy(r4)]=t1;}
SPILL;return;
L2a89a:;{int t1=X[atx(r2)];y0=t1;}
{a=((i64)y0*x0<<9);fv=0;fz=fe=a;a=rnd(a,0);fz=fe=a;x0=7;}
{int t1=x0;u32 t2=r1;{u32&r=t2;r=(r+0x4)&0xffffff;}X[toy(t2)]=t1;}
{u32 t1=r1;{u32&r=t1;r=(r+0x5)&0xffffff;}int t2=X[aty(t1)];b=(i64)(t2)<<32;}
{int t1=X[aty(r3)];fz=fe=b;fv=0;b=(i64)(t1)<<32;}
if(fz==0){b=a;}
{int t1=lim(a);fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a;X[toy(r3)]=t1;}
{fv=b==INT64_MIN;b=(i64)(0-(u64)b);fz=fe=b;}
if((fe>>55)!=(fe>>63)){b=a;}
{r4=(r4+n4)&0xffffff;{u64 q=b;fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
if(fz==0)goto L2a8c0;
{{i64 s=a;int n=(x0&63);fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=lim(b);r0=(r0+1)&0xffffff;{u64 q=a;b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x0=t2;y1=t3;}
{int t1=lim(a);y0=t1;}
{int t1=sx(n5);a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;}
if(fz!=0)goto L2a8b6;
{a=-((i64)x0*y1<<9);fv=0;fz=fe=a;}
lc2a8af=sx(n1)&0xffffff;if(!lc2a8af)goto L2a8b3;
L2a8b1:;{u32 t1=r0;int t2=X[atx(t1)];int t3=lim(b);r0=(r0+1)&0xffffff;{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x0=t2;y1=t3;}
{int t1=lim(a);u32 t2=r6;r6=agu(r6,sx(n6),m6);a=-((i64)x0*y1<<9);fv=0;fz=fe=a;X[toy(t2)]=t1;} E2a8af:if(--lc2a8af>0)goto L2a8b1;
L2a8b3:;
{int t1=lim(a);X[toy(r6)]=t1;}
SPILL;return;
L2a8b6:;{int t1=sx(n5);a=-((i64)x0*y1<<9);fv=0;fz=fe=a;x1=t1;}
{{i64 s=a;int n=(x1&63);fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
lc2a8b8=sx(n1)&0xffffff;if(!lc2a8b8)goto L2a8bd;
L2a8ba:;{u32 t1=r0;int t2=X[atx(t1)];int t3=lim(b);r0=(r0+1)&0xffffff;{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x0=t2;y1=t3;}
{int t1=lim(a);u32 t2=r6;r6=agu(r6,sx(n6),m6);a=-((i64)x0*y1<<9);fv=0;fz=fe=a;X[toy(t2)]=t1;}
{{i64 s=a;int n=(x1&63);fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;} E2a8b8:if(--lc2a8b8>0)goto L2a8ba;
L2a8bd:;
{int t1=lim(a);X[toy(r6)]=t1;}
SPILL;return;
L2a8c0:;{n1=(2)&0xffffff;}
{int t1=sx(r0);r1=(t1)&0xffffff;}
{int t1=X[0x28adf];n6=(t1)&0xffffff;}
{int t1=sx(n1);n0=(t1)&0xffffff;}
{int t1=sx(n6);n4=(t1)&0xffffff;}
{int t1=sx(n5);a=(i64)(t1)<<32;}
{u32 t1=r1;int t2=X[atx(t1)];int t3=lim(b);r1=(r1+n1)&0xffffff;fz=fe=a;fv=0;x0=t2;y1=t3;}
if(fz!=0)goto L2a8d3;
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;a=-((i64)x0*y1<<9);fv=0;fz=fe=a;x0=t2;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+n0)&0xffffff;x0=t2;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+n1)&0xffffff;b=-((i64)x0*y1<<9);fv=0;fz=fe=b;x0=t2;}
lc2a8cc=sx(n2)&0xffffff;if(!lc2a8cc)goto L2a8d0;
L2a8ce:;{u32 t1=r0;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r6;r0=(r0+n0)&0xffffff;r6=agu(r6,sx(n6),m6);a=-((i64)x0*y1<<9);fv=0;fz=fe=a;x0=t2;X[toy(t4)]=t3;}
{u32 t1=r1;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r4;r1=(r1+n1)&0xffffff;r4=(r4+n4)&0xffffff;b=-((i64)x0*y1<<9);fv=0;fz=fe=b;x0=t2;X[toy(t4)]=t3;} E2a8cc:if(--lc2a8cc>0)goto L2a8ce;
L2a8d0:;{int t1=lim(a);X[toy(r6)]=t1;}
{int t1=lim(b);X[toy(r4)]=t1;}
SPILL;return;
L2a8d3:;{int t1=sx(n5);x1=t1;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;a=-((i64)x0*y1<<9);fv=0;fz=fe=a;x0=t2;}
{{i64 s=a;int n=(x1&63);fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+n0)&0xffffff;x0=t2;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+n1)&0xffffff;b=-((i64)x0*y1<<9);fv=0;fz=fe=b;x0=t2;}
{{i64 s=b;int n=(x1&63);fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
lc2a8d9=sx(n2)&0xffffff;if(!lc2a8d9)goto L2a8df;
L2a8db:;{u32 t1=r0;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r6;r0=(r0+n0)&0xffffff;r6=agu(r6,sx(n6),m6);a=-((i64)x0*y1<<9);fv=0;fz=fe=a;x0=t2;X[toy(t4)]=t3;}
{{i64 s=a;int n=(x1&63);fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{u32 t1=r1;int t2=X[atx(t1)];int t3=lim(b);u32 t4=r4;r1=(r1+n1)&0xffffff;r4=(r4+n4)&0xffffff;b=-((i64)x0*y1<<9);fv=0;fz=fe=b;x0=t2;X[toy(t4)]=t3;}
{{i64 s=b;int n=(x1&63);fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;} E2a8d9:if(--lc2a8d9>0)goto L2a8db;
L2a8df:;{int t1=lim(a);X[toy(r6)]=t1;}
{int t1=lim(b);X[toy(r4)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r6=r6;S.n0=n0;S.n1=n1;S.n2=n2;S.n4=n4;S.n5=n5;S.n6=n6;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r6=S.r6;n0=S.n0;n1=S.n1;n2=S.n2;n4=S.n4;n5=S.n5;n6=S.n6;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a8e2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r6=S.r6;u32 n0=S.n0;u32 n1=S.n1;u32 n2=S.n2;u32 n4=S.n4;u32 n5=S.n5;u32 n6=S.n6;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc2a902=0;int lc2a90f=0;int lc2a925=0;int lc2a935=0;int lc2a955=0;int lc2a95e=0;int lc2a972=0;int lc2a97f=0;
{u32 t1=r1;{u32&r=t1;r=(r+0x0)&0xffffff;}int t2=X[aty(t1)];r5=(t2)&0xffffff;}
{u32 t1=r1;{u32&r=t1;r=(r+0x3)&0xffffff;}int t2=X[aty(t1)];n5=(t2)&0xffffff;}
{n1=(127)&0xffffff;}
{n2=(63)&0xffffff;}
{S.ret=0x2a8e9;SPILL;S.call(r5,0);if(S.skip){S.skip=0;return;}FILL;}
{u32 t1=r1;{u32&r=t1;r=(r+0x4)&0xffffff;}int t2=X[aty(t1)];b=(i64)(t2)<<32;}
{int t1=X[atx(r2)];fz=fe=b;fv=0;x0=t1;}
{u32 t1=r1;{u32&r=t1;r=(r+0x2)&0xffffff;}int t2=X[aty(t1)];r2=(t2)&0xffffff;}
if(fz==0)goto L2a940;
{int t1=X[atx(r2)];y0=t1;}
{a=((i64)y0*x0<<9);fv=0;fz=fe=a;a=rnd(a,0);fz=fe=a;y0=7;}
{u32 t1=r1;{u32&r=t1;r=(r+0x5)&0xffffff;}int t2=X[aty(t1)];b=(i64)(t2)<<32;}
{int t1=X[aty(r3)];fz=fe=b;fv=0;b=(i64)(t1)<<32;}
if(fz==0){b=a;}
{int t1=lim(a);fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a;X[toy(r3)]=t1;}
{fv=b==INT64_MIN;b=(i64)(0-(u64)b);fz=fe=b;}
if((fe>>55)!=(fe>>63)){b=a;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+n4)&0xffffff;{u64 q=b;fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;y1=t2;}
if(fz==0)goto L2a918;
{{i64 s=a;int n=(y0&63);fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{int t1=lim(b);u32 t2=r0;int t3=X[aty(t2)];r0=(r0+1)&0xffffff;{u64 q=a;b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x1=t1;y0=t3;}
{int t1=lim(a);x0=t1;}
{int t1=sx(n5);a=(i64)(t1)<<32;}
{int t1=y1;fz=fe=a;fv=0;a=(i64)(t1)<<32;}
if(fz!=0)goto L2a90a;
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+n4)&0xffffff;fv=__builtin_sub_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;y1=t2;}
lc2a902=sx(n1)&0xffffff;if(!lc2a902)goto L2a907;
L2a904:;{int t1=lim(b);u32 t2=r0;int t3=X[aty(t2)];r0=(r0+1)&0xffffff;{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x1=t1;y0=t3;}
{int t1=lim(a);u32 t2=r6;r6=(r6+n6)&0xffffff;a=((i64)y1<<32);X[tox(t2)]=t1;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+n4)&0xffffff;fv=__builtin_sub_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;y1=t2;} E2a902:if(--lc2a902>0)goto L2a904;
L2a907:;
{int t1=lim(a);X[tox(r6)]=t1;}
SPILL;return;
L2a90a:;{a=-((i64)x1*y0<<9);fv=0;fz=fe=a;r1=(15)&0xffffff;}
{int t1=sx(n5);x1=t1;}
{int t1=x1;X[0xf]=t1;}
{{i64 s=a;int n=(x1&63);fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+n4)&0xffffff;{u64 q=((i64)y1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;y1=t2;}
lc2a90f=sx(n1)&0xffffff;if(!lc2a90f)goto L2a915;
L2a911:;{int t1=lim(b);u32 t2=r0;int t3=X[aty(t2)];r0=(r0+1)&0xffffff;{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x1=t1;y0=t3;}
{int t1=X[atx(r1)];int t2=lim(a);u32 t3=r6;r6=(r6+n6)&0xffffff;a=-((i64)x1*y0<<9);fv=0;fz=fe=a;x1=t1;X[toy(t3)]=t2;}
{{i64 s=a;int n=(x1&63);fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+n4)&0xffffff;{u64 q=((i64)y1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;y1=t2;} E2a90f:if(--lc2a90f>0)goto L2a911;
L2a915:;
{int t1=lim(a);X[tox(r6)]=t1;}
SPILL;return;
L2a918:;{n1=(2)&0xffffff;}
{int t1=sx(r0);r1=(t1)&0xffffff;}
{int t1=X[0x28adf];n6=(t1)&0xffffff;}
{int t1=sx(n1);n0=(t1)&0xffffff;}
{int t1=sx(n6);n4=(t1)&0xffffff;}
{int t1=sx(n5);a=(i64)(t1)<<32;}
{int t1=lim(b);u32 t2=r1;int t3=X[aty(t2)];r1=(r1+n1)&0xffffff;fz=fe=a;fv=0;x1=t1;y0=t3;}
if(fz!=0)goto L2a92e;
{int t1=X[atx(r6)];u32 t2=r0;int t3=X[aty(t2)];r0=(r0+1)&0xffffff;a=-((i64)x1*y0<<9);fv=0;fz=fe=a;x0=t1;y0=t3;}
{u32 t1=r0;int t2=X[aty(t1)];r0=(r0+n0)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;y0=t2;}
{int t1=X[atx(r4)];u32 t2=r1;int t3=X[aty(t2)];r1=(r1+n1)&0xffffff;b=-((i64)x1*y0<<9);fv=0;fz=fe=b;x0=t1;y0=t3;}
{int t1=lim(a);u32 t2=r6;r6=(r6+n6)&0xffffff;{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;X[tox(t2)]=t1;}
lc2a925=sx(n2)&0xffffff;if(!lc2a925)goto L2a92b;
L2a927:;{int t1=X[atx(r6)];u32 t2=r0;int t3=X[aty(t2)];r0=(r0+n0)&0xffffff;a=-((i64)x1*y0<<9);fv=0;fz=fe=a;x0=t1;y0=t3;}
{int t1=lim(b);u32 t2=r4;r4=(r4+n4)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;X[tox(t2)]=t1;}
{int t1=X[atx(r4)];u32 t2=r1;int t3=X[aty(t2)];r1=(r1+n1)&0xffffff;b=-((i64)x1*y0<<9);fv=0;fz=fe=b;x0=t1;y0=t3;}
{int t1=lim(a);u32 t2=r6;r6=(r6+n6)&0xffffff;{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;X[tox(t2)]=t1;} E2a925:if(--lc2a925>0)goto L2a927;
L2a92b:;
{int t1=lim(b);X[tox(r4)]=t1;}
SPILL;return;
L2a92e:;{int t1=sx(n5);y1=t1;}
{int t1=X[atx(r6)];u32 t2=r0;int t3=X[aty(t2)];r0=(r0+1)&0xffffff;a=-((i64)x1*y0<<9);fv=0;fz=fe=a;x0=t1;y0=t3;}
{{i64 s=a;int n=(y1&63);fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{u32 t1=r0;int t2=X[aty(t1)];r0=(r0+n0)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;y0=t2;}
{int t1=X[atx(r4)];u32 t2=r1;int t3=X[aty(t2)];r1=(r1+n1)&0xffffff;b=-((i64)x1*y0<<9);fv=0;fz=fe=b;x0=t1;y0=t3;}
{{i64 s=b;int n=(y1&63);fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{int t1=lim(a);u32 t2=r6;r6=(r6+n6)&0xffffff;{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;X[tox(t2)]=t1;}
lc2a935=sx(n2)&0xffffff;if(!lc2a935)goto L2a93d;
L2a937:;{int t1=X[atx(r6)];u32 t2=r0;int t3=X[aty(t2)];r0=(r0+n0)&0xffffff;a=-((i64)x1*y0<<9);fv=0;fz=fe=a;x0=t1;y0=t3;}
{{i64 s=a;int n=(y1&63);fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{int t1=lim(b);u32 t2=r4;r4=(r4+n4)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;X[tox(t2)]=t1;}
{int t1=X[atx(r4)];u32 t2=r1;int t3=X[aty(t2)];r1=(r1+n1)&0xffffff;b=-((i64)x1*y0<<9);fv=0;fz=fe=b;x0=t1;y0=t3;}
{{i64 s=b;int n=(y1&63);fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{int t1=lim(a);u32 t2=r6;r6=(r6+n6)&0xffffff;{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;X[tox(t2)]=t1;} E2a935:if(--lc2a935>0)goto L2a937;
L2a93d:;
{int t1=lim(b);X[tox(r4)]=t1;}
SPILL;return;
L2a940:;{int t1=X[atx(r2)];y0=t1;}
{a=((i64)y0*x0<<9);fv=0;fz=fe=a;a=rnd(a,0);fz=fe=a;y0=7;}
{int t1=y0;u32 t2=r1;{u32&r=t2;r=(r+0x4)&0xffffff;}X[toy(t2)]=t1;}
{u32 t1=r1;{u32&r=t1;r=(r+0x5)&0xffffff;}int t2=X[aty(t1)];b=(i64)(t2)<<32;}
{int t1=X[aty(r3)];fz=fe=b;fv=0;b=(i64)(t1)<<32;}
if(fz==0){b=a;}
{int t1=lim(a);fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a;X[toy(r3)]=t1;}
{fv=b==INT64_MIN;b=(i64)(0-(u64)b);fz=fe=b;}
if((fe>>55)!=(fe>>63)){b=a;}
{r4=(r4+n4)&0xffffff;{u64 q=b;fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
if(fz==0)goto L2a966;
{{i64 s=a;int n=(y0&63);fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{int t1=lim(b);u32 t2=r0;int t3=X[aty(t2)];r0=(r0+1)&0xffffff;{u64 q=a;b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x1=t1;y0=t3;}
{int t1=lim(a);x0=t1;}
{int t1=sx(n5);a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;}
if(fz!=0)goto L2a95c;
{a=-((i64)x1*y0<<9);fv=0;fz=fe=a;}
lc2a955=sx(n1)&0xffffff;if(!lc2a955)goto L2a959;
L2a957:;{int t1=lim(b);u32 t2=r0;int t3=X[aty(t2)];r0=(r0+1)&0xffffff;{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x1=t1;y0=t3;}
{int t1=lim(a);u32 t2=r6;r6=(r6+n6)&0xffffff;a=-((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;} E2a955:if(--lc2a955>0)goto L2a957;
L2a959:;
{int t1=lim(a);X[tox(r6)]=t1;}
SPILL;return;
L2a95c:;{int t1=sx(n5);a=-((i64)x1*y0<<9);fv=0;fz=fe=a;y1=t1;}
{{i64 s=a;int n=(y1&63);fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
lc2a95e=sx(n1)&0xffffff;if(!lc2a95e)goto L2a963;
L2a960:;{int t1=lim(b);u32 t2=r0;int t3=X[aty(t2)];r0=(r0+1)&0xffffff;{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x1=t1;y0=t3;}
{int t1=lim(a);u32 t2=r6;r6=(r6+n6)&0xffffff;a=-((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;}
{{i64 s=a;int n=(y1&63);fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;} E2a95e:if(--lc2a95e>0)goto L2a960;
L2a963:;
{int t1=lim(a);X[tox(r6)]=t1;}
SPILL;return;
L2a966:;{n1=(2)&0xffffff;}
{int t1=sx(r0);r1=(t1)&0xffffff;}
{int t1=X[0x28adf];n6=(t1)&0xffffff;}
{int t1=sx(n1);n0=(t1)&0xffffff;}
{int t1=sx(n6);n4=(t1)&0xffffff;}
{int t1=sx(n5);a=(i64)(t1)<<32;}
{int t1=lim(b);u32 t2=r1;int t3=X[aty(t2)];r1=(r1+n1)&0xffffff;fz=fe=a;fv=0;x1=t1;y0=t3;}
if(fz!=0)goto L2a979;
{u32 t1=r0;int t2=X[aty(t1)];r0=(r0+1)&0xffffff;a=-((i64)x1*y0<<9);fv=0;fz=fe=a;y0=t2;}
{u32 t1=r0;int t2=X[aty(t1)];r0=(r0+n0)&0xffffff;y0=t2;}
{u32 t1=r1;int t2=X[aty(t1)];r1=(r1+n1)&0xffffff;b=-((i64)x1*y0<<9);fv=0;fz=fe=b;y0=t2;}
lc2a972=sx(n2)&0xffffff;if(!lc2a972)goto L2a976;
L2a974:;{int t1=lim(a);u32 t2=r6;u32 t3=r0;int t4=X[aty(t3)];r6=(r6+n6)&0xffffff;r0=(r0+n0)&0xffffff;a=-((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(b);u32 t2=r4;u32 t3=r1;int t4=X[aty(t3)];r4=(r4+n4)&0xffffff;r1=(r1+n1)&0xffffff;b=-((i64)x1*y0<<9);fv=0;fz=fe=b;X[tox(t2)]=t1;y0=t4;} E2a972:if(--lc2a972>0)goto L2a974;
L2a976:;{int t1=lim(a);X[tox(r6)]=t1;}
{int t1=lim(b);X[tox(r4)]=t1;}
SPILL;return;
L2a979:;{int t1=sx(n5);y1=t1;}
{u32 t1=r0;int t2=X[aty(t1)];r0=(r0+1)&0xffffff;a=-((i64)x1*y0<<9);fv=0;fz=fe=a;y0=t2;}
{{i64 s=a;int n=(y1&63);fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{u32 t1=r0;int t2=X[aty(t1)];r0=(r0+n0)&0xffffff;y0=t2;}
{u32 t1=r1;int t2=X[aty(t1)];r1=(r1+n1)&0xffffff;b=-((i64)x1*y0<<9);fv=0;fz=fe=b;y0=t2;}
{{i64 s=b;int n=(y1&63);fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
lc2a97f=sx(n2)&0xffffff;if(!lc2a97f)goto L2a985;
L2a981:;{int t1=lim(a);u32 t2=r6;u32 t3=r0;int t4=X[aty(t3)];r6=(r6+n6)&0xffffff;r0=(r0+n0)&0xffffff;a=-((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
{{i64 s=a;int n=(y1&63);fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{int t1=lim(b);u32 t2=r4;u32 t3=r1;int t4=X[aty(t3)];r4=(r4+n4)&0xffffff;r1=(r1+n1)&0xffffff;b=-((i64)x1*y0<<9);fv=0;fz=fe=b;X[tox(t2)]=t1;y0=t4;}
{{i64 s=b;int n=(y1&63);fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;} E2a97f:if(--lc2a97f>0)goto L2a981;
L2a985:;{int t1=lim(a);X[tox(r6)]=t1;}
{int t1=lim(b);X[tox(r4)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r3=r3;S.r4=r4;S.r5=r5;S.r6=r6;S.n0=n0;S.n1=n1;S.n2=n2;S.n4=n4;S.n5=n5;S.n6=n6;S.m0=m0;S.m1=m1;S.m2=m2;S.m3=m3;S.m4=m4;S.m5=m5;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r3=S.r3;r4=S.r4;r5=S.r5;r6=S.r6;n0=S.n0;n1=S.n1;n2=S.n2;n4=S.n4;n5=S.n5;n6=S.n6;m0=S.m0;m1=S.m1;m2=S.m2;m3=S.m3;m4=S.m4;m5=S.m5;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a8e2_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r3=S.r3;u32 r4=S.r4;u32 r5=S.r5;u32 r6=S.r6;u32 n0=S.n0;u32 n1=S.n1;u32 n2=S.n2;u32 n4=S.n4;u32 n5=S.n5;u32 n6=S.n6;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m3=S.m3;u32 m4=S.m4;u32 m5=S.m5;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc2a902=0;int lc2a90f=0;int lc2a925=0;int lc2a935=0;int lc2a955=0;int lc2a95e=0;int lc2a972=0;int lc2a97f=0;
{u32 t1=r1;{u32&r=t1;r=(r+0x0)&0xffffff;}int t2=X[aty(t1)];r5=(t2)&0xffffff;}
{u32 t1=r1;{u32&r=t1;r=(r+0x3)&0xffffff;}int t2=X[aty(t1)];n5=(t2)&0xffffff;}
{n1=(127)&0xffffff;}
{n2=(63)&0xffffff;}
{S.ret=0x2a8e9;SPILL;S.call(r5,2);if(S.skip){S.skip=0;return;}FILL;}
{u32 t1=r1;{u32&r=t1;r=(r+0x4)&0xffffff;}int t2=X[aty(t1)];b=(i64)(t2)<<32;}
{int t1=X[atx(r2)];fz=fe=b;fv=0;x0=t1;}
{u32 t1=r1;{u32&r=t1;r=(r+0x2)&0xffffff;}int t2=X[aty(t1)];r2=(t2)&0xffffff;}
if(fz==0)goto L2a940;
{int t1=X[atx(r2)];y0=t1;}
{a=((i64)y0*x0<<9);fv=0;fz=fe=a;a=rnd(a,0);fz=fe=a;y0=7;}
{u32 t1=r1;{u32&r=t1;r=(r+0x5)&0xffffff;}int t2=X[aty(t1)];b=(i64)(t2)<<32;}
{int t1=X[aty(r3)];fz=fe=b;fv=0;b=(i64)(t1)<<32;}
if(fz==0){b=a;}
{int t1=lim(a);fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a;X[toy(r3)]=t1;}
{fv=b==INT64_MIN;b=(i64)(0-(u64)b);fz=fe=b;}
if((fe>>55)!=(fe>>63)){b=a;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+n4)&0xffffff;{u64 q=b;fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;y1=t2;}
if(fz==0)goto L2a918;
{{i64 s=a;int n=(y0&63);fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{int t1=lim(b);u32 t2=r0;int t3=X[aty(t2)];r0=(r0+1)&0xffffff;{u64 q=a;b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x1=t1;y0=t3;}
{int t1=lim(a);x0=t1;}
{int t1=sx(n5);a=(i64)(t1)<<32;}
{int t1=y1;fz=fe=a;fv=0;a=(i64)(t1)<<32;}
if(fz!=0)goto L2a90a;
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+n4)&0xffffff;fv=__builtin_sub_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;y1=t2;}
lc2a902=sx(n1)&0xffffff;if(!lc2a902)goto L2a907;
L2a904:;{int t1=lim(b);u32 t2=r0;int t3=X[aty(t2)];r0=(r0+1)&0xffffff;{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x1=t1;y0=t3;}
{int t1=lim(a);u32 t2=r6;r6=agu(r6,sx(n6),m6);a=((i64)y1<<32);X[tox(t2)]=t1;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+n4)&0xffffff;fv=__builtin_sub_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;y1=t2;} E2a902:if(--lc2a902>0)goto L2a904;
L2a907:;
{int t1=lim(a);X[tox(r6)]=t1;}
SPILL;return;
L2a90a:;{a=-((i64)x1*y0<<9);fv=0;fz=fe=a;r1=(15)&0xffffff;}
{int t1=sx(n5);x1=t1;}
{int t1=x1;X[0xf]=t1;}
{{i64 s=a;int n=(x1&63);fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+n4)&0xffffff;{u64 q=((i64)y1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;y1=t2;}
lc2a90f=sx(n1)&0xffffff;if(!lc2a90f)goto L2a915;
L2a911:;{int t1=lim(b);u32 t2=r0;int t3=X[aty(t2)];r0=(r0+1)&0xffffff;{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x1=t1;y0=t3;}
{int t1=X[atx(r1)];int t2=lim(a);u32 t3=r6;r6=agu(r6,sx(n6),m6);a=-((i64)x1*y0<<9);fv=0;fz=fe=a;x1=t1;X[toy(t3)]=t2;}
{{i64 s=a;int n=(x1&63);fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{u32 t1=r4;int t2=X[atx(t1)];r4=(r4+n4)&0xffffff;{u64 q=((i64)y1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;y1=t2;} E2a90f:if(--lc2a90f>0)goto L2a911;
L2a915:;
{int t1=lim(a);X[tox(r6)]=t1;}
SPILL;return;
L2a918:;{n1=(2)&0xffffff;}
{int t1=sx(r0);r1=(t1)&0xffffff;}
{int t1=X[0x28adf];n6=(t1)&0xffffff;}
{int t1=sx(n1);n0=(t1)&0xffffff;}
{int t1=sx(n6);n4=(t1)&0xffffff;}
{int t1=sx(n5);a=(i64)(t1)<<32;}
{int t1=lim(b);u32 t2=r1;int t3=X[aty(t2)];r1=(r1+n1)&0xffffff;fz=fe=a;fv=0;x1=t1;y0=t3;}
if(fz!=0)goto L2a92e;
{int t1=X[atx(r6)];u32 t2=r0;int t3=X[aty(t2)];r0=(r0+1)&0xffffff;a=-((i64)x1*y0<<9);fv=0;fz=fe=a;x0=t1;y0=t3;}
{u32 t1=r0;int t2=X[aty(t1)];r0=(r0+n0)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;y0=t2;}
{int t1=X[atx(r4)];u32 t2=r1;int t3=X[aty(t2)];r1=(r1+n1)&0xffffff;b=-((i64)x1*y0<<9);fv=0;fz=fe=b;x0=t1;y0=t3;}
{int t1=lim(a);u32 t2=r6;r6=agu(r6,sx(n6),m6);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;X[tox(t2)]=t1;}
lc2a925=sx(n2)&0xffffff;if(!lc2a925)goto L2a92b;
L2a927:;{int t1=X[atx(r6)];u32 t2=r0;int t3=X[aty(t2)];r0=(r0+n0)&0xffffff;a=-((i64)x1*y0<<9);fv=0;fz=fe=a;x0=t1;y0=t3;}
{int t1=lim(b);u32 t2=r4;r4=(r4+n4)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;X[tox(t2)]=t1;}
{int t1=X[atx(r4)];u32 t2=r1;int t3=X[aty(t2)];r1=(r1+n1)&0xffffff;b=-((i64)x1*y0<<9);fv=0;fz=fe=b;x0=t1;y0=t3;}
{int t1=lim(a);u32 t2=r6;r6=agu(r6,sx(n6),m6);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;X[tox(t2)]=t1;} E2a925:if(--lc2a925>0)goto L2a927;
L2a92b:;
{int t1=lim(b);X[tox(r4)]=t1;}
SPILL;return;
L2a92e:;{int t1=sx(n5);y1=t1;}
{int t1=X[atx(r6)];u32 t2=r0;int t3=X[aty(t2)];r0=(r0+1)&0xffffff;a=-((i64)x1*y0<<9);fv=0;fz=fe=a;x0=t1;y0=t3;}
{{i64 s=a;int n=(y1&63);fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{u32 t1=r0;int t2=X[aty(t1)];r0=(r0+n0)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;y0=t2;}
{int t1=X[atx(r4)];u32 t2=r1;int t3=X[aty(t2)];r1=(r1+n1)&0xffffff;b=-((i64)x1*y0<<9);fv=0;fz=fe=b;x0=t1;y0=t3;}
{{i64 s=b;int n=(y1&63);fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{int t1=lim(a);u32 t2=r6;r6=agu(r6,sx(n6),m6);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;X[tox(t2)]=t1;}
lc2a935=sx(n2)&0xffffff;if(!lc2a935)goto L2a93d;
L2a937:;{int t1=X[atx(r6)];u32 t2=r0;int t3=X[aty(t2)];r0=(r0+n0)&0xffffff;a=-((i64)x1*y0<<9);fv=0;fz=fe=a;x0=t1;y0=t3;}
{{i64 s=a;int n=(y1&63);fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{int t1=lim(b);u32 t2=r4;r4=(r4+n4)&0xffffff;{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;X[tox(t2)]=t1;}
{int t1=X[atx(r4)];u32 t2=r1;int t3=X[aty(t2)];r1=(r1+n1)&0xffffff;b=-((i64)x1*y0<<9);fv=0;fz=fe=b;x0=t1;y0=t3;}
{{i64 s=b;int n=(y1&63);fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{int t1=lim(a);u32 t2=r6;r6=agu(r6,sx(n6),m6);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;X[tox(t2)]=t1;} E2a935:if(--lc2a935>0)goto L2a937;
L2a93d:;
{int t1=lim(b);X[tox(r4)]=t1;}
SPILL;return;
L2a940:;{int t1=X[atx(r2)];y0=t1;}
{a=((i64)y0*x0<<9);fv=0;fz=fe=a;a=rnd(a,0);fz=fe=a;y0=7;}
{int t1=y0;u32 t2=r1;{u32&r=t2;r=(r+0x4)&0xffffff;}X[toy(t2)]=t1;}
{u32 t1=r1;{u32&r=t1;r=(r+0x5)&0xffffff;}int t2=X[aty(t1)];b=(i64)(t2)<<32;}
{int t1=X[aty(r3)];fz=fe=b;fv=0;b=(i64)(t1)<<32;}
if(fz==0){b=a;}
{int t1=lim(a);fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a;X[toy(r3)]=t1;}
{fv=b==INT64_MIN;b=(i64)(0-(u64)b);fz=fe=b;}
if((fe>>55)!=(fe>>63)){b=a;}
{r4=(r4+n4)&0xffffff;{u64 q=b;fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
if(fz==0)goto L2a966;
{{i64 s=a;int n=(y0&63);fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{int t1=lim(b);u32 t2=r0;int t3=X[aty(t2)];r0=(r0+1)&0xffffff;{u64 q=a;b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x1=t1;y0=t3;}
{int t1=lim(a);x0=t1;}
{int t1=sx(n5);a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;}
if(fz!=0)goto L2a95c;
{a=-((i64)x1*y0<<9);fv=0;fz=fe=a;}
lc2a955=sx(n1)&0xffffff;if(!lc2a955)goto L2a959;
L2a957:;{int t1=lim(b);u32 t2=r0;int t3=X[aty(t2)];r0=(r0+1)&0xffffff;{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x1=t1;y0=t3;}
{int t1=lim(a);u32 t2=r6;r6=agu(r6,sx(n6),m6);a=-((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;} E2a955:if(--lc2a955>0)goto L2a957;
L2a959:;
{int t1=lim(a);X[tox(r6)]=t1;}
SPILL;return;
L2a95c:;{int t1=sx(n5);a=-((i64)x1*y0<<9);fv=0;fz=fe=a;y1=t1;}
{{i64 s=a;int n=(y1&63);fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
lc2a95e=sx(n1)&0xffffff;if(!lc2a95e)goto L2a963;
L2a960:;{int t1=lim(b);u32 t2=r0;int t3=X[aty(t2)];r0=(r0+1)&0xffffff;{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x1=t1;y0=t3;}
{int t1=lim(a);u32 t2=r6;r6=agu(r6,sx(n6),m6);a=-((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;}
{{i64 s=a;int n=(y1&63);fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;} E2a95e:if(--lc2a95e>0)goto L2a960;
L2a963:;
{int t1=lim(a);X[tox(r6)]=t1;}
SPILL;return;
L2a966:;{n1=(2)&0xffffff;}
{int t1=sx(r0);r1=(t1)&0xffffff;}
{int t1=X[0x28adf];n6=(t1)&0xffffff;}
{int t1=sx(n1);n0=(t1)&0xffffff;}
{int t1=sx(n6);n4=(t1)&0xffffff;}
{int t1=sx(n5);a=(i64)(t1)<<32;}
{int t1=lim(b);u32 t2=r1;int t3=X[aty(t2)];r1=(r1+n1)&0xffffff;fz=fe=a;fv=0;x1=t1;y0=t3;}
if(fz!=0)goto L2a979;
{u32 t1=r0;int t2=X[aty(t1)];r0=(r0+1)&0xffffff;a=-((i64)x1*y0<<9);fv=0;fz=fe=a;y0=t2;}
{u32 t1=r0;int t2=X[aty(t1)];r0=(r0+n0)&0xffffff;y0=t2;}
{u32 t1=r1;int t2=X[aty(t1)];r1=(r1+n1)&0xffffff;b=-((i64)x1*y0<<9);fv=0;fz=fe=b;y0=t2;}
lc2a972=sx(n2)&0xffffff;if(!lc2a972)goto L2a976;
L2a974:;{int t1=lim(a);u32 t2=r6;u32 t3=r0;int t4=X[aty(t3)];r6=agu(r6,sx(n6),m6);r0=(r0+n0)&0xffffff;a=-((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(b);u32 t2=r4;u32 t3=r1;int t4=X[aty(t3)];r4=(r4+n4)&0xffffff;r1=(r1+n1)&0xffffff;b=-((i64)x1*y0<<9);fv=0;fz=fe=b;X[tox(t2)]=t1;y0=t4;} E2a972:if(--lc2a972>0)goto L2a974;
L2a976:;{int t1=lim(a);X[tox(r6)]=t1;}
{int t1=lim(b);X[tox(r4)]=t1;}
SPILL;return;
L2a979:;{int t1=sx(n5);y1=t1;}
{u32 t1=r0;int t2=X[aty(t1)];r0=(r0+1)&0xffffff;a=-((i64)x1*y0<<9);fv=0;fz=fe=a;y0=t2;}
{{i64 s=a;int n=(y1&63);fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{u32 t1=r0;int t2=X[aty(t1)];r0=(r0+n0)&0xffffff;y0=t2;}
{u32 t1=r1;int t2=X[aty(t1)];r1=(r1+n1)&0xffffff;b=-((i64)x1*y0<<9);fv=0;fz=fe=b;y0=t2;}
{{i64 s=b;int n=(y1&63);fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
lc2a97f=sx(n2)&0xffffff;if(!lc2a97f)goto L2a985;
L2a981:;{int t1=lim(a);u32 t2=r6;u32 t3=r0;int t4=X[aty(t3)];r6=agu(r6,sx(n6),m6);r0=(r0+n0)&0xffffff;a=-((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
{{i64 s=a;int n=(y1&63);fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{int t1=lim(b);u32 t2=r4;u32 t3=r1;int t4=X[aty(t3)];r4=(r4+n4)&0xffffff;r1=(r1+n1)&0xffffff;b=-((i64)x1*y0<<9);fv=0;fz=fe=b;X[tox(t2)]=t1;y0=t4;}
{{i64 s=b;int n=(y1&63);fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;} E2a97f:if(--lc2a97f>0)goto L2a981;
L2a985:;{int t1=lim(a);X[tox(r6)]=t1;}
{int t1=lim(b);X[tox(r4)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r5=r5;S.r6=r6;S.n0=n0;S.n1=n1;S.m0=m0;S.m1=m1;S.m2=m2;S.m5=m5;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r5=S.r5;r6=S.r6;n0=S.n0;n1=S.n1;m0=S.m0;m1=S.m1;m2=S.m2;m5=S.m5;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a988_1(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r5=S.r5;u32 r6=S.r6;u32 n0=S.n0;u32 n1=S.n1;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m5=S.m5;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc2a9c2=0;
goto L2a988;
L128:;SPILL;return;
L2a988:;{u32 t1=r1;{u32&r=t1;r=(r+0x2f)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{fz=fe=a;fv=0;x0=4194304;}
if(fz==0)goto L128;
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{x0=2097152;}
{int t1=lim(a);fv=a==INT64_MIN;a=mag(a);fz=fe=a;y1=t1;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;r2=(2344)&0xffffff;}
{{i64 s=a;int n=2;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{n0=(2)&0xffffff;}
{int t1=lim(a);y0=t1;}
{u32 t1=r2;int t2=X[atx(t1)],t3=X[aty(t1)];r2=(r2+1)&0xffffff;a=(i64)(t2)<<32;b=(i64)(t3)<<32;}
{u32 t1=r2;int t2=X[atx(t1)],t3=X[aty(t1)];r2=(r2+1)&0xffffff;x1=t2;x0=t3;}
if((fz<0)!=fv)goto L2a997;
{int t1=X[atx(r2)],t2=X[aty(r2)];x1=t1;x0=t2;}
L2a997:;{fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;}
{fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;r0=(2320)&0xffffff;}
{int t1=lim(a);x1=t1;}
{fv=__builtin_add_overflow(a,((i64)x1*4194304<<9),&a);fz=fe=a;}
{int t1=y1;X[0xd]=t1;}
{int t1=lim(a);a=((i64)y1<<32);x1=t1;}
{int t1=lim(b);b=0;fz=fe=0;fv=0;y1=t1;}
{fz=fe=a;fv=0;a=(i64)(0)<<32;}
if((fz<0)!=fv){a=((i64)y1<<32);}
if((fz!=0&&(fz<0)==fv)){b=((i64)y1<<32);}
{int t1=lim(a);u32 t2=r0;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=x1;u32 t2=r0;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=lim(b);x0=t1;}
{u32 t1=r1;{u32&r=t1;r=(r-0xe)&0xffffff;}int t2=X[atx(t1)];y0=t2;}
{b=((i64)y0*x0<<9);fv=0;fz=fe=b;}
{{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}

{int t1=lim(b);u32 t2=r0;r0=(r0-n0)&0xffffff;X[tox(t2)]=t1;}
{u32 t1=r1;{u32&r=t1;r=(r-0x12)&0xffffff;}int t2=X[atx(t1)];r1=(t2)&0xffffff;}
{int v=sx(r1);fc=v>>20&1;r1=(sx(v&~0x100000))&0xffffff;}
if(!fc)goto L2a9b2;
{int t1=sx(r1);X[0x8e2]=t1;}
{int t1=sx(r1);Y[0x8e2]=t1;}
L2a9b2:;{int v=sx(r1);fc=v>>21&1;r1=(sx(v&~0x200000))&0xffffff;}
if(!fc)goto L2a9b8;
{int t1=sx(r1);X[0x8e3]=t1;}
{int t1=sx(r1);Y[0x8e3]=t1;}
L2a9b8:;{n1=(128)&0xffffff;}
{int v=sx(r1);fc=v>>22&1;r1=(sx(v&~0x400000))&0xffffff;}
{r6=(2944)&0xffffff;}
{int t1=sx(r6);r5=(t1)&0xffffff;}
{u32 t1=r1;{u32&r=t1;r=(r+n1)&0xffffff;}r2=((int)t1)&0xffffff;}
if(!fc){r2=r1;}
{int t1=X[atx(r6)];x0=t1;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;y0=t2;}
{u32 t1=r5;{u32&r=t1;r=(r-1)&0xffffff;}int t2=X[aty(t1)];r5=t1;a=(i64)(t2)<<32;}
lc2a9c2=128;if(!lc2a9c2)goto L2a9d2;
L2a9c4:;{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;b=((i64)y0*x0<<9);fv=0;fz=fe=b;x1=t2;}
{{i64 s=b;int n=3;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{int t1=lim(a);u32 t2=r5;r5=(r5+1)&0xffffff;a=((i64)x1*x0<<9);fv=0;fz=fe=a;X[toy(t2)]=t1;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=lim(b);r0=(r0+1)&0xffffff;x1=t2;y1=t3;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0-n0)&0xffffff;fv=__builtin_add_overflow(a,((i64)y1*x1<<9),&a);fz=fe=a;x1=t2;}
{u32 t1=r6;int t2=X[aty(t1)];r6=modu(r6,sx(1),0x7f);fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;x0=t2;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2+1)&0xffffff;y0=t2;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;b=((i64)y0*x0<<9);fv=0;fz=fe=b;x1=t2;}
{{i64 s=b;int n=3;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{int t1=lim(a);a=((i64)x1*x0<<9);fv=0;fz=fe=a;X[tox(r5)]=t1;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=lim(b);r0=(r0+1)&0xffffff;x1=t2;y1=t3;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0-n0)&0xffffff;fv=__builtin_add_overflow(a,((i64)y1*x1<<9),&a);fz=fe=a;x1=t2;}
{int t1=X[atx(r6)];fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;x0=t1;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;y0=t2;} E2a9c2:if(--lc2a9c2>0)goto L2a9c4;
L2a9d2:;{int t1=lim(a);u32 t2=r5;r5=(r5+1)&0xffffff;X[toy(t2)]=t1;}
{int t1=X[0x2caf2];a=(i64)(t1)<<32;}
{x0=18432;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}

{int t1=lim(a);X[0x2caf2]=t1;}
{int t1=X[0xd];a=(i64)(t1)<<32;}
{int t1=X[0x1];fz=fe=a;fv=0;r1=(t1)&0xffffff;}
if((fz==0||(fz<0)!=fv))goto L128;
{int t1=sx(r1);u32 t2=r1;{u32&r=t2;r=(r-0x40)&0xffffff;}X[tox(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r5=r5;S.r6=r6;S.n0=n0;S.n1=n1;S.m0=m0;S.m1=m1;S.m2=m2;S.m5=m5;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r5=S.r5;r6=S.r6;n0=S.n0;n1=S.n1;m0=S.m0;m1=S.m1;m2=S.m2;m5=S.m5;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a988_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r5=S.r5;u32 r6=S.r6;u32 n0=S.n0;u32 n1=S.n1;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m5=S.m5;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc2a9c2=0;
goto L2a988;
L128:;SPILL;return;
L2a988:;{u32 t1=r1;{u32&r=t1;r=(r+0x2f)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{fz=fe=a;fv=0;x0=4194304;}
if(fz==0)goto L128;
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{x0=2097152;}
{int t1=lim(a);fv=a==INT64_MIN;a=mag(a);fz=fe=a;y1=t1;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;r2=(2344)&0xffffff;}
{{i64 s=a;int n=2;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{n0=(2)&0xffffff;}
{int t1=lim(a);y0=t1;}
{u32 t1=r2;int t2=X[atx(t1)],t3=X[aty(t1)];r2=(r2+1)&0xffffff;a=(i64)(t2)<<32;b=(i64)(t3)<<32;}
{u32 t1=r2;int t2=X[atx(t1)],t3=X[aty(t1)];r2=(r2+1)&0xffffff;x1=t2;x0=t3;}
if((fz<0)!=fv)goto L2a997;
{int t1=X[atx(r2)],t2=X[aty(r2)];x1=t1;x0=t2;}
L2a997:;{fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;}
{fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;r0=(2320)&0xffffff;}
{int t1=lim(a);x1=t1;}
{fv=__builtin_add_overflow(a,((i64)x1*4194304<<9),&a);fz=fe=a;}
{int t1=y1;X[0xd]=t1;}
{int t1=lim(a);a=((i64)y1<<32);x1=t1;}
{int t1=lim(b);b=0;fz=fe=0;fv=0;y1=t1;}
{fz=fe=a;fv=0;a=(i64)(0)<<32;}
if((fz<0)!=fv){a=((i64)y1<<32);}
if((fz!=0&&(fz<0)==fv)){b=((i64)y1<<32);}
{int t1=lim(a);u32 t2=r0;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=x1;u32 t2=r0;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=lim(b);x0=t1;}
{u32 t1=r1;{u32&r=t1;r=(r-0xe)&0xffffff;}int t2=X[atx(t1)];y0=t2;}
{b=((i64)y0*x0<<9);fv=0;fz=fe=b;}
{{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}

{int t1=lim(b);u32 t2=r0;r0=(r0-n0)&0xffffff;X[tox(t2)]=t1;}
{u32 t1=r1;{u32&r=t1;r=(r-0x12)&0xffffff;}int t2=X[atx(t1)];r1=(t2)&0xffffff;}
{int v=sx(r1);fc=v>>20&1;r1=(sx(v&~0x100000))&0xffffff;}
if(!fc)goto L2a9b2;
{int t1=sx(r1);X[0x8e2]=t1;}
{int t1=sx(r1);Y[0x8e2]=t1;}
L2a9b2:;{int v=sx(r1);fc=v>>21&1;r1=(sx(v&~0x200000))&0xffffff;}
if(!fc)goto L2a9b8;
{int t1=sx(r1);X[0x8e3]=t1;}
{int t1=sx(r1);Y[0x8e3]=t1;}
L2a9b8:;{n1=(128)&0xffffff;}
{int v=sx(r1);fc=v>>22&1;r1=(sx(v&~0x400000))&0xffffff;}
{r6=(2944)&0xffffff;}
{int t1=sx(r6);r5=(t1)&0xffffff;}
{u32 t1=r1;{u32&r=t1;r=(r+n1)&0xffffff;}r2=((int)t1)&0xffffff;}
if(!fc){r2=r1;}
{int t1=X[atx(r6)];x0=t1;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;y0=t2;}
{u32 t1=r5;{u32&r=t1;r=(r-1)&0xffffff;}int t2=X[aty(t1)];r5=t1;a=(i64)(t2)<<32;}
lc2a9c2=128;if(!lc2a9c2)goto L2a9d2;
L2a9c4:;{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;b=((i64)y0*x0<<9);fv=0;fz=fe=b;x1=t2;}
{{i64 s=b;int n=3;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{int t1=lim(a);u32 t2=r5;r5=(r5+1)&0xffffff;a=((i64)x1*x0<<9);fv=0;fz=fe=a;X[toy(t2)]=t1;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=lim(b);r0=(r0+1)&0xffffff;x1=t2;y1=t3;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0-n0)&0xffffff;fv=__builtin_add_overflow(a,((i64)y1*x1<<9),&a);fz=fe=a;x1=t2;}
{u32 t1=r6;int t2=X[aty(t1)];r6=agu(r6,sx(1),m6);fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;x0=t2;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2+1)&0xffffff;y0=t2;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;b=((i64)y0*x0<<9);fv=0;fz=fe=b;x1=t2;}
{{i64 s=b;int n=3;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{int t1=lim(a);a=((i64)x1*x0<<9);fv=0;fz=fe=a;X[tox(r5)]=t1;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=lim(b);r0=(r0+1)&0xffffff;x1=t2;y1=t3;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0-n0)&0xffffff;fv=__builtin_add_overflow(a,((i64)y1*x1<<9),&a);fz=fe=a;x1=t2;}
{int t1=X[atx(r6)];fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;x0=t1;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;y0=t2;} E2a9c2:if(--lc2a9c2>0)goto L2a9c4;
L2a9d2:;{int t1=lim(a);u32 t2=r5;r5=(r5+1)&0xffffff;X[toy(t2)]=t1;}
{int t1=X[0x2caf2];a=(i64)(t1)<<32;}
{x0=18432;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}

{int t1=lim(a);X[0x2caf2]=t1;}
{int t1=X[0xd];a=(i64)(t1)<<32;}
{int t1=X[0x1];fz=fe=a;fv=0;r1=(t1)&0xffffff;}
if((fz==0||(fz<0)!=fv))goto L128;
{int t1=sx(r1);u32 t2=r1;{u32&r=t2;r=(r-0x40)&0xffffff;}X[tox(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.r1=r1;S.m1=m1;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;r1=S.r1;m1=S.m1;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a9e1_2(State& S){
i64 a=S.a;int x0=S.x0;u32 r1=S.r1;u32 m1=S.m1;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L2a9e1;
L128:;SPILL;return;
L2a9e1:;{SPILL;f_144_1(S);FILL;}
{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r+0x2f)&0xffffff;}X[tox(t2)]=t1;}
{x0=4194304;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz==0||(fz<0)!=fv))goto L128;
{int t1=sx(r1);u32 t2=r1;{u32&r=t2;r=(r-0x40)&0xffffff;}X[tox(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r6=r6;S.n2=n2;S.n6=n6;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r6=S.r6;n2=S.n2;n6=S.n6;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a9e9_1(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r6=S.r6;u32 n2=S.n2;u32 n6=S.n6;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc2aa2a=0;
goto L2a9e9;
L128:;SPILL;return;
L2a9e9:;{u32 t1=r1;{u32&r=t1;r=(r+0x30)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{fz=fe=a;fv=0;}
if(fz==0)goto L128;
{int t1=lim(a);Y[0xd]=t1;}
{u32 t1=r1;{u32&r=t1;r=(r+0x31)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=x0;X[0xd]=t1;}
{u32 t1=r4;{u32&r=t1;r=(r+0x31)&0xffffff;}int t2=X[aty(t1)];y1=t2;}
{r0=(2324)&0xffffff;}
{int t1=lim(a);r2=(t1)&0xffffff;}
{int v=sx(r2);fc=v>>20&1;r2=(sx(v&~0x100000))&0xffffff;}
{int v=sx(r2);fc=v>>21&1;r2=(sx(v&~0x200000))&0xffffff;}
{int v=sx(r2);fc=v>>22&1;r2=(sx(v&~0x400000))&0xffffff;}
{u32 t1=r1;{u32&r=t1;r=(r+0x32)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=x0;u32 t2=r0;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;}
{u32 t1=r4;{u32&r=t1;r=(r+0x32)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{int t1=x0;u32 t2=r0;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;}
{u32 t1=r1;{u32&r=t1;r=(r+0x33)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=x0;u32 t2=r0;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;}
{u32 t1=r4;{u32&r=t1;r=(r+0x33)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{int t1=x0;u32 t2=r0;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;}
{u32 t1=r2;{u32&r=t1;r=(r+0x3)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{int t1=x0;Y[0x910]=t1;}
{int t1=X[aty(r2)];x0=t1;}
{int t1=x0;X[0x911]=t1;}
{u32 t1=r2;{u32&r=t1;r=(r+0x1)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{int t1=x0;Y[0x911]=t1;}
{u32 t1=r2;{u32&r=t1;r=(r+0x2)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{int t1=x0;X[0x910]=t1;}
{r1=(2331)&0xffffff;}
{int t1=sx(r1);r4=(t1)&0xffffff;}
{SPILL;f_29b74_1(S);FILL;}
{u32 t1=r1;{u32&r=t1;r=(r-0x9)&0xffffff;}int t2=X[atx(t1)];y1=t2;}
{int t1=Y[0xd];x0=t1;}
{bool c=(x0>>22&1);if(c)goto L2aa18;}
{u32 t1=r1;{u32&r=t1;r=(r-0xa)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{a=((i64)x0*y1<<9);fv=0;fz=fe=a;}
{{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}

{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r-0xa)&0xffffff;}X[tox(t2)]=t1;}
L2aa18:;{u32 t1=r1;{u32&r=t1;r=(r-0x8)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=X[0xd];y0=t1;}
{a=((i64)y0*x0<<9);fv=0;fz=fe=a;}
{{i64 s=a;int n=2;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;r6=(2944)&0xffffff;}
{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r-0x8)&0xffffff;}X[tox(t2)]=t1;}
{int t1=Y[0xd];x0=t1;}
{r6=(2944)&0xffffff;}
{int t1=sx(r6);r2=(t1)&0xffffff;}
{int t1=sx(n6);n2=(t1)&0xffffff;}
{bool c=(x0>>21&1)==0;if(c)goto L2aa33;}
;
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2+1)&0xffffff;x0=t2;}
{u32 t1=r6;int t2=X[aty(t1)];r6=modu(r6,sx(1),0x7f);a=((i64)x0*y1<<9);fv=0;fz=fe=a;y0=t2;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2-1)&0xffffff;b=((i64)y1*y0<<9);fv=0;fz=fe=b;x0=t2;}
lc2aa2a=127;if(!lc2aa2a)goto L2aa2e;
L2aa2c:;{int t1=lim(up(a));u32 t2=r2;u32 t3=r6;int t4=X[aty(t3)];r2=(r2+n2)&0xffffff;r6=modu(r6,-sx(1),0x7f);a=((i64)x0*y1<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
{u32 t1=r2;int t2=X[atx(t1)];int t3=lim(up(b));u32 t4=r6;r2=(r2-1)&0xffffff;r6=modu(r6,sx(n6),0x7f);b=((i64)y1*y0<<9);fv=0;fz=fe=b;x0=t2;X[toy(t4)]=t3;} E2aa2a:if(--lc2aa2a>0)goto L2aa2c;
L2aa2e:;{int t1=lim(up(a));X[tox(r2)]=t1;}
{int t1=lim(up(b));u32 t2=r6;{u32&r=t2;r=modu(r,-sx(1),0x7f);}r6=t2;X[toy(t2)]=t1;}


;
L2aa33:;{r6=(2944)&0xffffff;}
{r2=(2816)&0xffffff;}

{u32 t1=r6;int t2=X[aty(t1)];r6=modu(r6,sx(1),0x7f);a=(i64)(t2)<<32;}
for(int q=128;q>0;q--){{int t1=lim(a);u32 t2=r2;u32 t3=r6;int t4=X[aty(t3)];r2=(r2+1)&0xffffff;r6=modu(r6,sx(1),0x7f);X[tox(t2)]=t1;a=(i64)(t4)<<32;}}
{u32 t1=r1;{u32&r=t1;r=(r-0xb)&0xffffff;}int t2=X[atx(t1)];r2=(t2)&0xffffff;}
{r0=(2313)&0xffffff;}
{r6=(2944)&0xffffff;}
{S.ret=0x2aa42;SPILL;S.call(r2,1);if(S.skip){S.skip=0;return;}FILL;}
{r1=(2331)&0xffffff;}


{int t1=sx(r1);r4=(t1)&0xffffff;}
{u32 t1=r1;{u32&r=t1;r=(r-0xb)&0xffffff;}int t2=X[atx(t1)];r2=(t2)&0xffffff;}
{r0=(2315)&0xffffff;}
{r6=(2816)&0xffffff;}
{S.ret=0x2aa4e;SPILL;S.call(r2,1);if(S.skip){S.skip=0;return;}FILL;}
{r2=(2816)&0xffffff;}
{r6=(2944)&0xffffff;}

{u32 t1=r2;int t2=X[atx(t1)];r2=(r2+1)&0xffffff;a=(i64)(t2)<<32;}
for(int q=128;q>0;q--){{u32 t1=r2;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r6;r2=(r2+1)&0xffffff;r6=modu(r6,sx(1),0x7f);a=(i64)(t2)<<32;X[toy(t4)]=t3;}}
{r0=(2324)&0xffffff;}
{int t1=X[0x1];r1=(t1)&0xffffff;}
{int t1=Y[0x1];r4=(t1)&0xffffff;}
{int t1=X[0x2caf2];a=(i64)(t1)<<32;}
{x0=20224;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}

{int t1=lim(a);X[0x2caf2]=t1;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;x0=t2;}
{int t1=x0;u32 t2=r1;{u32&r=t2;r=(r+0x32)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;x0=t2;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r+0x32)&0xffffff;}X[toy(t2)]=t1;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;x0=t2;}
{int t1=x0;u32 t2=r1;{u32&r=t2;r=(r+0x33)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;x0=t2;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r+0x33)&0xffffff;}X[toy(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r6=r6;S.n2=n2;S.n6=n6;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r6=S.r6;n2=S.n2;n6=S.n6;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2a9e9_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r6=S.r6;u32 n2=S.n2;u32 n6=S.n6;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc2aa2a=0;
goto L2a9e9;
L128:;SPILL;return;
L2a9e9:;{u32 t1=r1;{u32&r=t1;r=(r+0x30)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{fz=fe=a;fv=0;}
if(fz==0)goto L128;
{int t1=lim(a);Y[0xd]=t1;}
{u32 t1=r1;{u32&r=t1;r=(r+0x31)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=x0;X[0xd]=t1;}
{u32 t1=r4;{u32&r=t1;r=(r+0x31)&0xffffff;}int t2=X[aty(t1)];y1=t2;}
{r0=(2324)&0xffffff;}
{int t1=lim(a);r2=(t1)&0xffffff;}
{int v=sx(r2);fc=v>>20&1;r2=(sx(v&~0x100000))&0xffffff;}
{int v=sx(r2);fc=v>>21&1;r2=(sx(v&~0x200000))&0xffffff;}
{int v=sx(r2);fc=v>>22&1;r2=(sx(v&~0x400000))&0xffffff;}
{u32 t1=r1;{u32&r=t1;r=(r+0x32)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=x0;u32 t2=r0;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;}
{u32 t1=r4;{u32&r=t1;r=(r+0x32)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{int t1=x0;u32 t2=r0;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;}
{u32 t1=r1;{u32&r=t1;r=(r+0x33)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=x0;u32 t2=r0;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;}
{u32 t1=r4;{u32&r=t1;r=(r+0x33)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{int t1=x0;u32 t2=r0;r0=(r0+1)&0xffffff;X[tox(t2)]=t1;}
{u32 t1=r2;{u32&r=t1;r=(r+0x3)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{int t1=x0;Y[0x910]=t1;}
{int t1=X[aty(r2)];x0=t1;}
{int t1=x0;X[0x911]=t1;}
{u32 t1=r2;{u32&r=t1;r=(r+0x1)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{int t1=x0;Y[0x911]=t1;}
{u32 t1=r2;{u32&r=t1;r=(r+0x2)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
{int t1=x0;X[0x910]=t1;}
{r1=(2331)&0xffffff;}
{int t1=sx(r1);r4=(t1)&0xffffff;}
{SPILL;f_29b74_1(S);FILL;}
{u32 t1=r1;{u32&r=t1;r=(r-0x9)&0xffffff;}int t2=X[atx(t1)];y1=t2;}
{int t1=Y[0xd];x0=t1;}
{bool c=(x0>>22&1);if(c)goto L2aa18;}
{u32 t1=r1;{u32&r=t1;r=(r-0xa)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{a=((i64)x0*y1<<9);fv=0;fz=fe=a;}
{{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}

{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r-0xa)&0xffffff;}X[tox(t2)]=t1;}
L2aa18:;{u32 t1=r1;{u32&r=t1;r=(r-0x8)&0xffffff;}int t2=X[atx(t1)];x0=t2;}
{int t1=X[0xd];y0=t1;}
{a=((i64)y0*x0<<9);fv=0;fz=fe=a;}
{{i64 s=a;int n=2;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;r6=(2944)&0xffffff;}
{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r-0x8)&0xffffff;}X[tox(t2)]=t1;}
{int t1=Y[0xd];x0=t1;}
{r6=(2944)&0xffffff;}
{int t1=sx(r6);r2=(t1)&0xffffff;}
{int t1=sx(n6);n2=(t1)&0xffffff;}
{bool c=(x0>>21&1)==0;if(c)goto L2aa33;}
;
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2+1)&0xffffff;x0=t2;}
{u32 t1=r6;int t2=X[aty(t1)];r6=agu(r6,sx(1),m6);a=((i64)x0*y1<<9);fv=0;fz=fe=a;y0=t2;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2-1)&0xffffff;b=((i64)y1*y0<<9);fv=0;fz=fe=b;x0=t2;}
lc2aa2a=127;if(!lc2aa2a)goto L2aa2e;
L2aa2c:;{int t1=lim(up(a));u32 t2=r2;u32 t3=r6;int t4=X[aty(t3)];r2=(r2+n2)&0xffffff;r6=agu(r6,-sx(1),m6);a=((i64)x0*y1<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
{u32 t1=r2;int t2=X[atx(t1)];int t3=lim(up(b));u32 t4=r6;r2=(r2-1)&0xffffff;r6=agu(r6,sx(n6),m6);b=((i64)y1*y0<<9);fv=0;fz=fe=b;x0=t2;X[toy(t4)]=t3;} E2aa2a:if(--lc2aa2a>0)goto L2aa2c;
L2aa2e:;{int t1=lim(up(a));X[tox(r2)]=t1;}
{int t1=lim(up(b));u32 t2=r6;{u32&r=t2;r=agu(r,-sx(1),m6);}r6=t2;X[toy(t2)]=t1;}


;
L2aa33:;{r6=(2944)&0xffffff;}
{r2=(2816)&0xffffff;}

{u32 t1=r6;int t2=X[aty(t1)];r6=agu(r6,sx(1),m6);a=(i64)(t2)<<32;}
for(int q=128;q>0;q--){{int t1=lim(a);u32 t2=r2;u32 t3=r6;int t4=X[aty(t3)];r2=(r2+1)&0xffffff;r6=agu(r6,sx(1),m6);X[tox(t2)]=t1;a=(i64)(t4)<<32;}}
{u32 t1=r1;{u32&r=t1;r=(r-0xb)&0xffffff;}int t2=X[atx(t1)];r2=(t2)&0xffffff;}
{r0=(2313)&0xffffff;}
{r6=(2944)&0xffffff;}
{S.ret=0x2aa42;SPILL;S.call(r2,2);if(S.skip){S.skip=0;return;}FILL;}
{r1=(2331)&0xffffff;}


{int t1=sx(r1);r4=(t1)&0xffffff;}
{u32 t1=r1;{u32&r=t1;r=(r-0xb)&0xffffff;}int t2=X[atx(t1)];r2=(t2)&0xffffff;}
{r0=(2315)&0xffffff;}
{r6=(2816)&0xffffff;}
{S.ret=0x2aa4e;SPILL;S.call(r2,2);if(S.skip){S.skip=0;return;}FILL;}
{r2=(2816)&0xffffff;}
{r6=(2944)&0xffffff;}

{u32 t1=r2;int t2=X[atx(t1)];r2=(r2+1)&0xffffff;a=(i64)(t2)<<32;}
for(int q=128;q>0;q--){{u32 t1=r2;int t2=X[atx(t1)];int t3=lim(a);u32 t4=r6;r2=(r2+1)&0xffffff;r6=agu(r6,sx(1),m6);a=(i64)(t2)<<32;X[toy(t4)]=t3;}}
{r0=(2324)&0xffffff;}
{int t1=X[0x1];r1=(t1)&0xffffff;}
{int t1=Y[0x1];r4=(t1)&0xffffff;}
{int t1=X[0x2caf2];a=(i64)(t1)<<32;}
{x0=20224;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}

{int t1=lim(a);X[0x2caf2]=t1;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;x0=t2;}
{int t1=x0;u32 t2=r1;{u32&r=t2;r=(r+0x32)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;x0=t2;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r+0x32)&0xffffff;}X[toy(t2)]=t1;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;x0=t2;}
{int t1=x0;u32 t2=r1;{u32&r=t2;r=(r+0x33)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;x0=t2;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r+0x33)&0xffffff;}X[toy(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.x0=x0;S.r0=r0;S.r1=r1;S.r4=r4;S.m0=m0;S.m1=m1;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL x0=S.x0;r0=S.r0;r1=S.r1;r4=S.r4;m0=S.m0;m1=S.m1;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2aa62_2(State& S){
int x0=S.x0;u32 r0=S.r0;u32 r1=S.r1;u32 r4=S.r4;u32 m0=S.m0;u32 m1=S.m1;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;x0=t2;}
{int t1=x0;u32 t2=r1;{u32&r=t2;r=(r+0x32)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;x0=t2;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r+0x32)&0xffffff;}X[toy(t2)]=t1;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;x0=t2;}
{int t1=x0;u32 t2=r1;{u32&r=t2;r=(r+0x33)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;x0=t2;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r+0x33)&0xffffff;}X[toy(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r1=r1;S.r2=r2;S.r4=r4;S.m1=m1;S.m2=m2;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r1=S.r1;r2=S.r2;r4=S.r4;m1=S.m1;m2=S.m2;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2aa6b_2(State& S){
i64 a=S.a;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L2aa6b;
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
L2aa6b:;
{a=(i64)(187619)<<32;}
{fv=__builtin_add_overflow(a,((i64)y0*128<<9),&a);fz=fe=a;}
{x0=187630;}
{int t1=lim(a);{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;r2=(t1)&0xffffff;}
if((fz!=0&&(fz<0)==fv))goto L128;
{int t1=X[atx(r2)];x1=t1;}
{u32 t1=r1;{u32&r=t1;r=(r+0x30)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{{u64 q=((i64)x1<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;x0=0;}
{int t1=x1;u32 t2=r1;{u32&r=t2;r=(r+0x30)&0xffffff;}X[tox(t2)]=t1;}
if(fz==0)goto L2aa7c;
{int t1=x0;u32 t2=r1;{u32&r=t2;r=(r+0x32)&0xffffff;}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r+0x32)&0xffffff;}X[toy(t2)]=t1;}
{int t1=x0;u32 t2=r1;{u32&r=t2;r=(r+0x33)&0xffffff;}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r+0x33)&0xffffff;}X[toy(t2)]=t1;}
L2aa7c:;goto L2999a;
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
void f_2aa77_2(State& S){
i64 a=S.a;int x0=S.x0;int x1=S.x1;int y1=S.y1;u32 r1=S.r1;u32 r4=S.r4;u32 m1=S.m1;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L2aa77;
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
L2aa77:;if(fz==0)goto L2aa7c;
{int t1=x0;u32 t2=r1;{u32&r=t2;r=(r+0x32)&0xffffff;}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r+0x32)&0xffffff;}X[toy(t2)]=t1;}
{int t1=x0;u32 t2=r1;{u32&r=t2;r=(r+0x33)&0xffffff;}X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r4;{u32&r=t2;r=(r+0x33)&0xffffff;}X[toy(t2)]=t1;}
L2aa7c:;goto L2999a;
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
void f_2aa7e_2(State& S){
i64 a=S.a;int x0=S.x0;u32 r4=S.r4;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;x0=4194304;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}

{int t1=lim(a);u32 t2=r4;{u32&r=t2;r=(r+0x31)&0xffffff;}X[toy(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.x0=x0;S.r1=r1;S.m1=m1;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL x0=S.x0;r1=S.r1;m1=S.m1;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2aa83_2(State& S){
int x0=S.x0;u32 r1=S.r1;u32 m1=S.m1;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L2aa83;
L128:;SPILL;return;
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
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2aa8b_1(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc2aab5=0;
goto L2aa8b;
L128:;SPILL;return;
L2aa8b:;{u32 t1=r1;{u32&r=t1;r=(r+0x3d)&0xffffff;}int t2=X[atx(t1)];r0=(t2)&0xffffff;}
{x0=16384;}
{int t1=x0;X[0xe]=t1;}
{SPILL;f_2ac64_1(S);FILL;}
{int t1=X[0x2ef66];a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;}
if(fz==0)goto L2aaac;
{SPILL;f_2aabe_1(S);FILL;}
{u32 t1=r1;{u32&r=t1;r=(r+0x34)&0xffffff;}int t2=X[atx(t1)];y1=t2;}
{a=((i64)y1<<32);x0=4194304;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;r2=(175284)&0xffffff;}
if(fz==0)goto L2aaa0;
{SPILL;f_2ab05_1(S);FILL;}
{u32 t1=r1;{u32&r=t1;r=(r+0x35)&0xffffff;}int t2=X[atx(t1)];x1=t2;}
{SPILL;f_2ab1b_1(S);FILL;}
{SPILL;f_2ab45_1(S);FILL;}
L2aaa0:;{u32 t1=r4;{u32&r=t1;r=(r+0x34)&0xffffff;}int t2=X[aty(t1)];y1=t2;}
{a=((i64)y1<<32);x0=4194304;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;r2=(175300)&0xffffff;}
if(fz==0)goto L2aaac;
{r2=(175300)&0xffffff;}
{u32 t1=r4;{u32&r=t1;r=(r+0x34)&0xffffff;}int t2=X[aty(t1)];y1=t2;}
{SPILL;f_2ab05_1(S);FILL;}
{u32 t1=r4;{u32&r=t1;r=(r+0x35)&0xffffff;}int t2=X[aty(t1)];x1=t2;}
{SPILL;f_2ab22_1(S);FILL;}
{SPILL;f_2ab4b_1(S);FILL;}
L2aaac:;{int t1=X[0xe];a=(i64)(t1)<<32;}
{x0=16384;}
{int t1=lim(a);{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;y0=t1;}
if((fz==0||(fz<0)!=fv))goto L128;
{r2=(2944)&0xffffff;}
{r5=(2943)&0xffffff;}
lc2aab5=128;if(!lc2aab5)goto L2aabc;
L2aab7:;{u32 t1=r2;int t2=X[atx(t1)],t3=X[aty(t1)];r2=(r2+1)&0xffffff;x1=t2;x0=t3;}
{u32 t1=r5;int t2=lim(a),t3=lim(b);r5=(r5+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t1)]=t2;X[toy(t1)]=t3;}
{b=((i64)y0*x0<<9);fv=0;fz=fe=b;}
{{i64 s=a;int n=9;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{{i64 s=b;int n=9;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;} E2aab5:if(--lc2aab5>0)goto L2aab7;
L2aabc:;{int t1=lim(a),t2=lim(b);X[tox(r5)]=t1;X[toy(r5)]=t2;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2aa8b_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc2aab5=0;
goto L2aa8b;
L128:;SPILL;return;
L2aa8b:;{u32 t1=r1;{u32&r=t1;r=(r+0x3d)&0xffffff;}int t2=X[atx(t1)];r0=(t2)&0xffffff;}
{x0=16384;}
{int t1=x0;X[0xe]=t1;}
{SPILL;f_2ac64_2(S);FILL;}
{int t1=X[0x2ef66];a=(i64)(t1)<<32;}
{fz=fe=a;fv=0;}
if(fz==0)goto L2aaac;
{SPILL;f_2aabe_2(S);FILL;}
{u32 t1=r1;{u32&r=t1;r=(r+0x34)&0xffffff;}int t2=X[atx(t1)];y1=t2;}
{a=((i64)y1<<32);x0=4194304;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;r2=(175284)&0xffffff;}
if(fz==0)goto L2aaa0;
{SPILL;f_2ab05_1(S);FILL;}
{u32 t1=r1;{u32&r=t1;r=(r+0x35)&0xffffff;}int t2=X[atx(t1)];x1=t2;}
{SPILL;f_2ab1b_1(S);FILL;}
{SPILL;f_2ab45_2(S);FILL;}
L2aaa0:;{u32 t1=r4;{u32&r=t1;r=(r+0x34)&0xffffff;}int t2=X[aty(t1)];y1=t2;}
{a=((i64)y1<<32);x0=4194304;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;r2=(175300)&0xffffff;}
if(fz==0)goto L2aaac;
{r2=(175300)&0xffffff;}
{u32 t1=r4;{u32&r=t1;r=(r+0x34)&0xffffff;}int t2=X[aty(t1)];y1=t2;}
{SPILL;f_2ab05_1(S);FILL;}
{u32 t1=r4;{u32&r=t1;r=(r+0x35)&0xffffff;}int t2=X[aty(t1)];x1=t2;}
{SPILL;f_2ab22_1(S);FILL;}
{SPILL;f_2ab4b_2(S);FILL;}
L2aaac:;{int t1=X[0xe];a=(i64)(t1)<<32;}
{x0=16384;}
{int t1=lim(a);{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;y0=t1;}
if((fz==0||(fz<0)!=fv))goto L128;
{r2=(2944)&0xffffff;}
{r5=(2943)&0xffffff;}
lc2aab5=128;if(!lc2aab5)goto L2aabc;
L2aab7:;{u32 t1=r2;int t2=X[atx(t1)],t3=X[aty(t1)];r2=(r2+1)&0xffffff;x1=t2;x0=t3;}
{u32 t1=r5;int t2=lim(a),t3=lim(b);r5=(r5+1)&0xffffff;a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t1)]=t2;X[toy(t1)]=t3;}
{b=((i64)y0*x0<<9);fv=0;fz=fe=b;}
{{i64 s=a;int n=9;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{{i64 s=b;int n=9;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;} E2aab5:if(--lc2aab5>0)goto L2aab7;
L2aabc:;{int t1=lim(a),t2=lim(b);X[tox(r5)]=t1;X[toy(r5)]=t2;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.x1=x1;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.n1=n1;S.n4=n4;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;x1=S.x1;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;n1=S.n1;n4=S.n4;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2aabe_1(State& S){
i64 a=S.a;int x0=S.x0;int x1=S.x1;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 n1=S.n1;u32 n4=S.n4;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc2ab63=0;
goto L2aabe;
L128:;SPILL;return;
L2aabe:;{r2=(175368)&0xffffff;}
{u32 t1=r4;{u32&r=t1;r=(r+0x3d)&0xffffff;}int t2=X[aty(t1)];y1=t2;}
{a=((i64)y1<<32);x0=4194304;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0)goto L128;
{SPILL;f_2ab05_1(S);FILL;}
{u32 t1=r1;{u32&r=t1;r=(r+0x3e)&0xffffff;}int t2=X[atx(t1)];x1=t2;}
{u32 t1=r4;{u32&r=t1;r=(r+0x3e)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
goto L2ab39;
L2ab39:;{S.ret=0x2ab3a;SPILL;f_2ab2b_1(S);if(S.skip){S.skip=0;return;}FILL;}
{n1=(63)&0xffffff;}
{SPILL;f_2ab51_1(S);FILL;}
{SPILL;f_2ab69_1(S);FILL;}
{n1=(63)&0xffffff;}
goto L2ab5d;
L2ab5d:;{int t1=X[0x1];r1=(t1)&0xffffff;}
{int t1=Y[0x1];r4=(t1)&0xffffff;}
{int t1=sx(n1);n4=(t1)&0xffffff;}
{r0=(16)&0xffffff;}
{u32 t1=r1;{u32&r=t1;r=(r+n1)&0xffffff;}r2=((int)t1)&0xffffff;}
{u32 t1=r4;{u32&r=t1;r=(r+n4)&0xffffff;}r5=((int)t1)&0xffffff;}
lc2ab63=4;if(!lc2ab63)goto L2ab68;
L2ab65:;{u32 t1=r0;int t2=X[atx(t1)],t3=X[aty(t1)];r0=(r0+1)&0xffffff;x1=t2;x0=t3;}
{int t1=x1;u32 t2=r2;r2=(r2+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r5;r5=(r5+1)&0xffffff;X[toy(t2)]=t1;} E2ab63:if(--lc2ab63>0)goto L2ab65;
L2ab68:;SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.x1=x1;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.n1=n1;S.n4=n4;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;x1=S.x1;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;n1=S.n1;n4=S.n4;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2aabe_2(State& S){
i64 a=S.a;int x0=S.x0;int x1=S.x1;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 n1=S.n1;u32 n4=S.n4;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc2ab63=0;
goto L2aabe;
L128:;SPILL;return;
L2aabe:;{r2=(175368)&0xffffff;}
{u32 t1=r4;{u32&r=t1;r=(r+0x3d)&0xffffff;}int t2=X[aty(t1)];y1=t2;}
{a=((i64)y1<<32);x0=4194304;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if(fz==0)goto L128;
{SPILL;f_2ab05_1(S);FILL;}
{u32 t1=r1;{u32&r=t1;r=(r+0x3e)&0xffffff;}int t2=X[atx(t1)];x1=t2;}
{u32 t1=r4;{u32&r=t1;r=(r+0x3e)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
goto L2ab39;
L2ab39:;{S.ret=0x2ab3a;SPILL;f_2ab2b_1(S);if(S.skip){S.skip=0;return;}FILL;}
{n1=(63)&0xffffff;}
{SPILL;f_2ab51_1(S);FILL;}
{SPILL;f_2ab69_2(S);FILL;}
{n1=(63)&0xffffff;}
goto L2ab5d;
L2ab5d:;{int t1=X[0x1];r1=(t1)&0xffffff;}
{int t1=Y[0x1];r4=(t1)&0xffffff;}
{int t1=sx(n1);n4=(t1)&0xffffff;}
{r0=(16)&0xffffff;}
{u32 t1=r1;{u32&r=t1;r=(r+n1)&0xffffff;}r2=((int)t1)&0xffffff;}
{u32 t1=r4;{u32&r=t1;r=(r+n4)&0xffffff;}r5=((int)t1)&0xffffff;}
lc2ab63=4;if(!lc2ab63)goto L2ab68;
L2ab65:;{u32 t1=r0;int t2=X[atx(t1)],t3=X[aty(t1)];r0=(r0+1)&0xffffff;x1=t2;x0=t3;}
{int t1=x1;u32 t2=r2;r2=(r2+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r5;r5=(r5+1)&0xffffff;X[toy(t2)]=t1;} E2ab63:if(--lc2ab63>0)goto L2ab65;
L2ab68:;SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.x0=x0;S.x1=x1;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.n1=n1;S.n4=n4;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL x0=S.x0;x1=S.x1;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;n1=S.n1;n4=S.n4;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2aac8_2(State& S){
int x0=S.x0;int x1=S.x1;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 n1=S.n1;u32 n4=S.n4;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc2ab63=0;
{r2=(175284)&0xffffff;}
{u32 t1=r4;{u32&r=t1;r=(r+0x3d)&0xffffff;}int t2=X[aty(t1)];y1=t2;}
{SPILL;f_2ab05_1(S);FILL;}
{u32 t1=r1;{u32&r=t1;r=(r+0x3e)&0xffffff;}int t2=X[atx(t1)];x1=t2;}
{SPILL;f_2ab1b_1(S);FILL;}
goto L2ab3f;
L2ab3f:;{S.ret=0x2ab40;SPILL;f_2ab2b_1(S);if(S.skip){S.skip=0;return;}FILL;}
{n1=(63)&0xffffff;}
{SPILL;f_2ab51_1(S);FILL;}
{SPILL;f_2abfb_2(S);FILL;}
{n1=(63)&0xffffff;}
goto L2ab5d;
L2ab5d:;{int t1=X[0x1];r1=(t1)&0xffffff;}
{int t1=Y[0x1];r4=(t1)&0xffffff;}
{int t1=sx(n1);n4=(t1)&0xffffff;}
{r0=(16)&0xffffff;}
{u32 t1=r1;{u32&r=t1;r=(r+n1)&0xffffff;}r2=((int)t1)&0xffffff;}
{u32 t1=r4;{u32&r=t1;r=(r+n4)&0xffffff;}r5=((int)t1)&0xffffff;}
lc2ab63=4;if(!lc2ab63)goto L2ab68;
L2ab65:;{u32 t1=r0;int t2=X[atx(t1)],t3=X[aty(t1)];r0=(r0+1)&0xffffff;x1=t2;x0=t3;}
{int t1=x1;u32 t2=r2;r2=(r2+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r5;r5=(r5+1)&0xffffff;X[toy(t2)]=t1;} E2ab63:if(--lc2ab63>0)goto L2ab65;
L2ab68:;SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.x0=x0;S.x1=x1;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.n1=n1;S.n4=n4;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL x0=S.x0;x1=S.x1;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;n1=S.n1;n4=S.n4;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2aacf_2(State& S){
int x0=S.x0;int x1=S.x1;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 n1=S.n1;u32 n4=S.n4;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc2ab63=0;
{r2=(175300)&0xffffff;}
{u32 t1=r4;{u32&r=t1;r=(r+0x3d)&0xffffff;}int t2=X[aty(t1)];y1=t2;}
{SPILL;f_2ab05_1(S);FILL;}
{u32 t1=r1;{u32&r=t1;r=(r+0x3e)&0xffffff;}int t2=X[atx(t1)];x1=t2;}
{SPILL;f_2ab22_1(S);FILL;}
goto L2ab3f;
L2ab3f:;{S.ret=0x2ab40;SPILL;f_2ab2b_1(S);if(S.skip){S.skip=0;return;}FILL;}
{n1=(63)&0xffffff;}
{SPILL;f_2ab51_1(S);FILL;}
{SPILL;f_2abfb_2(S);FILL;}
{n1=(63)&0xffffff;}
goto L2ab5d;
L2ab5d:;{int t1=X[0x1];r1=(t1)&0xffffff;}
{int t1=Y[0x1];r4=(t1)&0xffffff;}
{int t1=sx(n1);n4=(t1)&0xffffff;}
{r0=(16)&0xffffff;}
{u32 t1=r1;{u32&r=t1;r=(r+n1)&0xffffff;}r2=((int)t1)&0xffffff;}
{u32 t1=r4;{u32&r=t1;r=(r+n4)&0xffffff;}r5=((int)t1)&0xffffff;}
lc2ab63=4;if(!lc2ab63)goto L2ab68;
L2ab65:;{u32 t1=r0;int t2=X[atx(t1)],t3=X[aty(t1)];r0=(r0+1)&0xffffff;x1=t2;x0=t3;}
{int t1=x1;u32 t2=r2;r2=(r2+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r5;r5=(r5+1)&0xffffff;X[toy(t2)]=t1;} E2ab63:if(--lc2ab63>0)goto L2ab65;
L2ab68:;SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.x0=x0;S.x1=x1;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.n1=n1;S.n4=n4;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL x0=S.x0;x1=S.x1;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;n1=S.n1;n4=S.n4;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2aad6_2(State& S){
int x0=S.x0;int x1=S.x1;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 n1=S.n1;u32 n4=S.n4;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc2ab63=0;
{r2=(175273)&0xffffff;}
{y1=8323072;}
{u32 t1=r1;{u32&r=t1;r=(r+0x3e)&0xffffff;}int t2=X[atx(t1)];x1=t2;}
goto L2ab3f;
L2ab3f:;{S.ret=0x2ab40;SPILL;f_2ab2b_1(S);if(S.skip){S.skip=0;return;}FILL;}
{n1=(63)&0xffffff;}
{SPILL;f_2ab51_1(S);FILL;}
{SPILL;f_2abfb_2(S);FILL;}
{n1=(63)&0xffffff;}
goto L2ab5d;
L2ab5d:;{int t1=X[0x1];r1=(t1)&0xffffff;}
{int t1=Y[0x1];r4=(t1)&0xffffff;}
{int t1=sx(n1);n4=(t1)&0xffffff;}
{r0=(16)&0xffffff;}
{u32 t1=r1;{u32&r=t1;r=(r+n1)&0xffffff;}r2=((int)t1)&0xffffff;}
{u32 t1=r4;{u32&r=t1;r=(r+n4)&0xffffff;}r5=((int)t1)&0xffffff;}
lc2ab63=4;if(!lc2ab63)goto L2ab68;
L2ab65:;{u32 t1=r0;int t2=X[atx(t1)],t3=X[aty(t1)];r0=(r0+1)&0xffffff;x1=t2;x0=t3;}
{int t1=x1;u32 t2=r2;r2=(r2+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r5;r5=(r5+1)&0xffffff;X[toy(t2)]=t1;} E2ab63:if(--lc2ab63>0)goto L2ab65;
L2ab68:;SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.x0=x0;S.x1=x1;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.n1=n1;S.n4=n4;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL x0=S.x0;x1=S.x1;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;n1=S.n1;n4=S.n4;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2aadb_2(State& S){
int x0=S.x0;int x1=S.x1;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 n1=S.n1;u32 n4=S.n4;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc2ab63=0;
{r2=(244223)&0xffffff;}
{y1=8323072;}
{u32 t1=r1;{u32&r=t1;r=(r+0x3e)&0xffffff;}int t2=X[atx(t1)];x1=t2;}
{x0=0;}
goto L2ab39;
L2ab39:;{S.ret=0x2ab3a;SPILL;f_2ab2b_1(S);if(S.skip){S.skip=0;return;}FILL;}
{n1=(63)&0xffffff;}
{SPILL;f_2ab51_1(S);FILL;}
{SPILL;f_2ab69_2(S);FILL;}
{n1=(63)&0xffffff;}
goto L2ab5d;
L2ab5d:;{int t1=X[0x1];r1=(t1)&0xffffff;}
{int t1=Y[0x1];r4=(t1)&0xffffff;}
{int t1=sx(n1);n4=(t1)&0xffffff;}
{r0=(16)&0xffffff;}
{u32 t1=r1;{u32&r=t1;r=(r+n1)&0xffffff;}r2=((int)t1)&0xffffff;}
{u32 t1=r4;{u32&r=t1;r=(r+n4)&0xffffff;}r5=((int)t1)&0xffffff;}
lc2ab63=4;if(!lc2ab63)goto L2ab68;
L2ab65:;{u32 t1=r0;int t2=X[atx(t1)],t3=X[aty(t1)];r0=(r0+1)&0xffffff;x1=t2;x0=t3;}
{int t1=x1;u32 t2=r2;r2=(r2+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r5;r5=(r5+1)&0xffffff;X[toy(t2)]=t1;} E2ab63:if(--lc2ab63>0)goto L2ab65;
L2ab68:;SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.x0=x0;S.x1=x1;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.n1=n1;S.n4=n4;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL x0=S.x0;x1=S.x1;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;n1=S.n1;n4=S.n4;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2aae1_2(State& S){
int x0=S.x0;int x1=S.x1;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 n1=S.n1;u32 n4=S.n4;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc2ab63=0;
{r2=(175278)&0xffffff;}
{y1=8323072;}
{u32 t1=r1;{u32&r=t1;r=(r+0x3e)&0xffffff;}int t2=X[atx(t1)];x1=t2;}
goto L2ab3f;
L2ab3f:;{S.ret=0x2ab40;SPILL;f_2ab2b_1(S);if(S.skip){S.skip=0;return;}FILL;}
{n1=(63)&0xffffff;}
{SPILL;f_2ab51_1(S);FILL;}
{SPILL;f_2abfb_2(S);FILL;}
{n1=(63)&0xffffff;}
goto L2ab5d;
L2ab5d:;{int t1=X[0x1];r1=(t1)&0xffffff;}
{int t1=Y[0x1];r4=(t1)&0xffffff;}
{int t1=sx(n1);n4=(t1)&0xffffff;}
{r0=(16)&0xffffff;}
{u32 t1=r1;{u32&r=t1;r=(r+n1)&0xffffff;}r2=((int)t1)&0xffffff;}
{u32 t1=r4;{u32&r=t1;r=(r+n4)&0xffffff;}r5=((int)t1)&0xffffff;}
lc2ab63=4;if(!lc2ab63)goto L2ab68;
L2ab65:;{u32 t1=r0;int t2=X[atx(t1)],t3=X[aty(t1)];r0=(r0+1)&0xffffff;x1=t2;x0=t3;}
{int t1=x1;u32 t2=r2;r2=(r2+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r5;r5=(r5+1)&0xffffff;X[toy(t2)]=t1;} E2ab63:if(--lc2ab63>0)goto L2ab65;
L2ab68:;SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.x0=x0;S.x1=x1;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.n1=n1;S.n4=n4;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL x0=S.x0;x1=S.x1;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;n1=S.n1;n4=S.n4;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2aae6_2(State& S){
int x0=S.x0;int x1=S.x1;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 n1=S.n1;u32 n4=S.n4;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc2ab63=0;
{r2=(244242)&0xffffff;}
{y1=8323072;}
{u32 t1=r1;{u32&r=t1;r=(r+0x3e)&0xffffff;}int t2=X[atx(t1)];x1=t2;}
{x0=0;}
goto L2ab39;
L2ab39:;{S.ret=0x2ab3a;SPILL;f_2ab2b_1(S);if(S.skip){S.skip=0;return;}FILL;}
{n1=(63)&0xffffff;}
{SPILL;f_2ab51_1(S);FILL;}
{SPILL;f_2ab69_2(S);FILL;}
{n1=(63)&0xffffff;}
goto L2ab5d;
L2ab5d:;{int t1=X[0x1];r1=(t1)&0xffffff;}
{int t1=Y[0x1];r4=(t1)&0xffffff;}
{int t1=sx(n1);n4=(t1)&0xffffff;}
{r0=(16)&0xffffff;}
{u32 t1=r1;{u32&r=t1;r=(r+n1)&0xffffff;}r2=((int)t1)&0xffffff;}
{u32 t1=r4;{u32&r=t1;r=(r+n4)&0xffffff;}r5=((int)t1)&0xffffff;}
lc2ab63=4;if(!lc2ab63)goto L2ab68;
L2ab65:;{u32 t1=r0;int t2=X[atx(t1)],t3=X[aty(t1)];r0=(r0+1)&0xffffff;x1=t2;x0=t3;}
{int t1=x1;u32 t2=r2;r2=(r2+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r5;r5=(r5+1)&0xffffff;X[toy(t2)]=t1;} E2ab63:if(--lc2ab63>0)goto L2ab65;
L2ab68:;SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.n1=n1;S.n4=n4;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;n1=S.n1;n4=S.n4;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2aaf8_2(State& S){
int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 n1=S.n1;u32 n4=S.n4;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc2ab63=0;
{r2=(175368)&0xffffff;}
{y1=8323072;}
{y0=0;}
{u32 t1=r1;{u32&r=t1;r=(r+0x3e)&0xffffff;}int t2=X[atx(t1)];x1=t2;}
{u32 t1=r4;{u32&r=t1;r=(r+0x3e)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
goto L2ab39;
L2ab39:;{S.ret=0x2ab3a;SPILL;f_2ab2b_1(S);if(S.skip){S.skip=0;return;}FILL;}
{n1=(63)&0xffffff;}
{SPILL;f_2ab51_1(S);FILL;}
{SPILL;f_2ab69_2(S);FILL;}
{n1=(63)&0xffffff;}
goto L2ab5d;
L2ab5d:;{int t1=X[0x1];r1=(t1)&0xffffff;}
{int t1=Y[0x1];r4=(t1)&0xffffff;}
{int t1=sx(n1);n4=(t1)&0xffffff;}
{r0=(16)&0xffffff;}
{u32 t1=r1;{u32&r=t1;r=(r+n1)&0xffffff;}r2=((int)t1)&0xffffff;}
{u32 t1=r4;{u32&r=t1;r=(r+n4)&0xffffff;}r5=((int)t1)&0xffffff;}
lc2ab63=4;if(!lc2ab63)goto L2ab68;
L2ab65:;{u32 t1=r0;int t2=X[atx(t1)],t3=X[aty(t1)];r0=(r0+1)&0xffffff;x1=t2;x0=t3;}
{int t1=x1;u32 t2=r2;r2=(r2+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r5;r5=(r5+1)&0xffffff;X[toy(t2)]=t1;} E2ab63:if(--lc2ab63>0)goto L2ab65;
L2ab68:;SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.x0=x0;S.x1=x1;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.n1=n1;S.n4=n4;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL x0=S.x0;x1=S.x1;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;n1=S.n1;n4=S.n4;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2aaff_2(State& S){
int x0=S.x0;int x1=S.x1;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 n1=S.n1;u32 n4=S.n4;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc2ab63=0;
{r2=(173762)&0xffffff;}
{y1=8323072;}
{u32 t1=r1;{u32&r=t1;r=(r+0x3e)&0xffffff;}int t2=X[atx(t1)];x1=t2;}
{u32 t1=r4;{u32&r=t1;r=(r+0x3e)&0xffffff;}int t2=X[aty(t1)];x0=t2;}
goto L2ab39;
L2ab39:;{S.ret=0x2ab3a;SPILL;f_2ab2b_1(S);if(S.skip){S.skip=0;return;}FILL;}
{n1=(63)&0xffffff;}
{SPILL;f_2ab51_1(S);FILL;}
{SPILL;f_2ab69_2(S);FILL;}
{n1=(63)&0xffffff;}
goto L2ab5d;
L2ab5d:;{int t1=X[0x1];r1=(t1)&0xffffff;}
{int t1=Y[0x1];r4=(t1)&0xffffff;}
{int t1=sx(n1);n4=(t1)&0xffffff;}
{r0=(16)&0xffffff;}
{u32 t1=r1;{u32&r=t1;r=(r+n1)&0xffffff;}r2=((int)t1)&0xffffff;}
{u32 t1=r4;{u32&r=t1;r=(r+n4)&0xffffff;}r5=((int)t1)&0xffffff;}
lc2ab63=4;if(!lc2ab63)goto L2ab68;
L2ab65:;{u32 t1=r0;int t2=X[atx(t1)],t3=X[aty(t1)];r0=(r0+1)&0xffffff;x1=t2;x0=t3;}
{int t1=x1;u32 t2=r2;r2=(r2+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r5;r5=(r5+1)&0xffffff;X[toy(t2)]=t1;} E2ab63:if(--lc2ab63>0)goto L2ab65;
L2ab68:;SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.y0=y0;S.y1=y1;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;y0=S.y0;y1=S.y1;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2ab05_1(State& S){
i64 a=S.a;int x0=S.x0;int y0=S.y0;int y1=S.y1;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{a=(i64)(187677)<<32;}
{fv=__builtin_add_overflow(a,((i64)y1*16<<9),&a);fz=fe=a;}
{SPILL;f_12f_1(S);FILL;}
{int t1=lim(a);x0=t1;}
{int t1=X[0xe];y0=t1;}
{a=((i64)y0*x0<<9);fv=0;fz=fe=a;}
{{i64 s=a;int n=3;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}

{int t1=lim(a);X[0xe]=t1;}
{a=(i64)(187643)<<32;}
{fv=__builtin_add_overflow(a,((i64)y1*16<<9),&a);fz=fe=a;}
{SPILL;f_12f_1(S);FILL;}
{int t1=y1;y0=t1;}
{int t1=lim(a);y1=t1;}
{a=(i64)(187660)<<32;}
{fv=__builtin_add_overflow(a,((i64)y0*16<<9),&a);fz=fe=a;}
{SPILL;f_12f_1(S);FILL;}
{int t1=lim(a);y0=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.x1=x1;S.y0=y0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;x1=S.x1;y0=S.y0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2ab1b_1(State& S){
i64 a=S.a;int x0=S.x0;int x1=S.x1;int y0=S.y0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L2ab1b;
L128:;SPILL;return;
L2ab1b:;{a=((i64)y0<<32);x0=4194304;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
if((fz==0||(fz<0)!=fv))goto L128;
{{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}

{int t1=lim(a);x1=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.x1=x1;S.y0=y0;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;x1=S.x1;y0=S.y0;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2ab22_1(State& S){
i64 a=S.a;int x0=S.x0;int x1=S.x1;int y0=S.y0;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
goto L2ab22;
L128:;SPILL;return;
L2ab22:;{a=((i64)y0<<32);x0=4194304;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
if((fz==0||(fz<0)!=fv))goto L128;
{fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a;}
{{u64 q=((i64)x1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}

{int t1=lim(a);x1=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r2=r2;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r2=S.r2;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2ab2b_1(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r2=S.r2;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;const int ret=S.ret;
goto L2ab2b;
L129:;

S.skip=1;b=(i64)ret<<32;


SPILL;return;
L2ab2b:;{int t1=x1;a=((i64)y1<<32);X[0x2daf2]=t1;}
{int t1=x0;fz=fe=a;fv=0;X[0x2daf4]=t1;}
if(fz==0)goto L129;
{a=((i64)y0<<32);x0=4194304;}
{int t1=sx(r2);{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;X[0x2daf8]=t1;}
if((fz!=0&&(fz<0)==fv)){a=((i64)x0<<32);}
{int t1=y1;X[0x2daf6]=t1;}
{int t1=lim(a);X[0x2daf7]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.x0=x0;S.x1=x1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.n1=n1;S.n4=n4;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL x0=S.x0;x1=S.x1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;n1=S.n1;n4=S.n4;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2ab45_1(State& S){
int x0=S.x0;int x1=S.x1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 n1=S.n1;u32 n4=S.n4;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc2ab63=0;
{S.ret=0x2ab46;SPILL;f_2ab2b_1(S);if(S.skip){S.skip=0;return;}FILL;}
{n1=(55)&0xffffff;}
{SPILL;f_2ab51_1(S);FILL;}
{SPILL;f_2abfb_1(S);FILL;}
{n1=(55)&0xffffff;}
goto L2ab5d;
L2ab5d:;{int t1=X[0x1];r1=(t1)&0xffffff;}
{int t1=Y[0x1];r4=(t1)&0xffffff;}
{int t1=sx(n1);n4=(t1)&0xffffff;}
{r0=(16)&0xffffff;}
{u32 t1=r1;{u32&r=t1;r=(r+n1)&0xffffff;}r2=((int)t1)&0xffffff;}
{u32 t1=r4;{u32&r=t1;r=(r+n4)&0xffffff;}r5=((int)t1)&0xffffff;}
lc2ab63=4;if(!lc2ab63)goto L2ab68;
L2ab65:;{u32 t1=r0;int t2=X[atx(t1)],t3=X[aty(t1)];r0=(r0+1)&0xffffff;x1=t2;x0=t3;}
{int t1=x1;u32 t2=r2;r2=(r2+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r5;r5=(r5+1)&0xffffff;X[toy(t2)]=t1;} E2ab63:if(--lc2ab63>0)goto L2ab65;
L2ab68:;SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.x0=x0;S.x1=x1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.n1=n1;S.n4=n4;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL x0=S.x0;x1=S.x1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;n1=S.n1;n4=S.n4;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2ab45_2(State& S){
int x0=S.x0;int x1=S.x1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 n1=S.n1;u32 n4=S.n4;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc2ab63=0;
{S.ret=0x2ab46;SPILL;f_2ab2b_1(S);if(S.skip){S.skip=0;return;}FILL;}
{n1=(55)&0xffffff;}
{SPILL;f_2ab51_1(S);FILL;}
{SPILL;f_2abfb_2(S);FILL;}
{n1=(55)&0xffffff;}
goto L2ab5d;
L2ab5d:;{int t1=X[0x1];r1=(t1)&0xffffff;}
{int t1=Y[0x1];r4=(t1)&0xffffff;}
{int t1=sx(n1);n4=(t1)&0xffffff;}
{r0=(16)&0xffffff;}
{u32 t1=r1;{u32&r=t1;r=(r+n1)&0xffffff;}r2=((int)t1)&0xffffff;}
{u32 t1=r4;{u32&r=t1;r=(r+n4)&0xffffff;}r5=((int)t1)&0xffffff;}
lc2ab63=4;if(!lc2ab63)goto L2ab68;
L2ab65:;{u32 t1=r0;int t2=X[atx(t1)],t3=X[aty(t1)];r0=(r0+1)&0xffffff;x1=t2;x0=t3;}
{int t1=x1;u32 t2=r2;r2=(r2+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r5;r5=(r5+1)&0xffffff;X[toy(t2)]=t1;} E2ab63:if(--lc2ab63>0)goto L2ab65;
L2ab68:;SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.x0=x0;S.x1=x1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.n1=n1;S.n4=n4;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL x0=S.x0;x1=S.x1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;n1=S.n1;n4=S.n4;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2ab4b_1(State& S){
int x0=S.x0;int x1=S.x1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 n1=S.n1;u32 n4=S.n4;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc2ab63=0;
{S.ret=0x2ab4c;SPILL;f_2ab2b_1(S);if(S.skip){S.skip=0;return;}FILL;}
{n1=(57)&0xffffff;}
{SPILL;f_2ab51_1(S);FILL;}
{SPILL;f_2abfb_1(S);FILL;}
{n1=(57)&0xffffff;}
goto L2ab5d;
L2ab5d:;{int t1=X[0x1];r1=(t1)&0xffffff;}
{int t1=Y[0x1];r4=(t1)&0xffffff;}
{int t1=sx(n1);n4=(t1)&0xffffff;}
{r0=(16)&0xffffff;}
{u32 t1=r1;{u32&r=t1;r=(r+n1)&0xffffff;}r2=((int)t1)&0xffffff;}
{u32 t1=r4;{u32&r=t1;r=(r+n4)&0xffffff;}r5=((int)t1)&0xffffff;}
lc2ab63=4;if(!lc2ab63)goto L2ab68;
L2ab65:;{u32 t1=r0;int t2=X[atx(t1)],t3=X[aty(t1)];r0=(r0+1)&0xffffff;x1=t2;x0=t3;}
{int t1=x1;u32 t2=r2;r2=(r2+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r5;r5=(r5+1)&0xffffff;X[toy(t2)]=t1;} E2ab63:if(--lc2ab63>0)goto L2ab65;
L2ab68:;SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.x0=x0;S.x1=x1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.n1=n1;S.n4=n4;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL x0=S.x0;x1=S.x1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;n1=S.n1;n4=S.n4;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2ab4b_2(State& S){
int x0=S.x0;int x1=S.x1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 n1=S.n1;u32 n4=S.n4;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc2ab63=0;
{S.ret=0x2ab4c;SPILL;f_2ab2b_1(S);if(S.skip){S.skip=0;return;}FILL;}
{n1=(57)&0xffffff;}
{SPILL;f_2ab51_1(S);FILL;}
{SPILL;f_2abfb_2(S);FILL;}
{n1=(57)&0xffffff;}
goto L2ab5d;
L2ab5d:;{int t1=X[0x1];r1=(t1)&0xffffff;}
{int t1=Y[0x1];r4=(t1)&0xffffff;}
{int t1=sx(n1);n4=(t1)&0xffffff;}
{r0=(16)&0xffffff;}
{u32 t1=r1;{u32&r=t1;r=(r+n1)&0xffffff;}r2=((int)t1)&0xffffff;}
{u32 t1=r4;{u32&r=t1;r=(r+n4)&0xffffff;}r5=((int)t1)&0xffffff;}
lc2ab63=4;if(!lc2ab63)goto L2ab68;
L2ab65:;{u32 t1=r0;int t2=X[atx(t1)],t3=X[aty(t1)];r0=(r0+1)&0xffffff;x1=t2;x0=t3;}
{int t1=x1;u32 t2=r2;r2=(r2+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r5;r5=(r5+1)&0xffffff;X[toy(t2)]=t1;} E2ab63:if(--lc2ab63>0)goto L2ab65;
L2ab68:;SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.x0=x0;S.x1=x1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.n1=n1;S.n4=n4;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL x0=S.x0;x1=S.x1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;n1=S.n1;n4=S.n4;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2ab51_1(State& S){
int x0=S.x0;int x1=S.x1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 n1=S.n1;u32 n4=S.n4;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc2ab57=0;
{int t1=X[0x1];r1=(t1)&0xffffff;}
{int t1=Y[0x1];r4=(t1)&0xffffff;}
{int t1=sx(n1);n4=(t1)&0xffffff;}
{r0=(16)&0xffffff;}
{u32 t1=r1;{u32&r=t1;r=(r+n1)&0xffffff;}r2=((int)t1)&0xffffff;}
{u32 t1=r4;{u32&r=t1;r=(r+n4)&0xffffff;}r5=((int)t1)&0xffffff;}
lc2ab57=4;if(!lc2ab57)goto L2ab5c;
L2ab59:;{u32 t1=r2;int t2=X[atx(t1)];r2=(r2+1)&0xffffff;x1=t2;}
{u32 t1=r5;int t2=X[aty(t1)];r5=(r5+1)&0xffffff;x0=t2;}
{u32 t1=r0;int t2=x1,t3=x0;r0=(r0+1)&0xffffff;X[tox(t1)]=t2;X[toy(t1)]=t3;} E2ab57:if(--lc2ab57>0)goto L2ab59;
L2ab5c:;SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.r6=r6;S.n0=n0;S.n2=n2;S.n4=n4;S.n5=n5;S.n6=n6;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;r6=S.r6;n0=S.n0;n2=S.n2;n4=S.n4;n5=S.n5;n6=S.n6;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2ab69_1(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 r6=S.r6;u32 n0=S.n0;u32 n2=S.n2;u32 n4=S.n4;u32 n5=S.n5;u32 n6=S.n6;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc2abba=0;int lc2abe3=0;
{int t1=X[0x2caf2];a=(i64)(t1)<<32;}
{{u64 q=((i64)11008<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}

{int t1=lim(a);X[0x2caf2]=t1;}
{int t1=X[0x2daf2];a=(i64)(t1)<<32;}
{int t1=X[0x2ca0c];x0=t1;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{y1=8192;}
{int t1=lim(a);x0=t1;}
{a=((i64)x0*y1<<9);fv=0;fz=fe=a;x0=256;}
{int t1=X[0x2daf4];{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;y0=t1;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{x0=2048;}
{b=((i64)y0*x0<<9);fv=0;fz=fe=b;n5=(32)&0xffffff;}
{{i64 s=a;int n=8;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{int t1=lim(b);x0=t1;y0=4064;}
{b=((i64)x0*1048576<<9);fv=0;fz=fe=b;}
{set1(b,(int)(b>>32)&(y0));fz=sx(b>>32);fv=0;y0=187201;}
{int t1=lim(a);{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;y1=t1;}
{int t1=sx(a>>8);{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;set1(a,t1);}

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
{int t1=X[0x2daf8];fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a;r2=(t1)&0xffffff;}
{int t1=lim(b);b=((i64)y1<<32);x1=t1;}
{y1=4194304;}
{int t1=lim(a);u32 t2=r1;int t3=lim(a);u32 t4=r5;r1=(r1-1)&0xffffff;r5=(r5-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;X[tox(t2)]=t1;X[toy(t4)]=t3;}
{S.ret=0x2aba6;SPILL;S.call(r2,1);if(S.skip){S.skip=0;return;}FILL;}
{r0=(16)&0xffffff;}
{r1=(2944)&0xffffff;}
{int t1=sx(r1);r2=(t1)&0xffffff;}
{r4=(2322)&0xffffff;}
{m4=(4)&0xffffff;}
{n4=(3)&0xffffff;}
{n2=(2)&0xffffff;}
;

{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r4=modu(r4,-sx(1),0x4);x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;a=((i64)y0*x0<<9);fv=0;fz=fe=a;x0=t2;}
{u32 t1=r4;int t2=X[aty(t1)];r4=modu(r4,-sx(1),0x4);b=((i64)y0*x0<<9);fv=0;fz=fe=b;y0=t2;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;}
{u32 t1=r4;int t2=X[aty(t1)];r4=modu(r4,-sx(1),0x4);fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;y0=t2;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r4=modu(r4,-sx(1),0x4);fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x0=t2;y0=t4;}
{int t1=X[atx(r0)];u32 t2=r4;int t3=X[aty(t2)];r4=modu(r4,-sx(1),0x4);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t1;y1=t3;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y1*x1<<9),&a);fz=fe=a;x0=t2;}
lc2abba=63;if(!lc2abba)goto L2abc6;
L2abbc:;{int t1=lim(up(a));fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;x1=t1;}
{int t1=x1;u32 t2=r2;u32 t3=r4;int t4=X[aty(t3)];r2=(r2+1)&0xffffff;r4=modu(r4,-sx(1),0x4);fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;X[tox(t2)]=t1;y0=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r1=(r1+1)&0xffffff;r4=modu(r4,-sx(1),0x4);a=((i64)y0*x0<<9);fv=0;fz=fe=a;x0=t2;y1=t4;}
{int t1=lim(up(b));b=((i64)y0*x0<<9);fv=0;fz=fe=b;x1=t1;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r1=(r1+1)&0xffffff;r4=modu(r4,-sx(1),0x4);fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{int t1=x1;u32 t2=r2;r2=(r2-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;X[tox(t2)]=t1;}
{u32 t1=r2;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r2=(r2+n2)&0xffffff;r4=modu(r4,-sx(1),0x4);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r4;int t2=X[aty(t1)];r4=modu(r4,-sx(n4),0x4);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;y1=t2;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r1=(r1-1)&0xffffff;r4=modu(r4,-sx(1),0x4);fv=__builtin_add_overflow(a,((i64)y1*x1<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r1=(r1+1)&0xffffff;r4=modu(r4,sx(n4),0x4);fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x0=t2;y0=t4;} E2abba:if(--lc2abba>0)goto L2abbc;
L2abc6:;{int t1=lim(up(a));fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;x1=t1;}
{int t1=x1;u32 t2=r2;r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;X[tox(t2)]=t1;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;y0=t2;}
{int t1=lim(up(b));u32 t2=r2;r2=(r2+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=lim(up(b));u32 t2=r0;r0=(r0-1)&0xffffff;X[tox(t2)]=t1;}
{int t1=x1;u32 t2=r0;r0=(r0-1)&0xffffff;X[tox(t2)]=t1;}
{int t1=y0;u32 t2=r0;r0=(r0-1)&0xffffff;X[tox(t2)]=t1;}
{int t1=x0;X[tox(r0)]=t1;}
{int t1=sx(m5);m4=(t1)&0xffffff;}
{r4=(16)&0xffffff;}
{r5=(2944)&0xffffff;}
{int t1=sx(r5);r6=(t1)&0xffffff;}
{r0=(2322)&0xffffff;}
{m0=(4)&0xffffff;}
{n0=(3)&0xffffff;}
{n6=(2)&0xffffff;}


{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r0=modu(r0,-sx(1),0x4);r4=(r4+1)&0xffffff;x0=t2;y0=t4;}
{u32 t1=r4;int t2=X[aty(t1)];r4=(r4+1)&0xffffff;a=((i64)y0*x0<<9);fv=0;fz=fe=a;y0=t2;}
{u32 t1=r0;int t2=X[atx(t1)];r0=modu(r0,-sx(1),0x4);b=((i64)y0*x0<<9);fv=0;fz=fe=b;x0=t2;}
{u32 t1=r5;int t2=X[aty(t1)];r5=(r5+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;y0=t2;}
{u32 t1=r0;int t2=X[atx(t1)];r0=modu(r0,-sx(1),0x4);fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x0=t2;}
{u32 t1=r5;int t2=X[aty(t1)];r5=(r5-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;y0=t2;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r0=modu(r0,-sx(1),0x4);r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r4)];r0=modu(r0,-sx(1),0x4);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t2;y1=t3;}
{u32 t1=r5;int t2=X[aty(t1)];r5=(r5+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y1*x1<<9),&a);fz=fe=a;y0=t2;}
lc2abe3=63;if(!lc2abe3)goto L2abef;
L2abe5:;{int t1=lim(up(a));fv=__builtin_add_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;y1=t1;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=y1;u32 t4=r6;r0=modu(r0,-sx(1),0x4);r6=modu(r6,sx(1),0x7f);fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x0=t2;X[toy(t4)]=t3;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r5;int t4=X[aty(t3)];r0=modu(r0,-sx(1),0x4);r5=(r5+1)&0xffffff;a=((i64)y0*x0<<9);fv=0;fz=fe=a;x1=t2;y0=t4;}
{int t1=lim(up(b));b=((i64)y0*x0<<9);fv=0;fz=fe=b;y1=t1;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r5;int t4=X[aty(t3)];r0=modu(r0,-sx(1),0x4);r5=(r5+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{int t1=y1;u32 t2=r6;r6=modu(r6,-sx(1),0x7f);fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;X[toy(t2)]=t1;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r6;int t4=X[aty(t3)];r0=modu(r0,-sx(1),0x4);r6=modu(r6,sx(n6),0x7f);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];r0=modu(r0,-sx(n0),0x4);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t2;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r5;int t4=X[aty(t3)];r0=modu(r0,-sx(1),0x4);r5=(r5-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y1*x1<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r5;int t4=X[aty(t3)];r0=modu(r0,sx(n0),0x4);r5=(r5+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x0=t2;y0=t4;} E2abe3:if(--lc2abe3>0)goto L2abe5;
L2abef:;{int t1=lim(up(a));fv=__builtin_add_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;y1=t1;}
{int t1=y1;u32 t2=r6;r6=modu(r6,sx(1),0x7f);fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;X[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[aty(t1)];r5=(r5+1)&0xffffff;x0=t2;}
{int t1=lim(up(b));u32 t2=r6;r6=modu(r6,sx(1),0x7f);X[toy(t2)]=t1;}
{int t1=lim(up(b));u32 t2=r4;r4=(r4-1)&0xffffff;X[toy(t2)]=t1;}
{int t1=y1;u32 t2=r4;r4=(r4-1)&0xffffff;X[toy(t2)]=t1;}
{int t1=x0;u32 t2=r4;r4=(r4-1)&0xffffff;X[toy(t2)]=t1;}
{int t1=y0;X[toy(r4)]=t1;}
{int t1=sx(m1);m0=(t1)&0xffffff;}
;

SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.r6=r6;S.n0=n0;S.n2=n2;S.n4=n4;S.n5=n5;S.n6=n6;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;r6=S.r6;n0=S.n0;n2=S.n2;n4=S.n4;n5=S.n5;n6=S.n6;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2ab69_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 r6=S.r6;u32 n0=S.n0;u32 n2=S.n2;u32 n4=S.n4;u32 n5=S.n5;u32 n6=S.n6;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc2abba=0;int lc2abe3=0;
{int t1=X[0x2caf2];a=(i64)(t1)<<32;}
{{u64 q=((i64)11008<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}

{int t1=lim(a);X[0x2caf2]=t1;}
{int t1=X[0x2daf2];a=(i64)(t1)<<32;}
{int t1=X[0x2ca0c];x0=t1;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{y1=8192;}
{int t1=lim(a);x0=t1;}
{a=((i64)x0*y1<<9);fv=0;fz=fe=a;x0=256;}
{int t1=X[0x2daf4];{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;y0=t1;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{x0=2048;}
{b=((i64)y0*x0<<9);fv=0;fz=fe=b;n5=(32)&0xffffff;}
{{i64 s=a;int n=8;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{int t1=lim(b);x0=t1;y0=4064;}
{b=((i64)x0*1048576<<9);fv=0;fz=fe=b;}
{set1(b,(int)(b>>32)&(y0));fz=sx(b>>32);fv=0;y0=187201;}
{int t1=lim(a);{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;y1=t1;}
{int t1=sx(a>>8);{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;set1(a,t1);}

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
{int t1=X[0x2daf8];fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a;r2=(t1)&0xffffff;}
{int t1=lim(b);b=((i64)y1<<32);x1=t1;}
{y1=4194304;}
{int t1=lim(a);u32 t2=r1;int t3=lim(a);u32 t4=r5;r1=(r1-1)&0xffffff;r5=(r5-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;X[tox(t2)]=t1;X[toy(t4)]=t3;}
{S.ret=0x2aba6;SPILL;S.call(r2,2);if(S.skip){S.skip=0;return;}FILL;}
{r0=(16)&0xffffff;}
{r1=(2944)&0xffffff;}
{int t1=sx(r1);r2=(t1)&0xffffff;}
{r4=(2322)&0xffffff;}
{m4=(4)&0xffffff;}
{n4=(3)&0xffffff;}
{n2=(2)&0xffffff;}
;

{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r4=modu(r4,-sx(1),0x4);x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];r0=(r0+1)&0xffffff;a=((i64)y0*x0<<9);fv=0;fz=fe=a;x0=t2;}
{u32 t1=r4;int t2=X[aty(t1)];r4=modu(r4,-sx(1),0x4);b=((i64)y0*x0<<9);fv=0;fz=fe=b;y0=t2;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;}
{u32 t1=r4;int t2=X[aty(t1)];r4=modu(r4,-sx(1),0x4);fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;y0=t2;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r0=(r0+1)&0xffffff;r4=modu(r4,-sx(1),0x4);fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x0=t2;y0=t4;}
{int t1=X[atx(r0)];u32 t2=r4;int t3=X[aty(t2)];r4=modu(r4,-sx(1),0x4);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t1;y1=t3;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y1*x1<<9),&a);fz=fe=a;x0=t2;}
lc2abba=63;if(!lc2abba)goto L2abc6;
L2abbc:;{int t1=lim(up(a));fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;x1=t1;}
{int t1=x1;u32 t2=r2;u32 t3=r4;int t4=X[aty(t3)];r2=(r2+1)&0xffffff;r4=modu(r4,-sx(1),0x4);fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;X[tox(t2)]=t1;y0=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r1=(r1+1)&0xffffff;r4=modu(r4,-sx(1),0x4);a=((i64)y0*x0<<9);fv=0;fz=fe=a;x0=t2;y1=t4;}
{int t1=lim(up(b));b=((i64)y0*x0<<9);fv=0;fz=fe=b;x1=t1;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r1=(r1+1)&0xffffff;r4=modu(r4,-sx(1),0x4);fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{int t1=x1;u32 t2=r2;r2=(r2-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;X[tox(t2)]=t1;}
{u32 t1=r2;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r2=(r2+n2)&0xffffff;r4=modu(r4,-sx(1),0x4);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r4;int t2=X[aty(t1)];r4=modu(r4,-sx(n4),0x4);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;y1=t2;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r1=(r1-1)&0xffffff;r4=modu(r4,-sx(1),0x4);fv=__builtin_add_overflow(a,((i64)y1*x1<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r1=(r1+1)&0xffffff;r4=modu(r4,sx(n4),0x4);fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x0=t2;y0=t4;} E2abba:if(--lc2abba>0)goto L2abbc;
L2abc6:;{int t1=lim(up(a));fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;x1=t1;}
{int t1=x1;u32 t2=r2;r2=(r2+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;X[tox(t2)]=t1;}
{u32 t1=r1;int t2=X[atx(t1)];r1=(r1+1)&0xffffff;y0=t2;}
{int t1=lim(up(b));u32 t2=r2;r2=(r2+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=lim(up(b));u32 t2=r0;r0=(r0-1)&0xffffff;X[tox(t2)]=t1;}
{int t1=x1;u32 t2=r0;r0=(r0-1)&0xffffff;X[tox(t2)]=t1;}
{int t1=y0;u32 t2=r0;r0=(r0-1)&0xffffff;X[tox(t2)]=t1;}
{int t1=x0;X[tox(r0)]=t1;}
{int t1=sx(m5);m4=(t1)&0xffffff;}
{r4=(16)&0xffffff;}
{r5=(2944)&0xffffff;}
{int t1=sx(r5);r6=(t1)&0xffffff;}
{r0=(2322)&0xffffff;}
{m0=(4)&0xffffff;}
{n0=(3)&0xffffff;}
{n6=(2)&0xffffff;}


{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r0=modu(r0,-sx(1),0x4);r4=(r4+1)&0xffffff;x0=t2;y0=t4;}
{u32 t1=r4;int t2=X[aty(t1)];r4=(r4+1)&0xffffff;a=((i64)y0*x0<<9);fv=0;fz=fe=a;y0=t2;}
{u32 t1=r0;int t2=X[atx(t1)];r0=modu(r0,-sx(1),0x4);b=((i64)y0*x0<<9);fv=0;fz=fe=b;x0=t2;}
{u32 t1=r5;int t2=X[aty(t1)];r5=(r5+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;y0=t2;}
{u32 t1=r0;int t2=X[atx(t1)];r0=modu(r0,-sx(1),0x4);fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x0=t2;}
{u32 t1=r5;int t2=X[aty(t1)];r5=(r5-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;y0=t2;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r0=modu(r0,-sx(1),0x4);r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r4)];r0=modu(r0,-sx(1),0x4);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t2;y1=t3;}
{u32 t1=r5;int t2=X[aty(t1)];r5=(r5+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y1*x1<<9),&a);fz=fe=a;y0=t2;}
lc2abe3=63;if(!lc2abe3)goto L2abef;
L2abe5:;{int t1=lim(up(a));fv=__builtin_add_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;y1=t1;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=y1;u32 t4=r6;r0=modu(r0,-sx(1),0x4);r6=agu(r6,sx(1),m6);fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;x0=t2;X[toy(t4)]=t3;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r5;int t4=X[aty(t3)];r0=modu(r0,-sx(1),0x4);r5=(r5+1)&0xffffff;a=((i64)y0*x0<<9);fv=0;fz=fe=a;x1=t2;y0=t4;}
{int t1=lim(up(b));b=((i64)y0*x0<<9);fv=0;fz=fe=b;y1=t1;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r5;int t4=X[aty(t3)];r0=modu(r0,-sx(1),0x4);r5=(r5+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{int t1=y1;u32 t2=r6;r6=agu(r6,-sx(1),m6);fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;X[toy(t2)]=t1;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r6;int t4=X[aty(t3)];r0=modu(r0,-sx(1),0x4);r6=agu(r6,sx(n6),m6);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];r0=modu(r0,-sx(n0),0x4);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x1=t2;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r5;int t4=X[aty(t3)];r0=modu(r0,-sx(1),0x4);r5=(r5-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y1*x1<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r5;int t4=X[aty(t3)];r0=modu(r0,sx(n0),0x4);r5=(r5+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)y0*x0<<9),&b);fz=fe=b;x0=t2;y0=t4;} E2abe3:if(--lc2abe3>0)goto L2abe5;
L2abef:;{int t1=lim(up(a));fv=__builtin_add_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;y1=t1;}
{int t1=y1;u32 t2=r6;r6=agu(r6,sx(1),m6);fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;X[toy(t2)]=t1;}
{u32 t1=r5;int t2=X[aty(t1)];r5=(r5+1)&0xffffff;x0=t2;}
{int t1=lim(up(b));u32 t2=r6;r6=agu(r6,sx(1),m6);X[toy(t2)]=t1;}
{int t1=lim(up(b));u32 t2=r4;r4=(r4-1)&0xffffff;X[toy(t2)]=t1;}
{int t1=y1;u32 t2=r4;r4=(r4-1)&0xffffff;X[toy(t2)]=t1;}
{int t1=x0;u32 t2=r4;r4=(r4-1)&0xffffff;X[toy(t2)]=t1;}
{int t1=y0;X[toy(r4)]=t1;}
{int t1=sx(m1);m0=(t1)&0xffffff;}
;

SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.r6=r6;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;r6=S.r6;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2abfb_1(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 r6=S.r6;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc2ac36=0;int lc2ac53=0;
{int t1=X[0x2caf2];a=(i64)(t1)<<32;}
{{u64 q=((i64)7680<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}

{int t1=lim(a);X[0x2caf2]=t1;}
{int t1=X[0x2daf2];a=(i64)(t1)<<32;}
{int t1=X[0x2ca0c];x0=t1;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{y1=8192;}
{int t1=lim(a);x0=t1;}
{a=((i64)x0*y1<<9);fv=0;fz=fe=a;x0=256;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{{i64 s=a;int n=8;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{int t1=X[0x2daf8];r2=(t1)&0xffffff;}
{int t1=lim(a);b=(i64)(183567)<<32;y1=t1;}
{int t1=sx(a>>8);{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;set1(a,t1);}
{{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}

{int t1=lim(b);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;r5=(t1)&0xffffff;}

{int t1=sx(a>>32);y1=t1;}

{u32 t1=r5;int t2=X[aty(t1)];r5=(r5+1)&0xffffff;x0=t2;}
{u32 t1=r5;int t2=X[aty(t1)];r5=(r5+1)&0xffffff;y0=t2;}
{u32 t1=r5;int t2=X[aty(t1)];r5=(r5+1)&0xffffff;a=(i64)(t2)<<32;}
{int t1=X[aty(r5)];{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;b=(i64)(t1)<<32;}
{{u64 q=((i64)y0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{int t1=lim(a);a=((i64)x0<<32);x0=t1;}
{int t1=lim(b);b=((i64)y0<<32);y0=t1;}
{fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;r1=(2320)&0xffffff;}
{int t1=sx(r1);fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;r5=(t1)&0xffffff;}
{S.ret=0x2ac26;SPILL;S.call(r2,1);if(S.skip){S.skip=0;return;}FILL;}
{r4=(2320)&0xffffff;}
{r1=(2944)&0xffffff;}
{int t1=sx(r1);r2=(t1)&0xffffff;}
{m4=(2)&0xffffff;}
;
{int t1=X[0x11];x1=t1;}
{int t1=X[0x10];b=((i64)x1<<32);x0=t1;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r1=(r1+1)&0xffffff;r4=modu(r4,sx(1),0x2);{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;x1=t2;y0=t4;}
{u32 t1=r4;int t2=X[aty(t1)];r4=modu(r4,sx(1),0x2);a=((i64)x1*y0<<9);fv=0;fz=fe=a;y0=t2;}
{int t1=lim(up(b));u32 t2=r4;int t3=X[aty(t2)];r4=modu(r4,sx(1),0x2);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t1;y0=t3;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r1=(r1+1)&0xffffff;r4=modu(r4,sx(1),0x2);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r4;int t2=X[aty(t1)];r4=modu(r4,sx(1),0x2);b=((i64)y0*x0<<9);fv=0;fz=fe=b;y0=t2;}
{int t1=lim(up(a));u32 t2=r4;int t3=X[aty(t2)];r4=modu(r4,sx(1),0x2);fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;x1=t1;y0=t3;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r1=(r1+1)&0xffffff;r4=modu(r4,sx(1),0x2);fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;x1=t2;y0=t4;}
lc2ac36=63;if(!lc2ac36)goto L2ac3e;
L2ac38:;{int t1=lim(up(a));u32 t2=r2;u32 t3=r4;int t4=X[aty(t3)];r2=(r2+1)&0xffffff;r4=modu(r4,sx(1),0x2);a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(up(b));u32 t2=r4;int t3=X[aty(t2)];r4=modu(r4,sx(1),0x2);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t1;y0=t3;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r1=(r1+1)&0xffffff;r4=modu(r4,sx(1),0x2);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{int t1=lim(up(b));u32 t2=r2;u32 t3=r4;int t4=X[aty(t3)];r2=(r2+1)&0xffffff;r4=modu(r4,sx(1),0x2);b=((i64)y0*x0<<9);fv=0;fz=fe=b;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(up(a));u32 t2=r4;int t3=X[aty(t2)];r4=modu(r4,sx(1),0x2);fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;x1=t1;y0=t3;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r1=(r1+1)&0xffffff;r4=modu(r4,sx(1),0x2);fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;x1=t2;y0=t4;} E2ac36:if(--lc2ac36>0)goto L2ac38;
L2ac3e:;{int t1=lim(up(a));u32 t2=r2;r2=(r2+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=lim(up(b));x1=t1;}
{int t1=lim(up(b));u32 t2=r2;r2=(r2+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=x0;X[0x10]=t1;}
{int t1=x1;X[0x11]=t1;}
{int t1=sx(m0);m4=(t1)&0xffffff;}
{r0=(2320)&0xffffff;}
{r5=(2944)&0xffffff;}
{m0=(2)&0xffffff;}
{int t1=sx(r5);r6=(t1)&0xffffff;}
{int t1=Y[0x11];y1=t1;}
{int t1=Y[0x10];b=((i64)y1<<32);y0=t1;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r5;int t4=X[aty(t3)];r0=modu(r0,sx(1),0x2);r5=(r5+1)&0xffffff;{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;x0=t2;y1=t4;}
{u32 t1=r0;int t2=X[atx(t1)];r0=modu(r0,sx(1),0x2);a=((i64)x0*y1<<9);fv=0;fz=fe=a;x0=t2;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=lim(up(b));r0=modu(r0,sx(1),0x2);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r5;int t4=X[aty(t3)];r0=modu(r0,sx(1),0x2);r5=(r5+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];r0=modu(r0,sx(1),0x2);b=((i64)y0*x0<<9);fv=0;fz=fe=b;x0=t2;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=lim(up(a));r0=modu(r0,sx(1),0x2);fv=__builtin_add_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;x0=t2;y1=t3;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r5;int t4=X[aty(t3)];r0=modu(r0,sx(1),0x2);r5=(r5+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;x0=t2;y1=t4;}
lc2ac53=63;if(!lc2ac53)goto L2ac5b;
L2ac55:;{u32 t1=r0;int t2=X[atx(t1)];int t3=lim(up(a));u32 t4=r6;r0=modu(r0,sx(1),0x2);r6=modu(r6,sx(1),0x7f);a=((i64)x0*y1<<9);fv=0;fz=fe=a;x0=t2;X[toy(t4)]=t3;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=lim(up(b));r0=modu(r0,sx(1),0x2);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r5;int t4=X[aty(t3)];r0=modu(r0,sx(1),0x2);r5=(r5+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=lim(up(b));u32 t4=r6;r0=modu(r0,sx(1),0x2);r6=modu(r6,sx(1),0x7f);b=((i64)y0*x0<<9);fv=0;fz=fe=b;x0=t2;X[toy(t4)]=t3;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=lim(up(a));r0=modu(r0,sx(1),0x2);fv=__builtin_add_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;x0=t2;y1=t3;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r5;int t4=X[aty(t3)];r0=modu(r0,sx(1),0x2);r5=(r5+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;x0=t2;y1=t4;} E2ac53:if(--lc2ac53>0)goto L2ac55;
L2ac5b:;{int t1=lim(up(a));u32 t2=r6;r6=modu(r6,sx(1),0x7f);X[toy(t2)]=t1;}
{int t1=lim(up(b));y1=t1;}
{int t1=lim(up(b));u32 t2=r6;r6=modu(r6,sx(1),0x7f);X[toy(t2)]=t1;}
{int t1=y0;Y[0x10]=t1;}
{int t1=y1;Y[0x11]=t1;}
{int t1=sx(m4);m0=(t1)&0xffffff;}
;

SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.r6=r6;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;r6=S.r6;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2abfb_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 r6=S.r6;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc2ac36=0;int lc2ac53=0;
{int t1=X[0x2caf2];a=(i64)(t1)<<32;}
{{u64 q=((i64)7680<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}

{int t1=lim(a);X[0x2caf2]=t1;}
{int t1=X[0x2daf2];a=(i64)(t1)<<32;}
{int t1=X[0x2ca0c];x0=t1;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{y1=8192;}
{int t1=lim(a);x0=t1;}
{a=((i64)x0*y1<<9);fv=0;fz=fe=a;x0=256;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{{i64 s=a;int n=8;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{int t1=X[0x2daf8];r2=(t1)&0xffffff;}
{int t1=lim(a);b=(i64)(183567)<<32;y1=t1;}
{int t1=sx(a>>8);{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;set1(a,t1);}
{{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}

{int t1=lim(b);{u32 s=(a>>32)&0xffffff;int n=1;fc=n?(s>>(n-1))&1:0;set1(a,(int)((u64)s>>n));}fz=sx(a>>32);fv=0;r5=(t1)&0xffffff;}

{int t1=sx(a>>32);y1=t1;}

{u32 t1=r5;int t2=X[aty(t1)];r5=(r5+1)&0xffffff;x0=t2;}
{u32 t1=r5;int t2=X[aty(t1)];r5=(r5+1)&0xffffff;y0=t2;}
{u32 t1=r5;int t2=X[aty(t1)];r5=(r5+1)&0xffffff;a=(i64)(t2)<<32;}
{int t1=X[aty(r5)];{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;b=(i64)(t1)<<32;}
{{u64 q=((i64)y0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{int t1=lim(a);a=((i64)x0<<32);x0=t1;}
{int t1=lim(b);b=((i64)y0<<32);y0=t1;}
{fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;r1=(2320)&0xffffff;}
{int t1=sx(r1);fv=__builtin_add_overflow(b,((i64)y1*y0<<9),&b);fz=fe=b;r5=(t1)&0xffffff;}
{S.ret=0x2ac26;SPILL;S.call(r2,2);if(S.skip){S.skip=0;return;}FILL;}
{r4=(2320)&0xffffff;}
{r1=(2944)&0xffffff;}
{int t1=sx(r1);r2=(t1)&0xffffff;}
{m4=(2)&0xffffff;}
;
{int t1=X[0x11];x1=t1;}
{int t1=X[0x10];b=((i64)x1<<32);x0=t1;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r1=(r1+1)&0xffffff;r4=modu(r4,sx(1),0x2);{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;x1=t2;y0=t4;}
{u32 t1=r4;int t2=X[aty(t1)];r4=modu(r4,sx(1),0x2);a=((i64)x1*y0<<9);fv=0;fz=fe=a;y0=t2;}
{int t1=lim(up(b));u32 t2=r4;int t3=X[aty(t2)];r4=modu(r4,sx(1),0x2);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t1;y0=t3;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r1=(r1+1)&0xffffff;r4=modu(r4,sx(1),0x2);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r4;int t2=X[aty(t1)];r4=modu(r4,sx(1),0x2);b=((i64)y0*x0<<9);fv=0;fz=fe=b;y0=t2;}
{int t1=lim(up(a));u32 t2=r4;int t3=X[aty(t2)];r4=modu(r4,sx(1),0x2);fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;x1=t1;y0=t3;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r1=(r1+1)&0xffffff;r4=modu(r4,sx(1),0x2);fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;x1=t2;y0=t4;}
lc2ac36=63;if(!lc2ac36)goto L2ac3e;
L2ac38:;{int t1=lim(up(a));u32 t2=r2;u32 t3=r4;int t4=X[aty(t3)];r2=(r2+1)&0xffffff;r4=modu(r4,sx(1),0x2);a=((i64)x1*y0<<9);fv=0;fz=fe=a;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(up(b));u32 t2=r4;int t3=X[aty(t2)];r4=modu(r4,sx(1),0x2);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t1;y0=t3;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r1=(r1+1)&0xffffff;r4=modu(r4,sx(1),0x2);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{int t1=lim(up(b));u32 t2=r2;u32 t3=r4;int t4=X[aty(t3)];r2=(r2+1)&0xffffff;r4=modu(r4,sx(1),0x2);b=((i64)y0*x0<<9);fv=0;fz=fe=b;X[tox(t2)]=t1;y0=t4;}
{int t1=lim(up(a));u32 t2=r4;int t3=X[aty(t2)];r4=modu(r4,sx(1),0x2);fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;x1=t1;y0=t3;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r1=(r1+1)&0xffffff;r4=modu(r4,sx(1),0x2);fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;x1=t2;y0=t4;} E2ac36:if(--lc2ac36>0)goto L2ac38;
L2ac3e:;{int t1=lim(up(a));u32 t2=r2;r2=(r2+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=lim(up(b));x1=t1;}
{int t1=lim(up(b));u32 t2=r2;r2=(r2+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=x0;X[0x10]=t1;}
{int t1=x1;X[0x11]=t1;}
{int t1=sx(m0);m4=(t1)&0xffffff;}
{r0=(2320)&0xffffff;}
{r5=(2944)&0xffffff;}
{m0=(2)&0xffffff;}
{int t1=sx(r5);r6=(t1)&0xffffff;}
{int t1=Y[0x11];y1=t1;}
{int t1=Y[0x10];b=((i64)y1<<32);y0=t1;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r5;int t4=X[aty(t3)];r0=modu(r0,sx(1),0x2);r5=(r5+1)&0xffffff;{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;x0=t2;y1=t4;}
{u32 t1=r0;int t2=X[atx(t1)];r0=modu(r0,sx(1),0x2);a=((i64)x0*y1<<9);fv=0;fz=fe=a;x0=t2;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=lim(up(b));r0=modu(r0,sx(1),0x2);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r5;int t4=X[aty(t3)];r0=modu(r0,sx(1),0x2);r5=(r5+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];r0=modu(r0,sx(1),0x2);b=((i64)y0*x0<<9);fv=0;fz=fe=b;x0=t2;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=lim(up(a));r0=modu(r0,sx(1),0x2);fv=__builtin_add_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;x0=t2;y1=t3;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r5;int t4=X[aty(t3)];r0=modu(r0,sx(1),0x2);r5=(r5+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;x0=t2;y1=t4;}
lc2ac53=63;if(!lc2ac53)goto L2ac5b;
L2ac55:;{u32 t1=r0;int t2=X[atx(t1)];int t3=lim(up(a));u32 t4=r6;r0=modu(r0,sx(1),0x2);r6=agu(r6,sx(1),m6);a=((i64)x0*y1<<9);fv=0;fz=fe=a;x0=t2;X[toy(t4)]=t3;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=lim(up(b));r0=modu(r0,sx(1),0x2);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r5;int t4=X[aty(t3)];r0=modu(r0,sx(1),0x2);r5=(r5+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=lim(up(b));u32 t4=r6;r0=modu(r0,sx(1),0x2);r6=agu(r6,sx(1),m6);b=((i64)y0*x0<<9);fv=0;fz=fe=b;x0=t2;X[toy(t4)]=t3;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=lim(up(a));r0=modu(r0,sx(1),0x2);fv=__builtin_add_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;x0=t2;y1=t3;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r5;int t4=X[aty(t3)];r0=modu(r0,sx(1),0x2);r5=(r5+1)&0xffffff;fv=__builtin_add_overflow(b,((i64)x0*y1<<9),&b);fz=fe=b;x0=t2;y1=t4;} E2ac53:if(--lc2ac53>0)goto L2ac55;
L2ac5b:;{int t1=lim(up(a));u32 t2=r6;r6=agu(r6,sx(1),m6);X[toy(t2)]=t1;}
{int t1=lim(up(b));y1=t1;}
{int t1=lim(up(b));u32 t2=r6;r6=agu(r6,sx(1),m6);X[toy(t2)]=t1;}
{int t1=y0;Y[0x10]=t1;}
{int t1=y1;Y[0x11]=t1;}
{int t1=sx(m4);m0=(t1)&0xffffff;}
;

SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.n1=n1;S.n4=n4;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;n1=S.n1;n4=S.n4;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2ac64_1(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 n1=S.n1;u32 n4=S.n4;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc2ab63=0;
goto L2ac64;
L128:;SPILL;return;
L2ab5d:;{int t1=X[0x1];r1=(t1)&0xffffff;}
{int t1=Y[0x1];r4=(t1)&0xffffff;}
{int t1=sx(n1);n4=(t1)&0xffffff;}
{r0=(16)&0xffffff;}
{u32 t1=r1;{u32&r=t1;r=(r+n1)&0xffffff;}r2=((int)t1)&0xffffff;}
{u32 t1=r4;{u32&r=t1;r=(r+n4)&0xffffff;}r5=((int)t1)&0xffffff;}
lc2ab63=4;if(!lc2ab63)goto L2ab68;
L2ab65:;{u32 t1=r0;int t2=X[atx(t1)],t3=X[aty(t1)];r0=(r0+1)&0xffffff;x1=t2;x0=t3;}
{int t1=x1;u32 t2=r2;r2=(r2+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r5;r5=(r5+1)&0xffffff;X[toy(t2)]=t1;} E2ab63:if(--lc2ab63>0)goto L2ab65;
L2ab68:;SPILL;return;
L2ac64:;{u32 t1=r1;{u32&r=t1;r=(r+0x36)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{fz=fe=a;fv=0;}
{int t1=lim(a);y1=t1;}
if(fz==0)goto L128;
{u32 t1=r4;{u32&r=t1;r=(r+0x36)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{x0=2097152;}
{int t1=lim(a);{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;b=(i64)(t1)<<32;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=1572864;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=-5767168;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=lim(a);X[0x2daf2]=t1;}
{int t1=lim(b);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x1=t1;}
{fv=b==INT64_MIN;b=(i64)(0-(u64)b);fz=fe=b;}
{{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{i64 s=b;int n=2;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=a;b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{x0=1572864;}
{{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{u32 t1=r1;{u32&r=t1;r=(r+0x36)&0xffffff;}int t2=X[atx(t1)];y1=t2;}
{a=-((i64)y1*x1<<9);fv=0;fz=fe=a;}
{int t1=lim(b);x1=t1;}
{int t1=lim(a);y0=t1;}
{a=((i64)y1*x1<<9);fv=0;fz=fe=a;}

{int t1=lim(a);y1=t1;}
{a=(i64)(187651)<<32;}
{fv=__builtin_add_overflow(a,((i64)y1*8<<9),&a);fz=fe=a;}
{SPILL;f_12f_1(S);FILL;}
{x0=4194304;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;r2=(175258)&0xffffff;}
{int t1=lim(a);X[0x2daf6]=t1;}
{a=(i64)(187651)<<32;}
{fv=__builtin_add_overflow(a,((i64)y0*8<<9),&a);fz=fe=a;}
{SPILL;f_12f_1(S);FILL;}
{x0=4194304;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{int t1=sx(r2);{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;X[0x2daf8]=t1;}
{int t1=lim(a);X[0x2daf7]=t1;}
{n1=(59)&0xffffff;}
{SPILL;f_2ab51_1(S);FILL;}
{SPILL;f_2abfb_1(S);FILL;}
{n1=(59)&0xffffff;}
goto L2ab5d;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.n1=n1;S.n4=n4;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;n1=S.n1;n4=S.n4;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2ac64_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 n1=S.n1;u32 n4=S.n4;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc2ab63=0;
goto L2ac64;
L128:;SPILL;return;
L2ab5d:;{int t1=X[0x1];r1=(t1)&0xffffff;}
{int t1=Y[0x1];r4=(t1)&0xffffff;}
{int t1=sx(n1);n4=(t1)&0xffffff;}
{r0=(16)&0xffffff;}
{u32 t1=r1;{u32&r=t1;r=(r+n1)&0xffffff;}r2=((int)t1)&0xffffff;}
{u32 t1=r4;{u32&r=t1;r=(r+n4)&0xffffff;}r5=((int)t1)&0xffffff;}
lc2ab63=4;if(!lc2ab63)goto L2ab68;
L2ab65:;{u32 t1=r0;int t2=X[atx(t1)],t3=X[aty(t1)];r0=(r0+1)&0xffffff;x1=t2;x0=t3;}
{int t1=x1;u32 t2=r2;r2=(r2+1)&0xffffff;X[tox(t2)]=t1;}
{int t1=x0;u32 t2=r5;r5=(r5+1)&0xffffff;X[toy(t2)]=t1;} E2ab63:if(--lc2ab63>0)goto L2ab65;
L2ab68:;SPILL;return;
L2ac64:;{u32 t1=r1;{u32&r=t1;r=(r+0x36)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{fz=fe=a;fv=0;}
{int t1=lim(a);y1=t1;}
if(fz==0)goto L128;
{u32 t1=r4;{u32&r=t1;r=(r+0x36)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{x0=2097152;}
{int t1=lim(a);{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;b=(i64)(t1)<<32;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=1572864;}
{{u64 q=((i64)x0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;x0=-5767168;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;b=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}
{int t1=lim(a);X[0x2daf2]=t1;}
{int t1=lim(b);{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;x1=t1;}
{fv=b==INT64_MIN;b=(i64)(0-(u64)b);fz=fe=b;}
{{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{i64 s=b;int n=2;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{u64 q=a;b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{x0=1572864;}
{{u64 q=((i64)x0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;}
{u32 t1=r1;{u32&r=t1;r=(r+0x36)&0xffffff;}int t2=X[atx(t1)];y1=t2;}
{a=-((i64)y1*x1<<9);fv=0;fz=fe=a;}
{int t1=lim(b);x1=t1;}
{int t1=lim(a);y0=t1;}
{a=((i64)y1*x1<<9);fv=0;fz=fe=a;}

{int t1=lim(a);y1=t1;}
{a=(i64)(187651)<<32;}
{fv=__builtin_add_overflow(a,((i64)y1*8<<9),&a);fz=fe=a;}
{SPILL;f_12f_1(S);FILL;}
{x0=4194304;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;r2=(175258)&0xffffff;}
{int t1=lim(a);X[0x2daf6]=t1;}
{a=(i64)(187651)<<32;}
{fv=__builtin_add_overflow(a,((i64)y0*8<<9),&a);fz=fe=a;}
{SPILL;f_12f_1(S);FILL;}
{x0=4194304;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{int t1=sx(r2);{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;X[0x2daf8]=t1;}
{int t1=lim(a);X[0x2daf7]=t1;}
{n1=(59)&0xffffff;}
{SPILL;f_2ab51_1(S);FILL;}
{SPILL;f_2abfb_2(S);FILL;}
{n1=(59)&0xffffff;}
goto L2ab5d;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r1=r1;S.r5=r5;S.m1=m1;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r1=S.r1;r5=S.r5;m1=S.m1;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2ac9a_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r1=S.r1;u32 r5=S.r5;u32 m1=S.m1;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{int t1=lim(a);int t2=X[0x2daf6];x1=t1;y1=t2;}
{int t1=lim(b);int t2=X[0x2daf7];x0=t1;y0=t2;}
{a=((i64)x0*y1<<9);fv=0;fz=fe=a;}
{fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;}
{{i64 s=a;int n=2;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{b=((i64)x0*y1<<9);fv=0;fz=fe=b;}
{fv=__builtin_sub_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;}
{{i64 s=b;int n=2;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{int t1=lim(a);u32 t2=r1;int t3=lim(a);u32 t4=r5;r1=(r1+1)&0xffffff;r5=(r5+1)&0xffffff;a=((i64)x1<<32);X[tox(t2)]=t1;X[toy(t4)]=t3;}
{int t1=lim(b);u32 t2=r1;int t3=lim(b);u32 t4=r5;r1=(r1+1)&0xffffff;r5=(r5+1)&0xffffff;{u64 q=((i64)x0<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;X[tox(t2)]=t1;X[toy(t4)]=t3;}

{int t1=lim(a);u32 t2=r1;int t3=lim(a);u32 t4=r5;r1=(r1+1)&0xffffff;r5=(r5+1)&0xffffff;X[tox(t2)]=t1;X[toy(t4)]=t3;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.r1=r1;S.r5=r5;S.m1=m1;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;r1=S.r1;r5=S.r5;m1=S.m1;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2aca9_2(State& S){
i64 a=S.a;i64 b=S.b;u32 r1=S.r1;u32 r5=S.r5;u32 m1=S.m1;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{{u64 q=b;fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{int t1=lim(b);u32 t2=r1;int t3=lim(b);u32 t4=r5;r1=(r1+1)&0xffffff;r5=(r5+1)&0xffffff;X[tox(t2)]=t1;X[toy(t4)]=t3;}
{int t1=lim(b);u32 t2=r1;int t3=lim(b);u32 t4=r5;r1=(r1+1)&0xffffff;r5=(r5+1)&0xffffff;X[tox(t2)]=t1;X[toy(t4)]=t3;}
{int t1=lim(a);u32 t2=r1;int t3=lim(a);u32 t4=r5;r1=(r1+1)&0xffffff;r5=(r5+1)&0xffffff;X[tox(t2)]=t1;X[toy(t4)]=t3;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.r1=r1;S.r5=r5;S.m1=m1;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;r1=S.r1;r5=S.r5;m1=S.m1;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2acae_2(State& S){
i64 a=S.a;i64 b=S.b;u32 r1=S.r1;u32 r5=S.r5;u32 m1=S.m1;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{{u64 q=a;fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;}
{int t1=lim(a);u32 t2=r1;int t3=lim(a);u32 t4=r5;r1=(r1+1)&0xffffff;r5=(r5+1)&0xffffff;fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a;X[tox(t2)]=t1;X[toy(t4)]=t3;}
{fv=b==INT64_MIN;b=(i64)(0-(u64)b);fz=fe=b;}
{int t1=lim(a);u32 t2=r1;int t3=lim(a);u32 t4=r5;r1=(r1+1)&0xffffff;r5=(r5+1)&0xffffff;X[tox(t2)]=t1;X[toy(t4)]=t3;}
{int t1=lim(b);u32 t2=r1;int t3=lim(b);u32 t4=r5;r1=(r1+1)&0xffffff;r5=(r5+1)&0xffffff;X[tox(t2)]=t1;X[toy(t4)]=t3;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r1=r1;S.r5=r5;S.m1=m1;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r1=S.r1;r5=S.r5;m1=S.m1;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2acb4_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r1=S.r1;u32 r5=S.r5;u32 m1=S.m1;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{int t1=X[0x2daf6];y1=t1;}
{int t1=X[0x2daf7];y0=t1;}
{int t1=lim(b);{u64 q=b;fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x1=t1;}
{x0=4194304;}
{int t1=lim(a);a=((i64)y0*x0<<9);fv=0;fz=fe=a;x0=t1;}
{fv=__builtin_add_overflow(a,((i64)y1*x1<<9),&a);fz=fe=a;}
{{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{b=-((i64)y0*x0<<9);fv=0;fz=fe=b;}
{fv=__builtin_add_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;}
{int t1=lim(a);u32 t2=r1;int t3=lim(a);u32 t4=r5;r1=(r1+1)&0xffffff;r5=(r5+1)&0xffffff;{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;X[tox(t2)]=t1;X[toy(t4)]=t3;}
{a=((i64)x0<<32);}
{int t1=lim(b);u32 t2=r1;int t3=lim(b);u32 t4=r5;r1=(r1+1)&0xffffff;r5=(r5+1)&0xffffff;X[tox(t2)]=t1;X[toy(t4)]=t3;}
{int t1=lim(a);u32 t2=r1;int t3=lim(a);u32 t4=r5;r1=(r1+1)&0xffffff;r5=(r5+1)&0xffffff;X[tox(t2)]=t1;X[toy(t4)]=t3;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r1=r1;S.r5=r5;S.m1=m1;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r1=S.r1;r5=S.r5;m1=S.m1;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2acc4_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r1=S.r1;u32 r5=S.r5;u32 m1=S.m1;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{int t1=X[0x2daf6];y1=t1;}
{int t1=X[0x2daf7];y0=t1;}
{int t1=lim(a);{u64 q=b;fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;x1=t1;}
{x0=4194304;}
{int t1=lim(a);a=((i64)y0*x0<<9);fv=0;fz=fe=a;x0=t1;}
{fv=__builtin_add_overflow(a,((i64)y1*x1<<9),&a);fz=fe=a;}
{{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{b=-((i64)y0*x0<<9);fv=0;fz=fe=b;}
{fv=__builtin_sub_overflow(b,((i64)y1*x1<<9),&b);fz=fe=b;}
{int t1=lim(a);u32 t2=r1;int t3=lim(a);u32 t4=r5;r1=(r1+1)&0xffffff;r5=(r5+1)&0xffffff;{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;X[tox(t2)]=t1;X[toy(t4)]=t3;}
{a=((i64)x0<<32);}
{int t1=lim(b);u32 t2=r1;int t3=lim(b);u32 t4=r5;r1=(r1+1)&0xffffff;r5=(r5+1)&0xffffff;X[tox(t2)]=t1;X[toy(t4)]=t3;}
{int t1=lim(a);u32 t2=r1;int t3=lim(a);u32 t4=r5;r1=(r1+1)&0xffffff;r5=(r5+1)&0xffffff;X[tox(t2)]=t1;X[toy(t4)]=t3;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.r1=r1;S.m1=m1;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;r1=S.r1;m1=S.m1;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2acd4_2(State& S){
i64 a=S.a;u32 r1=S.r1;u32 m1=S.m1;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r+0x3e)&0xffffff;}X[tox(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.y0=y0;S.r4=r4;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;y0=S.y0;r4=S.r4;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2acd6_2(State& S){
i64 a=S.a;int x0=S.x0;int y0=S.y0;u32 r4=S.r4;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{x0=5242880;}
{a=((i64)y0*x0<<9);fv=0;fz=fe=a;}

{int t1=lim(a);u32 t2=r4;{u32&r=t2;r=(r+0x3e)&0xffffff;}X[toy(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.r4=r4;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;r4=S.r4;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2acdb_2(State& S){
i64 a=S.a;u32 r4=S.r4;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{SPILL;f_144_1(S);FILL;}
{int t1=lim(a);u32 t2=r4;{u32&r=t2;r=(r+0x3d)&0xffffff;}X[toy(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.y0=y0;S.r1=r1;S.r2=r2;S.m1=m1;S.m2=m2;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;y0=S.y0;r1=S.r1;r2=S.r2;m1=S.m1;m2=S.m2;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2acde_2(State& S){
i64 a=S.a;int x0=S.x0;int y0=S.y0;u32 r1=S.r1;u32 r2=S.r2;u32 m1=S.m1;u32 m2=S.m2;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;

{a=(i64)(187631)<<32;}
{fv=__builtin_add_overflow(a,((i64)y0*128<<9),&a);fz=fe=a;}
{x0=187642;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz!=0&&(fz<0)==fv)){a=((i64)x0<<32);}

{int t1=lim(a);r2=(t1)&0xffffff;}



{int t1=X[aty(r2)];x0=t1;}
{int t1=x0;u32 t2=r1;{u32&r=t2;r=(r+0x3d)&0xffffff;}X[tox(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.x0=x0;S.y0=y0;S.r1=r1;S.r2=r2;S.m1=m1;S.m2=m2;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;x0=S.x0;y0=S.y0;r1=S.r1;r2=S.r2;m1=S.m1;m2=S.m2;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2ace1_2(State& S){
i64 a=S.a;int x0=S.x0;int y0=S.y0;u32 r1=S.r1;u32 r2=S.r2;u32 m1=S.m1;u32 m2=S.m2;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{fv=__builtin_add_overflow(a,((i64)y0*128<<9),&a);fz=fe=a;}
{x0=187642;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz!=0&&(fz<0)==fv)){a=((i64)x0<<32);}

{int t1=lim(a);r2=(t1)&0xffffff;}



{int t1=X[aty(r2)];x0=t1;}
{int t1=x0;u32 t2=r1;{u32&r=t2;r=(r+0x3d)&0xffffff;}X[tox(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.r1=r1;S.m1=m1;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;r1=S.r1;m1=S.m1;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2acee_2(State& S){
i64 a=S.a;u32 r1=S.r1;u32 m1=S.m1;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{SPILL;f_144_1(S);FILL;}
{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r+0x34)&0xffffff;}X[tox(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.r4=r4;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;r4=S.r4;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2acf1_2(State& S){
i64 a=S.a;u32 r4=S.r4;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{SPILL;f_144_1(S);FILL;}
{int t1=lim(a);u32 t2=r4;{u32&r=t2;r=(r+0x34)&0xffffff;}X[toy(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.r1=r1;S.m1=m1;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;r1=S.r1;m1=S.m1;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2acf4_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;u32 r1=S.r1;u32 m1=S.m1;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{{i64 s=a;int n=2;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=589824;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}

{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r+0x35)&0xffffff;}X[tox(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.r4=r4;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;r4=S.r4;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2acfb_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;u32 r4=S.r4;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{{i64 s=a;int n=2;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;}
{{u64 q=b;a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=5308416;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}

{int t1=lim(a);u32 t2=r4;{u32&r=t2;r=(r+0x35)&0xffffff;}X[toy(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.r1=r1;S.m1=m1;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;r1=S.r1;m1=S.m1;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2ad02_2(State& S){
i64 a=S.a;u32 r1=S.r1;u32 m1=S.m1;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{SPILL;f_144_1(S);FILL;}
{int t1=lim(a);u32 t2=r1;{u32&r=t2;r=(r+0x36)&0xffffff;}X[tox(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.r4=r4;S.m4=m4;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;r4=S.r4;m4=S.m4;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2ad05_2(State& S){
i64 a=S.a;u32 r4=S.r4;u32 m4=S.m4;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{SPILL;f_144_1(S);FILL;}
{int t1=lim(a);u32 t2=r4;{u32&r=t2;r=(r+0x36)&0xffffff;}X[toy(t2)]=t1;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r1=r1;S.r5=r5;S.n1=n1;S.n5=n5;S.m1=m1;S.m5=m5;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r1=S.r1;r5=S.r5;n1=S.n1;n5=S.n5;m1=S.m1;m5=S.m5;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2ad08_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r1=S.r1;u32 r5=S.r5;u32 n1=S.n1;u32 n5=S.n5;u32 m1=S.m1;u32 m5=S.m5;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;
{int t1=lim(b);b=((i64)y1<<32);x1=t1;}
{{u64 q=a;fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;n1=(2)&0xffffff;}
{n5=(2)&0xffffff;}
{int t1=lim(b);x0=t1;}
{int t1=lim(a);b=((i64)x1*x0<<9);fv=0;fz=fe=b;x1=t1;}
{y1=4194304;}
{int t1=lim(b);u32 t2=r1;int t3=lim(b);u32 t4=r5;r1=(r1-1)&0xffffff;r5=(r5-1)&0xffffff;X[tox(t2)]=t1;X[toy(t4)]=t3;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r5;int t4=X[aty(t3)];r1=(r1-1)&0xffffff;r5=(r5-1)&0xffffff;{u64 q=((i64)y1<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;x0=t2;y0=t4;}
{int t1=lim(b);y0=t1;}
{int t1=lim(a);int t2=X[0x2daf6];x0=t1;y1=t2;}
{int t1=X[0x2daf7];a=((i64)x0*y1<<9);fv=0;fz=fe=a;y1=t1;}
{{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{b=-((i64)y1*y0<<9);fv=0;fz=fe=b;x0=4194304;}
{int t1=lim(a);fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;y0=t1;}
{{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}
{{i64 s=a;int n=1;fc=n?((u64)s>>(64-n))&1:0;a=(i64)((u64)s<<n);fv=(a>>n)!=s;}fz=fe=a;}
{int t1=lim(b);u32 t2=r1;int t3=lim(b);u32 t4=r5;r1=(r1-1)&0xffffff;r5=(r5-1)&0xffffff;b=-((i64)y1*x1<<9);fv=0;fz=fe=b;X[tox(t2)]=t1;X[toy(t4)]=t3;}
{int t1=lim(a);u32 t2=r1;int t3=lim(a);u32 t4=r5;r1=(r1+n1)&0xffffff;r5=(r5+n5)&0xffffff;{u64 q=((i64)y0<<32);fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;X[tox(t2)]=t1;X[toy(t4)]=t3;}
{{i64 s=b;int n=1;fc=n?((u64)s>>(64-n))&1:0;b=(i64)((u64)s<<n);fv=(b>>n)!=s;}fz=fe=b;}

{int t1=lim(b);int t2=lim(b);X[tox(r1)]=t1;X[toy(r5)]=t2;}
SPILL;return;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.r6=r6;S.n0=n0;S.n1=n1;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;r6=S.r6;n0=S.n0;n1=S.n1;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2ad20_1(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 r6=S.r6;u32 n0=S.n0;u32 n1=S.n1;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc2ad47=0;int lc2ad5d=0;int lc2ad65=0;int lc2ad6d=0;int lc2ad7d=0;int lc2ad85=0;
goto L2ad20;
L128:;SPILL;return;
L28537:;{int t1=X[0x2caee];a=(i64)(t1)<<32;}
{{u64 q=((i64)y1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}

{int t1=lim(a);X[0x2caee]=t1;}
SPILL;return;
L2ad20:;{u32 t1=r1;{u32&r=t1;r=(r+0x46)&0xffffff;}int t2=X[atx(t1)];r0=(t2)&0xffffff;}
{int t1=sx(r0);b=(i64)(t1)<<32;}
{fz=fe=b;fv=0;}
if(fz==0)goto L128;
{u32 t1=r0;{u32&r=t1;r=(r+0x1)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{fz=fe=b;fv=0;}
if(fz==0)goto L128;
{int t1=lim(b);u32 t2=r1;{u32&r=t2;r=(r-0x40)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r4;{u32&r=t1;r=(r+0x46)&0xffffff;}int t2=X[aty(t1)];y0=t2;}
{SPILL;f_2aef5_1(S);FILL;}
{u32 t1=r1;{u32&r=t1;r=(r+0x4a)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{x0=2097152;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)==fv){SPILL;f_2ae76_1(S);FILL;}
{n1=(67)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x5)&0xffffff;}r0=((int)t1)&0xffffff;}
{n0=(3)&0xffffff;}
{r1=(r1+n1)&0xffffff;}
{SPILL;f_119(S);FILL;}
{u32 t1=r0;{u32&r=t1;r=(r+n0)&0xffffff;}r5=((int)t1)&0xffffff;}
{S.ret=0x2ad3a;SPILL;f_23e_1(S);if(S.skip){S.skip=0;return;}FILL;}
{int t1=X[0x1];r1=(t1)&0xffffff;}
{int t1=Y[0x1];r4=(t1)&0xffffff;}


{u32 t1=r1;{u32&r=t1;r=(r+0x46)&0xffffff;}int t2=X[atx(t1)];r0=(t2)&0xffffff;}



{u32 t1=r0;{u32&r=t1;r=(r+0x3)&0xffffff;}int t2=X[atx(t1)];r5=(t2)&0xffffff;}
{r2=(2816)&0xffffff;}
lc2ad47=24;if(!lc2ad47)goto L2ad4b;
L2ad49:;{u32 t1=r5;int t2=X[atx(t1)];r5=(r5+1)&0xffffff;x0=t2;}
{int t1=x0;u32 t2=r2;r2=(r2+1)&0xffffff;X[toy(t2)]=t1;} E2ad47:if(--lc2ad47>0)goto L2ad49;
L2ad4b:;{x0=4194304;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{u32 t1=r1;{u32&r=t1;r=(r+0x48)&0xffffff;}int t2=X[atx(t1)];y0=t2;}
{int t1=lim(a);y1=t1;}
{u32 t1=r1;{u32&r=t1;r=(r+0x47)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{fv=__builtin_add_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;}
{u32 t1=r4;{u32&r=t1;r=(r+0x47)&0xffffff;}int t2=X[aty(t1)];y0=t2;}
{int t1=lim(a);Y[0xd]=t1;}
{r6=(2944)&0xffffff;}
{SPILL;f_2adaa_1(S);FILL;}
{u32 t1=r0;{u32&r=t1;r=(r+0x3)&0xffffff;}int t2=X[atx(t1)];r5=(t2)&0xffffff;}
{r2=(2816)&0xffffff;}
lc2ad5d=24;if(!lc2ad5d)goto L2ad61;
L2ad5f:;{u32 t1=r2;int t2=X[aty(t1)];r2=(r2+1)&0xffffff;x0=t2;}
{int t1=x0;u32 t2=r5;r5=(r5+1)&0xffffff;X[tox(t2)]=t1;} E2ad5d:if(--lc2ad5d>0)goto L2ad5f;
L2ad61:;{r2=(2944)&0xffffff;}
{r6=(2816)&0xffffff;}
lc2ad65=128;if(!lc2ad65)goto L2ad69;
L2ad67:;{u32 t1=r2;int t2=X[aty(t1)];r2=(r2+1)&0xffffff;x0=t2;}
{int t1=x0;u32 t2=r6;r6=modu(r6,sx(1),0x7f);X[tox(t2)]=t1;} E2ad65:if(--lc2ad65>0)goto L2ad67;
L2ad69:;{u32 t1=r0;{u32&r=t1;r=(r+0x4)&0xffffff;}int t2=X[atx(t1)];r5=(t2)&0xffffff;}
{r2=(2816)&0xffffff;}
lc2ad6d=24;if(!lc2ad6d)goto L2ad71;
L2ad6f:;{u32 t1=r5;int t2=X[atx(t1)];r5=(r5+1)&0xffffff;x0=t2;}
{int t1=x0;u32 t2=r2;r2=(r2+1)&0xffffff;X[toy(t2)]=t1;} E2ad6d:if(--lc2ad6d>0)goto L2ad6f;
L2ad71:;{int t1=Y[0xd];a=(i64)(t1)<<32;}
{x0=131072;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{u32 t1=r4;{u32&r=t1;r=(r+0x47)&0xffffff;}int t2=X[aty(t1)];y0=t2;}
{r6=(2816)&0xffffff;}
{SPILL;f_2adaa_1(S);FILL;}
{u32 t1=r0;{u32&r=t1;r=(r+0x4)&0xffffff;}int t2=X[atx(t1)];r5=(t2)&0xffffff;}
{r2=(2816)&0xffffff;}
lc2ad7d=24;if(!lc2ad7d)goto L2ad81;
L2ad7f:;{u32 t1=r2;int t2=X[aty(t1)];r2=(r2+1)&0xffffff;x0=t2;}
{int t1=x0;u32 t2=r5;r5=(r5+1)&0xffffff;X[tox(t2)]=t1;} E2ad7d:if(--lc2ad7d>0)goto L2ad7f;
L2ad81:;{r2=(2944)&0xffffff;}
{r6=(2816)&0xffffff;}
lc2ad85=128;if(!lc2ad85)goto L2ad89;
L2ad87:;{u32 t1=r6;int t2=X[atx(t1)];r6=modu(r6,sx(1),0x7f);x0=t2;}
{int t1=x0;u32 t2=r2;r2=(r2+1)&0xffffff;X[toy(t2)]=t1;} E2ad85:if(--lc2ad85>0)goto L2ad87;
L2ad89:;{u32 t1=r1;{u32&r=t1;r=(r-0x3d)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{fz=fe=b;fv=0;}
if(fz!=0)goto L128;
{u32 t1=r4;{u32&r=t1;r=(r+0x49)&0xffffff;}int t2=X[aty(t1)];b=(i64)(t2)<<32;}
{fz=fe=b;fv=0;}
if(fz==0)goto L2ad98;
{u32 t1=r1;{u32&r=t1;r=(r+0x52)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{fz=fe=b;fv=0;}
if(fz!=0)goto L128;
{u32 t1=r1;{u32&r=t1;r=(r-0x13)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{{u64 q=((i64)196608<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if(fz==0)goto L128;
L2ad98:;{u32 t1=r4;{u32&r=t1;r=(r+0x4a)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{fz=fe=a;fv=0;b=(i64)(4096)<<32;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;fv=b==INT64_MIN;b=(i64)(0-(u64)b);fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
{{u64 q=b;fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{{u64 q=mag(b),p=mag(a);fc=q>p;fz=fe=(i64)(p-q);}fv=0;x0=0;}
{int t1=lim(a);u32 t2=r4;{u32&r=t2;r=(r+0x4a)&0xffffff;}X[toy(t2)]=t1;}
if((fz!=0&&(fz<0)==fv))goto L128;
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x1)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r4;{u32&r=t1;r=(r+0x46)&0xffffff;}int t2=X[aty(t1)];y0=t2;}
{SPILL;f_2aef5_1(S);FILL;}
{int t1=y0;y1=t1;}
goto L28537;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.r6=r6;S.n0=n0;S.n1=n1;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;r6=S.r6;n0=S.n0;n1=S.n1;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2ad20_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 r6=S.r6;u32 n0=S.n0;u32 n1=S.n1;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc2ad47=0;int lc2ad5d=0;int lc2ad65=0;int lc2ad6d=0;int lc2ad7d=0;int lc2ad85=0;
goto L2ad20;
L128:;SPILL;return;
L28537:;{int t1=X[0x2caee];a=(i64)(t1)<<32;}
{{u64 q=((i64)y1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}

{int t1=lim(a);X[0x2caee]=t1;}
SPILL;return;
L2ad20:;{u32 t1=r1;{u32&r=t1;r=(r+0x46)&0xffffff;}int t2=X[atx(t1)];r0=(t2)&0xffffff;}
{int t1=sx(r0);b=(i64)(t1)<<32;}
{fz=fe=b;fv=0;}
if(fz==0)goto L128;
{u32 t1=r0;{u32&r=t1;r=(r+0x1)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{fz=fe=b;fv=0;}
if(fz==0)goto L128;
{int t1=lim(b);u32 t2=r1;{u32&r=t2;r=(r-0x40)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r4;{u32&r=t1;r=(r+0x46)&0xffffff;}int t2=X[aty(t1)];y0=t2;}
{SPILL;f_2aef5_1(S);FILL;}
{u32 t1=r1;{u32&r=t1;r=(r+0x4a)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{x0=2097152;}
{{u64 q=((i64)x0<<32);fc=q>(u64)a;fz=fe=(i64)((u64)a-q);}fv=0;}
if((fz<0)==fv){SPILL;f_2ae76_2(S);FILL;}
{n1=(67)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x5)&0xffffff;}r0=((int)t1)&0xffffff;}
{n0=(3)&0xffffff;}
{r1=(r1+n1)&0xffffff;}
{SPILL;f_119(S);FILL;}
{u32 t1=r0;{u32&r=t1;r=(r+n0)&0xffffff;}r5=((int)t1)&0xffffff;}
{S.ret=0x2ad3a;SPILL;f_23e_2(S);if(S.skip){S.skip=0;return;}FILL;}
{int t1=X[0x1];r1=(t1)&0xffffff;}
{int t1=Y[0x1];r4=(t1)&0xffffff;}


{u32 t1=r1;{u32&r=t1;r=(r+0x46)&0xffffff;}int t2=X[atx(t1)];r0=(t2)&0xffffff;}



{u32 t1=r0;{u32&r=t1;r=(r+0x3)&0xffffff;}int t2=X[atx(t1)];r5=(t2)&0xffffff;}
{r2=(2816)&0xffffff;}
lc2ad47=24;if(!lc2ad47)goto L2ad4b;
L2ad49:;{u32 t1=r5;int t2=X[atx(t1)];r5=(r5+1)&0xffffff;x0=t2;}
{int t1=x0;u32 t2=r2;r2=(r2+1)&0xffffff;X[toy(t2)]=t1;} E2ad47:if(--lc2ad47>0)goto L2ad49;
L2ad4b:;{x0=4194304;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{u32 t1=r1;{u32&r=t1;r=(r+0x48)&0xffffff;}int t2=X[atx(t1)];y0=t2;}
{int t1=lim(a);y1=t1;}
{u32 t1=r1;{u32&r=t1;r=(r+0x47)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{fv=__builtin_add_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;}
{u32 t1=r4;{u32&r=t1;r=(r+0x47)&0xffffff;}int t2=X[aty(t1)];y0=t2;}
{int t1=lim(a);Y[0xd]=t1;}
{r6=(2944)&0xffffff;}
{SPILL;f_2adaa_2(S);FILL;}
{u32 t1=r0;{u32&r=t1;r=(r+0x3)&0xffffff;}int t2=X[atx(t1)];r5=(t2)&0xffffff;}
{r2=(2816)&0xffffff;}
lc2ad5d=24;if(!lc2ad5d)goto L2ad61;
L2ad5f:;{u32 t1=r2;int t2=X[aty(t1)];r2=(r2+1)&0xffffff;x0=t2;}
{int t1=x0;u32 t2=r5;r5=(r5+1)&0xffffff;X[tox(t2)]=t1;} E2ad5d:if(--lc2ad5d>0)goto L2ad5f;
L2ad61:;{r2=(2944)&0xffffff;}
{r6=(2816)&0xffffff;}
lc2ad65=128;if(!lc2ad65)goto L2ad69;
L2ad67:;{u32 t1=r2;int t2=X[aty(t1)];r2=(r2+1)&0xffffff;x0=t2;}
{int t1=x0;u32 t2=r6;r6=agu(r6,sx(1),m6);X[tox(t2)]=t1;} E2ad65:if(--lc2ad65>0)goto L2ad67;
L2ad69:;{u32 t1=r0;{u32&r=t1;r=(r+0x4)&0xffffff;}int t2=X[atx(t1)];r5=(t2)&0xffffff;}
{r2=(2816)&0xffffff;}
lc2ad6d=24;if(!lc2ad6d)goto L2ad71;
L2ad6f:;{u32 t1=r5;int t2=X[atx(t1)];r5=(r5+1)&0xffffff;x0=t2;}
{int t1=x0;u32 t2=r2;r2=(r2+1)&0xffffff;X[toy(t2)]=t1;} E2ad6d:if(--lc2ad6d>0)goto L2ad6f;
L2ad71:;{int t1=Y[0xd];a=(i64)(t1)<<32;}
{x0=131072;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{u32 t1=r4;{u32&r=t1;r=(r+0x47)&0xffffff;}int t2=X[aty(t1)];y0=t2;}
{r6=(2816)&0xffffff;}
{SPILL;f_2adaa_2(S);FILL;}
{u32 t1=r0;{u32&r=t1;r=(r+0x4)&0xffffff;}int t2=X[atx(t1)];r5=(t2)&0xffffff;}
{r2=(2816)&0xffffff;}
lc2ad7d=24;if(!lc2ad7d)goto L2ad81;
L2ad7f:;{u32 t1=r2;int t2=X[aty(t1)];r2=(r2+1)&0xffffff;x0=t2;}
{int t1=x0;u32 t2=r5;r5=(r5+1)&0xffffff;X[tox(t2)]=t1;} E2ad7d:if(--lc2ad7d>0)goto L2ad7f;
L2ad81:;{r2=(2944)&0xffffff;}
{r6=(2816)&0xffffff;}
lc2ad85=128;if(!lc2ad85)goto L2ad89;
L2ad87:;{u32 t1=r6;int t2=X[atx(t1)];r6=agu(r6,sx(1),m6);x0=t2;}
{int t1=x0;u32 t2=r2;r2=(r2+1)&0xffffff;X[toy(t2)]=t1;} E2ad85:if(--lc2ad85>0)goto L2ad87;
L2ad89:;{u32 t1=r1;{u32&r=t1;r=(r-0x3d)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{fz=fe=b;fv=0;}
if(fz!=0)goto L128;
{u32 t1=r4;{u32&r=t1;r=(r+0x49)&0xffffff;}int t2=X[aty(t1)];b=(i64)(t2)<<32;}
{fz=fe=b;fv=0;}
if(fz==0)goto L2ad98;
{u32 t1=r1;{u32&r=t1;r=(r+0x52)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{fz=fe=b;fv=0;}
if(fz!=0)goto L128;
{u32 t1=r1;{u32&r=t1;r=(r-0x13)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{{u64 q=((i64)196608<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if(fz==0)goto L128;
L2ad98:;{u32 t1=r4;{u32&r=t1;r=(r+0x4a)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{fz=fe=a;fv=0;b=(i64)(4096)<<32;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;fv=b==INT64_MIN;b=(i64)(0-(u64)b);fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
{{u64 q=b;fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{{u64 q=mag(b),p=mag(a);fc=q>p;fz=fe=(i64)(p-q);}fv=0;x0=0;}
{int t1=lim(a);u32 t2=r4;{u32&r=t2;r=(r+0x4a)&0xffffff;}X[toy(t2)]=t1;}
if((fz!=0&&(fz<0)==fv))goto L128;
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x1)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r4;{u32&r=t1;r=(r+0x46)&0xffffff;}int t2=X[aty(t1)];y0=t2;}
{SPILL;f_2aef5_1(S);FILL;}
{int t1=y0;y1=t1;}
goto L28537;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.r6=r6;S.n0=n0;S.n1=n1;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;r6=S.r6;n0=S.n0;n1=S.n1;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2ad33_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 r6=S.r6;u32 n0=S.n0;u32 n1=S.n1;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc2ad47=0;int lc2ad5d=0;int lc2ad65=0;int lc2ad6d=0;int lc2ad7d=0;int lc2ad85=0;
goto L2ad33;
L128:;SPILL;return;
L28537:;{int t1=X[0x2caee];a=(i64)(t1)<<32;}
{{u64 q=((i64)y1<<32);fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}

{int t1=lim(a);X[0x2caee]=t1;}
SPILL;return;
L2ad33:;{n1=(67)&0xffffff;}
{u32 t1=r0;{u32&r=t1;r=(r+0x5)&0xffffff;}r0=((int)t1)&0xffffff;}
{n0=(3)&0xffffff;}
{r1=(r1+n1)&0xffffff;}
{SPILL;f_119(S);FILL;}
{u32 t1=r0;{u32&r=t1;r=(r+n0)&0xffffff;}r5=((int)t1)&0xffffff;}
{S.ret=0x2ad3a;SPILL;f_23e_2(S);if(S.skip){S.skip=0;return;}FILL;}
{int t1=X[0x1];r1=(t1)&0xffffff;}
{int t1=Y[0x1];r4=(t1)&0xffffff;}


{u32 t1=r1;{u32&r=t1;r=(r+0x46)&0xffffff;}int t2=X[atx(t1)];r0=(t2)&0xffffff;}



{u32 t1=r0;{u32&r=t1;r=(r+0x3)&0xffffff;}int t2=X[atx(t1)];r5=(t2)&0xffffff;}
{r2=(2816)&0xffffff;}
lc2ad47=24;if(!lc2ad47)goto L2ad4b;
L2ad49:;{u32 t1=r5;int t2=X[atx(t1)];r5=(r5+1)&0xffffff;x0=t2;}
{int t1=x0;u32 t2=r2;r2=(r2+1)&0xffffff;X[toy(t2)]=t1;} E2ad47:if(--lc2ad47>0)goto L2ad49;
L2ad4b:;{x0=4194304;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{u32 t1=r1;{u32&r=t1;r=(r+0x48)&0xffffff;}int t2=X[atx(t1)];y0=t2;}
{int t1=lim(a);y1=t1;}
{u32 t1=r1;{u32&r=t1;r=(r+0x47)&0xffffff;}int t2=X[atx(t1)];a=(i64)(t2)<<32;}
{fv=__builtin_add_overflow(a,((i64)y1*y0<<9),&a);fz=fe=a;}
{u32 t1=r4;{u32&r=t1;r=(r+0x47)&0xffffff;}int t2=X[aty(t1)];y0=t2;}
{int t1=lim(a);Y[0xd]=t1;}
{r6=(2944)&0xffffff;}
{SPILL;f_2adaa_2(S);FILL;}
{u32 t1=r0;{u32&r=t1;r=(r+0x3)&0xffffff;}int t2=X[atx(t1)];r5=(t2)&0xffffff;}
{r2=(2816)&0xffffff;}
lc2ad5d=24;if(!lc2ad5d)goto L2ad61;
L2ad5f:;{u32 t1=r2;int t2=X[aty(t1)];r2=(r2+1)&0xffffff;x0=t2;}
{int t1=x0;u32 t2=r5;r5=(r5+1)&0xffffff;X[tox(t2)]=t1;} E2ad5d:if(--lc2ad5d>0)goto L2ad5f;
L2ad61:;{r2=(2944)&0xffffff;}
{r6=(2816)&0xffffff;}
lc2ad65=128;if(!lc2ad65)goto L2ad69;
L2ad67:;{u32 t1=r2;int t2=X[aty(t1)];r2=(r2+1)&0xffffff;x0=t2;}
{int t1=x0;u32 t2=r6;r6=agu(r6,sx(1),m6);X[tox(t2)]=t1;} E2ad65:if(--lc2ad65>0)goto L2ad67;
L2ad69:;{u32 t1=r0;{u32&r=t1;r=(r+0x4)&0xffffff;}int t2=X[atx(t1)];r5=(t2)&0xffffff;}
{r2=(2816)&0xffffff;}
lc2ad6d=24;if(!lc2ad6d)goto L2ad71;
L2ad6f:;{u32 t1=r5;int t2=X[atx(t1)];r5=(r5+1)&0xffffff;x0=t2;}
{int t1=x0;u32 t2=r2;r2=(r2+1)&0xffffff;X[toy(t2)]=t1;} E2ad6d:if(--lc2ad6d>0)goto L2ad6f;
L2ad71:;{int t1=Y[0xd];a=(i64)(t1)<<32;}
{x0=131072;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;}
{u32 t1=r4;{u32&r=t1;r=(r+0x47)&0xffffff;}int t2=X[aty(t1)];y0=t2;}
{r6=(2816)&0xffffff;}
{SPILL;f_2adaa_2(S);FILL;}
{u32 t1=r0;{u32&r=t1;r=(r+0x4)&0xffffff;}int t2=X[atx(t1)];r5=(t2)&0xffffff;}
{r2=(2816)&0xffffff;}
lc2ad7d=24;if(!lc2ad7d)goto L2ad81;
L2ad7f:;{u32 t1=r2;int t2=X[aty(t1)];r2=(r2+1)&0xffffff;x0=t2;}
{int t1=x0;u32 t2=r5;r5=(r5+1)&0xffffff;X[tox(t2)]=t1;} E2ad7d:if(--lc2ad7d>0)goto L2ad7f;
L2ad81:;{r2=(2944)&0xffffff;}
{r6=(2816)&0xffffff;}
lc2ad85=128;if(!lc2ad85)goto L2ad89;
L2ad87:;{u32 t1=r6;int t2=X[atx(t1)];r6=agu(r6,sx(1),m6);x0=t2;}
{int t1=x0;u32 t2=r2;r2=(r2+1)&0xffffff;X[toy(t2)]=t1;} E2ad85:if(--lc2ad85>0)goto L2ad87;
L2ad89:;{u32 t1=r1;{u32&r=t1;r=(r-0x3d)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{fz=fe=b;fv=0;}
if(fz!=0)goto L128;
{u32 t1=r4;{u32&r=t1;r=(r+0x49)&0xffffff;}int t2=X[aty(t1)];b=(i64)(t2)<<32;}
{fz=fe=b;fv=0;}
if(fz==0)goto L2ad98;
{u32 t1=r1;{u32&r=t1;r=(r+0x52)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{fz=fe=b;fv=0;}
if(fz!=0)goto L128;
{u32 t1=r1;{u32&r=t1;r=(r-0x13)&0xffffff;}int t2=X[atx(t1)];b=(i64)(t2)<<32;}
{{u64 q=((i64)196608<<32);fc=q>(u64)b;fz=fe=(i64)((u64)b-q);}fv=0;}
if(fz==0)goto L128;
L2ad98:;{u32 t1=r4;{u32&r=t1;r=(r+0x4a)&0xffffff;}int t2=X[aty(t1)];a=(i64)(t2)<<32;}
{fz=fe=a;fv=0;b=(i64)(4096)<<32;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;fv=b==INT64_MIN;b=(i64)(0-(u64)b);fz=fe=b; fz=z;fe=e;fv=v;fc=c;}
{{u64 q=b;fc=q>(u64)a;a=(i64)((u64)a-q);}fv=0;fz=fe=a;}
{{u64 q=mag(b),p=mag(a);fc=q>p;fz=fe=(i64)(p-q);}fv=0;x0=0;}
{int t1=lim(a);u32 t2=r4;{u32&r=t2;r=(r+0x4a)&0xffffff;}X[toy(t2)]=t1;}
if((fz!=0&&(fz<0)==fv))goto L128;
{int t1=x0;u32 t2=r0;{u32&r=t2;r=(r+0x1)&0xffffff;}X[tox(t2)]=t1;}
{u32 t1=r4;{u32&r=t1;r=(r+0x46)&0xffffff;}int t2=X[aty(t1)];y0=t2;}
{SPILL;f_2aef5_1(S);FILL;}
{int t1=y0;y1=t1;}
goto L28537;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.r6=r6;S.n1=n1;S.n4=n4;S.n5=n5;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;r6=S.r6;n1=S.n1;n4=S.n4;n5=S.n5;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2adaa_1(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 r6=S.r6;u32 n1=S.n1;u32 n4=S.n4;u32 n5=S.n5;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc2ae06=0;
{int t1=sx(r0);X[0xd]=t1;}
{int t1=X[0x2ca0c];x0=t1;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;y1=7424;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}

{int t1=lim(a);x0=t1;a=(i64)(512)<<32;}
{fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;}

{int t1=lim(a);x0=2048;y1=t1;}
{b=((i64)y0*x0<<9);fv=0;fz=fe=b;n5=(32)&0xffffff;}
{a=((i64)y1*32768<<9);fv=0;fz=fe=a;}
{int t1=lim(b);x0=t1;y0=4064;}
{b=((i64)x0*1048576<<9);fv=0;fz=fe=b;}
{set1(b,(int)(b>>32)&(y0));fz=sx(b>>32);fv=0;y0=187201;}
{int t1=lim(a);{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;y1=t1;}
{int t1=sx(a>>8);{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;set1(a,t1);}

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
{fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a;}
{int t1=lim(b);b=((i64)y1<<32);x1=t1;}
{y1=4194304;}
{int t1=lim(a);u32 t2=r1;int t3=lim(a);u32 t4=r5;r1=(r1-1)&0xffffff;r5=(r5-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;X[tox(t2)]=t1;X[toy(t4)]=t3;}

{int t1=lim(b);b=((i64)y1<<32);x1=t1;}
{{u64 q=a;fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;n1=(2)&0xffffff;}
{n5=(2)&0xffffff;}
{int t1=lim(b);x0=t1;}
{b=((i64)x1*x0<<9);fv=0;fz=fe=b;}

{int t1=lim(b);u32 t2=r1;int t3=lim(b);u32 t4=r5;r1=(r1-1)&0xffffff;r5=(r5-1)&0xffffff;fv=b==INT64_MIN;b=(i64)(0-(u64)b);fz=fe=b;X[tox(t2)]=t1;X[toy(t4)]=t3;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r5;int t4=X[aty(t3)];r1=(r1-1)&0xffffff;r5=(r5-1)&0xffffff;x0=t2;y0=t4;}
{int t1=lim(b);u32 t2=r1;int t3=lim(b);u32 t4=r5;r1=(r1-1)&0xffffff;r5=(r5-1)&0xffffff;fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a;X[tox(t2)]=t1;X[toy(t4)]=t3;}
{b=(i64)(4194304)<<32;}
{int t1=lim(a);u32 t2=r1;int t3=lim(a);u32 t4=r5;r1=(r1+n1)&0xffffff;r5=(r5+n5)&0xffffff;X[tox(t2)]=t1;X[toy(t4)]=t3;}
{int t1=lim(b);int t2=lim(b);X[tox(r1)]=t1;X[toy(r5)]=t2;}
{int t1=Y[0x1];r4=(t1)&0xffffff;}
{int t1=X[0x1];r1=(t1)&0xffffff;}
{r2=(2343)&0xffffff;}

{u32 t1=r4;{u32&r=t1;r=(r+0x49)&0xffffff;}int t2=X[aty(t1)];x1=t2;}
{int t1=x1;u32 t2=r2;r2=(r2-1)&0xffffff;X[tox(t2)]=t1;}
{u32 t1=r1;{u32&r=t1;r=(r+0x49)&0xffffff;}int t2=X[atx(t1)];x1=t2;}
{int t1=x1;X[tox(r2)]=t1;}
{u32 t1=r4;{u32&r=t1;r=(r+0x4a)&0xffffff;}int t2=X[aty(t1)];x1=t2;}
{int t1=x1;u32 t2=r2;r2=(r2-1)&0xffffff;X[toy(t2)]=t1;}
{m0=(4)&0xffffff;}
{n4=(3)&0xffffff;}
{n5=(3)&0xffffff;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2+1)&0xffffff;r5=(t2)&0xffffff;}
{r1=(2339)&0xffffff;}
{r0=(2320)&0xffffff;}
{int t1=X[aty(r2)];x1=t1;}
{int t1=X[aty(r5)];y0=t1;}
{int t1=X[atx(r6)];a=(i64)(t1)<<32;}
{fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;a=rnd(a,0);fz=fe=a;}
{{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{int t1=X[atx(r1)];r4=(t1)&0xffffff;}
{u32 t1=r1;int t2=X[aty(t1)];r1=(r1+1)&0xffffff;r5=(t2)&0xffffff;}
;
lc2ae06=64;if(!lc2ae06)goto L2ae6e;
L2ae08:;{u32 t1=r0;int t2=X[atx(t1)];int t3=lim(up(a));r0=modu(r0,sx(1),0x4);x0=t2;y1=t3;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r0=modu(r0,sx(1),0x4);r4=(r4+1)&0xffffff;a=((i64)x0*y1<<9);fv=0;fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r4)];r0=modu(r0,sx(1),0x4);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r5;int t4=X[aty(t3)];r0=modu(r0,sx(1),0x4);r5=(r5+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r5)];r0=modu(r0,sx(1),0x4);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{int t1=y1;u32 t2=r4;r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,1);fz=fe=a;X[toy(t2)]=t1;}
switch(S.over[34]){case 0x2ae10:goto L102ae0e;case 0x2ae17:goto L202ae0e;case 0x2ae1e:goto L302ae0e;case 0x2ae25:goto L402ae0e;case 0x2ae2c:goto L502ae0e;case 0x2ae33:goto L602ae0e;default:SPILL;S.trap(0x2ae0e,S.over[34]);return;}
L2ae10:;{u32 t1=r0;int t2=X[atx(t1)];r0=modu(r0,sx(1),0x4);x0=t2;}
{int t1=lim(up(a));int t2=lim(up(a));u32 t3=r5;r5=(r5+1)&0xffffff;x1=t1;X[toy(t3)]=t2;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r0=modu(r0,sx(1),0x4);r4=(r4+1)&0xffffff;a=((i64)x1*x0<<9);fv=0;fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r4)];r0=modu(r0,sx(1),0x4);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r5;int t4=X[aty(t3)];r0=modu(r0,sx(1),0x4);r5=(r5+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r5)];r0=modu(r0,sx(1),0x4);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{int t1=x1;u32 t2=r4;r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,1);fz=fe=a;X[toy(t2)]=t1;}
L2ae17:;{u32 t1=r0;int t2=X[atx(t1)];r0=modu(r0,sx(1),0x4);x0=t2;}
{int t1=lim(up(a));int t2=lim(up(a));u32 t3=r5;r5=(r5+1)&0xffffff;x1=t1;X[toy(t3)]=t2;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r0=modu(r0,sx(1),0x4);r4=(r4+1)&0xffffff;a=((i64)x1*x0<<9);fv=0;fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r4)];r0=modu(r0,sx(1),0x4);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r5;int t4=X[aty(t3)];r0=modu(r0,sx(1),0x4);r5=(r5+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r5)];r0=modu(r0,sx(1),0x4);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{int t1=x1;u32 t2=r4;r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,1);fz=fe=a;X[toy(t2)]=t1;}
L2ae1e:;{u32 t1=r0;int t2=X[atx(t1)];r0=modu(r0,sx(1),0x4);x0=t2;}
{int t1=lim(up(a));int t2=lim(up(a));u32 t3=r5;r5=(r5+1)&0xffffff;x1=t1;X[toy(t3)]=t2;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r0=modu(r0,sx(1),0x4);r4=(r4+1)&0xffffff;a=((i64)x1*x0<<9);fv=0;fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r4)];r0=modu(r0,sx(1),0x4);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r5;int t4=X[aty(t3)];r0=modu(r0,sx(1),0x4);r5=(r5+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r5)];r0=modu(r0,sx(1),0x4);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{int t1=x1;u32 t2=r4;r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,1);fz=fe=a;X[toy(t2)]=t1;}
L2ae25:;{u32 t1=r0;int t2=X[atx(t1)];r0=modu(r0,sx(1),0x4);x0=t2;}
{int t1=lim(up(a));int t2=lim(up(a));u32 t3=r5;r5=(r5+1)&0xffffff;x1=t1;X[toy(t3)]=t2;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r0=modu(r0,sx(1),0x4);r4=(r4+1)&0xffffff;a=((i64)x1*x0<<9);fv=0;fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r4)];r0=modu(r0,sx(1),0x4);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r5;int t4=X[aty(t3)];r0=modu(r0,sx(1),0x4);r5=(r5+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r5)];r0=modu(r0,sx(1),0x4);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{int t1=x1;u32 t2=r4;r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,1);fz=fe=a;X[toy(t2)]=t1;}
L2ae2c:;{u32 t1=r0;int t2=X[atx(t1)];r0=modu(r0,sx(1),0x4);x0=t2;}
{int t1=lim(up(a));int t2=lim(up(a));u32 t3=r5;r5=(r5+1)&0xffffff;x1=t1;X[toy(t3)]=t2;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r0=modu(r0,sx(1),0x4);r4=(r4+1)&0xffffff;a=((i64)x1*x0<<9);fv=0;fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r4)];r0=modu(r0,sx(1),0x4);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r5;int t4=X[aty(t3)];r0=modu(r0,sx(1),0x4);r5=(r5+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r5)];r0=modu(r0,sx(1),0x4);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{int t1=x1;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,1);fz=fe=a;X[toy(r4)]=t1;}
L2ae33:;{u32 t1=r6;int t2=X[atx(t1)];r6=modu(r6,sx(1),0x7f);y0=t2;}
{u32 t1=r2;int t2=X[atx(t1)],t3=X[aty(t1)];r2=(r2+1)&0xffffff;x1=t2;x0=t3;}
{u32 t1=r2;int t2=X[atx(t1)];int t3=lim(up(a));r2=(r2-1)&0xffffff;b=((i64)x1*y0<<9);fv=0;fz=fe=b;x1=t2;y0=t3;}
{u32 t1=r6;int t2=X[atx(t1)];r6=modu(r6,-sx(1),0x7f);fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;b=rnd(b,1);fz=fe=b;a=(i64)(t2)<<32;}
{int t1=y0;{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;X[toy(r5)]=t1;}
{int t1=X[atx(r1)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,1);fz=fe=a;r4=(t1)&0xffffff;}
{u32 t1=r1;int t2=X[aty(t1)];r1=(r1-1)&0xffffff;{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;r5=(t2)&0xffffff;}
{int t1=lim(up(b));u32 t2=r6;r6=modu(r6,sx(1),0x7f);X[tox(t2)]=t1;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=lim(up(a));r0=modu(r0,sx(1),0x4);x0=t2;y1=t3;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r0=modu(r0,sx(1),0x4);r4=(r4-1)&0xffffff;a=((i64)x0*y1<<9);fv=0;fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r4)];r0=modu(r0,sx(1),0x4);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r5;int t4=X[aty(t3)];r0=modu(r0,sx(1),0x4);r5=(r5-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r5)];r0=modu(r0,sx(1),0x4);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{int t1=y1;u32 t2=r4;r4=(r4+n4)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,1);fz=fe=a;X[toy(t2)]=t1;}
switch(S.over[35]){case 0x2ae43:goto L102ae41;case 0x2ae4a:goto L202ae41;case 0x2ae51:goto L302ae41;case 0x2ae58:goto L402ae41;case 0x2ae5f:goto L502ae41;case 0x2ae66:goto L602ae41;default:SPILL;S.trap(0x2ae41,S.over[35]);return;}
L2ae43:;{u32 t1=r0;int t2=X[atx(t1)];r0=modu(r0,sx(1),0x4);x0=t2;}
{int t1=lim(up(a));int t2=lim(up(a));u32 t3=r5;r5=(r5+n5)&0xffffff;x1=t1;X[toy(t3)]=t2;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r0=modu(r0,sx(1),0x4);r4=(r4-1)&0xffffff;a=((i64)x1*x0<<9);fv=0;fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r4)];r0=modu(r0,sx(1),0x4);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r5;int t4=X[aty(t3)];r0=modu(r0,sx(1),0x4);r5=(r5-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r5)];r0=modu(r0,sx(1),0x4);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{int t1=x1;u32 t2=r4;r4=(r4+n4)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,1);fz=fe=a;X[toy(t2)]=t1;}
L2ae4a:;{u32 t1=r0;int t2=X[atx(t1)];r0=modu(r0,sx(1),0x4);x0=t2;}
{int t1=lim(up(a));int t2=lim(up(a));u32 t3=r5;r5=(r5+n5)&0xffffff;x1=t1;X[toy(t3)]=t2;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r0=modu(r0,sx(1),0x4);r4=(r4-1)&0xffffff;a=((i64)x1*x0<<9);fv=0;fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r4)];r0=modu(r0,sx(1),0x4);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r5;int t4=X[aty(t3)];r0=modu(r0,sx(1),0x4);r5=(r5-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r5)];r0=modu(r0,sx(1),0x4);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{int t1=x1;u32 t2=r4;r4=(r4+n4)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,1);fz=fe=a;X[toy(t2)]=t1;}
L2ae51:;{u32 t1=r0;int t2=X[atx(t1)];r0=modu(r0,sx(1),0x4);x0=t2;}
{int t1=lim(up(a));int t2=lim(up(a));u32 t3=r5;r5=(r5+n5)&0xffffff;x1=t1;X[toy(t3)]=t2;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r0=modu(r0,sx(1),0x4);r4=(r4-1)&0xffffff;a=((i64)x1*x0<<9);fv=0;fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r4)];r0=modu(r0,sx(1),0x4);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r5;int t4=X[aty(t3)];r0=modu(r0,sx(1),0x4);r5=(r5-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r5)];r0=modu(r0,sx(1),0x4);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{int t1=x1;u32 t2=r4;r4=(r4+n4)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,1);fz=fe=a;X[toy(t2)]=t1;}
L2ae58:;{u32 t1=r0;int t2=X[atx(t1)];r0=modu(r0,sx(1),0x4);x0=t2;}
{int t1=lim(up(a));int t2=lim(up(a));u32 t3=r5;r5=(r5+n5)&0xffffff;x1=t1;X[toy(t3)]=t2;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r0=modu(r0,sx(1),0x4);r4=(r4-1)&0xffffff;a=((i64)x1*x0<<9);fv=0;fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r4)];r0=modu(r0,sx(1),0x4);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r5;int t4=X[aty(t3)];r0=modu(r0,sx(1),0x4);r5=(r5-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r5)];r0=modu(r0,sx(1),0x4);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{int t1=x1;u32 t2=r4;r4=(r4+n4)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,1);fz=fe=a;X[toy(t2)]=t1;}
L2ae5f:;{u32 t1=r0;int t2=X[atx(t1)];r0=modu(r0,sx(1),0x4);x0=t2;}
{int t1=lim(up(a));int t2=lim(up(a));u32 t3=r5;r5=(r5+n5)&0xffffff;x1=t1;X[toy(t3)]=t2;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r0=modu(r0,sx(1),0x4);r4=(r4-1)&0xffffff;a=((i64)x1*x0<<9);fv=0;fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r4)];r0=modu(r0,sx(1),0x4);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r5;int t4=X[aty(t3)];r0=modu(r0,sx(1),0x4);r5=(r5-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r5)];r0=modu(r0,sx(1),0x4);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{int t1=x1;u32 t2=r4;r4=(r4+n4)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,1);fz=fe=a;X[toy(t2)]=t1;}
L2ae66:;{u32 t1=r6;int t2=X[atx(t1)];r6=modu(r6,sx(1),0x7f);y0=t2;}
{u32 t1=r2;int t2=X[atx(t1)],t3=X[aty(t1)];r2=(r2+1)&0xffffff;x1=t2;x0=t3;}
{u32 t1=r2;int t2=X[atx(t1)];int t3=lim(up(a));r2=(r2-1)&0xffffff;b=((i64)x1*y0<<9);fv=0;fz=fe=b;x1=t2;y0=t3;}
{u32 t1=r6;int t2=X[atx(t1)];r6=modu(r6,-sx(1),0x7f);fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;b=rnd(b,1);fz=fe=b;a=(i64)(t2)<<32;}
{int t1=y0;{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;X[toy(r5)]=t1;}
{int t1=X[atx(r1)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,1);fz=fe=a;r4=(t1)&0xffffff;}
{u32 t1=r1;int t2=X[aty(t1)];r1=(r1+1)&0xffffff;{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;r5=(t2)&0xffffff;}
{int t1=lim(up(b));u32 t2=r6;r6=modu(r6,sx(1),0x7f);X[tox(t2)]=t1;} E2ae06:if(--lc2ae06>0)goto L2ae08;
L2ae6e:;{int t1=sx(m1);m5=(t1)&0xffffff;}
{int t1=sx(m1);m4=(t1)&0xffffff;}
{int t1=sx(m1);m0=(t1)&0xffffff;}
;
{int t1=X[0xd];r0=(t1)&0xffffff;}
{int t1=X[0x1];r1=(t1)&0xffffff;}
{int t1=Y[0x1];r4=(t1)&0xffffff;}
SPILL;return;
L102ae0e:;goto L2ae10;
L102ae41:;goto L2ae43;
L202ae0e:;goto L2ae17;
L202ae41:;goto L2ae4a;
L302ae0e:;goto L2ae1e;
L302ae41:;goto L2ae51;
L402ae0e:;goto L2ae25;
L402ae41:;goto L2ae58;
L502ae0e:;goto L2ae2c;
L502ae41:;goto L2ae5f;
L602ae0e:;goto L2ae33;
L602ae41:;goto L2ae66;
}
#undef SPILL
#undef FILL
#define SPILL S.a=a;S.b=b;S.x0=x0;S.x1=x1;S.y0=y0;S.y1=y1;S.r0=r0;S.r1=r1;S.r2=r2;S.r4=r4;S.r5=r5;S.r6=r6;S.n1=n1;S.n4=n4;S.n5=n5;S.m0=m0;S.m1=m1;S.m2=m2;S.m4=m4;S.m5=m5;S.m6=m6;S.fz=fz;S.fe=fe;S.fv=fv;S.fc=fc;
#define FILL a=S.a;b=S.b;x0=S.x0;x1=S.x1;y0=S.y0;y1=S.y1;r0=S.r0;r1=S.r1;r2=S.r2;r4=S.r4;r5=S.r5;r6=S.r6;n1=S.n1;n4=S.n4;n5=S.n5;m0=S.m0;m1=S.m1;m2=S.m2;m4=S.m4;m5=S.m5;m6=S.m6;fz=S.fz;fe=S.fe;fv=S.fv;fc=S.fc;
void f_2adaa_2(State& S){
i64 a=S.a;i64 b=S.b;int x0=S.x0;int x1=S.x1;int y0=S.y0;int y1=S.y1;u32 r0=S.r0;u32 r1=S.r1;u32 r2=S.r2;u32 r4=S.r4;u32 r5=S.r5;u32 r6=S.r6;u32 n1=S.n1;u32 n4=S.n4;u32 n5=S.n5;u32 m0=S.m0;u32 m1=S.m1;u32 m2=S.m2;u32 m4=S.m4;u32 m5=S.m5;u32 m6=S.m6;i64 fz=S.fz,fe=S.fe;int fv=S.fv,fc=S.fc;
int*const X=S.X;int*const Y=S.X+0x40000;int lc2ae06=0;
{int t1=sx(r0);X[0xd]=t1;}
{int t1=X[0x2ca0c];x0=t1;}
{{u64 q=((i64)x0<<32);a=(i64)((u64)a+q);fc=(u64)a<q;}fv=0;fz=fe=a;y1=7424;}
if((fz<0)!=fv){i64 z=fz,e=fe;int v=fv,c=fc;a=0;fz=fe=0;fv=0; fz=z;fe=e;fv=v;fc=c;}

{int t1=lim(a);x0=t1;a=(i64)(512)<<32;}
{fv=__builtin_add_overflow(a,((i64)x0*y1<<9),&a);fz=fe=a;}

{int t1=lim(a);x0=2048;y1=t1;}
{b=((i64)y0*x0<<9);fv=0;fz=fe=b;n5=(32)&0xffffff;}
{a=((i64)y1*32768<<9);fv=0;fz=fe=a;}
{int t1=lim(b);x0=t1;y0=4064;}
{b=((i64)x0*1048576<<9);fv=0;fz=fe=b;}
{set1(b,(int)(b>>32)&(y0));fz=sx(b>>32);fv=0;y0=187201;}
{int t1=lim(a);{u64 q=((i64)y0<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;y1=t1;}
{int t1=sx(a>>8);{u64 q=((i64)y1<<32);b=(i64)((u64)b+q);fc=(u64)b<q;}fv=0;fz=fe=b;set1(a,t1);}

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
{fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a;}
{int t1=lim(b);b=((i64)y1<<32);x1=t1;}
{y1=4194304;}
{int t1=lim(a);u32 t2=r1;int t3=lim(a);u32 t4=r5;r1=(r1-1)&0xffffff;r5=(r5-1)&0xffffff;fv=__builtin_add_overflow(b,((i64)x1*x0<<9),&b);fz=fe=b;X[tox(t2)]=t1;X[toy(t4)]=t3;}

{int t1=lim(b);b=((i64)y1<<32);x1=t1;}
{{u64 q=a;fc=q>(u64)b;b=(i64)((u64)b-q);}fv=0;fz=fe=b;n1=(2)&0xffffff;}
{n5=(2)&0xffffff;}
{int t1=lim(b);x0=t1;}
{b=((i64)x1*x0<<9);fv=0;fz=fe=b;}

{int t1=lim(b);u32 t2=r1;int t3=lim(b);u32 t4=r5;r1=(r1-1)&0xffffff;r5=(r5-1)&0xffffff;fv=b==INT64_MIN;b=(i64)(0-(u64)b);fz=fe=b;X[tox(t2)]=t1;X[toy(t4)]=t3;}
{u32 t1=r1;int t2=X[atx(t1)];u32 t3=r5;int t4=X[aty(t3)];r1=(r1-1)&0xffffff;r5=(r5-1)&0xffffff;x0=t2;y0=t4;}
{int t1=lim(b);u32 t2=r1;int t3=lim(b);u32 t4=r5;r1=(r1-1)&0xffffff;r5=(r5-1)&0xffffff;fv=a==INT64_MIN;a=(i64)(0-(u64)a);fz=fe=a;X[tox(t2)]=t1;X[toy(t4)]=t3;}
{b=(i64)(4194304)<<32;}
{int t1=lim(a);u32 t2=r1;int t3=lim(a);u32 t4=r5;r1=(r1+n1)&0xffffff;r5=(r5+n5)&0xffffff;X[tox(t2)]=t1;X[toy(t4)]=t3;}
{int t1=lim(b);int t2=lim(b);X[tox(r1)]=t1;X[toy(r5)]=t2;}
{int t1=Y[0x1];r4=(t1)&0xffffff;}
{int t1=X[0x1];r1=(t1)&0xffffff;}
{r2=(2343)&0xffffff;}

{u32 t1=r4;{u32&r=t1;r=(r+0x49)&0xffffff;}int t2=X[aty(t1)];x1=t2;}
{int t1=x1;u32 t2=r2;r2=(r2-1)&0xffffff;X[tox(t2)]=t1;}
{u32 t1=r1;{u32&r=t1;r=(r+0x49)&0xffffff;}int t2=X[atx(t1)];x1=t2;}
{int t1=x1;X[tox(r2)]=t1;}
{u32 t1=r4;{u32&r=t1;r=(r+0x4a)&0xffffff;}int t2=X[aty(t1)];x1=t2;}
{int t1=x1;u32 t2=r2;r2=(r2-1)&0xffffff;X[toy(t2)]=t1;}
{m0=(4)&0xffffff;}
{n4=(3)&0xffffff;}
{n5=(3)&0xffffff;}
{u32 t1=r2;int t2=X[atx(t1)];r2=(r2+1)&0xffffff;r5=(t2)&0xffffff;}
{r1=(2339)&0xffffff;}
{r0=(2320)&0xffffff;}
{int t1=X[aty(r2)];x1=t1;}
{int t1=X[aty(r5)];y0=t1;}
{int t1=X[atx(r6)];a=(i64)(t1)<<32;}
{fv=__builtin_add_overflow(a,((i64)x1*y0<<9),&a);fz=fe=a;a=rnd(a,0);fz=fe=a;}
{{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;}
{int t1=X[atx(r1)];r4=(t1)&0xffffff;}
{u32 t1=r1;int t2=X[aty(t1)];r1=(r1+1)&0xffffff;r5=(t2)&0xffffff;}
;
lc2ae06=64;if(!lc2ae06)goto L2ae6e;
L2ae08:;{u32 t1=r0;int t2=X[atx(t1)];int t3=lim(up(a));r0=modu(r0,sx(1),0x4);x0=t2;y1=t3;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r0=modu(r0,sx(1),0x4);r4=(r4+1)&0xffffff;a=((i64)x0*y1<<9);fv=0;fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r4)];r0=modu(r0,sx(1),0x4);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r5;int t4=X[aty(t3)];r0=modu(r0,sx(1),0x4);r5=(r5+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r5)];r0=modu(r0,sx(1),0x4);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{int t1=y1;u32 t2=r4;r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,1);fz=fe=a;X[toy(t2)]=t1;}
switch(S.over[34]){case 0x2ae10:goto L102ae0e;case 0x2ae17:goto L202ae0e;case 0x2ae1e:goto L302ae0e;case 0x2ae25:goto L402ae0e;case 0x2ae2c:goto L502ae0e;case 0x2ae33:goto L602ae0e;default:SPILL;S.trap(0x2ae0e,S.over[34]);return;}
L2ae10:;{u32 t1=r0;int t2=X[atx(t1)];r0=modu(r0,sx(1),0x4);x0=t2;}
{int t1=lim(up(a));int t2=lim(up(a));u32 t3=r5;r5=(r5+1)&0xffffff;x1=t1;X[toy(t3)]=t2;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r0=modu(r0,sx(1),0x4);r4=(r4+1)&0xffffff;a=((i64)x1*x0<<9);fv=0;fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r4)];r0=modu(r0,sx(1),0x4);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r5;int t4=X[aty(t3)];r0=modu(r0,sx(1),0x4);r5=(r5+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r5)];r0=modu(r0,sx(1),0x4);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{int t1=x1;u32 t2=r4;r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,1);fz=fe=a;X[toy(t2)]=t1;}
L2ae17:;{u32 t1=r0;int t2=X[atx(t1)];r0=modu(r0,sx(1),0x4);x0=t2;}
{int t1=lim(up(a));int t2=lim(up(a));u32 t3=r5;r5=(r5+1)&0xffffff;x1=t1;X[toy(t3)]=t2;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r0=modu(r0,sx(1),0x4);r4=(r4+1)&0xffffff;a=((i64)x1*x0<<9);fv=0;fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r4)];r0=modu(r0,sx(1),0x4);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r5;int t4=X[aty(t3)];r0=modu(r0,sx(1),0x4);r5=(r5+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r5)];r0=modu(r0,sx(1),0x4);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{int t1=x1;u32 t2=r4;r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,1);fz=fe=a;X[toy(t2)]=t1;}
L2ae1e:;{u32 t1=r0;int t2=X[atx(t1)];r0=modu(r0,sx(1),0x4);x0=t2;}
{int t1=lim(up(a));int t2=lim(up(a));u32 t3=r5;r5=(r5+1)&0xffffff;x1=t1;X[toy(t3)]=t2;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r0=modu(r0,sx(1),0x4);r4=(r4+1)&0xffffff;a=((i64)x1*x0<<9);fv=0;fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r4)];r0=modu(r0,sx(1),0x4);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r5;int t4=X[aty(t3)];r0=modu(r0,sx(1),0x4);r5=(r5+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r5)];r0=modu(r0,sx(1),0x4);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{int t1=x1;u32 t2=r4;r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,1);fz=fe=a;X[toy(t2)]=t1;}
L2ae25:;{u32 t1=r0;int t2=X[atx(t1)];r0=modu(r0,sx(1),0x4);x0=t2;}
{int t1=lim(up(a));int t2=lim(up(a));u32 t3=r5;r5=(r5+1)&0xffffff;x1=t1;X[toy(t3)]=t2;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r0=modu(r0,sx(1),0x4);r4=(r4+1)&0xffffff;a=((i64)x1*x0<<9);fv=0;fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r4)];r0=modu(r0,sx(1),0x4);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r5;int t4=X[aty(t3)];r0=modu(r0,sx(1),0x4);r5=(r5+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r5)];r0=modu(r0,sx(1),0x4);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{int t1=x1;u32 t2=r4;r4=(r4+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,1);fz=fe=a;X[toy(t2)]=t1;}
L2ae2c:;{u32 t1=r0;int t2=X[atx(t1)];r0=modu(r0,sx(1),0x4);x0=t2;}
{int t1=lim(up(a));int t2=lim(up(a));u32 t3=r5;r5=(r5+1)&0xffffff;x1=t1;X[toy(t3)]=t2;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r0=modu(r0,sx(1),0x4);r4=(r4+1)&0xffffff;a=((i64)x1*x0<<9);fv=0;fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r4)];r0=modu(r0,sx(1),0x4);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r5;int t4=X[aty(t3)];r0=modu(r0,sx(1),0x4);r5=(r5+1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r5)];r0=modu(r0,sx(1),0x4);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{int t1=x1;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,1);fz=fe=a;X[toy(r4)]=t1;}
L2ae33:;{u32 t1=r6;int t2=X[atx(t1)];r6=agu(r6,sx(1),m6);y0=t2;}
{u32 t1=r2;int t2=X[atx(t1)],t3=X[aty(t1)];r2=(r2+1)&0xffffff;x1=t2;x0=t3;}
{u32 t1=r2;int t2=X[atx(t1)];int t3=lim(up(a));r2=(r2-1)&0xffffff;b=((i64)x1*y0<<9);fv=0;fz=fe=b;x1=t2;y0=t3;}
{u32 t1=r6;int t2=X[atx(t1)];r6=agu(r6,-sx(1),m6);fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;b=rnd(b,1);fz=fe=b;a=(i64)(t2)<<32;}
{int t1=y0;{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;X[toy(r5)]=t1;}
{int t1=X[atx(r1)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,1);fz=fe=a;r4=(t1)&0xffffff;}
{u32 t1=r1;int t2=X[aty(t1)];r1=(r1-1)&0xffffff;{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;r5=(t2)&0xffffff;}
{int t1=lim(up(b));u32 t2=r6;r6=agu(r6,sx(1),m6);X[tox(t2)]=t1;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=lim(up(a));r0=modu(r0,sx(1),0x4);x0=t2;y1=t3;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r0=modu(r0,sx(1),0x4);r4=(r4-1)&0xffffff;a=((i64)x0*y1<<9);fv=0;fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r4)];r0=modu(r0,sx(1),0x4);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r5;int t4=X[aty(t3)];r0=modu(r0,sx(1),0x4);r5=(r5-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r5)];r0=modu(r0,sx(1),0x4);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{int t1=y1;u32 t2=r4;r4=(r4+n4)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,1);fz=fe=a;X[toy(t2)]=t1;}
switch(S.over[35]){case 0x2ae43:goto L102ae41;case 0x2ae4a:goto L202ae41;case 0x2ae51:goto L302ae41;case 0x2ae58:goto L402ae41;case 0x2ae5f:goto L502ae41;case 0x2ae66:goto L602ae41;default:SPILL;S.trap(0x2ae41,S.over[35]);return;}
L2ae43:;{u32 t1=r0;int t2=X[atx(t1)];r0=modu(r0,sx(1),0x4);x0=t2;}
{int t1=lim(up(a));int t2=lim(up(a));u32 t3=r5;r5=(r5+n5)&0xffffff;x1=t1;X[toy(t3)]=t2;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r0=modu(r0,sx(1),0x4);r4=(r4-1)&0xffffff;a=((i64)x1*x0<<9);fv=0;fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r4)];r0=modu(r0,sx(1),0x4);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r5;int t4=X[aty(t3)];r0=modu(r0,sx(1),0x4);r5=(r5-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r5)];r0=modu(r0,sx(1),0x4);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{int t1=x1;u32 t2=r4;r4=(r4+n4)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,1);fz=fe=a;X[toy(t2)]=t1;}
L2ae4a:;{u32 t1=r0;int t2=X[atx(t1)];r0=modu(r0,sx(1),0x4);x0=t2;}
{int t1=lim(up(a));int t2=lim(up(a));u32 t3=r5;r5=(r5+n5)&0xffffff;x1=t1;X[toy(t3)]=t2;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r0=modu(r0,sx(1),0x4);r4=(r4-1)&0xffffff;a=((i64)x1*x0<<9);fv=0;fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r4)];r0=modu(r0,sx(1),0x4);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r5;int t4=X[aty(t3)];r0=modu(r0,sx(1),0x4);r5=(r5-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r5)];r0=modu(r0,sx(1),0x4);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{int t1=x1;u32 t2=r4;r4=(r4+n4)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,1);fz=fe=a;X[toy(t2)]=t1;}
L2ae51:;{u32 t1=r0;int t2=X[atx(t1)];r0=modu(r0,sx(1),0x4);x0=t2;}
{int t1=lim(up(a));int t2=lim(up(a));u32 t3=r5;r5=(r5+n5)&0xffffff;x1=t1;X[toy(t3)]=t2;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r0=modu(r0,sx(1),0x4);r4=(r4-1)&0xffffff;a=((i64)x1*x0<<9);fv=0;fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r4)];r0=modu(r0,sx(1),0x4);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r5;int t4=X[aty(t3)];r0=modu(r0,sx(1),0x4);r5=(r5-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r5)];r0=modu(r0,sx(1),0x4);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{int t1=x1;u32 t2=r4;r4=(r4+n4)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,1);fz=fe=a;X[toy(t2)]=t1;}
L2ae58:;{u32 t1=r0;int t2=X[atx(t1)];r0=modu(r0,sx(1),0x4);x0=t2;}
{int t1=lim(up(a));int t2=lim(up(a));u32 t3=r5;r5=(r5+n5)&0xffffff;x1=t1;X[toy(t3)]=t2;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r0=modu(r0,sx(1),0x4);r4=(r4-1)&0xffffff;a=((i64)x1*x0<<9);fv=0;fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r4)];r0=modu(r0,sx(1),0x4);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r5;int t4=X[aty(t3)];r0=modu(r0,sx(1),0x4);r5=(r5-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r5)];r0=modu(r0,sx(1),0x4);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{int t1=x1;u32 t2=r4;r4=(r4+n4)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,1);fz=fe=a;X[toy(t2)]=t1;}
L2ae5f:;{u32 t1=r0;int t2=X[atx(t1)];r0=modu(r0,sx(1),0x4);x0=t2;}
{int t1=lim(up(a));int t2=lim(up(a));u32 t3=r5;r5=(r5+n5)&0xffffff;x1=t1;X[toy(t3)]=t2;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r4;int t4=X[aty(t3)];r0=modu(r0,sx(1),0x4);r4=(r4-1)&0xffffff;a=((i64)x1*x0<<9);fv=0;fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r4)];r0=modu(r0,sx(1),0x4);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{u32 t1=r0;int t2=X[atx(t1)];u32 t3=r5;int t4=X[aty(t3)];r0=modu(r0,sx(1),0x4);r5=(r5-1)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t4;}
{u32 t1=r0;int t2=X[atx(t1)];int t3=X[aty(r5)];r0=modu(r0,sx(1),0x4);fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;x0=t2;y0=t3;}
{int t1=x1;u32 t2=r4;r4=(r4+n4)&0xffffff;fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,1);fz=fe=a;X[toy(t2)]=t1;}
L2ae66:;{u32 t1=r6;int t2=X[atx(t1)];r6=agu(r6,sx(1),m6);y0=t2;}
{u32 t1=r2;int t2=X[atx(t1)],t3=X[aty(t1)];r2=(r2+1)&0xffffff;x1=t2;x0=t3;}
{u32 t1=r2;int t2=X[atx(t1)];int t3=lim(up(a));r2=(r2-1)&0xffffff;b=((i64)x1*y0<<9);fv=0;fz=fe=b;x1=t2;y0=t3;}
{u32 t1=r6;int t2=X[atx(t1)];r6=agu(r6,-sx(1),m6);fv=__builtin_add_overflow(b,((i64)x1*y0<<9),&b);fz=fe=b;b=rnd(b,1);fz=fe=b;a=(i64)(t2)<<32;}
{int t1=y0;{i64 s=b;int n=1;fc=n?(s>>(n+7))&1:0;b=(s>>n)&~255ll;}fv=0;fz=fe=b;X[toy(r5)]=t1;}
{int t1=X[atx(r1)];fv=__builtin_add_overflow(a,((i64)y0*x0<<9),&a);fz=fe=a;a=rnd(a,1);fz=fe=a;r4=(t1)&0xffffff;}
{u32 t1=r1;int t2=X[aty(t1)];r1=(r1+1)&0xffffff;{i64 s=a;int n=1;fc=n?(s>>(n+7))&1:0;a=(s>>n)&~255ll;}fv=0;fz=fe=a;r5=(t2)&0xffffff;}
{int t1=lim(up(b));u32 t2=r6;r6=agu(r6,sx(1),m6);X[tox(t2)]=t1;} E2ae06:if(--lc2ae06>0)goto L2ae08;
L2ae6e:;{int t1=sx(m1);m5=(t1)&0xffffff;}
{int t1=sx(m1);m4=(t1)&0xffffff;}
{int t1=sx(m1);m0=(t1)&0xffffff;}
;
{int t1=X[0xd];r0=(t1)&0xffffff;}
{int t1=X[0x1];r1=(t1)&0xffffff;}
{int t1=Y[0x1];r4=(t1)&0xffffff;}
SPILL;return;
L102ae0e:;goto L2ae10;
L102ae41:;goto L2ae43;
L202ae0e:;goto L2ae17;
L202ae41:;goto L2ae4a;
L302ae0e:;goto L2ae1e;
L302ae41:;goto L2ae51;
L402ae0e:;goto L2ae25;
L402ae41:;goto L2ae58;
L502ae0e:;goto L2ae2c;
L502ae41:;goto L2ae5f;
L602ae0e:;goto L2ae33;
L602ae41:;goto L2ae66;
}
#undef SPILL
#undef FILL
}
